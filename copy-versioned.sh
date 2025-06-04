#!/usr/bin/env bash

cp blade-engine.gba blade-engine-"$(date +'%H-%M-%S')"-"$(date +%F)"-"$(git rev-parse --short=10 HEAD)".gba
