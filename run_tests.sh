#!/bin/bash
# Run native unit tests for m5paper-weather
# Usage: ./run_tests.sh
set -e

cd "$(dirname "$0")"
CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -D UNIT_TEST -I src"

# ArduinoJson (header-only, host-compatible) from the PlatformIO libdeps cache,
# needed by tests that exercise the /api/states parsing helpers
if [ -d ".pio/libdeps/m5stack-fire/ArduinoJson/src" ]; then
    CXXFLAGS="$CXXFLAGS -I .pio/libdeps/m5stack-fire/ArduinoJson/src"
fi
OUT_DIR="${TMPDIR:-/tmp}/m5paper-tests"
mkdir -p "$OUT_DIR"

FAILED=0

for test_dir in test/test_*/; do
    name=$(basename "$test_dir")
    test_src=$(ls "$test_dir"test_*.cpp 2>/dev/null | head -1)
    if [ -z "$test_src" ]; then continue; fi
    bin="$OUT_DIR/$name"
    echo "=== Building $name ==="
    $CXX $CXXFLAGS -I "$test_dir" "$test_src" -o "$bin"
    echo "=== Running $name ==="
    if ! "$bin"; then
        FAILED=1
    fi
    echo ""
done

if [ "$FAILED" -eq 0 ]; then
    echo "All tests passed."
else
    echo "Some tests FAILED."
    exit 1
fi
