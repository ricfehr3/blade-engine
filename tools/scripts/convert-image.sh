#!/bin/bash

set -eu

input_image="${1}"
name="${2:-output}"

magick "${input_image}" -resize 240x160\! -colors 255 -type Palette "${name}8bpp.png"
magick "${input_image}" -resize 240x160\! -colors 8 -type Palette "${name}4bpp.png"

exit 0

magick \
  \( "${input_image}" -alpha off +dither -colors 15 -unique-colors \) \
  \( -size 1x1 xc:"#000000" \) \
  +append -define png:bit-depth=4 PNG8:palette.png


magick "${input_image}"  \
       -resize 240x160\! \
       -alpha off +dither -remap palette.png \
       -define png:bit-depth=4 \
       "PNG8:${name}4bpp.png"

#magick "${input_image}" -resize 240x160\!                 \
       #\( -size 1x1 xc:black \) -composite \
       #-colors 16 -alpha off                        \
       #-define png:bit-depth=4 -chop 1x0 +repage    \
       #PNG8:${name}4bpp.png

magick "${input_image}" -alpha off +dither -colors 15 PNG8:quant.png
magick quant.png -unique-colors -scale 16x1! PNG8:colors.png
magick \( -size 1x1 xc:"#000000" \) colors.png +append -define png:bit-depth=4 PNG8:final_palette.png
magick quant.png -remap final_palette.png -define png:bit-depth=4 PNG8:${name}4bpp.png
grit ${name}4bpp.png -gB4 -gT000000 -p
