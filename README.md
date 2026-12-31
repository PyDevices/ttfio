![Ten icons drawn by ttfio at 40 px: Wi-Fi, Bluetooth, battery, volume, settings, home, close, check, search and a microphone](assets/icons.png)

# ttfio

ttfio is the part of OmniPython that draws a TrueType font's glyphs as 8-bit
coverage masks, straight from the font's bytes, on MicroPython-compatible and
CircuitPython-compatible boards. Freeze a font into the firmware and it stays
in flash: the RAM it costs is one scratch buffer, 8 KB by default, and drawing
into a buffer you pass allocates nothing.

OmniPython firmware has ttfio built in. On stock MicroPython 1.29:

```python
import omip
omip.install("ttfio")
```

`omip` installs the native `.mpy` that fits your board. Run
`mip.install("github:PyDevices/omnipython/lib/omip.py")` once to put it on the
board. Plain `mip` can't choose a native file. On a desktop,
`pip install omnipython-desktop` gives the same API over FreeType.

See [ttfio in the native module catalogue](https://pydevices.github.io/native-modules/#ttfio)
for the boards and platforms it has been tested on.

```python
import ttfio

with open("icons20.ttf", "rb") as f:
    font = ttfio.Font(f.read())

w, h, x, y, advance = font.glyph(0xE8B8, 20)   # the "settings" icon at 20 px
mask = font.render(0xE8B8, 20)                 # w*h bytes, 0..255
for row in range(h):
    print("".join(" .:#"[v // 64] for v in mask[row * w:row * w + w]))
```

```text
      :##:      
      ####      
     .####.     
 :############: 
 ############## 
.#####.  .#####.
 .###.    .###. 
  ###      ###  
  ###      ###  
 .###.    .###. 
.#####.  .#####.
 ############## 
 :############: 
     .####.     
      ####      
      :##:      
```

[`tests/data/icons20.ttf`](tests/data/icons20.ttf) holds the ten Material
Symbols icons at the top of this page.

[API](#api) · [Examples](examples/) · [Roadmap](ROADMAP.md)

It is built for icon fonts such as Material Symbols, where one 20 KB font
holds every icon at every size, and works for any TrueType font.
[`examples/ttfio_simpletest.py`](examples/ttfio_simpletest.py) draws an icon
and prints it as text, then draws it again into a buffer of its own.
[`examples/ttfio_display.py`](examples/ttfio_display.py) sets a row of icons
on a baseline like text and shows them on a display through pygraphics.

## API

### `ttfio.Font(data, scratch=8192)`

`data` is the font file's bytes, or any buffer holding them. The font keeps a
reference and reads it in place, so a frozen `bytes` never leaves flash; a
font read from a file sits in RAM. `scratch` is the working memory every
render draws in, allocated once. 8192 bytes draws a Material Symbols icon at
up to 48 px; a detailed glyph at a large size needs more, and `scratch_peak`
says how much the renders so far have used.

Fonts are trusted data. A damaged or hostile font can make the drawing code
read outside it, so load only fonts you ship.

### `glyph(ch, px) -> (w, h, x, y, advance)` or `None`

`ch` is a character or a codepoint and `px` is the em size in pixels. `(x, y)`
is the mask's top-left corner from the pen on the baseline, with `y` negative
above it. `None` means the font has no glyph for `ch`; `has(ch)` asks the same
question.

### `render(ch, px, buf=None, *, stride=0) -> bytearray`

Draws the glyph as coverage, 0 to 255, into `buf` (rows `stride` bytes apart,
default the glyph's width) or into a new `bytearray`. Bytes outside the
glyph's box are left alone, so you can draw several glyphs into one mask.
A glyph that needs more scratch than the font has raises `MemoryError`, and
the font keeps working.

### `metrics(px) -> (ascent, descent, line_gap)`

The font's line metrics at `px`, rounded; descent is negative.

## How

The engine is Sean Barrett's
[stb_truetype](https://github.com/nothings/stb), with its memory requests
served from the font's scratch buffer: each render starts the buffer empty and
takes what it needs from it in order. Curves are flattened to a tenth of a
pixel, so an icon at 20 px holds the same ink as FreeType's unhinted drawing,
within 2 %. ttfio does not hint, so text at small sizes is softer than a
hinted desktop renderer draws it.

## A native .mpy for stock MicroPython

[`natmod/`](natmod) builds `ttfio.mpy` from this repository's C. It uses the
[native module build kit](https://github.com/PyDevices/micropython-natmod),
which the first build clones into `natmod/` (set `NATMOD_DIR` to use your own
checkout). Point `MPY_DIR` at a checkout of the MicroPython release the board
runs, with `mpy-cross` built, since a native file's format is tied to it:

```bash
git clone --branch v1.29.0 https://github.com/micropython/micropython
make -C micropython/mpy-cross
make -C natmod MPY_DIR="$PWD/micropython" ARCH=xtensawin
```

Copy `natmod/ttfio.mpy` onto the board as `/lib/ttfio.mpy`, and provide a
TrueType font separately.

| `ARCH` | Chips | Size |
|---|---|---|
| `xtensawin` | ESP32, ESP32-S3 | 17.8 KB |
| `rv32imc` | ESP32-C3, ESP32-C6, ESP32-P4 | 29.0 KB |
| `armv6m` | RP2040 | 26.5 KB |
| `armv7emsp` | RP2350 in Arm mode, STM32 with a single-precision FPU | 15.9 KB |
| `x64` | the unix port on a PC | 18.4 KB |

The `armv7emsp` file needs hard-float firmware and refuses to import
otherwise. Use RP2350 Arm firmware built from MicroPython commit
`7dea2c1e` or later, or STM32 firmware built for a single-precision FPU.

The build needs pyelftools and `ar` in the Python that Make runs, and that
architecture's GCC on `PATH`: Espressif's `xtensa-esp-elf` for `xtensawin`,
`riscv64-unknown-elf-gcc` with picolibc for `rv32imc`, and `arm-none-eabi-gcc`
with newlib for `armv6m` and `armv7emsp`.

On MicroPython a package folder, or a `.py`, wins over a `.mpy` of the same
name in the same folder, so remove any other `ttfio` from that folder.

## Build it into firmware

ttfio is a MicroPython user C module, and this repository is its folder. Clone
it, then name it in `USER_C_MODULES`:

```bash
make -C micropython/ports/unix submodules
make -C micropython/ports/unix USER_C_MODULES="$PWD/ttfio"
```

The ports that build with CMake, such as `rp2` and `esp32`, take the same
setting:

```bash
make -C micropython/ports/rp2 submodules
make -C micropython/ports/rp2 USER_C_MODULES="$PWD/ttfio"
```

## Tests

[`tests/test_ttfio.py`](tests/test_ttfio.py) checks the API on any port, and
[`tests/check_ttfio_freetype.py`](tests/check_ttfio_freetype.py) compares its
drawings with FreeType's on a PC (it needs numpy and freetype-py).

```bash
micropython tests/test_ttfio.py --out /tmp/ttf
python tests/check_ttfio_freetype.py /tmp/ttf
```

OmniPython is made by [PyDevices](https://pydevices.com).
