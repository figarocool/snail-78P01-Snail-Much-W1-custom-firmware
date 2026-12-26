# PSP Phone OS — custom firmware for the MUCH Snail W1 / 78P01 / 78Dian

**English** · [Italiano](README.it.md) · [简体中文](README.zh-CN.md)

A custom firmware that replaces Android 4.2.2 on the **MUCH Snail W1 / 78P01** (also
sold as 78Dian), the MediaTek MT6592 phone with console controls. It runs
**Linux 6.18.37** with its own **PSP-style interface**: a landscape XMB for games and
media, and a portrait phone mode for calls and messages.

<p align="center">
  <img src="docs/images/phone-front.jpg" height="420" alt="The 78P01 running a native game">
  <img src="docs/images/phone-home.png" height="420" alt="Phone mode">
</p>

| | |
|---|---|
| ![XMB](docs/images/xmb-game.png)<br>XMB, Game | ![Memory Stick](docs/images/xmb-memory-stick.png)<br>Games on the internal memory |
| ![System](docs/images/xmb-system-info.png)<br>System information | ![Video](docs/images/xmb-video.png)<br>Video |
| ![Browser](docs/images/browser.png)<br>Web browser | ![Linux](docs/images/phone-linux-boot.jpg)<br>First Linux boot on the phone |

## Download

Get the files from the [Releases](https://github.com/figarocool/snail-78P01-Snail-Much-W1-custom-firmware/releases) page:

| File | Use it for |
|---|---|
| `PSPPhone-…-SP-Flash-Tool.zip` | **First installation** from a PC, with the usual MediaTek SP Flash Tool v5 |
| `PSPPhone-update.PUP78` | **Updating** a phone that already runs this firmware, from its own menu |
| `SHA256SUMS.txt` | Checking the downloads |

> **Back up your phone first.** The phone's IMEI and radio calibration are stored in the
> Android data partition. Erase it without a backup and calls may never work again.
> Follow the [installation guide](docs/INSTALL.en.md) step by step.

## What it does

| Area | Status |
|---|---|
| Phone | Outgoing and incoming calls with audio, SMS sending and receiving: working on the phone. Phonebook, call log, profiles, ringtones, spam list |
| Mobile data | Automatic, with an APN list covering many operators worldwide (2G shown on the test phone) |
| Wi-Fi | Working: open, WPA and WPA2 networks, DHCP or static IP |
| PSP games | PPSSPP built in, launched directly from the XMB, with HOME and VSH menus |
| Other games | PS1 images, native PBPX games, small SDK included; GBA, SNES and NES emulators can be built from `games/` |
| Video and music | FFmpeg player, hardware video decoding, background music |
| Camera | Rear and front: preview, 2 MP photos, flash |
| Browser, offline maps | WebKit browser; Navit with OpenStreetMap maps, GPS |
| USB | Internal memory and microSD as PC drives, debug shell |
| Charging | While on or switched off, stops when full |
| Bluetooth | Starts and scans; pairing with headphones not confirmed yet |

**Good to know**
- This is a **beta**. The interface is currently in **Italian only**.
- The latest changes (side volume keys, 0–8 volume, power-off dialog) are checked in
  emulation only, not yet confirmed on the phone.
- It is made for the 78P01 only. **Do not install it on other phones**, even with an MT6592.
- No games or BIOS files are included.

## Documentation

- [Installation, backup and going back to Android](docs/INSTALL.en.md)
- [Technical documentation and building](docs/TECHNICAL.en.md)

## Licence

Copyright © 2026 figarocool. **Free on your own phones; commercial use is forbidden.**
Nobody may sell this firmware, sell phones with it installed or charge for installing it
without a written agreement. Anyone who does owes the author royalties. To ask for an
agreement, [open an issue](https://github.com/figarocool/snail-78P01-Snail-Much-W1-custom-firmware/issues)
**before** any commercial use. Full text in [LICENSE](LICENSE).

The licence covers the author's own work. The Linux kernel, PPSSPP and other third-party
parts keep their own licences: see [THIRD-PARTY.md](THIRD-PARTY.md).
