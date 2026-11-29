#!/bin/sh
# Builds and runs the standalone resampler test
set -e
cd "$(dirname "$0")"
mkdir -p build
for f in resample resamplesubs filterkit; do
  ${CC:-cc} -O2 -w -c "../Source/resample/$f.c" -o "build/$f.o"
done
${CXX:-c++} -std=c++17 -O2 resampler_test.cpp build/*.o -lm -o build/resampler_test
./build/resampler_test
