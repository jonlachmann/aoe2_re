// rge_task_tribecivilianunitaimodule_shared.hpp: TU-local records the files sim/rge_task.cpp, sim/tribecivilianunitaimodule.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T585060Owner {
public:
#define S585060(n) virtual void s##n();
#define S585060x8(n) S585060(n##0) S585060(n##1) S585060(n##2) S585060(n##3) S585060(n##4) \
    S585060(n##5) S585060(n##6) S585060(n##7)
    S585060x8(a) S585060x8(b) S585060x8(c) S585060x8(d) S585060x8(e) S585060x8(f) S585060x8(g)
    S585060x8(h) S585060(i0) S585060(i1) S585060(i2) S585060(i3) S585060(i4) S585060(i5)
    S585060(i6)
    virtual void Notify_11C(int a, int b, int type, int c, int d, int e);   // +0x11C
    char pad_04[0x8c - 4];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0x16c4 - 0xa0];
    unsigned char f16c4;          // +0x16C4
    int F_48F970();
};
#endif
