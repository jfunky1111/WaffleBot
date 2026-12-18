#include "esp_camera.h"
#include "esp_http_server.h"
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>

// ==========================================
// 1. WIFI ACCESS POINT SETTINGS
// ==========================================
const char *AP_SSID = "WaffleBot";
const char *AP_PASS = "wafflebot123";  // Min 8 characters

// ==========================================
// 2. EXACT WAFFLEBOT PCB PINOUT (ESP32-S3)
// ==========================================
// Motor Driver (DRV8833)
#define PIN_AIN1 1   // Left Motors Forward
#define PIN_AIN2 2   // Left Motors Reverse
#define PIN_BIN1 42  // Right Motors Forward
#define PIN_BIN2 41  // Right Motors Reverse

// Peripherals
#define PIN_HEADLIGHT 13  // 3mm White THT LED (D2)
#define PIN_RGB_LED 14    // WS2812B-5050 (D3)
#define PIN_BUZZER 21     // MLT-5020 Piezo Buzzer via 2N7002 (BZ1)

// OV2640 Camera (24-Pin FPC J1)
#define PWDN_GPIO_NUM -1   // Tied to GND on PCB
#define RESET_GPIO_NUM -1  // Pulled to 3V3 via 10k on PCB
#define XCLK_GPIO_NUM 16
#define SIOD_GPIO_NUM 4
#define SIOC_GPIO_NUM 5
#define Y9_GPIO_NUM 15
#define Y8_GPIO_NUM 17
#define Y7_GPIO_NUM 18
#define Y6_GPIO_NUM 3
#define Y5_GPIO_NUM 10
#define Y4_GPIO_NUM 12
#define Y3_GPIO_NUM 11
#define Y2_GPIO_NUM 9
#define VSYNC_GPIO_NUM 6
#define HREF_GPIO_NUM 7
#define PCLK_GPIO_NUM 8

// ==========================================
// 3. MOTOR & RGB CONFIGURATION
// ==========================================
// Cap PWM to ~68% (175/255) so 4.2V LiPo delivers ~2.9V RMS to 3.0V Level 2 motors
const int MAX_PWM = 175;
const int PWM_FREQ = 20000;  // 20 kHz (silent ultrasonic motor PWM)
const int PWM_RES = 8;       // 8-bit (0-255)

Adafruit_NeoPixel rgb(1, PIN_RGB_LED, NEO_GRB + NEO_KHZ800);
httpd_handle_t control_httpd = NULL;
httpd_handle_t stream_httpd = NULL;
bool headlightState = false;

// ==========================================
// 4. HARDWARE CONTROL HELPERS
// ==========================================
void setStatusColor(uint8_t r, uint8_t g, uint8_t b) {
  rgb.setPixelColor(0, rgb.Color(r, g, b));
  rgb.show();
}

void beep(int freq, int durationMs) {
  tone(PIN_BUZZER, freq, durationMs);
  delay(durationMs + 20);
  noTone(PIN_BUZZER);
}

// Speed range: -100 (full reverse) to +100 (full forward)
void setMotorChannel(int pinFwd, int pinRev, int speedPercent) {
  speedPercent = constrain(speedPercent, -100, 100);
  int duty = map(abs(speedPercent), 0, 100, 0, MAX_PWM);

  if (speedPercent > 5) {
    ledcWrite(pinFwd, duty);
    ledcWrite(pinRev, 0);
  } else if (speedPercent < -5) {
    ledcWrite(pinFwd, 0);
    ledcWrite(pinRev, duty);
  } else {
    // Active brake / stop
    ledcWrite(pinFwd, 0);
    ledcWrite(pinRev, 0);
  }
}

void driveTank(int leftSpeed, int rightSpeed) {
  setMotorChannel(PIN_AIN1, PIN_AIN2, leftSpeed);
  setMotorChannel(PIN_BIN1, PIN_BIN2, rightSpeed);
}

// ==========================================
// 5. EMBEDDED MOBILE WEB UI (HTML/CSS/JS)
// ==========================================
static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>WaffleBot FPV</title>
  <style>
    * { box-sizing: border-box; user-select: none; -webkit-user-select: none; }
    body {
      margin: 0; background: #111; color: #fff; font-family: system-ui, sans-serif;
      display: flex; flex-direction: column; height: 100vh; overflow: hidden;
    }
    #header {
      display: flex; justify-content: space-between; align-items: center;
      padding: 8px 14px; background: #1c1c1e; border-bottom: 1px solid #333;
    }
    .btn {
      background: #2c2c2e; color: #fff; border: 1px solid #444;
      padding: 8px 14px; border-radius: 8px; font-size: 14px; font-weight: 600;
    }
    .btn.active { background: #f59e0b; color: #000; border-color: #f59e0b; }
    #video-wrap {
      flex: 1; display: flex; justify-content: center; align-items: center;
      background: #000; position: relative; overflow: hidden;
    }
    img#stream { width: 100%; height: 100%; object-fit: contain; }
    #controls {
      display: flex; justify-content: space-between; align-items: center;
      padding: 12px 24px 20px; background: #1c1c1e; height: 210px;
    }
    .track {
      width: 74px; height: 170px; background: #2c2c2e; border-radius: 37px;
      position: relative; border: 2px solid #444; touch-action: none;
    }
    .knob {
      width: 66px; height: 66px; background: #10b981; border-radius: 50%;
      position: absolute; left: 2px; top: 50px; pointer-events: none;
      box-shadow: 0 4px 10px rgba(0,0,0,0.5);
    }
    #center-info { text-align: center; font-size: 12px; color: #888; }
  </style>
</head>
<body>
  <div id="header">
    <strong>WAFFLEBOT</strong>
    <div>
      <button id="lightBtn" class="btn" onclick="toggleLight()">Light: OFF</button>
      <button class="btn" onclick="honk()">Horn</button>
    </div>
  </div>

  <div id="video-wrap">
    <img id="stream" src="">
  </div>

  <div id="controls">
    <div class="track" id="leftTrack"><div class="knob" id="leftKnob"></div></div>
    <div id="center-info">TANK DRIVE<br><br>WASD / Arrows<br>or Touch Sliders</div>
    <div class="track" id="rightTrack"><div class="knob" id="rightKnob"></div></div>
  </div>

  <script>
    document.getElementById('stream').src = `http://${window.location.hostname}:81/stream`;

    let leftVal = 0, rightVal = 0, lastSent = 0;

    function sendDrive(force = false) {
      const now = Date.now();
      if (!force && now - lastSent < 60) return;
      lastSent = now;
      fetch(`/drive?l=${leftVal}&r=${rightVal}`).catch(() => {});
    }

    function setupSlider(trackId, knobId, isLeft) {
      const track = document.getElementById(trackId);
      const knob = document.getElementById(knobId);
      const maxTravel = 50; // px from center

      function update(clientY) {
        const rect = track.getBoundingClientRect();
        const centerY = rect.top + rect.height / 2;
        let dy = Math.max(-maxTravel, Math.min(maxTravel, clientY - centerY));
        knob.style.top = `${50 + dy}px`;
        const pct = Math.round((-dy / maxTravel) * 100);
        if (isLeft) leftVal = pct; else rightVal = pct;
        sendDrive(false);
      }

      function reset() {
        knob.style.top = '50px';
        if (isLeft) leftVal = 0; else rightVal = 0;
        sendDrive(true);
      }

      track.addEventListener('touchstart', e => { e.preventDefault(); update(e.touches[0].clientY); });
      track.addEventListener('touchmove',  e => { e.preventDefault(); update(e.touches[0].clientY); });
      track.addEventListener('touchend',   e => { e.preventDefault(); reset(); });
    }

    setupSlider('leftTrack', 'leftKnob', true);
    setupSlider('rightTrack', 'rightKnob', false);

    function toggleLight() {
      fetch('/light').then(r => r.text()).then(state => {
        const btn = document.getElementById('lightBtn');
        btn.innerText = state === '1' ? 'Light: ON' : 'Light: OFF';
        btn.classList.toggle('active', state === '1');
      });
    }

    function honk() { fetch('/horn'); }

    // Desktop WASD / Arrow Key Support
    const keys = {};
    window.addEventListener('keydown', e => {
      if (keys[e.key]) return;
      keys[e.key] = true; updateKeys();
    });
    window.addEventListener('keyup', e => {
      delete keys[e.key]; updateKeys();
    });
    function updateKeys() {
      let fwd = (keys['w'] || keys['W'] || keys['ArrowUp']) ? 85 : 0;
      let rev = (keys['s'] || keys['S'] || keys['ArrowDown']) ? 85 : 0;
      let turn = ((keys['d'] || keys['D'] || keys['ArrowRight']) ? 70 : 0)
               - ((keys['a'] || keys['A'] || keys['ArrowLeft']) ? 70 : 0);
      let throttle = fwd - rev;
      leftVal  = Math.max(-100, Math.min(100, throttle + turn));
      rightVal = Math.max(-100, Math.min(100, throttle - turn));
      sendDrive(true);
    }
  </script>
</body>
</html>
)rawliteral";

// ==========================================
// 6. HTTP HANDLERS (UI, DRIVE, STREAM)
// ==========================================
static esp_err_t index_handler(httpd_req_t *req) {
  setStatusColor(0, 40, 0);  // Green when UI connected
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, INDEX_HTML, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t drive_handler(httpd_req_t *req) {
  char buf[32];
  if (httpd_req_get_url_query_str(req, buf, sizeof(buf)) == ESP_OK) {
    char param[8];
    int l = 0, r = 0;
    if (httpd_query_key_value(buf, "l", param, sizeof(param)) == ESP_OK) l = atoi(param);
    if (httpd_query_key_value(buf, "r", param, sizeof(param)) == ESP_OK) r = atoi(param);
    driveTank(l, r);
  }
  httpd_resp_send(req, "OK", 2);
  return ESP_OK;
}

static esp_err_t light_handler(httpd_req_t *req) {
  headlightState = !headlightState;
  digitalWrite(PIN_HEADLIGHT, headlightState ? HIGH : LOW);
  httpd_resp_send(req, headlightState ? "1" : "0", 1);
  return ESP_OK;
}

static esp_err_t horn_handler(httpd_req_t *req) {
  beep(2400, 90);
  beep(2900, 120);
  httpd_resp_send(req, "OK", 2);
  return ESP_OK;
}

// MJPEG Video Stream Handler (Port 81)
#define PART_BOUNDARY "123456789000000000000987654321"
static const char *STREAM_CONTENT_TYPE = "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;
static const char *STREAM_BOUNDARY = "\r\n--" PART_BOUNDARY "\r\n";
static const char *STREAM_PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

static esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t *fb = NULL;
  esp_err_t res = ESP_OK;
  char part_buf[64];

  res = httpd_resp_set_type(req, STREAM_CONTENT_TYPE);
  if (res != ESP_OK) return res;

  while (true) {
    fb = esp_camera_fb_get();
    if (!fb) {
      res = ESP_FAIL;
    } else {
      size_t hlen = snprintf(part_buf, 64, STREAM_PART, fb->len);

      res = httpd_resp_send_chunk(req, STREAM_BOUNDARY, strlen(STREAM_BOUNDARY));
      if (res == ESP_OK) res = httpd_resp_send_chunk(req, part_buf, hlen);
      if (res == ESP_OK) res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);
      esp_camera_fb_return(fb);
    }
    if (res != ESP_OK) break;
  }
  return res;
}
void startServers() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;
  httpd_uri_t index_uri = { "/", HTTP_GET, index_handler, NULL };
  httpd_uri_t drive_uri = { "/drive", HTTP_GET, drive_handler, NULL };
  httpd_uri_t light_uri = { "/light", HTTP_GET, light_handler, NULL };
  httpd_uri_t horn_uri = { "/horn", HTTP_GET, horn_handler, NULL };
  if (httpd_start(&control_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(control_httpd, &index_uri);
    httpd_register_uri_handler(control_httpd, &drive_uri);
    httpd_register_uri_handler(control_httpd, &light_uri);
    httpd_register_uri_handler(control_httpd, &horn_uri);
  }
  config.server_port = 81;
  config.ctrl_port += 1;
  httpd_uri_t stream_uri = { "/stream", HTTP_GET, stream_handler, NULL };
  if (httpd_start(&stream_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(stream_httpd, &stream_uri);
  }
}
// ==========================================
// 7. SETUP & LOOP
// ==========================================
void setup() {
  Serial.begin(115200);
  // Initialize Peripherals
  pinMode(PIN_HEADLIGHT, OUTPUT);
  digitalWrite(PIN_HEADLIGHT, LOW);
  pinMode(PIN_BUZZER, OUTPUT);
  rgb.begin();
  rgb.setBrightness(40);
  setStatusColor(0, 0, 40);  // Blue = Booting
  // Initialize Motor PWM Channels (ESP32 Arduino Core 3.x API)
  ledcAttach(PIN_AIN1, PWM_FREQ, PWM_RES);
  ledcAttach(PIN_AIN2, PWM_FREQ, PWM_RES);
  ledcAttach(PIN_BIN1, PWM_FREQ, PWM_RES);
  ledcAttach(PIN_BIN2, PWM_FREQ, PWM_RES);
  driveTank(0, 0);
  // Initialize OV2640 Camera
  camera_config_t cam;
  cam.ledc_channel = LEDC_CHANNEL_4;
  cam.ledc_timer = LEDC_TIMER_2;
  cam.pin_d0 = Y2_GPIO_NUM;
  cam.pin_d1 = Y3_GPIO_NUM;
  cam.pin_d2 = Y4_GPIO_NUM;
  cam.pin_d3 = Y5_GPIO_NUM;
  cam.pin_d4 = Y6_GPIO_NUM;
  cam.pin_d5 = Y7_GPIO_NUM;
  cam.pin_d6 = Y8_GPIO_NUM;
  cam.pin_d7 = Y9_GPIO_NUM;
  cam.pin_xclk = XCLK_GPIO_NUM;
  cam.pin_pclk = PCLK_GPIO_NUM;
  cam.pin_vsync = VSYNC_GPIO_NUM;
  cam.pin_href = HREF_GPIO_NUM;
  cam.pin_sccb_sda = SIOD_GPIO_NUM;
  cam.pin_sccb_scl = SIOC_GPIO_NUM;
  cam.pin_pwdn = PWDN_GPIO_NUM;
  cam.pin_reset = RESET_GPIO_NUM;
  cam.xclk_freq_hz = 20000000;
  cam.pixel_format = PIXFORMAT_JPEG;
  cam.frame_size = FRAMESIZE_VGA;  // 640x480 for fast, low-latency FPV
  cam.jpeg_quality = 14;           // 10-63 (lower = higher quality)
  cam.fb_count = 2;
  cam.fb_location = CAMERA_FB_IN_PSRAM;
  cam.grab_mode = CAMERA_GRAB_LATEST;
  if (esp_camera_init(&cam) != ESP_OK) {
    Serial.println("Camera init failed!");
    setStatusColor(50, 0, 0);  // Red = Camera error
    beep(400, 300);
    return;
  }
  // Flip vertically/horizontally if your camera mounts upside down
  sensor_t *s = esp_camera_sensor_get();
  s->set_vflip(s, 1);
  s->set_hmirror(s, 1);
  // Start Wi-Fi Access Point
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("AP IP Address: ");
  Serial.println(WiFi.softAPIP());  // Default: 192.168.4.1
  startServers();
  // Ready Chime!
  beep(1500, 80);
  beep(2000, 80);
  beep(2600, 120);
}
void loop() {
  delay(100);
}
