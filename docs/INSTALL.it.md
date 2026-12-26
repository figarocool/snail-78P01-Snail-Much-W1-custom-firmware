# Installazione

[English](INSTALL.en.md) · **Italiano** · [简体中文](INSTALL.zh-CN.md)

**Solo per MUCH Snail W1 / 78P01 / 78Dian.** Lo fai a tuo rischio. Questa procedura nasce
dal telefono dell'autore e non è ancora stata provata su un secondo telefono: non saltare
la copia di sicurezza.

## Cosa serve

- Un PC con **SP Flash Tool v5** (Windows o Linux) e, su Windows, i driver MediaTek VCOM/preloader
- Un cavo USB dati e la batteria carica almeno al 50%
- `PSPPhone-…-SP-Flash-Tool.zip` dalla pagina Releases, estratto in una cartella
- Il firmware originale del tuo telefono, se vuoi poter tornare ad Android

## 1. Copia completa (non saltarla)

L'IMEI e la calibrazione radio sono in `/data/nvram` di Android, dentro **USRDATA**.

1. In SP Flash Tool carica `MT6592_PSP_Phone_scatter.txt` e apri la scheda **Readback**.
2. Aggiungi una voce: regione `EMMC_USER`, inizio `0x0`, lunghezza `0x3AA300000`. Copre
   tutto fino alla fine di USRDATA e occupa circa 15,7 GB.
3. Premi **Read Back**, poi collega il telefono **spento**.
4. Conserva il file in un posto sicuro. **Non darlo a nessuno:** contiene il tuo IMEI e i tuoi dati.

Se Android ha i permessi di root, copia sul PC anche la cartella `/data/nvram`.

## 2. Prima installazione

1. Nella scheda **Download** scegli la modalità **Download Only**. Mai *Format All*.
2. Seleziona **BOOTIMG, LOGO, ANDROID e APP**. Lascia deselezionato tutto il resto,
   **compresa USRDATA**.
3. Premi **Download** e collega il telefono spento. Aspetta la conferma.
4. Scollega il cavo e accendi il telefono.

Scrivere APP cancella le app che Android teneva lì. Preloader e bootloader non vengono
toccati, quindi il telefono si può sempre riscrivere.

## 3. Spostare IMEI e calibrazione

La memoria interna contiene ancora i dati di Android. Collega il telefono al PC: compare
una porta seriale (`/dev/ttyACM*` su Linux, una porta COM su Windows). Aprila con un
terminale come PuTTY, o con `tools/usb_shell.py` di questo repository, e scrivi:

```sh
ls /mnt/internal/nvram/md/NVRAM/NVD_IMEI
mkdir -p /persist/nvram /persist/data
cp -a /mnt/internal/nvram/. /persist/nvram/
cp -a /mnt/internal/nvram /persist/data/
ls /persist/nvram/md/NVRAM
sync
```

Il primo e l'ultimo `ls` devono mostrare dei file. **Se non li mostrano, fermati:** non
formattare niente e apri una issue. Riavvia il telefono e controlla che compaia la rete.

## 4. Formattare la memoria interna

Solo dopo il passo 3: **Impostazioni → sistema → FORMATTA FAT32**, premi due volte.
Cancella i vecchi dati di Android e crea la memoria dei giochi, leggibile dal PC via USB.

## 5. Copiare i file

Scegli **Connetti USB** sul telefono. I giochi PSP vanno in `ISO` o `PSP/GAME`, le immagini
PS1 in `PS1`, poi ci sono `MUSIC`, `VIDEO`, `PICTURE` e `MAPS`. Usa solo giochi che possiedi.

## Aggiornamenti successivi

1. Copia `PSPPhone-update.PUP78` in `PSP/UPDATE/`, senza cambiargli nome, e disattiva la
   memoria USB.
2. Carica il telefono, poi scegli **Impostazioni → Impostazioni del sistema → Aggiorna
   firmware PSP Phone**.
3. Non spegnerlo. Impostazioni, contatti, messaggi e giochi restano.

Se aggiorni con SP Flash Tool seleziona **solo BOOTIMG e ANDROID**. Selezionando APP
cancelli impostazioni, contatti e i dati IMEI copiati al passo 3.

## Tornare ad Android

Scrivi il firmware originale con SP Flash Tool in modalità **Download Only**, poi rimetti la
tua copia di USRDATA o fai un ripristino ai dati di fabbrica. Senza la tua copia l'IMEI può
andare perso.

## Problemi

| Problema | Cosa fare |
|---|---|
| Il PC non vede il telefono | Spegnilo, cambia cavo o porta USB, controlla i driver VCOM |
| Non si avvia | Riscrivi BOOTIMG e ANDROID |
| Non c'è rete | Ripeti il passo 3 e controlla che ci sia `NVD_IMEI` |
| Windows non vede la memoria interna | È ancora nel formato di Android: vedi il passo 4 |
