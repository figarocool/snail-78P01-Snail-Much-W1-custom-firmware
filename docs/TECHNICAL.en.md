# Technical documentation

**English** · [Italiano](TECHNICAL.it.md) · [简体中文](TECHNICAL.zh-CN.md)

Project overview: [README](../README.md). Installation: [INSTALL.en.md](INSTALL.en.md).

## Hardware

| Part | Detail |
|---|---|
| SoC | MediaTek MT6592, 8× Cortex-A7, Mali-450 MP4 GPU |
| PMIC | MT6322 (audio codec, RTC, regulators) through PMIC_WRAP |
| Display | FL11280 MIPI-DSI 720×1280; framebuffer left on by LK at `0xff300000` (RGB565) |
| Touch | FT5336 (I2C) |
| Controls | D-pad, ✕ ○ □ △, L/R, START/SELECT and HOME on GPIO; analogue stick on AUXADC |
| Sensors | MPU6050 (rotation) |
| Charger | FAN5405 (I2C) |
| Audio | MT6592 AFE + MT6322 codec + external amplifier on GPIO 119 |
| Radio | Internal MD1 modem (CCCI/CCIF), MT6592 CONNSYS Wi-Fi |
| Boot | Stock preloader and LK (unchanged), MediaTek-format boot.img |

## Architecture

```
stock LK ──ATAG (cmdline, boot mode)──► Linux 6.18.37 (zImage + appended DTB)
                                          ├─ simpledrm ── fb0 ──► PSP interface (PID 1, freestanding C)
                                          │        └──── KMS ───► PPSSPP (SDL2 kmsdrm + Mesa lima/kmsro)
                                          ├─ mt6592-afe (ALSA) ─► DL1: games/apps   DL2: interface sounds
                                          ├─ uinput ─────────────► virtual gamepad "78P01 PSP Pad"
                                          └─ mt6592_platform_subsys: GPU, MD1 modem, Wi-Fi, reboot/power-off
```

- `/` (initramfs in boot.img): the interface `init`, written in C without libc
  (`ui/xmb_fb.c`), running as PID 1.
- `/system` (ANDROID partition, read-only ext4): PPSSPP, armv7 musl libraries, radio and Wi-Fi firmware.
- `/persist` (APP partition): settings, contacts, app data, modem NVRAM.
- Memory stick: internal memory (USRDATA, FAT32) or microSD.

## Components

- **Kernel (`kernel/`)**: Linux 6.18.37 plus `kernel/patches/linux-6.18.37-78p01.patch`,
  configuration and device tree. Includes GPU power-on, modem, Wi-Fi, stock-like reboot and
  power-off, the ALSA driver `mt6592-afe` and the camera driver. The decompressor passes the
  LK boot mode on as `/chosen/mediatek,boot-mode`.
- **Interface (`ui/`)**: PSP-style XMB, phone home, 13 themes, phonebook, calls, SMS, file
  manager, settings. `game_session.h` sends the controls to games as a virtual gamepad and
  handles HOME and incoming calls; `kpoc.h` is the switched-off charging screen.
- **PPSSPP (`emu/`)**: v1.20.4 for Cortex-A7 with NEON. The patches add kiosk mode, display
  hand-over and hardware decoding of PSP movies.
- **Video and audio players**: FFmpeg opens AVI, MKV, MP4, WebM and others. MPEG-4/DivX and
  H.264 up to 1080p use the hardware decoder (`drivers/mt6592-vcodec`); other codecs use the
  CPU. Audio: MP3, FLAC, Ogg, Opus, AAC and more, plus standard MIDI 0 and 1.
- **Audio driver**: rebuilt from the stock 3.4.39 kernel and `libaudio`; notes in
  `drivers/audio-reverse/MT6592_78P01_AUDIO.md`. Controls: `Master Playback Volume`
  (0 = mute, 1–8) and `Speaker Playback Switch`.
- **Modem (`modem/`)**: internal MD1 driven by the kernel. `tools/md1_fsd.c` serves its NVRAM
  from `/persist/nvram/md` (IMEI and calibration). Calls with two-way audio and SMS tested on
  the phone.
- **GPS**: `gps_start.sh` runs the stock MediaTek components under their Bionic linker;
  `mt6592_gps_compat.ko` provides the interfaces they expect. Used by Navit.
- **SDK (`sdk/`)**: native `PBPX` games (ARM ELF for the XMB) with examples, including camera use.

## Building

You need x86_64 Linux with clang/LLVM 18, `ld.lld-15`, cmake, ninja, python3, ffmpeg,
genisoimage and `mkfs.ext4`.

1. **Stock firmware** (not in the repository): extract Much 5.6.24 into `firmware/` and its
   system filesystem into `work/much-system/`.
2. **Kernel**:
   ```sh
   tar xf linux-6.18.37.tar.xz && mv linux-6.18.37 kernel/src-6.18
   (cd kernel/src-6.18 && patch -p1 < ../patches/linux-6.18.37-78p01.patch)
   mkdir -p kernel/build-6.18 && cp kernel/config-6.18.37-78p01 kernel/build-6.18/.config
   make -C kernel/src-6.18 O=$PWD/kernel/build-6.18 ARCH=arm LLVM=/usr/lib/llvm-18/bin/ \
        LD=/usr/bin/ld.lld-15 HOSTLD=/usr/bin/ld.lld-15 olddefconfig zImage
   ```
   `build_firmware.py` rebuilds and appends the DTB automatically.
3. **armv7 sysroot and PPSSPP**: `python3 tools/make_sysroot.py && emu/build.sh`.
4. **Images**: `python3 tools/build_firmware.py` writes the images and the PUP78 to `release/`.
5. **Public release**: `python3 tools/make_public_release.py VERSION` writes the PUP78, the
   SP Flash Tool ZIP and the SHA-256 file to `release/public/`, without third-party sounds.

## Update formats

**PUP78**: a file with its own header, payload hash and a manifest for the 78P01. It holds only
BOOTIMG and ANDROID. The installer checks model, kernel, format and hashes, saves a rollback
copy, writes ANDROID and then BOOTIMG, and reads the data back. If it is interrupted earlier,
the next boot restores the backup; an interruption while BOOTIMG itself is being written may
need SP Flash Tool.

**Drivers only**: the build also creates `release/driver-update/DRIVERS`. Copy that folder to
`PSP/UPDATE/`, then choose **Impostazioni → Impostazioni del sistema → Aggiorna driver da
Memory Stick**. The previous modules are kept in `/persist/driver-update/previous`.

## USB and remote control

The phone shows up as one USB device (`1d6b:0104`) with a serial port running a busybox shell
(`tools/usb_shell.py 'dmesg | tail -50'`), the internal memory and microSD as disks (empty until
you choose *Connetti USB*), and a `PSPDIAG` CD with the diagnostic report.

**Impostazioni → Rete → Schermo + comandi PC** starts a page at `http://PHONE-IP:8080` with the
live screen and controls. It is off by default: turn it on only on networks you trust.

## Offline maps

Navit uses OSM `.bin` maps, which are not included. Download them with
`tools/download_navit_maps.py` and copy them to `MAPS`: see [ui/maps/README.md](../ui/maps/README.md).

## Camera

| Button | Function |
|---|---|
| X | Takes a photo (1632×1224 rear, 1600×1200 front) |
| SELECT | Switches between rear and front |
| LEFT / RIGHT | Rotates by 180° |
| UP | Mirror |
| TRIANGLE | Flash off, torch, flash on shot (rear only) |
| CIRCLE / HOME | Exits |

Photos are saved to `PICTURE/CAM_0001.bmp` and so on.

## Tests

They run in QEMU, without the phone. Do not run the `ui/test` ones at the same time: they share
a build folder.

| Command | What it checks | Expected |
|---|---|---|
| `emu/test-qemu.sh` | PPSSPP headless, CPU/FPU/VFPU tests | `PPSSPP_QEMU_PASS` |
| `python3 emu/test/run.py` | video, HOME, resume, side keys, audio | `VIDEO_TEST_PASS` |
| `ui/test/run.sh` | gamepad, HOME, incoming call during a game | `GS_TEST_PASS` |
| `python3 ui/test/kpoc_test.py` | switched-off charging, reboot, power-off | `KPOC_TEST_PASS` |
| `modem/linux/prova-md1-stage.sh` | copy and check of the MD1 firmware | `MD1_STAGE_PASS` |

## Repository layout

| Folder | Content |
|---|---|
| `kernel/` | patch, configuration, device tree |
| `ui/` | interface (PID 1) and tests |
| `emu/`, `games/`, `apps/` | PPSSPP, other emulators and games, apps |
| `sdk/` | SDK for native PBPX games |
| `tools/` | image building, sysroot, update and USB tools |
| `modem/`, `drivers/` | modem, Wi-Fi, video and GPS drivers, reverse-engineering notes |
| `release/` | scatter file for SP Flash Tool |
