#!/usr/bin/env bash

zipfile="$1"
email="$2"

echo "Hey, thanks for your support! Here is your pictures and gba rom. Check out rf3.xyz when I actually get around to updating it, lol." | mutt -s "Your Gallery Pictures and GBA ROM" -a "${zipfile}" -- "${email}"
