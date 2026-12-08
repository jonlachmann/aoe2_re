// S4CGetBulk — the object reached as `[world+0x41C]+0x6C` (also game->field_24):
// two owned strings at +0x1050/+0x1054 and four inline path buffers at
// +0x156c/+0x164c/+0x172c/+0x180c (proven by the 4CE680..4CE6D0 getters).
#pragma once

#include "Function.hpp"

class S4CGetBulk {
public:
    char pad_00[0x1050];
    char* str_1050;               // +0x1050 owned path/name
    char* str_1054;               // +0x1054 second owned string
    char pad_1058[0x156c - 0x1058];
    char name_156c[0xE0];         // +0x156C
    char name_164c[0xE0];         // +0x164C
    char name_172c[0xE0];         // +0x172C
    char name_180c[0xE0];         // +0x180C

    void M_4CE380(char* s);
    int Get_4CE680();
    int Get_4CE690();
    char* Get_4CE6A0();
    char* Get_4CE6B0();
    char* Get_4CE6C0();
    char* Get_4CE6D0();
    void M_4CF700(char* s);
};

// 0x4CE590 indexed setter (body in ui/S4CGetBulk.cpp).
class S4CE590 {
public:
    char pad_00[0x19b0];
    void Set_4CE590(int index, int value);
};
