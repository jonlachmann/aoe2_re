// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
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
extern float g_view_scale_621ddc[3];   // view scale x, y, z
extern float g_view_scale_table_653290[24];  // derived scale table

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
extern int g_path_cost_table_66f64c[];

// 0x4A9F20 — round a byte field up to a multiple of four.
#include "ui/S4A9F20.hpp"

#include "ui/S488310.hpp"

#include "ui/C_cluster_49F630.hpp"

#include "ui/S4ACC84.hpp"
#include "ui/C_pnl_btn.hpp"

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

// 0x492340 — call a free helper and consume one stacked argument.
extern int __stdcall sub_492210();

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0v(int a1);
// Growable int list (0x49AD80 ctor, 0x49ADC0 dtor), ui/T49AD80List.hpp.
#include "ui/T49AD80List.hpp"

// 0x49AEB0 — 0x49AC80 over this list's entries (unit pointers).
#include "ui/C_cluster_49A240.hpp"   // TCollectMaster

// 0x48F980 (tail-call forwarder to 0x48F990) is RGE_Action_Object::Follow_48F980
// in app/C_vt61CE24.cpp.

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.

#include "ui/S498DC0.hpp"
#include "crt/win32_imports.hpp"

// 0x49F730 / 0x49F960 (TPanelSystem) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern PTRINT g_galloc_buf_66db6c;

// 0x473AE0 — LoadStringA-backed string fetch through the shared 0x66DB6C
// buffer (grown to max(2*len, 0x1060) via GlobalFree/GlobalAlloc), copy into
// the destination, terminate, and DBCS-scan: truncate a dangling lead byte and
// return the scanned length. Matched once the Win32 calls were dllimport (VC6
// caches SetLastError in edi, then reuses edi for IsDBCSLeadByte).

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
#include "app/rge_moving_object_shared.hpp"   // S4D6D40Area
extern void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                                 int percent, int a5, int a6);
extern PaletteEntry g_fade_start_palette_740260[256];  // start palette
extern PaletteEntry g_fade_palette_73fe60[256];  // blended palette
extern char g_fade_in_740660;                 // fade in
extern int g_fade_target_740664;                  // target colour
extern float g_fade_duration_73fe58;                // duration (s)
extern int g_fade_arg5_73fe4c;                  // kept entry 1
extern int g_fade_arg6_73fe48;                  // kept entry 2
extern S4D6D40Area* g_fade_area_740668;         // draw area
extern int g_fade_start_73fe5c;                  // start time
extern float g_fade_duration_sq_73fe54;                // duration squared
extern int g_fade_percent_73fe50;                  // percent

#endif

// ---- functions defined below that earlier ones call
void sub_4927D0();

// 0x4927C0 — tail-call forwarder to the global-table init.
MATCH_FUNC(0x4927C0)
void sub_4927C0()
{
    sub_4927D0();
}

MATCH_FUNC(0x4927D0)
void sub_4927D0()
{
    g_view_scale_table_653290[0] = g_view_scale_621ddc[0];
    g_view_scale_table_653290[1] = g_view_scale_621ddc[0];
    g_view_scale_table_653290[2] = g_view_scale_621ddc[0];
    g_view_scale_table_653290[3] = -g_view_scale_621ddc[0];
    g_view_scale_table_653290[4] = -g_view_scale_621ddc[0];
    g_view_scale_table_653290[5] = -g_view_scale_621ddc[0];
    g_view_scale_table_653290[6] = -g_view_scale_621ddc[0];
    g_view_scale_table_653290[7] = g_view_scale_621ddc[0];
    g_view_scale_table_653290[8] = g_view_scale_621ddc[1];
    g_view_scale_table_653290[9] = g_view_scale_621ddc[2];
    g_view_scale_table_653290[10] = g_view_scale_621ddc[2];
    g_view_scale_table_653290[11] = g_view_scale_621ddc[1];
    g_view_scale_table_653290[12] = g_view_scale_621ddc[2];
    g_view_scale_table_653290[13] = -g_view_scale_621ddc[1];
    g_view_scale_table_653290[14] = g_view_scale_621ddc[2];
    g_view_scale_table_653290[15] = -g_view_scale_621ddc[1];
    g_view_scale_table_653290[16] = -g_view_scale_621ddc[1];
    g_view_scale_table_653290[17] = -g_view_scale_621ddc[2];
    g_view_scale_table_653290[18] = -g_view_scale_621ddc[2];
    g_view_scale_table_653290[19] = -g_view_scale_621ddc[1];
    g_view_scale_table_653290[20] = -g_view_scale_621ddc[2];
    g_view_scale_table_653290[21] = g_view_scale_621ddc[1];
    g_view_scale_table_653290[22] = -g_view_scale_621ddc[1];
    g_view_scale_table_653290[23] = g_view_scale_621ddc[2];
}

MATCH_FUNC(0x499BA0)
char __cdecl sub_499BA0(unsigned char* a1)
{
    unsigned char* v1 = a1;
    char result;
    for (result = (char)*a1; result; ++v1) {
        if (result == 95)
            *v1 = 32;
        result = (char)v1[1];
    }
    return result;
}

// 0x499BC0 — *dst = a + b in a fresh calloc'd buffer (zero-terminated by
// the calloc); the old *dst is freed.
MATCH_FUNC(0x499BC0)
void __cdecl sub_499BC0(char** dst, char* a, char* b)
{
    int la = strlen(a);
    int lb = strlen(b);
    char* p = (char*)calloc_5F8FF0(la + lb + 1, 1);
    memcpy(p, a, la);
    memcpy(p + la, b, lb);
    if (*dst)
        free_5F90B0(*dst);
    *dst = p;
}

#pragma function(memcpy)
#pragma function(strlen)
// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.
MATCH_FUNC(0x499C40)
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)
void __cdecl sub_499C40(void** a1, char* a2)
{
    if (*a1)
    {
        free_5F90B0(*a1);
        *a1 = 0;
    }
    if (a2)
    {
        unsigned int n = (unsigned int)strlen(a2) + 1;
        *a1 = calloc_5F8FF0(n, 1);
        memcpy(*a1, a2, n);
    }
}
