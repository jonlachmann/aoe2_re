// C_vt6287CC — 24-slot unit action (vtable 0x6287CC, code 0x69): base action
// 0x409600, +0x30 type, +0x20..+0x28 goal point. The 3/5-argument init
// wrappers 0x542A50/0x542B00 live in sim/free_sim.cpp.
#pragma once

#include "Function.hpp"

class T542B80List;   // TU-local view in sim/C_vt6287CC.cpp
class T542B80Obj;   // TU-local view in sim/C_vt6287CC.cpp
class T542B80Type;   // TU-local view in sim/C_vt6287CC.cpp
class C_vt6287CC {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020(); virtual void s021(); virtual void s022();
    virtual void SetState_5C(unsigned char s);                       // +0x5C
    short type_04;                // +4
    char pad_6[0x2];
    T542B80Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_d[0x3];
    T542B80Obj* target_10;        // +0x10
    char pad_14[0xc];
    float x_20;   // +0x20
    float y_24;   // +0x24
    float z_28;   // +0x28
    char pad_2c[0x4];
    T542B80Type* type_30;         // +0x30
    T542B80List* actions_34;      // +0x34
    C_vt6287CC* Init_542A50(int a1, int a2);
    void SetState_542B80(unsigned char s);
};
