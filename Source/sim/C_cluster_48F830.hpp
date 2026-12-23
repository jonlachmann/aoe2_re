// C_cluster_48F830 — cluster anchored at 0x48F830 (ui region).
// This TU carries the single byte-verified dword clear at +0x60 (method 0x52C120).
#pragma once

#include "Function.hpp"

class C_cluster_4AC3E0;
class RGE_Master_Action_Object;
class C_cluster_48F830 {
public:
    char pad_0[PAD(0x4, 8)];
    int id_04;  // +0x4 aka id_4
    NPAD(8, 4)
    RGE_Master_Action_Object *master_08;  // +0x8 aka proto_08, type_08, type_8
    C_cluster_4AC3E0 *owner_0c;  // +0xC aka owner_c, player_0c
    char pad_10[PAD(0x20, 56)];
    float hp_30;  // +0x30
    char pad_34[0x2];
    unsigned char f_36;  // +0x36 aka b36
    char pad_37[0x1];
    float f_38;  // +0x38 aka x_38
    float y_3c;  // +0x3C
    float z_40;  // +0x40
    float f_44;  // +0x44 aka f44
    char state_48;  // +0x48 aka b_48
    char pad_49[0x1];
    short w4c_pad;  // +0x4A
    short res_4c;  // +0x4C aka civ_4c, w4c
    char pad_4E[PAD(0x12, 34)];
    int field_60;                 // +0x60

    void Set_52C120();
};
