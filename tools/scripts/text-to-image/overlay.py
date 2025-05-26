#!/usr/bin/env python3

from PIL import Image

def combine_pics():
    # Load base and overlay images
    base = Image.open("menu_base.png").convert("RGBA")
    text = Image.open("menu_text.png").convert("RGBA")
    #overlay = Image.open("logo.png").convert("RGBA")
    overlay = Image.open("output/MVC-001F.JPG").convert("RGBA")

    overlay_resized = overlay.resize((100, 80))

    position = (120, 60)
    
    base.paste(text, (0, 0), text)
    # Paste overlay on base image using alpha channel as mask
    base.paste(overlay_resized, position, overlay_resized)

    # Save or show result
    base.save("menu.png")

if __name__ == "__main__":
    combine_pics()
