// TribeCivilianUnitAIModule — vtable class 0x62A0C0 (skeleton: Source/skeleton/sim/
// C_vt62A0C0_62A0C0.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x584F80 is an original
// __stdcall pointer predicate, so it stays static.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// vtable 0x62A0C0 (was C_vt62A0C0)
class TribeCivilianUnitAIModule {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void V_10(int id, int order, int target, int a4, float x, float y, float z, float r, int a9, int a10, int a11);   // +0x10
    virtual void slot_05();
    virtual void slot_06();
    virtual void V_1C(struct S585060Note* n);   // +0x1C
    virtual void V_20(float x, float y, int f);   // +0x20
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual int V_3C(int cls, int a, int b, int c, int d, int* out);   // +0x3C
    virtual int V_40(int a, int b, int c, int d);   // +0x40
    virtual int V_44(int* x, int* y, int f);   // +0x44
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21(int v);
    virtual int V_58(int id, int f);   // +0x58 (Order_584F20)
    virtual void slot_23();
    virtual int slot_24(int id, int a);   // +0x60
    virtual int V_64(int id, int f);   // +0x64
    virtual void slot_26(); virtual void slot_27(); virtual void slot_28();
    virtual int V_74(int id, int f);   // +0x74
    virtual void slot_30();
    virtual int V_7C(int x, int y, int f);   // +0x7C
    virtual void slot_32(); virtual void slot_33(); virtual void slot_34();
    virtual int V_8C(float x, float y, float z, float r, int a, int b);   // +0x8C
    virtual void slot_36(); virtual void slot_37(); virtual void slot_38();
    virtual int V_9C(float x, float y, float z, int a, int b);   // +0x9C
    virtual void slot_40(); virtual void slot_41(); virtual void slot_42(); virtual void slot_43();
    virtual void slot_44(); virtual void slot_45(); virtual void slot_46();
    virtual int V_BC(int cls);   // +0xBC (Group_584FE0)
    virtual void slot_48(); virtual void slot_49(); virtual void slot_50(); virtual void slot_51();
    virtual void slot_52(); virtual void slot_53(); virtual void slot_54(); virtual void slot_55();
    virtual void slot_56();
    virtual int V_E4(int id, int a2);   // +0xE4 (Take_585BB0)
    virtual int V_E8(int a);   // +0xE8 (Board_585C50)

    class TRIBE_Building_Object* unit_04;   // +0x04
    char pad_08[PAD(0x28 - 8, 40)];
    int order_28;                 // +0x28
    int f2c;                      // +0x2C
    int task_30;                  // +0x30
    int target_34;                // +0x34
    int f38;                      // +0x38
    float f3c, f40, f44;          // +0x3C target point
    float range_48;                    // +0x48 range
    char pad_4c[0x5c - 0x4c];
    int f5c;                      // +0x5C
    char pad_60[PAD(0x9c - 0x60, 72)];
    int* arr_9c;                  // +0x9C ids seen
    int num_a0;                   // +0xA0
    char pad_a4[4];
    int max_a8;                   // +0xA8
    char pad_ac[PAD(0x168 - 0xac, 192)];
    char f168;                    // +0x168
    char f169;                    // +0x169 (C_cluster_411D20 layout)
    char pad_16a[2];
    float hx_16c, hy_170;           // +0x16C home point (UnitAIModule base; x87)
    float timer_174;                // +0x174
    char pad_178[PAD(0x180 - 0x178, 12)];
    void* path_180;                 // +0x180 (UnitAIModule TPtList_4A6E60*)
    char pad_184[0x19c - 0x184];
    void* events_19C;               // +0x19C (UnitAIModule S413Ent*); sizeof 0x1A0: new(0x1A0) before the ctor in the 0x535EE0 unit-AI factory

    static int __stdcall M_584F80(char* p);
    int M_589AE0(int unused);
    int M_585DC0();
    int Handles_584EF0(int cls);          // slot 9
    int Order_584F20(int id, int a2);     // slot 22
    int Base_4157E0(PTRINT id, int a2);
    int HandlesType_584FB0(int type);     // slot 10
    int Group_584FE0(int cls);            // slot 47
    int Take_585BB0(int id, int a2);      // slot 57
    int Board_585C50(int a);              // slot 58
    int Flee_416610(int a, int b);
    void SetTask_412BF0(int task);
    void Note_416DA0(PTRINT id, int cls, float x, float y, float z);
    int Notify_585060(struct S585060Note* n, unsigned long t);   // slot 53
    int Notify_417A40(struct S585060Note* n, unsigned long t);   // base slot 53
    void F_413580(struct S585060Note* n);
    void F_419700(unsigned long t);
    class RGE_Static_Object* Lookup_419790(int id);
    void F_417250(int id);
    void ClearTarget_416D20();
    int F_4156B0(int a, int b);

    // +0x9C id list (as TribeBoarUnitAIModule): grow by 32, index with grow.
    void Grow(int need) {
        int size;
        if (need < max_a8) size = need;
        else size = max_a8 + 32 > need ? max_a8 + 32 : need;
        int* p = new int[size];
        if (p != 0) {
            for (int i = 0; i < max_a8 && i < size; i++)
                p[i] = arr_9c[i];
            delete[] arr_9c;
            arr_9c = p;
            max_a8 = size;
        }
    }
    int& At(int i) {
        if (i > max_a8 - 1)
            Grow(i + 1);
        return arr_9c[i];
    }
    int Contains(int v) {
        for (int i = 0; i < num_a0; i++) {
            if (i >= max_a8) return 0;
            if (arr_9c[i] == v) return 1;
        }
        return 0;
    }
    void Add(int v) {
        if (num_a0 > max_a8 - 1)
            Grow(num_a0 + 1);
        arr_9c[num_a0] = v;
        num_a0++;
    }
    void AddUnique(int v) { if (!Contains(v)) Add(v); }
};
