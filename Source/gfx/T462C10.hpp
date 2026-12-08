// T462C10 — campaign progress record (0x11C bytes, no vtable): campaign
// file name, selected scenario (+0x100), scenario count (+0x104) with one
// state byte per scenario (+0x108: 0 locked, 2 next, 1 done), the unlocked
// cursor (+0x10C) and the bound campaign file (+0x110). Owned in the
// items_10c table of a T463320 player profile. Methods 0x462C10..0x463300.
#pragma once

#include "Function.hpp"
#include "game/C_cluster_422460.hpp"   // the bound campaign file (+0x110)

class T462C10 {
public:
    char name_00[0x100];        // +0x000
    int field_100;              // +0x100
    int field_104;              // +0x104
    char* flags_108;            // +0x108 allocated at field_104 bytes
    int field_10c;              // +0x10C cursor
    int field_110;              // +0x110
    int field_114;              // +0x114
    int field_118;              // +0x118

    T462C10(int fd, int a2, int a3);
    T462C10(C_cluster_422460* t);
    T462C10* Init_462E00(C_cluster_422460* t);
    void Free_462F00();
    void Save_462F30(int fd);
    int Get_463260();
    char M_463130(int a1, int a2);
    bool M_463180(char* a1);
    int M_4631D0(int a1, int a2);
    void M_463270();
    char M_4632D0(int a1);
    int M_463300();
    void M_462FD0(int a1, int a2);
    T462C10* Init_462C10(int fd, int a2, int a3);
};
