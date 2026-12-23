// TScreenPanel — base of the full-screen panels, vtable 0x622F54. Its set-active (0x4B9BB0, slot
// +0xD0) fades the palette when the screen changes. sizeof 0x7E4: it adds no fields of its own.
#pragma once
#include "ptrint.h"
#include "ui/C_vt622060.hpp"

// vtable 0x622F54 (was C_vt622F54)
class TScreenPanel : public TEasy_Panel {
public:
    void SetActive_4B9BB0(int a1);
    TScreenPanel* D_4B9B10(int flags);   // 0x4B9B10 scalar deleting dtor (slot 0)
    TScreenPanel* Init_4B9B30(char* name);
    void Dtor_4B9B50();
    int Setup_4B9B60(PTRINT a1, PTRINT a2, int a3, int a4);
    int M_4B9BA0();
    void Draw_4B9B90();           // slot +0x30: the TEasy_Panel draw
};
