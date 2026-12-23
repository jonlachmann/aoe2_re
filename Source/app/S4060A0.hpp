// S4060A0 - 0x4060A0 action-count check (+0x08; body in app/C_vt61CAB4.cpp, forwarded by host/matched_pe_aliases.cpp).
#pragma once
#include "ptrint.h"

class S4060A0 {
public:
    char pad_00[PAD(8, 16)];
    PTRINT field_8;
    bool Check_4060A0();
};
