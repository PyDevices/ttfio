# AGENTS.md

- Tests need a MicroPython with ttfio in it, built from v1.29.0 with `USER_C_MODULES=<this folder>` ([README](README.md#build-it-into-firmware)), or `ttfio.mpy` on `MICROPYPATH`. Run `tests/test_ttfio.py --out DIR`, then `python3 tests/check_ttfio_freetype.py DIR` (needs numpy and freetype-py).
- The examples open `icons20.ttf` from the current directory: copy `tests/data/icons20.ttf` beside them.
- A folder named `ttfio` in the current directory imports as an empty package, so run tests from somewhere that has none.
- `src/mod_ttfio.c` is both the firmware binding and the native module's: keep the module tables that only firmware uses under `#if !MICROPY_ENABLE_DYNRUNTIME`, and see the [kit's traps](https://github.com/PyDevices/micropython-natmod) before adding statics.
- CircuitPython's espressif port builds this C with `-Werror` on float-equal, double-promotion and cast-align, which the unix port allows.
- List any change to `third_party/stb_truetype/` in its `ORIGIN.txt`.
- The native build needs `MPY_DIR`, pyelftools and `ar`; `NATMOD_KIT_REF` in `natmod/Makefile` pins the kit.
- On a board, a frozen `ttfio` wins over `/lib` on MicroPython and CircuitPython.
- Releases are tagged `vX.Y.Z` and each new one is marked latest.
- Examples follow one style. Start a file under `examples/` with the three REUSE licence lines, then a docstring: a one-line imperative summary, a short paragraph on what it shows, then `Needs:`, `Run it:` and `Tested on:` in that order, naming only where it ran. Put settings under `# Change these to match your setup.` and a full-sentence comment above each step. Leave out issue numbers, bench port names and session history. A style-only rewrite never changes behaviour.
