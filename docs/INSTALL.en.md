# Installation

**English** · [Italiano](INSTALL.it.md) · [简体中文](INSTALL.zh-CN.md)

**For the MUCH Snail W1 / 78P01 / 78Dian only.** You do this at your own risk. This
procedure comes from the author's phone and has not been tried on a second one yet, so do
not skip the backup.

## What you need

- A PC with **SP Flash Tool v5** (Windows or Linux) and, on Windows, the MediaTek VCOM/preloader drivers
- A USB data cable and a battery charged to at least 50%
- `PSPPhone-…-SP-Flash-Tool.zip` from the Releases page, extracted to a folder
- The original firmware of your phone, if you want to be able to go back to Android

## 1. Full backup (do not skip)

The IMEI and radio calibration are in Android's `/data/nvram`, inside **USRDATA**.

1. In SP Flash Tool load `MT6592_PSP_Phone_scatter.txt` and open the **Readback** tab.
2. Add an entry: region `EMMC_USER`, start `0x0`, length `0x3AA300000`. It covers
   everything up to the end of USRDATA and takes about 15.7 GB.
3. Press **Read Back**, then connect the phone **switched off**.
4. Keep the file somewhere safe. **Never share it:** it contains your IMEI and your data.

If Android is rooted, also copy the `/data/nvram` folder to the PC.

## 2. First flash

1. In the **Download** tab choose the mode **Download Only**. Never use *Format All*.
2. Tick **BOOTIMG, LOGO, ANDROID and APP**. Leave everything else unticked,
   **USRDATA included**.
3. Press **Download** and connect the phone switched off. Wait for the confirmation.
4. Disconnect the cable and switch the phone on.

Flashing APP erases the apps Android kept there. Preloader and bootloader are not touched,
so the phone can always be flashed again.

## 3. Move the IMEI and calibration data

The internal memory still holds the Android data. Connect the phone to the PC: a serial
port appears (`/dev/ttyACM*` on Linux, a COM port on Windows). Open it with a terminal
such as PuTTY, or with `tools/usb_shell.py` from this repository, and type:

```sh
ls /mnt/internal/nvram/md/NVRAM/NVD_IMEI
mkdir -p /persist/nvram /persist/data
cp -a /mnt/internal/nvram/. /persist/nvram/
cp -a /mnt/internal/nvram /persist/data/
ls /persist/nvram/md/NVRAM
sync
```

The first and the last `ls` must show files. **If they do not, stop:** do not format
anything and open an issue. Restart the phone and check that the network appears.

## 4. Format the internal memory

Only after step 3: **Impostazioni → sistema → FORMATTA FAT32**, press twice. This erases
the old Android data and creates the game memory, which the PC can read over USB.

## 5. Copy your files

Choose **Connetti USB** on the phone. PSP games go in `ISO` or `PSP/GAME`, PS1 images in
`PS1`, then `MUSIC`, `VIDEO`, `PICTURE` and `MAPS`. Use only games you own.

## Updating later

1. Copy `PSPPhone-update.PUP78` to `PSP/UPDATE/`, keeping that name, and turn USB storage off.
2. Charge the phone, then choose **Impostazioni → Impostazioni del sistema → Aggiorna
   firmware PSP Phone**.
3. Do not switch it off. Settings, contacts, messages and games are kept.

With SP Flash Tool, tick **only BOOTIMG and ANDROID** when updating. Ticking APP erases
settings, contacts and the IMEI data copied in step 3.

## Going back to Android

Flash the original firmware with SP Flash Tool in **Download Only** mode, then write your
backup of USRDATA back or do a factory reset. Without your backup, the IMEI may be lost.

## Problems

| Problem | What to do |
|---|---|
| The PC does not see the phone | Switch it off, change cable or USB port, check the VCOM drivers |
| It does not start | Flash BOOTIMG and ANDROID again |
| No network | Repeat step 3 and check that `NVD_IMEI` is there |
| Internal memory not visible from Windows | It is still in Android format: see step 4 |
