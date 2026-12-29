# MonkiiBoard39

The full keyboard of the family. Thirty nine keys packed into a tidy ortholinear 40 percent layout, running on a Pro Micro style ATmega32U4 board. It shows up to your computer as an ordinary USB keyboard, so there are no drivers to chase and nothing to set up on the host side.

![The MonkiiBoard39 seen from an angle, black keycaps on a white plate](../Medias/MonkiiBoard39/MonkiiBoard39_angledview.jpg)

## How it is wired

The switches sit in a grid of four rows and ten columns. The rows go to pins A3, A2, A1 and A0, and the columns go to pins 9, 8, 7, 6, 5, 4, 10, 16, 14 and 15. The firmware pulls one row low at a time and reads the columns through their internal pull up resistors, so a pressed key drags its column low and the scanner knows exactly which switch moved. There is a thirty millisecond debounce on every key so a single press only ever registers once.

This board runs without diodes. That keeps the build cheap and simple, and it is perfectly happy for everyday typing where you are hitting one or two keys at a time. Press a bunch of keys at once that happen to line up in the grid and you can get the usual ghosting any diodeless board has, so it is not the board for mashing five keys together.

## Two ways to build it

You can hand wire the whole thing to the pins listed above, same as I did with the very first one, or you can order the PCB I designed for it and solder onto that instead. Both land on the exact same pins, no diodes either way.

Each build has its own sketch because the spacebar sits on a different column. Flash the wrong one and the spacebar will not type a space.

| Your build | Sketch to flash |
| --- | --- |
| PCB | [`MonkiiBoard39_PCB.ino`](firmware/PCB/MonkiiBoard39_PCB/MonkiiBoard39_PCB.ino) |
| Hand wired | [`MonkiiBoard39_Handwired.ino`](firmware/Handwired/MonkiiBoard39_Handwired/MonkiiBoard39_Handwired.ino) |

![The schematic for the MonkiiBoard39, thirty nine switches wired into a four by ten matrix with no diodes, plus the Arduino Pro Micro pinout](../Medias/MonkiiBoard39/MonkiiBoard39_PCB/MonkiiBoard39_schematics.png)

The full story of how that board came together, along with the files to get one made, lives in the [PCB folder](PCB/).

## The layout

![Top down view of the MonkiiBoard39 showing the full key layout](../Medias/MonkiiBoard39/MonkiiBoard39_topview.jpg)

The three upper rows carry a familiar qwerty arrangement. The top row runs q across to p, the home row runs a across to l and finishes with backspace, and the lower letter row runs z through the comma and the period and finishes with enter.

The bottom row is where the fun is. From left to right it runs control, shift, alt, Windows, the spacebar, delete, escape, tab and the layer key. Delete is only on the PCB sketch, on the hand wired one that key sends a space.

## Numbers and symbols

The last key on the bottom row is the layer key, and it is sticky just like the modifiers. Tap it once and the next key you press comes from the number and symbol layer, then you are back on letters. Double tap it to lock the layer on for longer runs of numbers, and tap it once more to unlock it. If you tapped it by accident, wait a moment and tap it again to cancel.

| Row | Keys on the layer |
| --- | --- |
| Top | `1` `2` `3` `4` `5` `6` `7` `8` `9` `0` |
| Home | `-` `=` `[` `]` `;` `'` `/` `\` `` ` `` Backspace |
| Lower | `_` `+` `{` `}` `:` `"` `?` `\|` `~` Enter |

The lower row is the shifted version of the row above it. For `!` through `)`, tap shift, then the layer key, then the number. These all assume your computer is set to a US keyboard layout.

## Sticky modifiers

Control, shift and alt live on the first three keys of the bottom row, and they work as sticky modifiers. Tap one and it arms itself quietly, then the next key you press comes through with that modifier held, and the moment you let that key go the modifier clears itself again. So you can fire something like control and c without ever holding two keys down at the same time, which sits nicely with the diodeless matrix.

## The double tap Windows key

The fourth key on the bottom row is the Windows key, and it carries a little extra smarts. A single tap arms it as a sticky modifier just like the others, so you can build combos such as Windows and d. Tap it twice quickly, inside about a third of a second, and it fires the Windows key on its own to pop the start menu open.

## The spacebar

The space stretches across the middle of the bottom row as a wide 2u key. On the PCB its switch sits on column 5, while the hand wired build uses column 6 or 7. The hand wired sketch sends a space for both of those columns.

## The case

![Side profile of the MonkiiBoard39 showing the plate and standoffs](../Medias/MonkiiBoard39/MonkiiBoard39_sideview.jpg)

The case folder holds the print ready plates for this board, a top plate that the switches clip into and a bottom plate that closes everything up. Drop them into your slicer as they are, no modelling needed. They come out nicely in PLA or PETG at around 0.2 millimeter layers with a few walls for a bit of stiffness.

## Flashing it

Open the sketch for your build in the Arduino IDE, pick the Arduino Leonardo or SparkFun Pro Micro board and hit upload. It only needs the Keyboard library that already ships with the IDE, so there is nothing extra to install.
