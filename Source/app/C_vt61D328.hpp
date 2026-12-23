// BuildAIModule — vtable class 0x61D328 (skeleton: Source/skeleton/app/
// C_vt61D328_61D328.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified getters.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "crt/crt_callees.hpp"

#include "C_vt61D324.hpp"

class N40B1A0;   // TU-local view in app/C_vt61D328.cpp
class T40B1A0Owner;   // TU-local view in app/C_vt61D328.cpp
class N40B3B0;   // TU-local view in app/C_vt61D328.cpp (build-list node)

// +0x5B0 block: a heap pointer and three counters (freed by 0x40B4C0, inline
// in the 0x40AAA0 dtor).
struct A40B4C0 {
    void* p_00;                   // +0x00
    int a_04;                     // +0x04
    int b_08;                     // +0x08
    int c_0c;                     // +0x0C
    void Free_40B4C0();
};

// "Build AI" module (id 0x3E9, ctors 0x40A480 / load 0x40A5E0, dtor 0x40AAA0).
// vtable 0x61D328 (was C_vt61D328)
class BuildAIModule {
public:
    char pad_00[PAD(0x98, 164)];
    int field_98;                 // +0x98
    int field_9C;                 // +0x9C
    char pad_a0[PAD(0xf0 - 0xa0, 84)];
    C_vt61D324 list_f0;           // +0xF0..+0x1A4 build-list sentinel (next +0x15C, prev +0x160; its +0xB0 field_b0 was declared here as field_1a0; sizeof C_vt61D324 = 0xB4)
    int count_1a4;                // +0x1A4 next entry id
    char name_1a8[0x101];         // +0x1A8 plan name
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    A40B4C0 block_5b0;            // +0x5B0

    void Ctor_40A480(int a1, int a2);   // 0x40A480 ctor body (run by the derived ctors, e.g. 0x54FD40)
    int Get_411590();
    int Get_40A390();
    BuildAIModule* D_40A5C0(int flags);   // 0x40A5C0 scalar deleting dtor
    int Add_40B1A0(T40B1A0Owner* owner, int type, int kind, int a4, int a5, int a6);
    int Save_40AB40(int fd);
    void Dump_40B060();
    void Remove_40B3B0(N40B3B0* n);
    int Count_40B3E0(int a, int b);
    void Clear_40B440();
    N40B3B0* Find_40B480(PTRINT id);
};

// Load-ctor view of this module (0x40A5E0, defined in app/C_vt61D328.cpp):
// match.py needs the address in the ctor's class name. Derived modules'
// load ctors (sim 0x54FDB0) construct this base.
// AI module base (ctor 0x411450, dtor 0x4114F0).
class B40A480 {
public:
    B40A480(char* name, int id, int player, int a4);   // 0x411450
    ~B40A480();
    void* vtbl_00;                // +0x00
    char pad_04[PAD(0xf0 - 4, 248)];
};
class N40A480 {
public:
    N40A480();                    // 0x40A190
    ~N40A480();
    char pad_00[0x6c];
    N40A480* next_6c;             // +0x6C
    N40A480* prev_70;             // +0x70
    char pad_74[0xb4 - 0x74];
};
struct A40A5E0 {
    void* p_00;
    int a_04;
    int b_08;
    int c_0c;
    // the size ctor's dropped `new` leaves the unwind entry of the list at +0xF0 (0x40A480)
    A40A5E0(int n = 0) : p_00(0), a_04(0), b_08(0), c_0c(0) { if (n > 0) { p_00 = new int[n]; c_0c = n; } }
    ~A40A5E0()
    {
        if (p_00) {
            free_5F90B0(p_00);
            p_00 = 0;
        }
        a_04 = 0;
        b_08 = 0;
        c_0c = 0;
    }
};
class T_40A5E0 : public B40A480 {
public:
    N40A480 list_f0;              // +0xF0
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    A40A5E0 block_5b0;            // +0x5B0

    T_40A5E0(int a1, int fd);
    ~T_40A5E0();                  // 0x40AAA0 (as declared for derived load ctors)
};
