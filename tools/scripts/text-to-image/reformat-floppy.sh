#!/bin/bash

set -e

if [ ! "$1" = "-ARE-YOU-SURE" ]; then
    echo "Not doing anything"
    sleep 1
    echo "But Not failing either"
    sleep 1
    exit 0
fi

DEV="/dev/sda"  # ⚠️ CHANGE THIS to the actual device you want to format

if [[ "$(lsblk -no RM "$DEV")" != "1" ]]; then
    echo "Not a removable device! Aborting."
    exit 1
fi

#if [[ "$DEV" == "/dev/sda" ]]; then
    #read -p "WARNING: /dev/sda is often the system disk. Are you ABSOLUTELY sure? (yes/no) " confirm
    #if [[ "$confirm" != "yes" ]]; then
        #echo "Aborted."
        #exit 1
    #fi
#fi

echo "Unmounting any mounted partitions..."
umount "${DEV}"* 2>/dev/null || true

echo "Wiping partition table..."
wipefs -a "$DEV"

echo "Writing DOS partition table..."
sfdisk "$DEV" <<EOF
label: dos
label-id: 0x00000000
unit: sectors
EOF

sleep 1

echo "Formatting as FAT12..."
mkfs.fat -F 12 -n "FLOPPY" "${DEV}"

echo "Done! $DEV is now a 1.44MB floppy"

