# PSP Phone OS — MUCH Snail W1 / 78P01 / 78点 自定义固件

[English](README.md) · [Italiano](README.it.md) · **简体中文**

本固件用于替换 **MUCH Snail W1 / 78P01**（又名 78Dian / 78点）上的 Android 4.2.2。这是一款
采用联发科 MT6592、带游戏机按键的手机。固件运行 **Linux 6.18.37**，并配有自行开发的
**PSP 风格界面**：横屏 XMB 用于游戏和媒体，竖屏电话模式用于通话和短信。

<p align="center">
  <img src="docs/images/phone-front.jpg" height="420" alt="78P01 正在运行原生游戏">
  <img src="docs/images/phone-home.png" height="420" alt="电话模式">
</p>

| | |
|---|---|
| ![XMB](docs/images/xmb-game.png)<br>XMB：游戏 | ![Memory Stick](docs/images/xmb-memory-stick.png)<br>内部存储中的游戏 |
| ![System](docs/images/xmb-system-info.png)<br>系统信息 | ![Video](docs/images/xmb-video.png)<br>视频 |
| ![Browser](docs/images/browser.png)<br>网页浏览器 | ![Linux](docs/images/phone-linux-boot.jpg)<br>手机首次启动 Linux |

## 下载

请在 [Releases](https://github.com/figarocool/snail-78P01-Snail-Much-W1-custom-firmware/releases) 页面下载：

| 文件 | 用途 |
|---|---|
| `PSPPhone-…-SP-Flash-Tool.zip` | **首次安装**：在电脑上使用联发科常用的 SP Flash Tool v5 刷入 |
| `PSPPhone-update.PUP78` | **升级**：手机已安装本固件时，从手机菜单中升级 |
| `SHA256SUMS.txt` | 校验下载的文件 |

> **请先备份手机。** IMEI 和射频校准数据保存在 Android 数据分区中。未备份就清除该分区，
> 通话功能可能永久失效。请严格按照[安装指南](docs/INSTALL.zh-CN.md)逐步操作。

## 功能

| 部分 | 状态 |
|---|---|
| 电话 | 拨打和接听（含语音）、收发短信：已在手机上正常工作。通讯录、通话记录、情景模式、铃声、骚扰号码列表 |
| 移动数据 | 自动连接，内置全球众多运营商的 APN 列表（测试手机显示为 2G） |
| Wi-Fi | 正常工作：开放、WPA、WPA2 网络，DHCP 或静态 IP |
| PSP 游戏 | 内置 PPSSPP，从 XMB 直接启动，带 HOME 和 VSH 菜单 |
| 其他游戏 | PS1 镜像、原生 PBPX 游戏，附带小型 SDK；GBA、SNES、NES 模拟器可从 `games/` 编译 |
| 视频和音乐 | FFmpeg 播放器、硬件视频解码、后台播放音乐 |
| 相机 | 后置和前置：预览、200 万像素拍照、闪光灯 |
| 浏览器和离线地图 | WebKit 浏览器；Navit 配合 OpenStreetMap 地图，GPS |
| USB | 内部存储和 microSD 可作为电脑磁盘，提供调试 shell |
| 充电 | 开机和关机均可充电，充满后停止 |
| 蓝牙 | 可以开启和搜索；与耳机配对尚未确认 |

**注意事项**
- 目前为**测试版**，界面暂时**只有意大利语**。
- 最新改动（侧面音量键、0–8 级音量、关机确认）仅在模拟器中测试过，尚未在手机上确认。
- 仅适用于 78P01。**请勿刷入其他手机**，即使同为 MT6592。
- 不包含任何游戏或 BIOS。

## 文档

- [安装、备份与恢复 Android](docs/INSTALL.zh-CN.md)
- [技术文档与编译](docs/TECHNICAL.zh-CN.md)

## 许可

Copyright © 2026 figarocool。**在自己的手机上免费使用；禁止商业使用。** 未签订书面协议，
任何人不得出售本固件、出售预装本固件的手机，或收费代刷。违者须向作者支付版税。如需商业
授权，请在使用**之前**[提交 issue](https://github.com/figarocool/snail-78P01-Snail-Much-W1-custom-firmware/issues)
联系作者。全文见 [LICENSE](LICENSE)。

本许可仅适用于作者本人的作品。Linux 内核、PPSSPP 及其他第三方组件保留各自的许可，
见 [THIRD-PARTY.md](THIRD-PARTY.md)。
