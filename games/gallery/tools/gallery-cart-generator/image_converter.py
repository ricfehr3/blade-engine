import os
import subprocess
from pathlib import Path

def process_image(input_image: str, name: str = "output", output_dir: str = "output") -> None:
    """
    Converts an image to 240x160 palette PNGs (4bpp and 8bpp),
    and writes associated .grit config files.

    Args:
        input_image (str): Path to the input image
        name (str): Base name for output files
        output_dir (str): Directory where output will go
    """
    grit_4bpp = "-gt -gB4 -mRtp -mLs -gzl -ftc -pn16 -pT15"
    grit_8bpp = "-gt -gB8 -mRtp -mLs -gzl -ftc -pn256 -pTFF00FF"

    output_path = Path(output_dir)
    output_path.mkdir(parents=True, exist_ok=True)

    output_4bpp = output_path / f"{name}4bpp.png"
    output_8bpp = output_path / f"{name}8bpp.png"

    subprocess.run([
        "convert", input_image,
        "-resize", "240x160!",
        "-colors", "15",
        "-type", "Palette",
        "-define", "png:color-type=3",
        str(output_4bpp)
    ], check=True)

    subprocess.run([
        "convert", input_image,
        "-resize", "240x160!",
        "-colors", "255",
        "-type", "Palette",
        "-define", "png:color-type=3",
        str(output_8bpp)
    ], check=True)

    with open(output_path / f"{name}4bpp.grit", "w") as f:
        f.write(grit_4bpp + "\n")

    with open(output_path / f"{name}8bpp.grit", "w") as f:
        f.write(grit_8bpp + "\n")

    print(f"Processed {input_image} into {output_path}")

