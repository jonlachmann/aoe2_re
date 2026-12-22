// T5CD1C0Player.hpp: TU-local records the files engine-late/rge_game_world.cpp, engine-late/tribe_world.cpp, engine-late/tribe_world_5CE750.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T5CD1C0Player {
public:
#define V5CD(n) virtual void V5CD_##n();
    V5CD(00) V5CD(01) V5CD(02) V5CD(03) V5CD(04) V5CD(05) V5CD(06)
    virtual int IsAlly_1C(int player);                          // +0x1C
    V5CD(08) V5CD(09) V5CD(0a) V5CD(0b) V5CD(0c) V5CD(0d) V5CD(0e) V5CD(0f)
    V5CD(10) V5CD(11) V5CD(12) V5CD(13) V5CD(14) V5CD(15) V5CD(16) V5CD(17)
    V5CD(18) V5CD(19) V5CD(1a) V5CD(1b) V5CD(1c) V5CD(1d)
    virtual void Notify_78(short id, float amount, int flag);   // +0x78
    V5CD(1f) V5CD(20) V5CD(21) V5CD(22) V5CD(23) V5CD(24) V5CD(25) V5CD(26) V5CD(27) V5CD(28)
    virtual TRIBE_Building_Object* Make_A4(int type, float x, float y, float z, int a5);   // +0xA4
#undef V5CD
    char pad_04[0x78 - 4];
    T5CD1C0List* list_78;         // +0x78
    void Defeat_4ACBC0();
    void SetTwo_4ACBA0();
};
