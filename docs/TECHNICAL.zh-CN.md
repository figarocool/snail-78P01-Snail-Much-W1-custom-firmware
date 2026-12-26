# 技术文档

[English](TECHNICAL.en.md) · [Italiano](TECHNICAL.it.md) · **简体中文**

项目介绍：[README](../README.zh-CN.md)。安装：[INSTALL.zh-CN.md](INSTALL.zh-CN.md)。

## 硬件

| 部件 | 说明 |
|---|---|
| SoC | 联发科 MT6592，8× Cortex-A7，Mali-450 MP4 GPU |
| PMIC | MT6322（音频编解码、RTC、稳压器），经 PMIC_WRAP 访问 |
| 屏幕 | FL11280 MIPI-DSI 720×1280；LK 保持开启的帧缓冲位于 `0xff300000`（RGB565） |
| 触摸 | FT5336（I2C） |
| 按键 | 十字键、✕ ○ □ △、L/R、START/SELECT、HOME 接 GPIO；摇杆接 AUXADC |
| 传感器 | MPU6050（旋转） |
| 充电 | FAN5405（I2C） |
| 音频 | MT6592 AFE + MT6322 编解码器 + GPIO 119 控制的外部功放 |
| 无线 | 内置 MD1 基带（CCCI/CCIF），MT6592 CONNSYS Wi-Fi |
| 启动 | 原厂 preloader 和 LK（未修改），联发科格式 boot.img |

## 架构

```
原厂 LK ──ATAG（命令行、启动模式）──► Linux 6.18.37（zImage + 附加 DTB）
                                          ├─ simpledrm ── fb0 ──► PSP 界面（PID 1，无 libc 的 C 程序）
                                          │        └──── KMS ───► PPSSPP（SDL2 kmsdrm + Mesa lima/kmsro）
                                          ├─ mt6592-afe（ALSA）─► DL1：游戏/应用   DL2：界面音效
                                          ├─ uinput ─────────────► 虚拟手柄 "78P01 PSP Pad"
                                          └─ mt6592_platform_subsys：GPU、MD1 基带、Wi-Fi、重启/关机
```

- `/`（boot.img 中的 initramfs）：界面程序 `init`（`ui/xmb_fb.c`），以 PID 1 运行。
- `/system`（ANDROID 分区，只读 ext4）：PPSSPP、armv7 musl 库、基带和 Wi-Fi 固件。
- `/persist`（APP 分区）：设置、联系人、应用数据、基带 NVRAM。
- 记忆棒：内部存储（USRDATA，FAT32）或 microSD。

## 组成部分

- **内核（`kernel/`）**：Linux 6.18.37 加 `kernel/patches/linux-6.18.37-78p01.patch`、配置和设备树。
  包括 GPU 上电、基带、Wi-Fi、与原厂一致的重启和关机、ALSA 驱动 `mt6592-afe` 以及相机驱动。
  解压程序把 LK 启动模式写入 `/chosen/mediatek,boot-mode`。
- **界面（`ui/`）**：PSP 风格 XMB、电话主屏、13 个主题、通讯录、通话、短信、文件管理、设置。
  `game_session.h` 把按键作为虚拟手柄传给游戏，并处理 HOME 和来电；`kpoc.h` 是关机充电画面。
- **PPSSPP（`emu/`）**：v1.20.4，针对 Cortex-A7 和 NEON 编译。补丁增加 kiosk 模式、显示交接和
  PSP 影片硬件解码。
- **视频和音频播放器**：用 FFmpeg 打开 AVI、MKV、MP4、WebM 等。MPEG-4/DivX 和 H.264（最高 1080p）
  使用硬件解码（`drivers/mt6592-vcodec`），其他编码由 CPU 解码。音频支持 MP3、FLAC、Ogg、Opus、
  AAC 等，以及标准 MIDI 0 和 1。
- **音频驱动**：根据原厂 3.4.39 内核和 `libaudio` 重建，说明见
  `drivers/audio-reverse/MT6592_78P01_AUDIO.md`。控制项：`Master Playback Volume`（0 = 静音，
  1–8）和 `Speaker Playback Switch`。
- **基带（`modem/`）**：由内核驱动内置 MD1。`tools/md1_fsd.c` 从 `/persist/nvram/md` 提供 NVRAM
  （IMEI 和校准）。双向语音通话和短信已在手机上测试。
- **GPS**：`gps_start.sh` 在 Bionic 链接器下运行联发科原厂组件，`mt6592_gps_compat.ko` 提供其所需
  接口，供 Navit 使用。
- **SDK（`sdk/`）**：用于原生 `PBPX` 游戏（供 XMB 启动的 ARM ELF），附带示例，包括相机示例。

## 编译

需要 x86_64 Linux，以及 clang/LLVM 18、`ld.lld-15`、cmake、ninja、python3、ffmpeg、genisoimage
和 `mkfs.ext4`。

1. **原厂固件**（不在仓库中）：将 Much 5.6.24 解压到 `firmware/`，system 文件系统解压到
   `work/much-system/`。
2. **内核**：
   ```sh
   tar xf linux-6.18.37.tar.xz && mv linux-6.18.37 kernel/src-6.18
   (cd kernel/src-6.18 && patch -p1 < ../patches/linux-6.18.37-78p01.patch)
   mkdir -p kernel/build-6.18 && cp kernel/config-6.18.37-78p01 kernel/build-6.18/.config
   make -C kernel/src-6.18 O=$PWD/kernel/build-6.18 ARCH=arm LLVM=/usr/lib/llvm-18/bin/ \
        LD=/usr/bin/ld.lld-15 HOSTLD=/usr/bin/ld.lld-15 olddefconfig zImage
   ```
   `build_firmware.py` 会自动重新编译并附加 DTB。
3. **armv7 sysroot 和 PPSSPP**：`python3 tools/make_sysroot.py && emu/build.sh`。
4. **镜像**：`python3 tools/build_firmware.py` 在 `release/` 中生成镜像和 PUP78。
5. **公开发布版**：`python3 tools/make_public_release.py 版本号` 在 `release/public/` 中生成 PUP78、
   SP Flash Tool ZIP 和 SHA-256 文件，不含第三方音效。

## 升级格式

**PUP78**：带有专用文件头、载荷哈希和 78P01 清单的文件，仅包含 BOOTIMG 和 ANDROID。安装程序检查
型号、内核、格式和哈希，保存回滚副本，先写 ANDROID 再写 BOOTIMG，并回读校验。如在此前中断，
下次启动会恢复备份；若恰好在写入 BOOTIMG 时中断，可能需要 SP Flash Tool 修复。

**仅升级驱动**：编译还会生成 `release/driver-update/DRIVERS`。将该文件夹复制到 `PSP/UPDATE/`，然后选择
**Impostazioni → Impostazioni del sistema → Aggiorna driver da Memory Stick**。旧模块保存在
`/persist/driver-update/previous`。

## USB 与远程控制

手机显示为一个 USB 设备（`1d6b:0104`），包含：运行 busybox shell 的串口
（`tools/usb_shell.py 'dmesg | tail -50'`）、内部存储和 microSD 磁盘（选择 *Connetti USB* 前为空），
以及带诊断报告的 `PSPDIAG` 光盘。

**Impostazioni → Rete → Schermo + comandi PC** 会在 `http://手机IP:8080` 提供实时画面和控制页面。
默认关闭，请仅在可信网络中开启。

## 离线地图

Navit 使用 OSM `.bin` 地图，固件中不包含。用 `tools/download_navit_maps.py` 下载后复制到 `MAPS`，
参见 [ui/maps/README.md](../ui/maps/README.md)。

## 相机

| 按键 | 功能 |
|---|---|
| X | 拍照（后置 1632×1224，前置 1600×1200） |
| SELECT | 切换后置/前置 |
| 左 / 右 | 旋转 180° |
| 上 | 镜像 |
| △ | 闪光灯关闭、手电筒、拍照闪光（仅后置） |
| ○ / HOME | 退出 |

照片保存为 `PICTURE/CAM_0001.bmp` 等。

## 测试

测试在 QEMU 中运行，无需手机。`ui/test` 下的测试共用一个编译目录，请勿同时运行。

| 命令 | 测试内容 | 预期结果 |
|---|---|---|
| `emu/test-qemu.sh` | PPSSPP 无界面，CPU/FPU/VFPU 测试 | `PPSSPP_QEMU_PASS` |
| `python3 emu/test/run.py` | 视频、HOME、恢复、侧键、音频 | `VIDEO_TEST_PASS` |
| `ui/test/run.sh` | 手柄、HOME、游戏中来电 | `GS_TEST_PASS` |
| `python3 ui/test/kpoc_test.py` | 关机充电、重启、关机 | `KPOC_TEST_PASS` |
| `modem/linux/prova-md1-stage.sh` | MD1 固件的复制与校验 | `MD1_STAGE_PASS` |

## 仓库结构

| 目录 | 内容 |
|---|---|
| `kernel/` | 补丁、配置、设备树 |
| `ui/` | 界面（PID 1）和测试 |
| `emu/`、`games/`、`apps/` | PPSSPP、其他模拟器和游戏、应用 |
| `sdk/` | 原生 PBPX 游戏 SDK |
| `tools/` | 镜像编译、sysroot、升级和 USB 工具 |
| `modem/`、`drivers/` | 基带、Wi-Fi、视频和 GPS 驱动，逆向工程笔记 |
| `release/` | SP Flash Tool 的 scatter 文件 |
