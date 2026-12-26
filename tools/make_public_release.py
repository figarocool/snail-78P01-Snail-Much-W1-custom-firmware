#!/usr/bin/env python3
"""Prepara i file della release pubblica in release/public/.

Uso: python3 tools/make_public_release.py 1.0-beta1   (dopo build_firmware.py)

Parte da work/stage-system e toglie i suoni di terzi che il firmware sa
sostituire da solo (li genera): suono di avvio PSP e suonerie Z1010.
Crea il PUP78 (nostro formato) e lo ZIP per SP Flash Tool.
"""
import os
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_firmware as bf
import make_firmware_update as mu

ROOT = Path(__file__).resolve().parents[1]
RELEASE = ROOT / "release"
OUT = RELEASE / "public"
SCATTER = "MT6592_PSP_Phone_scatter.txt"
# File con diritti di altri e non necessari: non vanno nella release pubblica.
ESCLUSI = [
    "share/pspphone/boot.wav",
    "share/pspphone/gameboot.wav",
    "share/pspphone/ringtones/SONY_ERICSSON.WAV",
    "share/pspphone/ringtones/CELESTA.WAV",
    "share/pspphone/ringtones/GREETING.WAV",
]


def build_system(dst):
    """Rifà l'immagine ANDROID senza i file esclusi, grande come l'originale."""
    size = (RELEASE / "system-pspphone.img").stat().st_size - 40
    with tempfile.TemporaryDirectory(dir=ROOT / "work") as tmp:
        stage = Path(tmp) / "system"
        # Collegamenti fisici: non occupa altro spazio su disco.
        subprocess.run(["cp", "-al", str(ROOT / "work/stage-system"), str(stage)], check=True)
        for rel in ESCLUSI:
            (stage / rel).unlink(missing_ok=True)
        raw = Path(tmp) / "system.ext4"
        with raw.open("wb") as f:
            f.truncate(size)
        subprocess.run(["/usr/sbin/mkfs.ext4", "-q", "-F", "-L", "PSP_SYSTEM", "-d", str(stage), str(raw)], check=True)
        subprocess.run(["/usr/sbin/e2fsck", "-fn", str(raw)], check=True, stdout=subprocess.DEVNULL)
        bf.write_android_sparse(str(raw), str(dst))


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    version = sys.argv[1]
    shutil.rmtree(OUT, ignore_errors=True)
    flash = OUT / "flash"
    flash.mkdir(parents=True)
    build_system(flash / "system-pspphone.img")
    for name in ("boot-pspphone.img", "logo-pspphone.bin", "persist-pspphone.img", "usrdata-pspphone.img", SCATTER):
        os.link(RELEASE / name, flash / name)
    for name in ("LICENSE", "THIRD-PARTY.md"):
        shutil.copy2(ROOT / name, flash / name)
    for lang in ("it", "en", "zh-CN"):
        shutil.copy2(ROOT / f"docs/INSTALL.{lang}.md", flash / f"INSTALL.{lang}.md")

    pup = OUT / "PSPPhone-update.PUP78"
    sys.argv = [sys.argv[0], "--output", str(pup), "--system", str(flash / "system-pspphone.img")]
    mu.main()

    archive = OUT / f"PSPPhone-{version}-SP-Flash-Tool.zip"
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for path in sorted(flash.iterdir()):
            z.write(path, f"PSPPhone-{version}/{path.name}")
    sums = "".join(f"{mu.sha256(p)}  {p.name}\n" for p in (pup, archive))
    (OUT / "SHA256SUMS.txt").write_text(sums)
    print(sums, end="")


if __name__ == "__main__":
    main()
