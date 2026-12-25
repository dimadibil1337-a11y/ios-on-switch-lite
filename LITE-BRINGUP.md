# Switch Lite (Hoag) experimental bring-up

This fork is an experiment based on Bruno St John's OLED project. **No Lite iPadOS installer or playable games are available yet.** The original OLED-only installation instructions do not apply to a Lite.

Physically confirmed on an InnoLux 2J055IA-27A (panel ID 0x1020) Switch Lite: the donor ATF/U-Boot runs, the inherited framebuffer contract matches, and a loader copied and checked the unprelinked XNU image and boot arguments in RAM. The diagnostic deliberately halted before executing XNU.

Current source changes:
- A separate Apple DeviceTree board profile for Hoag/VALI. OLED remains the default; the actual Lite boot packaging is not switched on yet.
- An inherited PWM0 backlight branch for panel 0x1020, preserving the initial output mode. No OLED DSI commands on the LCD branch, no cold panel initialization, no deep sleep.
- A conservative Hoag thermal profile, using the official VALI device tree sensor coefficients and earlier cooling thresholds. CPU performance boosting and EMC reconfiguration are not enabled for that profile. The OLED PMIC and charger programming are not used for Hoag.
- Host-only arithmetic validation; no claim that kernel, backlight control, sleep, charging, SD, GPU, touch or game compatibility have been verified on Lite.

A CI run compiles the modified **unprelinked XNU kernel** with the upstream Xcode toolchain. A successful build is not permission to boot, install, repartition or publish a complete OS. Apple's software, signing and account requirements are outside this hardware-port work. The upstream GPL-2.0-only project and component licenses remain in effect.

Board reference: official LineageOS 22.2 nx_tab December 20, 2026 nx-plat.dtimg (SHA256 21a8355afb7c13580e12ec858eaadd37357a13a5c1f6407269acfb83f39d887c, VALI DTB SHA256 cc52da172ac544195cfa89857efdf9d2809fd2c750b9e36c3c268b485c223210). No binary firmware or Apple IPSW is added to this branch.
