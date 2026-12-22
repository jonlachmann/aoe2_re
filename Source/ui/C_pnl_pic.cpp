#include "C_pnl_pic.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4A1160 — advance the +0xF0 state machine when the +0x6C subobject and
// one-shot state are present, dispatching by the +0xF1 mode, then scan the
// +0x5C chain for the first object whose slot +0x4C reports success.
MATCH_FUNC(0x4A1160)
int TPanel::M_4A1160()
{
    if (active_6c != 0 && mouse_action_f0 == 1)
    {
        int t = g_61C3C8();
        if ((t - down_time_d8) >= hold_interval_c0)
        {
            mouse_action_f0 = 2;
            if (down_button_f1 == 1)
                slot_38(down_x_c8, down_y_cc, down_ctrl_d0, down_shift_d4);
            else
                slot_43(down_x_c8, down_y_cc, down_ctrl_d0, down_shift_d4);
        }
    }
    for (T4A2280Node* n = last_child_5c; n; n = n->field_4)
    {
        int r = n->field_0->slot_19();
        if (r != 0)
            return r;
    }
    return 0;
}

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

// 0x4A9AE0 — initialise the 0x24 bitmap object: zero +0x00..+0x18, word +0x1c = 1,
// then run the 0x4A9D80 setup with the five arguments; returns this.
MATCH_FUNC(0x4A9AE0)
C_cluster_4A9AE0* C_cluster_4A9AE0::Init_4A9AE0(int a1, int a2, int a3, int a4, int a5)
{
    buffer_00 = 0;
    bmi_04 = 0;
    rows_08 = 0;
    detail_0c = 0;
    mode_10 = 0;
    width_14 = 0;
    height_18 = 0;
    field_1c = 1;
    Load_4A9D80(a1, a2, a3, a4, a5);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x4A9B30 — load the bitmap header fields from a1 through 0x4BE980, force +0x10
// to 2 when nonzero, allocate the +0x00..+0x08 buffer for positive +0x14/+0x18
// sizes, then register the +0x0c 0x18 record through 0x446090 when a2 and +0 exist.
MATCH_FUNC(0x4A9B30)
C_cluster_4A9AE0* C_cluster_4A9AE0::Init_4A9B30(int a1, int a2)
{
    buffer_00 = 0;
    bmi_04 = 0;
    rows_08 = 0;
    detail_0c = 0;
    mode_10 = 0;
    width_14 = 0;
    height_18 = 0;
    field_1c = 1;
    sub_4BE980(a1, &mode_10, 4);
    sub_4BE980(a1, &width_14, 4);
    sub_4BE980(a1, &height_18, 4);
    sub_4BE980(a1, &field_1c, 2);
    if (mode_10 != 0)
        mode_10 = 2;
    if (width_14 > 0 && height_18 > 0)
    {
        buffer_00 = (int)sub_5F8FF0(
            ((S4A9F20*)this)->RoundWidth_4A9F20() * height_18 + 0x428, 1);
        int sz = ((S4A9F20*)this)->RoundWidth_4A9F20() * height_18 + 0x428;
        sub_4BE980(a1, (void*)buffer_00, sz);
        bmi_04 = buffer_00;
        rows_08 = buffer_00 + 0x428;
    }
    else
    {
        buffer_00 = 0;
        bmi_04 = 0;
        rows_08 = 0;
    }
    detail_0c = 0;
    if (a2 != 0 && buffer_00 != 0)
    {
        detail_0c = (int)sub_5F8F80(0x18);
        if (detail_0c != 0)
        {
            char* b = (char*)buffer_00;
            if (*(int*)(b + 0x10) == 3)
                sub_446090(b, (void*)detail_0c, (char*)(*(int*)b + (int)b + 0xc));
            else
                sub_446090(b, (void*)detail_0c,
                    (char*)(*(int*)b + *(int*)(b + 0x20) * 4 + (int)b));
        }
        else
        {
            FreeGlobal_446E70((void*)buffer_00);
            buffer_00 = 0;
            bmi_04 = 0;
            mode_10 = 0;
            width_14 = 0;
            height_18 = 0;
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
void C_cluster_4A9AE0::Destroy_4A9CA0()
{
    if (this->mode_10 == 0)
        return;
    if (((void*)this->detail_0c)) {
        char* d = (char*)((void*)this->detail_0c);
        char* bits = *(char**)(d + 0x14);
        if (bits != 0 && *(int*)d != 0)
            sub_5F90B0(bits);
        sub_5F90B0(((void*)this->detail_0c));
    }
    char* handle = ((char*)this->buffer_00);
    if (handle == 0)
        return;
    if (this->mode_10 == 2)
        sub_5F90B0(handle);
    else
        FreeGlobal_446E70(handle);
}

// 0x4A9D00 — save counterpart of 0x4A9B30: mode, width, height, sign word,
// then the 0x428-byte header/palette and the rows when the size is positive.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x4A9D00)
void C_cluster_4A9AE0::Save_4A9D00(int fd)
{
    sub_4BEBD0(fd, &mode_10, 4);
    sub_4BEBD0(fd, &width_14, 4);
    sub_4BEBD0(fd, &height_18, 4);
    sub_4BEBD0(fd, &field_1c, 2);
    if (width_14 > 0 && height_18 > 0) {
        sub_4BEBD0(fd, (void*)bmi_04, 0x428);
        sub_4BEBD0(fd, (void*)rows_08, ((S4A9F20*)this)->RoundWidth_4A9F20() * height_18);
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
// Matched with the 446090 data pointer chosen into a local first and one call.
MATCH_FUNC(0x4A9D80)
void C_cluster_4A9AE0::Load_4A9D80(int a1, int a2, int a3, int a4, int a5)
{
    char buf[0x104];
    int v;
    detail_0c = 0;
    mode_10 = 1;
    if (buffer_00 == 0)
    {
        if (a2 != -1)
        {
            if (sub_4BE550(0x62696e61, a2, buf, &v))
            {
                sub_5FCD00(v);
                buffer_00 = (int)sub_4464E0(buf);
                sub_5FCC68(buf);
            }
        }
        if (buffer_00 == 0)
            buffer_00 = (int)sub_4464E0((void*)a1);
    }
    if (buffer_00 != 0)
    {
        bmi_04 = buffer_00;
        char* b = (char*)buffer_00;
        rows_08 = (*(int*)(b + 0x10) == 3)
            ? *(int*)b + (int)b + 0xc
            : *(int*)b + *(int*)(b + 0x20) * 4 + (int)b;
        width_14 = *(int*)(b + 4);
        int h8 = *(int*)(b + 8);
        height_18 = h8;
        if (h8 < 0)
        {
            field_1c = 1;
            height_18 = -h8;
        }
        else
            field_1c = -1;
        if (a4 != 0)
            sub_446840((void*)buffer_00, a4, a3, a5);
        if (a3 == 0)
            return;
        detail_0c = (int)sub_5F8F80(0x18);
        if (detail_0c != 0)
        {
            char* r = (char*)buffer_00;
            char* data;
            if (*(int*)(r + 0x10) == 3)
                data = (char*)(*(int*)r + (int)r + 0xc);
            else
                data = (char*)(*(int*)r + *(int*)(r + 0x20) * 4 + (int)r);
            sub_446090(r, (void*)detail_0c, data);
        }
        else
        {
            FreeGlobal_446E70((void*)buffer_00);
            buffer_00 = 0;
            bmi_04 = 0;
            mode_10 = 0;
            width_14 = 0;
            height_18 = 0;
            field_1c = 1;
        }
    }
    else
    {
        buffer_00 = 0;
        bmi_04 = 0;
        rows_08 = 0;
        detail_0c = 0;
        mode_10 = 0;
        width_14 = 0;
        height_18 = 0;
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
void C_cluster_4A9AE0::Draw_4A9F30(TDrawArea* dst, int x, int y, int a4, int a5)
{
    if (detail_0c)
        sub_445AC0(dst->BitmapInfo_C, dst->Bits, &dst->ClipLeft, x, y, width_14, height_18,
                   (int*)bmi_04, (unsigned char*)rows_08, detail_0c, 0, 0,
                   width_14, height_18, 1, a4, a5, 0);
    else
        sub_445850(dst->BitmapInfo_C, dst->Bits, &dst->ClipLeft, x, y, width_14, height_18,
                   (int*)bmi_04, (unsigned char*)rows_08, 0, 0,
                   width_14, height_18, 1, a4, a5);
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
