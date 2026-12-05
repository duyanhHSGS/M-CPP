#!/usr/bin/env bash
set -e
python3 -m venv "$PWD/.venv-linux"
"$PWD/.venv-linux/bin/python" -m pip install fastmcp

cmake -S "$PWD" -B "$PWD/build" -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build "$PWD/build" --parallel