#include "C_cluster_4BAE20.hpp"

// 0x4BD260 deliberately returns the residual eax of its last call, so VC6's
// "must return a value" check is disabled for that body.
#pragma warning(disable: 4716)

extern "C" int __stdcall sub_4A2140(int a1, char* a2, int a3);

// Local thiscall alias for the stdcall 0x4A2140 body: the original caller sets
// ecx to this object, so the wrapper keeps that this-edge visible.
void C_cluster_4BAE20::Other_4A2140(int a1, char* a2, int a3)
{
    sub_4A2140(a1, a2, a3);
}

MATCH_FUNC(0x4BCF90)
void C_cluster_4BAE20::M_4BCF90(int a1, int a2, int a3)
{
    M_4BD000(field_fc, a1, a2, a3);
}

MATCH_FUNC(0x4BD000)
void C_cluster_4BAE20::M_4BD000(int a, int b, int c, int d)
{
    Vat_118(a, b, 0, c, d);
}

// 0x4BD260 — capture a 0x100-byte string with the object's +0xFC row word as
// the id, then feed that buffer to slot +0x118 together with the incoming pair.
// WIP: same 80-byte size and instruction set, but VC6 keeps the id in edi
// across the two calls while the original reloads it from the stack.
WIP_FUNC(0x4BD260)
int C_cluster_4BAE20::M_4BD260(int a1, int a2, int a3, int a4)
{
    char buffer[0x100];
    (void)a4;
    Other_4A2140(a1, buffer, 0x100);
    M_4BD000(a1, a2, (int)buffer, a3);
}

// 0x4BCFE0 — re-seat the +0xFC row word as the capture id and pass the pair
// through 0x4BD260 with the zero mode.
MATCH_FUNC(0x4BCFE0)
int C_cluster_4BAE20::M_4BCFE0(int a1, int a2)
{
    return M_4BD260(field_fc, a1, a2, 0);
}
