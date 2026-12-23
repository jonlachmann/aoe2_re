// C_vt621EC8 — vtable class 0x621EC8; layout promoted from the TU-local view C_vt621EC8
// (ui/C_vt621EC8.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TListItem;   // ui/C_vt621EC8.cpp
struct TListNode;   // ui/C_vt621EC8.cpp

class C_vt621EC8 {
public:
    void* vtbl_0;                         // +0x00
    TListNode* head_4;                    // +0x04
    short count_8;                        // +0x08
    char pad_0A[2];
    TListNode* cur_C;                     // +0x0C

    void Dtor_499CC0();
    void DeleteAll_499D10();
    void FreeNodes_499D50();
    TListNode* AddHead_499D90(TListItem* data);
    void Remove_499DD0(TListItem* data, TListNode* node);
    TListItem* Find_499E40(int key);     // first item with +0x04 id == key
    void MoveAfter_49A0E0(TListItem* data, int index);
    C_vt621EC8* Init_499CA0();
    void Create_499E70(unsigned char kind, int fd, PTRINT a3); // 0x499E70 slot 0
};
