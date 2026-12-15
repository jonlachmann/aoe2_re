#include "C_pnl_pic.hpp"

extern int (__cdecl *g_61C3C8)();

// 0x4A1160 — advance the +0xF0 state machine when the +0x6C subobject and
// one-shot state are present, dispatching by the +0xF1 mode, then scan the
// +0x5C chain for the first object whose slot +0x4C reports success.
MATCH_FUNC(0x4A1160)
int C_vt621F6C::M_4A1160()
{
    if (field_6c != 0 && field_f0 == 1)
    {
        int t = g_61C3C8();
        if ((t - field_d8) >= field_c0)
        {
            field_f0 = 2;
            if (field_f1 == 1)
                slot_38(field_c8, field_cc, field_d0, field_d4);
            else
                slot_43(field_c8, field_cc, field_d0, field_d4);
        }
    }
    for (T4A2280Node* n = field_5c; n; n = n->field_4)
    {
        int r = n->field_0->slot_19();
        if (r != 0)
            return r;
    }
    return 0;
}

// 0x4B8510 — tick a picture panel: when the +0x21C gate is set and the elapsed
// time since +0x22C reaches the +0x228 threshold, advance the +0x218 phase
// counter (wrapping at +0x224), drive slot +0x20 with one and stamp the clock
// into +0x22C; then forward the same-object 0x4A1160 update.
MATCH_FUNC(0x4B8510)
void C_pnl_pic::M_4B8510()
{
    if (field_21c != 0)
    {
        int t = g_61C3C8();
        unsigned int diff = (unsigned int)(t - field_22c);
        if (diff >= (unsigned int)field_228)
        {
            int phase = field_218;
            if (phase == field_224)
                field_218 = 0;
            else
                field_218 = phase + 1;
            slot_08(1);
            field_22c = t;
        }
    }
    M_4A1160();
}

// 0x4B88B0 — configure the display geometry: the +0x1B8 mode, the +0x120/
// +0x124 slot pair, the +0xF8/+0xFC range pair, then dispatch the seven
// plus-zero arguments to the +0x00 base initialiser 0x4A0460.
MATCH_FUNC(0x4B88B0)
int C_pnl_pic::M_4B88B0(int a1, int a2, int a3, int a4, int a5, int a6,
                        int a7, int a8, int a9, int a10, int a11, int a12,
                        int a13, int a14, int a15)
{
    field_1b8 = a15;
    field_120 = a11;
    field_124 = a12;
    field_f8 = a13;
    field_fc = a14;
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    return 1;
}

// 0x4B8A80 — recompute the display geometry slots from the current +0x1B8 mode
// (1 uses +0x138/+0x18/+0x170/+0x178, otherwise +0x128/+0x14/+0x174/+0x17C).
MATCH_FUNC(0x4B8A80)
void C_pnl_pic::M_4B8A80()
{
    if (field_1b8 == 1)
    {
        field_188 = field_138;
        field_190 = field_18 + field_138 - 5;
        field_198 = field_170 + 1;
        field_1a0 = field_138 - 1;
        field_1a8 = field_190 + 1;
        field_1b0 = field_178 - 1;
        return;
    }
    field_18c = field_128;
    field_194 = field_14 + field_128 - 5;
    field_19c = field_174 + 1;
    field_1a4 = field_128 - 1;
    field_1ac = field_194 + 1;
    field_1b4 = field_17c - 1;
}

// 0x4B81C0 — (re)load the picture named at +0xF8 with resource id +0x1FC.
// Release the old objects (4B83D0); a ".slp" name loads "%s", any other
// "%s.shp", as a 0x1C shape (51E7F0); with no name the id alone is tried.
// A valid shape (+0x14) sets +0x208/+0x20C. Otherwise the shape is deleted and
// "%s.bmp" is loaded as a 0x24 bitmap (4A9AE0) into +0x210: valid (+0x00)
// sets +0x208 and clears +0x20C, else it is deleted. Returns 1 on success.
extern char* __cdecl sub_5FCC80(char* s, char* sub);
class T4B81C0Bitmap {
public:
    int field_00;
    char pad_04[0x24 - 0x04];
    T4B81C0Bitmap(char* name, int a2, int a3, int a4, int a5);
    ~T4B81C0Bitmap();
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

// 0x244-byte picture/value control built by C_vt622060::M_4A5920/M_4A5A60
// (ctor 0x4B7F20; the C_pnl_pic layout). Named after the caller's view in
// ui/C_TRIBE_Screen_Options.cpp so those calls bind to these bodies.
class T4A5920Shape {
public:
    char Size_51EB40(int frame, int* w, int* h);   // 0x51EB40 frame size
};
class T4A5920Ctl {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void SetPos_0C(int x, int y, int w, int h);   // +0x0C
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual int Redraw_20(int v);                          // +0x20
    char pad_04[0x0c - 0x04];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    char pad_14[0x1fc - 0x14];
    int field_1fc;                // +0x1FC resource id
    int field_200;                // +0x200
    int field_204;                // +0x204
    int field_208;                // +0x208
    int field_20c;                // +0x20C shape valid
    void* field_210;              // +0x210
    T4A5920Shape* field_214;      // +0x214 shape
    int field_218;                // +0x218 current frame
    int field_21c;                // +0x21C animate gate
    int field_220;                // +0x220 first frame
    int field_224;                // +0x224 last frame
    int field_228;                // +0x228 frame interval
    int field_22c;                // +0x22C last tick
    char pad_230[0x23c - 0x230];
    unsigned char field_23c;      // +0x23C
    unsigned char field_23d;      // +0x23D
    void M_4B83D0();              // release (C_pnl_pic)
    void M_4B8160(int a1, int a2);
    void M_4B81A0(int a1, int a2);
    void M_4B8440(int a1);
    void M_4B84A0(int a1, int a2, int a3);
};
extern int (__cdecl *g_61C3C8)();

// 0x4B8160 — release the old picture and adopt the external shape a1 with
// resource id a2 (owned-gate +0x208 clear), then redraw.
MATCH_FUNC(0x4B8160)
void T4A5920Ctl::M_4B8160(int a1, int a2)
{
    M_4B83D0();
    field_20c = 1;
    field_214 = (T4A5920Shape*)a1;
    field_1fc = a2;
    field_208 = 0;
    Redraw_20(1);
}

// 0x4B81A0 — store the two +0x23C/+0x23D bytes, then redraw.
MATCH_FUNC(0x4B81A0)
void T4A5920Ctl::M_4B81A0(int a1, int a2)
{
    field_23c = (unsigned char)a1;
    field_23d = (unsigned char)a2;
    Redraw_20(1);
}

MATCH_FUNC(0x4B81C0)
int C_pnl_pic::M_4B81C0()
{
    char buf[80];
    M_4B83D0();
    if (field_1fc != -1 && *(char*)&field_f8 != 0)
    {
        if (sub_5FCC80((char*)&field_f8, ".slp") != 0)
        {
            sub_5FCE14(buf, "%s", (char*)&field_f8);
            field_214 = new T51E7F0Entry(buf, field_1fc);
        }
        else
        {
            sub_5FCE14(buf, "%s.shp", (char*)&field_f8);
            field_214 = new T51E7F0Entry(buf, field_1fc);
        }
    }
    if (field_214 == 0 && field_1fc != -1)
        field_214 = new T51E7F0Entry("", field_1fc);
    if (field_214 == 0)
        return 0;
    if (field_214->valid_14 != 0)
    {
        field_20c = 1;
        field_208 = 1;
        return 1;
    }
    delete field_214;
    field_214 = 0;
    sub_5FCE14(buf, "%s.bmp", (char*)&field_f8);
    T4B81C0Bitmap* bmp = new T4B81C0Bitmap(buf, -1, 0, 0, 0);
    field_210 = bmp;
    if (bmp == 0)
        return 0;
    if (bmp->field_00 != 0)
    {
        field_20c = 0;
        field_208 = 1;
        return 1;
    }
    delete bmp;
    field_210 = 0;
    return 0;
}

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
class T4B83D0Obj210 {
public:
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    short field_1c;
    short field_1e;
    int field_20;
    T4B83D0Obj210* Init_4A9AE0(int a1, int a2, int a3, int a4, int a5);
    T4B83D0Obj210* Init_4A9B30(int a1, int a2);
    void M_4A9D80(int a1, int a2, int a3, int a4, int a5);
    void M_4A9CA0();
    void Save_4A9D00(int fd);
    void Draw_4A9F30(class TDrawArea* dst, int x, int y, int a4, int a5);
};
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void* __cdecl sub_5F8F80(unsigned int size);
extern int __cdecl sub_4BE980(int a1, void* dst, int n);
extern void __cdecl sub_446090(void* a1, void* a2, void* a3);
class S4A9F20 {
public:
    char pad_00[20];
    int field_14;
    int Round_4A9F20();
};
extern int __cdecl sub_5FCB40(void* dst, void* src, int n);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern void __cdecl FreeGlobal_446E70(void* p);
extern void* __cdecl sub_4464E0(void* p);
extern void __cdecl sub_446840(void* a1, int a2, int a3, int a4);
extern int __cdecl sub_4BE550(unsigned name, int a, char* out, int* v);
extern void __cdecl sub_5FCD00(int a);
extern void __cdecl sub_5FCC68(char* s);

// 0x4A9AE0 — initialise the 0x24 bitmap object: zero +0x00..+0x18, word +0x1c = 1,
// then run the 0x4A9D80 setup with the five arguments; returns this.
MATCH_FUNC(0x4A9AE0)
T4B83D0Obj210* T4B83D0Obj210::Init_4A9AE0(int a1, int a2, int a3, int a4, int a5)
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 1;
    M_4A9D80(a1, a2, a3, a4, a5);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x4A9B30 — load the bitmap header fields from a1 through 0x4BE980, force +0x10
// to 2 when nonzero, allocate the +0x00..+0x08 buffer for positive +0x14/+0x18
// sizes, then register the +0x0c 0x18 record through 0x446090 when a2 and +0 exist.
MATCH_FUNC(0x4A9B30)
T4B83D0Obj210* T4B83D0Obj210::Init_4A9B30(int a1, int a2)
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 1;
    sub_4BE980(a1, &field_10, 4);
    sub_4BE980(a1, &field_14, 4);
    sub_4BE980(a1, &field_18, 4);
    sub_4BE980(a1, &field_1c, 2);
    if (field_10 != 0)
        field_10 = 2;
    if (field_14 > 0 && field_18 > 0)
    {
        field_00 = (int)sub_5F8FF0(
            ((S4A9F20*)this)->Round_4A9F20() * field_18 + 0x428, 1);
        int sz = ((S4A9F20*)this)->Round_4A9F20() * field_18 + 0x428;
        sub_4BE980(a1, (void*)field_00, sz);
        field_04 = field_00;
        field_08 = field_00 + 0x428;
    }
    else
    {
        field_00 = 0;
        field_04 = 0;
        field_08 = 0;
    }
    field_0c = 0;
    if (a2 != 0 && field_00 != 0)
    {
        field_0c = (int)sub_5F8F80(0x18);
        if (field_0c != 0)
        {
            char* b = (char*)field_00;
            if (*(int*)(b + 0x10) == 3)
                sub_446090(b, (void*)field_0c, (char*)(*(int*)b + (int)b + 0xc));
            else
                sub_446090(b, (void*)field_0c,
                    (char*)(*(int*)b + *(int*)(b + 0x20) * 4 + (int)b));
        }
        else
        {
            FreeGlobal_446E70((void*)field_00);
            field_00 = 0;
            field_04 = 0;
            field_10 = 0;
            field_14 = 0;
            field_18 = 0;
            field_1c = 1;
        }
    }
    return this;
}
#endif

// 0x4A9CA0 — destroy the 0x24 bitmap object: if +0x10 (mode) is nonzero, free
// the +0x0c detail structure (its +0x14 bits when the +0 field is set) then the
// detail, then free +0 depending on the mode (2 = plain free, else GlobalAlloc).
MATCH_FUNC(0x4A9CA0)
void T4B83D0Obj210::M_4A9CA0()
{
    if (*(int*)((char*)this + 0x10) == 0)
        return;
    if (*(void**)((char*)this + 0xc)) {
        char* d = (char*)*(void**)((char*)this + 0xc);
        char* bits = *(char**)(d + 0x14);
        if (bits != 0 && *(int*)d != 0)
            sub_5F90B0(bits);
        sub_5F90B0(*(void**)((char*)this + 0xc));
    }
    char* handle = *(char**)((char*)this + 0x00);
    if (handle == 0)
        return;
    if (*(int*)((char*)this + 0x10) == 2)
        sub_5F90B0(handle);
    else
        FreeGlobal_446E70(handle);
}

// 0x4A9D00 — save counterpart of 0x4A9B30: mode, width, height, sign word,
// then the 0x428-byte header/palette and the rows when the size is positive.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x4A9D00)
void T4B83D0Obj210::Save_4A9D00(int fd)
{
    sub_4BEBD0(fd, &field_10, 4);
    sub_4BEBD0(fd, &field_14, 4);
    sub_4BEBD0(fd, &field_18, 4);
    sub_4BEBD0(fd, &field_1c, 2);
    if (field_14 > 0 && field_18 > 0) {
        sub_4BEBD0(fd, (void*)field_04, 0x428);
        sub_4BEBD0(fd, (void*)field_08, ((S4A9F20*)this)->Round_4A9F20() * field_18);
    }
}

#ifndef MATCHED_NATIVE
// 0x4A9D80 — load/build the bitmap object behind +0x00/+0x04/+0x08:
// start +0x0C=0, +0x10=1; when +0x00 is null and a2 (the 'anib' chunk id) is
// not -1, fetch the chunk into the frame buffer through 4BE550, convert the
// stored int through 5FCD00, build the surface from the chunk descriptor at
// buf+4 through 4464E0 and release the tail at buf+8 through 5FCC68; else
// build from a1. Then copy +0x04/+0x08/+0x14/+0x18 and the sign word +0x1C
// from the surface, optional 446840 shape call with a4/a3/a5, and allocate
// the +0x0C 0x18 record registered through 446090 at the mode-3 buffer.
// WIP: only the two 446090 data-arg registers differ — original keeps the mode-3
// address in ecx (lea ecx,[ecx+esi+0xc]) and loads [esi+0x20] into edx before [esi]
// into ecx; ours uses edx for the lea and swaps the else load pair. Cast/local/
// ternary forms and a fresh pointer local were tried; same rotation.
WIP_FUNC(0x4A9D80)
void T4B83D0Obj210::M_4A9D80(int a1, int a2, int a3, int a4, int a5)
{
    char buf[0x104];
    int v;
    field_0c = 0;
    field_10 = 1;
    if (field_00 == 0)
    {
        if (a2 != -1)
        {
            if (sub_4BE550(0x62696e61, a2, buf, &v))
            {
                sub_5FCD00(v);
                field_00 = (int)sub_4464E0(buf);
                sub_5FCC68(buf);
            }
        }
        if (field_00 == 0)
            field_00 = (int)sub_4464E0((void*)a1);
    }
    if (field_00 != 0)
    {
        field_04 = field_00;
        char* b = (char*)field_00;
        field_08 = (*(int*)(b + 0x10) == 3)
            ? *(int*)b + (int)b + 0xc
            : *(int*)b + *(int*)(b + 0x20) * 4 + (int)b;
        field_14 = *(int*)(b + 4);
        int h8 = *(int*)(b + 8);
        field_18 = h8;
        if (h8 < 0)
        {
            field_1c = 1;
            field_18 = -h8;
        }
        else
            field_1c = -1;
        if (a4 != 0)
            sub_446840((void*)field_00, a4, a3, a5);
        if (a3 == 0)
            return;
        field_0c = (int)sub_5F8F80(0x18);
        if (field_0c != 0)
        {
            char* r = (char*)field_00;
            if (*(int*)(r + 0x10) == 3)
                sub_446090(r, (void*)field_0c, (char*)(*(int*)r + (int)r + 0xc));
            else
                sub_446090(r, (void*)field_0c, (char*)(*(int*)(r + 0x20) * 4 + *(int*)r + (int)r));
        }
        else
        {
            FreeGlobal_446E70((void*)field_00);
            field_00 = 0;
            field_04 = 0;
            field_10 = 0;
            field_14 = 0;
            field_18 = 0;
            field_1c = 1;
        }
    }
    else
    {
        field_00 = 0;
        field_04 = 0;
        field_08 = 0;
        field_0c = 0;
        field_10 = 0;
        field_14 = 0;
        field_18 = 0;
        field_1c = 1;
    }
}
#endif

// 0x4A9F30 — blit the whole bitmap to dst at (x, y) through the software
// blitters: 0x445AC0 when the +0x0C detail record exists, else 0x445850.
#include "gfx/TDrawArea.hpp"
extern "C" void sub_445AC0(int* dblk, unsigned char* dbits, int* dclip, int x, int y,
                           int w, int h, int* sblk, unsigned char* sbits, int a10,
                           int sl, int st, int sw, int sh, int a15, int a16, int a17,
                           int a18);
extern "C" void sub_445850(int* dblk, unsigned char* dbits, int* dclip, int x, int y,
                           int w, int h, int* sblk, unsigned char* sbits,
                           int sl, int st, int sw, int sh, int a14, int a15, int a16);
MATCH_FUNC(0x4A9F30)
void T4B83D0Obj210::Draw_4A9F30(TDrawArea* dst, int x, int y, int a4, int a5)
{
    if (field_0c)
        sub_445AC0(dst->field_C, dst->Bits, &dst->ClipLeft, x, y, field_14, field_18,
                   (int*)field_04, (unsigned char*)field_08, field_0c, 0, 0,
                   field_14, field_18, 1, a4, a5, 0);
    else
        sub_445850(dst->field_C, dst->Bits, &dst->ClipLeft, x, y, field_14, field_18,
                   (int*)field_04, (unsigned char*)field_08, 0, 0,
                   field_14, field_18, 1, a4, a5);
}

MATCH_FUNC(0x4B83D0)
void C_pnl_pic::M_4B83D0()
{
    void* p = field_210;
    if (p != 0)
    {
        if (field_208 != 0 && field_210 != 0)
        {
            ((T4B83D0Obj210*)field_210)->M_4A9CA0();
            sub_5F90B0(p);
        }
        field_210 = 0;
    }
    p = field_214;
    if (p != 0)
    {
        if (field_208 != 0 && field_214 != 0)
        {
            field_214->M_51EAE0();
            sub_5F90B0(p);
        }
        field_214 = 0;
    }
    field_208 = 0;
}

// 0x4B8440 — show frame a1; with a valid shape resize the control to the
// frame size (0x51EB40) at its current position (slot +0x0C).
MATCH_FUNC(0x4B8440)
void T4A5920Ctl::M_4B8440(int a1)
{
    int w;
    int h;
    field_218 = a1;
    if (field_200 && field_20c == 1 && field_214)
    {
        field_214->Size_51EB40(a1, &w, &h);
        SetPos_0C(field_0c, field_10, w, h);
    }
}

// 0x4B84A0 — animate frames a1..a2 every a3 ms starting at a1: redraw and
// stamp the clock into +0x22C.
MATCH_FUNC(0x4B84A0)
void T4A5920Ctl::M_4B84A0(int a1, int a2, int a3)
{
    field_220 = a1;
    field_224 = a2;
    field_218 = a1;
    field_21c = 1;
    field_228 = a3;
    Redraw_20(1);
    field_22c = g_61C3C8();
}

// sub_4B84F0 (VA 0x4B84F0) - member: stores the arg at +0x238 then calls the virtual
// slot 0x20 with the constant 1.
class S4B84F0 {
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

    char pad_04[0x238 - 4];
    int field_0x238;

    void M_4B84F0(int v);
};

MATCH_FUNC(0x4B84F0)
void S4B84F0::M_4B84F0(int v)
{
    field_0x238 = v;
    Vat_20(1);
}

// 0x4B8580 — pnl_pic::draw: with a draw area, visible and active, pre-draw
// (slot +0x28), load the picture on demand (0x4B81C0), lock the area, paint
// the background (+0x23C mode 0: the +0x238 shape or the parent's background;
// mode 1: fill with colour +0x23D), then the picture at +0x230/+0x234 by its
// +0x20C kind (0 bitmap, 1 SLP frame +0x218, 2 sprite +0x240); unlock, drop
// an on-demand picture again (0x4B83D0) and post-draw (slot +0x2C).
class T4B8580Sprite {
public:
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, int pal,
                    TField20Obj* area, int a9);
};
MATCH_FUNC(0x4B8580)
void C_pnl_pic::Draw_4B8580()
{
    if (field_20 && field_70 && field_6c)
    {
        slot_10(0);
        if (field_208 && !field_204)
            M_4B81C0();
        if (field_20->Lock_45FD90(0x6537c0, 1))
        {
            if (field_23c == 0)
            {
                if (field_238)
                    ((T51E7F0Entry*)field_238)->Draw_51EFF0(field_20, 0, 0, 0, 0);
                else if (field_40)
                    field_40->DrawBackground_34(field_24);
            }
            else if (field_23c == 1)
            {
                field_20->FillRect_461490(field_0c, field_10, field_0c + field_14 - 1,
                                          field_10 + field_18 - 1, field_23d);
            }
            if (field_20c == 0)
            {
                if (field_210)
                    ((T4B83D0Obj210*)field_210)->Draw_4A9F30((TDrawArea*)field_20,
                        field_0c + field_230, field_10 + field_234, 0, 0);
            }
            else if (field_20c == 1)
            {
                if (field_214)
                    field_214->Draw_51EFF0(field_20, field_0c + field_230,
                                           field_10 + field_234, field_218, 0);
            }
            else if (field_20c == 2)
            {
                if (field_240)
                    ((T4B8580Sprite*)field_240)->Draw_525D20(0, field_218,
                        field_230 + field_0c, field_10 + field_234,
                        field_230 + field_0c, field_10 + field_234, 0, field_20, 0);
            }
            field_20->Unlock_45FE10(0x6537c0);
        }
        if (field_208 && !field_204)
            M_4B83D0();
        slot_11();
    }
}

// 0x4B7F20 — panel-picture reset constructor: run the base 0x4A0270 init and
// clear the +0x200/+0x208..+0x240 block (keeping +0x204 = 1), write the
// 0x622D6C vtable pointer, set the +0xF2 mode byte to 2 and +0x1FC to -1.
MATCH_FUNC(0x4B7F20)
C_pnl_pic* C_pnl_pic::M_4B7F20()
{
    this->Hook_4A0270();
    field_204 = 1;
    field_200 = 0;
    field_208 = 0;
    field_20c = 0;
    field_210 = 0;
    field_214 = 0;
    field_80 = 0;
    ((unsigned char*)this)[0xf8] = 0;
    field_218 = 0;
    field_21c = 0;
    field_220 = 0;
    field_224 = 0;
    field_228 = 0;
    field_22c = 0;
    field_230 = 0;
    field_234 = 0;
    field_238 = 0;
    field_23c = 0;
    field_23d = 0;
    field_240 = 0;
    *(int*)this = 0x622D6C;
    field_f2 = 2;
    field_1fc = -1;
    return this;
}

// 0x4B7FF0 — pnl_pic destructor: reinstall the 0x622D6C vtable, release the
// owned picture objects (0x4B83D0) and let the panel-base destructor 0x4A03B0
// finish. Like 0x4A2C00 the vtable store must be compiler-emitted (before the
// EH state = 0 store), so under VC6 the dtor uses a local vptr-carrying base
// (B4B7FF0, dtor = 0x4A03B0); natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~B4B7FF0();                    // 0x4A03B0
};
class C_pnl_pic_4B7FF0 : public B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_pic_4B7FF0();
};
#else
#include "ui/T4A03B0.hpp"
class C_pnl_pic_4B7FF0 {
public:
    ~C_pnl_pic_4B7FF0();
};
#endif
class Td4b7ff0 {
public:
    void Other_4b7ff0();
};
MATCH_FUNC(0x4B7FD0)
C_pnl_pic* C_pnl_pic::D_4B7FD0(int flags)
{
    ((Td4b7ff0*)this)->Other_4b7ff0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B7FF0)
C_pnl_pic_4B7FF0::~C_pnl_pic_4B7FF0()
{
#ifdef MATCHED_NATIVE
    *(int*)this = 0x622D6C;
#endif
    ((C_pnl_pic*)this)->M_4B83D0();
#ifdef MATCHED_NATIVE
    ((T4A03B0*)this)->Other_4A03B0();
#endif
}

// 0x4B9D80 — setter forwarding 14 arguments to 0x4B88B0: record the +0x1C8/
// +0x1CC pair from the last two arguments, forward the rest with five zeros
// inserted at positions 8, 9, 11, 13 and 15; on success store the +0x100/
// +0x104 pair from the middle arguments and return 1, otherwise return 0.
MATCH_FUNC(0x4B9D80)
int C_pnl_pic::M_4B9D80(int a1, int a2, int a3, int a4, int a5, int a6,
                        int a7, int a8, int a9, int a10, int a11, int a12,
                        int a13, int a14)
{
    field_1c8 = a13;
    field_1cc = a14;
    if (M_4B88B0(a1, a2, a3, a4, a5, a6, a7, 0, 0, a8, 0, a9, 0, a10, 0) == 0)
        return 0;
    field_100 = a11;
    field_104 = a12;
    return 1;
}

// 0x4AF510 — free and rebuild the a2-indexed +0x1A4/+0x1C8 string pair. Release
// both current pointers through 0x5F90B0 and clear them, then when a non-empty
// Source is present split it at the first newline: the +0x1A4 buffer gets the
// prefix (newline-terminated; or the whole string when no newline), and, only
// when a newline exists, the +0x1C8 buffer gets the suffix after it including
// its terminator. Allocation is through 0x5F8FF0 as (len+1, 1), prefix copy
// through 0x5FCB40 and suffix inline-copy via strcpy. Always finish by
// dispatching vtable slot +0x20 with 1 and returning its result.
MATCH_FUNC(0x4AF510)
#pragma intrinsic(strlen)
#pragma intrinsic(strcpy)
int C_pnl_pic::M_4AF510(__int16 a2, char* Source)
{
    if (((int*)this)[a2 + 105])
    {
        sub_5F90B0((void*)((int*)this)[a2 + 105]);
        ((int*)this)[a2 + 105] = 0;
    }
    if (((int*)this)[a2 + 114])
    {
        sub_5F90B0((void*)((int*)this)[a2 + 114]);
        ((int*)this)[a2 + 114] = 0;
    }
    if (Source != 0 && *Source != 0)
    {
        char* v4 = sub_5FEE50(Source, 10);
        char* v5 = v4;
        __int16 v6;
        if (v4 != 0)
            v6 = (__int16)(v4 - Source);
        else
            v6 = (__int16)strlen(Source);
        size_t v7 = v6;
        char* v8 = (char*)sub_5F8FF0(v6 + 1, 1);
        ((int*)this)[a2 + 105] = (int)v8;
        if (v8 != 0)
        {
            sub_5FCB40(v8, Source, (int)v7);
            ((char*)((int*)this)[a2 + 105])[v7] = 0;
            if (v5 != 0)
            {
                char* v9 = v5 + 1;
                char* v10 = (char*)sub_5F8FF0(strlen(v9) + 1, 1);
                ((int*)this)[a2 + 114] = (int)v10;
                if (v10 != 0)
                    strcpy(v10, v9);
            }
        }
    }
    return slot_08(1);
}
#pragma function(strcpy)
#pragma function(strlen)
#pragma function(strlen)

// 0x4AF720 — set state a1's text from string-table id stringId: look it up
// into a 256-byte buffer through 0x4A2140, then hand it to 0x4AF510.
MATCH_FUNC(0x4AF720)
int C_pnl_pic::M_4AF720(__int16 a1, int stringId)
{
    char buf[256];
    Hook_4A2140(stringId, buf, 256);
    return M_4AF510(a1, buf);
}
