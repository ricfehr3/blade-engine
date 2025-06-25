#!/bin/bash

# Set your image and source directory
IMAGE="devkitpro/devkitarm:20250102"   # or whatever image you built
SRC_DIR="$(pwd)"                     # current dir, or override with $1
MOUNT_PATH="/blade-engine"

# Optional override for source dir
if [ -n "$1" ]; then
  SRC_DIR="$1"
fi


# Run the container
docker run --rm -it \
  --user $(id -u):$(id -g) \
  -v "${SRC_DIR}:${MOUNT_PATH}" \
  -w "${MOUNT_PATH}" \
  "${IMAGE}" \
  make

