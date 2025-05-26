#!/bin/bash

set -e

MOUNT_DIR=floppy-mnt
DEV=/dev/sda

if ! sudo fdisk -l "${DEV}" | grep -q "USB UF000x" ; then
    echo "No Floppy Disk Found at ${DEV}!"
    exit 1
fi

rm -rf output

mkdir -p "${MOUNT_DIR}"
mkdir -p output

echo "Mounting Floppy Disk to Filesystem"
sudo mount "${DEV}" "${MOUNT_DIR}"

echo "Zipping Floppy Disk Images"
rm -f ../gallery/cam-pics.zip 

cp -v "${MOUNT_DIR}"/*.JPG output

zip ../gallery/cam-pics.zip output/*.JPG

echo "Removing Floppy Disk Images"
sudo rm -fv ${MOUNT_DIR}/*

echo "Unmounting Floppy Disk"
sudo umount "${MOUNT_DIR}"

sleep 3
