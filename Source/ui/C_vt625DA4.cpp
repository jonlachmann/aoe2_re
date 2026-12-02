#include "C_vt625DA4.hpp"
#include "ui/S50GetBulk.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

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
        sub_5F90B0((int)this);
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

MATCH_FUNC(0x503310)
int C_vt625DA4::Set_503310(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    *(int*)((char*)this + 0xafc) = 1;
    return 1;
}
