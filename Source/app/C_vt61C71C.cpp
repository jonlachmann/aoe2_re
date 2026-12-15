// C_vt61C71C — unit action, vtable 0x61C71C (type 3). Only the load ctor
// lives here: it must be the first function compiled in its TU to get the
// original's separate EH epilogue on the read branch (see C_vt61C524.cpp for
// the class's other bodies).
#include "Function.hpp"
#include "C_vt61C71C.hpp"

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
extern float g_61c718;            // 9.92
// Action base: 0x4095A0 load ctor.
class BAct {
public:
    BAct(int fd, int a2, int a3);     // 0x4095A0
    ~BAct();
    virtual void V0();
};
// 0x402D50 — load ctor: base 0x4095A0(fd, a2, 1); the +0x40 flag is saved
// from data version 9.92 on, else 1.
class T_402D50 : public BAct {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    int field_40;                 // +0x40
    T_402D50(int fd, int a2);
};
MATCH_FUNC(0x402D50)
T_402D50::T_402D50(int fd, int a2) : BAct(fd, a2, 1)
{
    this->type_04 = 3;
    if (g_6611fc >= g_61c718)
    {
        sub_4BE980(fd, (char*)&this->field_40, 4);
        return;
    }
    this->field_40 = 1;
}
#endif
