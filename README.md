# M-CPP 
please get 20 point i want 20 point!

MCP gateway written in pure human code in cpp
tornadoing all your mcp execuables into one
works only for linux machines

this will be super useful if you want to have 1 endpoint
of all of your mcp servers without remaking the thing

also i love watching bp edits

## requirements

for building from source
- linux of course! 
- full c, cpp dev tools
- compiler that can compile cpp 23
- cmake 3.20+
- nlohmann/json (cmake will download for you,  this need internet)

for testing the examples, those are for testing, and its optional
- python3, fastmcp  
- spd-say and libespeak-ng.so.1

# Build the thing!

for release mode, open a terminal in the project root and run:
```bash
bash build.sh
```
it will be built in release mode, your executable is now in `build/m-cpp`

for dev mode, the build will be in debug mode, and it will install python dependancies for you so you can run tests:
```bash
bash build-dev.sh
```

OR just skip the torturous route and download the exe i release (no virus)

# Run.

usage is 
```bash
m-cpp <config.json>
```
example that you can use rn: 
```bash
./build/m-cpp dna_lottery_rng_seed/hardcoded_chad_army.json
```

it will listen on port 6776, 67!

# config
look at the example json, its quite self explanatory

# test
this requires dev mode, check the test yourself and run this
```bash
bash test-all.sh
```
it will start sv, run python tests, and ctests.

## test results

result is incredible! cpu not even in optimized mode btw
native machine code really is sth!
result of loadtesting, testing_load.py
holy 6,582 RPS (debug mode btw)

| clients | Req/sec | p95 | deformity |
| ---: | ---: | ---: | ---: |
| 1 | 5,525.99 | 0.22 ms | 0.00% |
| 10 | 6,582.13 | 2.33 ms | 0.00% |
| 50 | 5,870.98 | 13.33 ms | 0.00% |
| 100 | 5,541.89 | 16.12 ms | 0.00% |

the jason jbg tests passed, check it yourself
