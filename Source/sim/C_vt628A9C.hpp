// C_vt628A9C — vtable class 0x628A9C (skeleton: Source/skeleton/sim/
// C_vt628A9C_628A9C.h). This TU carries the 10-byte slot dispatcher 0x547370.
// It calls slot +0x5C with argument 4 and accepts one unused argument (ret 4).
// Base: the unit action (0x61D2C0 layout, sim/TActionView.hpp).
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

class C_vt628A9C : public C_vt61D2C0 {
public:
    void Activate_547370(int unused);
    C_vt628A9C* D_546280(int flags);   // 0x546280 scalar deleting dtor
    void SetState_5463D0(unsigned char s);   // slot +0x5C
    char Update_5464C0();                    // slot +0x28
    int Work_546720(C_vt61CE24* t, float x, float y, float z);  // slots +0x30/+0x34
    int Get_5477D0();
};
