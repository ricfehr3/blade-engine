#!/usr/bin/env python

from PIL import Image, ImageDraw, ImageFont

# Setup
font_path = "your-cute-font.ttf"
font_path = "../../../assets/fonts/CherryBombOne-Regular.ttf"
font_size = 16
image_width = 240
image_height = 160
padding_x = 20
padding_y = 10

def make_menu_image(title, name):
        # Create image
        #img = Image.new('RGB', (image_width, image_height), color='#fff0f5')
        img = Image.new('RGBA', (image_width, image_height), color='#00000000')
        draw = ImageDraw.Draw(img)
        font = ImageFont.truetype(font_path, font_size)

        # Get bounding box of the text
        bbox = draw.textbbox((0, 0), title, font=font)
        text_width = bbox[2] - bbox[0]
        text_height = bbox[3] - bbox[1]

        # Compute right-justified position
        x = image_width - text_width - padding_x
        #y = (image_height - text_height) // 2
        y = padding_y

        # Draw the text
        draw.text((x, y), title, font=font, fill='#ff69b4')

        bbox = draw.textbbox((0, 0), name, font=font)
        text_width = bbox[2] - bbox[0]
        text_height = bbox[3] - bbox[1]

        # Compute right-justified position
        x = image_width - text_width - padding_x
        #y = (image_height - text_height) // 2
        y = padding_y + text_height + 4

        # Draw the text
        draw.text((x, y), name, font=font, fill='#ff69b4')

        # Save
        img.save("menu_text.png")

if __name__ == "__main__":
    make_menu_image("test title", "test name")
