// V5D_Node — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Anim.hpp"
#include "engine-late/V5D_Shape.hpp"

struct V5D_Node {                 // draw-list node
    V5D_Node* next;               // +0x00
    V5D_Node* link;               // +0x04
    int f08;
    struct V5D_Shape* fc;         // +0x0c
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    unsigned int f1c;             // +0x1c
    PTRINT f20;                      // +0x20
    char pad_24[PAD(4, 4)];
    int f28;                      // +0x28
    unsigned char b2c;            // +0x2c
    char pad_2d[3];
    short bounds_30[8];           // +0x30
    NPAD(40, 4)
    class V5D_Anim* f40;          // +0x40
    int f44;                      // +0x44
    int f48;                      // +0x48
};
