#!/bin/sh

CC=gcc-16
CXX=g++-16
AR=ar
MY_DIR=$(cd -- "$(dirname -- "$0")" && pwd)
BUILD_A=$MY_DIR/../build/ccshell.a
BUILD_O_DIR=$MY_DIR/../build/src

rm -f "$BUILD_A"
find "$BUILD_O_DIR" -name '*.o' ! -name 'main.cc.o' | xargs $AR qcs "$BUILD_A"
