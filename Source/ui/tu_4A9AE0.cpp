// tu_4A9AE0.cpp: TU125 of the original link order (0x4A9AE0-0x4A9FD0), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/ui/C_pnl_pic.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_pic.cpp
#include "C_pnl_pic.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

class T4B81C0Bitmap {
public:
    int field_00;
    char pad_04[0x24 - 0x04];
    T4B81C0Bitmap(char* name, int a2, int a3, int a4, int a5);
    ~T4B81C0Bitmap();
};

// 0x244-byte picture/value control built by TEasy_Panel::M_4A5920/M_4A5A60
// (ctor 0x4B7F20; the TPicturePanel layout). Named after the caller's view in
// ui/C_TRIBE_Screen_Options.cpp so those calls bind to these bodies.
class T4A5920Shape {
public:
    char Size_51EB40(int frame, int* w, int* h);   // 0x51EB40 frame size
};
#include "ui/T4A5920Ctl.hpp"

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void* __cdecl sub_5F8F80(unsigned int size);
extern void __cdecl sub_4BE980(int a1, void* dst, int n);
extern void __cdecl sub_446090(void* a1, void* a2, void* a3);
#include "ui/S4A9F20.hpp"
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

// ---- from Source/ui/free_ui.cpp
// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_vt622060.hpp"   // panel base TPanel + panel_ez TEasy_Panel
#include "ui/C_pnl_lst.hpp"
#include "ui/S4ACB60.hpp"      // authoritative player owner-link view (4ACB60)
#include "ui/S497D80.hpp"      // authoritative 0xC helper record (497D80/497D90)
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class

// 0x4927D0 — fill the 24-float 0x653290 view/screen scale table from the
// three 0x621DDC scale floats (x, y, z), some entries negated. Called once by
// the matched 0x4927C0 forwarder. Each entry reads the source directly (no
// locals) so VC6 interleaves the integer copies with the fchs/fst chain.
extern float g_621ddc[3];   // view scale x, y, z
extern float g_653290[24];  // derived scale table

// 0x49F240 — obstruction manager (RGE_Object_Manager): clear +0x68 counter
// [index] (gfx/C_vt620A64.cpp calls it on g_object_manager_66db74).
#include "ui/C_cluster_49B030.hpp"

// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

// 0x4A9630 — line-length helper: sort the two coordinate pairs, derive the
// smaller and larger leg, then table[smaller & 0xff] + (larger-small)*16.
// The original is an inline-asm block (it saves ebx/ecx/edx itself and swaps
// with xchg); the native build keeps the C equivalent.
extern int g_66f64c[];

// 0x4A9F20 — round a byte field up to a multiple of four.
#include "ui/S4A9F20.hpp"

#include "ui/S488310.hpp"

#include "ui/C_cluster_49F630.hpp"

#include "ui/S4ACC84.hpp"
#include "ui/C_pnl_btn.hpp"

// sub_48D440 (VA 0x48D440) - member: stores three args at +0xac, +172, +176.
class S48D440 {
public:
    char pad_00[0xac];
    int field_a;
    int field_b;
    int field_c;
    void M_48D440(int a, int b, int c);
};

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

#include "ui/T49AD80List.hpp"

// 0x49AEB0 — 0x49AC80 over this list's entries (unit pointers).
#include "ui/C_cluster_49A240.hpp"   // TCollectMaster

// 0x48F980 (tail-call forwarder to 0x48F990) is RGE_Action_Object::Follow_48F980
// in app/C_vt61CE24.cpp.

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.

#include "ui/S498DC0.hpp"

// 0x4A2120 — destroy the object a slot pointer holds: call its vtable slot 0
// with the delete flag, then clear the slot. Used on every +0x800-series
// child pointer in the view/screen objects.
class T4A2120Obj {
public:
    virtual void Vt_00(int a1);
};

// 0x49F730 / 0x49F960 (TPanelSystem) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern void (__stdcall *g_61c168)(void* a1);
extern int g_66db6c;

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
class S4D6D40Area {
public:
    void CopyPalette_461C70(PaletteEntry* dest);
    void SetPalette_461CA0(PaletteEntry* pal);
};
extern PaletteEntry g_740260[256];  // start palette
extern PaletteEntry g_73fe60[256];  // blended palette
extern char g_740660;                 // fade in
extern int g_740664;                  // target colour
extern float g_73fe58;                // duration (s)
extern int g_73fe4c;                  // kept entry 1
extern int g_73fe48;                  // kept entry 2
extern S4D6D40Area* g_740668;         // draw area
extern int g_73fe5c;                  // start time
extern float g_73fe54;                // duration squared
extern int g_73fe50;                  // percent

#endif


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

MATCH_FUNC(0x4A9F20)
int S4A9F20::RoundWidth_4A9F20()
{
    return (this->width_14 + 3) & ~3;
}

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
