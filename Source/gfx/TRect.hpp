// TRect — a 16-byte rectangle in the Win32 RECT layout (left, top, right, bottom), as the draw areas,
// panels, the mouse pointer and the GDI / DirectDraw calls take it.
#pragma once

struct TRect { int left, top, right, bottom; };
