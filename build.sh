#!/usr/bin/env bash
set -e
cmake -S "$PWD" -B "$PWD/build" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF 
cmake --build "$PWD/build" --parallel