// C_vt621A28_Ctor_48C0B0 - load constructor 0x48C0B0 of the 0x621A28 unit
// (0x12C bytes), with the ctor/dtor shape classes it derives from. Defined
// in ui/C_vt621A28.cpp; constructed by the master object factories
// 0x499E70 / 0x49A3A0 (type 30).
#pragma once
#include "ptrint.h"

// Constructor/destructor shapes for the 0x621A28 unit, written as real C++
// ctors/dtors so VC6 emits the EH frames. The base subobject is the 0x419FA0
// unit (dtor 0x526980); its stand-ins only provide the calls.
class C_vt621A28_Calls {
public:
    void Reset_492210();
    void Setup_48C330(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    void Load_48C430(int a1, PTRINT a2);
};
class C_vt621A28_Base {
public:
    C_vt621A28_Base(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6);   // 0x419FA0
    C_vt621A28_Base(int a1, PTRINT a2, int a3);                           // 0x41A160 (load)
    ~C_vt621A28_Base();                                                // 0x526980
    virtual void vslot_00();
};

// The field clears sit in an inline intermediate base so the EH state-0
// store lands after them (as in the original) and before the +0x128 store.
class C_vt621A28_Mid : public C_vt621A28_Base {
public:
    C_vt621A28_Mid(PTRINT a1, PTRINT a2, int a3, int a4, int a5) : C_vt621A28_Base(a1, a2, a3, a4, a5, 0)
    {
        f_a8 = 0;
        f_ac = 0;
        f_b0 = 0;
        f_b4 = 0;
        angle_b8 = 0;
        f_bc = 0;
        f_c0 = 0;
        f_c4 = 0;
        f_c8 = 0;
        f_cc = -1;
        f_d0 = -1;
        f_d4 = 0;
        f_d5 = 0;
        f_d8 = 0;
        f_e4 = 0;
        f_e8 = 0;
        f_ec = 0;
        f_f0 = 1.0f;
        f_f4 = 0;
        f_f8 = 0;
        f_fc = 0;
        f_100 = 0;
        f_104 = -1.0f;
        f_108 = 0;
        f_10c = 0;
        f_110 = 0;
    NPAD(114, 40)
        f_114 = 0;
        f_118 = 0;
        f_11c = 0;
        f_120 = 0;
        f_124 = 0;
    }
    // 0x48C0B0's load path: base 0x41A160(a1, a2, 0), same clears.
    C_vt621A28_Mid(int a1, PTRINT a2) : C_vt621A28_Base(a1, a2, 0)
    {
        f_a8 = 0;
        f_ac = 0;
        f_b0 = 0;
        f_b4 = 0;
        angle_b8 = 0;
        f_bc = 0;
        f_c0 = 0;
        f_c4 = 0;
        f_c8 = 0;
        f_cc = -1;
        f_d0 = -1;
        f_d4 = 0;
        f_d5 = 0;
        f_d8 = 0;
        f_e4 = 0;
        f_e8 = 0;
        f_ec = 0;
        f_f0 = 1.0f;
        f_f4 = 0;
        f_f8 = 0;
        f_fc = 0;
        f_100 = 0;
        f_104 = -1.0f;
        f_108 = 0;
        f_10c = 0;
        f_110 = 0;
        f_114 = 0;
        f_118 = 0;
        f_11c = 0;
        f_120 = 0;
        f_124 = 0;
    }
    char pad_04[PAD(0xa8 - 4, 228)];
    float f_a8, f_ac, f_b0, f_b4;               // +0xA8..+0xB4
    float angle_b8;                               // +0xB8 facing angle (0x48C240 fst)
    float f_bc;                                 // +0xBC
    char f_c0;                                // +0xC0
    char pad_c1[3];
    int f_c4, f_c8;                           // +0xC4/+0xC8
    int f_cc, f_d0;                           // +0xCC/+0xD0
    char f_d4, f_d5;                          // +0xD4/+0xD5
    char pad_d6[PAD(2, 6)];
    PTRINT f_d8;                                 // +0xD8
    char pad_dc[PAD(8, 8)];
    float f_e4, f_e8, f_ec;                     // +0xE4..+0xEC
    float f_f0;                               // +0xF0
    int f_f4, f_f8, f_fc, f_100;              // +0xF4..+0x100
    float f_104;                              // +0x104
    PTRINT f_108;
    PTRINT f_10c;
    PTRINT f_110;
    int f_114;
    int f_118;
    int f_11c;
    int f_120;
    int f_124;
    int f_128;
};
class C_vt621A28_Ctor_48C0B0 : public C_vt621A28_Mid {
public:
    C_vt621A28_Ctor_48C0B0(int a1, PTRINT a2, int a3);
};
