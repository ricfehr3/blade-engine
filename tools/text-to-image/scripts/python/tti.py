#!/usr/bin/env python

from PIL import Image, ImageDraw, ImageFont
import os

font_path = os.environ.get("BL_BASE_DIR") + "/assets/fonts/CherryBombOne-Regular.ttf"
output_file = os.environ.get("MENU_TEXT_IMG")

font_size = 16
image_width = 240
image_height = 160
padding_x = 20
padding_y = 10
spacing_y = 4

def write_text(text, row, draw):
        font = ImageFont.truetype(font_path, font_size)

        bbox = draw.textbbox((0, 0), text, font=font)
        text_width = bbox[2] - bbox[0]
        text_height = bbox[3] - bbox[1]

        x = image_width - text_width - padding_x
        y = padding_y + (row * text_height) + (row * spacing_y)

        # Draw the text
        draw.text((x, y), text, font=font, fill='#ff69b4')

def make_menu_image(title, name):
        img = Image.new('RGBA', (image_width, image_height), color='#00000000')
        draw = ImageDraw.Draw(img)

        print(font_path)

        write_text(title, 0, draw)
        write_text(name, 1, draw)

        # Save
        print(f"Writing Menu Text Image to {output_file}")
        img.save(output_file)

if __name__ == "__main__":
    make_menu_image("test title", "test name")
