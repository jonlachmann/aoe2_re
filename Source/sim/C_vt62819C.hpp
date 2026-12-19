// C_vt62819C — vtable class 0x62819C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// base: the unit action (0x61D2C0 layout, sim/TActionView.hpp); code 0x65.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

class T53E790Obj;   // TU-local view in sim/C_vt62819C.cpp (the worked target)
class C_vt62819C : public C_vt61D2C0 {
public:
    int f40;                      // +0x40 1: counted in the target's +0x194 workers
    C_vt62819C* D_53D8E0(int flags);   // 0x53D8E0 scalar deleting dtor (slot 0)
    C_vt62819C* Init_53D9A0(int a1, int a2, float x, float y, float z);
    void Save_53DA60(int a1);
    void Slot_53DA90(char a1);                   // slot +0x1C
    void SetState_53DAC0(unsigned char s);       // slot +0x5C
    char Update_53E1C0();                        // slot +0x28
    int Set_53E6E0(C_vt61CE24* t, float x, float y, float z);   // slot +0x30
    int Set_53E700(C_vt61CE24* t, float x, float y, float z);   // slot +0x34
    T53E790Obj* Target_53E790();
    void SetTarget_53E7E0(C_vt61CE24* t);          // slot +0x54
    int RightDblClick_5C6880(C_vt61CE24* t, float x, float y, float z);
    void M_409AD0(C_vt61CE24* t);                  // base action set target
};
