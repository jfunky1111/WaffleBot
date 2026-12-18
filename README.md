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


## Bill of Materials (BOM)

Full itemized CSV available in [`BOM.csv`](./BOM.csv) (**Total including shipping & tax: `$161.20`**).

| Part | Type | Vendor | Qty | Unit (USD) | Total (USD) | Notes |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| [Custom PCB Fabrication + Economic PCBA](https://jlcpcb.com) | PCB | JLCPCB | 5 | `$4.56` | `$22.80` | 0.8 mm 2-layer FR4 + top-side PCBA for 24-pin FPC & USB-C |
| JLCPCB Shipping | Shipping | JLCPCB | 1 | `$12.71` | `$12.71` | Combined PCB + PCBA shipping to Edinburg, VA |
| [LCSC Electronic Components (23-Line BOM)](https://lcsc.com) | Part | LCSC | 1 | `$32.16` | `$32.16` | `ESP32-S3-WROOM-1-N16R8`, `DRV8833PWPR`, `ME6211`, `TP4056`, `WS2812B`, `MLT-5020`, `2N7002`, switches, LEDs, `0805` R/C passives (w/ spares) |
| LCSC Shipping | Shipping | LCSC | 1 | `$9.98` | `$9.98` | Global Direct Standard Line to Edinburg, VA 22824 |
| [6mm Planetary Gearmotor (Level 2)](https://amazon.com) | Part | Amazon | 4 | `$10.37` | `$41.48` | Ymiko 6 mm 3V DC metal reduction motor (`1:26`, 1200 RPM, 2 mm D-shaft) |
| [FKM O-Ring Tires (50-Pack)](https://amazon.com) | Part | Amazon | 1 | `$5.99` | `$5.99` | DEFANEX `7 mm OD × 2 mm ID × 2.5 mm W` green fluorine rubber O-rings |
| [OV2640 Camera Module (2-Pack)](https://amazon.com) | Part | Amazon | 1 | `$22.99` | `$22.99` | Aideepen 24-pin 0.5 mm FPC, 160° wide-angle 2 MP sensor |
| [1S 3.7V 320mAh LiPo Battery](https://amazon.com) | Part | Amazon | 1 | `$8.99` | `$8.99` | EEMB `402535` pouch battery with PCM (`4.3 × 25.5 × 36 mm`) |
| Amazon Shipping & Tax | Tax or fee | Amazon | 1 | `$4.10` | `$4.10` | Free shipping + estimated Virginia sales tax |
| **Total** | **—** | **All Vendors** | **—** | **—** | **`$161.20`** | **Complete Tier 2 project total** |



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
