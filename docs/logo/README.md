# Logo

The Hotel Luigi logo: the name in angular capitals, with the H drawn as the hotel's front door. The H alone is the icon. Flat colors: gold #ffae2e, blue #3fb4ff, white #f4f6fb, navy #10162a.

| File | Use |
|---|---|
| `hotel-luigi-mark.svg` | The H alone, on a transparent background |
| `hotel-luigi-icon.svg` | The app icon: the H on a navy rounded tile |
| `hotel-luigi-lockup.svg` | The full name with white letters, for dark backgrounds |
| `hotel-luigi-lockup-on-light.svg` | The full name with near-black letters, for light backgrounds |
| `hotel-luigi.png` | `hotel-luigi-icon.svg` at 1024 px, for the Discord application: its app icon, and its Rich Presence art asset `hotel-luigi` (the upload takes the key from the file name) |

`launcher/ui/img/icon.png` (256 px) and `launcher/win32/launcher.ico` (16 to 256 px) are exported from `hotel-luigi-icon.svg`. So is `launcher/ui/img/icon.bmp` (128 px, 32 bit), the window's icon. `launcher/ui/img/logo.bmp` (1032 x 151 px) is the lockup with a dark blue outline and drop (#06305c), as the launcher reads pictures (8 bit, alpha in the palette, premultiplied): the name on the title screen.

The letters are drawn as shapes, so no font is needed.
