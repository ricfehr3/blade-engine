#!/bin/bash

#shopt -s nullglob

input_zip="${1}"
project_dir="${2}"
input_dir="${3}"
output_dir="${project_dir}/output"
file_pfx="file"
file_num=0

grit_4bpp="-gt -gB4 -mRtp -mLs -gzl -ftc -pn16 -pT15"
#grit_8bpp="-gt -gT -gB8 -mRtp -mLs -gzl -ftc -pn256 -pT-1"
grit_8bpp="-gt -gT -gB8 -mLs -gzl -ftc -pn256 -pT-1"
#grit_8bpp="-gt -gB8 -mRtp -mLs -gzl -ftc -pn256 -pT255"
#grit_8bpp="-gt -gB8 -mRtp -mLs -gzl -ftc -pn256 -pT-1"

function usage() {
    echo "Usage: "
    echo "    ./$(basename $0) <images.zip>"
    echo ""
    echo "Must be ran in same directoy as \`convert-image.sh\`"
    echo "Images.zip IS NOT searched recursively"
    echo "Images.zip should ONLY contain images"
}

function convert-image() {
    local input_image="${1}"
    local name="${2:-output}"
    local output_dir="${3:-output}"

    #grit_4bpp="-gt -gB4 -mRtpf -mLs -ftc -pn16 -pT15"
    #grit_8bpp="-gt -gB8 -mRtpf -mLs -ftc -pn256 -pT255"

    convert "${input_image}" -resize 240x160\! -colors 8 -type Palette +dither -auto-gamma -auto-level "${output_dir}/${name}4bpp.png" 2>&1 > /dev/null
    convert "${input_image}" -resize 240x160\! -colors 256 -colorspace RGB -depth 8 +dither -posterize 255 -auto-gamma -auto-level "${output_dir}/${name}8bpp.png" 2>&1 > /dev/null

    echo "${grit_4bpp}" > "${output_dir}/${name}4bpp.grit"
    echo "${grit_8bpp}" > "${output_dir}/${name}8bpp.grit"
}

if [ -z "${input_zip}" ]; then
    usage
    exit 1
fi

echo "$(basename $0) Configuration"
echo "Input Zipfile: ${input_zip}"
echo "Zipfile extract directory: ${input_dir}"
echo "Asset output directory: ${output_dir}"
echo "Output file prefix: ${file_pfx}"

echo "Removing existing extract/output dirs"
rm -rf "${output_dir}" "${input_dir}"

mkdir -p "${output_dir}"

echo "Extracting input zip file"
unzip -j "${input_zip}" -d "${input_dir}"

find "${input_dir}" -depth -name "* *" | while read -r file; do
    mv "$file" "$(echo "$file" | tr -d ' ')"
done

# TODO: stinky! buttons needs to be in a variable if anything but theres a lot of stink with this hyper specific stuff.
# FIND A GENERIC WAY. I guess that means using my own image asset generation stuff only, and thats okay if its easy.
#ln -sr assets/buttons/* "${output_dir}"
#ln -sr assets/intro/* "${output_dir}"
#ln -sr "${MENU_FINAL_IMG}" "${output_dir}"
#ln -sr "${MENU_GRIT}" "${output_dir}"

for file in ${input_dir}/*; do
    file_path="$(readlink -f ${file})"
    echo "    converting: ${file}, image number: ${file_num}"
    convert-image "${file_path}" "${file_pfx}${file_num}_" "${output_dir}"
    ((file_num++))
done

header_file="${output_dir}/image_assets.h"
impl_file="${output_dir}/image_pairs.h"
mapped_file="/tmp/asset_map.h"

echo "Asset header file: ${header_file}"
echo "Asset implementation file: ${impl_file}"
echo "Asset map file: ${mapped_file}"

echo "Generating asset header file"

header_guard="IMAGE_ASSETS_H"
impl_guard="IMAGE_PAIR_IMPL_H"

echo "#ifndef ${header_guard}" > "${header_file}"
echo "#define ${header_guard}" >> "${header_file}"
echo "" >> "${header_file}"

echo "#define BL_MAPPED_IMAGE_LIST \\" > "${mapped_file}"

# Implementation
echo "#ifndef ${impl_guard}" > "${impl_file}"
echo "#define ${impl_guard}" >> "${impl_file}"
echo "" >> "${impl_file}"
echo "#include \"bl_common.h\"" >> "${impl_file}"
echo "" >> "${impl_file}"
#echo "BL_STRUCT GalleryImagePair {" >> "${impl_file}"
#echo "    bl_u32 hi_res;" >> "${impl_file}"
#echo "} GalleryImagePair;" >> "${impl_file}"
#echo "" >> "${impl_file}"
echo "#define IMAGE_PAIR_NUM ${file_num}" >> "${impl_file}"
#echo "static GalleryImagePair _image_pairs[IMAGE_PAIR_NUM] = {" >> "${impl_file}"
echo "static bl_ImageType _intro_image_pairs[2] = {" >> "${impl_file}"
echo "    BL_IMAGE_INTRO," >> "${impl_file}"
echo "    BL_IMAGE_INTRO_SECOND," >> "${impl_file}"
echo "};" >> "${impl_file}"

echo "static bl_ImageType _image_pairs[IMAGE_PAIR_NUM] = {" >> "${impl_file}"

# custom intro shit
echo "#include \"intro.h\"" >> "${header_file}"
echo "#include \"intro_second.h\"" >> "${header_file}"
echo "#include \"theme_a.h\"" >> "${header_file}"
echo "#include \"theme_b.h\"" >> "${header_file}"
echo "#include \"theme_c.h\"" >> "${header_file}"
echo "#include \"about_screen.h\"" >> "${header_file}"
echo "#include \"options_screen.h\"" >> "${header_file}"
echo "    X(INTRO, intro, 8) \\" >> "${mapped_file}"
echo "    X(INTRO_SECOND, intro_second, 8) \\" >> "${mapped_file}"
echo "    X(THEME_A, theme_a, 8) \\" >> "${mapped_file}"
echo "    X(THEME_B, theme_b, 8) \\" >> "${mapped_file}"
echo "    X(THEME_C, theme_c, 8) \\" >> "${mapped_file}"
echo "    X(ABOUT_SCREEN, about_screen, 8) \\" >> "${mapped_file}"
echo "    X(OPTIONS_SCREEN, options_screen, 4) \\" >> "${mapped_file}"

for ((i = 0; i < file_num; i++)); do
    file_4bpp_pfx="${file_pfx}${i}_4bpp"
    file_8bpp_pfx="${file_pfx}${i}_8bpp"

    file_4bpp_caps="$(echo "${file_4bpp_pfx}" | tr '[:lower:]' '[:upper:]')"
    file_8bpp_caps="$(echo "${file_8bpp_pfx}" | tr '[:lower:]' '[:upper:]')"

    header_4bpp="${file_4bpp_pfx}.h"
    header_8bpp="${file_8bpp_pfx}.h"

    grit_4bpp="${file_4bpp_pfx}.grit"
    grit_8bpp="${file_8bpp_pfx}.grit"

    png_4bpp="${file_4bpp_pfx}.png"
    png_8bpp="${file_8bpp_pfx}.png"

    echo "#include \"${header_4bpp}\"" >> "${header_file}"
    echo "#include \"${header_8bpp}\"" >> "${header_file}"

    echo "    X(${file_4bpp_caps}, ${file_4bpp_pfx}, 4) \\" >> "${mapped_file}"
    echo "    X(${file_8bpp_caps}, ${file_8bpp_pfx}, 8) \\" >> "${mapped_file}"

    # Implementation
    echo "    BL_IMAGE_${file_8bpp_caps}," >> "${impl_file}"
    #echo "    {" >> "${impl_file}"
    #echo "        .hi_res = BL_IMAGE_${file_8bpp_caps}," >> "${impl_file}"
    #echo "    }," >> "${impl_file}"
done


# Implementation
echo "};" >> "${impl_file}"
echo "" >> "${impl_file}"
echo "#endif // ${impl_guard}" >> "${impl_file}"

# Mapped
echo "" >> "${mapped_file}"

# finish header
echo "" >> "${header_file}"
echo "" >> "${header_file}"
cat "${mapped_file}" >> "${header_file}"
echo "" >> "${header_file}"
echo "#endif // ${header_guard}" >> "${header_file}"

engine_base_dir="../.."
gallery_base_dir="${engine_base_dir}/games/gallery"

#ls "${engine_base_dir}"

# copy it over
#ln -srf "${output_dir}" "${gallery_base_dir}/graphics"
#ln -srf "${header_file}" "${gallery_base_dir}"
#ln -srf "${impl_file}" "${gallery_base_dir}"

#pushd "${engine_base_dir}"
#make clean && make
#popd
