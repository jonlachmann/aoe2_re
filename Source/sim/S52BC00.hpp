// S52BC00 — singly linked list of 0x14-byte {a, b, c, d} records (head at +0x00).
// Owner header created by the S7 structure pass: 0x52BC00 init, 0x52BC10 free and
// 0x52BC40 push are called from 0x406635, 0x40715D and 0x487EF3..0x487FC0 on
// list members of other objects; bodies live in sim/C_vt627094.cpp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct T52BC00Node {
    PTRINT a_00;                     // +0x00
    int b_04;                     // +0x04
    int c_08;                     // +0x08
    char d_0c;                    // +0x0C
    T52BC00Node* next_10;         // +0x10
};
class S52BC00 {
public:
    T52BC00Node* head_00;         // +0x00
    S52BC00* Init_52BC00();
    void Free_52BC10();
    void Push_52BC40(PTRINT a, int b, int c, char d);
};
