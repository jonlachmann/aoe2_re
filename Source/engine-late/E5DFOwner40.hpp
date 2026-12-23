// E5DFOwner40.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

// The view's +0x40 owner panel (slot +0xC4 notify).
class E5DFOwner40 {
public:
#define E5E2V(n) virtual void o##n##a(); virtual void o##n##b(); virtual void o##n##c(); \
    virtual void o##n##d();
    E5E2V(0) E5E2V(1) E5E2V(2) E5E2V(3) E5E2V(4) E5E2V(5) E5E2V(6) E5E2V(7) E5E2V(8)
    E5E2V(9) E5E2V(10) E5E2V(11)
#undef E5E2V
    virtual void oc0();
    virtual void Notify_c4(void* from, PTRINT code, E5E2Obj* o, PTRINT a4);  // +0xC4
};
