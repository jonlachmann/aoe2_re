// rge_task_tribecivilianunitaimodule_shared2.hpp: TU-local records the files sim/rge_task.cpp, sim/tribecivilianunitaimodule.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this body needs its +0x108..+0x1BC slots.
class T585060Unit {
public:
    S585060x8(m) S585060x8(n) S585060x8(o) S585060x8(p) S585060x8(q) S585060x8(r) S585060x8(s)
    S585060x8(t) S585060(u0) S585060(u1)
    virtual void V_108(int f);    // +0x108
    S585060(u3)
    virtual float V_110();        // +0x110
    S585060(u5) S585060(u6) S585060(u7) S585060(v0) S585060(v1)
    virtual float V_128();        // +0x128
    S585060(v7) S585060x8(w)
    virtual char V_150();         // +0x150
    S585060(y0) S585060(y1) S585060(y2) S585060(y3) S585060(y4) S585060(y5) S585060(y6)
    virtual void Notify_170(int a, int b, int type, int c, int d, int e);   // +0x170
    S585060x8(z) S585060x8(A) S585060(B0) S585060(B1)
    virtual int V_1BC(int id, float r, int a, int b, int c, int d);   // +0x1BC
#undef S585060x8
#undef S585060
    int id_4;                     // +0x04
    RGE_Master_Static_Object* type_8;          // +0x08
    T585060Owner* owner_c;        // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float Dist_52B460(RGE_Static_Object* o);
};
#endif
