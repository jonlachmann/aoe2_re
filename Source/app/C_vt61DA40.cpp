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
    void M_41A210(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x419FA0)
T_419FA0::T_419FA0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B419FA0(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        M_41A210(a1, a2, a3, a4, a5);
}
#endif

MATCH_FUNC(0x41A030)
void C_vt61DA40::M_41A030(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
}

MATCH_FUNC(0x41A040)
int __stdcall C_vt61DA40::M_41A040(int a1, int a2, int a3, int a4, int* out)
{
    (void)a1; (void)a2; (void)a3; (void)a4;
    *out = 0;
    return -1;
}

MATCH_FUNC(0x41A050)
bool C_vt61DA40::M_41A050(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return false;
}

MATCH_FUNC(0x41A060)
int C_vt61DA40::Get_41A060(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return *(int*)((char*)this + 0x8);
}

MATCH_FUNC(0x41A070)
int C_vt61DA40::M_41A070(int a, int b, int c, int d, int e, int f, int g,
                         int h, int i)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g;
    (void)h; (void)i;
    return 0;
}

MATCH_FUNC(0x41A080)
int C_vt61DA40::M_41A080(int a, int b, int c, int d, int e, int f, int g,
                         int h, int i, int j, int k, int l)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g;
    (void)h; (void)i; (void)j; (void)k; (void)l;
    return 0;
}

MATCH_FUNC(0x41A090)
float C_vt61DA40::Get_41A090(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return g_61dd2c;
}

MATCH_FUNC(0x41A0B0)
int C_vt61DA40::M_41A0B0()
{
    return 0x7fffffff;
}

MATCH_FUNC(0x41A0C0)
int C_vt61DA40::M_41A0C0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return -1;
}

MATCH_FUNC(0x41A0D0)
S41A0D0Triple C_vt61DA40::M_41A0D0(int a2, int a3)
{
    (void)a2;
    (void)a3;
    S41A0D0Triple t(0.0f, 0.0f, 0.0f);
    return t;
}

MATCH_FUNC(0x41A110)
S41A0D0Triple C_vt61DA40::M_41A110()
{
    S41A0D0Triple t(0.0f, 0.0f, 0.0f);
    return t;
}

#ifndef MATCHED_NATIVE
// 0x41A160 — load constructor: base 0x526920(fd, a2, 0), then this class's
// vtable (0x61DA40); a3 != 0 also runs the 0x41A280 load.
class B41A160 {
public:
    B41A160(int fd, int a2, int a3);   // 0x526920
    ~B41A160();
    virtual void V0();
};
class T_41A160 : public B41A160 {
public:
    T_41A160(int fd, int a2, int a3);
    int Load_41A280(int fd, int a2);
};
MATCH_FUNC(0x41A160)
T_41A160::T_41A160(int fd, int a2, int a3)
    : B41A160(fd, a2, 0)
{
    if (a3)
        Load_41A280(fd, a2);
}
#endif

#ifndef MATCHED_NATIVE
// 0x41A1D0 — copy-ctor style init: base 0x526B00(a1..a5), clear +0xA4, then
// 0x52C190(0).
class C_vt61DA40_Init2 {
public:
    char pad_00[0xa4];
    int field_a4;                 // +0xA4
    void Base_526B00(int a1, int a2, int a3, int a4, int a5);
    void Other_52C190(int v);
    void Init_41A1D0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x41A1D0)
void C_vt61DA40_Init2::Init_41A1D0(int a1, int a2, int a3, int a4, int a5)
{
    Base_526B00(a1, a2, a3, a4, a5);
    field_a4 = 0;
    Other_52C190(0);
}
#endif

// 0x41A210 — slot +0x2E8 init: base init 0x526E10, object kind 0x14, then
// create the sprite (slot +0x238) and reset the graphic (slot +0x40) when
// there is none yet. View with the two dispatched slots.
#define V41A210_S8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7();
struct C_vt61DA40_InitUnit { char pad_00[0x18]; int field_18; };
class C_vt61DA40_Init {
public:
    V41A210_S8(a) V41A210_S8(b)                    // +0x00..+0x3C
    virtual void SetGraphic_40(int g);             // +0x40
    V41A210_S8(c) V41A210_S8(d) V41A210_S8(e) V41A210_S8(f) V41A210_S8(g)
    V41A210_S8(h) V41A210_S8(i) V41A210_S8(j) V41A210_S8(k) V41A210_S8(l)
    V41A210_S8(m) V41A210_S8(n) V41A210_S8(o) V41A210_S8(p) V41A210_S8(q)
    virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3();
    virtual void r4();                             // +0x44..+0x234
    virtual void* NewSprite_238();                 // +0x238

    int field_04;
    C_vt61DA40_InitUnit* field_08;
    int field_0c;
    int field_10;
    int field_14;
    void* field_18;
    char pad_1c[0x4e - 0x1c];
    unsigned char field_4e;
    char pad_4f[0xa4 - 0x4f];
    int field_a4;

    int Init_526E10(int a1, int a2, int a3, int a4, int a5);
    void Other_52C190(int v);
    int Init_41A210(int a1, int a2, int a3, int a4, int a5);
};
#undef V41A210_S8

MATCH_FUNC(0x41A210)
int C_vt61DA40_Init::Init_41A210(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
    Init_526E10(a1, a2, a3, a4, a5);
    field_4e = 0x14;
    field_a4 = 0;
    Other_52C190(0);
    if (!field_18) {
        field_18 = NewSprite_238();
        field_10 = 0;
        SetGraphic_40(field_08->field_18);
    }
#endif
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x41A280 — load: base 0x526FD0(fd, a2), object kind 0x14, then +0xA4.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
class C_vt61DA40_Load {
public:
    char pad_00[0x4e];
    unsigned char field_4e;       // +0x4E
    char pad_4f[0xa4 - 0x4f];
    int field_a4;                 // +0xA4
    void Base_526FD0(int fd, int a2);
    int Load_41A280(int fd, int a2);
};
MATCH_FUNC(0x41A280)
int C_vt61DA40_Load::Load_41A280(int fd, int a2)
{
    Base_526FD0(fd, a2);
    field_4e = 0x14;
    sub_4BE980(fd, &field_a4, 4);
    return 1;
}
#endif

// 0x41A2C0 — slot +0x24 update override: base update 0x529640, then the
// state 3/4 transitions and the random retarget between owner ids +0x18/+0x1C.
// Helper view of the object with its vtable (the C_vt61DA40 shape has none).
class C_vt61DA40_UpdTgt {
public:
    virtual void V_00(); virtual void V_04();
    virtual void Set_08(int a, int b);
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
struct C_vt61DA40_UpdInner { char pad_00[0xa8]; int field_a8; };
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

    int pad_04;
    C_vt61DA40_UpdOwner* owner_08;
    C_vt61DA40_UpdOuter* field_0c;
    int target_10;
    char pad_14[4];
    C_vt61DA40_UpdTgt* tgt_18;
    char pad_1c[0x48 - 0x1c];
    unsigned char state_48;
    char pad_49[0xa4 - 0x49];
    int field_a4;

    unsigned char Base_529640();
    unsigned char Update_41A2C0();
};

MATCH_FUNC(0x41A2C0)
unsigned char C_vt61DA40_Upd::Update_41A2C0()
{
#ifndef MATCHED_NATIVE
    unsigned char r = Base_529640();
    switch (state_48) {
    case 4:
        if (!tgt_18->Test_18(target_10)) {
            state_48 = 5;
            field_a4 = 0;
        }
        break;
    case 3:
        if (owner_08->field_20 == 0)
            SetState_64(5);
        else
            SetState_64(4);
        break;
    }
    tgt_18->Set_08(field_0c->field_8c->field_a8, field_a4);
    if (owner_08->id_1c) {
        if (target_10 == owner_08->id_18) {
            if (tgt_18->Test_28(target_10) && rand_5FCA45() > 0x3fff) {
                Target_40(owner_08->id_1c);
                return r;
            }
        } else if (target_10 == owner_08->id_1c) {
            if (tgt_18->Test_28(target_10) && rand_5FCA45() > 0x3fff)
                Target_40(owner_08->id_18);
        }
    }
    return r;
#else
    return 0;
#endif
}

// 0x41A3F0 — vtable +0xCC: forward to the base slot body 0x52B400.
MATCH_FUNC(0x41A3F0)
void C_vt61DA40::M_41A3F0(int a, int b, int c)
{
#ifndef MATCHED_NATIVE
    Base_52B400(a, b, c);
#endif
}

MATCH_FUNC(0x474810)
float C_vt61DA40::Get_474810()
{
    return g_61dd2c;
}

MATCH_FUNC(0x52C430)
S41A0D0Triple C_vt61DA40::Copy_52C430()
{
    S41A0D0Triple t(field_38, field_40, field_3C);
    return t;
}

// 0x52C470 — face along a direction: flatten it to the ground plane, take the
// angle to the (1,0,1) diagonal, quantise it to the sprite's facing count
// (at least 8; mirrored when the cross product points down) and set it.
MATCH_FUNC(0x52C470)
void C_vt61DA40::Face_52C470(const V3_52C470& dir, int unused)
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
float C_vt61DA40::Get_52C610()
{
    return *(float*)((char*)field_08 + 0x2c);
}

MATCH_FUNC(0x547EE0)
bool C_vt61DA40::M_547EE0()
{
    return false;
}
