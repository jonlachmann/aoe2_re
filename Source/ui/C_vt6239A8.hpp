// C_vt6239A8 — large RMS/parser world-grid class (vtable 0x6239A8, base ctor
// 0x4BF1C0 and base dtor 0x4BF2A0 of C_cluster_4BF6B0). The 0x38 grid prefix is
// the inherited C_cluster_4BF6B0 layout; own fields start at +0x38.
#pragma once

#include "Function.hpp"
#include "C_cluster_4BF6B0.hpp"

struct S4C82Arg {
    char pad_00[0x68];
    int field_68;                // +0x68 category/reference dword
};

class C_vt6239A8 : public C_cluster_4BF6B0 {
public:
    char buf_38[0x104];          // +0x38..+0x13C string buffer
    int field_13c;               // +0x13C
    int pad_140;
    int field_144;               // +0x144
    int field_148;               // +0x148
    int field_14c;               // +0x14C
    int field_150;               // +0x150
    int field_154;               // +0x154
    int field_158;               // +0x158
    // +0x15C..+0x26923 is the first parser block (0xF80 bytes) and the
    // +0x10DC/+0x23C34/+0x25370 memset regions of Init_4C5A50.
    char state_15c[0x26924 - 0x15c];
    // +0x26924/+0x26928: per-index pair selected by M_4C8A60 (`this + a1*16`).
    char pair_26924[0x26f4c - 0x26924];
    int field_26f4c;             // +0x26F4C
    int field_26f50;             // +0x26F50
    int field_26f54;             // +0x26F54
    int field_26f58;             // +0x26F58
    int field_26f5c;             // +0x26F5C
    int field_26f60;             // +0x26F60
    int field_26f64;             // +0x26F64
    int field_26f68;             // +0x26F68
    // +0x27414..+0x2884B: the 52-byte record array filled by M_4C8A60, reset
    // by Init_4C5A50 (0x1438 bytes).
    char pad_26f6c[0x27414 - 0x26f6c];
    char rec_27414[0x2884c - 0x27414];
    unsigned char b_2884c;       // +0x2884C
    unsigned char b_2884d;       // +0x2884D
    unsigned char b_2884e;       // +0x2884E
    unsigned char b_2884f;       // +0x2884F
    unsigned char b_28850;       // +0x28850
    int field_28854;             // +0x28854 RMS command tree root
    int field_28858;             // +0x28858
    int field_2885c;             // +0x2885C
    int field_28860;             // +0x28860
    int field_28864;             // +0x28864
    int field_28868;             // +0x28868
    char pad_2886c[0x289f8 - 0x2886c];
    int field_289f8;             // +0x289F8
    char pad_289fc[0x2ef8c - 0x289fc];
    int field_2ef8c;             // +0x2EF8C
    unsigned char b_2ef90;       // +0x2EF90
    char pad_2ef91[0x2f2c0 - 0x2ef91];
    int arr_2f2c0[0x51c / 4];    // +0x2F2C0 per-index dwords seen by M_4C8A60
    int field_2f7dc;             // +0x2F7DC value copied by M_4C8E20

    char Init_4C5540(char* s, int v);  // member-shaped, helper ctor below
    void Init_4C5A50();
    char M_4C82B0(S4C82Arg* a1);
    void M_4C8A60(int a1, int a2);
    char M_4C8B20(S4C82Arg* a1);
    char M_4C8E20(S4C82Arg* a1);
    char M_4C94B0(S4C82Arg* a1);
    char M_4C96D0(S4C82Arg* a1);
    C_vt6239A8* D_4C5620(int flags);   // 0x4C5620 scalar deleting dtor (slot 0)
    void Init_4C8204(int unused);
    void Init_4C8222(int unused);
};
