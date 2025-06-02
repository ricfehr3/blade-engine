#!/usr/bin/env python3

from PIL import Image
import os

#base_img_file = os.environ.get("MENU_BASE_IMG")
#text_img_file = os.environ.get("MENU_TEXT_IMG")
#menu_img_file = os.environ.get("MENU_FINAL_IMG")

def combine_pics(base_img_file, text_img_file, menu_img_file, zip_extract_dir):
    # Load base and overlay images
    base = Image.open(base_img_file).convert("RGBA")
    text = Image.open(text_img_file).convert("RGBA")
    #overlay = Image.open("logo.png").convert("RGBA")
    # TODO: make this not specific
    file_list = sorted(f for f in os.listdir(zip_extract_dir) if os.path.isfile(os.path.join(zip_extract_dir, f)))

    if len(file_list) == 0:
        raise ValueError("No files in output directory")

    # TODO use the os stuff for this
    first_file = zip_extract_dir + '/' + file_list[0]

    #overlay = Image.open(os.environ.get("LOGO_IMG")).convert("RGBA")
    overlay = Image.open(first_file).convert("RGBA")

    overlay_resized = overlay.resize((100, 80))

    position = (120, 60)
    
    base.paste(text, (0, 0), text)
    # Paste overlay on base image using alpha channel as mask
    base.paste(overlay_resized, position, overlay_resized)

    # Save or show result
    base.save(menu_img_file)

if __name__ == "__main__":
    combine_pics()
