// T5B5D00Player.hpp: TU-local records the files app/basegame.cpp, engine-late/tribe_world.cpp, sim/C_vt62C1E0.cpp, sim/tribe_game.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T5B5D00Player {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual int M_18(int player); // +0x18
    virtual void v1c();
    V4_5B5D00(h) V4_5B5D00(i) V4_5B5D00(j) V4_5B5D00(k) V4_5B5D00(l) V4_5B5D00(m) V4_5B5D00(n)
    V4_5B5D00(o) virtual void va0();
    virtual void M_A4(int kind, float x, float y, float z, int a5);   // +0xA4
    virtual void va8(); virtual void vac();
    V4_5B5D00(q) V4_5B5D00(r) V4_5B5D00(s) V4_5B5D00(t) V4_5B5D00(u) V4_5B5D00(v)
    virtual void v110(); virtual void v114(); virtual void v118();
    virtual void Notify_11C(int a, int b, int msg, int c, int d, int e);  // +0x11C
    char pad_04[0x78 - 4];
    T5B5D00List* list_78;         // +0x78
    T5B5D00List* list_7c;         // +0x7C
    char pad_80[0x98 - 0x80];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    char pad_a0[0xa2 - 0xa0];
    unsigned char state_a2;       // +0xA2
    char pad_a3[0x154 - 0xa3];
    unsigned char b154;           // +0x154
    char M_4AD440(int id);
};
#endif
