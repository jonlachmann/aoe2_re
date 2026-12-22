// EmotionalAIModule — "Emotional AI" module (vtable 0x61D4A0, id 0x3EC), derived from
// the AI module base AIModule (ctor 0x411450): six emotion levels at +0xF4
// (default 0x31) and their names (30-byte slots) at +0x10C.
#pragma once

#include "Function.hpp"
#include "C_vt61D604.hpp"

// vtable 0x61D4A0 (was C_vt61D4A0)
class EmotionalAIModule : public AIModule {
public:
    void* player_f0;              // +0xF0
    int level_f4[6];              // +0xF4
    char name_10c[6][0x1e];       // +0x10C

    EmotionalAIModule* Init_40D370(int a1, int a2);
    void Dtor_40D640();
    int Save_40D660(int fd);
    void SetPersonality_40D690(int kind);
    EmotionalAIModule* D_40D4B0(int flags);   // 0x40D4B0 scalar deleting dtor (slot 0)
};
