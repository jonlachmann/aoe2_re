// C_vt61E328_4347F0 - stream (load) constructor 0x4347F0 of the 0x61E328
// object (0x170 bytes): base 0x407D50 (no load), then the 0x61E328 vptr;
// a3 != 0 loads the rest (0x4349F0). Defined in game/C_vt61E328.cpp;
// constructed by the master object factories 0x499E70 / 0x49A3A0 (type 50).
#pragma once
#include "ptrint.h"

class T4347F0Base {
public:
    T4347F0Base(int a1, PTRINT a2, int a3);
    ~T4347F0Base();
    virtual void slot_000();
};
class C_vt61E328_4347F0 : public T4347F0Base {
public:
    C_vt61E328_4347F0(int a1, PTRINT a2, int a3);
    int Load_4349F0(int a1, PTRINT a2);
    char pad_04[PAD(0x170 - 4, 860)];
};
