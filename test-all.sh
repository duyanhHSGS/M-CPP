#!/usr/bin/env bash

cd "$(dirname "$(realpath "$0")")"
setsid ./build/m-cpp dna_lottery_rng_seed/hardcoded_chad_army.json > build/server.log 2>&1 &
pid=$!
trap 'kill -- "-$pid" 2>/dev/null; wait "$pid" 2>/dev/null' EXIT
sleep 3 # cpp is fast!
failed=0
for test in its_over_holy_bp_autopsy/testing_*.py; do
    echo "Running $test"
    .venv-linux/bin/python -B "$test" || failed=1
done
ctest --test-dir build --output-on-failure || failed=1

exit "$failed"