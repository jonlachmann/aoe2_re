// C_objlists — per-player visible-object lists (player +0x164): n per-class
// entry lists of 32 entries each. Ctor 0x5DD260, load 0x5DD310, free
// 0x5DD430, save 0x5DD490, scan 0x5DD520, add 0x5DD5F0, remove 0x5DD6E0,
// nearest 0x5DD750. Owner header created by the S7 structure pass from the
// TU-local view V5DD_ObjLists of C_objlists.cpp.
#pragma once

#include "Function.hpp"

struct V5DD_Player;               // owning player view (C_objlists.cpp)
struct V5DD_PtSrc;                // point list source (0x4AF0B0)

struct V5DD_Ent {                 // 8 bytes: object id + position bytes
    int id;
    char b4, b5, b6, b7;
};

class C_objlists {
public:
    V5DD_Ent** lists_0;           // +0x00 per-class entry arrays
    int* cap_4;                   // +0x04 per-class capacity
    int* count_8;                 // +0x08 per-class count
    V5DD_Player* player_c;        // +0x0C
    int enabled_10;               // +0x10
    C_objlists* Init_5DD260(V5DD_Player* player, int n);
    C_objlists* Load_5DD310(int fd, V5DD_Player* player);
    void Free_5DD430();
    void Save_5DD490(int fd);
    void Scan_5DD520(V5DD_PtSrc* src);
    void Add_5DD5F0(int id, int cls);
    int Remove_5DD6E0(int id, int cls);
    V5DD_Ent* Nearest_5DD750(int x, int y, int zone, int cls, int* skip, int nskip);
};
