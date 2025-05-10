#!/usr/bin/env bash

BIN_NAME="video-test-gba"

echo "Starting mgba debug sesh"
mgba -g "${BIN_NAME}.gba" &
mgba_pid=$!

cleanup() {
    echo "Cleaning up..."
    echo "Killing mgba pid"
    kill "${mgba_pid}" 2</dev/null
}

trap cleanup EXIT INT TERM

echo "Starting gdb sesh"

gdb -x gdb_init "${BIN_NAME}.elf"

echo "Finishing gdb sesh"
