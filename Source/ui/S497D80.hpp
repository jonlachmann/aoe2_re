// S497D80 — the 0xC-byte helper record construct/destruct pair handed to the
// VC6 vector iterator (0x5FCE66 / 0x5FCEE8) for the TObWorld +0x64 member
// array. Authoritative header; both bodies live in Source/ui/S497D80.cpp.
// The class merges the former free_ui S497D80 / S497D90 views: 0x497D80 is
// the construct body (returns this) and 0x497D90 the destruct body.
#pragma once

#include "Function.hpp"

class S497D80 {
public:
    S497D80* Reset_497D80();       // 0x497D80 zeros +0/+4/+8, returns this
    void M_497D90();               // 0x497D90 frees the nonzero +0 field
    void* p_00;                    // +0x00 owned allocation
    int f_04;                      // +0x04
    int f_08;                      // +0x08
};
