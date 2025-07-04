#!/usr/bin/env python3

import os
import sys
import time
import shutil
import subprocess
import config
from prompt_toolkit import prompt
from prompt_toolkit.validation import Validator, ValidationError
from prompt_toolkit.shortcuts import clear

import tti
import overlay
import zipper

# Handle platform-specific key reading
if os.name == 'nt':
    import msvcrt
    def flush_input():
        while msvcrt.kbhit():
            msvcrt.getwch()
else:
    import termios
    import tty
    import select

    def flush_input():
        while True:
            rlist, _, _ = select.select([sys.stdin], [], [], 0)
            if rlist:
                sys.stdin.read(1)
            else:
                break

    def disable_input():
        fd = sys.stdin.fileno()
        old_settings = termios.tcgetattr(fd)
        tty.setcbreak(fd)
        return fd, old_settings

    def restore_input(fd, old_settings):
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)

def typewriter(text, delay=0.04):
    if os.name == 'nt':
        flush_input()
    else:
        fd, old = disable_input()
        flush_input()

    try:
        for char in text:
            sys.stdout.write(char)
            sys.stdout.flush()
            time.sleep(delay)
        print()
    finally:
        if os.name != 'nt':
            restore_input(fd, old)


def center_screen_print(lines, delay=0.04, line_spacing=1):
    cols, rows = shutil.get_terminal_size((80, 24))

    # Vertical centering
    total_height = len(lines) + (line_spacing * (len(lines) - 1))
    top_padding = (rows - total_height) // 2
    print("\n" * top_padding, end='')

    # Print each line centered horizontally
    for line in lines:
        left_padding = (cols - len(line)) // 2
        print(" " * left_padding, end='')
        typewriter(line, delay)
        print("\n" * line_spacing, end='')

# Validator for max input length
class MaxLengthValidator(Validator):
    def __init__(self, max_length):
        self.max_length = max_length

    def validate(self, document):
        if len(document.text) > self.max_length:
            raise ValidationError(
                message=f"Too long! Max {self.max_length} characters.",
                cursor_position=len(document.text)
            )

# Ask a centered, validated input prompt
def ask_centered(question, max_length=10):
    clear()
    center_screen_print([question])
    cols, _ = shutil.get_terminal_size((80, 24))
    input_padding = " " * ((cols - max_length - 5) // 2)
    answer = prompt(f"{input_padding}> ", validator=MaxLengthValidator(max_length))
    return answer

def link_outputs(cfg):
    subprocess.run([
        "./link_output.sh", f"{cfg.outdir}/output", # from image-gallery-asset-generator.sh, only other place this dir is defined rn
        ], check=True)

def build_rom(cfg):
    with open(cfg.logfile, "w") as logfile:
        proc = subprocess.Popen(
            ["./build_rom.sh"],
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True
        )

        for line in proc.stdout:
            logfile.write(line)  # no print — terminal stays silent

        proc.wait()

def process_zipfile(cfg):
    with open(cfg.logfile, "w") as logfile:
        proc = subprocess.Popen(
            ["./image-gallery-asset-generator.sh", cfg.zipfile, cfg.outdir, cfg.zip_extract_dir],
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True
        )

        for line in proc.stdout:
            logfile.write(line)  # no print — terminal stays silent

        proc.wait()

def flash_cart(cfg):
    subprocess.run([
        "./flash_cart.sh" 
        ], check=True)

def send_email(cfg):
    subprocess.run([
        "./package_and_send_email.sh", cfg.output_zipfile, cfg.email
        ], check=False)

def fix_menu_image(filename):
    subprocess.run([
        "convert", filename, "-resize", "240x160!", "-colors", "256", "-colorspace", "RGB", "-depth", "8", "+dither", "-posterize", "255", "-auto-gamma", "-auto-level", filename
        ], check=True)

def run_cli(cfg):
    menu_text_image = f"{cfg.outdir}/menu_text.png"
    menu_base_a_image = "./assets/intro/theme_a_base.png"
    menu_base_b_image = "./assets/intro/theme_b_base.png"
    menu_base_c_image = "./assets/intro/theme_c_base.png"
    menu_final_a_image = f"{cfg.outdir}/theme_a.png"
    menu_final_b_image = f"{cfg.outdir}/theme_b.png"
    menu_final_c_image = f"{cfg.outdir}/theme_c.png"

    try:
        os.mkdir(os.environ.get("STAGING_DIR"))
    except:
        print("Directoy already exists")

    clear()
    center_screen_print([f"Processing Image Files"])
    process_zipfile(cfg)

    clear()
    center_screen_print([f"Making Menu Images"])

    cfg.username = "-" + cfg.username   
    tti.make_menu_image(cfg.title, cfg.username, menu_text_image)

    overlay.combine_pics(menu_base_a_image, menu_text_image, menu_final_a_image, cfg.zip_extract_dir)
    overlay.combine_pics(menu_base_b_image, menu_text_image, menu_final_b_image, cfg.zip_extract_dir)
    overlay.combine_pics(menu_base_c_image, menu_text_image, menu_final_c_image, cfg.zip_extract_dir)

    fix_menu_image(menu_final_a_image)    
    fix_menu_image(menu_final_b_image)    
    fix_menu_image(menu_final_c_image)    

    time.sleep(2)

    clear()
    center_screen_print([f"Linking Output Images"])

    link_outputs(cfg)
    
    time.sleep(1)

    clear()
    center_screen_print([f"Building ROM"])

    build_rom(cfg)

    clear()
    center_screen_print([f"Packaging output"])
    time.sleep(1)

    zipper.Ziparchive(cfg)

    clear()
    center_screen_print([f"Sending email", "This could take a moment..."])
    time.sleep(1)
    send_email(cfg)

    if cfg.flash:
        clear()
        center_screen_print([f"Flasing Cart"])
        time.sleep(1)

        flash_cart(cfg)


    clear()
    center_screen_print([f"Done :)", cfg.outdir])

    time.sleep(3)

    clear()

