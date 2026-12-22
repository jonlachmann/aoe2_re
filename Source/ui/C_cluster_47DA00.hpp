// C_cluster_47DA00 — cluster anchored at 0x47DA00 (ui region).
// This TU carries the single byte-verified dword getter at +0x0C.
#pragma once

#include "Function.hpp"

class C_cluster_47DA00 {
public:
    char pad_0[0x4];
    unsigned char f_4;  // +0x4 aka flag_04, flag_4
    char pad_5[0x3];
    unsigned char **names_08;  // +0x8
    int names_0c;                  // +0x0C

    int GetX_47DA00();
};
