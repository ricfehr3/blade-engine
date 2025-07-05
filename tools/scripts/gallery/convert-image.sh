#!/bin/bash

set -eu

input_image="${1}"
name="${2:-output}"
output_dir="${3:-output}"

#grit_4bpp="-gt -gB4 -mRtp -mLs -gzl -ftc -pn16 -pT15"
#grit_8bpp="-gt -gB8 -mRtp -mLs -gzl -ftc -pn256 -pT255"
grit_4bpp="-gt -gB4 -mRtp -mLs -gzl -ftc -pn16 -pT15"
#grit_8bpp="-gt -gB8 -mRtp -mLs -gzl -ftc -pn256 -pTFF00FF"
grit_8bpp="-gt -gB8 -mRtp -mLs -gzl -ftc -pn256 -pT0"
#grit_4bpp="-gt -gB4 -mRtpf -mLs -ftc -pn16 -pT15"
#grit_8bpp="-gt -gB8 -mRtpf -mLs -ftc -pn256 -pT255"

mkdir -p "${output_dir}"

convert "${input_image}" -resize 240x160\! -colors 15 -type Palette -define png:color-type=3 "${output_dir}/${name}4bpp.png"
convert "${input_image}" -resize 240x160\! -colors 255 -type Palette -define png:color-type=3 "${output_dir}/${name}8bpp.png"

echo "${grit_4bpp}" > "${output_dir}/${name}4bpp.grit"
echo "${grit_8bpp}" > "${output_dir}/${name}8bpp.grit"
