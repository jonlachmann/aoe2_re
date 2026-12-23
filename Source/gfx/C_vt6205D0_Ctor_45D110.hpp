// C_vt6205D0_Ctor_45D110 - load constructor 0x45D110 of the 0x6205D0 object
// (0xCC bytes): base load ctor 0x41A160(fd, a2, 0), field clears, a3 != 0 the
// 0x45D520 load. Defined in gfx/C_vt6205D0.cpp; constructed by the master
// object factories 0x499E70 / 0x49A3A0 (type 25).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class C_vt6205D0_LBase {
public:
    C_vt6205D0_LBase(int fd, PTRINT a2, int a3);   // 0x41A160
    ~C_vt6205D0_LBase();                         // 0x41A150
    virtual void vslot_00();
};
class C_vt6205D0_Ctor_45D110 : public C_vt6205D0_LBase {
public:
    C_vt6205D0_Ctor_45D110(int fd, PTRINT a2, int a3);
    char pad_04[0xcc - 4];
};
#endif
