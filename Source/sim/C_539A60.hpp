// C_539A60 — the 0x627D48 sim object (0x1C bytes): ctor 0x539A60 over the
// 0x472AA0 base (bodies in sim/C_vt627D48.cpp). The base's non-trivial
// destructor gives callers' `new` an EH frame (0x5B1CD0). Shared declaration
// (identical copies were in sim/C_vt627D48.cpp and sim/free_sim.cpp).
#pragma once
#include "ptrint.h"

class S472AA0Base {
public:
#include "game/hotkey_table_fields.inc"
    S472AA0Base(int a1, PTRINT a2);
    ~S472AA0Base();
};
class C_539A60 : public S472AA0Base {
public:
    C_539A60(int a1, PTRINT a2);
    void InitHotkeys_539B00(PTRINT a1);
};
