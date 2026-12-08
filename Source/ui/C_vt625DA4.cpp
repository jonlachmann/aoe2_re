#include "C_vt625DA4.hpp"
#include "ui/S50GetBulk.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td501790 {
public:
    void Other_501790();
};
class Sd501100 {
public:
    Sd501100* D_501100(int flags);
};
MATCH_FUNC(0x501100)
Sd501100* Sd501100::D_501100(int flags)
{
    ((Td501790*)this)->Other_501790();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x501950)
int S50GetBulk::Get_501950()
{
    return *(int*)((char*)this + 0xafc);
}

MATCH_FUNC(0x501980)
int C_vt625DA4::Set_501980(int a2, int a3, int a4, int a5, int a6)
{
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (a2 == 27 || a2 == 32)
        this->field_AFC = 1;
    return 0;
}

// sub_501AF0 (VA 0x501AF0, 0x15 bytes) - member: field_af4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S501AF0 {
public:
    void M_501AF0();
};

MATCH_FUNC(0x501AF0)
void S501AF0::M_501AF0()
{
    *(int*)((char*)this + 0xaf4) = g_61C3C8();
}

MATCH_FUNC(0x503310)
int C_vt625DA4::Set_503310(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    *(int*)((char*)this + 0xafc) = 1;
    return 1;
}

// 0x501960 — forward the four args to the panel action handler 0x4A6360 on
// the same `this` (ecx passes through; the callee pops the 0x10 args).
class S4A6360Fwd {
public:
    int M_4A6360(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x501960)
int C_vt625DA4::M_501960(int a1, int a2, int a3, int a4)
{
    return ((S4A6360Fwd*)this)->M_4A6360(a1, a2, a3, a4);
}
