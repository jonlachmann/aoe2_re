// S4781E0 — shared declaration (identical copies were in ui/C_cluster_473C10.cpp, ui/free_ui.cpp)
#pragma once
#include "ui/S4781E0Entry.hpp"

class S4781E0 {
public:
    void* vtbl;             // +0x00
    char type;              // +0x04
    char pad5[3];
    void* buf8;             // +0x08
    short fc;               // +0x0c
    short fe;               // +0x0e
    short f10;              // +0x10
    short f12;              // +0x12
    short f14;              // +0x14
    short f16;              // +0x16
    void* f18;              // +0x18
    void* f1c;              // +0x1c
    void* f20;              // +0x20
    void* f24;              // +0x24
    char f28;               // +0x28
    char pad29;
    short f2a;              // +0x2a
    float f2c;              // +0x2c
    char f30;               // +0x30
    char pad31[3];
    float f34;              // +0x34
    float f38;              // +0x38
    int f3c;                // +0x3c
    void* f40;              // +0x40
    void* f44;              // +0x44
    void* f48;              // +0x48
    void* f4c;              // +0x4c
    short f50;              // +0x50
    char f52;               // +0x52
    char f53;               // +0x53
    short f54;              // +0x54
    char f56;               // +0x56
    char pad57;
    short f58;              // +0x58
    char f5a;               // +0x5a
    char f5b;               // +0x5b
    short f5c;              // +0x5c
    short f5e;              // +0x5e
    short f60;              // +0x60
    short f62;              // +0x62
    int f64;                // +0x64
    int f68;                // +0x68
    char f6c;               // +0x6c
    char f6d;               // +0x6d
    short f6e;              // +0x6e
    char f70;               // +0x70
    char pad71;
    short f72[3];           // +0x72
    float f78[3];           // +0x78
    short f84;              // +0x84
    short pad86;
    int f88;                // +0x88
    int f8c;                // +0x8c
    char f90[3];            // +0x90
    char f93;               // +0x93
    char f94;               // +0x94
    char f95;               // +0x95
    char f96;               // +0x96
    char f97;               // +0x97
    char f98;               // +0x98
    char f99;               // +0x99
    char f9a;               // +0x9a
    unsigned char f9b;      // +0x9b
    S4781E0Entry* f9c;      // +0x9c
    char fa0;               // +0xa0
    char fa1;               // +0xa1
    char fa2;               // +0xa2
    char pada3;
    int fa4;                // +0xa4
    int fa8;                // +0xa8
    int fac;                // +0xac
    char fb0;               // +0xb0
    char fb1;               // +0xb1
    char fb2;               // +0xb2
    char fb3;               // +0xb3
    char fb4;               // +0xb4
    char fb5;               // +0xb5
    short padb6;
    float fb8;              // +0xb8
    float fbc;              // +0xbc
    int fc0;                // +0xc0

    int Copy_477EA0(S4781E0* src);
    int Load_4781E0(int fd, void** tbl2, void** tbl3);
    S4781E0* Ctor_477DA0(S4781E0* src, int copy);  // copy ctor (vtable 0x621200)
    S4781E0* Ctor_477DF0(int fd, void** tbl2, void** tbl3, int load);  // load ctor (vtable 0x621200)
    S4781E0* Ctor_477E20(void* f, int a2, int a3, int a4, int rd);     // text-read ctor
    S4781E0* Ctor_477E60(int fd, void** tbl, int a3, int a4, int ld);  // table-load ctor
    int Read_4788C0(void* f, int a2, int a3, int a4);
    int Load_478DD0(int fd, void** tbl, int a3, int a4);
    void Dtor_4791D0();
    void* Make_479210(void* world, int a2, int a3, int a4);
    void* Clone_4792E0();
    void Add_479830(float v, unsigned char attr);
    void Mul_479910(float v, unsigned char attr);
    void Set_479760(float v, unsigned char attr);
    void Update_479350(S4781E0* src);
    void Save_479A30(int fd);
    void SaveAll_479B10(int fd);   // full type-10 record save (loader 0x4781E0 order)
    S4781E0* D_477DD0(int flags);
};
