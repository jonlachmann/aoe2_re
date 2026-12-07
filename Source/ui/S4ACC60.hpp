// S4ACC60 — shared declaration (identical copies were in ui/C_cluster_4ACB80.cpp, ui/free_ui.cpp)
#pragma once
#include "ui/S4ACC84.hpp"

class S4ACC60 {
public:
    virtual void V0();
    virtual void V1(int);
    char pad_04[0x84 - 4];
    S4ACC84* field_84;
    char pad_88[0xa2 - 0x88];
    unsigned char field_a2;       // +0xA2 paused/reset gate
    char pad_a3[0xd4 - 0xa3];
    char* field_D4;               // +0xD4 byte table indexed by 4AD440
    void SetOne_4ACB80();
    void SetTwo_4ACBA0();
    bool Check_4ACC60();
    char M_4ACC80(int* out);      // 0x4ACC80 (167 bytes; owner of +0x8C/+0xD4 layout)
    char M_4AD440(int index);
};
