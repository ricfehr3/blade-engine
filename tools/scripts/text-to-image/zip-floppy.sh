#!/bin/bash

echo "This is a big test"
echo "This is a big test"
echo "This is a big test"
echo "This is a big test"

sleep 1

echo "This is a big test"
echo "This is a big test"
echo "This is a big test"
echo "This is a big test"

sleep 2

exit 0

MOUNT_DIR=floppy-mnt

sudo mount /dev/sda "${MOUNT_DIR}"
zip ../gallery/cam-pics.zip "${MOUNT_DIR}"/*.JPG
sudo umount "${MOUNT_DIR}"
