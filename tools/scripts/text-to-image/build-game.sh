#!/bin/bash

engine_base_dir="../../.."

pushd "${engine_base_dir}"
make clean && make
popd

