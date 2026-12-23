// RGE_Color_Table — the colour-remap (palette map) object, vtable 0x61E15C: type
// +0x04, 256-entry nearest-colour table +0x08, eight saved dwords +0x0C..+0x28.
// Ctors 0x423260 (world file), 0x423380 (text line), 0x4233E0 (blend toward a
// tint); scalar deleting dtor 0x423360, dtor body 0x4235C0, save 0x4235F0.
// Owner header created by the S6 structure pass; S7 folded the TU-local view
// TPalMap4233E0 into it. The vtable word is a plain field (the ctors store it).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TDrawArea;                  // gfx/TDrawArea.hpp
class PaletteEntry;            // game/PalEntry422FF0.hpp

// vtable 0x61E15C (was C_vt61E15C)
class RGE_Color_Table {
public:
    PTRINT vptr_00;                 // +0x00 vtable word
    int type_04;                 // +0x04 type
    unsigned char* map_08;        // +0x08 256-entry nearest-colour table
    int f_0C, f_10, f_14, f_18, color_1c_i, f_20, f_24, f_28, f_2C, f_30;   // +0x0C..+0x30
    unsigned char b34, b35, b36, b37;                                 // +0x34..+0x37
    RGE_Color_Table* Init_423260(int fd);
    RGE_Color_Table* D_423360(int flags);   // 0x423360 scalar deleting dtor (slot 0)
    RGE_Color_Table* Init_423380(void* f, int type);
    RGE_Color_Table* Init_4233E0(TDrawArea* area, int percent, PaletteEntry* tint,
                            PaletteEntry* src);
    void Other_4235c0();
    void Save_4235F0(int fd);
};
