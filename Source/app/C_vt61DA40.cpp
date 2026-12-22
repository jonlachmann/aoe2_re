#include "app/C_vt61CE24.hpp"
#include "C_vt61DA40.hpp"

extern float g_61dd2c;
extern int __cdecl rand_5FCA45();

#ifndef MATCHED_NATIVE
// 0x419FA0 — constructor: base 0x526890(a1..a5, 0), then this class's vtable
// (0x61DA40); a6 != 0 also runs the 0x41A210 setup with a1..a5. A real C++
// ctor (EH state 0 after the base); the base dtor is non-virtual so no
// deleting-dtor COMDAT shares the _419FA0 suffix.
class B419FA0 {
public:
    B419FA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B419FA0();
    virtual void V0();
};
class T_419FA0 : public B419FA0 {
public:
    T_419FA0(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_41A210(int a1, int a2, int a3, int a4, int a5);
};
#endif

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

// 0x41A2C0 — slot +0x24 update override: base update 0x529640, then the
// state 3/4 transitions and the random retarget between owner ids +0x18/+0x1C.
// Helper view of the object with its vtable (the RGE_Animated_Object shape has none).
class C_vt61DA40_UpdTgt {
public:
    virtual void V_00(); virtual void V_04();
    virtual void Set_08(float a, float b);
    virtual void V_0C(); virtual void V_10(); virtual void V_14();
    virtual unsigned char Test_18(int id);
    virtual void V_1C(); virtual void V_20(); virtual void V_24();
    virtual unsigned char Test_28(int id);
};
struct C_vt61DA40_UpdOwner {
    char pad_00[0x18];
    int id_18;
    int id_1c;
    int field_20;
};
struct C_vt61DA40_UpdInner { char pad_00[0xa8]; float field_a8; };   // +0xA8 passed as dt to slot +0x08 (0x41A890 Update(float dt, float speed))
struct C_vt61DA40_UpdOuter { char pad_00[0x8c]; C_vt61DA40_UpdInner* field_8c; };

class C_vt61DA40_Upd {
public:
    virtual void V_00(); virtual void V_04(); virtual void V_08(); virtual void V_0C();
    virtual void V_10(); virtual void V_14(); virtual void V_18(); virtual void V_1C();
    virtual void V_20(); virtual void V_24(); virtual void V_28(); virtual void V_2C();
    virtual void V_30(); virtual void V_34(); virtual void V_38(); virtual void V_3C();
    virtual void Target_40(int id);
    virtual void V_44(); virtual void V_48(); virtual void V_4C(); virtual void V_50();
    virtual void V_54(); virtual void V_58(); virtual void V_5C(); virtual void V_60();
    virtual void SetState_64(int s);
};

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
extern void __cdecl sub_5F90B0(void* p);
#include "app/C_cluster_41A150.hpp"
MATCH_FUNC(0x45D0F0)
RGE_Animated_Object* RGE_Animated_Object::D_45D0F0(int flags)
{
    ((C_cluster_41A150*)this)->M_41A150();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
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
