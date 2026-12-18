# WaffleBot
Ultra-low-profile (**<10.00000 mm total height**) 4WD tank-drive ESP32-S3 FPV rover built on a single **0.8 mm** hand-solderable PCB.

---

## Specifications
* **Total Height:** `<10.00000 mm` (defined by 7.0 mm O-ring tires; PCB thickness `0.8 mm`)
* **MCU:** `ESP32-S3-WROOM-1-N8R2` (8 MB Flash, 2 MB PSRAM, native USB-JTAG/Serial, 2.4 GHz Wi-Fi)
* **Camera:** OV2640 2 MP (24-pin, 0.5 mm FPC, 160° wide-angle)
* **Drive:** 4× 6 mm planetary gearmotors (Level 2, 1:26, 1200 RPM @ 3V) wired in 2-channel parallel skid-steer via `DRV8833PWP`
* **Power:** 1S `3.7V 320mAh` LiPo (`402535`, 4.3 mm thick) recessed in center PCB cutout, onboard `TP4056` USB-C charging (`~250 mA`), `ME6211` 3.3V LDO, `SW3` power cutoff switch
* **Peripherals:** 3 mm white THT headlight (`D2`), `WS2812B-5050` addressable RGB status LED (`D3`), `MLT-5020` SMD piezo buzzer (`BZ1`)
* **Minimum IC Pitch:** `0.65 mm` (`DRV8833PWP` HTSSOP-16); all passives `0805`


<img width="989" height="586" alt="image" src="https://github.com/user-attachments/assets/658dd13b-ae75-4669-a5c5-f2f593dafcf3" />



---

## Hardware & Bill of Materials (BOM)

### LCSC Electronic Components

| Ref | Part | Value / Model | Package | LCSC # | Qty |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `U1` | ESP32-S3 Module | `ESP32-S3-WROOM-1-N8R2` | SMD Castellated (1.27 mm) | `C2913204` | 1 |
| `U2` | Dual H-Bridge Driver | `DRV8833PWPR` | HTSSOP-16 (0.65 mm) | `C50506` | 1 |
| `U3` | 3.3V 500mA LDO | `ME6211C33M5G-N` | SOT-23-5 | `C82942` | 1 |
| `U4` | 1S LiPo Charger | `TP4056` | ESOP-8 | `C16581` | 1 |
| `J1` | Camera FPC Socket | `FPC-05F-24PH20` (Bottom Contact) | 24-Pin 0.5 mm | `C2856805` | 1 |
| `J2` | USB-C Receptacle | 16-Pin USB 2.0 Type-C | SMD Mid/Top | `C2765186` | 1 |
| `Q1` | N-Channel MOSFET | `2N7002` | SOT-23 | `C8545` | 1 |
| `D1` | Charge Indicator LED | Red LED | `0805` | `C84256` | 1 |
| `D3` | Addressable RGB LED | `WS2812B` | `5050` PLCC-4 | `C114586` | 1 |
| `BZ1` | Passive Magnetic Buzzer | `MLT-5020` | SMD 5.0 × 5.0 × 2.0 mm | `C94597` | 1 |
| `SW1, SW2` | Reset (`EN`) & `BOOT` | 2-Pin Tactile Switch | SMD 3 × 6 × 2.5 mm | `C318884` | 2 |
| `SW3` | Main Power Switch | `MSK-12C02` SPDT Slide Switch | SMD | `C431540` | 1 |
| `C1, C2` | Motor Bulk Caps | `22µF` 10V MLCC | `0805` | `C45783` | 2 |
| `C3–C6` | Power Bulk Caps | `10µF` 10V MLCC | `0805` | `C15850` | 4 |
| `C7–C11, C14` | Decoupling Caps | `0.1µF` 16V MLCC | `0805` | `C49678` | 6 |
| `C12` | `DRV8833 VINT` Cap | `2.2µF` 10V MLCC | `0805` | `C49217` | 1 |
| `C13` | `DRV8833 VCP` Cap | `10nF` (`0.01µF`) 16V MLCC | `0805` | `C57112` | 1 |
| `C9` | `EN` Delay Cap | `1µF` 16V MLCC | `0805` | `C28323` | 1 |
| `R1, R2, R5` | Pull-up Resistors | `10kΩ` | `0805` | `C17414` | 3 |
| `R3` | `TP4056 PROG` Resistor | `4.7kΩ` (`~250 mA` charge) | `0805` | `C17673` | 1 |
| `R4, R11` | LED / Gate Resistors | `1kΩ` | `0805` | `C17513` | 2 |
| `R6, R7` | USB-C `CC1/CC2` | `5.1kΩ` | `0805` | `C27834` | 2 |
| `R8, R9` | USB `D+/D-` Damping | `22Ω` | `0805` | `C17561` | 2 |
| `R10` | Headlight Resistor | `100Ω` | `0805` | `C17408` | 1 |

### Off-Board Mechanical & Optical Parts

| Part | Specification | Qty |
| :--- | :--- | :--- |
| **Motors** | Ymiko 6 mm Planetary Gearmotor, 3V DC, Level 2 (`1:26`, 1200 RPM, 2 mm D-shaft) | 4 |
| **Tires** | FKM Metric O-Rings: `7.0 mm OD × 2.0 mm ID × 2.5 mm Width` | 4 |
| **Camera** | OV2640 24-Pin 0.5 mm Pitch Module, 160° Wide-Angle, ~75 mm Flex Cable | 1 |
| **Battery** | EEMB `402535` 3.7V 320mAh 1S LiPo Pouch with PCM (`4.3 × 25.5 × 36 mm`) | 1 |
| **Headlight (`D2`)** | 3 mm Round White THT LED (leads bent 90° horizontal) | 1 |

---

## GPIO Pinout (`ESP32-S3-WROOM-1`)

### Drive & Peripherals
<img width="3508" height="2480" alt="image" src="https://github.com/user-attachments/assets/11d4d949-4e8f-4e0a-b30b-0bba917df6a3" />

| ESP32-S3 Pin | GPIO | Net | Function |
| :--- | :--- | :--- | :--- |
| `39` | `IO1` | `AIN1` | Left Motors Forward/PWM (`DRV8833 Pin 16`) |
| `38` | `IO2` | `AIN2` | Left Motors Reverse/PWM (`DRV8833 Pin 15`) |
| `35` | `IO42` | `BIN1` | Right Motors Forward/PWM (`DRV8833 Pin 9`) |
| `34` | `IO41` | `BIN2` | Right Motors Reverse/PWM (`DRV8833 Pin 10`) |
| `16` | `IO13` | `LED_HEAD` | White THT Headlight (`D2` via `100Ω`) |
| `22` | `IO14` | `RGB_DIN` | `WS2812B` Data In (`D3 Pin 4`) |
| `23` | `IO21` | `BUZZ_EN` | Piezo Buzzer Gate (`Q1` via `1kΩ`) |
| `13` | `IO19` | `USB_DN` | Native USB `D-` (via `22Ω`) |
| `14` | `IO20` | `USB_DP` | Native USB `D+` (via `22Ω`) |

### OV2640 Camera Interface (`J1` 24-Pin FPC)

| ESP32-S3 Pin | GPIO | OV2640 Signal | `J1` FPC Pin |
| :--- | :--- | :--- | :--- |
| `4` | `IO4` | `SIOD` (SDA) | `3` |
| `5` | `IO5` | `SIOC` (SCL) | `5` |
| `6` | `IO6` | `VSYNC` | `7` |
| `7` | `IO7` | `HREF` | `9` |
| `8` | `IO15` | `Y9` (D7) | `12` |
| `9` | `IO16` | `XCLK` | `13` |
| `10` | `IO17` | `Y8` (D6) | `15` |
| `11` | `IO18` | `Y7` (D5) | `17` |
| `12` | `IO8` | `PCLK` | `18` |
| `15` | `IO3` | `Y6` (D4) | `19` |
| `17` | `IO9` | `Y2` (D0) | `20` |
| `18` | `IO10` | `Y5` (D3) | `22` |
| `19` | `IO11` | `Y3` (D1) | `23` |
| `20` | `IO12` | `Y4` (D2) | `24` |

*Hardware-strapped camera pins:* `RESET` (`J1 Pin 6`) pulled to `3V3` via `10kΩ` (`R5`); `PWDN` (`J1 Pin 8`) tied to `GND`.

---

## PCB Fabrication & Assembly Notes

### JLCPCB Order Settings
* **Layers:** 2 (`F.Cu`, `B.Cu`)
* **PCB Thickness:** **`0.8 mm`**
* **Minimum Drill / Via:** `0.20 mm` (for `U1`, `U2`, `U4` thermal vias)
* **Surface Finish:** HASL (Lead-Free) or ENIG

### Mechanical Cutouts (`Edge.Cuts`)
* **Center Battery Bay:** `26.5 mm × 38.0 mm` (retains `402535` LiPo flush with Kapton tape across bottom)
* **4× Motor Pockets:** `6.3 mm × 20.0 mm` (motors strapped with tinned copper wire across flanking `GND` pads)
* **4× Wheel Wells:** `8.0 mm × 3.8 mm` (clearance for `7.0 mm × 2.5 mm` O-rings)


<img width="379" height="416" alt="image" src="https://github.com/user-attachments/assets/c84db62a-c298-45fa-a7c2-3541d8acbd3c" />


### Instructions/Tips
* **Thermal Pads (`U1`, `U2`, `U4`):** Solder from `B.Cu` through the plated thermal vias using flux and a chisel tip.
* **O-Ring Tires:** Apply a pinpoint drop of CA glue to the 2 mm D-shaft (away from the gearbox bearing) before sliding on the `7 mm × 2 mm × 2.5 mm` O-ring.
* **First Flash:** Hold `BOOT` (`SW2`), tap `EN` (`SW1`), release `BOOT` to enumerate native ESP32-S3 USB CDC/JTAG port. Enable **OPI/QSPI PSRAM** (`2MB PSRAM`) in board settings.
* **Motor PWM Limit:** Cap normal drive duty cycle at **60%–75%** (`~2.5V–3.0V` RMS) to protect the 3.0V-rated Level 2 gearboxes from over-voltage on a fully charged 4.2V LiPo.




Credits
Thanks to Hack Club for sponsoring this project!
OHHH MY GOSH THAT TOOK SO LONG TO WRITE I NEED A LIFE
