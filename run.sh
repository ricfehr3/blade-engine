#!/bin/bash

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

mgba-qt "${SCRIPT_DIR}"/blade-engine.gba
