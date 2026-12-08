// C_vt62CEE8 — the diam_map-derived minimap with vtable 0x62CEE8 (between the
// RGE diam_map 0x61E9CC and the game minimap 0x62C634, sim/C_diam_map.cpp,
// whose ctor 0x5C3170 calls 0x5DE810 as its base init). Ctor body 0x5DE810,
// deleting dtor 0x5DE830, slot 12 draw 0x5DED00 (inherited by 0x62C634).
// Bodies moved out of free_engine-late.cpp under their raw views.
#include "Function.hpp"
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x5DE810 — constructor body of the 0x62CEE8 minimap (between the RGE
// diam_map 0x61E9CC and the game minimap 0x62C634): RGE init 0x443970,
// install vtable 0x62CEE8, clear +0xC4.
class S5DE810 {
public:
    int vtbl_00;                  // +0x00
    char pad_04[0xc4 - 4];
    int field_c4;                 // +0xC4
    void Init_443970();
    S5DE810* Init_5DE810();
};
MATCH_FUNC(0x5DE810)
S5DE810* S5DE810::Init_5DE810()
{
    Init_443970();
    vtbl_00 = 0x62cee8;
    field_c4 = 0;
    return this;
}

// 0x5DE830 — scalar deleting destructor: dtor body 0x5C3200, then free.
extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers

class Td5c3200 {
public:
    void Other_5c3200();
};
class Sd5DE830 {
public:
    Sd5DE830* D_5DE830(int flags);
};
MATCH_FUNC(0x5DE830)
Sd5DE830* Sd5DE830::D_5DE830(int flags)
{
    ((Td5c3200*)this)->Other_5c3200();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x5DED00 — game minimap (vtable 0x62C634) slot 12: diam_map::draw 0x444370
// timed into app stat 7.
class Sd5DED00 {
public:
    void Draw_444370();
    void Draw_5DED00();
};
MATCH_FUNC(0x5DED00)
void Sd5DED00::Draw_5DED00()
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    Draw_444370();
    g_6645c4->Add_41C800(7, timeGetTime() - t0);
#endif
}
