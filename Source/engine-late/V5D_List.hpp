// V5D_List — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "ptrint.h"
#include "engine-late/V5D_Node.hpp"

class V5D_List {
public:
    char pad_00[PAD(0x58, 104)];
    V5D_Node** f58;               // +0x58
    V5D_Node** layers;               // +0x5c
    V5D_Node** f60;               // +0x60
    char pad_64[4];
    int f68;                      // +0x68
    V5D_Node** f6c;               // +0x6c
    char pad_70[4];
    int f74;                      // +0x74
    void Clear_5DCBB0();
    void Prep_5DC550(int a, int b);
    V5D_Node* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13);
    V5D_Node* Add_5DC6D0(void* data, void* row, int a3, int x, PTRINT y, int flags, int color,
                       int a8, int a9, int a10, void* shape, int frame);
};
