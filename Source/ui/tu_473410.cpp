// tu_473410.cpp: TU093 of the original link order (0x473410-0x473C10), low confidence; name: placeholder.
// Classes: vt:0x620BF8
// Assembled by Scripts/tu_move.py from Source/ui/C_vt620BF8.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt620BF8.cpp
#include "C_vt620BF8.hpp"

#pragma intrinsic(memset)

extern int Hook_5F8F60(int size);
extern void __cdecl sub_5F90B0(void* p);
void __cdecl sub_4BE980(int fd, void* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);

#pragma function(memset)

#pragma function(memset)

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

// 0x473AE0 — LoadStringA-backed string fetch through the shared 0x66DB6C
// buffer (grown to max(2*len, 0x1060) via GlobalFree/GlobalAlloc), copy into
// the destination, terminate, and DBCS-scan: truncate a dangling lead byte and
// return the scanned length. Matched once the Win32 calls were dllimport (VC6
// caches SetLastError in edi, then reuses edi for IsDBCSLeadByte).
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void*);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(int, unsigned int, char*, int);
extern "C" __declspec(dllimport) int __stdcall IsDBCSLeadByte(unsigned char);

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


#pragma intrinsic(memset)
// 0x473410 — constructor: store the row width and count, clear +0xC/+0x10,
// allocate width*count bytes for +0x14, fill that buffer with the low byte of
// the third argument, allocate count*4 bytes of row pointers for +0x18 and
// point each row at the flat buffer offset i*width. Returns this.
// SIB/add order (docs/matching.md "SIB base/index order"): the row sum is
// add(off, [bp]) with off first. A named field pointer `bp` at symbol id 8
// (two dead pads first) gives the load hash 7 < off's, so off becomes the
// add destination (`mov edx,ecx; add edx,edi`) (wave 10).
MATCH_FUNC(0x473410)
C_vt620BF8* C_vt620BF8::Init_473410(int a1, int a2, int a3)
{
    int size;
    row_width_4 = a1;
    size = a1 * a2;
    rows_8 = a2;
    origin_x_c = 0;
    origin_y_10 = 0;
    *(int*)this = 0x620BF8;
    int pad0 = 0, pad1 = 0;  // symbol-id padding: bp gets id 8
    char** bp = &buffer_14;
    *bp = (char*)Hook_5F8F60(size);
    memset(*bp, a3 & 0xff, size);
    row_ptrs_18 = (char**)Hook_5F8F60(rows_8 * 4);
    if (row_ptrs_18 != 0)
    {
        for (int i = 0, off = 0; i < rows_8; i++, off += row_width_4)
        {
            row_ptrs_18[i] = *bp + off;
        }
    }
    return this;
}
#pragma function(memset)

MATCH_FUNC(0x4734B0)
C_vt620BF8* C_vt620BF8::D_4734B0(int flags)
{
    Dtor_4734D0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4734D0 — destructor body: free the flat buffer and the row pointers.
MATCH_FUNC(0x4734D0)
void C_vt620BF8::Dtor_4734D0()
{
    *(int*)this = 0x620bf8;
    if (buffer_14)
        sub_5F90B0(buffer_14);
    if (row_ptrs_18)
        sub_5F90B0(row_ptrs_18);
}

// 0x473500 — fill the whole width*count buffer with the low byte of value.
#pragma intrinsic(memset)
MATCH_FUNC(0x473500)
int C_vt620BF8::Fill_473500(int value)
{
    memset(buffer_14, value & 0xff, rows_8 * row_width_4);
    return 1;
}
#pragma function(memset)
#pragma function(memset)

// 0x473540 — save: the four header ints, the +0x24 ceiling, then every cell.
MATCH_FUNC(0x473540)
void C_vt620BF8::Save_473540(int fd)
{
    sub_4BEBD0(fd, &row_width_4, 4);
    sub_4BEBD0(fd, &rows_8, 4);
    sub_4BEBD0(fd, &origin_x_c, 4);
    sub_4BEBD0(fd, &origin_y_10, 4);
    sub_4BEBD0(fd, &decay_max_24, 1);
    for (int y = 0; y < rows_8; y++)
        for (int x = 0; x < row_width_4; x++)
            sub_4BEBD0(fd, row_ptrs_18[y] + x, 1);
}

// 0x4735E0 — load: the counterpart of 0x473540 (cells read one byte at a time).
MATCH_FUNC(0x4735E0)
void C_vt620BF8::Load_4735E0(int fd)
{
    char c;
    sub_4BE980(fd, &row_width_4, 4);
    sub_4BE980(fd, &rows_8, 4);
    sub_4BE980(fd, &origin_x_c, 4);
    sub_4BE980(fd, &origin_y_10, 4);
    sub_4BE980(fd, &decay_max_24, 1);
    for (int y = 0; y < rows_8; y++)
        for (int x = 0; x < row_width_4; x++) {
            sub_4BE980(fd, &c, 1);
            row_ptrs_18[y][x] = c;
        }
}

// 0x473690 — index/row lookup on the +0x0c/+0x10/+0x18 fields.
MATCH_FUNC(0x473690)
int C_vt620BF8::Get_473690(int a1, int a2)
{
    int row = *(int*)((char*)this->row_ptrs_18 + 4 * (a2 - this->origin_y_10));
    int base = row - this->origin_x_c;
    return *(unsigned char*)((char*)base + a1);
}

// 0x4736C0 — bounds-checked byte store into the +0x18 row pointer array.
MATCH_FUNC(0x4736C0)
int C_vt620BF8::Set_4736C0(int a1, int a2, char a3)
{
    int x = a1 - this->origin_x_c;
    int y = a2 - this->origin_y_10;
    if (x < 0 || y < 0 || x >= this->row_width_4 || y >= this->rows_8)
        return 0;
    *(this->row_ptrs_18[y] + x) = a3;
    return 1;
}

// 0x473710 — fill the world rectangle [x1..x2]x[y1..y2] (offset by +0xC/+0x10)
// with value; 0 when either corner is outside the grid.
MATCH_FUNC(0x473710)
int C_vt620BF8::FillRect_473710(int x1, int y1, int x2, int y2, char value)
{
    x1 -= origin_x_c;
    x2 -= origin_x_c;
    y1 -= origin_y_10;
    y2 -= origin_y_10;
    if (x1 < 0 || y1 < 0 || x1 >= row_width_4 || y1 >= rows_8 ||
        x2 < 0 || y2 < 0 || x2 >= row_width_4 || y2 >= rows_8)
        return 0;
    for (int y = y1; y <= y2; y++)
        for (int x = x1; x <= x2; x++)
            row_ptrs_18[y][x] = value;
    return 1;
}

// 0x4737A0 — raise one cell by amount, capped just below the +0x24 ceiling;
// cells already at the ceiling stay. 0 when outside the grid.
MATCH_FUNC(0x4737A0)
int C_vt620BF8::Raise_4737A0(int x, int y, unsigned char amount)
{
    x -= origin_x_c;
    y -= origin_y_10;
    if (x < 0 || y < 0 || x >= row_width_4 || y >= rows_8)
        return 0;
    unsigned char* p = (unsigned char*)row_ptrs_18[y] + x;
    if (*p >= decay_max_24)
        return 1;
    int v = *p + amount;
    if (v >= decay_max_24) {
        *p = decay_max_24 - 1;
        return 1;
    }
    *p = (unsigned char)v;
    return 1;
}

// 0x473820 — clamp the world rectangle to the grid (rows clamped against the
// width too, as in 0x4739A0), then raise every cell below the +0x24 ceiling
// by value, capped just below it.
MATCH_FUNC(0x473820)
int C_vt620BF8::FillRectAt_473820(int x1, int y1, int x2, int y2, int value)
{
    x1 -= origin_x_c;
    x2 -= origin_x_c;
    y1 -= origin_y_10;
    y2 -= origin_y_10;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= row_width_4)
        x1 = row_width_4 - 1;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= row_width_4)
        y1 = row_width_4 - 1;
    if (x2 < 0)
        x2 = 0;
    else if (x2 >= row_width_4)
        x2 = row_width_4 - 1;
    if (y2 < 0)
        y2 = 0;
    else if (y2 >= row_width_4)
        y2 = row_width_4 - 1;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if ((unsigned char)row_ptrs_18[y][x] < decay_max_24) {
                int v = (unsigned char)row_ptrs_18[y][x] + (unsigned char)value;
                if (v >= decay_max_24)
                    row_ptrs_18[y][x] = decay_max_24 - 1;
                else
                    row_ptrs_18[y][x] = (char)v;
            }
        }
    }
    return 1;
}

// 0x473930 — lower one cell below the +0x24 ceiling by amount, saturating at
// 0. 0 when outside the grid.
MATCH_FUNC(0x473930)
int C_vt620BF8::Lower_473930(int x, int y, unsigned char amount)
{
    x -= origin_x_c;
    y -= origin_y_10;
    if (x < 0 || y < 0 || x >= row_width_4 || y >= rows_8)
        return 0;
    unsigned char* p = (unsigned char*)row_ptrs_18[y] + x;
    if (*p >= decay_max_24)
        return 1;
    int d = *p - amount;
    *p = (unsigned char)(d < 0 ? 0 : d);
    return 1;
}

// 0x4739A0 — clamp the world rectangle to the grid (the original clamps the
// rows against the width too), then lower every cell below the +0x24 ceiling
// by amount, saturating at 0.
MATCH_FUNC(0x4739A0)
int C_vt620BF8::Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount)
{
    x1 -= origin_x_c;
    x2 -= origin_x_c;
    y1 -= origin_y_10;
    y2 -= origin_y_10;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= row_width_4)
        x1 = row_width_4 - 1;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= row_width_4)
        y1 = row_width_4 - 1;
    if (x2 < 0)
        x2 = 0;
    else if (x2 >= row_width_4)
        x2 = row_width_4 - 1;
    if (y2 < 0)
        y2 = 0;
    else if (y2 >= row_width_4)
        y2 = row_width_4 - 1;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if ((unsigned char)row_ptrs_18[y][x] < decay_max_24) {
                int d = (unsigned char)row_ptrs_18[y][x] - amount;
                row_ptrs_18[y][x] = (char)(d < 0 ? 0 : d);
            }
        }
    }
    return 1;
}

// 0x473AA0 — set the +0x24 decay ceiling when the value is positive.
MATCH_FUNC(0x473AA0)
void C_vt620BF8::Set_473AA0(unsigned char value)
{
    if (value > 0)
        decay_max_24 = value;
}

// 0x473AB0 — largest cell value over the whole width*count buffer.
MATCH_FUNC(0x473AB0)
int C_vt620BF8::Max_473AB0()
{
    int n = rows_8 * row_width_4;
    int best = (unsigned char)buffer_14[0];
    for (int i = 0; i < n; i++) {
        int v = (unsigned char)buffer_14[i];
        if (v > best)
            best = v;
    }
    return best;
}

#pragma function(memcpy)
#pragma function(strlen)
#pragma intrinsic(memcpy)
MATCH_FUNC(0x473AE0)
int __stdcall sub_473AE0(int a1, int a2, char* a3, int a4)
{
    SetLastError(8);
    if (a4 <= 0 || a3 == 0)
        return 0;
    *a3 = 0;
    int want = a4 * 2;
    if (want > g_66DB70)
    {
        if (g_66db6c != 0)
        {
            GlobalFree((void*)g_66db6c);
            g_66db6c = 0;
        }
        if (want < 0x1060)
            want = 0x1060;
        g_66DB70 = want;
        g_66db6c = (int)GlobalAlloc(0x40, want);
        if (g_66db6c == 0)
            return 0;
    }
    SetLastError(0);
    if (LoadStringA(a1, a2, (char*)g_66db6c, a4) == 0)
    {
        SetLastError(GetLastError());
        return 0;
    }
    memcpy(a3, (char*)g_66db6c, a4);
    a3[a4 - 1] = 0;
    char* p = a3;
    while (*p)
    {
        if (IsDBCSLeadByte(*p))
        {
            if (p[1] == 0)
            {
                *p = 0;
                break;
            }
            p++;
        }
        p++;
    }
    SetLastError(0);
    return p - a3;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strlen)

#pragma function(memcpy)
#pragma function(strlen)
MATCH_FUNC(0x473BF0)
void sub_473BF0()
{
    if (g_66db6c != 0)
    {
        g_61c168((void*)g_66db6c);
        g_66db6c = 0;
    }
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strlen)
