// PaletteEntry — a 4-byte palette entry (the Win32 PALETTEENTRY layout: red, green, blue, flags), as
// GetPaletteEntries / IDirectDrawPalette::SetEntries and the game's palette tables use it.
#pragma once

struct PaletteEntry { unsigned char peRed, peGreen, peBlue, peFlags; };
