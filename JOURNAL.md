---
title: "Wafflebot"
github: "https://github.com/jfunky1111/WaffleBot"
description: "A tiny, low-profile spy-type robot for going under loose doors. Also a really cool drift racer. So tiny that it uses O-rings for wheels. Total height: 8 mm"
created_at: "2026-12-18"
total_time: "13h 30m"
---

# December 18, 2026: Added basic chip components and decided on plan
<!-- fabricate:entry 6748 -->

During this time, I placed some basic chips on the schematic and decided on some key Amazon parts.
CHips: DRV8833PWP, ESP32-S3-WROOM-1, ME6211C33M5, TP4056

Amazon parts: 
![](https://fabricate.hackclub-assets.com/4704d1be1ec4e3da59ef7370102497873bd19db1a3bc490baf14ed53a1e2762c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/602db24244b0dd011f83b34090b6759c5215b24286fee5c73a9bef9d84f33ad8/image-png/image.png)

**Total time spent: 2h**

# December 18, 2026 (entry 2): Finished schematic
<!-- fabricate:entry 6782 -->

Connected everything in the schematic. I get better at this every time. This time, I found the press-Enter-to-do-multiple-labels feature, and that made the FPC connector and ESP32 very quick. However, it took a long time to look up the camera pinout chart.

![](https://fabricate.hackclub-assets.com/304f4763ad55f2c5f3cb400751cdce0893ca3d56b599ac71f95b4fd1ca44904b/image-png/Screenshot%202026-12-18%20130746.png)
![](https://fabricate.hackclub-assets.com/5432b343c43f026083a7b38f851f26ed3486196172c55eab65dac393a64f5851/image-png/Screenshot%202026-12-18%20130739.png)
![](https://fabricate.hackclub-assets.com/42073ab32741ce499869292b86d03cd5e42eff983ca1e5ee283d8cc5aac71697/image-png/Screenshot%202026-12-18%20130726.png)
![](https://fabricate.hackclub-assets.com/342b71e9fc27393b6fc294313511d87941dd253594fdead3986571faad40ddca/image-png/Screenshot%202026-12-18%20130712.png)
![](https://fabricate.hackclub-assets.com/105bbe5beeffe1a2e2ddafa3d2079c576cde84860fd2abeb94fd88100751f3a4/image-png/Screenshot%202026-12-18%20130515.png)
![](https://fabricate.hackclub-assets.com/5efc54d8e73e60b57846191ff6f581c1f52180c61510598496257d2e289f3177/image-png/Screenshot%202026-12-18%20130507.png)

**Total time spent: 4h**

# December 18, 2026 (entry 3): Finished and routed PCB
<!-- fabricate:entry 6793 -->

During this time, I routed and placed all the components on the PCB. I also made divots for the camera and for the motors on the sides. It will be 4-wheel drive with tank-like steering. I am aiming for under 10 mm, so I had to place everything only on the top side, which made it more difficult.

![](https://fabricate.hackclub-assets.com/948eb7c6d5b4da13810439f12076bc8f607641b1e3a18f973c9bf9a7e752f0cc/image-png/Screenshot%202026-12-18%20143132.png)
![](https://fabricate.hackclub-assets.com/1d932e8806de8a3c794d0ecab495a9fc8de96e5dacc8369c6156b09284b8cd0e/image-png/Screenshot%202026-12-18%20143122.png)
![](https://fabricate.hackclub-assets.com/25c7fbb554f185dfc4eb98c96351efdeb2473fe2c9d3d78afa5c18be078eca4d/image-png/Screenshot%202026-12-18%20143110.png)

**Total time spent: 3h**

# December 18, 2026 (entry 4): Added RGB led and buzzer
<!-- fabricate:entry 6808 -->

There was too much empty space on the board, so I felt the need to add a buzzer, a transistor to drive it, and an RGB LED to the board. They have been added. Then, I did some DRC stuff, and the whole board is awesome! Now I will go to LCSC, JLC, and Amazon to look at prices.
![](https://fabricate.hackclub-assets.com/3b0c2fa2423fa7898dcb50d573a793489ad7138110ce9de7c5482a5cea1c5c1f/image-png/image.png)
![](https://fabricate.hackclub-assets.com/f56638c6a5862c54b8b32abc0bc1b51a07bc17045dc27c6b12a0bb3714765074/image-png/image.png)

**Total time spent: 1h**

# December 18, 2026 (entry 5): Wrote Readme
<!-- fabricate:entry 6810 -->

During this time (Spanish class), I wrote the README. Since I was bored and had nothing to do, I went way overboard on this and typed my life out. You can see with the little note I left at the bottom of the file...

![](https://fabricate.hackclub-assets.com/c577d330bb5d141a84b693839d7d701d14709dd42ebb30feb897ce4bbc302ae4/image-png/image.png)

**Total time spent: 1h 30m**

# December 18, 2026 (entry 6): Wrote some basic code
<!-- fabricate:entry 6824 -->

Wrote code. This includes a webpage that has control over everything, including the peripherals and motors, and it lets you see the camera. I think I got the camera pins right, but I won't know until I get the parts.
![](https://fabricate.hackclub-assets.com/3299e730c0a0a4965978b73370a90f1c0481fa1a6644120c5c8574facd257531/image-png/image.png)

**Total time spent: 2h**
