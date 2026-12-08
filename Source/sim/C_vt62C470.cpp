// C_vt62C470 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x5C09D0 — tail-call forwarder to 0x4CD3E0.
extern void sub_4CD3E0();

// 0x5C0A60 — return the helper's value plus eight.
class T4CD410 {
public:
    int Other_4CD410();
};
class S5C0A60 {
public:
    int M_5C0A60();
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5c09d0 {
public:
    void Other_5c09d0();
};
class Sd5C09B0 {
public:
    Sd5C09B0* D_5C09B0(int flags);
};
MATCH_FUNC(0x5C09B0)
Sd5C09B0* Sd5C09B0::D_5C09B0(int flags)
{
    ((Td5c09d0*)this)->Other_5c09d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x5C09D0)
void __cdecl sub_5C09D0()
{
    sub_4CD3E0();
}
// 0x5C09E0 — load ctor: base 0x4CD320(fd), vptr 0x62C470, clear +0x14/+0x18
// and read them from fd (0x4BE980) when the base +0x04 flag is clear.
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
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
        sub_4BE980(fd, (char*)&f14, 4);
        sub_4BE980(fd, (char*)&f18, 4);
    }
}
#endif

MATCH_FUNC(0x5C0A60)
int S5C0A60::M_5C0A60()
{
    return ((T4CD410*)this)->Other_4CD410() + 8;
}
