# 安装指南

[English](INSTALL.en.md) · [Italiano](INSTALL.it.md) · **简体中文**

**仅适用于 MUCH Snail W1 / 78P01 / 78点。** 风险自负。本流程来自作者自己的手机，尚未在第二台
手机上验证，因此请务必先备份。

## 准备

- 装有 **SP Flash Tool v5** 的电脑（Windows 或 Linux）；Windows 还需安装联发科 VCOM/preloader 驱动
- USB 数据线，电池电量至少 50%
- 从 Releases 页面下载 `PSPPhone-…-SP-Flash-Tool.zip` 并解压到一个文件夹
- 如果以后想恢复 Android，请准备手机的原厂固件

## 1. 完整备份（请勿跳过）

IMEI 和射频校准数据位于 Android 的 `/data/nvram`，即 **USRDATA** 分区内。

1. 在 SP Flash Tool 中加载 `MT6592_PSP_Phone_scatter.txt`，打开 **Readback（回读）** 页。
2. 添加一项：区域 `EMMC_USER`，起始 `0x0`，长度 `0x3AA300000`。它包含直到 USRDATA 末尾的
   全部内容，约 15.7 GB。
3. 点击 **Read Back**，然后连接**已关机**的手机。
4. 妥善保存该文件。**切勿分享：** 其中包含您的 IMEI 和个人数据。

如果 Android 已 root，请把 `/data/nvram` 文件夹也复制到电脑。

## 2. 首次刷入

1. 在 **Download** 页选择 **Download Only** 模式。绝对不要使用 *Format All*。
2. 勾选 **BOOTIMG、LOGO、ANDROID 和 APP**。其余全部不要勾选，**包括 USRDATA**。
3. 点击 **Download**，连接已关机的手机，等待完成提示。
4. 拔掉数据线并开机。

刷入 APP 会清除 Android 存放在该分区的应用。preloader 和 bootloader 不会被改动，因此手机
始终可以重新刷机。

## 3. 转移 IMEI 和校准数据

此时内部存储仍保留 Android 数据。把手机连接到电脑，会出现一个串口（Linux 为
`/dev/ttyACM*`，Windows 为 COM 端口）。用 PuTTY 等终端，或本仓库的 `tools/usb_shell.py`
打开它，输入：

```sh
ls /mnt/internal/nvram/md/NVRAM/NVD_IMEI
mkdir -p /persist/nvram /persist/data
cp -a /mnt/internal/nvram/. /persist/nvram/
cp -a /mnt/internal/nvram /persist/data/
ls /persist/nvram/md/NVRAM
sync
```

第一条和最后一条 `ls` 必须列出文件。**如果没有，请立即停止：** 不要格式化任何内容，并提交
issue。重启手机，确认能搜索到网络。

## 4. 格式化内部存储

必须先完成第 3 步：**Impostazioni（设置）→ sistema（系统）→ FORMATTA FAT32**，按两次确认。
这会清除旧的 Android 数据，并创建可通过 USB 在电脑上读取的游戏存储。

## 5. 复制文件

在手机上选择 **Connetti USB（连接 USB）**。PSP 游戏放入 `ISO` 或 `PSP/GAME`，PS1 镜像放入
`PS1`，其他内容放入 `MUSIC`、`VIDEO`、`PICTURE`、`MAPS`。请只使用您自己拥有的游戏。

## 以后升级

1. 将 `PSPPhone-update.PUP78` 复制到 `PSP/UPDATE/`（不要改名），然后关闭 USB 存储。
2. 给手机充电，选择 **Impostazioni → Impostazioni del sistema → Aggiorna firmware PSP Phone**。
3. 升级过程中不要关机。设置、联系人、短信和游戏都会保留。

如用 SP Flash Tool 升级，**只勾选 BOOTIMG 和 ANDROID**。勾选 APP 会清除设置、联系人以及
第 3 步复制的 IMEI 数据。

## 恢复 Android

用 SP Flash Tool 的 **Download Only** 模式刷入原厂固件，然后写回您备份的 USRDATA，或恢复
出厂设置。没有备份，IMEI 可能丢失。

## 常见问题

| 问题 | 处理方法 |
|---|---|
| 电脑识别不到手机 | 关机，更换数据线或 USB 口，检查 VCOM 驱动 |
| 无法开机 | 重新刷入 BOOTIMG 和 ANDROID |
| 没有信号 | 重复第 3 步，确认存在 `NVD_IMEI` |
| Windows 看不到内部存储 | 仍是 Android 格式：见第 4 步 |
