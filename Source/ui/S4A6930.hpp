// S4A6930 - 0x34-byte order-list holder; initialiser 0x4A6930 matched in
// ui/C_cluster_4A6990.cpp. Both +0x30 stores survive in the original and the
// counter bump is load/inc/store rather than `inc [mem]`: a volatile field_30
// reproduces both. The default ctor (just Init_4A6930) is the `new` helper
// defined in gfx/C_cluster_46A700.cpp (0x46A700 family).
#pragma once
#include "ptrint.h"

class S4A6930 {
public:
    int id_0;
    PTRINT field_4;
    int field_8;
    int field_c;
    PTRINT field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    volatile int field_30;
    S4A6930();
    S4A6930* Init_4A6930();
};
