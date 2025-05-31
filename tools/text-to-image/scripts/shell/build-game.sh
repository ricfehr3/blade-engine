#!/bin/bash

pushd "${BL_BASE_DIR}"
make clean && make
popd

