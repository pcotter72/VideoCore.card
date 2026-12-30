# Changelog of this fork

## 3.02 (30.12.2026)
- Pi 5 family: the sharp (nearest neighbour) filter has the values Linux uses, and no interpolation. The old values showed a faint copy of every line below it.

## 3.01 (30.12.2026)
- Pi 5 family: filter messages no longer write into the display list. Before, a picture in a low resolution could go black when a program changed the filter. The official card 2.0 has the same fault.
- Pi 5 family: filter messages now really change the filter.

## 3.00 (29.12.2026)
- Integer scaling of the Framethrower picture: no division by zero with a picture larger than the display.
- The version text ends with `v3.00`.

## 2.99 (29.12.2026)
- Integer scaling: no division by zero with a mode larger than the display. The mode is scaled down instead.
- Filter messages change the right words of the pointer plane on the Pi 4 family and no longer write to a wrong address on the Pi 5 family.
- Filter messages no longer change a picture that is shown 1:1, and change nothing when the display list memory is full.
- Dragging: the screen behind is hidden when nothing of it is left to see, or when lines would show beside a narrower screen in front.

## 2.98 (29.12.2026)
- Dragging on the Pi 3 and Pi 4 families: a screen of another size behind keeps its own scaling.

## 2.97 (27.12.2026)
- Dragging of whole screens (`SetSplitPosition`), for a Picasso96 that supports it.

## 2.50 (26.12.2026)
- One card for the Pi 3, Pi 4 and Pi 5 families: the original main branch with pull requests #5, #6 and #7.

2.98, 2.99, 3.00 and 3.01 were test versions and have no commits of their own.
