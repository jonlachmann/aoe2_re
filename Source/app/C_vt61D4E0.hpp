// C_vt61D4E0 — vtable class 0x61D4E0; layout promoted from the TU-local view C_vt61D4E0
// (app/C_vt61D4E0.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class E61D4E0_12;   // app/C_vt61D4E0.cpp
class E61D4E0_24;   // app/C_vt61D4E0.cpp
struct G61D4E0;   // app/C_vt61D4E0.cpp
struct I61D4E0;   // app/C_vt61D4E0.cpp
struct L61D4E0;   // app/C_vt61D4E0.cpp

class C_vt61D4E0 {
public:
    void* vtbl_00;                // +0x00
    short cap_04;                 // +0x04
    short count_06;               // +0x06
    char** strings_08;            // +0x08
    short cap_0c;                 // +0x0C
    short count_0e;               // +0x0E
    E61D4E0_24* entries_10;       // +0x10
    short cap_14;                 // +0x14
    short count_16;               // +0x16
    E61D4E0_12* entries_18;       // +0x18
    short groups_1c;              // +0x1C
    short pad_1e;
    G61D4E0* groups_20;           // +0x20
    L61D4E0* links_24;            // +0x24
    PTRINT field_28;                 // +0x28
    PTRINT field_2c;                 // +0x2C
    PTRINT field_30;                 // +0x30

    C_vt61D4E0* Init_40D830(short a1, short a2, short a3, short a4);
    int AddString_40DFE0(char* s);
    int AddEntry_40E060(int a1, int a2, PTRINT a3);
    int AddEntry_40E0B0(unsigned char a1, PTRINT a2);
    int AddItem_40E100(int g, int link, I61D4E0* src);
    C_vt61D4E0* Load_40DA00(int fd);
    void Dtor_40DD20();
    int Save_40DE50(int fd);
    void M_40E2B0();
    C_vt61D4E0* D_40D9E0(int flags);   // 0x40D9E0 scalar deleting dtor
};
