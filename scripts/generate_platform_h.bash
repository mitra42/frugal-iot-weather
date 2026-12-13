#!/bin/bash
# Regenerate platform.h from platformio.ini - run after ANY change to platformio.ini.
#
# platform.h gives the Arduino IDE the build flags PlatformIO gets from platformio.ini: each
# [env:...]'s -D flags become #defines under that board's guard. The library's _settings.h picks it
# up from the sketch directory. PlatformIO ignores it, so forgetting leaves only the Arduino build
# wrong, and nothing in `pio run` will tell you.
#
# Reads platformio.ini only, never the *-local.ini files, so no secret reaches platform.h.
# The generator is a byte-identical copy of the Frugal-IoT library's scripts/generate_platform_h.py.
# --esp32: every board here is an ESP32. --no-readme: README.md is written by hand.
set -e
cd "$(dirname "$0")/.."
exec python3 scripts/generate_platform_h.py --esp32 --no-readme
