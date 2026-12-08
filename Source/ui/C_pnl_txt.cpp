#include "C_pnl_txt.hpp"



extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4ba100 {
public:
    void Other_4ba100();
};
class Sd4BA0E0 {
public:
    Sd4BA0E0* D_4BA0E0(int flags);
};
MATCH_FUNC(0x4BA0E0)
Sd4BA0E0* Sd4BA0E0::D_4BA0E0(int flags)
{
    ((Td4ba100*)this)->Other_4ba100();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4BA100 — pnl_txt destructor: reinstall the 0x623318 vtable, tear down the
// +0xF8 node chain (0x4BD5F0), delete the +0x15C background shape, release the
// +0x194 GDI object (DeleteObject), then the panel-base destructor 0x4A03B0.
// As in 0x4A2C00, the vtable store must be compiler-emitted ahead of the EH
// state store, so under VC6 a local vptr-carrying base (dtor = 0x4A03B0) is used.
extern int (__stdcall *g_61C098)(void* a1);
class T4BD5F0Owner {
public:
    void M_4BD5F0();
};
#ifndef MATCHED_NATIVE
class B4BA100 {
public:
    virtual void vslot_00(int a1);
    ~B4BA100();                    // 0x4A03B0
};
class C_pnl_txt_4BA100 : public B4BA100 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_txt_4BA100();
    char pad_04[0x15c - 4];
    T51E7F0Entry* field_15c;       // +0x15C
    char pad_160[0x194 - 0x160];
    void* field_194;               // +0x194
};
#else
class C_pnl_txt_4BA100 {
public:
    ~C_pnl_txt_4BA100();
    char pad_00[0x15c];
    int field_15c;                 // +0x15C (guest pointer)
    char pad_160[0x194 - 0x160];
    int field_194;                 // +0x194 (guest handle)
};
#endif
MATCH_FUNC(0x4BA100)
C_pnl_txt_4BA100::~C_pnl_txt_4BA100()
{
#ifdef MATCHED_NATIVE
    *(int*)((char*)this + 0) = 0x623318;
#endif
    ((T4BD5F0Owner*)this)->M_4BD5F0();
    if (field_15c != 0)
    {
        delete (T51E7F0Entry*)(long)field_15c;
        field_15c = 0;
    }
    if (field_194 != 0)
    {
        g_61C098((void*)(long)field_194);
        field_194 = 0;
    }
}

// 0x4BB990 — copy four dwords into +0x108, store the +0x118/+0x11C pair,
// then drive 0x4BBD30 and vtable slot 0x20 with the constant one.
class S4BB990 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Dispatch_20(int a1);
    char pad_04[0x108 - 0x04];
    int field_108[4];             // +0x108..+0x118
    int field_118;                // +0x118
    int field_11c;                // +0x11C
    void M_4BBD30(int a1);
    void M_4BB930(int index);
    void M_4BB990(int* a1, int a2, int a3);
};

// 0x4BB930 — look up the 12-byte app colour record a1 (10 when negative;
// 0x41F6A0) and apply its first word to all four +0x108 colours and the
// other two as the +0x118/+0x11C pair (0x4BB990); zeros when absent.
struct T4BB930Rec {
    int c0, c1, c2;
};
#ifndef MATCHED_NATIVE   // g_6645c4 is declared guest-only in this TU
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
MATCH_FUNC(0x4BB930)
void S4BB990::M_4BB930(int index)
{
    int v[4];
    T4BB930Rec* r;
    if (index >= 0)
        r = (T4BB930Rec*)g_6645c4->Entry_41F6A0(index);
    else
        r = (T4BB930Rec*)g_6645c4->Entry_41F6A0(10);
    int a = 0, b = 0, c = 0;
    if (r)
    {
        a = r->c0;
        b = r->c1;
        c = r->c2;
    }
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    M_4BB990(v, b, c);
}
#endif

MATCH_FUNC(0x4BB990)
void S4BB990::M_4BB990(int* a1, int a2, int a3)
{
    int i;
    for (i = 0; i < 4; i++)
        field_108[i] = a1[i];
    field_118 = a2;
    field_11c = a3;
    M_4BBD30(1);
    Dispatch_20(1);
}

// 0x4BB9E0 — store two arguments then vtable call with constant one.
struct VT4BB9E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4BB9E0 {
public:
    char pad_00[0x120];
    int field_120;                // +0x120
    int field_124;                // +0x124
    void M_4BB9E0(int a1, int a2);
};
MATCH_FUNC(0x4BB9E0)
void S4BB9E0::M_4BB9E0(int a1, int a2)
{
    this->field_120 = a1;
    this->field_124 = a2;
    ((VT4BB9E0*)*(void**)this)->slot_20(1);
}

// Family at 0x4BBA00: two setters that store adjacent fields +0x128/+0x12c and
// then call virtual slot 0x20 with 1.
class S4BBA00 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);

    char pad_04[0x128 - 0x04];
    int field_128;
    int field_12c;
    int field_130;
    int field_134;
    int field_138;
    int field_13c;
    char pad_140[0x164 - 0x140];
    int field_164;
    unsigned char field_168;

    void M_4BBA00(int v);
    void M_4BBA20(int v);
    void M_4BBA40(int v);
    void M_4BBA60(int v);
    void M_4BBAC0(int a, unsigned char b);
    void M_4BBA80(int a1, int a2);
};

MATCH_FUNC(0x4BBA00)
void S4BBA00::M_4BBA00(int v)
{
    field_128 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA20)
void S4BBA00::M_4BBA20(int v)
{
    field_12c = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA40)
void S4BBA00::M_4BBA40(int v)
{
    field_130 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA60)
void S4BBA00::M_4BBA60(int v)
{
    field_134 = v;
    Vat_20(1);
}

// 0x4BBA80 — store two arguments then vtable call with constant one.
struct VT4BBA80 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
MATCH_FUNC(0x4BBA80)
void S4BBA00::M_4BBA80(int a1, int a2)
{
    field_138 = a1;
    field_13c = a2;
    ((VT4BBA80*)*(void**)this)->slot_20(1);
}

// 0x4BBAA0 — store two arguments then vtable call with constant one.
struct VT4BBAA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4BBAA0 {
public:
    char pad_00[0x140];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void M_4BBAA0(int a1, int a2);
};
MATCH_FUNC(0x4BBAA0)
void S4BBAA0::M_4BBAA0(int a1, int a2)
{
    this->field_140 = a1;
    this->field_144 = a2;
    ((VT4BBAA0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4BBAC0)
void S4BBA00::M_4BBAC0(int a, unsigned char b)
{
    field_164 = a;
    field_168 = b;
}

// 0x4BC170 — the rows-only draw (called directly from 0x457760): like
// 0x4BC260 without the +0x6C gate, background and 0x4BC560 passes; DC marker
// 0x653860.
MATCH_FUNC(0x4BC170)
void C_pnl_txt::DrawRows_4BC170()
{
    int i = 0;
    field_38 = 0;
    if (field_20 == 0)
        return;
    if (field_70 == 0)
        return;
    slot_10(i);
    int dc = field_20->GetDC_45FE50(0x653860);
    if (dc != 0)
    {
        cv_61c06c(dc, field_8c);
        int saved = cv_61C038((void*)dc, field_108);
        cv_61C074(dc, 1);
        short bx = field_100;
        while (bx <= field_102)
        {
            if ((field_74 != 0 && field_78 != 0) || field_68 != 0)
                slot_69(dc, i, bx, 1);
            else
                slot_69(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        field_20->ReleaseDC_45FEA0(0x653860);
    }
    slot_11();
}

// 0x4BC260 — slot 12 (pnl_txt::draw). Zero the +0x38 result; return when the
// +0x20 surface, +0x70 or +0x6C gates are clear. Otherwise run slot 10 and the
// +0x4BC360 background, take the surface DC (0x653874 marker), and when the DC
// is valid bind it (+0x8C), save the +0x108 mapping, then iterate the
// +0x100..+0x102 index range: when (+0x74 and +0x78) or +0x68 is set, dispatch
// slot 69 (4BC750) with the DC, row counter and 1, otherwise with 0. Restore the
// DC mapping, unbind, release the DC, then run +0x4BC560 and slot 11.
MATCH_FUNC(0x4BC260)
void C_pnl_txt::draw_4BC260()
{
    int i = 0;
    field_38 = 0;
    if (field_20 == 0)
        return;
    if (field_70 == 0)
        return;
    if (field_6c == 0)
        return;
    slot_10(i);
    M_4BC360();
    int dc = field_20->GetDC_45FE50(0x653874);
    if (dc != 0)
    {
        cv_61c06c(dc, field_8c);
        int saved = cv_61C038((void*)dc, field_108);
        cv_61C074(dc, 1);
        short bx = field_100;
        while (bx <= field_102)
        {
            if ((field_74 != 0 && field_78 != 0) || field_68 != 0)
                slot_69(dc, i, bx, 1);
            else
                slot_69(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        field_20->ReleaseDC_45FEA0(0x653874);
    }
    M_4BC560();
    slot_11();
}

// 0x4BC360 — draw the panel background. With a +0x15C shape: save the draw
// area clip rect, clip to the panel, tile the shape (+0x160/+0x162 tile size)
// across it, restore the clip. Mode +0x164 == 1 fills with +0x168; modes 2/3
// draw nothing; otherwise the parent draws it (bevel types 2..7 via +0x3C, else
// +0x34 when parent +0x84 is clear).
MATCH_FUNC(0x4BC360)
void C_pnl_txt::M_4BC360()
{
    if (field_15c != 0)
    {
        int c0 = field_20->clip_28;
        int c1 = field_20->clip_2c;
        int c2 = field_20->clip_30;
        int c3 = field_20->clip_34;
        field_20->SetClipBounds_460740(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1);
        if (field_20->Lock_45FD90(0x6538a0, 1))
        {
            short cols;
            short rows;
            if (field_160 >= field_14)
                cols = 1;
            else
            {
                cols = field_14 / field_160;
                if (cols * field_160 < field_14)
                    cols++;
            }
            if (field_162 >= field_18)
                rows = 1;
            else
            {
                rows = field_18 / field_162;
                if (rows * field_162 < field_18)
                    rows++;
            }
            for (short r = 0; r < rows; r++)
                for (short c = 0; c < cols; c++)
                    field_15c->Draw_51EFF0(field_20, field_0c + field_160 * c, field_10 + field_162 * r, 0, 0);
            field_20->Unlock_45FE10(0x6538a0);
        }
        field_20->clip_28 = c0;
        field_20->clip_2c = c1;
        field_20->clip_30 = c2;
        field_20->clip_34 = c3;
    }
    else if (field_164 == 1)
    {
        if (field_20->Lock_45FD90(0x653884, 1))
        {
            field_20->FillRect_461490(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_168);
            field_20->Unlock_45FE10(0x653884);
        }
    }
    else if (field_164 != 2 && field_164 != 3)
    {
        C_vt621F6C* p = field_40;
        if (p != 0)
        {
            if (field_188 >= 2 && field_188 <= 7)
                p->DrawBackground_3C(field_24);
            else if (p->field_84 == 0)
                p->DrawBackground_34(field_24);
        }
    }
}

// 0x4BC560 — draw the panel border. Bevel type +0x188 (0 = none) picks the
// draw-area primitive: 1 frame (+0x170), 2/5 two-colour, 3/6 four-colour and
// 4/7 six-colour bevels from +0x18C..+0x191 (raised = reversed colour order).
// Unlock runs even when Lock fails.
MATCH_FUNC(0x4BC560)
void C_pnl_txt::M_4BC560()
{
    if (field_188 == 0)
        return;
    if (field_20->Lock_45FD90(0x6538bc, 1))
    {
        switch (field_188)
        {
        case 1:
            field_20->FrameRect_461130(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_170);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 2:
            field_20->Bevel2_461590(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_191, field_18c);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 3:
            field_20->Bevel3_461640(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_191, field_190, field_18d, field_18c);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 4:
            field_20->Bevel6_461760(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_191, field_190, field_18f, field_18e, field_18d, field_18c);
            break;
        case 5:
            field_20->Bevel2_461590(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_18c, field_191);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 6:
            field_20->Bevel3_461640(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_18c, field_18d, field_190, field_191);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 7:
            field_20->Bevel6_461760(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_18c, field_18d, field_18e, field_18f, field_190, field_191);
            break;
        }
    }
    field_20->Unlock_45FE10(0x6538bc);
}
