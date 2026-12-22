// rge_object_manager.cpp: TU117 of the original link order (0x49AFB0-0x49F250), low confidence; name: inferred: core nv:0x49B030 RGE_Object_Manager.
// Classes: nv:0x49D7E0 nv:0x49B030 nv:0x49C1D0
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_49B030.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_cluster_49B030.cpp
// RGE_Object_Manager / C_cluster_49C1D0 — the obstruction manager ("ob manager",
// log c:\aoeobmanager.txt gated on the LOGOBMANAGER command-line switch): a
// per-tile occupancy word grid (+0x18/+0x1C) plus a hierarchical cell quadtree
// (+0x8C..+0x1B8) of 12-byte cells, with the pick/collect methods
// 0x49C760..0x49E8D0 (formerly on the local S49D460 view). Ctor 0x49AFB0,
// dtor 0x49B030.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_cluster_49B030.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"            // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"    // game world (world_time_10)
#include "C_cluster_49F3A0.hpp"          // authoritative TObPool / TObPoolNode
#include "C_cluster_494560.hpp"          // TPtList_4A6E60 arrays at +0xC0/+0xC4
#include "ui/Obs_496480.hpp"             // authoritative obstacle-polygon class
#include <string.h>
#pragma intrinsic(memset)

extern int __cdecl sub_5FD58E_fprintf(void* f, const char* fmt, ...);   // fprintf

extern char g_66E840;                     // obmanager logging enabled
extern float g_66E810;
extern float g_66E814;
extern float g_66E818;
extern float g_66E81C;
extern float g_66E820;
extern float g_66E824;
extern float g_66E828;
extern float g_66E82C;
extern float g_66E830;
extern float g_66E834;
extern float g_66E838;
extern float g_66E83C;
extern unsigned char g_653360[];          // terrain -> obstruction class

// Node pool: authoritative TObPool / TObPoolNode live in ui/C_cluster_49F3A0.hpp
// and its .cpp (ctor 0x49F250, dtor 0x49F2A0, alloc 0x49F410, free 0x49F480).

// 0xD8-byte helper owned at +0x1B8 (ctor 0x494320(owner), dtor 0x494390).
// 0x494570 clears the obstacle-pointer array and scratch allocations; the
// +0xC0/+0xC4 arrays are TPtList_4A6E60 objects deleted via 0x5FCEE8 (0x34).
// 0x34-byte TPtList array element wrapper: the real destructor lets the
// compiler emit the 0x5FCEE8 delete[] iterator call seen in 0x494570.
class TPtListC0 : public TPtList_4A6E60 { public: ~TPtListC0(); };
class TObHelper {
public:
    TObHelper(void* owner);               // 0x494320
    void Dtor_494390();
    void M_494570();
    void Clear_494680();
    void* owner_00;                       // +0x00
    void* field_04;                       // +0x04
    int count_08;                         // +0x08
    Obs_496480** array_0c;                // +0x0C
    char pad_10[0x88 - 0x10];
    unsigned char byte_88;                // +0x88
    char pad_89[0x8c - 0x89];
    int field_8c;                         // +0x8C
    int field_90;                         // +0x90
    void* field_94;                       // +0x94
    void* field_98;                       // +0x98
    char pad_9c[0xa4 - 0x9c];
    void* field_a4;                       // +0xA4
    void* field_a8;                       // +0xA8
    void* field_ac;                       // +0xAC
    char pad_b0[0xc0 - 0xb0];
    TPtListC0* array_c0;                  // +0xC0
    TPtListC0* array_c4;                  // +0xC4
    char pad_c8[0xd8 - 0xc8];
};
#ifdef MATCHED_NATIVE
// Under VC6 the dtor must stay undefined in this TU: a local definition made
// the 0x494570 delete[] iterator push a null dtor.
TPtListC0::~TPtListC0() { ClearThunk_4A6ED0(); }
#endif

struct TObTile {                          // 28-byte map tile record
    char pad_00[5];
    unsigned char terrain_05;             // +0x05
    char pad_06[0x1C - 6];
};
#include "ui/C_vt6213C0.hpp"   // folded: TObMap, TObProjMap

struct TObUnit;
struct TObNode {                          // pooled obstruction node
    int shape_0;                          // +0x00 2 = box, 3 = ...
    unsigned char cls_4;                  // +0x04 obstruction class
    unsigned char f5;                     // +0x05
    unsigned char f6;                     // +0x06
    unsigned char kind_07;                // +0x07
    TObUnit* unit_8;                      // +0x08
    TObNode* next_C;                      // +0x0C marked-tile list
    int cell_10;                          // +0x10 cell index
    int idx_14;                           // +0x14 slot in the cell
    int id_18;                            // +0x18
    unsigned char c1C;                    // +0x1C index into v_20: min y
    unsigned char c1D;                    // +0x1D max y
    unsigned char c1E;                    // +0x1E max x
    unsigned char c1F;                    // +0x1F min x
    union {
        struct {
            float x0_20;                  // +0x20
            float y0_24;                  // +0x24
            float x1_28;                  // +0x28
            float y1_2C;                  // +0x2C
        };
        float v_20[4];
    };
    float fx0_30;                         // +0x30 footprint
    float fy0_34;                         // +0x34
    float fx1_38;                         // +0x38
    float fy1_3C;                         // +0x3C
};
struct TObCell {                          // 12 bytes
    TObNode** items_0;
    int count_4;
    int cap_8;
};

// The unit's filter hook (vtable slot +0x2E0), seen through a slot-only view.
#define OB_V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
#include "sim/C_vt627094.hpp"   // folded: TObFilterVt
#undef OB_V4

struct TObPoint {
    float x, y;
};
struct TObHit {                           // 16 bytes
    TObNode* node_0;
    int id_4;
    TObPoint pt_8;
};

#include "ui/C_vt621200.hpp"   // folded: T627094Unit, TObType
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct TObUnit {
    char pad_00[4];
    int id_4;                             // +0x04
    RGE_Master_Static_Object* type_8;                      // +0x08
    RGE_Player* owner_C;                    // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                           // +0x38
    float y_3C;                           // +0x3C
    char pad_40[0x50 - 0x40];
    TObNode* node_50;                     // +0x50
    TObNode* node_54;                     // +0x54 second node chain (0x49C1D0)
};

#ifndef MATCHED_NATIVE
// 0x494320 / 0x494390 / 0x494400 — the 0xD8-byte path-finder helper
// (TObHelper, = Path_496480_Sys) constructor, destructor and reset. The
// members with ctors/dtors are spelled out so VC6 emits the same EH states:
// the two 0xC-byte S497D80 records at +0x64 (vector iterators 0x5FCE66 /
// 0x5FCEE8) and the inline 0xC-byte node vector at +0x7C. One view class per
// ctor/dtor (suffix naming), sharing TOBHELPER_FIELDS. The reset clears the
// counters, ignore list, hit list and bounds (-1 at +0xB0..+0xBC), the two
// open-list sentinel links, sets the iteration cap through the folded
// +0x10 setter 0x43A0A0 and allocates the two TPtList[4] arrays at
// +0xC0/+0xC4 (default-ctor closure 0x494560, dtor 0x4A6ED0).
class TObRec64 {                  // S497D80: ctor 0x497D80, dtor 0x497D90
public:
    TObRec64();
    ~TObRec64();
    void* p_00;
    int f_04;
    int f_08;
};
class TObVecP7C {                 // inline-constructed 0xC-byte vector at +0x7C
public:
    void* p_00;
    int f_04;
    int f_08;
    TObVecP7C() : p_00(0), f_04(0), f_08(0) {}
    ~TObVecP7C() { if (p_00) free_5F90B0(p_00); }
};
class TPtListArrC0 : public TPtList_4A6E60 {
public:
    TPtListArrC0(int a1 = -1) : TPtList_4A6E60(a1) {}
    ~TPtListArrC0();
};
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;

#endif

// NOTE: 0x494680 is already matched as Path_496480_Sys::Clear_494680 in
// ui/Path_496480.cpp; this 0xD8 helper view is the same object layout, so no
// duplicate body/marker is defined here. It is called from M_494570 below.

void __cdecl Intersect_49CEE0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float* ox, float* oy);   // defined below
void __cdecl Intersect_49CEE0(float x1, float y1, float x2, float y2,
                              float x3, float y3, float x4, float y4, float* ox, float* oy);

// 2-D point passed by value to the segment helpers below.
struct S49D460Pt {
    float x, y;
    S49D460Pt() {}
    S49D460Pt(float ax, float ay) { x = ax; y = ay; }
};

int Ccw_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2);   // defined below
// Sedgewick ccw: +1 counter-clockwise, -1 clockwise, collinear cases by
// projection. The same body exists as an inline copy (CcwInline) that VC6
// expanded at the first two sites of Hit_49D7E0.
int Ccw_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2);
inline int CcwInline_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
{
    float dx1 = p1.x - p0.x;
    float dy1 = p1.y - p0.y;
    float dx2 = p2.x - p0.x;
    float dy2 = p2.y - p0.y;
    if (dx1 * dy2 > dy1 * dx2)
        return 1;
    if (dx1 * dy2 < dy1 * dx2)
        return -1;
    if (dx1 * dx2 < 0.0f || dy1 * dy2 < 0.0f)
        return -1;
    if (dx1 * dx1 + dy1 * dy1 < dx2 * dx2 + dy2 * dy2)
        return 1;
    return 0;
}

// Segment a1-a2 crosses segment b1-b2 (Sedgewick intersect).
inline int SegsCross_49D7E0(S49D460Pt a2, S49D460Pt a1, S49D460Pt b2, S49D460Pt b1)
{
    return CcwInline_49D690(a1, a2, b1) * CcwInline_49D690(a1, a2, b2) <= 0.0f &&
           Ccw_49D690(b1, b2, a2) * Ccw_49D690(b1, b2, a1) <= 0.0f;
}

// 0x49EAE0 — debug-draw a node's shape: kind 2/3 = box (4 projected corners,
// one kind-1 quad), kind 5 = circle (an 8-point kind-6 octagon below 0.125
// radius, else two 7-point kind-7 half outlines). 0 for other kinds or when
// the draw list is full. Single-exit source (ret = 0; break) keeps ret in bl;
// one shared d (0.7071r, then 0.5r) gives the original's frame slots.
struct TObDrawNode {
    char pad_00[0x2D];
    unsigned char n_2D;                   // +0x2D last point index
    char pad_2E[2];
    short px_30[8];                       // +0x30
    short py_40[8];                       // +0x40
};
class TObDrawList {
public:
    TObDrawNode* Add_5DC8F0(int kind, int key, int a3, int a4, int a5, int a6, int a7, int a8,
                            int a9, int a10, int layer, int color, int id);
};
extern TObDrawList* g_7407b0;

// 0x49F150 — append a screen line (16-byte record) and its colour to debug
// line list `list` (+0x28 / +0x48 / +0x68, 1023 max).
struct TObLine { int x0, y0, x1, y1; };

// 0x49F1C0 — project a world-space segment through the map (0x47D410) and
// queue it on the global obstruction manager's line list.
#include "ui/C_vt6213C0.hpp"
extern RGE_Object_Manager* g_object_manager_66db74;

#undef OB_V4
#undef TOBHELPER_FIELDS
#pragma function(memset)

// ---- from Source/ui/free_ui.cpp
// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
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

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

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
extern int g_66db6c;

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


#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x49AFB0)
RGE_Object_Manager* RGE_Object_Manager::Ctor_49AFB0()
{
    filter_1FC = -2;
    memset(bufA_28, 0, sizeof(bufA_28));
    memset(bufB_48, 0, sizeof(bufB_48));
    Reset_49B060();
    log_1C0 = 0;
    if (g_game_6645c4->M_422180(g_str_logobmanager_653394))   // "LOGOBMANAGER"
        g_66E840 = 1;
    else if (!g_66E840)
        return this;
    log_1C0 = fopen_5FCE01(g_str_c_aoeobmanager_txt_653380, g_str_w_64D5A8);
    return this;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49B030 — destructor: free everything, close the log.
MATCH_FUNC(0x49B030)
void RGE_Object_Manager::Dtor_49B030()
{
    Free_49B4D0();
    if (g_66E840 && log_1C0)
        fclose_5FCD00(log_1C0);
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49B060 — zero all state, (re)allocate the eight scratch buffer pairs and
// clear the global pick rect.
MATCH_FUNC(0x49B060)
void RGE_Object_Manager::Reset_49B060()
{
    inited_0 = 0;
    world_4 = 0;
    width_8 = 0;
    height_C = 0;
    fwidth_10 = 0;
    fheight_14 = 0;
    field_20 = 0;
    field_24 = 0;
    tiles_18 = 0;
    rows_1C = 0;
    pool_1C4 = 0;
    levelCount_8C = 0;
    cells_90 = 0;
    cellCount_94 = 0;
    memset(levelOf_98, 0, sizeof(levelOf_98));
    memset(levels_118, 0, sizeof(levels_118));
    field_1C8 = 0;
    field_1CC = 0;
    helper_1B8 = 0;
    SetSkip_49C270(0, 0, 0);
    SetHits_49C2C0(0, 0, 0);
    SetMargin_49C2F0(0, 0);
    for (int i = 0; i < 8; i++) {
        if (bufA_28[i] == 0)
            bufA_28[i] = new_5F8F60(0x4000);
        if (bufB_48[i] == 0)
            bufB_48[i] = new_5F8F60(0x1000);
        count_68[i] = 0;
    }
    marked_1F8 = 0;
    cb_1F0 = 0;
    cbCtx_1F4 = 0;
    field_1BC = 0;
    log_1C0 = 0;
    field_88 = 0;
    g_66E830 = 0;
    g_66E834 = 0;
    g_66E838 = 0;
    g_66E83C = 0;
    g_66E82C = 0;
    g_66E828 = 0;
    g_66E824 = 0;
    g_66E820 = 0;
    g_66E81C = 0;
    g_66E818 = 0;
    g_66E814 = 0;
    g_66E810 = 0;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49B1D0 — size the tile grid from the world map, build the node pool, the
// quadtree levels (cell size 0x1000 halved to fit 2*max(w,h), down to 8) and
// the xor-to-level table, the helper and four spare nodes.
MATCH_FUNC(0x49B1D0)
char RGE_Object_Manager::Init_49B1D0(RGE_Game_World* w)
{
    world_4 = w;
    width_8 = w->map_34->width;
    height_C = w->map_34->height;
    fwidth_10 = (float)width_8;
    fheight_14 = (float)height_C;
    tiles_18 = (int*)new_5F8F60(height_C * width_8 * 4);
    rows_1C = (int**)new_5F8F60(height_C * 4);
    int i;
    for (i = 0; i < height_C; i++)
        rows_1C[i] = &tiles_18[width_8 * i];
    memset(tiles_18, 0, height_C * width_8 * 4);
    int n = (int)((float)(height_C * width_8) * 0.25f);
    pool_1C4 = new TObPool(n, n / 2);
    int m = width_8;
    if (m < height_C)
        m = height_C;
    int size = 0x1000;
    while (size > m + m)
        size >>= 1;
    int full = size;
    levelCount_8C = 0;
    int k = 1;
    cellCount_94 = 0;
    while (size >= 8) {
        cellCount_94 = cellCount_94 + k;
        levelCount_8C = levelCount_8C + 1;
        size >>= 1;
        k *= 4;
    }
    cells_90 = (TObCell*)new_5F8F60(cellCount_94 * 12);
    memset(cells_90, 0, cellCount_94 * 12);
    int base = 0;
    k = 1;
    for (i = 0; i < levelCount_8C; i++) {
        levels_118[i].idx_0 = i;
        levels_118[i].shift_4 = levelCount_8C - i + 2;
        levels_118[i].size_8 = full >> i;
        levels_118[i].base_C = base;
        levels_118[i].cells_10 = &cells_90[base];
        base += k;
        k <<= 2;
    }
    for (i = levelCount_8C; i < 8; i++) {
        levels_118[i].idx_0 = -1;
        levels_118[i].shift_4 = -1;
        levels_118[i].size_8 = 0;
        levels_118[i].base_C = -1;
        levels_118[i].cells_10 = 0;
    }
    for (i = 0; i < 32; i++) {
        int lv = levelCount_8C - 1;
        for (int t = i; t > 0; t >>= 1)
            lv--;
        if (lv < 0)
            lv = -1;
        levelOf_98[i] = lv;
    }
    field_1CC = 16;
    field_1C8 = new_5F8F60(field_1CC * 16);
    memset(field_1C8, 0, field_1CC * 16);
    helper_1B8 = new TObHelper(this);
    inited_0 = 1;
    for (i = 0; i < 4; i++)
        spare_200[i] = pool_1C4->Alloc_49F410();
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49B4D0 — release spare nodes, grids, pool, helper and cells; reset; free
// the scratch buffers.
// The cell loop goes through `cp`, a named field pointer (symbol id 5): it puts
// the cells base first, the original [cells + off] SIB order (docs/matching.md,
// "SIB base/index order").
MATCH_FUNC(0x49B4D0)
char RGE_Object_Manager::Free_49B4D0()
{
    int i;
    for (i = 0; i < 4; i++)
        pool_1C4->Insert_49F480(spare_200[i]);
    if (tiles_18)
        free_5F90B0(tiles_18);
    if (rows_1C)
        free_5F90B0(rows_1C);
    TObPool* pool = pool_1C4;
    if (pool) {
        pool->Dtor_49F2A0();
        free_5F90B0(pool);
    }
    if (field_1C8)
        free_5F90B0(field_1C8);
    TObHelper* h = helper_1B8;
    if (h) {
        h->Dtor_494390();
        free_5F90B0(h);
    }
    TObCell** cp = &cells_90;
    for (i = 0; i < cellCount_94; i++) {
        free_5F90B0((*cp)[i].items_0);
        (*cp)[i].items_0 = 0;
    }
    if (cells_90)
        free_5F90B0(cells_90);
    Reset_49B060();
    for (i = 0; i < 8; i++) {
        free_5F90B0(bufA_28[i]);
        bufA_28[i] = 0;
        free_5F90B0(bufB_48[i]);
        bufB_48[i] = 0;
        count_68[i] = 0;
    }
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49B5E0 — refresh the low byte of every tile word from the map terrain's
// obstruction class (0x653360 table).
MATCH_FUNC(0x49B5E0)
char RGE_Object_Manager::Terrain_49B5E0()
{
    RGE_Map* map = world_4->map_34;
    for (int y = 0; y < height_C; y++) {
        TObTile* t = ((TObTile**)map->rows)[y];
        int* row = rows_1C[y];
        for (int x = 0; x < width_8; x++)
            row[x] = (row[x] & 0xFFFFFF00) | g_653360[t[x].terrain_05];
    }
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49B660 — add/refresh a unit's obstruction: class 1/2 stamp its footprint
// tiles; class >= 2 (re)files its node in the quadtree cell of its footprint
// and records the shape (2 solid square, 3 square, 5 circle).
MATCH_FUNC(0x49B660)
char RGE_Object_Manager::Add_49B660(TObUnit* u)
{
    RGE_Master_Static_Object* t = u->type_8;
    TObNode* n = u->node_50;
    int cls = t->obstruction_type_a1;
    int kind = t->obstruction_class_a2;
    if (cls <= 0)
        return 0;
    if (kind <= 0)
        return 0;
    if (cls <= 2) {
        Fill_49C0B0((int)(u->x_38 - t->radius_x_34), (int)(u->y_3C - t->radius_y_38),
                    (int)(u->x_38 + t->radius_x_34) - 1, (int)(t->radius_y_38 + u->y_3C) - 1,
                    kind, u->owner_C->player_id, u);
        if (cls == 1)
            return 1;
    }
    int oldCell;
    int oldIdx;
    if (n == 0) {
        n = (TObNode*)pool_1C4->Alloc_49F410();
        u->node_50 = n;
        oldCell = -1;
        n->f6 = 1;
        n->unit_8 = u;
        n->f5 = 0;
        n->kind_07 = 0;
        n->next_C = 0;
        oldIdx = -1;
        n->id_18 = u->id_4;
        n->cls_4 = 0;
    } else {
        oldCell = n->cell_10;
        oldIdx = n->idx_14;
    }
    t = u->type_8;
    float fx0 = u->x_38 - t->radius_x_34;
    float fx1 = u->x_38 + t->radius_x_34;
    float fy0 = u->y_3C - t->radius_y_38;
    float fy1 = t->radius_y_38 + u->y_3C;
    int x0 = (int)fx0;
    int y0 = (int)fy0;
    int x1 = (int)(fx1 - 0.000001f);
    int y1 = (int)(fy1 - 0.000001f);
    int cell = CellOf4(x0, y0, x1, y1);
    int idx;
    if (cell != oldCell) {
        if (oldCell >= 0) {
            TObCell* o = &cells_90[oldCell];
            if (oldIdx + 1 < o->count_4) {
                o->items_0[oldIdx] = o->items_0[o->count_4 - 1];
                o->items_0[oldIdx]->idx_14 = oldIdx;
            }
            o->count_4--;
        }
        TObCell* c = &cells_90[cell];
        if (c->count_4 >= c->cap_8) {
            c->cap_8 += 16;
            TObNode** p = (TObNode**)new_5F8F60(c->cap_8 * 4);
            if (c->items_0) {
                if (c->count_4 > 0)
                    memcpy(p, c->items_0, c->count_4 * 4);
                free_5F90B0(c->items_0);
            }
            c->items_0 = p;
        }
        idx = c->count_4++;
        c->items_0[idx] = n;
    } else {
        idx = oldIdx;
    }
    if (n->cls_4 != cls) {
        if (cls == 2 || cls == 3) {
            n->c1C = 0;
            n->c1D = 1;
            n->c1E = 2;
            n->c1F = 3;
        } else if (cls == 5) {
            n->c1C = 4;
            n->c1D = 5;
            n->c1E = 6;
            n->c1F = 7;
        }
    }
    n->cls_4 = cls;
    n->cell_10 = cell;
    n->idx_14 = idx;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, g_str_uo_id_d_d_t_d_n_d_p_d_world_653494, n->id_18, u->id_4, cls, cell, idx,
                           g_game_6645c4->world_41C->world_time_10);
    switch (cls) {
    case 5:
        n->shape_0 = 2;
        n->x0_20 = u->x_38;
        n->y0_24 = u->y_3C;
        n->x1_28 = u->type_8->radius_x_34;
        n->y1_2C = n->x1_28 * n->x1_28;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, g_str_circle_x_f_y_f_r_f_r2_f_worl_653454, (double)n->x0_20, (double)n->y0_24,
                               (double)n->x1_28, (double)n->y1_2C, (double)u->x_38, (double)u->y_3C);
        n->fx0_30 = fx0;
        n->fy0_34 = fy0;
        n->fx1_38 = fx1;
        n->fy1_3C = fy1;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, g_str_circle_x1_f_y1_f_x2_f_y2_f_65342C, (double)fx0, (double)fy0,
                               (double)fx1, (double)fy1);
        return 1;
    case 3:
        n->x0_20 = fx0;
        n->shape_0 = 2;
        n->y0_24 = fy0;
        n->x1_28 = fx1;
        n->y1_2C = fy1;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, g_str_square_x1_f_y1_f_x2_f_y2_f_w_6533EC, (double)fx0, (double)fy0,
                               (double)fx1, (double)fy1, (double)u->x_38, (double)u->y_3C);
        return 1;
    case 2:
        n->x0_20 = fx0;
        n->shape_0 = 3;
        n->y0_24 = fy0;
        n->x1_28 = fx1;
        n->y1_2C = fy1;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, g_str_solid_square_x1_f_y1_f_x2_f_6533A4, (double)fx0, (double)fy0,
                               (double)fx1, (double)fy1, (double)u->x_38, (double)u->y_3C);
        return 1;
    default:
        return 0;
    }
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49BBB0 — remove a unit's obstruction: class 1/2 clear its footprint tiles,
// class >= 2 unlink its quadtree node (logging when enabled).
MATCH_FUNC(0x49BBB0)
char RGE_Object_Manager::Remove_49BBB0(TObUnit* u)
{
    int cls = u->type_8->obstruction_type_a1;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, g_str_roo_6534E8);   // "ROO "
    if (cls <= 0)
        return 0;
    if (cls <= 2) {
        RGE_Master_Static_Object* t = u->type_8;
        int y1 = (int)(t->radius_y_38 + u->y_3C) - 1;
        int x1 = (int)(t->radius_x_34 + u->x_38) - 1;
        int y0 = (int)(u->y_3C - t->radius_y_38);
        int x0 = (int)(u->x_38 - t->radius_x_34);
        Clear_49C140(x0, y0, x1, y1, u);
        if (cls == 1)
            return 1;
    }
    TObNode* node = u->node_50;
    if (node == 0)
        return 0;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, g_str_id_d_d_t_d_world_time_d_6534C4, node->id_18, u->id_4, cls,
                           g_game_6645c4->world_41C->world_time_10);
    Unlink_49C210(node);
    u->node_50 = 0;
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49BCA0 — stdcall: or the high flag bits into the +0x06 byte of the
// object's +0x50 obstruction node (low nibble kept); returns the node.
MATCH_FUNC(0x49BCA0)
int __stdcall sub_49BCA0(int a1, char a2)
{
    int result = *(int*)(a1 + 80);
    if (result)
        *(unsigned char*)(result + 6) =
            (unsigned char)(a2 | (*(unsigned char*)(result + 6) & 0xF));
    return result;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49BCC0 — drop every marked tile node: toggle its tile's 0x80 bit back,
// unlink it from its cell and free it.
MATCH_FUNC(0x49BCC0)
void RGE_Object_Manager::ClearMarks_49BCC0()
{
    TObNode* p = marked_1F8;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, g_str_rto_653500);
    while (p) {
        unsigned int id = p->id_18;
        rows_1C[id & 0xFF][(id >> 8) & 0xFF] ^= 0x80;
        TObNode* next = p->next_C;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, g_str_del_id_d_6534F0, p->id_18);
        Unlink_49C210(p);
        field_20--;
        p = next;
    }
    marked_1F8 = 0;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, g_str_x_652D84);
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49BD80 — mark one tile: toggle its 0x80 bit and add a 1x1 box node to
// the quadtree and the marked list.
MATCH_FUNC(0x49BD80)
void RGE_Object_Manager::Mark_49BD80(int x, int y)
{
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, g_str_ato_x_d_y_d_653508, x, y);
    rows_1C[y][x] ^= 0x80;
    TObNode* n = (TObNode*)pool_1C4->Alloc_49F410();
    field_20++;
    n->f6 = 1;
    n->unit_8 = 0;
    n->f5 = 0;
    float fx = (float)x;
    n->kind_07 = 0;
    n->next_C = marked_1F8;
    n->x0_20 = fx;
    float fy = (float)y;
    n->y0_24 = fy;
    n->c1C = 0;
    n->id_18 = ((x | 0xFFFC0000) << 8) | y;
    n->cls_4 = 3;
    n->c1D = 1;
    n->c1E = 2;
    n->x1_28 = fx + 1.0f;
    n->c1F = 3;
    n->shape_0 = 2;
    n->y1_2C = fy + 1.0f;
    TRect r;
    r.left = x;
    r.top = y;
    r.right = x;
    r.bottom = y;
    int cell = CellOf(r);
    TObCell* c = &cells_90[cell];
    if (c->count_4 >= c->cap_8) {
        c->cap_8 += 16;
        TObNode** p = (TObNode**)new_5F8F60(c->cap_8 * 4);
        if (c->items_0) {
            if (c->count_4 > 0)
                memcpy(p, c->items_0, c->count_4 * 4);
            free_5F90B0(c->items_0);
        }
        c->items_0 = p;
    }
    int idx = c->count_4++;
    c->items_0[idx] = n;
    n->cell_10 = cell;
    n->idx_14 = idx;
    marked_1F8 = n;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49BF00 — mark every tile of the (margin-grown) rect whose word has none
// of the mask bits (mask & 0x7F | 0x80).
MATCH_FUNC(0x49BF00)
char RGE_Object_Manager::MarkRect_49BF00(float x0, float y0, float x1, float y1, int mask)
{
    mask = (mask & 0x7F) | 0x80;
    float minx = x0 < x1 ? x0 : x1;
    float miny = y0 < y1 ? y0 : y1;
    float maxx = x0 > x1 ? x0 : x1;
    float maxy = y0 > y1 ? y0 : y1;
    if (useMargin_1EA) {
        minx -= margin_1EC;
        miny -= margin_1EC;
        maxx += margin_1EC;
        maxy += margin_1EC;
    }
    int ix0 = (int)minx;
    if (ix0 < 0)
        ix0 = 0;
    int ix1 = (int)maxx;
    if (ix1 >= width_8)
        ix1 = width_8 - 1;
    int iy0 = (int)miny;
    if (iy0 < 0)
        iy0 = 0;
    int iy1 = (int)maxy;
    if (iy1 >= height_C)
        iy1 = height_C - 1;
    for (int y = iy0; y <= iy1; y++)
        for (int x = ix0; x <= ix1; x++)
            if (!(rows_1C[y][x] & mask))
                Mark_49BD80(x, y);
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C070 — OR together the obstruction classes of every terrain whose
// weight is positive.
MATCH_FUNC(0x49C070)
int RGE_Object_Manager::Mask_49C070(float* w)
{
    int mask = 0;
    for (int i = 0; i < 32; i++)
        if (w[i] > 0.0f)
            mask |= g_653360[i];
    return mask;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C0B0 — stamp (kind & 0x3F | owner << 8 | 0x40) << 8 (+0x8000 for kind
// 5) over the tile rect, keeping each low byte; notify the callback.
MATCH_FUNC(0x49C0B0)
char RGE_Object_Manager::Fill_49C0B0(int x0, int y0, int x1, int y1, int kind, int owner, TObUnit* u)
{
    int v = ((kind & 0x3F) | (owner << 8) | 0x40) << 8;
    if (kind == 5)
        v |= 0x8000;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            rows_1C[y][x] = (rows_1C[y][x] & 0xFF) | v;
    if (cb_1F0)
        cb_1F0(cbCtx_1F4, x0, y0, x1, y1);
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C140 — clear the high bytes of every tile word in the rect; notify.
MATCH_FUNC(0x49C140)
char RGE_Object_Manager::Clear_49C140(int x0, int y0, int x1, int y1, TObUnit* u)
{
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            rows_1C[y][x] &= 0xFF;
    if (cb_1F0)
        cb_1F0(cbCtx_1F4, x0, y0, x1, y1);
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C1B0 — store the obstruction callback pointer and its context.
MATCH_FUNC(0x49C1B0)
void RGE_Object_Manager::SetCallback_49C1B0(TObCallback cb, int ctx)
{
    cb_1F0 = cb;
    cbCtx_1F4 = ctx;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C1D0 — unlink every node of the unit's +0x54 chain.
MATCH_FUNC(0x49C1D0)
char RGE_Object_Manager::UnlinkAll_49C1D0(TObUnit* u)
{
    TObNode* p = u->node_54;
    if (p) {
        do {
            TObNode* next = p->next_C;
            Unlink_49C210(p);
            p = next;
        } while (p);
        u->node_54 = p;
        return 1;
    }
    u->node_54 = 0;
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C210 — unlink a node from its cell (swap-with-last), drop the 0xED
// count, and return it to the pool.
MATCH_FUNC(0x49C210)
void RGE_Object_Manager::Unlink_49C210(TObNode* p)
{
    if (p == 0)
        return;
    int cell = p->cell_10;
    int idx = p->idx_14;
    TObCell* c = &cells_90[cell];
    if (idx + 1 < c->count_4) {
        c->items_0[idx] = c->items_0[c->count_4 - 1];
        c->items_0[idx]->idx_14 = idx;
    }
    c->count_4--;
    if (p->kind_07 == 0xED)
        field_24--;
    pool_1C4->Insert_49F480((TObPoolNode*)p);
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C270 — set the id skip list (enabled only with a list and count > 0).
MATCH_FUNC(0x49C270)
void RGE_Object_Manager::SetSkip_49C270(unsigned char on, int* skip, int count)
{
    if (skip == 0)
        on = 0;
    if (count <= 0)
        on = 0;
    useSkip_1D0 = on;
    if (on) {
        skip_1D8 = skip;
        skipCount_1D4 = count;
    } else {
        skip_1D8 = 0;
        skipCount_1D4 = 0;
    }
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C2C0 — store the hit-list pointer, its count slot and its capacity.
MATCH_FUNC(0x49C2C0)
void RGE_Object_Manager::SetHits_49C2C0(TObHit* hits, int* count, int max)
{
    hits_1DC = hits;
    hitCount_1E0 = count;
    hitMax_1E4 = max;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C2F0 — store the margin flag byte and the margin value.
MATCH_FUNC(0x49C2F0)
void RGE_Object_Manager::SetMargin_49C2F0(unsigned char a, float b)
{
    useMargin_1EA = a;
    margin_1EC = b;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C310 — any-hit query (sibling of Scan_49CF60):
// set the global pick rect, report blocked (1) when the margin-grown rect
// leaves the map, else walk the containing cell up the levels and then
// every overlapping cell of the finer levels; 1 at the first hit.
MATCH_FUNC(0x49C310)
char RGE_Object_Manager::Blocked_49C310(float x0, float y0, float x1, float y1, unsigned int flags, int filter, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    filter_1FC = filter;
    flag_1E8 = ((flags & 0x10) && hits_1DC != 0 && hitMax_1E4 > 0) ? 1 : 0;
    unsigned char point = (flags >> 5) & 1;
    useIds_1E9 = (flags >> 6) & 1;
    if (flag_1E8)
        *hitCount_1E0 = 0;
    g_66E830 = x0;
    g_66E834 = y0;
    if (point) {
        g_66E838 = x0;
        g_66E83C = y0;
        g_66E824 = x0;
        g_66E820 = x0;
        g_66E82C = y0;
        g_66E828 = y0;
    } else {
        g_66E838 = x1;
        g_66E83C = y1;
        g_66E824 = (x0 < x1) ? x0 : x1;
        g_66E820 = (x0 > x1) ? x0 : x1;
        g_66E82C = (y0 < y1) ? y0 : y1;
        g_66E828 = (y0 > y1) ? y0 : y1;
    }
    float lx, ly, hx, hy;
    if (useMargin_1EA) {
        lx = g_66E824 - margin_1EC;
        ly = g_66E82C - margin_1EC;
        hx = g_66E820 + margin_1EC;
        hy = g_66E828 + margin_1EC;
    } else {
        lx = g_66E824;
        ly = g_66E82C;
        hx = g_66E820;
        hy = g_66E828;
    }
    int ix0 = (int)lx;
    int iy0 = (int)ly;
    int ix1 = (int)hx;
    int iy1 = (int)hy;
    if (lx < 0.0f || ly < 0.0f || (float)width_8 < hx || (float)height_C < hy)
        return 1;
    if (ix0 < 0)
        ix0 = 0;
    if (iy0 < 0)
        iy0 = 0;
    if (ix1 > width_8)
        ix1 = width_8;
    if (iy1 > height_C)
        iy1 = height_C;
    int* ly_ = &levelOf_98[(iy1 ^ iy0) >> 3];
    int* lx_ = &levelOf_98[(ix1 ^ ix0) >> 3];
    int lv = ObMin(*lx_, *ly_);
    int sx = ix0 >> levels_118[lv].shift_4;
    int sy = iy0 >> levels_118[lv].shift_4;
    for (; lv >= 0; lv--) {
        int cell = (sy << levels_118[lv].idx_0) + sx + levels_118[lv].base_C;
        if (cells_90[cell].count_4 != 0) {
            char hit;
            if (!point)
                hit = Any_49C760(cell, flags, ids, nids);
            else
                hit = AnyPoint_49C960(cell, flags, ids, nids);
            if (hit)
                return 1;
        }
        sx >>= 1;
        sy >>= 1;
    }
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    for (lv++; lv < levelCount_8C; lv++) {
        TObLevel* l = &levels_118[lv];
        int x0s = ix0 >> l->shift_4;
        int x1s = ix1 >> l->shift_4;
        int y1s = iy1 >> l->shift_4;
        for (int y = iy0 >> l->shift_4; y <= y1s; y++) {
            for (int x = x0s; x <= x1s; x++) {
                int cell = (y << l->idx_0) + x + l->base_C;
                if (cells_90[cell].count_4 != 0) {
                    char hit;
                    if (!point)
                        hit = Any_49C760(cell, flags, ids, nids);
                    else
                        hit = AnyPoint_49C960(cell, flags, ids, nids);
                    if (hit)
                        return 1;
                }
            }
        }
    }
    return 0;
#else
    (void)x0; (void)y0; (void)x1; (void)y1; (void)flags; (void)filter; (void)ids; (void)nids;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C760 — any-hit sibling of Collect_49D460: returns 1 at the first
// selectable item of grid row `row` that overlaps the global pick rect.
MATCH_FUNC(0x49C760)
char RGE_Object_Manager::Any_49C760(int row, unsigned int a2, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    TObCell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        TObNode* it = cell->items_0[i];
        if (!(it->f6 & 1))
            continue;
        if (this->useIds_1E9 && (it->f6 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->c1E];
        g_66E814 = it->v_20[it->c1C];
        g_66E818 = it->v_20[it->c1F];
        g_66E81C = it->v_20[it->c1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->unit_8 != 0 &&
            ((RGE_Static_Object*)it->unit_8)->Slot_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->cls_4;
        if (kind == 2 || kind == 3)
            ok = this->HitSegmentAny_49DEC0(it);
        else if (kind == 5)
            ok = this->HitBoxAny_49E5A0(it);
        else
            continue;
        if (ok)
            return 1;
    }
    return 0;
#else
    (void)row; (void)a2; (void)ids; (void)nids;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49C960 — point-query sibling of Any_49C760: 1 at the first selectable
// item of grid row `row` whose (margin-grown) box contains the global pick
// point; no shape test.
MATCH_FUNC(0x49C960)
char RGE_Object_Manager::AnyPoint_49C960(int row, unsigned int a2, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    TObCell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        TObNode* it = cell->items_0[i];
        if (!(it->f6 & 1))
            continue;
        if (this->useIds_1E9 && (it->f6 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        if (this->useMargin_1EA) {
            g_66E810 = it->v_20[it->c1E] + this->margin_1EC;
            g_66E814 = it->v_20[it->c1C] - this->margin_1EC;
            g_66E818 = it->v_20[it->c1F] + this->margin_1EC;
            g_66E81C = it->v_20[it->c1D] - this->margin_1EC;
        } else {
            g_66E810 = it->v_20[it->c1E];
            g_66E814 = it->v_20[it->c1C];
            g_66E818 = it->v_20[it->c1F];
            g_66E81C = it->v_20[it->c1D];
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->unit_8 != 0 &&
            ((RGE_Static_Object*)it->unit_8)->Slot_2E0(this->filter_1FC))
            continue;
        return 1;
    }
    return 0;
#else
    (void)row; (void)a2; (void)ids; (void)nids;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49CB40 — map-edge hits for a pick rect that leaves the map: for each
// crossed edge (x0 < 0, y0 < 0, x1 > width, y1 > height) intersect the segment
// with that edge line (0x49CEE0), fill the edge's spare item (+0x200..+0x20C:
// kind 3, 1x1 box at the integer crossing, id (x|0xFFFCFF00)<<8|y) and
// append it to out[*n], stopping once *n reaches max.
MATCH_FUNC(0x49CB40)
void RGE_Object_Manager::Edge_49CB40(float x0, float y0, float x1, float y1, int* n, TObNode** out, int max)
{
    float ox, oy;
    int ix, iy;
    if (x0 < 0.0f) {
        Intersect_49CEE0(x0, y0, x1, y1, 0.0f, 0.0f, 0.0f, fheight_14, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        TObNode* it = (TObNode*)spare_200[0];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->f6 = 1;
        it->unit_8 = 0;
        it->f5 = 0;
        it->kind_07 = 0xED;
        it->next_C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->cls_4 = 3;
        it->c1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->c1D = 1;
        it->c1E = 2;
        it->c1F = 3;
        it->shape_0 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return;
    }
    if (y0 < 0.0f) {
        Intersect_49CEE0(x0, y0, x1, y1, 0.0f, 0.0f, fheight_14, 0.0f, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        TObNode* it = (TObNode*)spare_200[1];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->f6 = 1;
        it->unit_8 = 0;
        it->f5 = 0;
        it->kind_07 = 0xED;
        it->next_C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->cls_4 = 3;
        it->c1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->c1D = 1;
        it->c1E = 2;
        it->c1F = 3;
        it->shape_0 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return;
    }
    if (x1 > fwidth_10) {
        Intersect_49CEE0(x0, y0, x1, y1, fwidth_10, 0.0f, fwidth_10, fheight_14, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        TObNode* it = (TObNode*)spare_200[2];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->f6 = 1;
        it->unit_8 = 0;
        it->f5 = 0;
        it->kind_07 = 0xED;
        it->next_C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->cls_4 = 3;
        it->c1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->c1D = 1;
        it->c1E = 2;
        it->c1F = 3;
        it->shape_0 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return;
    }
    if (y1 > fheight_14) {
        Intersect_49CEE0(x0, y0, x1, y1, 0.0f, fheight_14, fwidth_10, fheight_14, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        TObNode* it = (TObNode*)spare_200[3];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->f6 = 1;
        it->unit_8 = 0;
        it->f5 = 0;
        it->kind_07 = 0xED;
        it->next_C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->cls_4 = 3;
        it->c1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->c1D = 1;
        it->c1E = 2;
        it->c1F = 3;
        it->shape_0 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
    }
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49CEE0 — intersection of the line (x1,y1)-(x2,y2) with the line
// (x3,y3)-(x4,y4), written to *ox/*oy (no parallel check).
// t is a double: it stays on the x87 stack through both non-destructive uses
// (fld mem; fmul st(1)) and is popped at the end.
MATCH_FUNC(0x49CEE0)
void __cdecl Intersect_49CEE0(float x1, float y1, float x2, float y2,
                              float x3, float y3, float x4, float y4, float* ox, float* oy)
{
    float dx34 = x4 - x3;
    float dy34 = y4 - y3;
    float dx12 = x2 - x1;
    float dy12 = y2 - y1;
    double t = ((y1 - y3) * dx34 - (x1 - x3) * dy34) / (dx12 * dy34 - dy12 * dx34);
    *ox = (float)(dx12 * t + x1);
    *oy = (float)(dy12 * t + y1);
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49CF60 — grid pick: sets the global pick rect (0x66E820..0x66E83C) from
// (x0,y0)-(x1,y1) (flags 0x20 = point query), walks the containing cell up
// the levels, then every overlapping cell of the finer levels, collecting
// hits into out[*n] via Collect_49D460 / CollectPoint_49E8D0.
// Collect/CollectPoint get `flags` as their second argument (the original
// pushes the flags home, not iy0). One function-scope x/y pair serves as the
// level-walk shift pair and the inner loop counters (shared frame slots,
// ranked ahead of ix0/iy0); prologue order and ObMin follow Blocked_49C310.
MATCH_FUNC(0x49CF60)
char RGE_Object_Manager::Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, TObNode** out, int max, int filter, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    this->filter_1FC = filter;
    this->flag_1E8 = ((flags & 0x10) && this->hits_1DC != 0 && this->hitMax_1E4 > 0) ? 1 : 0;
    unsigned char point = (flags >> 5) & 1;
    this->useIds_1E9 = (flags >> 6) & 1;
    *n = 0;
    if (this->flag_1E8)
        *this->hitCount_1E0 = 0;
    g_66E830 = x0;
    g_66E834 = y0;
    if (point) {
        g_66E838 = x0;
        g_66E83C = y0;
        g_66E824 = x0;
        g_66E820 = x0;
        g_66E82C = y0;
        g_66E828 = y0;
    } else {
        g_66E838 = x1;
        g_66E83C = y1;
        g_66E824 = (x0 < x1) ? x0 : x1;
        g_66E820 = x0 > x1 ? x0 : x1;
        g_66E82C = (y0 < y1) ? y0 : y1;
        g_66E828 = (y0 > y1) ? y0 : y1;
    }
    float lx, ly, hx, hy;
    if (this->useMargin_1EA) {
        lx = g_66E824 - this->margin_1EC;
        ly = g_66E82C - this->margin_1EC;
        hx = g_66E820 + this->margin_1EC;
        hy = g_66E828 + this->margin_1EC;
    } else {
        lx = g_66E824;
        ly = g_66E82C;
        hx = g_66E820;
        hy = g_66E828;
    }
    int ix0 = (int)lx;
    int iy0 = (int)ly;
    int ix1 = (int)hx;
    int iy1 = (int)hy;
    if (lx < 0.0f || ly < 0.0f || (float)this->width_8 < hx || (float)this->height_C < hy) {
        this->Edge_49CB40(lx, ly, hx, hy, n, out, max);
        if (*n >= max)
            return 1;
    }
    if (ix0 < 0)
        ix0 = 0;
    if (iy0 < 0)
        iy0 = 0;
    if (ix1 > this->width_8)
        ix1 = this->width_8;
    if (iy1 > this->height_C)
        iy1 = this->height_C;
    int* ly_ = &this->levelOf_98[(iy1 ^ iy0) >> 3];
    int* lx_ = &this->levelOf_98[(ix1 ^ ix0) >> 3];
    int lv = ObMin(*lx_, *ly_);
    int x = ix0 >> this->levels_118[lv].shift_4;
    int y = iy0 >> this->levels_118[lv].shift_4;
    for (; lv >= 0; lv--) {
        int cell = (y << this->levels_118[lv].idx_0) + x + this->levels_118[lv].base_C;
        if (this->cells_90[cell].count_4 != 0) {
            if (!point)
                this->Collect_49D460(cell, flags, n, out, max, ids, nids);
            else
                this->CollectPoint_49E8D0(cell, flags, n, out, max, ids, nids);
            if (*n >= max)
                return 1;
        }
        x >>= 1;
        y >>= 1;
    }
    lv = ObMin(*lx_, *ly_);
    for (lv++; lv < this->levelCount_8C; lv++) {
        TObLevel* l = &this->levels_118[lv];
        int x0s = ix0 >> l->shift_4;
        int x1s = ix1 >> l->shift_4;
        int y1s = iy1 >> l->shift_4;
        for (y = iy0 >> l->shift_4; y <= y1s; y++) {
            for (x = x0s; x <= x1s; x++) {
                int cell = (y << this->levels_118[lv].idx_0) + x + this->levels_118[lv].base_C;
                if (this->cells_90[cell].count_4 != 0) {
                    if (!point)
                        this->Collect_49D460(cell, flags, n, out, max, ids, nids);
                    else
                        this->CollectPoint_49E8D0(cell, flags, n, out, max, ids, nids);
                    if (*n >= max)
                        return 1;
                }
            }
        }
    }
    return 0;
#else
    (void)x0; (void)y0; (void)x1; (void)y1; (void)flags; (void)n; (void)out;
    (void)max; (void)filter; (void)ids; (void)nids;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// Collects the selectable items of grid row `row` whose rect overlaps the
// global pick rect at 0x66E810..0x66E82C into out[*n] (up to max).
MATCH_FUNC(0x49D460)
char RGE_Object_Manager::Collect_49D460(int row, int a2, int* n, TObNode** out, int max, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    if (*n >= max)
        return 0;
    TObCell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        TObNode* it = cell->items_0[i];
        if (!(it->f6 & 1))
            continue;
        if (this->useIds_1E9 && (it->f6 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->c1E];
        g_66E814 = it->v_20[it->c1C];
        g_66E818 = it->v_20[it->c1F];
        g_66E81C = it->v_20[it->c1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->unit_8 != 0 &&
            ((RGE_Static_Object*)it->unit_8)->Slot_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->cls_4;
        if (kind == 2 || kind == 3)
            ok = this->HitSegment_49DB10(it);
        else if (kind == 5)
            ok = this->HitBox_49E290(it);
        else
            continue;
        if (ok) {
            out[*n] = it;
            (*n)++;
            if (*n >= max)
                return 1;
        }
    }
    return 1;
#else
    (void)row; (void)a2; (void)n; (void)out; (void)max; (void)ids; (void)nids;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x49D690)
int Ccw_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
{
    float dx1 = p1.x - p0.x;
    float dy1 = p1.y - p0.y;
    float dx2 = p2.x - p0.x;
    float dy2 = p2.y - p0.y;
    if (dx1 * dy2 > dy1 * dx2)
        return 1;
    if (dx1 * dy2 < dy1 * dx2)
        return -1;
    if (dx1 * dx2 < 0.0f || dy1 * dy2 < 0.0f)
        return -1;
    if (dx1 * dx1 + dy1 * dy1 < dx2 * dx2 + dy2 * dy2)
        return 1;
    return 0;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49D770 — append (node, id, point) to the hit list while there is room.
MATCH_FUNC(0x49D770)
char RGE_Object_Manager::AddHit_49D770(TObNode* it, TObPoint* p)
{
    int n = *hitCount_1E0;
    if (n >= hitMax_1E4)
        return 0;
    hits_1DC[n].node_0 = it;
    hits_1DC[n].id_4 = it->id_18;
    hits_1DC[n].pt_8 = *p;
    *hitCount_1E0 = n + 1;
    return 1;
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// Does segment (x1,y1)-(x2,y2) cross the pick line 0x66E830..0x66E83C? When
// flag_1E8 is set, also records the crossing point of the item's line
// (v_20[0..3]) with the pick line via AddHit_49D770.
// WIP: everything but the crossing-point block matches; there the original
// keeps ix/iy/dx/gdx/gdy in memory (dead arg slots) and only dy/t on the x87
// stack, VC6 enregisters more of them here. b12: ix/iy are int-mov copies
// (iy first) into the x1/y1 arg slots; a Pt struct copy reproduces the
// memory copy but at new slots (51 lines); num/den temps, decl order, an
// inline float/Pt helper didn't help.
// w2: assigning ix/iy/dx/dy/gdx/gdy to the dead params x1/y1/x2/y2 instead of
// locals compiles byte-identically to the locals version (no change).
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W10: `double t` (as in 0x49CEE0, which this block is: Intersect(pick line,
// item line)) fixes the t tail (55 -> 52). An inline copy of 0x49CEE0 called
// here gives the same 52; the open part is ix/iy/dx/gdx/gdy living in dead
// arg homes (int-copied ix/iy) in the original. Parenthesised operands: no change.
// WIP: 31 instructions differ (was 36; permute: re-read it->v_20 fields directly and reordered dy/gdx declarations). Left: ix/iy/dx/gdx/gdy memory homes (dead arg slots).
// blk-near 2026-12-18: 1 try + cached guided_search (no improvement), best blk 22 (baseline), no drop.
// Tried splitting dx/gdx/dy/gdy declarations without initializers then separate assignments (22); guided_search 22 -> 22.
// 2026-12-21: the original's memory copies of v_20[1]/v_20[0] (int movs into the dead x1/y1
// homes) are CSE temps, i.e. the inlined Intersect body with x3/y3 bound to the item point. An
// inline float-param Isect copy keeps them on the x87 stack instead (30); an S49D460Pt-param
// inline pushes CcwInline over the inline budget (out-of-line Ccw calls, 243); all-inline
// expression form: 23.
WIP_FUNC(0x49D7E0)
char RGE_Object_Manager::Hit_49D7E0(float x1, float y1, float x2, float y2, TObNode* it)
{
#ifndef MATCHED_NATIVE
    S49D460Pt p;
    p.x = 0.0f;
    p.y = 0.0f;
    char hit = SegsCross_49D7E0(S49D460Pt(g_66E838, g_66E83C), S49D460Pt(g_66E830, g_66E834),
                                S49D460Pt(x2, y2), S49D460Pt(x1, y1));
    if (hit) {
        if (this->flag_1E8) {
            float dx = it->v_20[2] - it->v_20[0];
            float gdx = g_66E838 - g_66E830;
            float dy = it->v_20[3] - it->v_20[1];
            float gdy = g_66E83C - g_66E834;
            double t = ((g_66E834 - it->v_20[1]) * dx - (g_66E830 - it->v_20[0]) * dy) / (gdx * dy - gdy * dx);
            p.x = (float)(gdx * t + g_66E830);
            p.y = (float)(gdy * t + g_66E834);
            this->AddHit_49D770(it, (TObPoint*)&p);
        }
    }
    return hit;
#else
    (void)x1; (void)y1; (void)x2; (void)y2; (void)it;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49DB10 — does the pick line cross item `it`'s segment box (v_20 end
// points, grown by margin_1EC when useMargin_1EA): the four box edges
// through Hit_49D7E0 (all tested), else either pick end point inside the
// normalised box.
// Parenthesised ternary arms move the picked value through the FPU;
// min = `a < (double)b`, maxy = `b < (double)a`, and `(v[3]) + margin` keeps
// the original's fld v / fadd margin order (a no-op node flips the commutative add).
MATCH_FUNC(0x49DB10)
char RGE_Object_Manager::HitSegment_49DB10(TObNode* it)
{
#ifndef MATCHED_NATIVE
    char hit = 0;
    float minx = it->v_20[0] < (double)it->v_20[2] ? (it->v_20[0]) : (it->v_20[2]);
    float maxx = it->v_20[0] > it->v_20[2] ? (it->v_20[0]) : (it->v_20[2]);
    float miny = it->v_20[1] < (double)it->v_20[3] ? (it->v_20[1]) : (it->v_20[3]);
    float maxy = it->v_20[3] < (double)it->v_20[1] ? (it->v_20[1]) : (it->v_20[3]);
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], (it->v_20[3]) + margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], (it->v_20[3]) + margin_1EC,
                       it->v_20[0] - margin_1EC, (it->v_20[3]) + margin_1EC, it))
            hit = 1;
        if (!Hit_49D7E0(it->v_20[0] - margin_1EC, (it->v_20[3]) + margin_1EC,
                        it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC, it)) {
            if (!hit) {
                float x0 = minx - margin_1EC;
                float y0 = miny - margin_1EC;
                float x1 = maxx + margin_1EC;
                float y1 = maxy + margin_1EC;
                if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
                    (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
                    return 1;
            }
        } else
            hit = 1;
    } else {
        if (Hit_49D7E0(it->v_20[0], it->v_20[1], it->v_20[2], it->v_20[1], it))
            hit = 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[1], it->v_20[2], it->v_20[3], it))
            hit = 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[3], it->v_20[0], it->v_20[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->v_20[0], it->v_20[3], it->v_20[0], it->v_20[1], it)) {
            if (!hit) {
                if ((g_66E830 >= minx && g_66E830 <= maxx && g_66E834 >= miny && g_66E834 <= maxy) ||
                    (g_66E838 >= minx && g_66E838 <= maxx && g_66E83C >= miny && g_66E83C <= maxy))
                    return 1;
            }
        } else
            hit = 1;
    }
    return hit;
#else
    (void)it;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49DEC0 — 0x49DB10 that stops at the first crossing edge.
// Same min/max and `(v[3]) + margin` spellings as 0x49DB10.
MATCH_FUNC(0x49DEC0)
char RGE_Object_Manager::HitSegmentAny_49DEC0(TObNode* it)
{
#ifndef MATCHED_NATIVE
    float minx = it->v_20[0] < (double)it->v_20[2] ? (it->v_20[0]) : (it->v_20[2]);
    float maxx = it->v_20[0] > it->v_20[2] ? (it->v_20[0]) : (it->v_20[2]);
    float miny = it->v_20[1] < (double)it->v_20[3] ? (it->v_20[1]) : (it->v_20[3]);
    float maxy = it->v_20[3] < (double)it->v_20[1] ? (it->v_20[1]) : (it->v_20[3]);
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC, it))
            return 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], (it->v_20[3]) + margin_1EC, it))
            return 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], (it->v_20[3]) + margin_1EC,
                       it->v_20[0] - margin_1EC, (it->v_20[3]) + margin_1EC, it))
            return 1;
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, (it->v_20[3]) + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC, it))
            return 1;
        float x0 = minx - margin_1EC;
        float y0 = miny - margin_1EC;
        float x1 = maxx + margin_1EC;
        float y1 = maxy + margin_1EC;
        if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
            (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
            return 1;
    } else {
        if (Hit_49D7E0(it->v_20[0], it->v_20[1], it->v_20[2], it->v_20[1], it))
            return 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[1], it->v_20[2], it->v_20[3], it))
            return 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[3], it->v_20[0], it->v_20[3], it))
            return 1;
        if (Hit_49D7E0(it->v_20[0], it->v_20[3], it->v_20[0], it->v_20[1], it))
            return 1;
        if ((g_66E830 >= minx && g_66E830 <= maxx && g_66E834 >= miny && g_66E834 <= maxy) ||
            (g_66E838 >= minx && g_66E838 <= maxx && g_66E83C >= miny && g_66E83C <= maxy))
            return 1;
    }
    return 0;
#else
    (void)it;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49E290 — does the pick line cross item `it`'s box (+0x30..+0x3C, grown
// by margin_1EC when useMargin_1EA): its four edges through Hit_49D7E0
// (all four tested), else either pick end point inside the box. The
// inverted fourth test keeps the shared `hit = 1` tail at the end; the
// end-point tests are one || (first success jumps past the second).
MATCH_FUNC(0x49E290)
char RGE_Object_Manager::HitBox_49E290(TObNode* it)
{
#ifndef MATCHED_NATIVE
    char hit = 0;
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->fx0_30 - margin_1EC, it->fy0_34 - margin_1EC,
                       it->fx1_38 + margin_1EC, it->fy0_34 - margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(it->fx1_38 + margin_1EC, it->fy0_34 - margin_1EC,
                       it->fx1_38 + margin_1EC, margin_1EC + it->fy1_3C, it))
            hit = 1;
        if (Hit_49D7E0(it->fx1_38 + margin_1EC, margin_1EC + it->fy1_3C,
                       it->fx0_30 - margin_1EC, margin_1EC + it->fy1_3C, it))
            hit = 1;
        if (!Hit_49D7E0(it->fx0_30 - margin_1EC, margin_1EC + it->fy1_3C,
                        it->fx0_30 - margin_1EC, it->fy0_34 - margin_1EC, it)) {
            if (!hit) {
                float x0 = it->fx0_30 - margin_1EC;
                float y0 = it->fy0_34 - margin_1EC;
                float x1 = it->fx1_38 + margin_1EC;
                float y1 = margin_1EC + it->fy1_3C;
                if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
                    (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
                    return 1;
            }
        } else
            hit = 1;
    } else {
        if (Hit_49D7E0(it->fx0_30, it->fy0_34, it->fx1_38, it->fy0_34, it))
            hit = 1;
        if (Hit_49D7E0(it->fx1_38, it->fy0_34, it->fx1_38, it->fy1_3C, it))
            hit = 1;
        if (Hit_49D7E0(it->fx1_38, it->fy1_3C, it->fx0_30, it->fy1_3C, it))
            hit = 1;
        if (!Hit_49D7E0(it->fx0_30, it->fy1_3C, it->fx0_30, it->fy0_34, it)) {
            if (!hit) {
                if ((g_66E830 >= it->fx0_30 && g_66E830 <= it->fx1_38 &&
                     g_66E834 >= it->fy0_34 && g_66E834 <= it->fy1_3C) ||
                    (g_66E838 >= it->fx0_30 && g_66E838 <= it->fx1_38 &&
                     g_66E83C >= it->fy0_34 && g_66E83C <= it->fy1_3C))
                    return 1;
            }
        } else
            hit = 1;
    }
    return hit;
#else
    (void)it;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49E5A0 — 0x49E290 that stops at the first crossing edge.
MATCH_FUNC(0x49E5A0)
char RGE_Object_Manager::HitBoxAny_49E5A0(TObNode* it)
{
#ifndef MATCHED_NATIVE
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->fx0_30 - margin_1EC, it->fy0_34 - margin_1EC,
                       it->fx1_38 + margin_1EC, it->fy0_34 - margin_1EC, it))
            return 1;
        if (Hit_49D7E0(it->fx1_38 + margin_1EC, it->fy0_34 - margin_1EC,
                       it->fx1_38 + margin_1EC, margin_1EC + it->fy1_3C, it))
            return 1;
        if (Hit_49D7E0(it->fx1_38 + margin_1EC, margin_1EC + it->fy1_3C,
                       it->fx0_30 - margin_1EC, margin_1EC + it->fy1_3C, it))
            return 1;
        if (Hit_49D7E0(it->fx0_30 - margin_1EC, margin_1EC + it->fy1_3C,
                       it->fx0_30 - margin_1EC, it->fy0_34 - margin_1EC, it))
            return 1;
        float x0 = it->fx0_30 - margin_1EC;
        float y0 = it->fy0_34 - margin_1EC;
        float x1 = it->fx1_38 + margin_1EC;
        float y1 = margin_1EC + it->fy1_3C;
        if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
            (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
            return 1;
    } else {
        if (Hit_49D7E0(it->fx0_30, it->fy0_34, it->fx1_38, it->fy0_34, it))
            return 1;
        if (Hit_49D7E0(it->fx1_38, it->fy0_34, it->fx1_38, it->fy1_3C, it))
            return 1;
        if (Hit_49D7E0(it->fx1_38, it->fy1_3C, it->fx0_30, it->fy1_3C, it))
            return 1;
        if (Hit_49D7E0(it->fx0_30, it->fy1_3C, it->fx0_30, it->fy0_34, it))
            return 1;
        if ((g_66E830 >= it->fx0_30 && g_66E830 <= it->fx1_38 &&
             g_66E834 >= it->fy0_34 && g_66E834 <= it->fy1_3C) ||
            (g_66E838 >= it->fx0_30 && g_66E838 <= it->fx1_38 &&
             g_66E83C >= it->fy0_34 && g_66E83C <= it->fy1_3C))
            return 1;
    }
    return 0;
#else
    (void)it;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// 0x49E8D0 — point-query sibling of RGE_Object_Manager::Collect_49D460: every
// selectable node of the cell whose (margin-grown) box holds the global pick
// rect goes into out[*n] (up to max), no shape test.
MATCH_FUNC(0x49E8D0)
char RGE_Object_Manager::CollectPoint_49E8D0(int cell, int a2, int* n, TObNode** out, int max, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    if (*n >= max)
        return 0;
    TObCell* c = &cells_90[cell];
    for (int i = 0; i < c->count_4; i++) {
        TObNode* it = c->items_0[i];
        if (!(it->f6 & 1))
            continue;
        if (useIds_1E9 && (it->f6 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        if (useMargin_1EA) {
            g_66E810 = it->v_20[it->c1E] + margin_1EC;
            g_66E814 = it->v_20[it->c1C] - margin_1EC;
            g_66E818 = it->v_20[it->c1F] + margin_1EC;
            g_66E81C = it->v_20[it->c1D] - margin_1EC;
        } else {
            g_66E810 = it->v_20[it->c1E];
            g_66E814 = it->v_20[it->c1C];
            g_66E818 = it->v_20[it->c1F];
            g_66E81C = it->v_20[it->c1D];
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < skipCount_1D4; k++)
                if (skip_1D8[k] == id)
                    break;
            if (k < skipCount_1D4)
                continue;
        }
        if (filter_1FC != -2 && it->unit_8 != 0 &&
            ((RGE_Static_Object*)it->unit_8)->Slot_2E0(filter_1FC))
            continue;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return 1;
    }
    return 1;
#else
    (void)cell; (void)a2; (void)n; (void)out; (void)max; (void)ids; (void)nids;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x49EAE0)
char RGE_Object_Manager::DrawShape_49EAE0(TObNode* s, int key, int color, int id)
{
#ifndef MATCHED_NATIVE
    RGE_Map* map = world_4->map_34;
    char ret = 1;
    int x0, y0, x1, y1, x2, y2, x3, y3;
    switch (s->cls_4) {
    case 0:
    case 1:
    case 4:
        ret = 0;
        break;
    case 2:
    case 3:
        map->Project_47D410(s->x0_20, s->y0_24, &x0, &y0, 1);
        map->Project_47D410(s->x0_20, s->y1_2C, &x1, &y1, 1);
        map->Project_47D410(s->x1_28, s->y1_2C, &x2, &y2, 1);
        map->Project_47D410(s->x1_28, s->y0_24, &x3, &y3, 1);
        g_7407b0->Add_5DC8F0(1, key, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, id);
        break;
    case 5: {
        float x = s->x0_20;
        float y = s->y0_24;
        float r = s->x1_28;
        float d = r * 0.7071f;
        TObDrawNode* n;
        if (r < 0.125f) {
            map->Project_47D410(x, y - r, &x0, &y0, 1);
            map->Project_47D410(x + d, y - d, &x1, &y1, 1);
            map->Project_47D410(x + r, y, &x2, &y2, 1);
            map->Project_47D410(x + d, y + d, &x3, &y3, 1);
            n = g_7407b0->Add_5DC8F0(6, key, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, id);
            if (!n) {
                ret = 0;
                break;
            }
            map->Project_47D410(x, y + r, &x0, &y0, 1);
            map->Project_47D410(x - d, y + d, &x1, &y1, 1);
            map->Project_47D410(x - r, y, &x2, &y2, 1);
            map->Project_47D410(x - d, y - d, &x3, &y3, 1);
            n->py_40[0] = x0;
            n->py_40[1] = y0;
            n->py_40[2] = x1;
            n->py_40[3] = y1;
            n->py_40[4] = x2;
            n->py_40[5] = y2;
            n->py_40[6] = x3;
            n->py_40[7] = y3;
            break;
        }
        d = r * 0.5f;
        float b = r * 0.866f;
        n = g_7407b0->Add_5DC8F0(7, key, 0, 0, 0, 0, 0, 0, 0, 0, 0xb, color, id);
        if (!n) {
            ret = 0;
            break;
        }
        map->Project_47D410(x, y - r, &x0, &y0, 1);
        map->Project_47D410(x + d, y - b, &x1, &y1, 1);
        map->Project_47D410(x + b, y - d, &x2, &y2, 1);
        map->Project_47D410(x + r, y, &x3, &y3, 1);
        n->px_30[0] = x0;
        n->py_40[0] = y0;
        n->px_30[1] = x1;
        n->py_40[1] = y1;
        n->px_30[2] = x2;
        n->py_40[2] = y2;
        n->px_30[3] = x3;
        n->py_40[3] = y3;
        map->Project_47D410(x + b, y + d, &x1, &y1, 1);
        map->Project_47D410(x + d, y + b, &x2, &y2, 1);
        map->Project_47D410(x, y + r, &x3, &y3, 1);
        n->px_30[4] = x1;
        n->py_40[4] = y1;
        n->px_30[5] = x2;
        n->py_40[5] = y2;
        n->px_30[6] = x3;
        n->py_40[6] = y3;
        n->n_2D = 6;
        n = g_7407b0->Add_5DC8F0(7, key, 0, 0, 0, 0, 0, 0, 0, 0, 0xb, color, id);
        if (!n) {
            ret = 0;
            break;
        }
        n->px_30[0] = x0;
        n->py_40[0] = y0;
        n->px_30[6] = x3;
        n->py_40[6] = y3;
        map->Project_47D410(x - d, y - b, &x1, &y1, 1);
        map->Project_47D410(x - b, y - d, &x2, &y2, 1);
        map->Project_47D410(x - r, y, &x3, &y3, 1);
        n->px_30[1] = x1;
        n->py_40[1] = y1;
        n->px_30[2] = x2;
        n->py_40[2] = y2;
        n->px_30[3] = x3;
        n->py_40[3] = y3;
        map->Project_47D410(x - b, y + d, &x0, &y0, 1);
        map->Project_47D410(x - d, y + b, &x1, &y1, 1);
        n->px_30[4] = x0;
        n->py_40[4] = y0;
        n->px_30[5] = x1;
        n->py_40[5] = y1;
        n->n_2D = 6;
        break;
    }
    default:
        ret = 0;
        break;
    }
    return ret;
#else
    (void)s; (void)key; (void)color; (void)id;
    return 0;
#endif
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x49F150)
void RGE_Object_Manager::AddLine_49F150(int x0, int y0, int x1, int y1, int color, int list)
{
    int n = count_68[list];
    if (n < 0x3ff) {
        ((TObLine*)bufA_28[list])[n].x0 = x0;
        ((TObLine*)bufA_28[list])[n].y0 = y0;
        ((TObLine*)bufA_28[list])[n].x1 = x1;
        ((TObLine*)bufA_28[list])[n].y1 = y1;
        ((int*)bufB_48[list])[n] = color;
        count_68[list]++;
    }
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
#endif
#pragma intrinsic(memset)
// WIP: only the second call's y1 load is scheduled before `push 0` (original: after);
// tried param-home outputs, an inline map getter, a map local, permute.py.
// W4-03: split/joined sx/sy declarations, int s[4], `false` a5: no change.
// W5-05: sched.sh: our `mov edx,y1` waits 2 cycles on the first call (memory dep);
// the original issues it at call+1. Inline Proj helper, int p[2] arrays, TObLine
// local, param-home outputs, a manager local, reversed decls: no change.
WIP_FUNC(0x49F1C0)
void __stdcall DrawLine_49F1C0(float x0, float y0, float x1, float y1, int color, int list)
{
    int sx0, sy0, sx1, sy1;
    g_object_manager_66db74->world_4->map_34->Project_47D410(x0, y0, &sx0, &sy0, 0);
    g_object_manager_66db74->world_4->map_34->Project_47D410(x1, y1, &sx1, &sy1, 0);
    g_object_manager_66db74->AddLine_49F150(sx0, sy0, sx1, sy1, color, list);
}
#undef TOBHELPER_FIELDS
#pragma function(memset)

MATCH_FUNC(0x49F240)
void RGE_Object_Manager::Zero_49F240(int index)
{
    count_68[index] = 0;
}
