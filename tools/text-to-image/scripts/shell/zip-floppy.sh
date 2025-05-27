#!/bin/bash

set -e

if ! [ "$1" == "RUN_FOR_REAL" ]; then
    echo "Not running Forreal"
    exit 0
fi

if ! sudo fdisk -l "${FLOPPY_DEV}" | grep -q "USB UF000x" ; then
    echo "No Floppy Disk Found at ${FLOPPY_DEV}!"
    exit 1
fi

rm -rf output

mkdir -p "${FLOPPY_MOUNT_DIR}"
mkdir -p output

echo "Mounting Floppy Disk to Filesystem"
sudo mount "${FLOPPY_DEV}" "${FLOPPY_MOUNT_DIR}"

echo "Zipping Floppy Disk Images"
rm -f ../gallery/cam-pics.zip 

cp -v "${FLOPPY_MOUNT_DIR}"/*.JPG output

zip ../scripts/gallery/cam-pics.zip output/*.JPG

echo "Removing Floppy Disk Images"
sudo rm -fv ${FLOPPY_MOUNT_DIR}/*

echo "Unmounting Floppy Disk"
sudo umount "${FLOPPY_MOUNT_DIR}"

sleep 3
