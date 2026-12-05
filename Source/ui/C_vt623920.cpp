// C_vt623920 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4c3b60 {
public:
    void Other_4c3b60();
};
class Sd4C3B40 {
public:
    Sd4C3B40* D_4C3B40(int flags);
};
MATCH_FUNC(0x4C3B40)
Sd4C3B40* Sd4C3B40::D_4C3B40(int flags)
{
    ((Td4c3b60*)this)->Other_4c3b60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// ---- vtable-0x623920 row class (ctor 0x4C3B60, size past +0x1C48) ----
// One 0x38-byte row of the +0x3C table, passed to 4C3CD0 by address (+9 state).
struct S4C3Row {
    char pad_00[9];
    unsigned char state_09;      // +0x09
    char pad_0a[0x14 - 0x0a];
    int field_14;                // +0x14
    char pad_18[0x20 - 0x18];
    int field_20;                // +0x20
    int field_24;                // +0x24
    int field_28;                // +0x28
};
// One 0x10-byte entry of the +0x15E8 table (x,y,id,value).
struct S4C3Entry {
    int x;                       // +0x00
    int y;                       // +0x04
    int id;                      // +0x08
    int value;                   // +0x0C
};
// Row at +0x38 whose +0x48 word is read by 4C3CD0.
class S4C3Map {
public:
    char pad_00[0x48];
    short field_48;              // +0x48
};

class C_vt623920 {
public:
    char pad_00[0x14];
    int width_14;                // +0x14
    int height_18;               // +0x18
    char pad_1c[0x38 - 0x1c];
    S4C3Map* map_38;             // +0x38
    char pad_3c[0x15e8 - 0x3c];
    S4C3Entry entries_15e8[99];  // +0x15E8..+0x1C18
    int count_1c18;              // +0x1C18

    void M_4C3CD0(S4C3Row* a2);
    void M_4C4700(S4C3Row* row, int x, int y, int a4, int a5, int a6);
    void M_4C4460(S4C3Row* row);
    void M_4C41A0(S4C3Row* row, int a3);
};

MATCH_FUNC(0x4C3CD0)
void C_vt623920::M_4C3CD0(S4C3Row* a2)
{
    unsigned char st = a2->state_09;
    if (st == 1)
    {
        int v = height_18 * width_14 * a2->field_14 / 10000;
        a2->field_14 = v;
        if (v < 1)
            a2->field_14 = 1;
    }
    else if (st == 2)
    {
        int v = ((int)map_38->field_48 - 1) * a2->field_14;
        a2->field_14 = v;
        if (v < 1)
            a2->field_14 = 1;
    }
    int id = a2->field_20;
    if (id >= 0)
    {
        int i = 0;
        if (count_1c18 > 0)
        {
            int* p = (int*)((char*)this + 0x15ec);
            do
            {
                if (p[1] == a2->field_20)
                    M_4C4700(a2, p[-1], p[0], a2->field_24, a2->field_28, i);
                i++;
                p += 4;
            } while (i < count_1c18);
        }
    }
    else
    {
        if (id == -1)
        {
            M_4C4460(a2);
            return;
        }
        if (id == -2)
            M_4C41A0(a2, a2->field_24);
    }
}
