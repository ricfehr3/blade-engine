#!/bin/bash

#shopt -s nullglob

#function usage() {
    #echo "Usage: "
    #echo "    ./$(basename $0) <images.zip>"
    #echo ""
    #echo "Must be ran in same directoy as \`convert-image.sh\`"
    #echo "Images.zip IS NOT searched recursively"
    #echo "Images.zip should ONLY contain images"
    #echo ""
#}

input_zip="${1}"
input_dir="extract"
output_dir="output"
file_pfx="file"
file_num=0

rm -r "${output_dir}" "${input_dir}"

unzip -j "${input_zip}" -d "${input_dir}"

for file in ${input_dir}/*; do
    file_path="$(readlink -f ${file})"
    #echo "converting: ${file} at ${file_path}, image number: ${file_num}"
    ./convert-image.sh "${file_path}" "${file_pfx}${file_num}_" "${output_dir}"
    ((file_num++))
done

header_file="${output_dir}/image_assets.h"
impl_file="${output_dir}/image_pairs.h"
mapped_file="/tmp/asset_map.h"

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
echo "BL_STRUCT GalleryImagePair {" >> "${impl_file}"
echo "    bl_u32 hi_res;" >> "${impl_file}"
echo "    bl_u32 low_res;" >> "${impl_file}"
echo "} GalleryImagePair;" >> "${impl_file}"
echo "" >> "${impl_file}"
echo "#define IMAGE_PAIR_NUM ${file_num}" >> "${impl_file}"
echo "static GalleryImagePair _image_pairs[IMAGE_PAIR_NUM] = {" >> "${impl_file}"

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

    #echo "${file_4bpp_pfx}"
    #echo "${file_8bpp_pfx}"
    #echo "${header_4bpp}"
    #echo "${header_8bpp}"
    #echo "${file_4bpp_caps}"
    #echo "${file_8bpp_caps}"
    #echo ""

    echo "#include \"${header_4bpp}\"" >> "${header_file}"
    echo "#include \"${header_8bpp}\"" >> "${header_file}"

    echo "    X(${file_4bpp_caps}, ${file_4bpp_pfx}, 4) \\" >> "${mapped_file}"
    echo "    X(${file_8bpp_caps}, ${file_8bpp_pfx}, 8) \\" >> "${mapped_file}"

    # Implementation
    echo "    {" >> "${impl_file}"
    echo "        .hi_res = BL_IMAGE_${file_8bpp_caps}," >> "${impl_file}"
    echo "        .low_res = BL_IMAGE_${file_4bpp_caps}" >> "${impl_file}"
    echo "    }," >> "${impl_file}"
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

engine_base_dir="../../.."
gallery_base_dir="${engine_base_dir}/games/gallery"

# copy it over
ln -srf "${output_dir}" "${gallery_base_dir}/graphics"
ln -srf "${header_file}" "${gallery_base_dir}"
ln -srf "${impl_file}" "${gallery_base_dir}"

pushd "${engine_base_dir}"
make clean && make
popd
