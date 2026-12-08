// S48B3C0 — row-selector view of the mouse-pointer/list object the bodies
// 0x48B3C0 / 0x48B420 are matched under (ui/C_mouseptr.cpp);
// host/matched_pe_aliases.cpp forwards T48B3C0 to it natively.
#pragma once

class T48B3C0Source {
public:
    char pad_00[0x10];
    int* rows_10;                 // +0x10 row base
};
class S48B3C0 {
public:
    char pad_00[0x10];
    int count_10;                 // +0x10 row count
    char pad_14[0x64 - 0x14];
    T48B3C0Source* source_64;     // +0x64
    char pad_68[0x74 - 0x68];
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C
    int field_80;                 // +0x80
    char pad_84[0x94 - 0x84];
    int field_94;                 // +0x94 selected row
    int field_98;                 // +0x98 selected row (48B420)
    char pad_9c[0xa4 - 0x9c];
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    int field_ac;                 // +0xAC
    int field_b0;                 // +0xB0
    int field_b4;                 // +0xB4
    int field_b8;                 // +0xB8
    int field_bc;                 // +0xBC
    int field_c0;                 // +0xC0
    void M_48B3C0(int a1);
    void M_48B420(int a1);
};
