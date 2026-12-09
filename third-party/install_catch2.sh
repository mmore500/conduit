#!/bin/sh

cd "$(dirname "$0")"

cd Catch
cmake -Bbuild -H. -DBUILD_TESTING=OFF
cmake --build build/ --target install
