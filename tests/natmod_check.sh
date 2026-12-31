#!/bin/bash
# ttfio's tests against a native .mpy on a stock Unix port: the example, the
# API test, then FreeType's drawing of the same icons beside ttfio's.
# MICROPYTHON is the port and NATMOD_RUN the folder holding ttfio.mpy; the
# release workflow sets both.
set -euo pipefail
cp tests/data/icons20.ttf "$NATMOD_RUN/"
mkdir -p "$NATMOD_RUN/out"
(cd "$NATMOD_RUN" && MICROPYPATH=. timeout 30 "$MICROPYTHON" "$OLDPWD/examples/ttfio_simpletest.py")
MICROPYPATH="$NATMOD_RUN" timeout 120 "$MICROPYTHON" tests/test_ttfio.py --out "$NATMOD_RUN/out"
timeout 120 python3 tests/check_ttfio_freetype.py "$NATMOD_RUN/out"
