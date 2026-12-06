// C_vt62A628 — vtable class 0x62A628 (skeleton: Source/skeleton/sim/
// C_vt62A628_62A628.h holds all slots and lifted methods).
// This TU carries the single byte-verified snapshot/reset (0x416D20).
#pragma once

#include "Function.hpp"

struct M416D50 { char pad_00[0x16]; short field_16; };
class W416D50;
struct P416D50 { char pad_00[0x8c]; W416D50* world_8c; };
struct O416D50 { char pad_00[8]; M416D50* master_08; P416D50* field_0c; };
class W416D50 { public: O416D50* Get_5EA420(int id); };
struct U416D50 { char pad_00[0xc]; P416D50* owner_0c; };

extern int g_6642ec;                 // +0x6642ec

class C_vt62A628 {
public:
    char pad_00[4];
    U416D50* field_04;            // +0x04
    char pad_08[0x34 - 8];
    int field_34;                 // +0x34
    int field_38;                 // +0x38
    float field_3C;               // +0x3C
    float field_40;               // +0x40
    float field_44;               // +0x44
    char pad_48[0x58 - 0x48];
    int field_58;                 // +0x58
    int field_5C;                 // +0x5C

    void M_416D20();
    void Set_416D50(int id, float x, float y, float z);
};
