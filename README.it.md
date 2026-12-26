# PSP Phone OS — firmware personalizzato per MUCH Snail W1 / 78P01 / 78Dian

[English](README.md) · **Italiano** · [简体中文](README.zh-CN.md)

Un firmware che sostituisce Android 4.2.2 sul **MUCH Snail W1 / 78P01** (venduto anche
come 78Dian), il telefono MediaTek MT6592 con i comandi da console. Usa **Linux 6.18.37**
e un'**interfaccia propria in stile PSP**: la XMB in orizzontale per giochi e contenuti,
la modalità telefono in verticale per chiamate e messaggi.

<p align="center">
  <img src="docs/images/phone-front.jpg" height="420" alt="Il 78P01 con un gioco nativo">
  <img src="docs/images/phone-home.png" height="420" alt="Modalità telefono">
</p>

| | |
|---|---|
| ![XMB](docs/images/xmb-game.png)<br>XMB, Gioco | ![Memory Stick](docs/images/xmb-memory-stick.png)<br>Giochi nella memoria interna |
| ![System](docs/images/xmb-system-info.png)<br>Informazioni di sistema | ![Video](docs/images/xmb-video.png)<br>Video |
| ![Browser](docs/images/browser.png)<br>Browser web | ![Linux](docs/images/phone-linux-boot.jpg)<br>Primo avvio di Linux sul telefono |

## Scaricare

I file sono nella pagina [Releases](https://github.com/figarocool/snail-78P01-Snail-Much-W1-custom-firmware/releases):

| File | A cosa serve |
|---|---|
| `PSPPhone-…-SP-Flash-Tool.zip` | **Prima installazione** dal PC, con il normale SP Flash Tool v5 di MediaTek |
| `PSPPhone-update.PUP78` | **Aggiornare** un telefono che ha già questo firmware, dal suo menu |
| `SHA256SUMS.txt` | Controllare che i file scaricati siano integri |

> **Prima fai una copia del telefono.** L'IMEI e la calibrazione radio stanno nella
> partizione dati di Android. Se la cancelli senza copia, le chiamate potrebbero non
> funzionare mai più. Segui la [guida all'installazione](docs/INSTALL.it.md) passo per passo.

## Cosa fa

| Parte | Stato |
|---|---|
| Telefono | Chiamate in entrata e in uscita con audio, invio e ricezione SMS: funzionano sul telefono. Rubrica, registro chiamate, profili, suonerie, lista spam |
| Dati mobili | Automatici, con un elenco APN per molti operatori del mondo (2G sul telefono di prova) |
| Wi-Fi | Funziona: reti aperte, WPA e WPA2, DHCP o IP statico |
| Giochi PSP | PPSSPP integrato, avviato direttamente dalla XMB, con menu HOME e VSH |
| Altri giochi | Immagini PS1, giochi nativi PBPX, piccolo SDK incluso; gli emulatori GBA, SNES e NES si compilano da `games/` |
| Video e musica | Lettore FFmpeg, decodifica video hardware, musica in sottofondo |
| Fotocamera | Posteriore e frontale: anteprima, foto da 2 MP, flash |
| Browser e mappe offline | Browser WebKit; Navit con mappe OpenStreetMap, GPS |
| USB | Memoria interna e microSD come dischi del PC, shell di debug |
| Ricarica | Da acceso e da spento, si ferma quando è carico |
| Bluetooth | Si accende e cerca; abbinamento con le cuffie non ancora confermato |

**Da sapere**
- È una **beta**. L'interfaccia per ora è **solo in italiano**.
- Le ultime modifiche (tasti laterali del volume, volume 0–8, domanda di spegnimento)
  sono provate solo in emulazione, non ancora confermate sul telefono.
- È fatto solo per il 78P01. **Non installarlo su altri telefoni**, anche se hanno un MT6592.
- Non contiene giochi né BIOS.

## Documentazione

- [Installazione, copia di sicurezza e ritorno ad Android](docs/INSTALL.it.md)
- [Documentazione tecnica e compilazione](docs/TECHNICAL.it.md)

## Licenza

Copyright © 2026 figarocool. **Gratis sui propri telefoni; uso commerciale vietato.**
Nessuno può vendere questo firmware, vendere telefoni con il firmware installato o farsi
pagare per installarlo senza un accordo scritto. Chi lo fa deve all'autore le royalty.
Per chiedere un accordo [apri una issue](https://github.com/figarocool/snail-78P01-Snail-Much-W1-custom-firmware/issues)
**prima** di qualsiasi uso commerciale. Testo completo in [LICENSE](LICENSE).

La licenza vale per il lavoro dell'autore. Il kernel Linux, PPSSPP e le altre parti di
terzi mantengono la propria licenza: vedi [THIRD-PARTY.md](THIRD-PARTY.md).
