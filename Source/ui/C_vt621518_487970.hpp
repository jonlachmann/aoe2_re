// C_vt621518_487970 - stream (load) constructor 0x487970 of the 0x621518
// projectile (0x180 bytes): base 0x4347F0 (no load), then the 0x621518 vptr;
// a3 != 0 loads the rest (0x487AA0); +0x4E = 60. Defined in
// ui/C_vt621518.cpp; constructed by the master object factories 0x499E70 /
// 0x49A3A0 (type 60).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class T487970Base {             // 0x4347F0 / 0x434860 (RGE_Combat_Object stream ctor / dtor)
public:
    T487970Base(int a1, PTRINT a2, int a3);
    ~T487970Base();
    virtual void slot_000();
};
class C_vt621518_487970 : public T487970Base {
public:
    C_vt621518_487970(int a1, PTRINT a2, int a3);
    int Load_487AA0(int a1, PTRINT a2);
    char pad_04[0x4e - 4];
    unsigned char f4e;          // +0x4E
    char pad_4f[0x180 - 0x4f];
};
#endif
