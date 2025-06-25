#!/usr/bin/env bash

cp blade-engine.gba old_roms/blade-engine-"$(date +%F)"-"$(date +'%H-%M-%S')"-"$(git rev-parse --short=10 HEAD)".gba
