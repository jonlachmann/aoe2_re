#include "C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;
extern void __stdcall sub_48CB50(int a1);
extern void __stdcall sub_48C860(void* a1);
extern void __cdecl sub_4BEBD0(void* a1, void* a2, int a3);

MATCH_FUNC(0x4079B0)
int C_vt61CE24::M_4079B0()
{
    if (this->field_10 != 0)
    {
        if (((T52B460Target*)this->field_08)->Method_52B460((int)this->field_10) <= this->field_40)
            return 1;
        return 0;
    }
    if (((T52B460Target*)this->field_08)->Method_52B510((int)this->field_20, (int)this->field_24, this->field_28) <= this->field_40)
        return 1;
    return 0;
}

MATCH_FUNC(0x407B50)
void C_vt61CE24::M_407B50(void* a1)
{
    int x = (int)this->field_3C;
    int y = (int)this->field_38;
    ((T5DDB50Target*)*(void**)((char*)a1 + 0x88))->Hook_5DDB50(y, x);
}
#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

// 0x410840 — install the vtable at 0x61D4E8 and forward to 0x4114F0.
extern void sub_4114F0();
class S410840 {
public:
    void M_410840();
};

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.
class S4119D0 {
public:
    void M_4119D0();
};

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.
class S411A30 {
public:
    void M_411A30();
};

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
class T4060A0 {
public:
    unsigned char Other_4060A0();
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);


class Td40bce0 {
public:
    void Other_40bce0();
};
class Sd40B7B0 {
public:
    Sd40B7B0* D_40B7B0(int flags);
};

class Td40cba0 {
public:
    void Other_40cba0();
};
class Sd40CAD0 {
public:
    Sd40CAD0* D_40CAD0(int flags);
};

class Td40d640 {
public:
    void Other_40d640();
};
class Sd40D4B0 {
public:
    Sd40D4B0* D_40D4B0(int flags);
};

class Td410840 {
public:
    void Other_410840();
};
class Sd410820 {
public:
    Sd410820* D_410820(int flags);
};

class Td4114f0 {
public:
    void Other_4114f0();
};
class Sd411430 {
public:
    Sd411430* D_411430(int flags);
};

class Td4119d0 {
public:
    void Other_4119d0();
};
class Sd4119B0 {
public:
    Sd4119B0* D_4119B0(int flags);
};

class Td411a30 {
public:
    void Other_411a30();
};
class Sd411A10 {
public:
    Sd411A10* D_411A10(int flags);
};

// 0x408C20 — one-argument call on the field at +0x130, zero when null.
class Tc4060B0 {
public:
    int Other_4060B0(int a1);
};

// 0x408830 — conditional call on the object referenced at +0x130.
class T405F00 {
public:
    void Hook_405F00(int a1);     // unresolved callee at 0x405F00
};

// 0x408880 — conditional call on the object referenced at +0x130.
class T405F50 {
public:
    void Hook_405F50(int a1);     // unresolved callee at 0x405F50
};
MATCH_FUNC(0x407D30)
C_vt61CE24* C_vt61CE24::D_407D30(int flags)
{
    Dtor_407DC0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
// 0x408770 — vtable +0x30C: look up object type id in the unit's owner list
// (field_08 +0x474400); if the +0x130 list doesn't hold its class yet, add it
// and hand the new entry to slot +0x318.
class T408770Type {
public:
    char pad_00[6];
    short field_06;               // +0x06
};
class T408770Types {
public:
    T408770Type* Find_474400(short id);
};
class T408770List {
public:
    virtual void s00(); virtual void s04();
    virtual void* Add_08(T408770Type* t, int a, float b, float c, float d); // +0x08
    int Find_4060B0(int a1);
};
MATCH_FUNC(0x408770)
void C_vt61CE24::Attach_408770(short id)
{
    T408770Type* t = ((T408770Types*)field_08)->Find_474400(id);
    if (t && !((T408770List*)field_130)->Find_4060B0(t->field_06)) {
        void* e = ((T408770List*)field_130)->Add_08(t, 0, -1.0f, -1.0f, -1.0f);
        if (e)
            M_408850(e);
    }
}

MATCH_FUNC(0x408830)
void C_vt61CE24::M_408830(int a1)
{
    if (a1 != 0)
        ((T405F00*)this->field_130)->Hook_405F00(a1);
}
// 0x408850 — vtable +0x318: clear the +0x130 list, then add a1 when non-null.
MATCH_FUNC(0x408850)
void C_vt61CE24::M_408850(void* a1)
{
    field_130->Clear_4058C0();
    if (a1)
        ((T405F00*)field_130)->Hook_405F00((int)a1);
}
MATCH_FUNC(0x408880)
void C_vt61CE24::M_408880(int a1)
{
    if (a1 != 0)
        ((T405F50*)this->field_130)->Hook_405F50(a1);
}
MATCH_FUNC(0x4089C0)
bool C_vt61CE24::M_4089C0()
{
    return ((T4060A0*)this->field_130)->Other_4060A0() ? true : false;
}
// 0x408A90 — vtable +0xD8: forward to slot +0x4C of the +0x130 list's current
// entry, zero when there is none.
class T408A90Entry {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual int V4C();            // +0x4C
};
class T408A90List {
public:
    T408A90Entry* Get_406170();
};
MATCH_FUNC(0x408A90)
int C_vt61CE24::M_408A90()
{
    T408A90Entry* e = ((T408A90List*)field_130)->Get_406170();
    if (e)
        return e->V4C();
    return 0;
}

// 0x408B90 — vtable +0x150: the current entry's +0x0C byte when the +0x130
// list has one, else 0.
struct T408B90Entry {
    char pad_00[0xc];
    unsigned char byte_0c;        // +0x0C
};
MATCH_FUNC(0x408B90)
unsigned char C_vt61CE24::M_408B90()
{
    if (((T4060A0*)field_130)->Other_4060A0() == 1)
        return ((T408B90Entry*)((T408A90List*)field_130)->Get_406170())->byte_0c;
    return 0;
}

MATCH_FUNC(0x408C20)
int C_vt61CE24::M_408C20(int a1)
{
    if (this->field_130)
        return ((Tc4060B0*)this->field_130)->Other_4060B0(a1);
    return 0;
}
MATCH_FUNC(0x40B7B0)
Sd40B7B0* Sd40B7B0::D_40B7B0(int flags)
{
    ((Td40bce0*)this)->Other_40bce0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x40C520)
char* S40GetBulk::Get_40C520()
{
    return (char*)this + 0x1f8;
}
MATCH_FUNC(0x40CAD0)
Sd40CAD0* Sd40CAD0::D_40CAD0(int flags)
{
    ((Td40cba0*)this)->Other_40cba0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x40CBC0)
void S40SetBulk::SetInt_40CBC0(int v)
{
    *(int*)((char*)this + 0xf0) = v;
}
MATCH_FUNC(0x40D4B0)
Sd40D4B0* Sd40D4B0::D_40D4B0(int flags)
{
    ((Td40d640*)this)->Other_40d640();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x410820)
Sd410820* Sd410820::D_410820(int flags)
{
    ((Td410840*)this)->Other_410840();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x410840)
void S410840::M_410840()
{
    *(void**)this = (void*)0x61D4E8;
    sub_4114F0();
}
MATCH_FUNC(0x411430)
Sd411430* Sd411430::D_411430(int flags)
{
    ((Td4114f0*)this)->Other_4114f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4119B0)
Sd4119B0* Sd4119B0::D_4119B0(int flags)
{
    ((Td4119d0*)this)->Other_4119d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4119D0)
void S4119D0::M_4119D0()
{
    *(void**)this = (void*)0x61D6C8;
    sub_4114F0();
}
MATCH_FUNC(0x411A10)
Sd411A10* Sd411A10::D_411A10(int flags)
{
    ((Td411a30*)this)->Other_411a30();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x411A30)
void S411A30::M_411A30()
{
    *(void**)this = (void*)0x61D704;
    sub_4114F0();
}

MATCH_FUNC(0x407FD0)
void C_vt61CE24::M_407FD0(void* a1)
{
    sub_48C860(a1);
    sub_4BEBD0(a1, &this->byte_12c, 1);
    sub_4BEBD0(a1, &this->byte_134, 1);
    ((T4058C0Target*)this->field_130)->Method_405880(a1);
}

MATCH_FUNC(0x407E30)
void C_vt61CE24::M_407E30()
{
    if (this->field_130 != 0)
        this->field_130->Clear_4058C0();
    this->Hook_526CA0();
}

MATCH_FUNC(0x407FB0)
void C_vt61CE24::M_407FB0()
{
    this->Hook_529AF0();
    this->field_130->Clear_405860();
}

MATCH_FUNC(0x408010)
void C_vt61CE24::M_408010(int a1)
{
    sub_48CB50(a1);
    this->field_130->Clear_4058C0();
}

MATCH_FUNC(0x408030)
void C_vt61CE24::M_408030()
{
    this->field_130->Clear_4058C0();
    this->Hook_52A990();
}

MATCH_FUNC(0x407E80)
int C_vt61CE24::M_407E80(int a1, int a2, int a3, int a4, int a5)
{
    C_vt61CE24::Init_48C330(a1, a2, a3, a4, a5);
    this->byte_4e = 0x28;
    this->byte_12c = 0;
    this->field_130 = (T4058C0Target*)this->Vat_32C();
    this->byte_134 = 0;
    return 1;
}

MATCH_FUNC(0x408060)
void C_vt61CE24::M_408060(void* a1, int a2, int a3, int a4)
{
    if (a1 != (void*)this)
    {
        Vat_308(a1, a2, a3, a4, 0, -1);
        this->byte_134++;
    }
}

MATCH_FUNC(0x407E50)
void C_vt61CE24::M_407E50(int a1, int a2, int a3, int a4, int a5)
{
    this->Hook_48C240(a1, a2, a3, a4, a5);
    this->byte_12c = 0;
}

#ifndef MATCHED_NATIVE
// 0x407AA0 — unit constructor: base 0x48BF30(a1..a5, 0), vtable 0x61CE24,
// and with a6 != 0 the 0x407E80 setup (a1..a5). Real C++ ctor (EH state 0).
class B407AA0 {
public:
    B407AA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x48BF30
    ~B407AA0();
    virtual void V0();
};
class T_407AA0 : public B407AA0 {
public:
    T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6);
    int M_407E80(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x407AA0)
T_407AA0::T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B407AA0(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        M_407E80(a1, a2, a3, a4, a5);
}
#endif

MATCH_FUNC(0x407B30)
bool C_vt61CE24::M_407B30()
{
    return false;
}

MATCH_FUNC(0x407B40)
int C_vt61CE24::M_407B40()
{
    return 0;
}

MATCH_FUNC(0x407B80)
int C_vt61CE24::M_407B80(int unused)
{
    (void)unused;
    return 0;
}

MATCH_FUNC(0x407B90)
float C_vt61CE24::Get_407B90(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x407BA0)
int C_vt61CE24::M_407BA0()
{
    return -1;
}

MATCH_FUNC(0x407BB0)
float C_vt61CE24::Get_407BB0()
{
    return g_61c5a8;
}

MATCH_FUNC(0x407BC0)
bool C_vt61CE24::M_407BC0(int unused)
{
    (void)unused;
    return false;
}

MATCH_FUNC(0x407BD0)
bool C_vt61CE24::M_407BD0(int unused)
{
    (void)unused;
    return true;
}

MATCH_FUNC(0x407BE0)
bool C_vt61CE24::M_407BE0()
{
    return true;
}

MATCH_FUNC(0x407BF0)
void C_vt61CE24::M_407BF0(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

MATCH_FUNC(0x407C30)
int C_vt61CE24::M_407C30(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 0;
}

MATCH_FUNC(0x407C50)
void C_vt61CE24::M_407C50(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x407C60)
int C_vt61CE24::M_407C60(int unused)
{
    (void)unused;
    return -1;
}

MATCH_FUNC(0x407C70)
float C_vt61CE24::Get_407C70()
{
    return field_A4;
}

MATCH_FUNC(0x407C80)
float C_vt61CE24::Get_407C80()
{
    return field_B8;
}

MATCH_FUNC(0x407C90)
void C_vt61CE24::Set_407C90()
{
    count = 0;
}

MATCH_FUNC(0x407CA0)
int C_vt61CE24::Get_407CA0()
{
    return count;
}

MATCH_FUNC(0x407CB0)
S407CB0Vec3 C_vt61CE24::CopyE4_407CB0()
{
    return vec_E4;
}

MATCH_FUNC(0x407CE0)
int C_vt61CE24::Get_407CE0()
{
    return (int)field_108;
}

MATCH_FUNC(0x407CF0)
int C_vt61CE24::Get_407CF0()
{
    return field_114;
}

MATCH_FUNC(0x407D00)
S407CB0Vec3 C_vt61CE24::CopyF0_407D00()
{
    return vec_F0;
}

MATCH_FUNC(0x408650)
void C_vt61CE24::M_408650(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x408660)
void C_vt61CE24::Wrap_408660()
{
    ((S408660Target*)field_08)->Vat_30(field_0C);
}

MATCH_FUNC(0x408670)
void C_vt61CE24::Wrap_408670()
{
    ((S408660Target*)field_08)->Vat_34(field_0C);
}

// 0x4088C0 — update override: base update 0x48D490, then drive the attached
// action list at +0x130 by state (+0x48), then 0x48D550.
MATCH_FUNC(0x4088C0)
unsigned char C_vt61CE24::Update_4088C0()
{
    unsigned char r = Base_48D490();
    if (state_48 > 2) {
        if (field_130->field_08)
            field_130->Clear_4058C0();
    } else if (!field_130->field_08) {
        if (state_48 == 2) {
            short id = *(short*)((char*)field_08 + 0xfc);
            if (id != -1)
                Attach_408770(id);
        }
    } else if (field_20) {
        field_130->Vt_0C();
    } else {
        unsigned char s = field_130->State_10();
        if (s == 3 || s == 1)
            field_130->Hook_405FD0();
    }
    Post_48D550();
    return r;
}

MATCH_FUNC(0x408BC0)
float C_vt61CE24::Get_408BC0()
{
    return *(float*)((char*)field_08 + 0x100);
}

MATCH_FUNC(0x41A0A0)
float C_vt61CE24::Get_41A0A0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return g_61c584;
}

MATCH_FUNC(0x41A410)
char C_vt61CE24::Dec_41A410(int unused)
{
    (void)unused;
    unsigned char result = this->field_4F;
    if (result > 0) {
        result = --result;
        this->field_4F = result;
    }
    return (char)result;
}

MATCH_FUNC(0x4747F0)
float C_vt61CE24::Get_4747F0(int unused)
{
    (void)unused;
    return g_61c584;
}

MATCH_FUNC(0x474800)
float C_vt61CE24::Get_474800()
{
    return g_61c584;
}

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Remaining diff: the original copies the graphic pointer eax -> edx before
// `movsx edi, [edx+0x60]` (2 bytes, shifts the tail). Tried: n via local g
// (VC6 then CSEs the short into ax), via a re-read of field_10, an inline
// getter (member / free taking this), a second local g2, both casts in the
// condition, and reading field_60 twice inside the expression.
struct T48C330Gfx {
    char pad_00[0x60];
    short field_60;               // +0x60 facing count
    char pad_62[0x70 - 0x62];
    unsigned char field_70;       // +0x70 flags
};
extern "C" int __cdecl rand_5FCA45();
extern double g_621d30;
extern float g_62117c;
WIP_FUNC(0x48C330)
int C_vt61CE24::Init_48C330(int a1, int a2, int a3, int a4, int a5)
{
    Reset_492210();
    Init_41A210(a1, a2, a3, a4, a5);
    byte_4e = 0x1e;
    T48C330Gfx* g = (T48C330Gfx*)field_10;
    if (g && (g->field_70 & 2) && g->field_60 > 1) {
        int n = ((T48C330Gfx*)field_10)->field_60;
        field_B8 = (float)((rand_5FCA45() * n / 0x7fff) * (g_621d30 / n));
        if (field_B8 < g_61C584)
            field_B8 += g_62117c;
        else if (field_B8 > g_62117c)
            field_B8 -= g_62117c;
    }
    SyncFacing_48CE80();
    return 1;
}

// 0x48CAE0 — vtable +0x40: set the graphic (null = the unit's default at
// [+0x08]+0x18), remembering the previous one, then resync the facing.
struct T48CAE0Unit {
    char pad_00[0x18];
    void* field_18;               // +0x18 default graphic
};
MATCH_FUNC(0x48CAE0)
void C_vt61CE24::SetGraphic_48CAE0(void* p)
{
    if (!p)
        p = ((T48CAE0Unit*)field_08)->field_18;
    if (field_10 != p) {
        field_14 = field_10;
        SetGraphic_52A380(p);
        SyncFacing_48CE80();
    }
}

MATCH_FUNC(0x48CB90)
unsigned char C_vt61CE24::M_48CB90()
{
    if (field_A4 > g_61C584)
        return 1;
    return 0;
}

MATCH_FUNC(0x48CBB0)
void C_vt61CE24::Set_48CBB0()
{
    field_A4 = 0.0f;
}

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;
MATCH_FUNC(0x48CBC0)
float C_vt61CE24::Diff_48CBC0(C_vt61CE24* t, float x, float y)
{
    int n;
    float dx, dy;
    float a;
    if (field_10 != 0)
    {
        n = ((T48C330Gfx*)field_10)->field_60;
        if (n < 8)
            n = 8;
    }
    else
        n = 8;
    if (field_10 == 0 || ((T48C330Gfx*)field_10)->field_60 <= 0)
        return 0.0f;
    if (t != 0)
    {
        dx = t->field_38 - field_38;
        dy = t->field_3C;
    }
    else
    {
        dx = x - field_38;
        dy = y;
    }
    dy -= field_3C;
    a = (float)atan2(dy, dx);
    if (a < g_61c584)
        a += g_62117c;
    a -= field_B8;
    if (a > g_621404)
        a -= g_62117c;
    if (a < g_621d4c)
        a += g_62117c;
    return a * n * g_621d48;
}

// 0x48CE80 — vtable +0x2F4: derive the facing index from the facing angle
// field_B8 for the graphic's facing count (min 8); 0 without a graphic.
struct T48CE80Gfx {
    char pad_00[0x60];
    short field_60;               // +0x60 facing count
};
extern float g_620b10;
extern float g_621d48;
extern float g_61c588;
MATCH_FUNC(0x48CE80)
void C_vt61CE24::SyncFacing_48CE80()
{
    T48CE80Gfx* g = (T48CE80Gfx*)field_10;
    int n;
    if (g != 0 && (n = g->field_60) >= 8)
        ;
    else
        n = 8;
    if (g != 0 && g->field_60 > 0) {
        float fn = (float)n;
        float v = (field_B8 - g_620b10) * fn;
        v = v * g_621d48 + g_61c588;
        if (v < g_61C584)
            v += fn;
        SetFacing_52C200((int)v);
    } else {
        SetFacing_52C200(0);
    }
}

#define UNIT ((T48CF00Unit*)field_08)
#define OWNER ((T48CF00Owner*)field_0C)

// Move override: lay a trail of effects (mode 1: one at the old spot, mode 2:
// one every field_dc along the path, carrying the remainder in field_A8),
// keep the unit inside the map border, call the base move, then play the
// terrain footstep sounds when the tile's terrain changes or the unit crosses
// a sound-grid cell, and remember the last position in vec_E4 (x, z, y).
// Remaining diff: the int temp of (float)n lands in fn's slot ([1c]) instead
// of pz's ([28]), and from the same-terrain block on the scratch registers are
// rotated (eax/ecx/edx), costing one byte; statement-order and CSE variants
// fix one or the other, not both. Also tried: (float)i, `float fn = n`, fn
// declared before/between px/py/pz/i.
WIP_FUNC(0x48CF00)
float C_vt61CE24::SetLocation_48CF00(float x, float y, float z)
{
    if (UNIT->field_d8 != 0 && field_1C != 0 && UNIT->field_d6 != -1) {
        T48CF00Graphic* g = OWNER->field_74[UNIT->field_d6];
        if (g != 0) {
                switch (UNIT->field_d8) {
                case 1:
                    OWNER->field_8c->field_70->Add_524420(g->field_18, field_38, field_3C, field_40, byte_35, 0, -1);
                    break;
                case 2: {
                    float dx = x - field_38;
                    float dy = y - field_3C;
                    float dz = z - field_40;
                    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz) + field_A8;
                    short n = (short)(dist / UNIT->field_dc);
                    if (n > 0) {
                        float px = field_38;
                        float py = field_3C;
                        float pz = field_40;
                        int i = n;
                        float fn = (float)n;
                        dx = dx / fn;
                        dy = dy / fn;
                        dz = dz / fn;
                        do {
                            OWNER->field_8c->field_70->Add_524420(g->field_18, px, py, pz, byte_35, 0, -1);
                            px += dx;
                            py += dy;
                            pz += dz;
                        } while (--i);
                        field_A8 = dist - fn * UNIT->field_dc;
                    } else {
                        field_A8 = dist + field_A8;
                    }
                    break;
                }
                }
            }
    }

    float ox = field_38;
    float oy = field_3C;
    float oz = field_40;
    T48CF00Tile* oldTile = field_1C;
    char oldC0 = field_C0;
    if (Get_48E2D0() > 0.0000001f) {
        float w;
        float lox = UNIT->field_34 + 0.01f;
        if (x < lox) {
            x = lox;
        } else {
            w = (float)OWNER->field_8c->field_34->field_08;
            if (x > w - lox)
                x = w - UNIT->field_34 - 0.01f;
        }
        float loy = UNIT->field_38 + 0.01f;
        if (y < loy) {
            y = loy;
        } else {
            w = (float)OWNER->field_8c->field_34->field_08;
            if (y > w - loy)
                y = w - UNIT->field_38 - 0.01f;
        }
    }
    float result = SetLocation_529E50(x, y, z);

    short st = UNIT->field_6e;
    if (st >= 0 && field_1C != 0) {
        unsigned char newT = field_1C->field_05;
        T48CF00Sound* snd = OWNER->field_8c->field_64[st];
        unsigned char oldT = oldTile ? oldTile->field_05 : 0xFF;
        if (oldC0 && oldTile) {
            if (field_C0) {
                if (oldT != newT) {
                    int s = snd[newT].field_04;
                    if (s > 0)
                        OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], field_38, field_3C, field_40, byte_35, 8, -1);
                    snd += oldT;
                    if (snd->field_00 > 0)
                        OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[snd->field_04], ox, oy, oz, byte_35, 8, -1);
                } else {
                    T48CF00Sound* e = &snd[newT];
                    int s = e->field_08;
                    if (s > 0) {
                        float scale = (float)e->field_0c;
                        if ((int)(field_38 * scale) != (int)(ox * scale) || (int)(field_3C * scale) != (int)(oy * scale))
                            OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], field_38, field_3C, field_40, byte_35, 0, -1);
                    }
                }
            } else {
                int s = snd[oldT].field_00;
                if (s > 0)
                    OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], ox, oy, oz, byte_35, 8, -1);
            }
        } else if (field_C0 && oldTile) {
            int s = snd[newT].field_04;
            if (s > 0)
                OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], field_38, field_3C, field_40, byte_35, 8, -1);
        }
    }

    if (fabs(field_38 - vec_E4.x) > 0.0000001f || fabs(field_3C - vec_E4.z) > 0.0000001f || fabs(field_40 - vec_E4.y) > 0.0000001f) {
        field_114 = OWNER->field_8c->field_10;
        vec_E4.x = field_38;
        vec_E4.y = field_40;
        vec_E4.z = field_3C;
    }
    return result;
}

#undef UNIT
#undef OWNER

// 0x48D400 — vtable +0x3C: set the height through the base, enable terrain
// sounds only when it took the requested value and there is a tile.
MATCH_FUNC(0x48D400)
float C_vt61CE24::SetZ_48D400(float z)
{
    if (SetZ_52A340(z) == z)
        field_C0 = 1;
    else
        field_C0 = 0;
    if (field_1C == 0)
        field_C0 = 0;
    return field_40;
}

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_66db74, matched as stdcall sub_49BCA0 in ui/free_ui.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.
#ifndef MATCHED_NATIVE
class T48D550Map { public: int Mark_49BCA0(C_vt61CE24* u, char v); };
extern T48D550Map* g_66db74;
MATCH_FUNC(0x48D550)
void C_vt61CE24::Post_48D550()
{
    if (Moving_48F7F0() == 1)
        g_66db74->Mark_49BCA0(this, 0x10);
    else
        g_66db74->Mark_49BCA0(this, 0);
}
#endif

MATCH_FUNC(0x48E2D0)
double C_vt61CE24::Get_48E2D0()
{
    int* v1 = (int*)this->field_10;
    if (v1 && *(float*)((char*)v1 + 100) > 0.0)
        return *(float*)((char*)this->field_08 + 196) * *(float*)((char*)v1 + 100);
    else
        return *(float*)((char*)this->field_08 + 196);
}

// 0x48E300 — vtable +0x14C: byte_D4 unless the slot +0x150 state is 6 or 7.
MATCH_FUNC(0x48E300)
unsigned char C_vt61CE24::M_48E300()
{
    int s = M_408B90();
    if (s == 6 || s == 7)
        return 0;
    return byte_D4;
}

MATCH_FUNC(0x48E330)
void C_vt61CE24::SetByte_48E330(unsigned char v)
{
    byte_D4 = v;
}

MATCH_FUNC(0x48E340)
int C_vt61CE24::Get_48E340(int index)
{
    if (index < 0 || index >= this->count)
        return 0;
    else
        return (int)this->records + 12 * index;
}

// 0x48E4C0 — vtable +0x1F4: free the 12-byte record array.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x48E4C0)
void C_vt61CE24::Clear_48E4C0()
{
    if (records) {
        sub_5F90B0(records);
        records = 0;
    }
    count = 0;
    field_E0 = 0;
}

// 0x48F190 — vtable +0x25C: face along dir (base 0x52C470), keep it as the
// forward vector and make the side vector up x dir, normalized.
MATCH_FUNC(0x48F190)
void C_vt61CE24::Face_48F190(Vector3* dir, Vector3* up)
{
    Face_52C470(*dir, (int)up);
    vec_F0 = *dir;
    vec_FC = up->Cross(*dir);
    vec_FC.Normalize();
}

MATCH_FUNC(0x48F470)
float C_vt61CE24::M_48F470()
{
    if (field_110 != 0)
        return *(float*)((char*)field_110 + 8);
    return g_61C584;
}

// 0x48F490 / 0x48F540 — vtable +0x274/+0x27C: store into the +0x110 movement
// record (allocated on the first non-zero value).
class T48F490Path {
public:
    float f[6];
    T48F490Path();                // 0x4A68A0
};
MATCH_FUNC(0x48F490)
void C_vt61CE24::SetPathZ_48F490(float a)
{
    if (!field_110) {
        if (a == g_61C584)
            return;
        field_110 = new T48F490Path;
        if (!field_110)
            return;
    }
    ((T48F490Path*)field_110)->f[2] = a;
}

MATCH_FUNC(0x48F520)
float C_vt61CE24::M_48F520()
{
    if (field_110 != 0)
        return *(float*)((char*)field_110 + 0x14);
    return g_61C584;
}

MATCH_FUNC(0x48F540)
void C_vt61CE24::SetSpeed_48F540(float speed)
{
    if (!field_110) {
        if (speed == g_61C584)
            return;
        field_110 = new T48F490Path;
        if (!field_110)
            return;
    }
    ((T48F490Path*)field_110)->f[5] = speed;
}

// 0x48F5D0 — vtable +0x280: move t along the forward vector from the last
// position (vec_E4 is x, z, y).
MATCH_FUNC(0x48F5D0)
void C_vt61CE24::Advance_48F5D0(float t)
{
    if (fabsf(t) >= g_61d998) {
        Vector3 p = vec_E4;
        p += t * vec_F0;
        SetLocation_48CF00(p.x, p.z, p.y);
    }
}

// Rotate both direction vectors about the up axis, renormalize, and set the
// facing step (2*pi / frame count) for the current facing index.
MATCH_FUNC(0x48F6A0)
void C_vt61CE24::Rotate_48F6A0(float angle)
{
    Matrix3 rot;
    rot.Rotation_4875B0(angle, (Vector3*)&g_66e3e8);
    vec_F0 = rot * vec_F0;
    vec_FC = rot * vec_FC;
    vec_F0.Normalize();
    vec_FC.Normalize();
    Face_48F190(&vec_F0, (Vector3*)&g_66e3e8);
    int n;
    T48F6A0Sub* sub = (T48F6A0Sub*)field_10;
    if (sub != 0 && sub->f60 > 8)
        n = sub->f60;
    else
        n = 8;
    if (byte_35 >= n) {
        field_B8 = 0.0f;
        return;
    }
    field_B8 = (byte_35 + 1) * (6.2831855f / n);
}

// 0x48F7F0 — vtable +0x28C: the movement record's velocity is non-zero.
MATCH_FUNC(0x48F7F0)
int C_vt61CE24::Moving_48F7F0()
{
    if (field_110 != 0 && ((Vector3*)field_110)->Magnitude() > g_61c584)
        return 1;
    return 0;
}

// 0x48F830 — vtable +0x290: stop (zero both movement values, clear byte_D4
// and the +0x60 dword via 0x52C120).
MATCH_FUNC(0x48F830)
void C_vt61CE24::Stop_48F830()
{
    SetPathZ_48F490(0);
    SetSpeed_48F540(0);
    SetByte_48E330(0);
    Set_52C120();
}

// 0x48F860 — vtable +0x294: projected distance a1 + a2*a3 (kept in a2), clamped to
// [0, range] (range = proto +0xC4, scaled by sub +0x64 when positive). A
// resolved target (+0x78) of the same side (0x46C690 == 2) gives 0; other
// known relations give its +0xB0; unrelated targets keep distances below 10.
MATCH_FUNC(0x48F860)
float C_vt61CE24::Range_48F860(float a1, float a2, float a3, int a4)
{
    a2 = a2 * a3 + a1;
    T48F860Target* t = ((T48F860Owner*)field_0C)->world_8c->Find_5EB0F0(field_78);
    if (t)
    {
        if (t->Kind_78() == 1 || !t->M_46C0E0(field_04))
        {
            if (t->M_46C690(field_04) == 2)
                return g_61c584;
            if (t->M_46C690(field_04) != -1)
                return t->field_b0;
            if (a2 < 10.0f)
                return a2;
        }
    }
    float range;
    T48F860Sub* sub = (T48F860Sub*)field_10;
    if (sub && sub->scale_64 > 0.0)
        range = ((T48F860Proto*)field_08)->range_c4 * sub->scale_64;
    else
        range = ((T48F860Proto*)field_08)->range_c4;
    if (a2 > range)
        return range;
    if (a2 < g_61c584)
        return g_61c584;
    return a2;
}

MATCH_FUNC(0x48F950)
void C_vt61CE24::M_48F950(int v)
{
    char* p = (char*)field_108;
    if (p != 0)
        *(int*)(p + 0x28) = v;
}

MATCH_FUNC(0x48F970)
int C_vt61CE24::Get_48F970()
{
    return field_04;
}

MATCH_FUNC(0x4919A0)
double C_vt61CE24::Get_4919A0(int unused)
{
    (void)unused;
    int* v2 = (int*)this->field_10;
    if (v2 && *(float*)((char*)v2 + 100) > 0.0)
        return *(float*)((char*)this->field_08 + 196) * *(float*)((char*)v2 + 100);
    else
        return *(float*)((char*)this->field_08 + 196);
}

// Unit direction from a to b in the ground plane (y dropped); the facing
// vec_F0 when a == b. Always 1.
// WIP: the b - a temp is copied to *out through ecx/edx/esi (+ a late
// push edi) in the original; ours copies one dword at a time through esi.
// Tried: named temp, const& temp, member-wise copy, reference to *out,
// memcpy, explicit inline operator= on Vector3 (breaks 5 neighbours).
WIP_FUNC(0x4919E0)
int C_vt61CE24::Dir_4919E0(Vector3* a, Vector3* b, Vector3* out)
{
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        *out = vec_F0;
        return 1;
    }
    *out = *b - *a;
    out->y = 0.0f;
    out->Normalize();
    return 1;
}

// Unit type at [this+0x08]: slot +0x58 gives the turn rate.
class T491AA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15();
    virtual float TurnRate();              // +0x58
};

// Signed turn from b toward a: the angle between them, clamped to
// turn rate * scale (*clamped says whether it was), negated when the cross
// product b x a points up (+y).
MATCH_FUNC(0x491AA0)
float C_vt61CE24::TurnAngle_491AA0(Vector3* a, Vector3* b, float scale, int* clamped)
{
    float ang = b->Angle(*a);
    float r = ((T491AA0Unit*)field_08)->TurnRate() * scale;
    if (ang > r) {
        if (ang < 0.0f)
            ang = -r;
        else
            ang = r;
        *clamped = 1;
    } else {
        *clamped = 0;
    }
    Vector3 c;
    c = b->Cross(*a);
    if (c.y > 0.0f)
        return -ang;
    return ang;
}

// Where does c lie relative to segment a-b: 1 = at a (or a==c), 2 = past b
// from a's side within reach, 0 = farther from b than a is. Modes 3/4 compare
// in the ground plane (y dropped).
MATCH_FUNC(0x491B50)
int C_vt61CE24::Classify_491B50(Vector3* a, Vector3* b, Vector3* c)
{
    Vector3 ab, ac, cb;
    ab = *a - *b;
    ac = *a - *c;
    cb = *c - *b;
    if (IsMode_52C620(3) || IsMode_52C620(4)) {
        ab.y = 0.0f;
        ac.y = 0.0f;
    }
    float lab = ab.Magnitude();
    float lac = ac.Magnitude();
    if (lac < g_61d998)
        return 1;
    float lcb = cb.Magnitude();
    if (lcb > lab) {
        if (lab < lac)
            return 2;
        return 1;
    }
    return 0;
}

// 0x491CA0 — vtable +0x2B8: movement record speed (+0x08) scaled by the unit
// type's slot +0x48 over slot +0x4C; 0 without a record.
class T491CA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11();
    virtual float V48();          // +0x48
    virtual float V4C();          // +0x4C
};
MATCH_FUNC(0x491CA0)
float C_vt61CE24::Speed_491CA0()
{
    if (field_110 == 0)
        return g_61c584;
    return ((T491CA0Unit*)field_08)->V48() * ((float*)field_110)[2] / ((T491CA0Unit*)field_08)->V4C();
}

// Unit type at [this+0x08]: slots +0x40/+0x44 give the min/max speed on a
// terrain id.
class T491CF0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual float MinSpeed(int terrain);   // +0x40
    virtual float MaxSpeed(int terrain);   // +0x44
};

// Pick the move speed toward target: the terrain's minimum with no movement
// record; the maximum in mode 1 (and reset +0x274); otherwise the maximum
// when one turning step along vec_FC (side chosen by the cross product with
// the facing) already lands within speed of the target, else the minimum
// when the record's height is below the terrain height. t is unused.
MATCH_FUNC(0x491CF0)
int C_vt61CE24::UpdateSpeed_491CF0(Vector3* target, float t, int mode)
{
    float lo = ((T491CF0Unit*)field_08)->MinSpeed(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    float hi = ((T491CF0Unit*)field_08)->MaxSpeed(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    if (field_110 == 0) {
        SetSpeed_48F540(lo);
        return 1;
    }
    float h = Get_4919A0(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    Vector3 d;
    d = *target - vec_E4;
    Vector3 dir = d;
    dir.Normalize();
    float ang = vec_F0.Angle(dir);
    float speed = Speed_491CA0();
    if (mode == 1) {
        SetSpeed_48F540(hi);
        SetPathZ_48F490(0);
        return 1;
    }
    if (((TPath492040*)field_110)->pos.z > g_61C584 && fabs(ang) > 0.0000001f) {
        Vector3 c;
        c = dir.Cross(vec_F0);
        Vector3 u = vec_FC;
        if (c.y > g_61C584)
            u = -u;
        u.x *= speed;
        u.y *= speed;
        u.z *= speed;
        const Vector3& e = vec_E4;
        u.x += e.x;
        u.y += e.y;
        u.z += e.z;
        Vector3 r;
        r = *target - u;
        if (r.Magnitude() < speed) {
            SetSpeed_48F540(hi);
            return 1;
        }
    }
    if (((TPath492040*)field_110)->pos.z < h)
        SetSpeed_48F540(lo);
    return 1;
}

// Position after t along the movement record, clamped to the terrain height
// at the current tile, then advanced along dir.
MATCH_FUNC(0x492040)
Vector3 C_vt61CE24::Project_492040(Vector3* dir, float t)
{
    if (field_110 == 0)
        return vec_E4;
    Vector3 p;
    p = ((TPath492040*)field_110)->pos + t * ((TPath492040*)field_110)->vel;
    float h = Get_4919A0(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    if (p.z > h || p.z <= 0.0f)
        p.z = h;
    Vector3 r;
    r = vec_E4 + (p.z * t) * *dir;
    return r;
}

MATCH_FUNC(0x4921B0)
int C_vt61CE24::UseCC_4921B0()
{
    int* p = ((S492100Sub*)field_08)->field_cc;
    if (p != 0) {
        SetGraphic_48CAE0(p);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4921D0)
int C_vt61CE24::UseC8_4921D0()
{
    int* p = ((S492100Sub*)field_08)->field_c8;
    if (p != 0) {
        SetGraphic_48CAE0(p);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4921F0)
int C_vt61CE24::M_4921F0()
{
    char* q = ((T4921F0*)field_08)->field_18;
    if (q != 0) {
        SetGraphic_48CAE0(q);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x52A440)
void C_vt61CE24::M_52A440(int v)
{
    if (field_18 != 0)
        ((T41A820*)field_18)->Other_41A820(v);
}


class S52ADSub {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vat_1c(int a, int b);
};

class S52ADE0 {
public:
    char pad_00[0x10];
    int field_10;
    char pad_14[0x18 - 0x14];
    S52ADSub* field_18;
    void Call_52ADE0(int v);
};

class S57SetBulk {
public:
    void SetInt_573F50(int v);
};

// 0x538140 — tail-call forwarder to 0x48CB20.
extern void sub_48CB20();

// 0x53CC50 — thiscall forwarder to 0x52AC50.
class T52AC50 {
public:
    void Other_52AC50(int a1);
};
class S53CC50 {
public:
    void M_53CC50(int a1);
};

class Td532eb0 {
public:
    void Other_532eb0();
};
class Sd532DC0 {
public:
    Sd532DC0* D_532DC0(int flags);
};

// sub_5336C0 (VA 0x5336C0) - C_vt627844 slot +0x24 update: class-specific
// resource gain/decay on field_44, the +0x19d sprite overlay toggle, then the
// base update 0x435AD0 and hp regeneration for ids 0x2b4/0x2b6.
// master (prototype) object
class T5336C0Master {
public:
    char pad_00[0x10];
    short field_10;               // +0x10 id
    char pad_12[0x16 - 0x12];
    short field_16;               // +0x16 class
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2a max hp
    char pad_2c[0x1ac - 0x2c];
    int field_1ac;                // +0x1ac
    unsigned char field_1b0;      // +0x1b0
};
class T5336C0World {
public:
    char pad_00[0x18];
    short field_18;               // +0x18
    char pad_1a[0x44 - 0x1a];
    int* field_44;                // +0x44
    char pad_48[0xa8 - 0x48];
    float field_a8;               // +0xa8
};
class T5336C0Attr {
public:
    char pad_00[0x8c];
    float field_8c;               // +0x8c
    char pad_90[0xa8 - 0x90];
    float field_a8;               // +0xa8
    char pad_ac[0x104 - 0xac];
    float field_104;              // +0x104
    char pad_108[0x14c - 0x108];
    float field_14c;              // +0x14c
    char pad_150[0x180 - 0x150];
    float field_180;              // +0x180
};
class T5336C0Player {
public:
    char pad_00[0x8c];
    T5336C0World* field_8c;       // +0x8c
    char pad_90[0xa8 - 0x90];
    T5336C0Attr* field_a8;        // +0xa8
};
class T5336C0Sprites {
public:
    void M_41A760(int id, int a, int b, int c, short d);
    void Other_41A820(int id);
    void Set_41AC00(int id, unsigned char v);
};
class T5336C0Check4175B0 { public: int Check_4175B0(); };
class T5336C0Check4060A0 { public: bool Check_4060A0(); };

class C_vt627844;
class T5336C0Vt {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288(); virtual void v28c(); virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c();
    virtual void v2a0(); virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8(); virtual void v2cc();
    virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc(); virtual void v2e0(); virtual void v2e4();
    virtual void v2e8(); virtual void v2ec(); virtual void v2f0(); virtual void v2f4(); virtual void v2f8(); virtual void v2fc();
    virtual void v300(); virtual void v304(); virtual void v308(); virtual void v30c(); virtual void v310(); virtual void v314();
    virtual void v318(); virtual void v31c(); virtual void v320(); virtual void v324(); virtual void v328(); virtual void v32c();
    virtual void V330(float x, float y, float z, C_vt627844* o, int a, int b);  // +0x330
};

class C5336C0Base {
public:
    unsigned char M_435AD0();
};

class C_vt627844 : public C5336C0Base {
public:
    void* vtbl;
    int field_04;
    T5336C0Master* field_08;      // +0x08
    T5336C0Player* field_0c;      // +0x0c
    char pad_10[0x18 - 0x10];
    T5336C0Sprites* field_18;     // +0x18
    char pad_1c[0x30 - 0x1c];
    float field_30;               // +0x30 hp
    char pad_34;
    unsigned char field_35;       // +0x35
    char pad_36[0x38 - 0x36];
    float field_38;               // +0x38
    float field_3c;               // +0x3c
    float field_40;               // +0x40
    float field_44;               // +0x44
    unsigned char field_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short field_4c;               // +0x4c
    char pad_4e[0x6c - 0x4e];
    T5336C0Check4175B0* field_6c; // +0x6c
    char pad_70[0x130 - 0x70];
    T5336C0Check4060A0* field_130; // +0x130
    char pad_134[0x170 - 0x134];
    short field_170[6];           // +0x170
    short field_17c;              // +0x17c
    char pad_17e[0x19d - 0x17e];
    char field_19d;               // +0x19d
    char pad_19e[0x1a8 - 0x19e];
    float field_1a8;              // +0x1a8

    unsigned char Update_5336C0();
};

class Td55cd10 {
public:
    void Other_55cd10();
};
class Sd55B500 {
public:
    Sd55B500* D_55B500(int flags);
};

class Td56e4f0 {
public:
    void Other_56e4f0();
};
class Sd56E010 {
public:
    Sd56E010* D_56E010(int flags);
};

class Td573360 {
public:
    void Other_573360();
};
class Sd571B50 {
public:
    Sd571B50* D_571B50(int flags);
};

MATCH_FUNC(0x52ADE0)
void S52ADE0::Call_52ADE0(int v)
{
    if (field_10 != 0 && field_18 != 0)
        field_18->Vat_1c(field_10, v);
}


// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.
class T52AE00 {
public:
    virtual void Vt_0();
    virtual short Vat_4(int v);
};
class S52AE00 {
public:
    char pad_00[0x10];
    int field_10;
    char pad_14[0x18 - 0x14];
    T52AE00* field_18;
    short M_52AE00();
};

MATCH_FUNC(0x52AE00)
short S52AE00::M_52AE00()
{
    if (field_10 != 0 && field_18 != 0)
        return field_18->Vat_4(field_10);
    return 0;
}
MATCH_FUNC(0x532DC0)
Sd532DC0* Sd532DC0::D_532DC0(int flags)
{
    ((Td532eb0*)this)->Other_532eb0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5336C0)
unsigned char C_vt627844::Update_5336C0()
{
    T5336C0Master* m = field_08;
    if (m->field_16 == 0x12 && field_48 == 2) {
        field_44 += field_0c->field_8c->field_a8 * field_0c->field_a8->field_8c;
        if (!(field_44 < 100.0f))
            field_44 = 100.0f;
        field_4c = 0x22;
    }
    if (m->field_16 == 0x35 && field_48 == 2) {
        field_44 += field_0c->field_a8->field_14c * field_0c->field_8c->field_a8;
        if (!(field_44 < 100.0f))
            field_44 = 100.0f;
        field_4c = 0x22;
    }
    if (m->field_16 == 0x28 && field_44 > 0.0f) {
        field_17c -= field_0c->field_8c->field_18;
        if (field_17c <= 0) {
            field_44 -= 1.0f;
            for (int i = 0; i < 6; i++)
                field_170[i]--;
            field_17c = (short)(field_0c->field_a8->field_104 * 1000.0f);
        }
    }
    if (field_08->field_1b0 == 2 && field_08->field_1ac > -1) {
        if (field_6c && field_6c->Check_4175B0() && !field_130->Check_4060A0()) {
            if (!field_19d) {
                int id = field_0c->field_8c->field_44[field_08->field_1ac];
                field_18->M_41A760(id, 0x3c, 0, 0, field_35);
                field_18->Set_41AC00(id, 2);
                field_19d = 1;
            }
        } else if (field_19d) {
            field_18->Other_41A820(field_0c->field_8c->field_44[field_08->field_1ac]);
            field_19d = 0;
        }
    }
    if (field_30 < 1.0f && field_48 == 2) {
        short id = field_08->field_10;
        if (id == 0x20f || id == 0x210 || id == 0x2c2)
            ((T5336C0Vt*)this)->V330(field_38, field_3c, field_40, this, 0, 0);
    }
    unsigned char r = M_435AD0();
    T5336C0Master* u = field_08;
    if ((u->field_10 == 0x2b4 || u->field_10 == 0x2b6) && field_30 >= 1.0f) {
        T5336C0Player* p = field_0c;
        if (p->field_a8->field_180 > 0.0f && u->field_2a > field_30) {
            field_1a8 += p->field_8c->field_a8;
            while (field_1a8 >= p->field_a8->field_180) {
                field_1a8 -= p->field_a8->field_180;
                field_30 += 1.0f;
                if (field_30 >= u->field_2a) {
                    field_30 = u->field_2a;
                    break;
                }
            }
        }
    }
    return r;
}
MATCH_FUNC(0x538140)
void __cdecl sub_538140()
{
    sub_48CB20();
}
MATCH_FUNC(0x53CC50)
void S53CC50::M_53CC50(int a1)
{
    ((T52AC50*)this)->Other_52AC50(a1);
}
MATCH_FUNC(0x55B500)
Sd55B500* Sd55B500::D_55B500(int flags)
{
    ((Td55cd10*)this)->Other_55cd10();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x56E010)
Sd56E010* Sd56E010::D_56E010(int flags)
{
    ((Td56e4f0*)this)->Other_56e4f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x571B50)
Sd571B50* Sd571B50::D_571B50(int flags)
{
    ((Td573360*)this)->Other_573360();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x573F50)
void S57SetBulk::SetInt_573F50(int v)
{
    *(int*)((char*)this + 0xf4) = v;
}

MATCH_FUNC(0x52AE20)
bool C_vt61CE24::Less_52AE20()
{
    if (Value() < ((S52AE20B*)field_08)->field_30)
        return true;
    return false;
}

MATCH_FUNC(0x52B330)
void C_vt61CE24::Set_52B330(unsigned short a, int b)
{
    field_4C = a;
    field_44 = b;
}

MATCH_FUNC(0x52BC80)
char C_vt61CE24::Get_52BC80()
{
    return field_76;
}

MATCH_FUNC(0x52BC90)
void C_vt61CE24::SetByte_52BC90(unsigned char v)
{
    field_76 = v;
}

MATCH_FUNC(0x52C6A0)
int C_vt61CE24::Get_52C6A0()
{
    int* result = (int*)this->field_24;
    if (!result)
        return (int)result;
    return *(int*)((char*)result + 4);
}

MATCH_FUNC(0x52AF30)
void C_vt61CE24::M_52AF30()
{
    T52AF30Sub* sub = field_20;
    if (sub)
        sub->Vat_EC(this);
}

MATCH_FUNC(0x48D470)
void C_vt61CE24::M_48D470(void* p)
{
    *(void**)((char*)this + 0xb8) = p;
    SyncFacing_48CE80();
}
