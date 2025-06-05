#!/usr/bin/env bash

cp blade-engine.gba blade-engine-"$(date +%F)"-"$(date +'%H-%M-%S')"-"$(git rev-parse --short=10 HEAD)".gba
