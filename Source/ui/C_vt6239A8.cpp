// C_vt6239A8 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern int g_73fe44;                                       // RmsParser log handle
extern void __cdecl sub_4378C0_2(int, const char*);         // empty debug log

// Object read by 4C82B0: the +0x68 category/reference dword.
struct S4C82Arg {
    char pad_00[0x68];
    int field_68;                // +0x68
};
class C_vt6239A8 {
public:
    char Init_4C5540(char* s, int v);   // member-shaped, ctor helper below
    char M_4C82B0(S4C82Arg* a1);
};

// 0x4C5540 — vtable-0x6239A8 constructor. Shadow base carries the 0x38-byte
// grid prefix and an out-of-line non-virtual dtor (EH frame). Base ctor runs
// with (0,0,0); then the 0x6239A8 vptr, +0x13C = arg2, the +0x38 buffer gets
// the arg1 string (byte 0 first when arg1 is null), and the large zero tail.
class B6239A8 {
public:
    void* vtbl_00;               // +0x00
    char pad_04[0x38 - 4];
    B6239A8(int a1, int a2, char a3);
    ~B6239A8();
};
class C_vt6239A8_4C5540 : public B6239A8 {
public:
    char buf_38[0x104];          // +0x38..+0x13C string buffer
    int field_13c;               // +0x13C
    int pad_140;
    int field_144;               // +0x144
    int field_148;               // +0x148
    int field_14c;               // +0x14C
    int field_150;               // +0x150
    int field_154;               // +0x154
    int field_158;               // +0x158
    char pad_15c[0x2884c - 0x15c];
    unsigned char b_2884c;       // +0x2884C
    unsigned char b_2884d;       // +0x2884D
    unsigned char b_2884e;       // +0x2884E
    unsigned char b_2884f;       // +0x2884F
    unsigned char b_28850;       // +0x28850
    int field_28854;             // +0x28854
    int field_28858;             // +0x28858
    int field_2885c;             // +0x2885C
    int field_28860;             // +0x28860
    int field_28864;             // +0x28864
    int field_28868;             // +0x28868
    char pad_2886c[0x289f8 - 0x2886c];
    int field_289f8;             // +0x289F8
    char pad_289fc[0x2ef8c - 0x289fc];
    int field_2ef8c;             // +0x2EF8C
    unsigned char b_2ef90;       // +0x2EF90
    C_vt6239A8_4C5540(char* s, int v);
};

// 0x4C5640 — class destructor (vtable 0x6239A8): release the RMS command tree
// rooted at +0x28854 through the member-shaped recursive free 4C78B0 (takes
// the field's address), then the automatic base dtor 4BF2A0. Helper name
// carries the address suffix; the shadow base gives the vptr store + EH frame.
class SdBase5640 {
public:
    virtual void Vt_00();
    ~SdBase5640();
    char pad_04[0x28854 - 4];
};
struct RmsCmd9A8;
class C_vt6239A8_4C5640 : public SdBase5640 {
public:
    RmsCmd9A8* root_28854;        // +0x28854
    ~C_vt6239A8_4C5640();
    void sub_4C78B0(RmsCmd9A8** pp);
};
class Sd4C5620 {
public:
    Sd4C5620* D_4C5620(int flags);
};

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4C5540)
C_vt6239A8_4C5540::C_vt6239A8_4C5540(char* s, int v)
    : B6239A8(0, 0, 0)
{
    vtbl_00 = (void*)0x6239a8;
    field_13c = v;
    buf_38[0] = 0;
    if (s != 0)
        strcpy(buf_38, s);
    field_144 = 0;
    field_2885c = -1;
    field_2ef8c = -1;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    b_2884c = 0;
    b_2884d = 0;
    b_2884e = 0;
    b_2884f = 0;
    b_28850 = 0;
    field_28854 = 0;
    field_28858 = 0;
    field_28860 = 0;
    field_28864 = 0;
    field_289f8 = 0;
    field_28868 = 2;
    b_2ef90 = 0;
}
#pragma function(strcpy)

MATCH_FUNC(0x4C5620)
Sd4C5620* Sd4C5620::D_4C5620(int flags)
{
    ((C_vt6239A8_4C5640*)this)->~C_vt6239A8_4C5640();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4C5640)
C_vt6239A8_4C5640::~C_vt6239A8_4C5640()
{
    if (root_28854 != 0)
        sub_4C78B0(&root_28854);
}

// 0x4C82B0 — accept only a +0x68 value in 0xC..0x10, else report through the
// empty 0x4378C0 logger; always returns 1.
MATCH_FUNC(0x4C82B0)
char C_vt6239A8::M_4C82B0(S4C82Arg* a1)
{
    int v = a1->field_68;
    if (v < 0xc || v > 0x10)
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
    return 1;
}
