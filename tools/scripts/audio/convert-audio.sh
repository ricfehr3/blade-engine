#!/bin/bash

mp3="$1"
name="$2"

echo ""
echo "Converting mp3 to headerfile"

sox -v 1.3 -G "${mp3}" -b 8 -e signed-integer -c 1 -r 16000 -G "sound_${name}.raw" dither

python "./make_header_from_raw.py" "sound_${name}.raw" "sound_${name}"

