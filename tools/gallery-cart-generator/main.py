#!/usr/bin/env python3

import RPi.GPIO as GPIO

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

my_uuid = uuid.uuid4()
cfg = FloppyConfig(model="FD-05PUB", mount_point="/mnt/fd", uuid=my_uuid, outdir=f"/tmp/{my_uuid}", zipfile="", zip_extract_dir=f"/tmp/{my_uuid}", from_floppy=True)
device = find_device(cfg)

def get_images_from_floppy(cfg):
    clear()
    center_screen_print(["Checking Floppy Disk is Detected"])
    if device:
        floppy = FloppyDisk(cfg, device)
        try:
            clear()
            center_screen_print(["Floppy Disk Detected"])

            floppy.mount()

            clear()
            center_screen_print(["Checking Floppy Disk For Files"])
            jpgs = find_jpg_files(cfg.mount_point)

            clear()
            center_screen_print(["Zipping Images on Floppy Disk"])
            cfg.zipfile = f"{cfg.outdir}/pics.zip"
            zip_jpgs(cfg.mount_point, cfg.zipfile)

        finally:
            logger.debug("Floppy Disk Done");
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

    args = parser.parse_args()
    cfg.mount_point = args.mount_point
    cfg.zip_extract_dir += f"/{args.extract_dir}"

    if args.zip:
        cfg.zipfile = args.zip
        cfg.from_floppy = False

    os.makedirs(cfg.outdir, exist_ok=True)

def make_a_cart():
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

def on_button_press(channel):
    clear()
    center_screen_print(["Button pressed! Running script..."])
    time.sleep(1)
    make_a_cart()

# Pin setup
BUTTON_GPIO = 26

# Setup GPIO
GPIO.setmode(GPIO.BCM)
GPIO.setup(BUTTON_GPIO, GPIO.IN, pull_up_down=GPIO.PUD_UP)  # use internal pull-up

parse_args()

# Register the button press event
GPIO.add_event_detect(BUTTON_GPIO, GPIO.FALLING, callback=on_button_press, bouncetime=300)

clear()
center_screen_print(["Waiting to start...", "Please insert a floppy disk and gba cart"])
try:
    while True:
        time.sleep(0.5)
except KeyboardInterrupt:
    print("Exiting...")
finally:
    GPIO.cleanup()

