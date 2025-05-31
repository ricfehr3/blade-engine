from PIL import Image
import numpy as np
from collections import OrderedDict
from struct import pack

def bak_load_indexed_image(path):
    img_raw = Image.open(path).convert("RGBA")
    img_resized = img_raw.resize((256, 160), resample=Image.NEAREST)
    #img_resized = img_raw.resize((256, 256), resample=Image.NEAREST)
    pal_img = img_resized.quantize(colors=255, method=Image.FASTOCTREE, dither=Image.NONE)
    #pal_img = img_resized.quantize(colors=256, method = Image.MAXCOVERAGE,  dither = Image.FLOYDSTEINBERG)
    #pal_img = img_resized.quantize(colors=256, method = Image.LIBIMAGEQUANT, dither = Image.FLOYDSTEINBERG)
    return pal_img.convert("P")  # ensure mode 'P'

def load_indexed_image(path, use_libq=False):
    #img   = Image.open(path).convert("RGBA").resize((256, 160), Image.NEAREST)
    img   = Image.open(path).convert("RGBA").resize((256, 160))

    # choose method
    #if use_libq and hasattr(Image, "LIBIMAGEQUANT"):
        #method = Image.LIBIMAGEQUANT
    #else:
        #method = Image.FASTOCTREE  # always available for RGBA

    #pal_img = img.quantize(256).convert("P")
    pal_img = img.quantize(254).convert("P")

    return pal_img


def extract_gba_palette(pal_img):
    #raw_palette = pal_img.getpalette()[:256*3]  # R, G, B flat list
    count = 254*3
    raw_palette = pal_img.getpalette()[:count]  # R, G, B flat list
    gba_palette = []

    gba_palette.append(0)

    for i in range(254):
        print(f"count: {i}, {raw_palette[i*3:i*3+3]}")
        r, g, b = raw_palette[i*3:i*3+3]
        # Convert to GBA BGR555 format
        gba_color = ((b >> 3) << 10) | ((g >> 3) << 5) | (r >> 3)
        gba_palette.append(gba_color)

    return gba_palette


def extract_8bpp_tiles(pal_img):
    width, height = pal_img.size
    assert width % 8 == 0 and height % 8 == 0

    #pixels = np.array(pal_img)
    pixels = np.array(pal_img, dtype=np.uint8)

    assert np.max(pixels) < 255, "Image uses palette index 255!"

    pixels = pixels + 1

    tiles = []

    for ty in range(0, height, 8):
        for tx in range(0, width, 8):
            tile = pixels[ty:ty+8, tx:tx+8].flatten()
            tiles.append(bytes(tile))  # 64 bytes per tile
    #for ty in range(0, height, 8):
        #for tx in range(0, width, 8):
            #tile = pixels[ty:ty+8, tx:tx+8].flatten()
            #tiles.append(bytes(tile))  # 64 bytes per tile

    return tiles

def dedupe_tiles(tile_list):
    """
    tile_list: list of bytes objects, each 64 bytes (8bpp tile)
    returns:
        unique_tiles: list of unique tile bytes
        tilemap_indices: list of indices for each input tile
    """
    tile_dict = OrderedDict()
    tilemap_indices = []

    for tile in tile_list:
        if tile not in tile_dict:
            tile_dict[tile] = len(tile_dict)
        tilemap_indices.append(tile_dict[tile])

    unique_tiles = list(tile_dict.keys())
    return unique_tiles, tilemap_indices


# gba_lz77_fix.py  ────────────────────────────────────────────────────────────
from typing import ByteString

MAX_DIST   = 0x1000           # window = 1..0x1000  (encoded as 0..0x0FFF)
MAX_LEN    = 18               # 3..18
FLAG_BATCH = 8                # 8 items per flag byte


def _best_match(src: bytes, pos: int) -> tuple[int, int]:
    best_len = 0
    best_dist = 0
    max_dist = min(pos, MAX_DIST)

    for dist in range(1, max_dist + 1):               # inclusive!
        match_len = 0
        while (match_len < MAX_LEN and
               pos + match_len < len(src) and
               src[pos - dist + match_len] == src[pos + match_len]):
            match_len += 1

        if match_len >= 3 and match_len > best_len:
            best_len, best_dist = match_len, dist
            if best_len == MAX_LEN:
                break

    return best_len, best_dist


def gba_lz77_compress(data: ByteString) -> bytes:
    if not isinstance(data, (bytes, bytearray)):
        raise TypeError("input must be bytes or bytearray")

    out = bytearray()
    length = len(data)

    # header
    out.extend((0x10,
                length & 0xFF,
                (length >> 8) & 0xFF,
                (length >> 16) & 0xFF))

    pos = 0
    while pos < length:
        flag_pos = len(out)
        out.append(0)                         # placeholder
        flags = 0
        block = bytearray()

        for bit in range(FLAG_BATCH):
            if pos >= length:
                break

            best_len, best_dist = _best_match(data, pos)

            if best_len >= 3:
                disp = best_dist - 1          # <<<  critical fix
                ln   = best_len - 3
                block.append((ln << 4) | ((disp >> 8) & 0x0F))
                block.append(disp & 0xFF)
                pos += best_len
                flags |= 1 << (7 - bit)
            else:
                block.append(data[pos])
                pos += 1

        out[flag_pos] = flags
        out.extend(block)

    return bytes(out)

def write_gba_frame_bin(filename, palette_16bit, se_indices, lz77_tile_data):
    with open(filename, "wb") as f:
        # Write palette (512 bytes)
        for color in palette_16bit:
            f.write(pack("<H", color))  # little endian u16

        # Write tilemap / SE indices (2048 bytes)
        for entry in se_indices:
            #f.write(pack("<H", entry + 1))  # little endian u16
            f.write(pack("<H", entry))  # little endian u16

        # Write LZ77 compressed tile data
        f.write(lz77_tile_data)

def write_header_c_files(filename, h_file, c_file):
    header = filename + ".h"
    impl = filename + ".c"

    with open(header, "w") as f:
        f.write(h_file)

    with open(impl, "w") as f:
        f.write(c_file)
        
def emit_c_array(name, data, type_str="unsigned char", align=4, cols=12):
    lines = [f"const {type_str} {name}[] __attribute__((aligned({align}))) = {{"]
    for i in range(0, len(data), cols):
        row = ", ".join(f"0x{b:02X}" if isinstance(b, int) else f"{b}" for b in data[i:i+cols])
        lines.append(f"    {row},")
    lines.append("};")
    return "\n".join(lines)

def generate_tile_c_files(name, palette, tilemap, lz77_tile_data):
    # --- .h file ---
    h_lines = [
        f"#ifndef {name.upper()}_H",
        f"#define {name.upper()}_H\n",
        f"#define {name}PalLen {len(palette) * 2}",
        f"#define {name}MapLen {len(tilemap) * 2}",
        f"#define {name}TilesLen {len(lz77_tile_data)}\n",
        f"extern const unsigned short {name}Pal[{len(palette)}];",
        f"extern const unsigned short {name}Map[{len(tilemap)}];",
        f"extern const unsigned char {name}Tiles[{len(lz77_tile_data)}];\n",
        "#endif",
        ""
    ]
    h_file = "\n".join(h_lines)

    # --- .c file ---
    c_lines = []
    c_lines.append(emit_c_array(f"{name}Pal", palette, type_str="unsigned short"))
    c_lines.append("")
    c_lines.append(emit_c_array(f"{name}Map", tilemap, type_str="unsigned short"))
    c_lines.append("")
    c_lines.append(emit_c_array(f"{name}Tiles", lz77_tile_data, type_str="unsigned char"))
    c_lines.append("")

    c_file = "\n\n".join(c_lines)

    return h_file, c_file

image = load_indexed_image("file0_8bpp.png")
pal = extract_gba_palette(image)
print(pal)
tiles = extract_8bpp_tiles(image)
(unique_tiles_raw, indices) = dedupe_tiles(tiles)
raw_tiles_blob = b"".join(unique_tiles_raw)  
print(type(raw_tiles_blob))
lz77_data = gba_lz77_compress(raw_tiles_blob)
write_gba_frame_bin("fart.bin", pal, indices, lz77_data)
h_file, c_file = generate_tile_c_files("frame0", pal, indices, lz77_data)
write_header_c_files("frame0", h_file, c_file)
#print(h_file)
#print(c_file)
