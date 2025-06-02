#!/bin/bash

#set -e

mkdir -p "${FLOPPY_MOUNT_DIR}"

function cleanup {
    echo "Unmounting Floppy Disk"
    sudo umount "${FLOPPY_MOUNT_DIR}" || true
}

trap cleanup EXIT

if ! [ "$1" == "RUN_FOR_REAL" ]; then
    echo "Not running Forreal"
    exit 0
fi

if ! sudo fdisk -l "${FLOPPY_DEV}" | grep -q "FD-05PUB" ; then
    echo "No Floppy Disk Found at ${FLOPPY_DEV}!"
    exit 1
fi

rm -rf "${OUTPUT_DIR}"
mkdir -p "${OUTPUT_DIR}"

echo "Mounting Floppy Disk to Filesystem"
sudo mount "${FLOPPY_DEV}" "${FLOPPY_MOUNT_DIR}"

echo "Zipping Floppy Disk Images"
rm -f "${BL_BASE_DIR}/tools/scripts/gallery/cam-pics.zip"

cp -v "${FLOPPY_MOUNT_DIR}"/*.JPG "${OUTPUT_DIR}"

zip "${BL_BASE_DIR}/tools/scripts/gallery/cam-pics.zip" "${OUTPUT_DIR}"/*.JPG

#echo "Removing Floppy Disk Images"
#sudo rm -fv ${FLOPPY_MOUNT_DIR}/*

sleep 3
