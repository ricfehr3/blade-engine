#!/usr/bin/env python3
#
import os
import sys
import time
import shutil
import subprocess
from prompt_toolkit import prompt
from prompt_toolkit.validation import Validator, ValidationError
from prompt_toolkit.shortcuts import clear

import tti
import overlay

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

def run_script_in_dir(script_path, arg, work_dir):
    # Ensure absolute path
    work_dir = os.path.abspath(work_dir)
    script_path = os.path.abspath(work_dir + "/" + script_path)

    with open(os.devnull, 'w') as DEVNULL:
        process = subprocess.run(
            [script_path, arg],
            cwd=work_dir,
            stdout=DEVNULL,
            stderr=DEVNULL
        )

try:
    os.mkdir(os.environ.get("STAGING_DIR"))
except:
    print("Directoy already exists")

name = ask_centered("Please Enter your Name [16 letters]", max_length=16)
title = ask_centered("Please Enter Photo Album Title [16 letters]", max_length=16)

clear()

center_screen_print([f"Your Name: {name}", f"Photo Album Title: {title}"])

time.sleep(3)

name = "-" + name

tti.make_menu_image(title, name)

clear()
center_screen_print([f"Extracting Images From Floppy"])

zip_script = os.environ.get("TTI_SHELL_SCRIPT_DIR") + "/zip-floppy.sh"

process = subprocess.Popen(
    [zip_script, "RUN_FOR_REAL"],
    text=True,
    stdout=subprocess.PIPE,
    stderr=subprocess.STDOUT,
    bufsize=1
)

for line in process.stdout:
    print(line, end='')  # already includes newline

process.wait()

overlay.combine_pics()

time.sleep(1)

clear()
center_screen_print([f"Generating GBA Images"])

time.sleep(1)

gen_script_dir = os.environ.get("BL_BASE_DIR") + "/tools/scripts/gallery"

run_script_in_dir("image-gallery-asset-generator.sh", "cam-pics.zip", gen_script_dir)

clear()
center_screen_print([f"Building ROM"])
time.sleep(1)

run_script_in_dir("build-game.sh", "", os.environ.get("TTI_SHELL_SCRIPT_DIR"))

clear()
center_screen_print([f"Flasing Cart"])
time.sleep(1)

run_script_in_dir("flash-cart.sh", "", os.environ.get("TTI_SHELL_SCRIPT_DIR"))

clear()
center_screen_print([f"Done :)"])

time.sleep(3)

clear()

