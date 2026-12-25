# Notices and attribution

Hotel Luigi (https://github.com/Zexyen/Hotel-Luigi)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public
License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later
version. This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
details. The full text is in `LICENSE`.

The runtime, the build tool and the launcher are [Affogato](https://github.com/Zexyen/Affogato), in `affogato/`. They come from
B2recomp (Copyright (C) 2026 K0NL, https://github.com/K0NL/B2recomp) and
[ssbu-recomp](https://github.com/Denkishi/ssbu-recomp) (Denkishi), and carry code of other projects:
[`affogato/NOTICE.md`](affogato/NOTICE.md) lists all of it, the third-party components a release has in it, and the tools used.
The files in `games/lm3/runtime` and `games/lm3/agbuild` started from Affogato's and are under the same licence.

| In this repository | Origin | Licence |
|---|---|---|
| `games/lm3/runtime/art/` | The Xbox button pictures of [port-assets](https://github.com/SomeoneIsWorking/port-assets) (the revision is in `xbox_art.h`; its SVGs are the source), by SomeoneIsWorking, drawn to pixels by [hotel-luigi](https://github.com/SomeoneIsWorking/hotel-luigi)'s `tools/hotel/art.py` (MIT) | MIT (`games/lm3/runtime/art/LICENSE`) |
| `games/lm3/launcher/ui/fonts/RussoOne-Regular.ttf`, and `games/lm3/runtime/RussoOne-pcmenu.ttf` made from it | [Russo One](https://fonts.google.com/specimen/Russo+One) | SIL Open Font License 1.1 (`OFL-RussoOne.txt` beside each) |
| `games/lm3/launcher/ui/fonts/MPLUSRounded1c-ExtraBold.ttf` | [M PLUS Rounded 1c](https://fonts.google.com/specimen/M+PLUS+Rounded+1c) | SIL Open Font License 1.1 (`OFL-MPLUSRounded1c.txt` beside it) |

## Not included

No code, data, assets, icons, fonts, firmware or keys of Nintendo or Next Level Games, and nothing generated from
them. Names of SDK functions and addresses used for interoperability appear in comments and in
`games/lm3/lifter/sdklift_roots.txt`. `games/lm3/agbuild/mod.rs` holds SHA-256 hashes and sizes of the supported
version's files, to check a player's dump before building.
