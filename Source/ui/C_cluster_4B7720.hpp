// C_cluster_4B7720 — cluster anchored at 0x4B7720 (ui region).
// This TU carries the single byte-verified pointer-deref getter at +0x38C.
#pragma once

#include "Function.hpp"

class C_cluster_4B7720 {
public:
    char pad_000[0x6c];
    int field_6c;
    char pad_070[0xf8 - 0x70];
    int field_f8;
    char pad_0fc[0x2fc - 0xfc];
    int field_2fc;
    int field_300;                 // +0x300 timer start (timeGetTime)
    int field_304;                 // +0x304 timer period
    char pad_308[0x384 - 0x308];
    int field_384;                 // +0x384 pending id, -1 = none
    unsigned long field_388;       // +0x388 last 1 s poll time
    int M_4B7650();
    int M_4B7720();
    void M_4B70F0();
    void M_4B7730();
};
