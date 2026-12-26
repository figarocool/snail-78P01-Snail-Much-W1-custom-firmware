# Parti di terzi · Third-party parts · 第三方组件

La licenza in [LICENSE](LICENSE) **non** vale per queste parti: ognuna segue la propria.
The [LICENSE](LICENSE) does **not** apply to these parts: each one keeps its own.
[LICENSE](LICENSE) **不**适用于以下组件，它们各自遵循自己的许可。

| Componente / Component / 组件 | Licenza / Licence / 许可 | Sorgenti / Source / 源代码 |
|---|---|---|
| Linux 6.18.37 + `kernel/patches/`, `drivers/mt6592-*` | GPL-2.0 | https://kernel.org + questo repository / this repository / 本仓库 |
| PPSSPP 1.20.4 + `emu/patches/` | GPL-2.0-or-later | https://github.com/hrydgard/ppsspp + patch |
| SDL2, Mesa, FFmpeg, GStreamer, WebKitGTK, Samba, BlueZ, BusyBox, wpa_supplicant, musl… | le rispettive / their own / 各自许可 | pacchetti Alpine Linux armv7: https://gitlab.alpinelinux.org/alpine/aports |
| Navit | GPL-2.0 | https://github.com/navit-gps/navit + `tools/navit-armv7.patch` |
| Core ed emulatori in `games/` (gpSP, NES, SNES, PS1, OpenTyrian, SDLPoP) | vedi ogni cartella / see each folder / 见各目录 | `games/` |
| Firmware modem e Wi-Fi, librerie GPS/video/NVRAM, suonerie Android di serie | proprietà di MediaTek / Much e altri titolari | firmware originale del telefono / stock phone firmware / 手机原厂固件 |

I file originali MediaTek/Much sono nelle immagini della release solo perché senza di
loro radio, Wi-Fi, GPS e video hardware del 78P01 non funzionano. Restano dei loro
titolari, che possono chiederne la rimozione aprendo una issue.

The original MediaTek/Much files are in the release images only because the 78P01 radio,
Wi-Fi, GPS and hardware video do not work without them. They remain the property of their
owners, who can ask for their removal by opening an issue.

发布镜像中包含 MediaTek/Much 原厂文件，仅因为缺少它们 78P01 的基带、Wi-Fi、GPS 和硬件视频
无法工作。这些文件仍归其所有者所有，权利人可通过提交 issue 要求移除。

PSP, PlayStation e XMB sono marchi di Sony Interactive Entertainment. Progetto
indipendente, non collegato a Sony, MediaTek o Much. · PSP, PlayStation and XMB are
trademarks of Sony Interactive Entertainment. Independent project, not affiliated with
Sony, MediaTek or Much. · PSP、PlayStation、XMB 是 Sony Interactive Entertainment 的商标。
本项目为独立项目，与 Sony、MediaTek、Much 无关。

Nessun gioco commerciale o BIOS è incluso. · No commercial game or BIOS is included. ·
不包含任何商业游戏或 BIOS。
