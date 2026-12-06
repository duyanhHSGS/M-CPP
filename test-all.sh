#!/usr/bin/env bash

# Ctest here!
cd "$(dirname "$(realpath "$0")")"
set -e

cmake -S "$PWD" -B "$PWD/build" -DBUILD_TESTING=ON
cmake --build "$PWD/build" -j "$(nproc)"
ctest --test-dir "$PWD/build" --output-on-failure --no-tests=error

# python test (deprecate later i think)

# start the server since i make python test script wants server alive
setsid ./build/m-cpp dna_lottery_rng_seed/hardcoded_chad_army.json > build/server.log 2>&1 &
pid=$!
trap 'kill -- "-$pid" 2>/dev/null || true; wait "$pid" 2>/dev/null || true' EXIT

sleep 3
kill -0 "$pid"


failed=0
for test in its_over_holy_bp_autopsy/testing_*.py; do
    echo "Running $test"
    .venv-linux/bin/python -B "$test" || failed=1
done

exit "$failed"