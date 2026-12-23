// tshape_tshape_51E7F0_shared2.hpp: TU-local records the files ui/tshape.cpp, ui/tshape_51E7F0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

// 0x51EFF0 — draw frame `frame` at (x, y) less its hotspot. With the 0x7407AC
// hardware path set, hand everything to the 0x7407B0 renderer (0x5DC6D0);
// otherwise set the optional 0x74079C colour-key/mask modes (0x619780), clip
// to the area (0x619820, height = min of the two +0x50 extents - 1), apply
// the optional colour (0x6199C0), blit (0x619BC0) and undo the mask mode.
class TDrawSys51E {
public:
    void Add_5DC6D0(void* data, TShpRow51E* row, int a3, int x, PTRINT y, int flags, PTRINT color,
                  int a8, int a9, int a10, void* shape, int frame);
};
