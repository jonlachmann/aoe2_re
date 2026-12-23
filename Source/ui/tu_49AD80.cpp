// tu_49AD80.cpp: TU116 of the original link order (0x49AD80-0x49AFB0), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/free_ui.cpp
// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/win32_imports.hpp"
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

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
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

// 0x49F730 / 0x49F960 (TPanelSystem) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern PTRINT g_galloc_buf_66db6c;

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
#include "app/rge_moving_object_shared.hpp"   // S4D6D40Area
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

MATCH_FUNC(0x49AD80)
T49AD80List* T49AD80List::Init_49AD80(int cap, int grow)
{
    cap_8 = cap;
    grow_c = grow;
    data_0 = (PTRINT*)new_5F8F60(cap * 4);
    count_4 = 0;
    locked_10 = 0;
    return this;
}

MATCH_FUNC(0x49ADC0)
void T49AD80List::Free_49ADC0()
{
    free_5F90B0(data_0);
}

// 0x49ADD0 — append v, growing first when full.
// WIP: orig forms &data[count] first (lea eax,[edx+ecx*4]) and then loads v
// into ecx; ours stores v through [edx+ecx*4]. Tried a pointer local, an
// int& accessor, data[count++] and a 4-byte struct copy.
// W7: intrinsic memcpy(&data[count], &v, 4), placement new, an inline
// St(int*, int) / St(void*, void*) helper, a float copy: same 11 lines.
// 2026-12-22 wave 7: v as a by-value 4-byte struct stored through a struct array, a struct with
// operator=(int) / Set(int), Put(int*, int) / Put(int*, int*) inline helpers, `*(data + count) = v`,
// `int* p = data + count; *p = v;`: all 6 (same 11 lines).
// 2026-12-22 wave 8 (6 -> MATCH): it returns the new slot's address. The `lea eax,[edx+ecx*4]` is the
// return value, kept in eax to the `ret` (so the count++ reload takes ecx); the one caller (0x52AF6E)
// ignores it. A byte-copy loop also forms the address first (3) but leaves eax free.
MATCH_FUNC(0x49ADD0)
PTRINT* T49AD80List::Add_49ADD0(PTRINT v)
{
    if (count_4 == cap_8)
        Grow_49AE00();
    PTRINT* p = &data_0[count_4];
    *p = v;
    count_4++;
    return p;
}

// 0x49AE00 — grow the capacity by the growth step (copy, free the old data).
MATCH_FUNC(0x49AE00)
void T49AD80List::Grow_49AE00()
{
    int cap = grow_c + cap_8;
    PTRINT* p = (PTRINT*)new_5F8F60(cap * 4);
    memcpy(p, data_0, count_4 * sizeof(void*));
    free_5F90B0(data_0);
    cap_8 = cap;
    data_0 = p;
}

#pragma function(memcpy)
// 0x49AE60 — remove v (the last entry takes its slot); not while locked.
MATCH_FUNC(0x49AE60)
void T49AD80List::Remove_49AE60(PTRINT v)
{
    if (locked_10)
        return;
    for (int i = 0; i < count_4; i++) {
        if (data_0[i] == v) {
            count_4--;
            if (i < count_4)
                data_0[i] = data_0[count_4];
            return;
        }
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x49AEB0)
int T49AD80List::Collect_49AEB0(int id, int type, int player, int x0, int y0, int x1, int y1, int cls, RGE_Action_Object** out)
{
    int n = 0;
    for (int i = 0; i < count_4; i++) {
        RGE_Action_Object* u = (RGE_Action_Object*)data_0[i];
        if (player >= 0 && u->state_48 != player)
            continue;
        if (id >= 0 && u->master_08->id_10 != id)
            continue;
        if (id < 0 && type >= 0 && u->master_08->cls_16 != type)
            continue;
        if (id < 0 && type < 0 && cls >= 0 && u->master_08->combat_level_94 != cls)
            continue;
        if (x0 >= 0) {
            int x = (int)u->world_x_38;
            if (x < x0)
                continue;
            int y = (int)u->world_y_alias_3c;
            if (y < y0 || x > x1 || y > y1)
                continue;
        }
        if (out)
            out[n] = u;
        n++;
    }
    return n;
}
#endif
