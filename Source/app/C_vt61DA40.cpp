#include "app/C_vt61CE24.hpp"
#include "C_vt61DA40.hpp"

extern float g_61dd2c;
extern int __cdecl rand_5FCA45();

#ifndef MATCHED_NATIVE
// 0x41A160 — load constructor: base 0x526920(fd, a2, 0), then this class's
// vtable (0x61DA40); a3 != 0 also runs the 0x41A280 load.
#include "app/T_41A160.hpp"
#endif

// 0x41A210 — slot +0x2E8 init: base init 0x526E10, object kind 0x14, then
// create the sprite (slot +0x238) and reset the graphic (slot +0x40) when
// there is none yet. View with the two dispatched slots.
#define V41A210_S8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7();
#include "app/C_vt61DA40.hpp"   // folded: C_vt61DA40_InitUnit
#include "sim/C_vt627094.hpp"   // folded: C_vt61DA40_Init
#undef V41A210_S8

#ifndef MATCHED_NATIVE
// 0x41A280 — load: base 0x526FD0(fd, a2), object kind 0x14, then +0xA4.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
#endif

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
extern void __cdecl sub_5F90B0(void* p);
#include "app/C_cluster_41A150.hpp"
#endif

MATCH_FUNC(0x52C430)
S41A0D0Triple RGE_Animated_Object::Copy_52C430()
{
    S41A0D0Triple t(field_38, field_40, field_3C);
    return t;
}

// 0x52C470 — face along a direction: flatten it to the ground plane, take the
// angle to the (1,0,1) diagonal, quantise it to the sprite's facing count
// (at least 8; mirrored when the cross product points down) and set it.
MATCH_FUNC(0x52C470)
void RGE_Animated_Object::Face_52C470(const V3_52C470& dir, int unused)
{
#ifndef MATCHED_NATIVE   // calls out (acos, Cross, SetFacing); keeps the TU probe-linkable
    V3_52C470 v = dir;
    v.y = 0.0f;
    v.Normalize();
    V3_52C470 w(1.0f, 0.0f, 1.0f);
    w.Normalize();
    float ang = v.Dot(w);
    if (ang == 1.0f)
        ang = 0.0f;
    else if (ang == -1.0f)
        ang = 3.1415927f;
    else
        ang = (float)acos(ang);
    V3_52C470 c;
    c = v.Cross(w);
    int pos = 1;
    if (c.y < 0.0f)
        pos = 0;
    int n;
    if (field_10 && field_10->count_60 > 8)
        n = field_10->count_60;
    else
        n = 8;
    ang = ang / (6.2831855f / n);
    int k = (int)floor(ang);
    if ((float)k + 0.5f <= ang)
        k++;
    if (!pos)
        k = n - k;
    SetFacing_52C200(k);
#endif
}

MATCH_FUNC(0x52C610)
float RGE_Animated_Object::Get_52C610()
{
    return *(float*)((char*)field_08 + 0x2c);
}
