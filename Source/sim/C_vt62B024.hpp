// C_vt62B024 — vtable class 0x62B024. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// Guest layout (int vptr): vtable 0x62B024, +0x04 owning world, +0x08 record
// chain (next at +0x2C), +0x10 last computed time.
class RGE_Game_World;
class C_vt62B024 {
public:
    PTRINT vtbl_0;                   // +0x00
    RGE_Game_World* owner_4;                // +0x04 world (time +0x10, players +0x4C)
    PTRINT field_8;                  // +0x08 record chain
    short field_c;                // +0x0C
    short field_e;                // +0x0E
    float field_10;               // +0x10
    C_vt62B024* D_595DD0(int flags);   // 0x595DD0 scalar deleting dtor (slot 0)
    C_vt62B024* Load_595C20(int fd, void* owner);   // 0x595C20 load ctor body
    C_vt62B024* Init_595DF0(void* owner);           // 0x595DF0 ctor body
    void Dtor_595E20();                             // 0x595E20 dtor body
    void Save_595E70(int fd);                       // 0x595E70
    void Update_595FC0();                           // 0x595FC0
};
