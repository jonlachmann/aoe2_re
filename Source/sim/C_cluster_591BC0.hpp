// C_cluster_591BC0 — the 0x2C-byte tech-tree object (world +0x29C master,
// copied per player by 0x59C995): four counted record arrays (0x90 / 0x88 /
// 0x7C / 0x84 bytes, counts are bytes at +0x00/+0x08/+0x10/+0x18), each
// record holding counted int lists. Load ctor 0x591BC0 (0x592AF0 reads the
// file), copy 0x591C10. Bodies in sim/C_cluster_591BC0.cpp.
#pragma once

#include "Function.hpp"

struct T591BC0Rec0 {              // 0x90
    char pad_00[0x0c];
    unsigned char n_0c;           // +0x0C
    char pad_0d[3];
    int* p_10;                    // +0x10
    unsigned char n_14;           // +0x14
    char pad_15[3];
    int* p_18;                    // +0x18
    unsigned char n_1c;           // +0x1C
    char pad_1d[3];
    int* p_20;                    // +0x20
    char pad_24[0x90 - 0x24];
};
struct T591BC0Rec1 {              // 0x88
    char pad_00[0x10];
    unsigned char n_10;           // +0x10
    char pad_11[3];
    int* p_14;                    // +0x14
    unsigned char n_18;           // +0x18
    char pad_19[3];
    int* p_1c;                    // +0x1C
    unsigned char n_20;           // +0x20
    char pad_21[3];
    int* p_24;                    // +0x24
    char pad_28[0x88 - 0x28];
};
struct T591BC0Rec2 {              // 0x7C
    char pad_00[0x18];
    unsigned char n_18;           // +0x18
    char pad_19[3];
    int* p_1c;                    // +0x1C
    char pad_20[0x7c - 0x20];
};
struct T591BC0Rec3 {              // 0x84
    char pad_00[0x10];
    unsigned char n_10;           // +0x10
    char pad_11[3];
    int* p_14;                    // +0x14
    unsigned char n_18;           // +0x18
    char pad_19[3];
    int* p_1c;                    // +0x1C
    unsigned char n_20;           // +0x20
    char pad_21[3];
    int* p_24;                    // +0x24
    char pad_28[0x84 - 0x28];
};

class C_cluster_591BC0 {
public:
    unsigned char n_00;           // +0x00
    char pad_01[3];
    T591BC0Rec0* r0_04;           // +0x04
    unsigned char n_08;           // +0x08
    char pad_09[3];
    T591BC0Rec1* r1_0c;           // +0x0C
    unsigned char n_10;           // +0x10
    char pad_11[3];
    T591BC0Rec2* r2_14;           // +0x14
    unsigned char n_18;           // +0x18
    char pad_19[3];
    T591BC0Rec3* r3_1c;           // +0x1C
    int f_20;                     // +0x20
    int f_24;                     // +0x24
    int f_28;                     // +0x28
    C_cluster_591BC0(int fd, int a2);   // 0x591BC0
    C_cluster_591BC0* Copy_591C10(C_cluster_591BC0* src, int a2);
    void Load_592AF0(int fd);
};
