#!/usr/bin/env bash

pushd ../../../..
make clean
make GAME=gallery -j4
popd
