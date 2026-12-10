// C_vt62A0C0 — vtable class 0x62A0C0 (skeleton: Source/skeleton/sim/
// C_vt62A0C0_62A0C0.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x584F80 is an original
// __stdcall pointer predicate, so it stays static.
#pragma once

#include "Function.hpp"

class C_vt62A0C0 {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21(int v);
    virtual void slot_22();
    virtual void slot_23();
    virtual int slot_24(int id, int a);   // +0x60

    struct Unit584F20* unit_04;   // +0x04
    char pad_08[0x30 - 8];
    int task_30;                  // +0x30
    char pad_34[0x169 - 0x34];
    char f169;                    // +0x169 (C_cluster_411D20 layout)

    static int __stdcall M_584F80(char* p);
    int M_589AE0(int unused);
    int M_585DC0();
    int Handles_584EF0(int cls);          // slot 9
    int Order_584F20(int id, int a2);     // slot 22
    int Base_4157E0(int id, int a2);
    int HandlesType_584FB0(int type);     // slot 10
    int Group_584FE0(int cls);            // slot 47
    int Take_585BB0(int id, int a2);      // slot 57
    int Board_585C50(int a);              // slot 58
    int Base_416610(int a, int b);
    void SetTask_412BF0(int task);
    void Note_416DA0(int id, int cls, float x, float y, float z);
};
