// S58A780 — the taunt/chat sound helper (bodies 0x58A780..0x58A9D0 in
// sim/C_vt62AAE0.cpp). S58SetBulk is the folded name the 0x58A7F0 mute
// setter (+0x194) is matched under; S58A780::M_58A7F0 forwards to it natively
// (host/matched_pe_aliases.cpp).
#pragma once
#include "ptrint.h"

class S58A780 {
public:
    void* snd_00[4];              // +0x00 four sound objects (0x58A9D0)
    char pad_10[0x113 - 0x10];
    char name_113[0x81];          // +0x113 name buffer
    int mute_194;                 // +0x194 (0x58A7F0 / 0x58A800)
    int M_58A9D0(PTRINT a1);
    void M_58A7F0(int a1);
    S58A780* Init_58A780(int a1);
    int Chat_58A810(char* text, char cmd);
    int Play_58A8B0(int n);
    int Num_58A970(char* text);
    void Free_58A9A0();
    void Other_58A7E0();          // 0x58A7E0 teardown (tail-calls 0x58A9A0; the matched body is the free
                                  // sub_58A7E0 in sim/tu_58A780.cpp, forwarded natively)
};
class S58SetBulk {
public:
    void SetInt_58A7F0(int v);
};
