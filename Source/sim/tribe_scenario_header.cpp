// TRIBE_Scenario_Header — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt62C470.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x5C09D0 — tail-call forwarder to 0x4CD3E0.
#include "ui/C_vt623E50.hpp"

// 0x5C0A60 — return the helper's value plus eight.
#include "ui/C_vt623E50.hpp"

// Scalar deleting destructor wrappers.

class Td5c09d0 {
public:
    void Other_5c09d0();
};
// 0x5C0950 — copy ctor from a master: base 0x4CD260(src), vptr 0x62C470,
// +0x14 / +0x18 from the master's 0x5C21A0 / 0x4CF690.
#ifndef MATCHED_NATIVE
class T5C0950Src { public: int AnyActive_5C21A0(); int CountActive_4CF690(); };
class T4CD260Base {
public:
    T4CD260Base(T5C0950Src* src);
    ~T4CD260Base();
    virtual void V0();
    char pad_04[0x14 - 4];
};
class C_vt62C470_5C0950 : public T4CD260Base {
public:
    C_vt62C470_5C0950(T5C0950Src* src);
    int f14;                      // +0x14
    int f18;                      // +0x18
};
MATCH_FUNC(0x5C0950)
C_vt62C470_5C0950::C_vt62C470_5C0950(T5C0950Src* src) : T4CD260Base(src)
{
    f14 = src->AnyActive_5C21A0();
    f18 = src->CountActive_4CF690();
}
#endif

MATCH_FUNC(0x5C09B0)
TRIBE_Scenario_Header* TRIBE_Scenario_Header::D_5C09B0(int flags)
{
    ((Td5c09d0*)this)->Other_5c09d0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
MATCH_FUNC(0x5C09D0)
void TRIBE_Scenario_Header::Dtor_5C09D0()
{
    ((RGE_Scenario_Header*)this)->Dtor_4CD3E0();
}
// 0x5C09E0 — load ctor: base 0x4CD320(fd), vptr 0x62C470, clear +0x14/+0x18
// and read them from fd (0x4BE980) when the base +0x04 flag is clear.
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void __cdecl sub_4BE920(int fd, char* buf, int n);
class T4CD320Base {
public:
    T4CD320Base(int fd);
    ~T4CD320Base();
    virtual void V0();
    int f04;                      // +0x04
    char pad_08[0x14 - 8];
};
class C_vt62C470_5C09E0 : public T4CD320Base {
public:
    C_vt62C470_5C09E0(int fd);
    int f14;                      // +0x14
    int f18;                      // +0x18
};
MATCH_FUNC(0x5C09E0)
C_vt62C470_5C09E0::C_vt62C470_5C09E0(int fd) : T4CD320Base(fd)
{
    f14 = 0;
    f18 = 0;
    if (f04 == 0) {
        sub_4BE920(fd, (char*)&f14, 4);
        sub_4BE920(fd, (char*)&f18, 4);
    }
}
#endif

MATCH_FUNC(0x5C0A60)
int TRIBE_Scenario_Header::Size_5C0A60()
{
    return ((RGE_Scenario_Header*)this)->Size_4CD410() + 8;
}

// 0x5C0A70 — save: base 0x4CD430(fd), then +0x14 / +0x18 (0x4BE950).
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE950(int fd, void* buf, int n);
class T4CD430Base { public: void Save_4CD430(PTRINT fd); };
MATCH_FUNC(0x5C0A70)
void TRIBE_Scenario_Header::Save_5C0A70(int fd)
{
    ((T4CD430Base*)this)->Save_4CD430(fd);
    sub_4BE950(fd, &f14, 4);
    sub_4BE950(fd, &f18, 4);
}
#endif
