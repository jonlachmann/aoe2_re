// C_cluster_591BC0 — the 0x2C-byte tech-tree object (world +0x29C master,
// copied per player by 0x59C995): four counted record arrays (0x90 / 0x88 /
// 0x7C / 0x84 bytes, counts are bytes at +0x00/+0x08/+0x10/+0x18), each
// record holding counted int lists. Load ctor 0x591BC0 (0x592AF0 reads the
// file), copy 0x591C10. Bodies in sim/C_cluster_591BC0.cpp.
#pragma once

#include "Function.hpp"

struct T591BC0Rec0 {              // 0x90
    int f_00;                     // +0x00
    union {
        unsigned char c_04;       // +0x04
        int i_04;                 // +0x04 (text load 0x592110 stores 2)
    };
    int f_08;                     // +0x08
    unsigned char n_0c;           // +0x0C
    char pad_0d[3];
    int* p_10;                    // +0x10
    unsigned char n_14;           // +0x14
    char pad_15[3];
    int* p_18;                    // +0x18
    unsigned char n_1c;           // +0x1C
    char pad_1d[3];
    int* p_20;                    // +0x20
    union {
        char blk_24[0x54];        // +0x24
        struct {
            unsigned char n_24;   // +0x24 pair count (0x592110)
            char pad_25[3];
            int a_28[10];         // +0x28
            int a_50[10];         // +0x50
        };
    };
    unsigned char c_78;           // +0x78
    char a_79[10];                // +0x79
    char a_83[10];                // +0x83
    unsigned char c_8d;           // +0x8D
    char pad_8e[2];
};
struct T591BC0Rec1 {              // 0x88
    int f_00;                     // +0x00
    int f_04;                     // +0x04
    union {
        unsigned char c_08;       // +0x08
        int i_08;                 // +0x08 (text load 0x592110 stores 2)
    };
    int f_0c;                     // +0x0C
    unsigned char n_10;           // +0x10
    char pad_11[3];
    int* p_14;                    // +0x14
    unsigned char n_18;           // +0x18
    char pad_19[3];
    int* p_1c;                    // +0x1C
    unsigned char n_20;           // +0x20
    char pad_21[3];
    int* p_24;                    // +0x24
    union {
        char blk_28[0x54];        // +0x28
        struct {
            unsigned char n_28;   // +0x28 pair count (0x592110)
            char pad_29[3];
            int a_2c[10];         // +0x2C
            int a_54[10];         // +0x54
        };
    };
    unsigned char c_7c;           // +0x7C
    char a_7d[5];                 // +0x7D
    char a_82[5];                 // +0x82
    char pad_87[1];
};
struct T591BC0Rec2 {              // 0x7C
    int f_00;                     // +0x00
    int f_04;                     // +0x04
    union {
        unsigned char c_08;       // +0x08
        int i_08;                 // +0x08 (text load 0x592110 stores 2)
    };
    int f_0c;                     // +0x0C
    int f_10;                     // +0x10
    int f_14;                     // +0x14
    unsigned char n_18;           // +0x18
    char pad_19[3];
    int* p_1c;                    // +0x1C
    union {
        char blk_20[0x54];        // +0x20
        struct {
            unsigned char n_20;   // +0x20 pair count (0x592110)
            char pad_21[3];
            int a_24[10];         // +0x24
            int a_4c[10];         // +0x4C
        };
    };
    int f_74;                     // +0x74
    int f_78;                     // +0x78
};
struct T591BC0Rec3 {              // 0x84
    int f_00;                     // +0x00
    union {
        unsigned char c_04;       // +0x04
        int i_04;                 // +0x04 (text load 0x592110 stores 2)
    };
    int f_08;                     // +0x08
    int f_0c;                     // +0x0C
    unsigned char n_10;           // +0x10
    char pad_11[3];
    int* p_14;                    // +0x14
    unsigned char n_18;           // +0x18
    char pad_19[3];
    int* p_1c;                    // +0x1C
    unsigned char n_20;           // +0x20
    char pad_21[3];
    int* p_24;                    // +0x24
    union {
        char blk_28[0x54];        // +0x28
        struct {
            unsigned char n_28;   // +0x28 pair count (0x592110)
            char pad_29[3];
            int a_2c[10];         // +0x2C
            int a_54[10];         // +0x54
        };
    };
    int f_7c;                     // +0x7C
    int f_80;                     // +0x80
};

// was C_cluster_591BC0
class TRIBE_Tech_Tree {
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
    TRIBE_Tech_Tree(int fd, int a2);   // 0x591BC0
    TRIBE_Tech_Tree* Copy_591C10(TRIBE_Tech_Tree* src, int a2);
    TRIBE_Tech_Tree* LoadText_592110(char* name);
    void Load_592AF0(int fd);
    void Save_593590(int fd);
};
