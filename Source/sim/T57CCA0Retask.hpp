// T57CCA0Retask.hpp: TU-local records the files sim/tribetacticalaimodule.cpp, sim/tribetacticalaimodule_5795F0.cpp, sim/tribetacticalaimodule_580B60.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// Local views for 0x57CCA0: the chosen resource object and the retasker's +0x188 slot.
class T57CCA0Retask {
public:
#define S57CCA0(n) virtual void s##n();
#define S57CCA0x8(n) S57CCA0(n##0) S57CCA0(n##1) S57CCA0(n##2) S57CCA0(n##3) S57CCA0(n##4) \
    S57CCA0(n##5) S57CCA0(n##6) S57CCA0(n##7)
    S57CCA0x8(0) S57CCA0x8(1) S57CCA0x8(2) S57CCA0x8(3) S57CCA0x8(4) S57CCA0x8(5)
    S57CCA0x8(6) S57CCA0x8(7) S57CCA0x8(8) S57CCA0x8(9) S57CCA0x8(a) S57CCA0x8(b)
    S57CCA0(c0) S57CCA0(c1)
#undef S57CCA0x8
#undef S57CCA0
    virtual void Gather_188(int id, int target, int owner, float a, float b);          // +0x188
};
#endif
