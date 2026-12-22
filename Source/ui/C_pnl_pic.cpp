#include "C_pnl_pic.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4B88B0 — configure the display geometry: the +0x1B8 mode, the +0x120/
// +0x124 slot pair, the +0xF8/+0xFC range pair, then dispatch the seven
// plus-zero arguments to the +0x00 base initialiser 0x4A0460.
MATCH_FUNC(0x4B88B0)
int TPicturePanel::Setup_4B88B0(int a1, int a2, int a3, int a4, int a5, int a6,
                        int a7, int a8, int a9, int a10, int a11, int a12,
                        int a13, int a14, int a15)
{
    field_1b8 = a15;
    field_120 = a11;
    field_124 = a12;
    fileName_f8 = a13;
    field_fc = a14;
    Setup_4A0460(a1, a2, a3, a4, a5, a6, 0);
    return 1;
}

// 0x4B8A80 — recompute the display geometry slots from the current +0x1B8 mode
// (1 uses +0x138/+0x18/+0x170/+0x178, otherwise +0x128/+0x14/+0x174/+0x17C).
MATCH_FUNC(0x4B8A80)
void TPicturePanel::UpdateGeometry_4B8A80()
{
    if (field_1b8 == 1)
    {
        field_188 = field_138;
        field_190 = height_18 + field_138 - 5;
        field_198 = field_170 + 1;
        field_1a0 = field_138 - 1;
        field_1a8 = field_190 + 1;
        field_1b0 = field_178 - 1;
        return;
    }
    field_18c = field_128;
    field_194 = width_14 + field_128 - 5;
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

// 0x244-byte picture/value control built by TEasy_Panel::M_4A5920/M_4A5A60
// (ctor 0x4B7F20; the TPicturePanel layout). Named after the caller's view in
// ui/C_TRIBE_Screen_Options.cpp so those calls bind to these bodies.
class T4A5920Shape {
public:
    char Size_51EB40(int frame, int* w, int* h);   // 0x51EB40 frame size
};
#include "ui/T4A5920Ctl.hpp"
extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void* __cdecl sub_5F8F80(unsigned int size);
extern void __cdecl sub_4BE980(int a1, void* dst, int n);
extern void __cdecl sub_446090(void* a1, void* a2, void* a3);
#include "ui/S4A9F20.hpp"
extern int __cdecl sub_5FCB40(void* dst, void* src, int n);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern void __cdecl FreeGlobal_446E70(void* p);
extern void* __cdecl sub_4464E0(void* p);
extern void __cdecl sub_446840(void* a1, int a2, int a3, int a4);
extern int __cdecl sub_4BE550(unsigned name, int a, char* out, int* v);
extern void __cdecl sub_5FCD00(int a);
extern void __cdecl sub_5FCC68(char* s);

// 0x4A9D00 — save counterpart of 0x4A9B30: mode, width, height, sign word,
// then the 0x428-byte header/palette and the rows when the size is positive.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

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

// 0x4B8580 — pnl_pic::draw: with a draw area, visible and active, pre-draw
// (slot +0x28), load the picture on demand (0x4B81C0), lock the area, paint
// the background (+0x23C mode 0: the +0x238 shape or the parent's background;
// mode 1: fill with colour +0x23D), then the picture at +0x230/+0x234 by its
// +0x20C kind (0 bitmap, 1 SLP frame +0x218, 2 sprite +0x240); unlock, drop
// an on-demand picture again (0x4B83D0) and post-draw (slot +0x2C).
class T4B8580Sprite {
public:
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, int pal,
                    TDrawArea* area, int a9);
};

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
int TPicturePanel::SetText_4AF510_4AF510(__int16 a2, char* Source)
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
    return SetRedraw_20(1);
}
#pragma function(strcpy)
#pragma function(strlen)
#pragma function(strlen)

// 0x4AF720 — set state a1's text from string-table id stringId: look it up
// into a 256-byte buffer through 0x4A2140, then hand it to 0x4AF510.
MATCH_FUNC(0x4AF720)
int TPicturePanel::SetTextId_4AF720_4AF720(__int16 a1, int stringId)
{
    char buf[256];
    Hook_4A2140(stringId, buf, 256);
    return SetText_4AF510_4AF510(a1, buf);
}
