#!/bin/env sh

cd build
cmake ..
make
mv main /usr/local/bin/fintui
