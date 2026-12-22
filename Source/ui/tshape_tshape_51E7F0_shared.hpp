// tshape_tshape_51E7F0_shared.hpp: TU-local records the files ui/tshape.cpp, ui/tshape_51E7F0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// One 0x20-byte frame row of the shape's +0x10 table (row 0 is the header).
struct TShpRow51E { int f00, f04, f08, f0c, w10, h14, hx18, hy1c; };

struct TShapeComment51E { int w[6]; };

// 0x51F850..0x51F9B0 — the dirty-span recorder used while drawing shapes:
// an open run (+start/+length) and a growable {start, end} pair list.
struct TSpan51F {
    int start;
    int end;
};
