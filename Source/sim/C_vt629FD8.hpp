// TribePredatorUnitAIModule — vtable class 0x629FD8; layout promoted from the TU-local view TribePredatorUnitAIModule
// (sim/C_vt629FD8.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class RGE_Action_Object;
struct T5849E0Obj;   // TU-local record view in sim/C_vt629FD8.cpp
struct Msg584AC0;    // TU-local message view in sim/C_vt629FD8.cpp

// vtable 0x629FD8 (was C_vt629FD8)
class TribePredatorUnitAIModule {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void m_10(); virtual void m_14(); virtual void m_18();
    virtual void V_1C(Msg584AC0* m);   // +0x1C
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C();
    virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int a, int b, int c, int d, int e, int* f);   // +0x3C
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual void m_50();
    virtual void V_54(int a);          // +0x54
    virtual int V_58(int id, int f);   // +0x58

    RGE_Action_Object* unit_04;             // +0x04
    char pad_08[PAD(0x34 - 8, 52)];
    int target_34;                   // +0x34
    char pad_38[PAD(0x13c - 0x38, 276)];
    int period_13c;                  // +0x13C
    char pad_140[PAD(0x1a0 - 0x140, 112)];
    int f1a0;                        // +0x1A0

    void ResetTimer_416E60();
    void* Lookup_419790(int id);
    int Update_584B90(int a1);
    int Handles_5849E0(T5849E0Obj* o);   // 0x5849E0 slot 19: handles the object's class?
    int Keeps_584A60(int cls);           // 0x584A60 slot 20
    int Notify_584AC0(Msg584AC0* m, int a2);   // 0x584AC0 slot 53 message handler
    void GiveUp_416D20();
    int Notify_417A40(Msg584AC0* m, int a2);
};
