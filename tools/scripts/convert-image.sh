#!/bin/bash

input_image="$1"

magick "$input_image" -resize 240x160\! -colors 256 -type Palette output.png
