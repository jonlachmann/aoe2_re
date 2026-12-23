// T5E10Game.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T5E10Game {
public:
#define T5E10V(n) virtual void g##n##a(); virtual void g##n##b(); virtual void g##n##c(); \
    virtual void g##n##d();
    T5E10V(0) T5E10V(1) T5E10V(2) T5E10V(3) T5E10V(4) T5E10V(5) T5E10V(6) T5E10V(7) T5E10V(8)
    T5E10V(9)
    virtual void g10x();
    virtual T5E10Unit* Make_a4(int pl, float x, float y, float a4, int a5);        // +0xA4
    virtual void g10b(); virtual void g10c(); virtual void g10d();
    T5E10V(11)
    virtual void g12x();
    virtual char Place_c8(int pl, float x, float y, float a4);                      // +0xC8
#undef T5E10V
    char pad_04[0x74 - 4];
    T5E10Ctl** ctls_74;           // +0x74
};
#endif
