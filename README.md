# VideoCore.card 3.02 (fork, test version)

Picasso96 driver for the HDMI output of a Raspberry Pi on a PiStorm with [Emu68](https://github.com/michalsc/Emu68).

This is a fork of Michal Schulz's [VideoCore.card](https://github.com/michalsc/VideoCore.card). **It is not the official card.** The official one is part of [Emu68-tools](https://github.com/michalsc/Emu68-tools/releases).

## What is different

- Whole screens can be dragged, if Picasso96 supports it (see below). On the Pi 3 and Pi 4 family a screen of another size behind is shown in its own size. On the Pi 5 family only screens of the same size can be dragged.
- Pi 5 family: changing the scaling filter while the card runs no longer turns the picture black, and the sharp filter is really sharp.
- Integer scaling no longer divides by zero with a mode larger than the display.
- The filter settings change the right words of the mouse pointer on the Pi 4 family.
- Contains the open pull requests [#5](https://github.com/michalsc/VideoCore.card/pull/5) (flype) and [#6](https://github.com/michalsc/VideoCore.card/pull/6) (Frenika-1977), and the merged [#7](https://github.com/michalsc/VideoCore.card/pull/7) (Claude Schwarz).

All changes are in [CHANGELOG.md](CHANGELOG.md).

## Requirements

- Emu68 26.0. The interrupt libraries the card can use (`gic400.library`, `arm-intc.library`) are inside it. Nothing new is needed in `config.txt`.
- Picasso96. The card works with the free `rtg.library` 40.39. Dragging needs a newer one; it worked with 43.787 (Compute Module 5) and 44.163 (Pi 4 B).

## Tested

On Amigas with a PiStorm and CaffeineOS. Each result names its version; the results of 3.00 are not results of 3.02.

| Version | Board | Emu68 | Result |
| --- | --- | --- | --- |
| 3.02 | Compute Module 5 (Amiga 1200) | official 26.0 | good: picture, pointer, low resolutions, filter on and off, an emulator, dragging of same-size screens |
| 3.02 | Pi 4 B (Amiga 500) | 26.0, own build | good: picture, pointer, low resolutions, changing screens, dragging |
| 3.02 | Pi 3 A+ (Amiga 2000) | 26.0, own build | good: picture, pointer, low resolutions, changing screens |
| 3.00 | Compute Module 4 (Amiga 600) | official 26.0 and own build | good: picture, pointer, second screen; also started from power off with the previous card and installed and removed with the scripts |
| 3.00 | Pi 3 A+ (Amiga 2000) | 26.0, own build | good: picture, pointer, second screen, 320x240 |
| 3.00 | Pi 4 B (Amiga 500) | 26.0, own build | good: dragging, also with another screen size behind |
| 3.00 | Compute Module 5 (Amiga 1200) | official 26.0 | good, but low resolutions went black, see 3.02 in the changelog |

The own build is Emu68 26.0 with two small fixes, which the card does not need.

**Not tested:** 3.02 on a Compute Module 4 (its drawing and display code is the same as in 3.00, only the part that takes the filter commands has changed), AmigaOS 3.2, Pi 5 board, Pi 3 B, 3 B+, Zero 2 W, a Framethrower picture, dragging on the Compute Module 4 and the Pi 3, the way back from the boot menu on a Compute Module 5, integer scaling with a mode larger than the display (simulated on a PC only), long use.

## Known problems

- When a screen is dragged all the way down, a screen of another size behind may jump at the very end (from the source, not seen).
- A 1920x1200 screen in front could not be dragged on the Pi 4 B; the reason is not known.
- Pi 3 and Pi 4 families: the sharp filter has the values of the original card, which mix two neighbouring lines (from the source, not looked at).

## Install and way back

Install it only over an official VideoCore.card 1.5 or newer that works already, and only if you can see the Amiga's own video output: without it there is no way back from a black picture. Try the way back before you install. The steps are in `README.txt` in the archive.

## Build

AmigaOS gcc 6.5.0b (`m68k-amigaos-gcc`), CMake, Ninja and `sfdc`:

```
git clone --recursive -b caos-3.02 https://github.com/pcotter72/VideoCore.card
cmake -S VideoCore.card -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=<your toolchain file> -DCMAKE_C_FLAGS=-fno-peephole2
cmake --build build
```

The released file (41444 bytes, CRC32 `18599F07`) was built before the last commit was made. To get exactly that file, add its version text:

```
'-DCARD_VERSTRING=$VER: VideoCore 3.2 (30.12.2026) git:4825327,dirty,v3.02'
```

This needs the same compiler: gcc 6.5.0b from [pcotter72/gcc](https://github.com/pcotter72/gcc), branch `fix/amiga6-bbb-off`.

## Licence and credits

The original [VideoCore.card](https://github.com/michalsc/VideoCore.card) by Michal Schulz names no licence for the whole project, so this fork cannot name one either. The notices in the files are kept as they are:

- **MPL 2.0** ([text](https://mozilla.org/MPL/2.0/)): `src/mbox.c`, `src/vpu/block_copy.s`, `include/common/compiler.h`, `cmake/*.cmake`, most files of the submodule `unicam.resource`, most files of the submodule `devicetree.resource`, and the submodules `gic400.library` and `arm-intc.library`.
- **GPL-2.0-only** ([text](https://www.gnu.org/licenses/old-licenses/gpl-2.0.html)): `src/vc4-regs-unicam.h` (Raspberry Pi Trading). It is used by `src/unicam.c` only.
- `src/boardinfo.h` and `src/settings.h` are driver headers of Picasso96. Most of their lines are also in the [P96 driver development archive](https://wiki.icomp.de/wiki/P96_Driver_Development), which is under CC-BY 4.0.
- All other files name no licence.

All rights stay with the authors: Michal Schulz (the driver), flype, Claude Schwarz, Frenika-1977 and AmigaDev. If one of them objects to this version, please open an issue.
