#!/usr/bin/env python3

import argparse
import os
import subprocess
import time
import uuid

from loguru import logger
from config import FloppyConfig
from floppy_disk import find_device
from floppy_disk import FloppyDisk
from media_scan import find_jpg_files
from media_scan import zip_jpgs
from gba_cart import is_gba_cart_valid
from cli import run_cli
from cli import clear
from cli import center_screen_print
from cli import ask_centered

my_uuid = uuid.uuid4()
cfg = FloppyConfig(model="FD-05PUB", mount_point="/mnt/fd", uuid=my_uuid, outdir=f"/tmp/{my_uuid}", zipfile="", zip_extract_dir=f"/tmp/{my_uuid}", from_floppy=True, flash=False, logfile=f"/tmp/{my_uuid}/build.log", output_zipfile=f"/tmp/{my_uuid}/gba-gallery-bundle.zip", username="John Bro", email="no@email.com", title="Wow cool")
device = find_device(cfg)

def get_images_from_floppy(cfg):
    clear()
    center_screen_print(["Checking Floppy Disk is Detected"])
    time.sleep(1)
    if device:
        floppy = FloppyDisk(cfg, device)
        try:
            clear()
            center_screen_print(["Floppy Disk Detected"])
            time.sleep(1)

            floppy.mount()

            clear()
            center_screen_print(["Checking Floppy Disk For Files"])
            time.sleep(1)
            jpgs = find_jpg_files(cfg.mount_point)

            clear()
            center_screen_print(["Zipping Images on Floppy Disk"])
            time.sleep(1)
            cfg.zipfile = f"{cfg.outdir}/pics.zip"
            zip_jpgs(cfg.mount_point, cfg.zipfile)

        finally:
            floppy.unmount()
    else:
        logger.error("Floppy Disk Not Found");


def parse_args():
    parser = argparse.ArgumentParser(description="Generate a GBA Digital Gallery ROM")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('--floppy', action='store_true', help="Get images from mounted floppy (default /mnt/fd)")
    group.add_argument('--zip', type=str, metavar='ZIPFILE', help="Path to zip file containing .JPGs")

    parser.add_argument('--mount-point', type=str, default="/mnt/fd", help="Mount point for floppy (default: /mnt/fd)")
    parser.add_argument('--extract-dir', type=str, default="extracted", help="Where to extract zip contents (default: ./extracted)")
    parser.add_argument('--flash', action='store_true', help="Flash a cartridge as well. A GBA cart must be inserted")

    args = parser.parse_args()
    cfg.mount_point = args.mount_point
    cfg.zip_extract_dir += f"/{args.extract_dir}"
    cfg.flash = args.flash

    if args.zip:
        cfg.zipfile = args.zip
        cfg.from_floppy = False

    os.makedirs(cfg.outdir, exist_ok=True)

def make_a_cart():
    parse_args()

    cfg.username = ask_centered("Please Enter your Name [16 letters]", max_length=16)
    cfg.title = ask_centered("Please Enter Photo Album Title [16 letters]", max_length=16)
    cfg.email = ask_centered("Please Enter your email [128 letters]", max_length=128)
    clear()

    center_screen_print([f"Your Name: {cfg.username}", f"Your Email: {cfg.email}", f"Photo Album Title: {cfg.title}"])
    time.sleep(2)

    if cfg.flash:
        clear()
        center_screen_print(["Checking If Cart is Detected"])
        if not is_gba_cart_valid():
            logger.error("No GBA Cart Detected, aborting")
            return

    if cfg.from_floppy:
        clear()
        center_screen_print(["Getting Images from Floppy Disk"])
        logger.debug("Loading images from floppy...")
        images = get_images_from_floppy(cfg)

    run_cli(cfg)

if __name__ == "__main__":
    make_a_cart()
