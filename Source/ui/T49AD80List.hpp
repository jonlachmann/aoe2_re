// T49AD80List — growable int list (0x49AD80..0x49AEB0; bodies in
// ui/free_ui.cpp): +0 data, +4 count, +8 capacity, +0xC growth step, +0x10
// locked flag. Used for the per-player unit lists (entries are unit pointers,
// see 0x49AEB0) and the sim object tile lists (sim/C_vt627094.cpp).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Action_Object;

class T49AD80List {
public:
    PTRINT* data_0;                  // +0x00
    int count_4;                  // +0x04
    int cap_8;                    // +0x08
    int grow_c;                   // +0x0C
    char locked_10;               // +0x10
    PTRINT& At(int i) { return data_0[i]; }
    T49AD80List* Init_49AD80(int cap, int grow);   // 0x49AD80 ctor
    void Free_49ADC0();                            // 0x49ADC0 dtor: free data_0
    PTRINT* Add_49ADD0(PTRINT v);                       // returns the new slot (eax; callers ignore it)
    void Grow_49AE00();
    void Remove_49AE60(PTRINT v);
    int Collect_49AEB0(int id, int type, int player, int x0, int y0, int x1, int y1, int cls,
                       RGE_Action_Object** out);
};
