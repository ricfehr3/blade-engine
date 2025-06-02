#!/usr/bin/env python3

import argparse
import subprocess
import uuid
from loguru import logger

from config import FloppyConfig
from floppy_disk import find_device
from floppy_disk import FloppyDisk
from media_scan import find_jpg_files
from media_scan import zip_jpgs
from gba_cart import is_gba_cart_valid

my_uuid = uuid.uuid4()
logger.debug(f"UUID: {my_uuid}")
cfg = FloppyConfig(model="FD-05PUB", mount_point="/mnt/fd", uuid=my_uuid, outdir=f"/tmp/{my_uuid}", zipfile="")
device = find_device(cfg)

def process_zipfile(cfg):
    subprocess.run([
        "./image-gallery-asset-generator.sh", cfg.zipfile
        ], check=True)

def get_images_from_floppy(cfg):
    if device:
        floppy = FloppyDisk(cfg, device)
        try:
            logger.debug("Floppy Found");

            floppy.mount()

            jpgs = find_jpg_files(cfg.mount_point)

            logger.debug("Found JPGs:")

            for path in jpgs:
                logger.debug(" -", path)

            cfg.zipfile = f"{cfg.outdir}/pics.zip"
            zip_jpgs(cfg.mount_point, cfg.zipfile)

        finally:
            logger.debug("Floppy Done");
            floppy.unmount()
    else:
        logger.error("Floppy Not Found");
    print("yes")


def parse_args():
    parser = argparse.ArgumentParser(description="Generate a GBA Digital Gallery ROM")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('--floppy', action='store_true', help="Get images from mounted floppy (default /mnt/fd)")
    group.add_argument('--zip', type=str, metavar='ZIPFILE', help="Path to zip file containing .JPGs")

    parser.add_argument('--mount-point', type=str, default="/mnt/fd", help="Mount point for floppy (default: /mnt/fd)")
    parser.add_argument('--extract-dir', type=str, default="extracted", help="Where to extract zip contents (default: ./extracted)")

    args = parser.parse_args()
    cfg.mount_point = args.mount_point

    if args.floppy:
        logger.debug("Loading images from floppy...")
        images = get_images_from_floppy(cfg)
    else:
        cfg.zipfile = args.zip
        logger.debug("Extracting images from zip...")

    images = process_zipfile(cfg)

    if not images:
        logger.debug("No .JPG files found.")
    else:
        logger.debug(f"Found {len(images)} images:")
        for img in images:
            logger.debug(" -", img)

parse_args()
