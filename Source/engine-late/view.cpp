// view.cpp: TU289 of the original link order (0x5D1F50-0x5DC3F0), low confidence; name: stem.
// Classes: vt:0x62CC3C nv:0x5D3A00; view (RGE view)
// Assembled by Scripts/tu_move.py from Source/engine-late/C_cluster_5D3A00.cpp, Source/engine-late/C_view.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/engine-late/C_view.cpp
#include "C_view.hpp"
#include "globals.hpp"
#include "ui/C_mouseptr.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_pnl_edit.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "gfx/TDrawArea.hpp"
#include "sim/C_cluster_522EB0.hpp"   // TClipSpan
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "crt/win32_imports.hpp"
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);

// 0x5D1F50 — RGE_View constructor: panel-base ctor 0x4A0270 (EH-protected),
// vtable 0x62CC3C, clear the view state (scroll mirrored to g_scroll_x_77221c/g_scroll_y_772220,
// last cursor -9999.0f, rect -1 via 0x5D40F0), 8-entry +0x36C table
// (calloc 8 x 0x14), clear the hit/level tables. Written as a real ctor whose
// clears sit in an inline Mid ctor (so the EH state store lands late).
#ifndef MATCHED_NATIVE
extern int g_scroll_x_77221c;
extern int g_scroll_y_772220;
class C_view_CtorBase {
public:
    C_view_CtorBase();                // 0x4A0270
    ~C_view_CtorBase();
    int vtbl_00;
};
class C_view_CtorMid : public C_view_CtorBase {
public:
    C_view_CtorMid()
    {
        vtbl_00 = 0x62cc3c;
        area_100 = 0;
        f_104 = 0;
        table_108 = 0;
        world = 0;
        map = 0;
        tile_w = 0;
        tile_h = 0;
        half_h = 0;
        half_w = 0;
        elev_h = 0;
        cols = 0;
        rows = 0;
        org_x = 0;
        org_y = 0;
        centre_sx = 0;
        centre_sy = 0;
        centre_tx = 0;
        centre_ty = 0;
        start_x = 0;
        start_y = 0;
        start_tx = 0;
        start_ty = 0;
        scroll_x = 0;
        scroll_y = 0;
        g_scroll_x_77221c = scroll_x;
        g_scroll_y_772220 = scroll_y;
        last_x = -9999.0f;
        last_y = -9999.0f;
        mode = 0;
        scroll_cache_ok_146 = 0;
        back = 0;
        f_158 = -1;
        white_pen_15c = 0;
        red_pen_160 = 0;
        null_brush_164 = 0;
        water_168 = 0;
        drag_16c = 0;
        drag_x_170 = -1;
        drag_y_174 = -1;
        preview_178 = 0;
        for (int z = 0; z < 4; z++)
            f_17c[z] = 0;
    }
    char pad_4[0xf8 - 0x4];
    int scroll_x;               // +0xF8
    int scroll_y;               // +0xFC
    int area_100;              // +0x100
    int f_104;              // +0x104
    int table_108;              // +0x108
    int world;              // +0x10C
    int map;              // +0x110
    short tile_w;            // +0x114
    short tile_h;            // +0x116
    short half_w;            // +0x118
    short half_h;            // +0x11A
    short elev_h;            // +0x11C
    char pad_11e[0x122 - 0x11e];
    short cols;            // +0x122
    short rows;            // +0x124
    short org_x;            // +0x126
    short org_y;            // +0x128
    short centre_sx;            // +0x12A
    short centre_sy;            // +0x12C
    short centre_tx;            // +0x12E
    short centre_ty;            // +0x130
    short start_x;            // +0x132
    short start_y;            // +0x134
    short start_tx;            // +0x136
    short start_ty;            // +0x138
    char pad_13a[0x13c - 0x13a];
    float last_x;            // +0x13C
    float last_y;            // +0x140
    unsigned char mode;    // +0x144
    char pad_145[0x146 - 0x145];
    unsigned char scroll_cache_ok_146;    // +0x146
    char pad_147[0x158 - 0x147];
    short f_158;            // +0x158
    char pad_15a[0x15c - 0x15a];
    int white_pen_15c;              // +0x15C
    int red_pen_160;              // +0x160
    int null_brush_164;              // +0x164
    int water_168;              // +0x168
    unsigned char drag_16c;    // +0x16C
    char pad_16d[0x170 - 0x16d];
    int drag_x_170;              // +0x170
    int drag_y_174;              // +0x174
    int preview_178;              // +0x178
    int f_17c[4];            // +0x17C..+0x188
    int clip_18c;              // +0x18C
    int clip_span_190;              // +0x190
    int clip_span_194;              // +0x194
    int spans;              // +0x198
    int blk_19c;              // +0x19C
    char pad_1a0[0x2dc - 0x1a0];
    int f_2dc;              // +0x2DC
    int f_2e0;              // +0x2E0
    int buf_x;              // +0x2E4
    int buf_y;              // +0x2E8
    int scroll_blits_2ec;              // +0x2EC
    int scrolls_2f0;              // +0x2F0
    int num_scrolls_2f4;              // +0x2F4
    char pad_2f8[0x2fc - 0x2f8];
    int cur_scroll_2fc;              // +0x2FC
    int scroll_ox_300;              // +0x300
    int scroll_oy_304;              // +0x304
    char pad_308[0x310 - 0x308];
    int hit_pool[5];          // +0x310
    int hit_used[5];          // +0x324
    int back;              // +0x338
    int row_bits_33c;              // +0x33C
    int rows_340;              // +0x340
    int num_rows_344;              // +0x344
    int overlay_348;              // +0x348
    int overlay_34c;              // +0x34C
    int highlight_on_350;              // +0x350
    int highlight_id_354;              // +0x354
    int f_358;              // +0x358
    int f_35c;              // +0x35C
    int f_360;              // +0x360
    int f_364;              // +0x364
    int anims_368;              // +0x368
    void* flash_36c;            // +0x36C
    int num_flash_370;              // +0x370
    int max_flash_374;              // +0x374
    int icm_378[9];          // +0x378
    int templ_39c[17];          // +0x39C
    int filter_3e0[17];          // +0x3E0
    int loq_424[17];          // +0x424
    int light_468[18];          // +0x468
    int pattern_4b0[40];          // +0x4B0
    char pad_550[0x8a4 - 0x550];
    int edge_mask_8a4;              // +0x8A4
    int edge_list_8a8;              // +0x8A8
    int tile_8ac;              // +0x8AC

};
class C_view_Ctor_5D1F50 : public C_view_CtorMid {
public:
    C_view_Ctor_5D1F50();
    void SetRect_5D40F0(int x0, int y0, int x1, int y1);
};
#endif

// 0x5D2230 — RGE_View destructor (vtable 0x62CC3C): release the water shape,
// 0x5D3CC0, the +0x160 pen, unpublish the remap tables and free the loaded
// tables (0x5D2FB0), then the clip spans, span/edge tables, overlays, hit
// pools and the +0x36C table; reset the mouse pointer clip, 0x5DB200, and the
// panel-base cleanup 0x4A03B0 (called explicitly, then again as the automatic
// base dtor). Shadow classes give the automatic vptr store + EH frame.
#ifndef MATCHED_NATIVE
extern int g_remap_dirty_772238;
extern unsigned char** g_icm_tables_771600;
class C_view_DtorBase {
public:
    virtual void Delete_00();
    ~C_view_DtorBase();           // 0x4A03B0
    void Other_4A03B0();          // 0x4A03B0 same body, named
};
class C_view_Dtor_5D2230 : public C_view_DtorBase {
public:
    char pad_04[0x160 - 4];
    void* red_pen_160;                   // +0x160 pen
    char pad_164[4];
    TShape* water_168;           // +0x168
    char pad_16c[0x18c - 0x16c];
    TClipSpan* clip_18c;       // +0x18C
    TClipSpan* clip_span_190;       // +0x190
    TClipSpan* clip_span_194;       // +0x194
    void* spans;                   // +0x198
    void* blk_19c;                   // +0x19C
    char pad_1a0[0x2dc - 0x1a0];
    void* f2dc;                   // +0x2DC
    char pad_2e0[0x2f0 - 0x2e0];
    void* scrolls_2f0;                   // +0x2F0
    char pad_2f4[0x310 - 0x2f4];
    void* hit_pool[5];            // +0x310
    char pad_324[0x340 - 0x324];
    void* rows_340;                   // +0x340
    char pad_344[0x348 - 0x344];
    ViewOverlay* overlay_348;            // +0x348
    ViewOverlay* overlay_34c;            // +0x34C
    char pad_350[0x36c - 0x350];
    void* flash_36c;                   // +0x36C

    ~C_view_Dtor_5D2230();
    void Sub_5D2FB0();
    void Sub_5D3CC0();
    void Sub_5DB200();
};

#endif

// 0x5D25C0 — load DATA\TILEEDGE.DAT (+0x198: 17 tables of 47 {rows, f4}
// span pairs) and DATA\BLKEDGE.DAT (+0x19C: 17 x 47 dwords), turning their
// file offsets into pointers; then the 256-entry +0x1B4 edge-shape index: a
// side bit cancelled by an adjacent corner bit is invalid (-1 at first, then
// the index of the shape with those bits cleared).
extern int __cdecl sub_5FDCD4(char* path, int flags);

// 0x5D28D0 — load the terrain blend data files through a 0x4BEC90 reader:
// VIEW_ICM (9 remap tables, published as g_icm_tables_771600), STEMPLET (17 templates,
// offsets +0x14/+0x18 relocated), FilterMaps, LightMaps, PatternMasks,
// blendomatic (4 modes: size, bit table, 31 optional tiles) and LoqMaps
// (length-prefixed, 0 = none); then the diamond row widths, the edge tables
// (0x5D2DA0) and the scratch tile image over template 0. Any read failure
// stops loading.
// The STEMPLET +0x14/+0x18 fixup goes through field pointers (alias barrier:
// load/add/store twice) and a named sum `v` for the first (puts it in ecx).
// (Separate per-loop counters + the v/tmp row loop fixed the f=edi/i=ebp roles
// and the 25-step down-counter.)
#include "ui/C_cluster_4BEC90.hpp"
struct ViewTemplate {
    char pad_00[0x14];
    int off_14;                   // +0x14 file offset, relocated to a pointer
    int off_18;                   // +0x18
};
class ViewDatFile : public TFileReader {
public:
    ~ViewDatFile();               // 0x4BECB0
};
class ViewTileImage : public TShape {
public:
    ViewTileImage(ViewTemplate* src);   // 0x51E9E0
};
extern int g_remap_dirty_772238;
extern unsigned char** g_icm_tables_771600;

// 0x5D3170 — blend two terrain tiles into dst frame df: per diamond row, take
// tile b's pixel where the blend-mode bit mask (+0x550 mode .bits) shares a
// bit with the edge-shape mask (+0x8A4[edge], low half shifted by shift),
// else tile a's; rows are written as RLE copy runs ended by 0x0F.
// WIP: logic matches; register allocation differs: the original keeps `this`
// in edx and the dst/a/b shape pointers in their arg slots (reloaded every
// row), ours gives dst a callee-saved register (ebx) and this ebp, shifting
// every loop register. Tried a TShapeRow* local, compare/ternary forms;
// Scripts/permute.py --climb 8: no improvement (86 lines).
// W5-14: an `int* rw = row_w_7e0` local frees `this` into edx as in the
// original (lea ebp,[edx+0x7e0]) but rebases arow/brow on rw (117 lines);
// `bits[k] & mask` order: no change.
// WIP: 67 instructions differ (was 70; permute: paren remove mask&0xffff0000 (precedence equivalent), decl reorder pa/out/w/pb). Left: register/scheduling differences.
// blk-near 2026-12-18: guided_search baseline --force no gain (blk 67); no further
// structural edit (register roles/arg-slot reloads documented above).
// 2026-12-21 (wave 4, 67 -> 10): prioscan said `this` 91 -> 94 (or the k pointer temp below 91) gives 24;
// the pixel select as an if/else with a store per arm (not `*out++ = c ? *pa : *pb`) does it (24), then
// the row pointers in the order out, pa, pb, w (24 orders: 10). Left: the scheduling of the row-start
// loads (the original loads a's slot and arow[y] before dst's slp_0c; operand orders are canonical).
// 2026-12-21 (wave 5) MATCH: tile a's SLP base read through an inline accessor at the arow line
// (accessor sweep: the row-start loads then schedule as the original's, 10 -> 0).
static inline char* Slp_5D3170(TShape* e) { return e->slp_0c; }

extern int g_pal_rgb_66c1b0[];

extern unsigned char g_icm_palette_771604[];
extern int g_pal_rgb555_66bdb0[];
extern unsigned char* g_elev_remap_772230;

// 0x5D3A00 — advance the running flashes: a record whose object is gone or
// whose period ran out ends (clearing its bit); otherwise its bit blinks
// with bit 8 of the elapsed time. The clear is written in both arms (VC6
// merges them); one shared clear after the if/else swapped o/d registers.
struct ViewFlash {                // 20 bytes, +0x36C table
    int used;                     // +0x00
    int id;                       // +0x04
    int time;                     // +0x08 start (timeGetTime)
    int ms;                       // +0x0C period
    int kind;                     // +0x10
};

// 0x5D42B0 — queue the scroll blits for moving the view by (dx, dy): when the
// old and new rects (`area`, `old`) don't overlap one blit copies the whole
// rect, otherwise the area is cut into strips of |dy| rows (or |dx| columns,
// whichever needs fewer) that 0x5D45E0 blits one per call. The clip origin
// is latched in +0x300/+0x304.
struct ViewScroll {               // 32 bytes, +0x2F0 table
    TRect src;                 // +0x00 source rect (clip-relative)
    TRect dst;                 // +0x10 destination (left/top used)
};

// 0x5D45E0 — run the next queued scroll blit (0x5D42B0) on the render
// area's DirectDraw surface (BltFast onto itself, DDBLTFAST_WAIT) unless
// `force` is clear and the surface can't blit yet; clears +0x2EC after the
// last strip.
// WIP: 13 diff lines. The original keeps a dead store of the HRESULT in the
// `force` arg home; only a volatile `hr` reproduces it (non-volatile: 42
// lines), but then &rc lands in ebx (original ebp) and +0x2F4 is loaded after
// the store (original before it). Tried: C++ virtual vs C-style lpVtbl,
// function-scope hr, struct copies of the record, cached surface, comparison
// order; Scripts/permute.py: no change. W4-14 also tried (all 42 lines, the
// store vanishes): `force = BltFast(..)`, hr via a pointer local, a POD
// struct, a long[1], a class with ctor + operator=, hr assigned from
// GetBltStatus too, rc at function scope. W5-14: `if (hr == DDERR_..) hr = 0;`
// (25), `hr = hr`, `if (hr) {}`, &hr (42). The dead store looks like a spill
// of an hr range that later code (removed after regalloc) kept alive.
// 2026-12-21 (wave 4): the volatile replaced by a store through `int* pf = &force` (the dead store into the
// force home survives because force is address-taken): blk 8 (volatile was 6, a plain store 27). Left:
// &rc in ebx (orig ebp) and the +0x2F4 load after the store (orig before it), as with the volatile.
struct ViewSurface;
#include "engine-late/tribe_main_view_view_shared.hpp"   // ViewSurfaceVt, ViewSurface, ViewNb, ViewHOff

extern int g_terrain_draw_count_77222c;
extern int g_view_draw_count_772228;
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern int g_scroll_x_77221c;
extern int g_scroll_y_772220;

// 0x5D5210 — placement preview of the master object g_game_6645c4+0x424 at the
// tile under the mouse. A wall (class 0x27) outside the editor (mode 7) counts
// walls/gates in the four 5-tile lines through the tile (rows, columns, both
// diagonals; three offsets each) and swaps in the matching gate (0x1E7, 0x1EA,
// 0x299, 0x2A1). Then the master's snap (+0x28), footprint (0x47AAE0) and
// placement check (+0x24) pick the 0x74079C draw mode, and its +0x38 slot draws
// the outline at the footprint centre.
// WIP (full size, 2208 bytes both; ~330 diff lines, control flow and the
// inner wall tests match): register/frame allocation. The original keeps fx/fy
// as memory shorts (word stores to +0x40/+0x3C), fx-2 in a dword slot (+0x54)
// and the first pass counter in ebp; ours puts fx-2 in ebp. Its frame is 4
// bytes smaller (one footprint short packed at +0x12), so every later slot is
// shifted; the two +0x38 calls share one call in the original.
#ifndef MATCHED_NATIVE
#include "ui/C_vt621110.hpp"
// WIP: 251 instructions differ (was 264; permute: if/else nesting for pass==1, comm swaps cnt3!=0 and 4==o->f35, swapped fy+=2/pass=0 and x1/y1 stores, ternaries f2 and standing_graphic fields, paren remove f10>>7, temp tmp1=pk.x; cleaned formatting/ternary forms; kept tmp1 for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 15/17 = bug fixed: the permuter's `int tmp1 = pk.x` truncated the float x passed to Footprint_47AAE0 (extra _ftol + fild); pk.x goes straight in (251 -> 253). Left calls 15/16 = codegen: the original tail-merges the two Outline_38 (+0x38) calls; imm -2 = codegen (add eax,-2 vs lea ebp,[eax-2])
// WIP: 244 instructions differ (was 253; permute: temp tmp1=pk.y kept for gain). Left: register/scheduling differences.
// 2026-12-17 big-WIP wave: logic bug fixed (244 -> 253): that permute temp was
// `int tmp1 = pk.y`, truncating the float y for Footprint_47AAE0 (same bug the
// logic check removed for pk.x).
// 2026-12-21 (wave 5, 253 -> 250): the terrain mode argument through an inline accessor (greedy accessor search).
static inline unsigned char TMode_5D5210(RGE_Master_Moving_Object* p) { return p->terrain_mode_6C; }
#endif

// 0x5D5C70 — box select (x0, y0)-(x1, y1): collect candidates through view
// slot +0x118 into the 0x771F08 hit list and add each live object (buildings
// mapped to their +0x1C4 owner) to the player's selection (0x4AD680), first
// clearing a selection of another owner/level. If nothing was added, fall
// back to the best-scoring (slot +0xF8, +5 for own units) visible object near
// the box centre (slot +0x114). Returns 1 when something got selected.
// The box size is written inline (no w/h locals): a named `h = y1 - y0`
// coalesced with y1 and moved y1 into edi for the whole function.
#define VIEW_MIN(a, b) ((a) < (b) ? (a) : (b))

// Outline view of a draw-list node (0x5D8340 / 0x5D8650).
struct ViewOutline {              // outline view of a draw-list node
    char pad_00[0x1c];
    unsigned char color;          // +0x1C
    char pad_1d[0x2c - 0x1d];
    unsigned char kind;           // +0x2C
    unsigned char count;          // +0x2D
    char pad_2e[2];
    short v[16];                  // +0x30 points
};

// 0x5D8650 — draw a draw-list outline node into `da` (0x460FC0 lines): 1 four-
// point outline, 2 the two-colour hatched box (+0x3A/+0x3E enable the halves),
// 4 a rectangle in g_color_frame_65e3c4, 5 one line, 6 an octagon, 7/8 an open/closed
// polyline of +0x2D points (x[8] then y[8]). Twin of the clip-span pass 0x5D8340.
extern unsigned char g_color_frame_65e3c4;
extern int g_color_fill_65e3c8;

// 0x5D8990 — fog/explored edge shape of tile (c, r): one bit per 8-neighbour
// whose g_vis_rows_77227c[row][col] lacks `mask` (0x80 N/up row, 0x40 right, 0x20 down
// row, 0x10 left, 8/4/2/1 diagonals); off-map neighbours count when `edge`.
// Interior tiles take a straight-line fast path. Returns the shape index from
// the byte table at +0x1B4.
#include "globals.hpp"

extern ViewNb g_terrain_neighbours_65e4d8[8];
extern int g_terrain_blend_table_65e474[][5];
extern ViewHOff g_terrain_height_offsets_65e3ec[];
extern int g_sed_cycle_772208;

// 0x5D9410 — draw one shape frame at (x, y). Flag 0x10: hotspot-adjusted
// draw under the 0x28 tint; else optional 0x20 / 0x80 tints, then the +0x190
// (lit) and +0x18C (fog) span passes; the tint is reset afterwards.
// Both arms end in their own tint reset + return (VC6 cross-jumps them back
// into one tail); one shared tail after the if/else gives a single-exit
// region and VC6 shrink-wraps the ebp/edi pushes past the null-shape test.
extern "C" void __cdecl sub_619780(int a, int b, int c, int d);

// 0x5D95E0 — cursor position (client coords when windowed, 16-bit wrapped),
// offset by (dx, dy); 1 when it lies inside the clip rect +0x90..+0x9C.
struct ViewMousePt { int x; int y; };

extern int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char flip,
                                   char a6);

// 0x5DA7F0 — mouse move with action +0x16C pending, to (x, y): 2 = rubber
// band (clip 0x4A1D80), 6 = centre on the picked tile, 7 = scroll the world's
// +0x170/+0x172 pixel offsets, 8 = drag-scroll the view (0.5 tile/px), else
// (3/4/9 only near the edges) edge-scroll 1/16 tile/px, then 3 = map rect
// (0x5D40F0), 4 = move the selection (slot +0x38; redraw 2 when not done),
// 9 = slot +0x108 drag. 7/8/edge warp the cursor back (ClientToScreen +
// SetCursorPos) once it is 8 px from +0xC8/+0xCC. Returns 1 (and redraws)
// when the view centre moved.
// WIP (1664 B, size matches; 319 diff lines): (1) block layout: the original
// places the view-centre compare right after case 6 (case 8 jumps back into
// it) and gives the default arm its own copy at the end; ours has one copy at
// the end. Per-case copies are not cross-jumped (VC6 interleaves case 6's
// stores with the world load), goto labels move the block after case 8.
// (2) drag_x (+0x170) read at entry stays in edx until the default edge test
// in the original; ours spills it (frame 0x28 vs 0x24).
#ifndef MATCHED_NATIVE
struct ViewPOINT { int x; int y; };
extern "C" int __cdecl abs(int);
#include "app/C_vt61DDB0.hpp"
#include "sim/C_cluster_525610.hpp"
struct ViewSelMove {
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
    virtual void s30(); virtual void s34();
    virtual double Move_38(float x, float y, int a3);
    char pad_04[0x10 - 4];
    RGE_Sprite* f10;            // +0x10
    char pad_14[4];
    RGE_Active_Sprite_List* f18;            // +0x18
};
struct ViewWorldScroll {
    char pad_00[0x168];
    float view_x;                 // +0x168
    float view_y;                 // +0x16C
    short s170;                   // +0x170
    short s172;                   // +0x172
    char pad_174[0x1a4 - 0x174];
    ViewSelMove* sel_1a4;         // +0x1A4
};
class C_viewMove : public RGE_View {
public:
    void Clip_4A1D80(int* x, int* y);
    int MouseMove_5DA7F0(int x, int y);
};
#endif

// 0x5DAE90 — finish the pending mouse action (+0x16C): 2 = rubber-band
// select of the drag rect (0x5D5C70 level 4), 1/6/7/8 = warp the cursor back
// to the last mouse position, 9 = slot +0x108 click; then the game's
// 0x41F8B0 for 1/2/6/7/8, release capture, clear the action.

// 0x5DB200 — free the animation overlay list (+0x368).
struct ViewAnimNode {
    ViewAnimNode* next;           // +0x00
};

#undef VIEW_MIN

// ---- from Source/engine-late/C_cluster_5D3A00.cpp
// C_cluster_5D3A00 — bodies moved out of free_engine-late.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "globals.hpp"
#include "ui/C_mouseptr.hpp"

// 0x5D6B70 — view::view_function_terrain (C_cluster_5D3A00 view class; vtable
// slots +0x10c/+0x110/+0x130 on this). Draws the visible terrain diamond row by
// row (fog/explored shapes 0x5D8990, tile blit 0x5D8B30, per-tile objects
// 0x482BB0/0x524810), the animation overlay list (+0x368), the selection/
// overlay rects (g_object_manager_66db74), mouse picking, then diffs this frame's draw list
// (+0x34c) against the last one (+0x348) for dirty spans and swaps them.
// Struct names are local (V5D_*); layouts are only the fields this body uses.

#define V5D_VT_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7(); virtual void p##8(); virtual void p##9();

extern "C" void __cdecl sub_6199C0(int a1);
extern "C" void __cdecl sub_619820(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" void __cdecl sub_619860(int a1);
extern "C" void __cdecl sub_619BC0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern "C" void __cdecl sub_619940(int a1, int a2);
extern "C" void __cdecl sub_619980(int a1, int a2);
extern "C" void __cdecl sub_61B1A0(int a1, int a2, int a3);
extern "C" void __cdecl sub_61B1E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
#include "engine-late/V5D_Rect.hpp"
#include "engine-late/V5D_Clip.hpp"
#include "engine-late/V5D_DrawArea.hpp"
#include "engine-late/V5D_Surface.hpp"
#include "engine-late/V5D_Pair.hpp"
#include "engine-late/V5D_Tile.hpp"
#include "engine-late/V5D_Elev.hpp"
#include "engine-late/V5D_Frame.hpp"
#include "engine-late/V5D_Pic.hpp"
#include "engine-late/V5D_FrameSet.hpp"
#include "engine-late/V5D_Terrain.hpp"
#include "engine-late/V5D_Map.hpp"
#include "engine-late/V5D_Player.hpp"
#include "engine-late/V5D_Node.hpp"
#include "engine-late/V5D_Shape.hpp"
#include "engine-late/V5D_Anim.hpp"
#include "engine-late/V5D_List.hpp"
#include "engine-late/V5D_Gfx.hpp"
#include "engine-late/V5D_AnimNode.hpp"
#include "engine-late/V5D_Objs.hpp"
#include "engine-late/V5D_Game.hpp"
#include "engine-late/V5D_Obj.hpp"
#include "engine-late/V5D_ObjNode.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/V5D_Pick.hpp"
#include "engine-late/V5D_Hit.hpp"

#include "globals.hpp"
#include "crt/win32_imports.hpp"
extern int g_explored_mask_77220c;
extern V5D_List* g_draw_list_7407b0;
extern int g_772248;
extern int g_last_clicked_id_65e578;
extern unsigned long g_last_click_time_77223c;
extern int g_last_click_x_772240;
extern int g_last_click_y_772244;
#include "ui/C_cluster_49B030.hpp"
#include "engine-late/V5D_View.hpp"
#include "engine-late/C_view.hpp"   // 0x5D8280/0x5D8340 are ported RGE_View methods

#ifndef MATCHED_NATIVE
// WIP: 2 bytes. The four +0x17C..+0x188 zero stores use a second zero
// register (xor edx,edx, scheduled after the +0xF8 reload) where ours reuses
// ebx. Tried int/float types, 0.0f literals, an inline setter (1 or 4 args),
// a member subobject with its own ctor, moving them to the derived body.
// The Mid split fixes the EH state-store position; plain loops (not memset)
// fix the rep stosd scheduling.
// Bucket CONST (docs/wip_analysis.md): two zero registers mean two separately
// defined zero values, not a typed zero. Scripts/permute.py: no exact form.
// Sweep 2: an intrinsic `memset(&f_17c, 0, 16)` (with #pragma intrinsic) puts
// `xor edx,edx` exactly where the original has it, but stores through
// `lea ecx,[esi+0x17c]` instead of [esi+0x17c..]; 0.0 (double), chained
// assignment, a float local and struct copies don't split the zero.
// W4-14: a `for (z<4) f_17c[z] = 0;` loop at the end of the Mid ctor gives the
// second zero (xor edx at the original spot, plain [esi+0x17c..] stores; 16 -> 9
// diff lines). Left: the original schedules the +0x184/+0x188 stores among the
// SetRect pushes (+0x188 after the EH state store), ours keeps all four before
// them (sched.sh: they chain into the EH-state node). A loop in the derived
// body (or split 2+2) puts the stores late but loses the early xor edx.
// W5-14: Mid loop z<2 + derived `f_17c[2] = 0; f_17c[3] = 0;` before SetRect
// gives the exact placement (8 lines) but stores +0x184/+0x188 from ebx, not
// edx; a derived z=2..3 loop gets its own xor ecx. Loop position in Mid,
// descending/pointer/1-based loops, store-forwarded copies: no better.
WIP_FUNC(0x5D1F50)
C_view_Ctor_5D1F50::C_view_Ctor_5D1F50()
{
    SetRect_5D40F0(-1, -1, -1, -1);
    clip_18c = 0;
    clip_span_190 = 0;
    clip_span_194 = 0;
    row_bits_33c = 0;
    rows_340 = 0;
    num_rows_344 = 0;
    spans = 0;
    blk_19c = 0;
    buf_x = 0;
    buf_y = 0;
    f_2dc = 0;
    f_2e0 = 0;
    scroll_blits_2ec = 0;
    scrolls_2f0 = 0;
    num_scrolls_2f4 = 0;
    cur_scroll_2fc = 0;
    scroll_ox_300 = 0;
    scroll_oy_304 = 0;
    overlay_348 = 0;
    overlay_34c = 0;
    for (int i = 0; i < 5; i++) {
        hit_pool[i] = 0;
        hit_used[i] = 0;
    }
    highlight_on_350 = 0;
    highlight_id_354 = (int)0x80000000;
    f_358 = 0;
    f_35c = 0;
    f_360 = 0;
    f_364 = 0;
    anims_368 = 0;
    num_flash_370 = 0;
    max_flash_374 = 8;
    flash_36c = calloc_5F8FF0(max_flash_374, 0x14);
    int k;
    for (k = 0; k < (int)(sizeof(icm_378) / 4); k++)
        icm_378[k] = 0;
    for (k = 0; k < (int)(sizeof(templ_39c) / 4); k++)
        templ_39c[k] = 0;
    for (k = 0; k < (int)(sizeof(filter_3e0) / 4); k++)
        filter_3e0[k] = 0;
    for (k = 0; k < (int)(sizeof(loq_424) / 4); k++)
        loq_424[k] = 0;
    for (k = 0; k < (int)(sizeof(light_468) / 4); k++)
        light_468[k] = 0;
    for (k = 0; k < (int)(sizeof(pattern_4b0) / 4); k++)
        pattern_4b0[k] = 0;
    edge_mask_8a4 = 0;
    edge_list_8a8 = 0;
    tile_8ac = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5D2210 — scalar deleting destructor: dtor body 0x5D2230, then free.
MATCH_FUNC(0x5D2210)
RGE_View* RGE_View::Delete_5D2210(int flags)
{
    ((C_view_Dtor_5D2230*)this)->~C_view_Dtor_5D2230();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5D2230)
C_view_Dtor_5D2230::~C_view_Dtor_5D2230()
{
    if (water_168) {
        delete water_168;
        water_168 = 0;
    }
    Sub_5D3CC0();
    if (red_pen_160) {
        DeleteObject(red_pen_160);
        red_pen_160 = 0;
    }
    g_remap_dirty_772238 = 0;
    g_icm_tables_771600 = 0;
    Sub_5D2FB0();
    if (rows_340)
        free_5F90B0(rows_340);
    if (clip_18c)
        delete clip_18c;
    if (clip_span_190)
        delete clip_span_190;
    if (clip_span_194)
        delete clip_span_194;
    if (spans)
        free_5F90B0(spans);
    if (blk_19c)
        free_5F90B0(blk_19c);
    if (f2dc)
        free_5F90B0(f2dc);
    if (scrolls_2f0)
        free_5F90B0(scrolls_2f0);
    if (overlay_348)
        delete overlay_348;
    if (overlay_34c)
        delete overlay_34c;
    for (int i = 0; i < 5; i++)
        if (hit_pool[i])
            free_5F90B0(hit_pool[i]);
    if (g_mouse_pointer_66db7c) {
        g_mouse_pointer_66db7c->SetHotRectOn_48A840(0);
        g_mouse_pointer_66db7c->SetHotRectActive_48A850(0);
    }
    if (flash_36c)
        free_5F90B0(flash_36c);
    Sub_5DB200();
    Other_4A03B0();
}
#endif

// 0x5D2410 — view setup: base panel setup (0x4A0460), clear the cursor/origin,
// GDI objects, the water shape, tile spans (0x5D25C0), the per-level hit pools
// and the rest (0x5D28D0). The "%s.shp" name is formatted but unused.
MATCH_FUNC(0x5D2410)
int RGE_View::Setup_5D2410(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                         char* name)
{
    char path[260];
    int i;

    this->Setup_4A0460(a1, a2, a3, a4, a5, a6, a7);
    this->area_100 = 0;
    this->f104 = a8;
    this->start_x = 0;
    this->start_y = 0;
    this->start_tx = 0;
    this->start_ty = 0;
    this->last_x = -9999.0f;
    this->last_y = -9999.0f;
    this->mode = 0;
    this->white_pen_15c = GetStockObject(6);
    this->red_pen_160 = CreatePen(0, 1, 0xff);
    this->null_brush_164 = GetStockObject(5);
    sprintf_5FCE14(path, "%s.shp", name);
    this->water_168 = new TShape("g_wtr.slp", 0x3a9a);
    this->Sub_5D25C0();
    for (i = 0; i < 5; i++) {
        this->hit_pool[i] = (ViewHit*)calloc_5F8FF0(0x40, 0x14);
        this->hit_used[i] = 0;
    }
    this->Sub_5D28D0();
    return 1;
}

// 0x5D2590 — slot +0xD0 (focus): base body, then tell the mouse pointer.
MATCH_FUNC(0x5D2590)
void RGE_View::Focus_5D2590(int on)
{
    this->Focus_4A1E20(on);
    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->SetHotRectActive_48A850(this->have_focus_78);
}

#pragma intrinsic(memset)
MATCH_FUNC(0x5D25C0)
void RGE_View::Sub_5D25C0()
{
#ifndef MATCHED_NATIVE
    int fh;
    int len;
    int base;
    int i;
    int k;
    fh = sub_5FDCD4("DATA\\TILEEDGE.DAT", 0x8000);
    if (fh != -1) {
        lseek_5FDFB5(fh, 0, 2);
        len = tell_5FDFA4(fh);
        spans = (ViewSpanSet**)calloc_5F8FF0(1, len);
        lseek_5FDFB5(fh, 0, 0);
        read_5FDADE(fh, spans, len);
        close_5FDA2B(fh);
        base = (int)spans;
        for (i = 0; i < 17; i++)
            spans[i] = (ViewSpanSet*)((int)spans[i] + base);
        for (i = 0; i < 17; i++) {
            ViewSpanSet* s = spans[i];
            for (k = 0; k < 47; k++) {
                if (s[k].rows)
                    s[k].rows = (ViewSpan*)((int)s[k].rows + base);
                if (s[k].f4)
                    s[k].f4 += base;
            }
        }
    }
    fh = sub_5FDCD4("DATA\\BLKEDGE.DAT", 0x8000);
    if (fh != -1) {
        lseek_5FDFB5(fh, 0, 2);
        len = tell_5FDFA4(fh);
        blk_19c = (int**)calloc_5F8FF0(1, len);
        lseek_5FDFB5(fh, 0, 0);
        read_5FDADE(fh, blk_19c, len);
        close_5FDA2B(fh);
        base = (int)blk_19c;
        for (i = 0; i < 17; i++)
            blk_19c[i] = (int*)((int)blk_19c[i] + base);
        for (i = 0; i < 17; i++) {
            int* b = blk_19c[i];
            for (k = 0; k < 47; k++) {
                if (b[k])
                    b[k] += base;
            }
        }
    }
    memset(&span_set, 0xff, 256);
    int n = 0;
    for (i = 0; i < 256; i++) {
        int ok = 1;
        int s1 = (i & 1) == 1;
        int s2 = (i & 2) == 2;
        int s4 = (i & 4) == 4;
        int s8 = (i & 8) == 8;
        int s10 = (i & 0x10) == 0x10;
        int s20 = (i & 0x20) == 0x20;
        int s40 = (i & 0x40) == 0x40;
        if ((i & 0x80) == 0x80 && (s1 || s8))
            ok = 0;
        if (s40 && (s4 || s8))
            ok = 0;
        if (s20 && (s2 || s4))
            ok = 0;
        if (s10 && (s1 || s2))
            ok = 0;
        if (ok)
            (&span_set)[i] = n++;
    }
    for (i = 0; i < 256; i++) {
        if ((&span_set)[i] == 0xff) {
            int m1 = i & 1;
            int m2 = i & 2;
            int m4 = i & 4;
            int m8 = i & 8;
            int m10 = i & 0x10;
            int m20 = i & 0x20;
            int m40 = i & 0x40;
            int m80 = i & 0x80;
            if (m80) { m8 = 0; m1 = 0; }
            if (m40) { m8 = 0; m4 = 0; }
            if (m20) { m4 = 0; m2 = 0; }
            if (m10) { m2 = 0; m1 = 0; }
            (&span_set)[i] = (&span_set)[m80 | m40 | m20 | m10 | m8 | m4 | m2 | m1];
        }
    }
#endif
}

#pragma function(memset)
MATCH_FUNC(0x5D28D0)
void RGE_View::Sub_5D28D0()
{
#ifndef MATCHED_NATIVE
    int i0, i1, i2, i3, i4, i5, i6, i7;
    int len;
    int tmp;
    int v;
    ViewDatFile* f = (ViewDatFile*)new TFileReader("DATA\\VIEW_ICM.DAT");
    if (!f->Open_4BED50())
        goto done;
    for (i0 = 0; i0 < 9; i0++) {
        icm_378[i0] = (unsigned char*)operator new(0x8000);
        if (!f->Read_4BEEB0(icm_378[i0], 0x8000))
            goto done;
    }
    f->Close_4BEE10();
    if (!f->Reopen_4BED20("DATA\\STEMPLET.DAT"))
        goto done;
    for (i1 = 0; i1 < 17; i1++) {
        if (!f->Read_4BEEB0(&len, 4))
            goto done;
        if (len == 0) {
            templ_39c[i1] = 0;
        } else {
            templ_39c[i1] = (ViewTemplate*)operator new(len);
            if (!f->Read_4BEEB0(templ_39c[i1], len))
                goto done;
            ViewTemplate* t = templ_39c[i1];
            int* a = &t->off_14;
            int v = *a + (int)t;
            *a = v;
            int* b = &t->off_18;
            *b += (int)t;
        }
    }
    f->Close_4BEE10();
    if (!f->Reopen_4BED20("DATA\\FilterMaps.dat"))
        goto done;
    for (i2 = 0; i2 < 17; i2++) {
        if (!f->Read_4BEEB0(&len, 4))
            goto done;
        if (len == 0) {
            filter_3e0[i2] = 0;
        } else {
            filter_3e0[i2] = operator new(len);
            if (!f->Read_4BEEB0(filter_3e0[i2], len))
                goto done;
        }
    }
    f->Close_4BEE10();
    if (!f->Reopen_4BED20("DATA\\LightMaps.dat"))
        goto done;
    for (i3 = 0; i3 < 18; i3++) {
        if (!f->Read_4BEEB0(&len, 4))
            goto done;
        if (len == 0) {
            light_468[i3] = 0;
        } else {
            light_468[i3] = operator new(len);
            if (!f->Read_4BEEB0(light_468[i3], len))
                goto done;
        }
    }
    f->Close_4BEE10();
    if (!f->Reopen_4BED20("DATA\\PatternMasks.dat"))
        goto done;
    for (i4 = 0; i4 < 40; i4++) {
        if (!f->Read_4BEEB0(&len, 4))
            goto done;
        if (len == 0) {
            pattern_4b0[i4] = 0;
        } else {
            pattern_4b0[i4] = (unsigned char*)operator new(len);
            if (!f->Read_4BEEB0(pattern_4b0[i4], len))
                goto done;
        }
    }
    f->Close_4BEE10();
    f->Reopen_4BED20("DATA\\blendomatic.dat");
    if (!f->Read_4BEEB0(&tmp, 4))
        goto done;
    if (!f->Read_4BEEB0(&tmp, 4))
        goto done;
    for (i5 = 0; i5 < 4; i5++) {
        int size;
        if (!f->Read_4BEEB0(&size, 4))
            goto done;
        blends_550[i5].size = size;
        for (tmp = 0; tmp < 31; tmp++) {
            unsigned char used;
            if (!f->Read_4BEEB0(&used, 1))
                goto done;
            blends_550[i5].used[tmp] = used != 0;
            blends_550[i5].tiles[tmp] = 0;
        }
        blends_550[i5].bits = (int*)operator new(size * 4);
        if (!f->Read_4BEEB0(blends_550[i5].bits, size * 4))
            goto done;
        for (tmp = 0; tmp < 31; tmp++) {
            if (blends_550[i5].used[tmp]) {
                blends_550[i5].tiles[tmp] = operator new(size);
                if (!f->Read_4BEEB0(blends_550[i5].tiles[tmp], size))
                    goto done;
            }
        }
    }
    f->Close_4BEE10();
    f->Reopen_4BED20("DATA\\LoqMaps.dat");
    for (i6 = 0; i6 < 17; i6++) {
        if (!f->Read_4BEEB0(&len, 4))
            goto done;
        if (len == 0) {
            loq_424[i6] = 0;
        } else {
            loq_424[i6] = operator new(len);
            if (!f->Read_4BEEB0(loq_424[i6], len))
                goto done;
        }
    }
    f->Close_4BEE10();
    tmp = -97;
    v = 1;
    for (i7 = 0; i7 < 25; i7++) {
        row_w_7e0[i7] = v;
        row_w_7e0[48 - i7] = v;
        tmp += v * 2;
        v += 4;
    }
    BuildEdges_5D2DA0();
    tile_8ac = new ViewTileImage(templ_39c[0]);
    g_remap_dirty_772238 = 1;
    g_icm_tables_771600 = icm_378;
done:
    delete f;
#endif
}

// 0x5D2DA0 — build the 256-entry edge tables: bits 0..3 of i are the side
// neighbours, bits 4..7 the corners (a corner clears its two sides). The
// sides give shapes 0x13/0x12/0x10/0x11, the corner nibble one more shape;
// +0x8A4[i] is the bit mask of the shapes, +0x8A8[i*4..] the list.
// WIP: 14 instructions differ (was 29; permute: move `list[3] = 0xff` after
// `int n = 0` and swap b1/b0 in the b4 clear, both kept for gain; b7 parens
// neutral). Logic and frame match; register allocation differs: the original
// keeps b0 in memory ([esp+0x13]) and uses ebx as a zero register for the
// corner clears (cmp al,bl / mov [..],bl, list fill via bl=0xFF); ours
// enregisters b0 in bl. Tried: char/bool/int flags, ~100 declaration orders,
// ternary/chained/==1 clear forms, list declared first/last (scratch brute force).
// Bucket CONST (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// 2026-12-21 (wave 5): all 16 clear orders of the four corner pairs and chained clears: 15.
// 2026-12-21 (wave 6): MATCH. `int n = 0` before the list fills (declmove.py, 15 -> 4; the permuter had
// moved it between list[2] and list[3]) and the b4 clear back in b0, b1 order (the permuter's swap).
MATCH_FUNC(0x5D2DA0)
void RGE_View::BuildEdges_5D2DA0()
{
    edge_mask_8a4 = (int*)operator new(0x400);
    edge_list_8a8 = (unsigned char*)operator new(0x400);
    for (int i = 0; i < 256; i++)
    {
        unsigned char b0 = i & 1;
        unsigned char b1 = ((unsigned)i >> 1) & 1;
        unsigned char b2 = ((unsigned)i >> 2) & 1;
        unsigned char b3 = ((unsigned)i >> 3) & 1;
        unsigned char b4 = ((unsigned)i >> 4) & 1;
        unsigned char b5 = ((unsigned)i >> 5) & 1;
        unsigned char b6 = ((unsigned)i >> 6) & 1;
        unsigned char b7 = ((unsigned)i >> 7) & 1;
        if (b4) { b0 = 0; b1 = 0; }
        if (b5) { b1 = 0; b2 = 0; }
        if (b6) { b2 = 0; b3 = 0; }
        if (b7) { b3 = 0; b0 = 0; }
        int n = 0;
        unsigned char list[4];
        list[0] = 0xff;
        list[1] = 0xff;
        list[2] = 0xff;
        list[3] = 0xff;
        if (b0) list[n++] = 0x13;
        if (b1) list[n++] = 0x12;
        if (b2) list[n++] = 0x10;
        if (b3) list[n++] = 0x11;
        switch ((i >> 4) & 0xf)
        {
        case 1: list[n++] = 0xc; break;
        case 2: list[n++] = 4; break;
        case 3: list[n++] = 0x17; break;
        case 4: list[n++] = 0; break;
        case 5: list[n++] = 0x15; break;
        case 6: list[n++] = 0x19; break;
        case 7: list[n++] = 0x1d; break;
        case 8: list[n++] = 8; break;
        case 9: list[n++] = 0x16; break;
        case 10: list[n++] = 0x14; break;
        case 11: list[n++] = 0x1c; break;
        case 12: list[n++] = 0x18; break;
        case 13: list[n++] = 0x1b; break;
        case 14: list[n++] = 0x1a; break;
        case 15: list[n++] = 0x1e; break;
        }
        int mask = 0;
        for (int j = 0; j < n; j++)
            mask |= 1 << list[j];
        edge_mask_8a4[i] = mask;
        for (int k = 0; k < 4; k++)
            edge_list_8a8[i * 4 + k] = list[k];
    }
}

// 0x5D2FB0 — free the tables loaded by 0x5D28D0 (remap, templates, filter,
// light, pattern, blend tiles, edge tables, scratch tile, loq) and clear them.
MATCH_FUNC(0x5D2FB0)
void RGE_View::Free_5D2FB0()
{
    int i;
    for (i = 0; i < 9; i++)
        if (icm_378[i]) {
            free_5F90B0(icm_378[i]);
            icm_378[i] = 0;
        }
    for (i = 0; i < 17; i++)
        if (templ_39c[i]) {
            free_5F90B0(templ_39c[i]);
            templ_39c[i] = 0;
        }
    for (i = 0; i < 17; i++)
        if (filter_3e0[i]) {
            free_5F90B0(filter_3e0[i]);
            filter_3e0[i] = 0;
        }
    for (i = 0; i < 18; i++)
        if (light_468[i]) {
            free_5F90B0(light_468[i]);
            light_468[i] = 0;
        }
    for (i = 0; i < 40; i++)
        if (pattern_4b0[i]) {
            free_5F90B0(pattern_4b0[i]);
            pattern_4b0[i] = 0;
        }
    for (i = 0; i < 4; i++) {
        for (int j = 0; j < 31; j++)
            if (blends_550[i].tiles[j]) {
                free_5F90B0(blends_550[i].tiles[j]);
                blends_550[i].tiles[j] = 0;
                blends_550[i].used[j] = 0;
            }
        if (blends_550[i].bits)
            free_5F90B0(blends_550[i].bits);
        blends_550[i].bits = 0;
    }
    if (edge_mask_8a4) {
        free_5F90B0(edge_mask_8a4);
        edge_mask_8a4 = 0;
    }
    if (edge_list_8a8) {
        free_5F90B0(edge_list_8a8);
        edge_list_8a8 = 0;
    }
    map->FreeShapes_483010();
    if (tile_8ac) {
        delete tile_8ac;
        tile_8ac = 0;
    }
    for (i = 0; i < 17; i++)
        if (loq_424[i]) {
            free_5F90B0(loq_424[i]);
            loq_424[i] = 0;
        }
}

MATCH_FUNC(0x5D3170)
char RGE_View::Blend_5D3170(TShape* dst, int df, TShape* a, int af,
                          TShape* b, int bf, int edge, int mode, int shift)
{
    TShapeRow* fr = &dst->rows_10[df];
    int* drow = (int*)(dst->slp_0c + fr->malloced_00);
    int* arow = (int*)(Slp_5D3170(a) + a->rows_10[af].malloced_00);
    int* brow = (int*)(b->slp_0c + b->rows_10[bf].malloced_00);
    int* bits = blends_550[mode].bits;
    int mask = edge_mask_8a4[edge];
    if (shift > 0 && (mask & 0xffff))
        mask = ((mask & 0xffff) << shift) | mask & 0xffff0000;
    int k = 0;
    for (int y = 0; y < dst->rows_10[df].height_14; y++) {
        unsigned char* out = (unsigned char*)dst->slp_0c + drow[y];
        unsigned char* pa = (unsigned char*)a->slp_0c + arow[y];
        unsigned char* pb = (unsigned char*)b->slp_0c + brow[y];
        int w = row_w_7e0[y];
        if (w <= 0x3f) {
            *out++ = (unsigned char)(w << 2);
            pa++;
            pb++;
        } else {
            pa += 2;
            *out++ = (unsigned char)(((w >> 4) & 0xf0) | 2);
            *out++ = (unsigned char)w;
            pb += 2;
        }
        for (int x = 0; x < row_w_7e0[y]; x++) {
            if ((mask & bits[k++]) == 0)
                *out++ = *pa;
            else
                *out++ = *pb;
            pa++;
            pb++;
        }
        *out = 0x0f;
    }
    return 1;
}

// 0x5D3320 — as 0x5D3170, but blends the two tiles through the blendomatic
// alpha tiles of the edge shapes (+0x8A8[edge], up to 4, ids < 16 rotated by
// shift): the smallest alpha weights tile a against tile b, mixed in RGB565
// (0x66C1B0 factors) and mapped back through VIEW_ICM table 4.
// WIP: code identical; only frame-slot sharing differs (orig: c/j [ebp+0xc],
// i/x [+0x14], n [+0x1c], out [+0x20], pb [+0x24], pa [+0x28], k [-4], y [-8];
// ours: n [+0xc], c [+0x1c], out [+0x14], pa/pb [+0x1c/+0x20], k [+0x24]).
// Declaration order is ignored; slotlog lists n (6 refs) first. Inline e[]
// (no list-pointer local) fixed the first loop's 0x20 temp; uchar i worse.
// W5-14: n kept in the dead bf param (`int& n = bf`) puts it at [ebp+0x1c] as in
// the original (86 -> 67 diff lines); i stays at +0xc vs c. Refs for i/x (af)
// and pa/pb/out (shift/mode/edge via casts) don't bind: VC6 repacks (77).
// 2026-12-18 MATCH: the original reuses one `int i` for the edge loop and the pixel loop and one
// `unsigned char c` for the edge id and the alpha-list counter; the merged ref counts put c (df's
// home) and i (af's home) ahead of out/pa/pb in the slot list. Then `out++; pa++; pb++; k++;`.
MATCH_FUNC(0x5D3320)
char RGE_View::Blend_5D3320(TShape* dst, int df, TShape* a, int af,
                          TShape* b, int bf, int edge, int mode, int shift)
{
#ifndef MATCHED_NATIVE
    unsigned char** icm = icm_378;
    TShapeRow* fr = &dst->rows_10[df];
    int* drow = (int*)(dst->slp_0c + fr->malloced_00);
    int* arow = (int*)(a->slp_0c + a->rows_10[af].malloced_00);
    int* brow = (int*)(b->slp_0c + b->rows_10[bf].malloced_00);
    int ids[4];
    unsigned char* alpha[4];
    int i;
    unsigned char c;
    bf = 0;   // n lives in the dead bf home, as in the original
    for (i = 0; i < 4; i++) {
        c = edge_list_8a8[edge * 4 + i];
        if (c != 0xff) {
            if (c < 0x10)
                c += (unsigned char)shift;
            ids[bf] = c;
            alpha[bf] = (unsigned char*)blends_550[mode].tiles[c];
            bf++;
        }
    }
    int& n = bf;
    int k = 0;
    for (int y = 0; y < dst->rows_10[df].height_14; y++) {
        unsigned char* out = (unsigned char*)dst->slp_0c + drow[y];
        unsigned char* pa = (unsigned char*)a->slp_0c + arow[y];
        unsigned char* pb = (unsigned char*)b->slp_0c + brow[y];
        int w = row_w_7e0[y];
        if (w <= 0x3f) {
            *out++ = (unsigned char)(w << 2);
            pa++;
            pb++;
        } else {
            pa += 2;
            *out++ = (unsigned char)(((w >> 4) & 0xf0) | 2);
            *out++ = (unsigned char)w;
            pb += 2;
        }
        int t = 4 - (y & 1);
        int tx = (y & 1) ? 7 : 1;
        for (i = 0; i < row_w_7e0[y]; i++) {
            unsigned char m = 0x80;
            for (c = 0; c < n; c++)
                if (alpha[c][k] < m)
                    m = alpha[c][k];
            int wa = m * 2;
            if (wa >= 0x100)
                *out = *pa;
            else if (wa <= 0)
                *out = *pb;
            else {
                int wb = 0x100 - wa;
                int r;
                int g;
                int bsum;
                __asm {
                    push esi
                    push edi
                    push ebx
                    mov esi, pa
                    xor edx, edx
                    mov dl, [esi]
                    mov eax, g_pal_rgb_66c1b0[edx*8]
                    mov ebx, wa
                    mov ecx, g_pal_rgb_66c1b0[edx*8 + 4]
                    mul ebx
                    mov ebx, eax
                    shr eax, 0x10
                    and ebx, 0xffff
                    mov r, eax
                    mov g, ebx
                    mov eax, wa
                    mul ecx
                    mov bsum, eax
                    mov esi, pb
                    xor edx, edx
                    mov dl, [esi]
                    mov eax, g_pal_rgb_66c1b0[edx*8]
                    mov ebx, wb
                    mov ecx, g_pal_rgb_66c1b0[edx*8 + 4]
                    mul ebx
                    mov ebx, eax
                    shr eax, 0x10
                    and ebx, 0xffff
                    add r, eax
                    add g, ebx
                    mov eax, wb
                    mul ecx
                    add bsum, eax
                    mov eax, r
                    mov ecx, g
                    mov edx, bsum
                    and eax, 0xf800
                    and ecx, 0xf800
                    and edx, 0xf800
                    shr eax, 1
                    shr ecx, 6
                    shr edx, 0xb
                    or eax, ecx
                    or eax, edx
                    mov ebx, icm
                    mov edi, out
                    mov ebx, [ebx + 0x10]
                    mov cl, [ebx + eax]
                    mov [edi], cl
                    pop ebx
                    pop edi
                    pop esi
                }
            }
            out++;
            pa++;
            pb++;
            k++;
            t ^= tx;
        }
        *out = 0x0f;
    }
#endif
    return 1;
}

// 0x5D3630 — as 0x5D37E0, but each pixel averages its span of weighted tile
// colours (RGB565 factors from the 0x66C1B0 table) before lighting.
MATCH_FUNC(0x5D3630)
char RGE_View::Elev_5D3630(ViewElevTile* t, unsigned char* remap, unsigned char* pattern,
                         unsigned char** list, int n)
{
#ifndef MATCHED_NATIVE
    int idx = t->height;
    map->Update_483080(t);
    TShape* pic = t->pic;
    char* data = pic->slp_0c;
    int* rowtab = (int*)(pic->rows_10->malloced_00 + data);
    int rows = pic->rows_10->height_14;
    void* filt = filter_3e0[idx];
    unsigned char* rm;
    unsigned char** icm;
    void** light;
    int cnt;
    int span;
    int off;
    int r;
    int g;
    int b;
    g_elev_remap_772230 = remap;
    rm = remap;
    icm = icm_378;
    light = light_468;
    __asm {
        push esi
        push edi
        push ebx
        mov edi, data
        mov eax, rowtab
        add edi, [eax]
        mov esi, filt
        add esi, 4
    next_row:
        mov eax, [esi]
        and eax, 0xff
        mov cnt, eax
        add esi, 1
        cmp eax, 0x3f
        jle short_run
        mov [edi + 1], al
        shr eax, 8
        and eax, 0xf0
        or eax, 2
        mov [edi], al
        add edi, 2
        jmp next_pixel
    short_run:
        shl eax, 2
        mov [edi], al
        inc edi
    next_pixel:
        mov eax, [esi]
        mov ecx, [esi]
        and eax, 0xfff0
        and ecx, 0xf
        shr eax, 4
        add esi, 2
        mov span, ecx
        mov off, eax
        xor edx, edx
        mov r, edx
        mov g, edx
        mov b, edx
    next_sum:
        mov eax, [esi]
        mov ebx, rm
        shr eax, 9
        xor edx, edx
        and eax, 0x7fff
        mov dl, [ebx + eax]
        mov eax, g_pal_rgb_66c1b0[edx*8]
        mov ecx, g_pal_rgb_66c1b0[edx*8 + 4]
        mov edx, [esi]
        and edx, 0x1ff
        mul edx
        mov ebx, eax
        shr eax, 0x10
        and ebx, 0xffff
        add r, eax
        add g, ebx
        mov eax, [esi]
        and eax, 0x1ff
        mul ecx
        add b, eax
        add esi, 3
        dec span
        jne next_sum
        mov eax, r
        mov ecx, g
        mov edx, b
        and eax, 0xf800
        and ecx, 0xf800
        and edx, 0xf800
        shr eax, 1
        shr ecx, 6
        shr edx, 0xb
        or eax, ecx
        or eax, edx
        push eax
        mov ebx, pattern
        mov edx, off
        mov al, [ebx + edx]
        mov ecx, n
        shr al, 2
    next_mask:
        sub ecx, 1
        jb masks_done
        mov ebx, list
        mov ebx, [ebx + ecx*4]
        mov ah, [ebx + edx]
        shr ah, 1
        jb next_mask
        shr ah, 1
        jb darken
        cmp al, ah
        jle next_mask
        mov al, ah
        jmp next_mask
    darken:
        cmp al, ah
        jge next_mask
        mov al, ah
        jmp next_mask
    masks_done:
        and eax, 0x1f
        mov ebx, light
        mov ebx, [ebx + eax*4]
        mov al, [ebx + edx]
        mov edx, eax
        pop eax
        mov ebx, icm
        mov ebx, [ebx + edx*4]
        mov cl, [ebx + eax]
        mov [edi], cl
        inc edi
        dec cnt
        jne next_pixel
        mov al, 0xf
        mov [edi], al
        inc edi
        dec rows
        jne next_row
        pop ebx
        pop edi
        pop esi
    }
#endif
    return 1;
}

// 0x5D37E0 — as 0x5D3930 over the FilterMap (+0x3E0[height]): each pixel takes
// the tile colour remap[off] (palette index via 0x66BDB0) lit by the brightest
// / darkest of the pattern and the n overlay masks (bit 0 skip, bit 1 darken),
// through LightMaps (+0x468) and the VIEW_ICM remap (+0x378). Hand-written asm.
MATCH_FUNC(0x5D37E0)
char RGE_View::Elev_5D37E0(ViewElevTile* t, unsigned char* remap, unsigned char* pattern,
                         unsigned char** list, int n)
{
#ifndef MATCHED_NATIVE
    int idx = t->height;
    map->Update_483080(t);
    TShape* pic = t->pic;
    char* data = pic->slp_0c;
    int* rowtab = (int*)(pic->rows_10->malloced_00 + data);
    int rows = pic->rows_10->height_14;
    void* filt = filter_3e0[idx];
    unsigned char* rm;
    unsigned char** icm;
    void** light;
    int cnt;
    int off;
    int span;
    g_elev_remap_772230 = remap;
    rm = remap;
    icm = icm_378;
    light = light_468;
    __asm {
        push esi
        push edi
        push ebx
        mov edi, data
        mov eax, rowtab
        add edi, [eax]
        mov esi, filt
        add esi, 4
    next_row:
        mov eax, [esi]
        and eax, 0xff
        mov cnt, eax
        add esi, 1
        cmp eax, 0x3f
        jle short_run
        mov [edi + 1], al
        shr eax, 8
        and eax, 0xf0
        or eax, 2
        mov [edi], al
        add edi, 2
        jmp next_pixel
    short_run:
        shl eax, 2
        mov [edi], al
        inc edi
    next_pixel:
        mov eax, [esi]
        mov ecx, [esi]
        and eax, 0xfff0
        and ecx, 0xf
        shr eax, 4
        add esi, 2
        mov span, ecx
        mov off, eax
        mov eax, [esi]
        lea edx, [ecx + ecx*2]
        shr eax, 9
        mov ebx, rm
        and eax, 0x7fff
        add esi, edx
        mov cl, [ebx + eax]
        and ecx, 0xff
        mov eax, g_pal_rgb555_66bdb0[ecx*4]
        push eax
        mov ebx, pattern
        mov edx, off
        mov al, [ebx + edx]
        mov ecx, n
        shr al, 2
    next_mask:
        sub ecx, 1
        jb masks_done
        mov ebx, list
        mov ebx, [ebx + ecx*4]
        mov ah, [ebx + edx]
        shr ah, 1
        jb next_mask
        shr ah, 1
        jb darken
        cmp al, ah
        jle next_mask
        mov al, ah
        jmp next_mask
    darken:
        cmp al, ah
        jge next_mask
        mov al, ah
        jmp next_mask
    masks_done:
        and eax, 0x1f
        mov ebx, light
        mov ebx, [ebx + eax*4]
        mov al, [ebx + edx]
        mov edx, eax
        pop eax
        mov ebx, icm
        mov ebx, [ebx + edx*4]
        mov cl, [ebx + eax]
        mov [edi], cl
        inc edi
        dec cnt
        jne next_pixel
        mov al, 0xf
        mov [edi], al
        inc edi
        dec rows
        jne next_row
        pop ebx
        pop edi
        pop esi
    }
#endif
    return 1;
}

// 0x5D3930 — build the tile's cached image (+0x10, 0x483080) as an RLE copy
// of the elevation LoqMap (+0x424[height]): each run's pixels are tile colours
// (remap[offset]) lit through the 0x771604 table. remap is published as
// g_elev_remap_772230. Hand-written asm in the original.
MATCH_FUNC(0x5D3930)
char RGE_View::Elev_5D3930(ViewElevTile* t, unsigned char* remap, int a3)
{
#ifndef MATCHED_NATIVE
    int idx = t->height;
    map->Update_483080(t);
    TShape* pic = t->pic;
    char* data = pic->slp_0c;
    int* rowtab = (int*)(pic->rows_10->malloced_00 + data);
    int rows = pic->rows_10->height_14;
    void* loq = loq_424[idx];
    unsigned char* rm;
    int cnt;
    g_elev_remap_772230 = remap;
    rm = remap;
    __asm {
        push esi
        push edi
        push ebx
        mov edi, data
        mov eax, rowtab
        add edi, [eax]
        mov esi, loq
        add esi, 4
    next_row:
        mov eax, [esi]
        and eax, 0xff
        mov cnt, eax
        add esi, 4
        cmp eax, 0x3f
        jle short_run
        mov [edi + 1], al
        shr eax, 8
        and eax, 0xf0
        or eax, 2
        mov [edi], al
        add edi, 2
        jmp run_pixels
    short_run:
        shl eax, 2
        mov [edi], al
        inc edi
    run_pixels:
        mov ebx, rm
        xor ecx, ecx
        xor edx, edx
    next_pixel:
        mov eax, [esi]
        mov ch, [esi + 2]
        and eax, 0xffff
        add esi, 3
        mov cl, [ebx + eax]
        mov dl, g_icm_palette_771604[ecx]
        mov [edi], dl
        inc edi
        dec cnt
        jne next_pixel
        mov al, 0xf
        mov [edi], al
        inc edi
        dec rows
        jne next_row
        pop ebx
        pop edi
        pop esi
    }
#endif
    return 1;
}

MATCH_FUNC(0x5D3A00)
void RGE_View::FlashTick_5D3A00()
{
    unsigned long now = timeGetTime();
    for (int i = 0; i < max_flash_374; i++) {
        ViewFlash* f = &flash_36c[i];
        if (f->used) {
            ViewObject* o = 0;
            if (f->id >= 0)
                o = table_108->objs[f->id];
            if (o == 0) {
                f->used = 0;
                num_flash_370--;
            } else {
                unsigned long d = now - f->time;
                if (d > (unsigned long)f->ms) {
                    f->used = 0;
                    num_flash_370--;
                    o->flags_36 &= ~f->kind;
                } else if ((d & 0x100) == 0) {
                    o->flags_36 |= f->kind;
                } else {
                    o->flags_36 &= ~f->kind;
                }
            }
        }
    }
}

// 0x5D3AA0 — start a flash (selection blink) for object `id`: take the last
// free record of the +0x36C table (stamped with timeGetTime) and, when `clear`
// is set, rewind every running flash of that kind by one period.
MATCH_FUNC(0x5D3AA0)
void RGE_View::Flash_5D3AA0(int id, int ms, int kind, int clear)
{
    int found = 0;
    ViewFlash* slot = 0;
    for (int i = 0; i < max_flash_374; i++) {
        ViewFlash* f = &flash_36c[i];
        if (f->used == 0) {
            found = 1;
            slot = f;
        } else if (clear && f->kind == clear)
            f->time -= f->ms;
    }
    if (found) {
        slot->used = 1;
        slot->id = id;
        slot->time = timeGetTime();
        slot->ms = ms;
        slot->kind = kind;
        num_flash_370++;
    }
}

// 0x5D3B30 — slot +0x0C (set position/size): base body, recompute the tile
// grid and the back buffer, rebuild the three clip spans, clip the pointer.
MATCH_FUNC(0x5D3B30)
void RGE_View::SetPos_5D3B30(int x, int y, int w, int h)
{
    this->SetPosSize_4A0630(x, y, w, h);
    this->Sub_5D3F00();
    this->Sub_5D3CF0();
    this->last_x = -9999.0f;
    this->last_y = -9999.0f;
    delete (TClipSpan*)this->clip_18c;
    delete (TClipSpan*)this->clip_span_190;
    delete (TClipSpan*)this->clip_span_194;
    this->clip_18c = (int)new TClipSpan(w, h);
    this->clip_span_190 = (int)new TClipSpan(w, h);
    this->clip_span_194 = (int)new TClipSpan(w, h);
    if (g_mouse_pointer_66db7c && w > 0 && h > 0) {
        g_mouse_pointer_66db7c->SetHotRect_48A890(x, y, x + w, y + h);
        g_mouse_pointer_66db7c->SetHotRectOn_48A840(1);
    }
    this->SetRedraw_20(2);
}

// 0x5D3CC0 — destroy the cached back buffer (+0x338).
MATCH_FUNC(0x5D3CC0)
void RGE_View::FreeBack_5D3CC0()
{
    if (back) {
        delete back;
        back = 0;
    }
}

// 0x5D3CF0 — (re)create the "Terrain Buffer" back buffer at the panel size
// and the two 0x7C draw lists. Returns whether the buffer exists.
MATCH_FUNC(0x5D3CF0)
int RGE_View::Sub_5D3CF0()
{
    if (this->width_14 == 0 && this->height_18 == 0)
        return 1;
    if (this->back == 0) {
        this->back = new TDrawArea("Terrain Buffer", 0);
        if (this->back)
            this->back->Attach_45FB60((int)this->render_area_20->DrawSystem_0, this->width_14,
                                               this->height_18, 1, 0);
    }
    if (this->back && this->height_18 > 0) {
        this->back->SetSize_45FED0(this->width_14, this->height_18, 1);
        this->buf_x = 0;
        this->buf_y = 0;
        this->back->RotateRowPtrs_460570(0, 0);
        delete this->overlay_348;
        delete this->overlay_34c;
        int h = this->height_18 + 0x1c2;
        this->overlay_348 = new ViewOverlay(h * 2, h, 0x50, -200, this->height_18 + 0xf9, 0x28);
        this->overlay_34c = new ViewOverlay(h * 2, h, 0x50, -200, this->height_18 + 0xf9, 0x28);
        this->overlay_348->SetClip_5DC6A0(0, 0, this->width_14 - 1, this->height_18 - 1);
        this->overlay_34c->SetClip_5DC6A0(0, 0, this->width_14 - 1, this->height_18 - 1);
    }
    return this->back != 0;
}

// 0x5D3F00 — tile grid: columns/rows that fit the panel and the screen origin
// of the centre tile; all zero while hidden or without tile sizes. The
// centre clears follow the divisions so the zero lands in ebx.
MATCH_FUNC(0x5D3F00)
void RGE_View::Sub_5D3F00()
{
    if (this->visible_70 == 0 || this->tile_w == 0 || this->tile_h == 0) {
        this->rows = 0;
        this->cols = 0;
        this->org_x = 0;
        this->org_y = 0;
        this->centre_tx = 0;
        this->centre_ty = 0;
        this->centre_sx = 0;
        this->centre_sy = 0;
        return;
    }
    this->cols = this->width_14 / this->tile_w;
    this->rows = this->height_18 / this->tile_h;
    this->centre_sx = 0;
    this->centre_sy = 0;
    this->org_x = this->width_14 / 2 - this->half_w + this->rect_l_90;
    this->org_y = this->height_18 / 2 - this->half_h + this->rect_t_94;
}

MATCH_FUNC(0x5D3FE0)
void RGE_View::slot08_5D3FE0(int a)
{
    this->Hook_4A08C0(a);
    if (a == 2)
        scroll_cache_ok_146 = 0;
}

// 0x5D4000 — attach the object table: take its map, register with it and copy
// the tile metrics, then recompute the grid.
MATCH_FUNC(0x5D4000)
void RGE_View::SetTable_5D4000(ViewObjTable* t)
{
    this->table_108 = t;
    if (t) {
        this->map = t->map;
        this->map->RefreshAll_47C850();
        this->map->InitShapes_482D90(this);
        this->tile_w = this->map->tile_width_8eae;
        this->tile_h = this->map->tile_height_8eb0;
        this->half_w = this->map->half_tile_width_8eb4;
        this->half_h = this->map->half_tile_height_8eb2;
        this->elev_h = this->map->elev_height_8eb6;
        this->Sub_5D3F00();
    } else {
        this->map = 0;
        this->tile_w = 0;
        this->tile_h = 0;
        this->half_w = 0;
        this->half_h = 0;
        this->elev_h = 0;
        this->Sub_5D3F00();
    }
}

// 0x5D40C0 — set the world, force a re-centre and a full redraw.
MATCH_FUNC(0x5D40C0)
void RGE_View::SetWorld_5D40C0(ViewWorld* w)
{
    this->world = w;
    this->last_x = -9999.0f;
    this->last_y = -9999.0f;
    this->SetRedraw_20(2);
}

// 0x5D40F0 — move the highlighted map rect: clear the old one, mark the new
// one (flag 0x10) unless in game state 0x15, redraw.
MATCH_FUNC(0x5D40F0)
void RGE_View::SetRect_5D40F0(int x0, int y0, int x1, int y1)
{
    if (this->map && g_game_6645c4->game_state_1DC != 0x15)
        this->map->Fill_47C740(this->map_left_148, this->map_top_14c, this->map_right_150, this->map_bottom_154, 0);
    this->map_left_148 = x0;
    this->map_top_14c = y0;
    this->map_right_150 = x1;
    this->map_bottom_154 = y1;
    if (this->map && g_game_6645c4->game_state_1DC != 0x15)
        this->map->Fill_47C740(x0, y0, x1, y1, 0x10);
    this->SetRedraw_20(1);
}

// 0x5D4190 — the +0x148 map rect clamped into the map (0 when unset, all -1);
// sort orders the corners.
MATCH_FUNC(0x5D4190)
int RGE_View::GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int sort)
{
    *x0 = this->map_left_148;
    *y0 = this->map_top_14c;
    *x1 = this->map_right_150;
    *y1 = this->map_bottom_154;
    if (*x0 == -1 && *y0 == -1 && *x1 == -1 && *y1 == -1)
        return 0;
    if (*x0 < 0)
        *x0 = 0;
    else if (*x0 >= this->map->width)
        *x0 = this->map->width - 1;
    if (*y0 < 0)
        *y0 = 0;
    else if (*y0 >= this->map->height)
        *y0 = this->map->height - 1;
    if (*x1 < 0)
        *x1 = 0;
    else if (*x1 >= this->map->width)
        *x1 = this->map->width - 1;
    if (*y1 < 0)
        *y1 = 0;
    else if (*y1 >= this->map->height)
        *y1 = this->map->height - 1;
    if (sort) {
        int a = *x0;
        int b = *y0;
        int c = *x1;
        int d = *y1;
        *x0 = a < c ? a : c;
        *y0 = b < d ? b : d;
        *x1 = a > c ? a : c;
        *y1 = b > d ? b : d;
    }
    return 1;
}

MATCH_FUNC(0x5D42B0)
void RGE_View::Sub_5D42B0(TRect* area, TRect* old, int dx, int dy)
{
    TRect r = *area;
    int step_x = 0;
    int step_y = 0;
    int whole = 0;
    int n;
    if (dx == 0 && dy == 0)
        return;
    if (area->top > old->bottom || area->left > old->right || area->bottom < old->top ||
        area->right < old->left) {
        whole = 1;
        n = 1;
    } else {
        int w = area->right - area->left + 1;
        int h = area->bottom - area->top + 1;
        int ady = dy < 0 ? -dy : dy;
        int adx = dx < 0 ? -dx : dx;
        int nx = 9999;
        int ny = 9999;
        if (dy)
            ny = (ady + h - 1) / ady;
        if (dx)
            nx = (adx + w - 1) / adx;
        if (ny < nx) {
            n = ny;
            step_y = dy;
            if (dy < 0)
                r.top = area->bottom + dy + 1;
            else
                r.bottom = area->top + dy - 1;
        } else {
            n = nx;
            step_x = dx;
            if (dx < 0)
                r.left = area->right + dx + 1;
            else
                r.right = area->left + dx - 1;
        }
    }
    if (n > max_scrolls_2f8) {
        if (scrolls_2f0)
            free_5F90B0(scrolls_2f0);
        scrolls_2f0 = 0;
    }
    if (!scrolls_2f0) {
        scrolls_2f0 = (ViewScroll*)calloc_5F8FF0(n, sizeof(ViewScroll));
        max_scrolls_2f8 = n;
    }
    if (whole) {
        scrolls_2f0[0].src = *area;
        scrolls_2f0[0].dst = *old;
    } else {
        for (int i = 0; i < n; i++) {
            scrolls_2f0[i].src = r;
            scrolls_2f0[i].dst.top = r.top - dy;
            scrolls_2f0[i].dst.left = r.left - dx;
            scrolls_2f0[i].dst.bottom = r.bottom - dy;
            scrolls_2f0[i].dst.right = r.right - dx;
            r.top += step_y;
            r.bottom += step_y;
            r.left += step_x;
            r.right += step_x;
            if (r.top < area->top)
                r.top = area->top;
            if (r.left < area->left)
                r.left = area->left;
            if (r.right > area->right)
                r.right = area->right;
            if (r.bottom > area->bottom)
                r.bottom = area->bottom;
        }
    }
    scroll_blits_2ec = 1;
    num_scrolls_2f4 = n;
    cur_scroll_2fc = -1;
    scroll_ox_300 = rect_l_90;
    scroll_oy_304 = rect_t_94;
}

// 2026-12-23 wave 11: matched. The blit arm has its own copy of the tail (wave 10), and the HRESULT goes into
// `force` through a reference that is then tested and reset for a lost surface: C2 drops the test and the
// reset (nothing reads force after it) but keeps the original's dead `mov [esp+0x20],eax`. The exact test is a guess: any `if (hr ..) hr = 0;` compiles to the same bytes.
MATCH_FUNC(0x5D45E0)
void RGE_View::Sub_5D45E0(int force)
{
    if (!scroll_blits_2ec)
        return;
    if (!force && ((ViewSurface*)render_area_20->Surface_3C)->vt->GetBltStatus(((ViewSurface*)render_area_20->Surface_3C), 1))
        return;
    int i = ++cur_scroll_2fc;
    if (scrolls_2f0 && i >= 0 && i < num_scrolls_2f4) {
        ViewScroll* s = &scrolls_2f0[i];
        TRect rc;
        rc.top = s->src.top + scroll_oy_304;
        rc.left = s->src.left + scroll_ox_300;
        rc.bottom = s->src.bottom + scroll_oy_304 + 1;
        rc.right = s->src.right + scroll_ox_300 + 1;
        int x = s->dst.left + scroll_ox_300;
        int y = s->dst.top + scroll_oy_304;
        int& hr = force;
        hr = ((ViewSurface*)render_area_20->Surface_3C)->vt->BltFast(((ViewSurface*)render_area_20->Surface_3C), x, y, ((ViewSurface*)render_area_20->Surface_3C),
                                                &rc, 0x10);
        if (hr == (int)0x887601C2)   // DDERR_SURFACELOST
            hr = 0;
        if (cur_scroll_2fc + 1 < num_scrolls_2f4)
            return;
        scroll_blits_2ec = 0;
        return;
    }
    scroll_blits_2ec = 0;
}

// 0x5D46C0 — view::draw: redraw the map view. With nothing cached (+0x108 == 0)
// just clears the panel. Otherwise re-centres (0x5D4DC0) and, when the cached
// back buffer (+0x338) is still valid and the origin moved, scrolls it by the
// 8-aligned pixel delta, advances the ring-buffer origin (+0x2E4/+0x2E8) and
// records the up-to-two exposed strips as dirty rects (+0x2B4..+0x2DC).
// Catalog size 1247 is short: the body runs to 0x5D4DA6 (+ switch tables).
// WIP: register allocation in the delta/align block — original dy in bx, dx in cx,
// zero in edi (ours dx/dy in ax/dx), old_tx/old_sx in bx/esi (ours si/ebx), dst at
// [esp+0x40] (ours 0x50). The scroll stores go through int* so pnl_wid/pnl_hgt are
// re-read in the branches as in the original. Tail from the 460D40 call on matches.
// Bucket CONST (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// guided search 2026-12-17: blk 129 -> 100 via `src` (L1768) declared at the top of the block at L1799
// 2026-12-22 (wave 7, 100): the frame slots differ: the original has r2/src/dst/r1 at frame 0x10/0x20/0x30/0x40
// (dst before r1), ours r2/src/r1/dst (slotlog refs r2 37, src 18, r1 15, dst 14). Extra dst reads
// (`width_14 - dst.left` for `- dx`) fold away (identical bytes).
// 2026-12-22 wave 9 (100, analysis): frame > 0x80, so slots sort by refs*1000/size: the original's
// final code has dst 16 refs / r1 15 (ours dst 14: dst = 875 < r1 = 937). The 2 missing dst refs are the
// original's reloads of dst.right (and src.right) in the overlap test, i.e. register pressure there
// (dx/dy in cx/bx). Diagnostic only: an alias-breaking `((int*)&dst)[3] = height - 1;` makes C2 reload one
// dst field and flips the slot order to the original's (100 -> 77; a cast workaround, not applied).
WIP_FUNC(0x5D46C0)
void RGE_View::Draw_5D46C0()
{
    TRect r2;
    TRect r1;
    TRect dst;

    g_terrain_draw_count_77222c = 0;
    if (this->table_108 == 0) {
        this->BeginDraw_28(0);
        this->render_area_20->Fill_460180(this->clip_rect_24, this->color_f3);
        this->EndDraw_2C();
        return;
    }

    short old_ty = this->start_ty;
    short old_x = this->start_x;
    short old_y = this->start_y;
    short old_tx = this->start_tx;
    ((TClipSpan*)this->clip_18c)->Begin_523060();
    ((TClipSpan*)this->clip_span_190)->Begin_523060();
    ((TClipSpan*)this->clip_span_194)->Begin_523060();
    int old_sx = this->scroll_x;
    int old_sy = this->scroll_y;
    this->dirty2 = 0;
    this->dirty1 = 0;
    this->Sub_5D4DC0();
    this->BeginDraw_28(0);

    if (this->scroll_cache_ok_146 == 1 &&
        (this->start_tx != old_tx || this->start_ty != old_ty ||
         this->start_x != old_x || this->start_y != old_y)) {
        short dx = this->scroll_x - old_sx;
        short dy = this->scroll_y - old_sy;
        if (dx != 0 || dy != 0) {
            TRect src;
            dst.left = 0;
            dst.right = this->width_14 - 1;
            dst.top = 0;
            dst.bottom = this->height_18 - 1;
            src.right = dst.right + dx;
            src.left = dst.left + dx;
            src.top = dst.top + dy;
            src.bottom = dst.bottom + dy;
            if (src.bottom < dst.top || src.right < dst.left ||
                dst.bottom < src.top || dst.right < src.left) {
                this->scroll_cache_ok_146 = 0;
            } else {
                int adj;
                int* psx = &this->scroll_x;
                int* psy = &this->scroll_y;
                int w;
                int h;
                if (dx & 7) {
                    adj = src.left;
                    if (dx <= 0)
                        adj = src.left + 7;
                    adj = (adj & ~7) - src.left;
                    dx += adj;
                    *psx += adj;
                }
                if (dy & 7) {
                    adj = src.top;
                    if (dy <= 0)
                        adj = src.top + 7;
                    adj = (adj & ~7) - src.top;
                    dy += adj;
                    *psy += adj;
                }
                if (dx >= 0) {
                    src.left = 0;
                    dst.left = dx;
                    w = this->width_14 - dx;
                    dst.right = dst.left + w - 1;
                    src.right = src.left + w - 1;
                } else {
                    dst.left = 0;
                    src.left = -dx;
                    w = this->width_14 + dx;
                    dst.right = dst.left + w - 1;
                    src.right = src.left + w - 1;
                }
                if (dy >= 0) {
                    src.top = 0;
                    dst.top = dy;
                    h = this->height_18 - dy;
                    dst.bottom = dst.top + h - 1;
                    src.bottom = src.top + h - 1;
                } else {
                    dst.top = 0;
                    src.top = -dy;
                    h = this->height_18 + dy;
                    dst.bottom = dst.top + h - 1;
                    src.bottom = src.top + h - 1;
                }

                if (((ViewDrawSys*)this->render_area_20->DrawSystem_0)->f3c != 1 && this->render_area_20->InVideoMem_E8 != 0) {
                    this->Sub_5D42B0(&dst, &src, dx, dy);
                    if (g_mouse_pointer_66db7c != 0)
                        g_mouse_pointer_66db7c->Poll_48B5B0();
                    if (this->scroll_blits_2ec != 0)
                        this->Sub_5D45E0(0);
                } else {
                    this->render_area_20->Scroll_460D40((int*)&dst, (int*)&src, dx, dy,
                                                     this->rect_l_90, this->rect_t_94);
                    this->scroll_blits_2ec = 0;
                }
                this->overlay_348->Scroll_5DCA40(dx, dy);

                this->buf_x += dx;
                if (this->buf_x >= this->back->Width) {
                    if (this->back->Lock_45FD90("view::draw", 1)) {
                        memcpy(this->back->RowPtrs_BC[0],
                               this->back->RowPtrs_BC[this->back->Height - 1] + this->back->Width,
                               this->buf_x - dx);
                        this->buf_x -= this->back->Width;
                        this->buf_y++;
                        if (this->buf_y >= this->back->Height)
                            this->buf_y = 0;
                        this->back->Unlock_45FE10("view::draw");
                    }
                } else if (this->buf_x < 0) {
                    if (this->back->Lock_45FD90("view::draw2", 1)) {
                        this->buf_x += this->back->Width;
                        this->buf_y--;
                        if (this->buf_y < 0)
                            this->buf_y = this->back->Height - 1;
                        memcpy(this->back->RowPtrs_BC[this->back->Height - 1] + this->back->Width,
                               this->back->RowPtrs_BC[0], this->buf_x);
                        this->back->Unlock_45FE10("view::draw3");
                    }
                }
                this->buf_y += dy;
                if (this->buf_y < 0)
                    this->buf_y += this->back->Height;
                if (this->buf_y >= this->back->Height)
                    this->buf_y -= this->back->Height;
                this->back->RotateRowPtrs_460570(this->buf_x, this->buf_y);

                if (src.left == 0) {
                    if (src.right == this->width_14 - 1) {
                        r1.left = -1;
                        if (src.top == 0) {
                            if (src.bottom == this->height_18 - 1) {
                                r2.left = -1;
                            } else {
                                r2.left = 0;
                                r2.top = src.bottom + 1;
                                r2.right = this->width_14 - 1;
                                r2.bottom = this->height_18 - 1;
                            }
                        } else {
                            r2.left = 0;
                            r2.top = 0;
                            r2.right = this->width_14 - 1;
                            r2.bottom = src.top - 1;
                        }
                    } else {
                        r1.left = src.right + 1;
                        r1.top = 0;
                        r1.right = this->width_14 - 1;
                        r1.bottom = this->height_18 - 1;
                        if (src.top == 0) {
                            if (src.bottom == this->height_18 - 1) {
                                r2.left = -1;
                            } else {
                                r2.left = 0;
                                r2.top = src.bottom + 1;
                                r2.right = src.right;
                                r2.bottom = this->height_18 - 1;
                            }
                        } else {
                            r2.left = 0;
                            r2.top = 0;
                            r2.right = src.right;
                            r2.bottom = src.top - 1;
                        }
                    }
                } else {
                    r1.left = 0;
                    r1.top = 0;
                    r1.right = src.left - 1;
                    r1.bottom = this->height_18 - 1;
                    if (src.top == 0) {
                        if (src.bottom == this->height_18 - 1) {
                            r2.left = -1;
                        } else {
                            r2.left = src.left;
                            r2.top = src.bottom + 1;
                            r2.right = this->width_14 - 1;
                            r2.bottom = this->height_18 - 1;
                        }
                    } else {
                        r2.left = src.left;
                        r2.top = 0;
                        r2.right = this->width_14 - 1;
                        r2.bottom = src.top - 1;
                    }
                }
                if (r1.left != -1) {
                    this->back->Fill_460360((int*)&r1, 0);
                    this->dirty1 = 1;
                    this->dirty1_rect = r1;
                }
                if (r2.left != -1) {
                    this->back->Fill_460360((int*)&r2, 0);
                    if (r1.left != -1) {
                        this->dirty2 = 1;
                        this->dirty2_rect = r2;
                    } else {
                        this->dirty1 = 1;
                        this->dirty1_rect = r2;
                    }
                }
            }
        }
    }

    if (g_mouse_pointer_66db7c != 0)
        g_mouse_pointer_66db7c->Poll_48B5B0();
    if (this->scroll_blits_2ec != 0)
        this->Sub_5D45E0(0);
    switch (g_game_6645c4->game_state_1DC) {
    case 9:
    case 10:
    case 19:
    case 22:
        this->Sub_5D5AB0();
        break;
    }
    if (this->scroll_cache_ok_146 == 0) {
        this->buf_x = 0;
        this->buf_y = 0;
        this->back->RotateRowPtrs_460570(this->buf_x, this->buf_y);
        this->back->Fill_460360(&this->back->ClipLeft, 0);
    }
    this->DrawView_5D5050(10, this->back);
    this->scroll_cache_ok_146 = 1;
    this->EndDraw_2C();
    g_view_draw_count_772228++;
}

// 0x5D4DC0 — re-centre the view when the world view centre (world+0x168/0x16C)
// moved: centre tile (+0x12E/+0x130), its screen origin (+0x126..+0x12C),
// scroll offset (+0xF8/+0xFC, mirrored to g_scroll_x_77221c/g_scroll_y_772220) and the top-left
// tile/pixel the diamond walk starts from (+0x132..+0x138).
// WIP: register allocation. The original keeps half_w/half_h in edi/ebx (ours
// bx/bp) and applies the start_ty -= a, -= b updates as separate memory RMWs.
// VC6 here folds a and b together. The FP part matches once the two products
// are separate locals (a1/a2); the `neg eax` and row-load scheduling differ by one slot.
// Original tail order: start_ty = centre_ty stored before centre_sy, then
// start_ty -= a (memory RMW), start_tx = centre_tx - a (in cx), start_tx += b /
// start_ty -= b (memory RMWs). Tried, all still fold a+b: that statement order,
// start_x before b, int a/b, half_w/half_h locals. Writing start_tx/ty through
// a short* stops the fold but VC6 then uses imul-from-memory (worse).
// Sweep 2: start_x computed before b is kept (49 -> 40 diff lines: the
// half_w*a product and a's live range now match; only a+b fold and the
// edi/ebx vs ebx/ebp roles remain). Hoisting `start_tx = centre_tx` below the
// cols read drops its first store as in the original, but costs 9 lines.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W10 (35 -> 27, 5 of them [0]-displacement display noise): hw/hh locals give
// the original's edi/ebx roles; a `short* tx` for start_tx gives the separate
// RMWs. Left: the original keeps start_tx/ty in this-> RMWs yet sinks the
// start_x/start_y stores to the end (ours: start_x stored before the b RMWs,
// pointer alias); `hw*a` destroys edi in the original. 64-variant brute force
// of pointer/this, init order, sx/sy locals: 27 is the floor.
// 2026-12-21 (wave 4, 24 -> 22): `fy *= 0.5f` after the org_x/org_y stores puts the fy fmul after the
// cdq like the original (scripted statement-order scan). Left: the a/b tail as above.
// 2026-12-21 (wave 5, 22 -> 21): start_tx/start_ty as plain this-> stores and RMWs, with start_x written
// through `short* px = &start_x` instead: that store keeps C2 from forwarding start_tx (the `+= b` stays
// a memory RMW like the original's) and lets the start_tx store sink. Left: hw*a is computed into a's
// register after `centre_tx - a` (orig into edi before it, a still live); every statement order of the
// a block is 27..35.
WIP_FUNC(0x5D4DC0)
void RGE_View::Sub_5D4DC0()
{
    ViewWorld* w = this->world;
    if (w == 0)
        return;
    if (w->view_x == this->last_x && w->view_y == this->last_y)
        return;
    this->centre_tx = (short)w->view_x;
    this->centre_ty = (short)w->view_y;
    float fx = w->view_x - this->centre_tx;
    float fy = w->view_y - this->centre_ty;
    this->last_x = w->view_x;
    this->last_y = w->view_y;
    fx *= 0.5f;
    this->org_x = this->width_14 / 2 + this->rect_l_90 - this->half_w;
    this->org_y = this->height_18 / 2 + this->rect_t_94 - this->half_h;
    fy *= 0.5f;
    float a1 = this->tile_w * fy;
    float a2 = this->tile_w * fx;
    short ox = -(short)(a1 + a2);
    short oy = -(short)((short)(this->tile_h * fy - this->tile_h * fx) + this->half_h);
    this->org_x += ox;
    this->org_y += oy;
    ViewTile* t = &this->map->rows[this->centre_ty][this->centre_tx];
    this->scroll_x = t->sx - this->org_x;
    this->scroll_y = this->elev_h * t->elevation + t->sy - this->org_y;
    g_scroll_x_77221c = this->scroll_x;
    g_scroll_y_772220 = this->scroll_y;
    short hw = this->half_w;
    short hh = this->half_h;
    this->centre_sx = (this->centre_ty + this->centre_tx) * hw + ox;
    short* px = &this->start_x;
    this->centre_sy = (this->centre_ty - this->centre_tx) * hh + oy;
    this->start_ty = this->centre_ty;
    short a = this->cols / 2 + 2;
    this->start_tx = this->centre_tx - a;
    this->start_ty -= a;
    *px = this->org_x - hw * a * 2;
    short b = this->rows / 2 + 1;
    this->start_tx += b;
    this->start_ty -= b;
    this->start_y = this->org_y - hh * b * 2;
}

// 0x5D5050 — run one view function (10: terrain via 0x5D6B70, else 0x5D6140)
// on `area` (default +0x20) under a draw_view lock. When drawing into the
// cached back buffer (+0x338) the clip rect, start point and origin are shifted
// to the buffer origin for the call and restored afterwards.
MATCH_FUNC(0x5D5050)
void RGE_View::DrawView_5D5050(unsigned char fn, TDrawArea* area)
{
    TRect r;
    if (area)
        this->area_100 = area;
    else
        this->area_100 = this->render_area_20;
    if (this->area_100 == this->back) {
        r.left = this->rect_l_90;
        r.top = this->rect_t_94;
        r.right = this->rect_r_98;
        r.bottom = this->rect_b_9c;
        this->start_x -= r.left;
        this->start_y -= r.top;
        this->rect_l_90 -= r.left;
        this->rect_t_94 -= r.top;
        this->rect_b_9c -= r.top;
        this->rect_r_98 -= r.left;
        this->scroll_x += r.left;
        this->scroll_y += r.top;
        g_scroll_x_77221c = this->scroll_x;
        g_scroll_y_772220 = this->scroll_y;
    }
    if (this->area_100->Lock_45FD90("view::draw_view", 1)) {
        if (fn == 10)
            DrawTerrain_5D6B70(10, r);
        else
            Pick_5D6140(fn, 0, 0, 0, 0, 0, 0, 0, 0);
        this->area_100->Unlock_45FE10("view::draw_view");
    }
    if (this->area_100 == this->back) {
        this->rect_l_90 += r.left;
        this->rect_t_94 += r.top;
        this->rect_r_98 += r.left;
        this->rect_b_9c += r.top;
        this->start_x += r.left;
        this->start_y += r.top;
        this->scroll_x -= r.left;
        this->scroll_y -= r.top;
        g_scroll_x_77221c = this->scroll_x;
        g_scroll_y_772220 = this->scroll_y;
    }
    this->area_100 = 0;
}

#ifndef MATCHED_NATIVE
// 2026-12-21 (wave 6, 250 -> 237): Screen's y and CheckPlacement's mode as locals before their calls
// (argg.py, greedy argloc; both are evaluated in that order anyway). Rejected: unnamed fx/fx0 (185) and
// fy before fx (214) convert pk.y before pk.x (the original's ftol order is x, y); `(short)` on the
// unsigned f/f2 steps (225).
// 2026-12-22 (wave 7, 237 -> 231): logic fix: the fourth search loop set `x1 = x0 + 5` after the x1
// clamp (a permuter "store swap"); the binary computes x1, clamps x0/x1, then y1 = y0 - 5 and clamps.
WIP_FUNC(0x5D5210)
void RGE_View::Preview_5D5210()
{
    short id = g_game_6645c4->field_424;
    if (id == -1)
        return;
    RGE_Master_Moving_Object* m = ((ViewWorld*)g_game_6645c4->CurrentPlayer_41F840())->objs_74[id];
    if (!m)
        return;
    TMousePt41F780 pt;
    g_game_6645c4->M_41F7F0(&pt);
    if (pt.x < rect_l_90 || pt.x > rect_r_98 || pt.y < rect_t_94 || pt.y > rect_b_9c)
        return;
    ViewPick pk;
    if (Pick_5D5BD0(0x28, 0, pt.x - rect_l_90, pt.y - rect_t_94, &pk, 0) != 0x33)
        return;
    short x, y, x0, y0, x1, y1, fg, fh;
    int k;
    int pass;
    if (g_game_6645c4->gameMode_1D8 != 7 && m->cls_16 == 0x27) {
        short cnt0 = 0;
        pass = 0;
        short fx = (short)pk.x;
        short fx0 = fx - 2;
        ViewMap* map = this->map;
        short fy = (short)pk.y;
        do {
            x0 = fx0;
            x1 = x0 + 5;
            if (x0 < 0)
                x0 = 0;
            if (x1 >= map->width)
                x1 = map->width - 1;
            y = fy;
            if (pass == 1)
                --y;
            else if (pass == 2)
                y++;
            if (y >= 0 && y < map->height)
                for (x = x0; x < x1; x++) {
                    ViewTile* t = &map->rows[y][x];
                    int n = t->num_objs;
                    for (k = 0; k < n; k++) {
                        ViewObject* o = t->objs[k];
                        if ((o->f8->cls_16 == 0x1b && (o->f35 == 2 || o->f35 == 0)) || o->f8->cls_16 == 0x27) {
                            cnt0++;
                            break;
                        }
                    }
                }
            if (cnt0 > 0)
                break;
        } while (++pass < 3);
        short cnt1 = 0;
        pass = 0;
        do {
            y0 = fy - 2;
            y1 = y0 + 5;
            if (y0 < 0)
                y0 = 0;
            if (y1 >= map->height)
                y1 = map->height - 1;
            x = fx;
            if (pass == 1)
                x--;
            else if (pass == 2)
                x++;
            if (x >= 0 && x < map->width)
                for (y = y0; y < y1; y++) {
                    ViewTile* t = &map->rows[y][x];
                    int n = t->num_objs;
                    for (k = 0; k < n; k++) {
                        ViewObject* o = t->objs[k];
                        if ((o->f8->cls_16 == 0x1b && (o->f35 == 2 || o->f35 == 1)) || o->f8->cls_16 == 0x27) {
                            cnt1++;
                            break;
                        }
                    }
                }
            if (cnt1 > 0)
                break;
        } while (++pass < 3);
        short cnt2 = 0;
        pass = 0;
        do {
            x0 = fx0;
            y0 = fy - 2;
            if (pass == 1)
                y0--;
            else if (pass == 2)
                x0--;
            x1 = x0 + 5;
            if (x0 < 0)
                x0 = 0;
            if (x1 >= map->width)
                x1 = map->width - 1;
            y1 = y0 + 5;
            if (y0 < 0)
                y0 = 0;
            if (y1 >= map->height)
                y1 = map->height - 1;
            for (x = x0, y = y0; x < x1 && y < y1; x++, y++) {
                ViewTile* t = &map->rows[y][x];
                int n = t->num_objs;
                for (k = 0; k < n; k++) {
                    ViewObject* o = t->objs[k];
                    if ((o->f8->cls_16 == 0x1b && (o->f35 == 2 || 4 == o->f35)) || o->f8->cls_16 == 0x27) {
                        cnt2++;
                        break;
                    }
                }
            }
            if (cnt2 != 0)
                break;
        } while (++pass < 3);
        short cnt3 = 0;
        pass = 0;
        fy += 2;
        do {
            x0 = fx0;
            y0 = fy;
            if (pass == 1)
                x0--;
            else if (pass == 2)
                y0++;
            x1 = x0 + 5;
            if (x0 < 0)
                x0 = 0;
            if (x1 >= map->width)
                x1 = map->width - 1;
            y1 = y0 - 5;
            if (y1 < 0)
                y1 = 0;
            if (y0 >= map->height)
                y0 = map->height - 1;
            for (x = x0, y = y0; x < x1 && y > y1; x++, y--) {
                ViewTile* t = &map->rows[y][x];
                int n = t->num_objs;
                for (k = 0; k < n; k++) {
                    ViewObject* o = t->objs[k];
                    if ((o->f8->cls_16 == 0x1b && (o->f35 == 2 || o->f35 == 4)) || o->f8->cls_16 == 0x27) {
                        cnt3++;
                        break;
                    }
                }
            }
            if (0 != cnt3)
                break;
        } while (++pass < 3);
        if (cnt0 > 0 || cnt1 > 0 || cnt2 > 0 || cnt3 > 0) {
            short gate;
            if (cnt0 > cnt1 && cnt0 > cnt2 && cnt0 > cnt3)
                gate = 0x1e7;
            else if (cnt1 > cnt0 && cnt1 > cnt2 && cnt1 > cnt3)
                gate = 0x1ea;
            else if (cnt2 > cnt0 && cnt2 > cnt1 && cnt2 > cnt3)
                gate = 0x299;
            else if (cnt3 > cnt0 && cnt3 > cnt1 && cnt3 > cnt2)
                gate = 0x2a1;
            else
                goto place;
            g_game_6645c4->field_424 = gate;
            g_game_6645c4->field_428 = 0;
            g_game_6645c4->field_426 = 0;
            m = ((ViewWorld*)g_game_6645c4->CurrentPlayer_41F840())->objs_74[gate];
            if (!m)
                return;
        }
    }
place:
    ((C_vt621110_VT*)m)->Snap_28(&pk.x, &pk.y, (S47A930Arg*)table_108, 0);
    short sx, sy;
    short py = (short)pk.y;
    if (!Screen_5D6000((short)pk.x, py, &sx, &sy, 1))
        return;
    m->Footprint_47AAE0(table_108, pk.x, pk.y, &x, &y, &x0, &y0, &x1, &y1, &fg, &fh);
    unsigned char tm = TMode_5D5210(m);
    char ok = ((C_vt621110_VT*)m)->CheckPlacement_24(
        (S47A080Player*)g_game_6645c4->CurrentPlayer_41F840(), pk.x, pk.y, 0, 1, tm, 0, 1, 1, 1,
        (S47A080Obj*)(g_game_6645c4->field_428 ? world->sel_1a4 : 0), 0);
    short res = (unsigned char)ok;
    if (res == 0) {
        g_shape_draw_flags_74079c = 5;
    } else {
        unsigned f = (table_108->f10 >> 7) & 7;
        if (f < 4)
            f += 0x22;
        else
            f = 0x2a - f;
        g_shape_draw_flags_74079c = (f << 4) | 9;
        if (res == 9 && g_game_6645c4->gameMode_1D8 == 7 && g_game_6645c4->game_state_1DC == 8) {
            unsigned f2 = (table_108->f10 >> 8) & 3;
            if (f2 < 4)
                f2 += 0x33;
            else
                f2 = 0x37 - f2;
            g_shape_draw_flags_74079c = (f2 << 4) | 9;
        }
    }
    sx += (x - x1) / 2 + x1;
    sy += (y0 - fh) / 2 + fh;
    if (m->standing_graphic_18) {
        g_shape_draw_key_7407a0 = sy;
        int fl = m->selection_effect_b4 & 1;
        char col = g_65e3c5;
        if (res)
            col = g_color_background_65e3c7;
        if (g_game_6645c4->game_state_1DC == 8 && g_game_6645c4->field_1E0 == 1 && preview_178) {
            ((C_vt621110_VT*)m)->Outline_38(render_area_20, sx, sy, preview_178->owner_0c->player_color_158, preview_178->f35,
                                            0, fl, col);
        } else {
            int a6 = 0;
            int a5 = 0;
            if (m->standing_graphic_18 && (m->standing_graphic_18->sequence_type_70 & 4)) {
                if (m->standing_graphic_18->count_60 == 1)
                    a6 = g_game_6645c4->field_426;
                else
                    a5 = g_game_6645c4->field_426;
            }
            ((C_vt621110_VT*)m)->Outline_38(render_area_20, sx, sy,
                                            ((ViewWorld*)g_game_6645c4->CurrentPlayer_41F840())->player_color_158, a5, a6,
                                            fl, col);
        }
    }
    g_shape_draw_flags_74079c = 0;
}
#endif

// 0x5D5AB0 — editor brush outline: reset the map rect (0x5D40F0), pick the tile
// under the mouse (0x5D5BD0 mode 0x28) and, on a hit, set the rect to the
// brush square around it (game screen 0x13: snapped to 3x3 cells, size 3;
// otherwise the game object's +0x42E brush size).
MATCH_FUNC(0x5D5AB0)
void RGE_View::Sub_5D5AB0()
{
    TMousePt41F780 pt;
    ViewPick pk;
    SetRect_5D40F0(-1, -1, -1, -1);
    g_game_6645c4->M_41F7F0(&pt);
    if (pt.x >= rect_l_90 && pt.x <= rect_r_98 && pt.y >= rect_t_94 && pt.y <= rect_b_9c &&
        Pick_5D5BD0(0x28, 0, pt.x, pt.y, &pk, 0) == 0x33) {
        short size;
        if (g_game_6645c4->game_state_1DC == 0x13) {
            pk.x = (float)((int)(pk.x * 0.33333334f) * 3) + 1.0f;
            pk.y = (float)((int)(pk.y * 0.33333334f) * 3) + 1.0f;
            size = 3;
        } else
            size = g_game_6645c4->editorBrushSize_42E;
        int x = (int)pk.x;
        int y = (int)pk.y;
        int h = size >> 1;
        SetRect_5D40F0(x - h, y - h, x + h, y + h);
    }
}

#pragma intrinsic(memset)
// 0x5D5BD0 — tile/object pick at screen (x, y) through the diamond walk
// 0x5D6140: zero the result (inline memset), run the walk with the result's
// fields as outs, then store the found object (0x34) or tile data (0x33).
MATCH_FUNC(0x5D5BD0)
char RGE_View::Pick_5D5BD0(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                         ViewObject* sel)
{
    int pa[2];
    int pb[2];
    ViewObject* obj = (mode != 0x28) ? sel : 0;
    pb[0] = x;
    pb[1] = y;
    pa[0] = x;
    pa[1] = y;
    memset(out, 0, sizeof(ViewPick));
    char r = (char)this->Pick_5D6140(mode, level, (ViewPoint*)pb, (int)pa, (void**)&obj,
                                     &out->x, &out->y, &out->sx, &out->sy);
    if (r == 0x34)
        out->obj = obj;
    else if (r == 0x33)
        out->f10 = (int)obj;
    return r;
}

#define VIEW_MIN(a, b) ((a) < (b) ? (a) : (b))
#pragma function(memset)
MATCH_FUNC(0x5D5C70)
char RGE_View::Select_5D5C70(int a1, int x0, int y0, int x1, int y1)
{
    int any = 0;
    int count = this->Collect_118(x0, y0, x1, y1, 10, 0x14, world->f9c, a1, 1);
    int first = 1;
    int i;
    ViewObject* obj;
    for (i = 0; i < count; i++) {
        if (g_view_hits_771f08[i].id == -1)
            continue;
        obj = table_108->objs[g_view_hits_771f08[i].id];
        if (obj == 0 || obj->f48 >= 7)
            continue;
        if (obj->f8->type_04 == 0x50 && obj->f1c4 != 0)
            obj = (ViewObject*)obj->f1c4;
        if (first) {
            if (world->sel_1a4 != 0 &&
                (world->sel_1a4->owner_0c != world || world->Level_4ADD10() != obj->f8->interaction_mode_95))
                world->Unsel_4AD800();
            first = 0;
        }
        if (!world->Sel_4AD680(obj, 0))
            break;
        any = 1;
    }
    if (any)
        return 1;
    int r = VIEW_MIN(VIEW_MIN(x1 - x0, y1 - y0), 50);
    count = this->Collect_114((x1 - x0) / 2 + x0, (y1 - y0) / 2 + y0, 10, 0x14, r, 4, 1);
    if (count != 0) {
        ViewObject* best = 0;
        int best_score = 0;
        for (i = 0; i < count; i++) {
            if (g_view_hits_771f08[i].id < 0)
                continue;
            obj = table_108->objs[g_view_hits_771f08[i].id];
            if (obj == 0 || obj->f48 >= 7 || obj->f8->interaction_mode_95 < 2)
                continue;
            if (map->f8ecd == 0 && this->IsLocal_f4(obj) == 0 &&
                world->vis->Get_5DDB50((int)obj->f38, (int)obj->f3c) != 0xf)
                continue;
            int s = this->Score_f8(obj, g_view_hits_771f08[i].level);
            if (obj->owner_0c == world)
                s += 5;
            if (s > best_score) {
                best = obj;
                best_score = s;
            }
        }
        if (best != 0) {
            if (best->f8->type_04 == 0x50 && best->f1c4 != 0)
                best = (ViewObject*)best->f1c4;
            if (world->sel_1a4 != 0 &&
                (world->sel_1a4->owner_0c != world || world->Level_4ADD10() != best->f8->interaction_mode_95))
                world->Unsel_4AD800();
            if (world->Sel_4AD680(best, 0))
                return 1;
        }
    }
    return 0;
}

// 0x5D5F30 — cursor for `obj` under command `mode` by its master's +0x95
// class: 5 while it is the highlighted object, else per class 2/3/4.
MATCH_FUNC(0x5D5F30)
int RGE_View::Cursor_5D5F30(ViewObject* obj, int mode)
{
    unsigned char cls = obj->f8->interaction_mode_95;
    int sel;
    if (highlight_on_350 && highlight_id_354 == obj->id_04)
        sel = 1;
    else
        sel = 0;
    int r = 0;
    switch (cls) {
    default:
        return 1;
    case 4:
        if (sel)
            return 5;
        if (mode == 1 || mode == 2)
            return 4;
        return (mode == 3) + 2;
    case 3:
        if (sel)
            return 5;
        if (mode == 1)
            r = 3;
        break;
    case 2:
        if (sel)
            return 5;
        if (mode == 1 || mode == 2)
            r = 3;
        else if (mode == 3)
            r = 2;
        break;
    }
    return r;
}

// 0x5D6000 — screen position of tile (tx, ty) relative to the scroll origin
// (+0xF8/+0xFC), optionally lifted to the elevated surface (`elev`: half the
// elevation step, minus a full step on slope shapes 3/5/6/11). Returns 0 off
// the map.
MATCH_FUNC(0x5D6000)
int RGE_View::Screen_5D6000(short tx, short ty, short* out_x, short* out_y, int elev)
{
    if (out_x)
        *out_x = 0;
    if (out_y)
        *out_y = 0;
    if (tx < 0 || tx >= map->width || ty < 0 || ty >= map->height)
        return 0;
    ViewTile* t = &map->rows[ty][tx];
    if (!t)
        return 0;
    int x = t->sx - scroll_x;
    int y = map->tile_sizes[t->terrain].dy - scroll_y + t->sy;
    if (elev) {
        if (t->terrain)
            y += elev_h / 2;
        if (t->terrain == 6)
            y -= elev_h;
        if (t->terrain == 5)
            y -= elev_h;
        if (t->terrain == 3)
            y -= elev_h;
        if (t->terrain == 11)
            y -= elev_h;
    }
    *out_x = x;
    *out_y = y;
    return 1;
}

// 0x5D6120 — visible tile columns/rows (+0x122/+0x124).
MATCH_FUNC(0x5D6120)
void RGE_View::GetSize_5D6120(unsigned short* a, unsigned short* b)
{
    *a = *(unsigned short*)&this->cols;
    *b = *(unsigned short*)&this->rows;
}

// 0x5D6140 — walk the visible diamond (rows x cols of tiles from the view
// origin at +0x132..+0x138) for pick/paint mode `mode` (+0x144): clears or
// counts terrain flags (modes 0xA/0xB/0xE), runs the cursor hooks (0x15/0x1E..
// 0x20), picks an object (0x29..0x2C via 0x5DA460), or hit-tests a tile
// (0x28/0x2A via 0x5DA370, 0x3C by tile coords). Returns 0x32 nothing,
// 0x33 tile, 0x34 object.
// logic-check 2026-12-17: +0x33 immediate flag is a false positive; both sides
// have mov eax,0x33 (ours at 0x0a0b past the original size cutoff 0xA07, orig
// at 0x09fb) due to the 0x17-byte block-layout shift.
// WIP: one block-layout miss — the out-of-map block (mode 0x28/0x2A) is placed
// after the visible-A call in the original (and its 0x28 edge reuses the shared
// `vis = 0` block); VC6 here places it before the `vis != 0` test, 0x17 bytes
// longer. Everything else (registers, frame, switches) is identical.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// blk-near 2026-12-17: 4 tries + guided_search, best blk 4 (baseline), no drop.
// Left: out-of-map block sits before vis!=0 test vs after visible-A call; tried arm inversion, bounds inversion,
// inner vis arm swap, out-of-map mode inversion, combined vis==0 conditions; all same blk 4.
// close-WIP 2026-12-18: the layout comes from the flow graph, not the source order: a goto form with the
// inner else arm after the outer else (exact orig IL order) is still blk 4. In the orig the 0x28 edge `je`s to
// the mode-0xb path's `vis = 0` block (0x2e6), only 0x2a falls into its own copy; split `if (0x28) vis = 0;
// else if (0x2a) vis = 0; else continue;` gives 0x28 its own inline copy (blk 7), goto into the shared store 82.
WIP_FUNC(0x5D6140)
int RGE_View::Pick_5D6140(unsigned char mode_, unsigned char mode2_, ViewPoint* pt, int a4,
                        void** out_obj, float* out_x, float* out_y,
                        short* out_sx, short* out_sy)
{
    int tgt_x = 0;
    int tgt_y = 0;
    int min_x = 0;
    int min_y = 0;
    int max_x = 0;
    int max_y = 0;
    ViewObject* prev = 0;
    ViewObject* best = 0;
    int ra, rb;
    unsigned char result;
    short i;

    this->mode = mode_;
    this->mode2 = mode2_;
    if (mode_ == 10 && this->f104 != 0) {
        for (i = 0; i < this->map->num_terrains; i++)
            this->map->terrains[i].fd9 = 0;
    }
    this->world->rect_ac.Get_4AF0B0(&rb, &ra);

    result = 0x32;
    if (this->mode == 0x28 || this->mode == 0x3c || this->mode == 0x29 || this->mode == 0x2a ||
        this->mode == 0x2b || this->mode == 0x2c) {
        if (this->mode == 0x3c) {
            tgt_x = (int)*out_x;
            tgt_y = (int)*out_y;
        }
        *out_x = 0.0f;
        *out_y = 0.0f;
        *out_sx = 0;
        *out_sy = 0;
        if (this->mode == 0x29 || this->mode == 0x2a || this->mode == 0x2b || this->mode == 0x2c)
            prev = (ViewObject*)*out_obj;
        best = 0;
        *out_obj = 0;
    }

    if (this->mode == 0xe) {
        if (!GetRect_5D4190(&min_x, &min_y, &max_x, &max_y, 1))
            return 0;
    }

    short row_x = this->start_x;
    short sy = this->start_y;
    short row_tx = this->start_tx;
    short row_ty = this->start_ty;
    short cols = this->cols + 4;
    short rows = (short)((this->rows + 6) * 2);
    short lim = cols;
    unsigned char state = 4;
    short row;
    for (row = 0; row < rows; row++) {
        short sx = row_x;
        short tx = row_tx;
        short ty = row_ty;
        short col;
        for (col = 0; col < lim; sx += this->tile_w, tx++, ty++, col++) {
            int inmap;
            unsigned char vis;
            ViewTile* tile;
            unsigned char terr;
            unsigned char elev;
            if (tx >= 0 && tx < this->map->width && ty >= 0 && ty < this->map->height) {
                inmap = 1;
                if (this->world->vis != 0 && this->map->f8ecd == 0) {
                    vis = this->world->vis->Get_5DDB50(tx, ty);
                    if (this->mode == 0x1e || this->mode == 0x1f)
                        vis = 0xf;
                } else {
                    vis = this->world->vis->Get_5DDB50(tx, ty);
                    if (vis == 0)
                        vis = 0x80;
                }
                if ((this->mode == 0xb &&
                     this->map->rows[ty][tx].f9 == this->map->rows[ty][tx].f7) ||
                    (vis != 0xf && vis != 0x80))
                    vis = 0;
            } else {
                inmap = 0;
                if (this->mode != 0x28 && this->mode != 0x2a)
                    continue;
                vis = 0;
            }
            if (vis == 0) {
                if (this->mode != 0xe && this->mode != 0x28 && this->mode != 0x3c && this->mode != 0x2a)
                    continue;
                if (!inmap) {
                    tile = 0;
                    terr = 0;
                    elev = 0;
                    goto have_tile;
                }
            }
            tile = &this->map->rows[ty][tx];
            terr = tile->terrain;
            elev = tile->elevation;
        have_tile:
            short tsy = (short)(sy - elev * this->elev_h);
            switch (terr) {
            case 2: case 6: case 8: case 10: case 14: case 15: case 16:
                tsy -= this->elev_h;
                break;
            }
            int clipped;
            if (sx > this->rect_r_98 || tsy > this->rect_b_9c ||
                sx + this->map->tile_sizes[terr].w <= this->rect_l_90 ||
                tsy + this->map->tile_sizes[terr].h <= this->rect_t_94 ||
                (this->mode == 0xe && (tx < min_x || tx > max_x || ty < min_y || ty > max_y)))
                clipped = 1;
            else
                clipped = 0;

            if (this->mode == 0xa || this->mode == 0x1e || this->mode == 0x1f || this->mode == 0x20 ||
                this->mode == 0x15 || this->mode == 0xb || this->mode == 0xe) {
                if (!clipped && (this->mode == 0xa || this->mode == 0xb || this->mode == 0xe)) {
                    ViewMap* map = this->map;
                    unsigned char t = tile->terrain_5;
                    short r = map->terrains[t].replacement_14c;
                    if (r != -1)
                        t = (unsigned char)r;
                    if (this->mode == 0xa && this->f104 != 0 && t < map->num_terrains)
                        map->terrains[t].fd9++;
                    if (this->mode == 0xb)
                        tile->f7 = tile->f9;
                }
                if (vis == 0xf || vis == 0x80) {
                    if (this->mode == 0x1e || this->mode == 0x1f || this->mode == 0x20 || this->mode == 0x15) {
                        if (this->mode == 0x1e) {
                            this->area_100->CurClipSpans_D0 = (TClipSpan*)(this->clip_span_190);
                            g_shape_draw_flags_74079c = 1;
                            this->area_100->CurClipSpans_D0 = (TClipSpan*)(this->clip_18c);
                            g_shape_draw_flags_74079c = 0;
                            this->area_100->CurClipSpans_D0 = (TClipSpan*)(((int)this->area_100->ClipSpans_CC));
                        }
                        if (this->mode == 0x1f) {
                            this->area_100->CurClipSpans_D0 = (TClipSpan*)(this->clip_span_190);
                            g_shape_draw_flags_74079c = 1;
                            this->area_100->CurClipSpans_D0 = (TClipSpan*)(this->clip_18c);
                            g_shape_draw_flags_74079c = 0;
                            this->area_100->CurClipSpans_D0 = (TClipSpan*)(((int)this->area_100->ClipSpans_CC));
                        }
                        if (this->mode == 0x20 || this->mode == 0x15)
                            g_shape_draw_flags_74079c = 0;
                    }
                }
                continue;
            }

            if (vis == 0xf || vis == 0x80) {
                if (this->mode == 0x29 || this->mode == 0x2a || this->mode == 0x2b || this->mode == 0x2c) {
                    char flag;
                    if (vis == 0xf || (vis == 0x80 && this->map->f8ece == 0))
                        flag = 0;
                    else
                        flag = 1;
                    ViewObject* obj = Find_5DA460(tile, sx, sy, tx, ty, pt, a4, out_sx, out_sy, prev, flag);
                    if (obj != 0) {
                        if (this->mode == 0x2c) {
                            result = 0x34;
                        } else {
                            if (prev != 0 && obj == prev && result == 0x34) {
                                *out_obj = best;
                                return 0x34;
                            }
                            if (best == 0 || obj->f8->interaction_mode_95 >= best->f8->interaction_mode_95 ||
                                (best == prev && obj != prev)) {
                                best = obj;
                                *out_x = obj->f38;
                                *out_y = obj->f3c;
                                result = 0x34;
                            }
                        }
                    }
                }
            }
            if (this->mode == 0x28 || (this->mode == 0x2a && result == 0x32)) {
                if (Hit_5DA370(tile, sx, tsy, tx, ty, (int*)pt)) {
                    if (tile != 0) {
                        this->map->Sub_481410((short)(pt->x - sx), (short)(pt->y - tsy), tile, out_x, out_y);
                        *out_x += (float)tx;
                        *out_y += (float)ty;
                    } else {
                        *out_x = (float)tx;
                        *out_y = (float)ty;
                    }
                    *out_sx = sx;
                    *out_sy = tsy;
                    result = 0x33;
                    *out_obj = tile;
                }
            } else if (this->mode == 0x3c) {
                if (tx == (short)tgt_x && ty == (short)tgt_y) {
                    *out_x = (float)tx;
                    *out_y = (float)ty;
                    *out_sx = sx;
                    *out_sy = tsy;
                    *out_obj = tile;
                    return 0x33;
                }
            }
        }
        if (state == 1 && lim == cols)
            state = 2;
        switch (state) {
        case 1:
            lim++;
            row_x -= this->half_w;
            row_tx--;
            break;
        case 2:
            lim--;
            row_x += this->half_w;
            row_ty++;
            break;
        case 3:
            row_x -= this->half_w;
            state = 4;
            row_tx--;
            break;
        case 4:
            row_x += this->half_w;
            row_ty++;
            state = 3;
            break;
        }
        sy += this->half_h;
    }

    if (this->mode == 0xa) {
        for (i = 0; i < this->map->num_terrains; i++)
            this->map->terrains[i].fd8 = 0;
    }
    if ((this->mode == 0x29 || this->mode == 0x2a || this->mode == 0x2b) && result == 0x34)
        *out_obj = best;
    return result;
}

MATCH_FUNC(0x5D6B70)
int V5D_View::DrawTerrain_5D6B70(unsigned char flag, int dx, int dy, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    int pt[2];
    int tx, ty;
    TRect rc;
    V5D_Pick out;
    if (this->f370 > 0)
        Tick_5D3A00();

    int col_start = this->f136;
    int rows = this->f124 * 2 + 12;
    int row_start = this->f138;
    int cols = this->f122 + 5;
    int w = this->map->width;
    int h = this->map->height;
    this->b144 = flag;
    int t;
    for (t = 0; t < this->map->num_terrains; t++)
        this->map->terrain[t].used = 0;
    int i;

    int emask = this->player_10c->f120;
    int vmask = this->player_10c->f124;
    g_explored_mask_77220c = emask;
    g_visible_mask_772210 = vmask;
    g_draw_list_7407b0 = this->draw_list_34c;
    this->draw_list_34c->Clear_5DCBB0();

    int last_clip = -1;
    cols += 8;
    row_start -= 8;
    rows += 12;
    int all_explored;
    if (this->player_10c->f88 && !this->map->b8ecd)
        all_explored = 0;
    else
        all_explored = 1;

    for (i = 0; i < rows; i++) {
        int c = col_start;
        int r = row_start;
        if ((i & 3) == 3 && g_mouse_pointer_66db7c)
            g_mouse_pointer_66db7c->Poll_48B5B0();
        if ((i & 1) == 1 && this->f2ec)
            Flush_5D45E0(0);
        int j;
        for (j = 0; j < cols; c++, r++, j++) {
            if (r < 0 || c < 0)
                continue;
            if (r >= h || c >= w) {
                j = cols;
                continue;
            }
            V5D_Tile* tile = &this->map->rows[r][c];
            int x = tile->sx - this->origin_x;
            int y = tile->sy - this->origin_y;
            int x2 = this->tile_w + x;
            int y2 = this->map->elev[tile->height].c + y;
            int vbits = g_vis_rows_77227c[r][c];
            unsigned char vis;
            if (vbits & vmask)
                vis = 15;
            else if (!(vbits & emask) && !all_explored) {
                vis = 0;
                tile->last_vis = 0;
                goto objects;
            } else
                vis = this->map->fog ? 0x80 : 15;

            if (x > this->right || y > this->bottom || x2 <= this->left || y2 <= this->top)
                goto objects;
            {
                unsigned char terrain = tile->terrain;
                if (this->f104 && terrain < this->map->num_terrains)
                    this->map->terrain[terrain].used++;
                int shape_a = -1;
                int shape_b = -1;
                int clip = 0;
                int clip2 = 0;
                if (this->b146 && tile->last_vis == vis) {
                    if (vis == 15) {
                        if (!this->map->fog)
                            shape_a = 0;
                        else
                            shape_a = Shape_5D8990(c, r, w, h, vmask, 0);
                        if (tile->b8 != shape_a)
                            goto draw;
                    }
                    if (vis == 15 || vis == 0x80) {
                        if (all_explored)
                            shape_b = 0;
                        else
                            shape_b = Shape_5D8990(c, r, w, h, emask, 1);
                        if (tile->be != shape_b)
                            goto draw;
                    }
                    if (!this->f2b4)
                        goto objects;
                    if (this->f2b8)
                        clip2 = x <= this->f2d4 && x2 >= this->f2cc && y <= this->f2d8 && y2 >= this->f2d0;
                    if (x <= this->f2c4 && x2 >= this->f2bc && y <= this->f2c8 && y2 >= this->f2c0)
                        clip = 1;
                    else {
                        if (!clip2)
                            goto objects;
                        clip2 = 0;
                        clip = 2;
                    }
                }
            draw:
                {
                    V5D_Pair* tblA = this->f198[tile->height];
                    int* tblB = this->f19c[tile->height];
                    if (!this->map->fog)
                        shape_a = 0;
                    if (all_explored)
                        shape_b = 0;
                    if (shape_a == -1) {
                        if (vis == 15)
                            shape_a = Shape_5D8990(c, r, w, h, vmask, 0);
                        else
                            shape_a = 0;
                    }
                    if (shape_b == -1)
                        shape_b = vis ? Shape_5D8990(c, r, w, h, emask, 1) : 0;
                    int a = tblA[shape_a].a;
                    int b = tblA[shape_a].b;
                    int ov = tblB[shape_b];
                    int drawA, drawB;
                    if (vis == 0x80) {
                        drawB = 1;
                        drawA = 0;
                        b = tblA->a;
                    } else {
                        drawA = a != 0;
                        drawB = b != 0;
                    }
                    int drawOv = shape_b > 0 && ov;
                    if (clip != last_clip) {
                        if (clip == 0) {
                            this->f18c->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
                            this->f190->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
                        } else if (clip == 1) {
                            this->f18c->SetRect_522FF0(this->f2bc, this->f2c0, this->f2c4, this->f2c8);
                            this->f190->SetRect_522FF0(this->f2bc, this->f2c0, this->f2c4, this->f2c8);
                        } else if (clip == 2) {
                            this->f18c->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                            this->f190->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        }
                        last_clip = clip;
                    }
                    if (drawA)
                        this->f18c->Line_523700(a, x, y);
                    if (drawB)
                        this->f190->Line_523700(b, x, y);
                    if (drawOv) {
                        if (drawA)
                            this->f18c->Over_523750(ov, x, y);
                        if (drawB)
                            this->f190->Over_523750(ov, x, y);
                    }
                    if (clip2) {
                        this->f18c->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        this->f190->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        last_clip = 2;
                        if (drawA)
                            this->f18c->Line_523700(a, x, y);
                        if (drawB)
                            this->f190->Line_523700(b, x, y);
                        if (drawOv) {
                            if (drawA)
                                this->f18c->Over_523750(ov, x, y);
                            if (drawB)
                                this->f190->Over_523750(ov, x, y);
                        }
                    }
                    terrain = tile->terrain;
                    short alt = this->map->terrain[terrain].f14c;
                    if (alt != -1)
                        terrain = (unsigned char)alt;
                    tile->b8 = (unsigned char)shape_a;
                    tile->last_vis = vis;
                    tile->b9 = vis;
                    tile->be = (unsigned char)shape_b;
                    tile->ba &= 0xbf;
                    ((RGE_View*)this)->DrawTerrain_5D8B30((ViewTile*)tile, terrain, x, y, c, r, vis, drawA, drawB);
                    g_terrain_draw_count_77222c++;
                }
            }
        objects:
            if (tile) {
                g_drawing_terrain_7407ac = 1;
                if (vis == 0)
                    this->draw_list_34c->Prep_5DC550(0, 5);
                if (vis != 15)
                    g_shape_draw_flags_74079c = 1;
                this->map->DrawTile_482BB0(tile, this->f338, x, y + tile->b6 * this->tile_hh,
                                           this->draw_list_34c, vis);
                this->draw_list_34c->Prep_5DC550(0, 0x28);
                g_shape_draw_flags_74079c = 0;
                if (tile->objs)
                    this->table_108->f70->Draw_524810(tile->objs, x, y + tile->b6 * this->tile_hh,
                                                 this->f338, vis);
                g_drawing_terrain_7407ac = 0;
            }
        }
        if ((i & 1) != 1)
            col_start--;
        else
            row_start++;
    }

    while (this->f2ec)
        Flush_5D45E0(1);
    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Poll_48B5B0();

    this->left += dx;
    this->top += dy;
    this->right += dx;
    this->bottom += dy;
    g_drawing_terrain_7407ac = 1;
    if (this->b16c == 2)
        this->draw_list_34c->Add_5DC8F0(4, 0x14, this->mouse_x_c8 - dx, this->mouse_y_cc - dy, this->f170 - dx,
                               this->f174 - dy, 0, 0, 0, 0, 0x28, 0xff, 0);
    int st = g_game_6645c4->game_state_1DC;
    if (st == 1 || (st > 6 && st <= 8))
        Hook_110();
    if (g_game_6645c4->game_state_1DC == 0x15)
        Hook_10C();

    int redraw = 0;
    if (this->f368) {
        unsigned long now = timeGetTime();
        V5D_AnimNode* n;
        for (n = this->f368; n; n = n->next) {
            if (!n->gfx)
                continue;
            if (!n->last)
                n->last = now;
            else if (n->mode == 1 || n->mode == 2) {
                unsigned long el = now - n->last;
                while (el >= n->rate) {
                    n->frame++;
                    if (n->frame >= *(int*)((char*)n->gfx + 0x18)) {
                        n->frame = 0;
                        if (n->mode == 2)
                            redraw = 1;
                    }
                    el -= n->rate;
                    n->last += n->rate;
                }
            }
            g_shape_draw_arg_7407a4 = n->f14;
            g_shape_draw_id_7407a8 = -1;
            n->gfx->Draw_51EFF0(this->render_area_20, n->x - this->origin_x, n->y - this->origin_y,
                                n->frame, n->f24);
        }
        if (redraw)
            Redraw_5DB200();
    }

    int k;
    for (k = 0; k < 8; k++) {
        int m;
        for (m = 0; m < g_object_manager_66db74->count_68[k]; m++) {
            TRect* rc = &g_object_manager_66db74->rects_28[k][m];
            int color = g_object_manager_66db74->colors_48[k][m];
            int l = rc->left - g_scroll_x_77221c;
            int t = rc->top - g_scroll_y_772220;
            int rr = rc->right - g_scroll_x_77221c;
            int b = rc->bottom - g_scroll_y_772220;
            g_draw_list_7407b0->Add_5DC8F0(5, (t + b) >> 1, l, t, rr, b, 0, 0, 0, 0, 0xb, color, -1);
        }
    }

    g_drawing_terrain_7407ac = 0;
    this->left -= dx;
    this->top -= dy;
    this->right -= dx;
    this->bottom -= dy;

    for (i = 0; i < this->draw_list_34c->f68; i++) {
        V5D_Node* n;
        for (n = this->draw_list_34c->f58[i]; n; n = n->next) {
            int layer = n->f10;
            V5D_Node* tail = this->draw_list_34c->f60[layer];
            if (!tail)
                this->draw_list_34c->layers[layer] = n;
            else
                tail->link = n;
            this->draw_list_34c->f60[layer] = n;
        }
    }

    if (last_clip) {
        this->f18c->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
        this->f190->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
    }
    sub_6199C0(this->table_108->f7c->f28->f8);

    for (k = 0; k <= 5; k++) {
        V5D_Node* n;
        for (n = this->draw_list_34c->layers[k]; n; n = n->link) {
            if (n->b2c)
                continue;
            V5D_Clip* cl = this->f18c;
            sub_619820(this->f338->fc0, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
            sub_619860(n->f28);
            V5D_Shape* s = n->fc;
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c & 0xfffe);
            cl = this->f190;
            sub_619820(this->f338->fc0, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c | 1);
        }
    }

    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Poll_48B5B0();
    int hit_id = 0;
    int pick_a = 0;
    int pick_b = 0;
    if (g_game_6645c4->gameMode_1D8 == 4 && this->f78 && g_mouse_pointer_66db7c->GetHotRect_48A860()) {
        unsigned long t0 = timeGetTime();
        if (Mouse_5D95E0(pt, -dx, -dy)) {
            int tile_id = Tile_5D9680(pt[0], pt[1], &tx, &ty);
            int found = 0;
            unsigned long t1 = timeGetTime();
            if (this->player_10c->f24c > 0) {
                int dummy;
                V5D_Hit* hit = Hit_130(pt[0], pt[1], &dummy, -1, found, found, found, 1);
                if (hit) {
                    hit_id = hit->f4;
                    found = 1;
                    g_772248 = found;
                    goto picked;
                }
                if (g_772248) {
                    g_last_clicked_id_65e578 = this->last_clicked_id_354;
                    g_last_click_time_77223c = t0;
                    g_last_click_x_772240 = pt[0] + dx;
                    g_last_click_y_772244 = pt[1] + dy;
                    g_772248 = 0;
                }
            }
            {
                if (Pick_5E1A50(0x29, 2, pt[0], pt[1], &out, 0, 0) == 0x34) {
                    found = 1;
                    hit_id = out.fc->f4;
                }
            }
        picked:
            g_game_6645c4->Add_41C800(0x11, timeGetTime() - t1);
            if (!found)
                found = Find_5DA140(this->draw_list_34c, pt[0], pt[1], 10, 0x28, &hit_id);
            this->player_10c->Pick_B0(found, hit_id, tile_id, tx, ty, &pick_a, &pick_b);
            g_mouse_pointer_66db7c->SelectAltRow_48B420(pick_a);
            this->f350 = found;
            this->pick_360 = pick_b;
            if (found)
                this->last_clicked_id_354 = hit_id;
            else
                this->last_clicked_id_354 = 0x80000000;
        }
    }

    V5D_ObjNode* on;
    for (on = this->f58; on; on = on->next) {
        V5D_Obj* o = on->obj;
        if (o->f6c && o->f38) {
            o->GetRect_C8(&rc);
            int l = rc.left - dx;
            int t = rc.top - dy;
            int rr = rc.right - dx;
            int b = rc.bottom - dy;
            if (l < 0)
                l = 0;
            if (t < 0)
                t = 0;
            V5D_Node* nn = this->draw_list_34c->Add_5DC8F0(3, b, l, t, rr, b, 0, 0, 0, 0, 0x1e, o->fe4, 0);
            if (nn) {
                V5D_Node* tail = this->draw_list_34c->f60[30];
                if (!tail)
                    this->draw_list_34c->layers[30] = nn;
                else
                    tail->link = nn;
                this->draw_list_34c->f60[30] = nn;
            }
        }
    }

    if (!this->b146) {
        for (i = 0; i < this->f338->f1c; i++)
            this->cur_clip_spans_194->ClipSpan_5230F0(0, this->f338->f18 - 1, i);
        this->f348->Clear_5DCBB0();
    } else {
        this->cur_clip_spans_194->Merge_5239A0(this->f18c, this->f190);
        if (this->f2b4) {
            if (this->f2bc >= 0) {
                for (i = this->f2c0; i <= this->f2c8; i++)
                    this->cur_clip_spans_194->ClipSpan_5230F0(this->f2bc, this->f2c4, i);
            }
            if (this->f2b8 && this->f2cc >= 0) {
                for (i = this->f2d0; i <= this->f2d8; i++)
                    this->cur_clip_spans_194->ClipSpan_5230F0(this->f2cc, this->f2d4, i);
            }
        }
        int bi;
        int size;
        for (bi = 0; bi < this->draw_list_34c->f68; bi++) {
            V5D_Node* n;
            V5D_Node* m;
            for (n = this->draw_list_34c->f58[bi]; n; n = n->next) {
                if (n->f10 < 6)
                    continue;
                m = this->f348->f58[bi];
                size = n->b2c ? 0x44 : 0x24;
                int found = 0;
                for (; m; m = m->next) {
                    if (memcmp(&n->fc, &m->fc, size) == 0) {
                        m->b2c = 0xff;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    if (!n->b2c)
                        this->cur_clip_spans_194->Span_5234B0(n->f20, (int)n->fc, n->f14, n->f18, (n->f1c >> 1) & 1);
                    else
                        ((RGE_View*)this)->Dirty_5D8340((ViewOutline*)n, (TClipSpan*)this->cur_clip_spans_194);
                }
            }
            for (n = this->f348->f58[bi]; n; n = n->next) {
                if (n->f10 < 6)
                    continue;
                if (n->b2c == 0xffffffff)
                    continue;
                m = this->draw_list_34c->f58[bi];
                size = n->b2c ? 0x44 : 0x24;
                int found2 = 0;
                for (; m; m = m->next) {
                    if (memcmp(&m->fc, &n->fc, size) == 0) {
                        found2 = 1;
                        break;
                    }
                }
                if (!found2) {
                    if (!n->b2c)
                        this->cur_clip_spans_194->Span_5234B0(n->f20, (int)n->fc, n->f14, n->f18, (n->f1c >> 1) & 1);
                    else
                        ((RGE_View*)this)->Dirty_5D8340((ViewOutline*)n, (TClipSpan*)this->cur_clip_spans_194);
                }
            }
        }
    }

    this->left += dx;
    this->top += dy;
    this->right += dx;
    this->bottom += dy;
    this->f338->Blit_460BF0(this->render_area_20, this->left, this->top, &this->f338->f28, this->cur_clip_spans_194->f3c);
    ((RGE_View*)this)->Post_5D8280();
    this->left -= dx;
    this->top -= dy;
    this->right -= dx;
    this->bottom -= dy;

    V5D_Clip* cl = this->cur_clip_spans_194;
    sub_619820(this->rows_340, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
    this->render_area_20->cur_clip_spans_d0 = this->cur_clip_spans_194;
    sub_619940(g_color_background_65e3c7, (unsigned char)g_color_fill_65e3c8);
    sub_619980(0, 0);

    for (k = 6; k <= 40; k++) {
        V5D_Node* n;
        for (n = this->draw_list_34c->layers[k]; n; n = n->link) {
            if (!n->b2c) {
            int flags = n->f1c & 0xffc;
            int tint = 0;
            if (flags) {
                if ((flags & 4) == 4)
                    sub_619780(0xffffff, 0, 0xffff00ff, 0);
                if ((flags & 8) == 8) {
                    int v = (flags >> 4) & 0xff;
                    int v2 = (v << 16) | v;
                    sub_619780(0xff00ff00, v2, 0xff00ff, v2 << 8);
                }
                tint = 1;
            }
            sub_619860(n->f28);
            V5D_Shape* s = n->fc;
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c & 3);
            if (tint)
                sub_619780(0xff00ff, 0, 0xff00ff00, 0);
            if (n->f40) {
                int limit = s->f1c + n->f18;
                int ny = n->f10;
                int jj;
                for (jj = 0; jj < this->draw_list_34c->f74; jj++) {
                    int fr = n->f40->Frame_51F360(n->f44);
                    sub_61B1A0(fr, n->f14, n->f18);
                    V5D_Node* m = this->draw_list_34c->f6c[jj];
                    if (m) {
                        V5D_Shape* ms = m->fc;
                        if (ms->f1c + m->f18 <= limit && m->f10 <= ny) {
                            sub_619940(m->f48, m->f48);
                            sub_61B1E0(m->f20, m->f14, m->f18, ms->f10, ms->f14, ms->f0, ms->f4, m->f1c & 3);
                        }
                    }
                }
            }
            } else
                Draw_5D8650(n, this->render_area_20);
        }
    }

    sub_619980(-1, -1);
    this->render_area_20->Unlock_45FE10("view::view_function_terrain");
    this->render_area_20->cur_clip_spans_d0 = this->render_area_20->clip_spans_cc;
    V5D_List* tmp = this->f348;
    this->f348 = this->draw_list_34c;
    this->draw_list_34c = tmp;
    return 0;
#else
    return 0;
#endif
}

// 0x5D8280 — rebuild the per-row pixel pointer table (+0x340, +0x344 rows)
// for the clip rect of the draw area (+0x20).
MATCH_FUNC(0x5D8280)
void RGE_View::Post_5D8280()
{
#ifndef MATCHED_NATIVE
    if (this->row_bits_33c == ((int)this->render_area_20->Bits)
        && this->num_rows_344 == this->rect_b_9c - this->rect_t_94 + 1)
        return;
    int n = this->rect_b_9c - this->rect_t_94 + 1;
    if (n <= 0 || !((int)this->render_area_20->Bits))
        return;
    if (n != this->num_rows_344 || !this->rows_340) {
        if (this->rows_340)
            free_5F90B0(this->rows_340);
        this->rows_340 = (unsigned char**)malloc_5F8F80(n * 4);
        this->num_rows_344 = n;
    }
    for (int i = 0; i < n; i++)
        this->rows_340[i] = this->render_area_20->RowPtrs_BC[this->rect_t_94 + i] + this->rect_l_90;
#endif
}

// 0x5D8340 — add a draw-list node's dirty shape to the clip-span object:
// kind (+0x2C) 1 quad outline, 2/3 filled rect (4-pixel aligned), 4 rect
// outline, 5 line, 6 octagon, 7/8 open/closed polyline of +0x2D points.
MATCH_FUNC(0x5D8340)
void RGE_View::Dirty_5D8340(ViewOutline* s, TClipSpan* clip)
{
    unsigned char k = s->kind;
    if (k == 1) {
        clip->AddLine_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
        clip->AddLine_5235A0(s->v[2], s->v[3], s->v[4], s->v[5]);
        clip->AddLine_5235A0(s->v[4], s->v[5], s->v[6], s->v[7]);
        clip->AddLine_5235A0(s->v[6], s->v[7], s->v[0], s->v[1]);
    } else if (k == 2 || k == 3) {
        int l = s->v[0] & ~3;
        int r = s->v[2] | 3;
        int y0 = s->v[1];
        int y1 = s->v[3];
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        for (int y = y0; y <= y1; y++)
            clip->ClipSpan_5230F0(l, r, y);
    } else if (k == 4) {
        int x0 = s->v[0];
        int x1 = s->v[2];
        if (x0 > x1) {
            int t = x0;
            x0 = x1;
            x1 = t;
        }
        int l0 = x0 & ~3;
        int r0 = x0 | 3;
        int l1 = x1 & ~3;
        int r1 = x1 | 3;
        int y0 = s->v[1];
        int y1 = s->v[3];
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        clip->ClipSpan_5230F0(l0, r1, y0);
        clip->ClipSpan_5230F0(l0, r1, y1);
        for (int y = y0 + 1; y < y1; y++) {
            clip->ClipSpan_5230F0(l0, r0, y);
            clip->ClipSpan_5230F0(l1, r1, y);
        }
    } else if (k == 5) {
        clip->AddLine_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
    } else if (k == 6) {
        clip->AddLine_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
        clip->AddLine_5235A0(s->v[2], s->v[3], s->v[4], s->v[5]);
        clip->AddLine_5235A0(s->v[4], s->v[5], s->v[6], s->v[7]);
        clip->AddLine_5235A0(s->v[6], s->v[7], s->v[8], s->v[9]);
        clip->AddLine_5235A0(s->v[8], s->v[9], s->v[10], s->v[11]);
        clip->AddLine_5235A0(s->v[10], s->v[11], s->v[12], s->v[13]);
        clip->AddLine_5235A0(s->v[12], s->v[13], s->v[14], s->v[15]);
        clip->AddLine_5235A0(s->v[14], s->v[15], s->v[0], s->v[1]);
    } else if (k == 7 || k == 8) {
        int n = s->count;
        int i;
        for (i = 0; i < n; i++)
            clip->AddLine_5235A0(s->v[i], s->v[8 + i], s->v[i + 1], s->v[9 + i]);
        if (s->kind == 8)
            clip->AddLine_5235A0(s->v[n], s->v[8 + n], s->v[0], s->v[8]);
    }
}

MATCH_FUNC(0x5D8650)
void RGE_View::Outline_5D8650(ViewOutline* s, TDrawArea* da)
{
    unsigned char k = s->kind;
    if (k == 1) {
        da->Line_460FC0(s->v[0], s->v[1], s->v[2], s->v[3], s->color);
        da->Line_460FC0(s->v[2], s->v[3], s->v[4], s->v[5], s->color);
        da->Line_460FC0(s->v[4], s->v[5], s->v[6], s->v[7], s->color);
        da->Line_460FC0(s->v[6], s->v[7], s->v[0], s->v[1], s->color);
    } else if (k == 2) {
        for (int y = s->v[1]; y <= s->v[3]; y++) {
            if (s->v[5])
                da->Line_460FC0(s->v[0], y, s->v[4], y, (unsigned char)g_color_fill_65e3c8);
            if (s->v[7])
                da->Line_460FC0(s->v[6], y, s->v[2], y, g_color_background_65e3c7);
        }
    } else if (k == 4) {
        da->Line_460FC0(s->v[0], s->v[1], s->v[2], s->v[1], g_color_frame_65e3c4);
        da->Line_460FC0(s->v[0], s->v[3], s->v[2], s->v[3], g_color_frame_65e3c4);
        da->Line_460FC0(s->v[0], s->v[1], s->v[0], s->v[3], g_color_frame_65e3c4);
        da->Line_460FC0(s->v[2], s->v[1], s->v[2], s->v[3], g_color_frame_65e3c4);
    } else if (k == 5) {
        da->Line_460FC0(s->v[0], s->v[1], s->v[2], s->v[3], s->color);
    } else if (k == 6) {
        da->Line_460FC0(s->v[0], s->v[1], s->v[2], s->v[3], s->color);
        da->Line_460FC0(s->v[2], s->v[3], s->v[4], s->v[5], s->color);
        da->Line_460FC0(s->v[4], s->v[5], s->v[6], s->v[7], s->color);
        da->Line_460FC0(s->v[6], s->v[7], s->v[8], s->v[9], s->color);
        da->Line_460FC0(s->v[8], s->v[9], s->v[10], s->v[11], s->color);
        da->Line_460FC0(s->v[10], s->v[11], s->v[12], s->v[13], s->color);
        da->Line_460FC0(s->v[12], s->v[13], s->v[14], s->v[15], s->color);
        da->Line_460FC0(s->v[14], s->v[15], s->v[0], s->v[1], s->color);
    } else if (k == 7 || k == 8) {
        int n = s->count;
        int i;
        for (i = 0; i < n; i++)
            da->Line_460FC0(s->v[i], s->v[8 + i], s->v[i + 1], s->v[9 + i], s->color);
        if (s->kind == 8)
            da->Line_460FC0(s->v[n], s->v[8 + n], s->v[0], s->v[8], s->color);
    }
}

MATCH_FUNC(0x5D8990)
int RGE_View::Shape_5D8990(int x, int y, int w, int h, int mask, unsigned char edge)
{
#ifndef MATCHED_NATIVE
    int r = 0;
    if (x > 0 && y > 0 && x < w - 1 && y < h - 1) {
        r = (g_vis_rows_77227c[y - 1][x] & mask) ? r : 0x80;
        if (!(g_vis_rows_77227c[y][x + 1] & mask)) r |= 0x40;
        if (!(g_vis_rows_77227c[y + 1][x] & mask)) r |= 0x20;
        if (!(g_vis_rows_77227c[y][x - 1] & mask)) r |= 0x10;
        if (!(g_vis_rows_77227c[y - 1][x + 1] & mask)) r |= 8;
        if (!(g_vis_rows_77227c[y + 1][x + 1] & mask)) r |= 4;
        if (!(g_vis_rows_77227c[y + 1][x - 1] & mask)) r |= 2;
        if (!(g_vis_rows_77227c[y - 1][x - 1] & mask)) r |= 1;
        return (&span_set)[r];
    }
    if (x > 0) { if (!(g_vis_rows_77227c[y][x - 1] & mask)) r = 0x10; }
    else if (edge) r = 0x10;
    if (x < w - 1) { if (!(g_vis_rows_77227c[y][x + 1] & mask)) r |= 0x40; }
    else if (edge) r |= 0x40;
    if (y > 0) { if (!(g_vis_rows_77227c[y - 1][x] & mask)) r |= 0x80; }
    else if (edge) r |= 0x80;
    if (y < h - 1) { if (!(g_vis_rows_77227c[y + 1][x] & mask)) r |= 0x20; }
    else if (edge) r |= 0x20;
    if (x > 0 && y > 0 && !(g_vis_rows_77227c[y - 1][x - 1] & mask)) r |= 1;
    if (x > 0 && y < h - 1 && !(g_vis_rows_77227c[y + 1][x - 1] & mask)) r |= 2;
    if (x < w - 1 && y > 0 && !(g_vis_rows_77227c[y - 1][x + 1] & mask)) r |= 8;
    if (x < w - 1 && y < h - 1 && !(g_vis_rows_77227c[y + 1][x + 1] & mask)) r |= 4;
    return (&span_set)[r];
#else
    return 0;
#endif
}

// logic-check 2026-12-17: +0x50 immediate flag is false positive; original
// lea ebx,[ebp-0x54] and ours lea ebx,[ebp-0x50] are the same local stack
// array shifted 4 bytes by spill-slot placement (both frames sub esp,0xc4).
// WIP: logic/control flow follow the asm (2320 vs 2176 bytes); the rest is
// register allocation. The original keeps `kind` in ebx across part 2 (spilled
// to [ebp-0x1c] around the heights loop) and puts the heights-loop table pointer
// in edx; VC6 here leaves kind in memory and gives ebx to loop temps, which
// shifts every stack slot and the dedupe loop. Case 0's bare int3 (`__asm int 3`)
// forces the ebp frame; `if (!shp)` (not `!pic`) keeps tile out of ebx. The
// four dead stores to one slot ([ebp-0x2c]) are only reproduced via a volatile.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 348 instructions differ (was 350; permute: paren remove c+r (same precedence), split reassigned j into j_s1, comm swap r+c addition; cleaned dead j_s1 init/restore and remaining paren). Left: register/scheduling differences.
// WIP: 261 instructions differ (was 348; permute: split m loop, heights ternary with ny-before-nx order, out equality swap, and split case 2/10 kept for gain; restored neutral found ternary, terrain parens, i increment, r paren, and m_s1 init). Left: register/scheduling differences.
// 2026-12-22 (wave 7): the four dead stores to [ebp-0x2c] (b + r, a + c, r - b, c - a) are eliminated in
// every non-volatile form tried: one plain local, four named locals, an inline no-op helper taking the
// four values (all 342); undoing the permuter's m_s1 split costs 84.
WIP_FUNC(0x5D8B30)
int RGE_View::DrawTerrain_5D8B30(ViewTile* tile, unsigned char terrain, int x, int y, int c, int r,
                               unsigned char vis, int a8, int a9)
{
#ifndef MATCHED_NATIVE
    int list[10];
    unsigned char* out[16];
    int heights[8];
    int k;
    unsigned char flags = tile->ba;
    int ret = 0;
    TShape* shp = 0;
    if ((tile->bb & 1) && !tile->pic) {
        int t = tile->terrain_5;
        short alt = this->map->terrains[t].replacement_14c;
        if (alt != -1)
            t = alt;
        int prio = this->map->terrains[t].prio;
        if (tile->terrain) {
            shp = this->tile_8ac;
        } else {
            this->map->Update_483080((ViewElevTile*)tile);
            shp = tile->pic;
        }
        int* pl = list;
        int count = 0;
        for (k = 0; k < 8; k++) {
            int nx = g_terrain_neighbours_65e4d8[k].dx + c;
            int ny = g_terrain_neighbours_65e4d8[k].dy + r;
            if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height) {
                ViewTile* nt = &this->map->rows[ny][nx];
                int nter = nt->terrain_5;
                heights[k] = nt->terrain;
                short a = this->map->terrains[nter].replacement_14c;
                if (a != -1)
                    nter = a;
                if (nter != t) {
                    int np = this->map->terrains[nter].prio;
                    if (np >= prio) {
                        int key = (np << 8) + nter;
                        int m;
                        for (m = 0; m < count; m++)
                            if (list[m] == key)
                                goto next;
                        count++;
                        *pl++ = key;
                    }
                }
            } else
                heights[k] = 0;
        next:;
        }
        if (count < 1)
            count = 2 - count;
        int n;
        for (n = 0; n < count; n++) {
            int best = -1;
            int bestv = 0x7fffffff;
            int m;
            for (m = 0; m < count; m++) {
                if (list[m] < bestv) {
                    bestv = list[m];
                    best = m;
                }
            }
            int* pb = &list[best];
            int bits = 0;
            int bt = *pb & 0xff;
            for (k = 0; k < 8; k++) {
                int nx = g_terrain_neighbours_65e4d8[k].dx + c;
                int ny = g_terrain_neighbours_65e4d8[k].dy + r;
                if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height) {
                    int nter = this->map->rows[ny][nx].terrain_5;
                    short a = this->map->terrains[nter].replacement_14c;
                    if (a != -1)
                        nter = a;
                    if (nter == bt)
                        bits |= g_terrain_neighbours_65e4d8[k].bit;
                }
            }
            TShape* pa;
            int fa;
            if (n == 0) {
                pa = this->map->terrains[t].pic;
                fa = Frame_5DA280(t, 0, c, r);
            } else {
                fa = 0;
                pa = shp;
            }
            TShape* pbp = this->map->terrains[bt].pic;
            int fb = Frame_5DA280(bt, 0, c, r);
            int bl = g_terrain_blend_table_65e474[this->map->terrains[t].btype][this->map->terrains[bt].btype];
            int found = 0;
            unsigned char* p = ((unsigned char (*)[4])this->edge_list_8a8)[bits];
            int m_s1;
            for (m_s1 = 0; m_s1 < 4; m_s1++) {
                if (p[m_s1] == 0xff)
                    break;
                if (this->blends_550[bl].used[p[m_s1]])
                    found = 1;
            }
            m = m_s1;
            if (found)
                Blend_5D3320(shp, 0, pa, fa, pbp, fb, bits, bl, c + r & 3);
            else
                Blend_5D3170(shp, 0, pa, fa, pbp, fb, bits, bl, c + r & 3);
            *pb = 0x7fffffff;
        }
    }

    if (tile->terrain && !tile->pic) {
        int kind = -1;
        TShape* pic = shp;
        int frame;
        if (!shp) {
            pic = this->map->terrains[terrain].pic;
            frame = Frame_5DA280(terrain, 0, c, r);
        } else
            frame = 0;
        unsigned char* data = (unsigned char*)pic->slp_0c
            + *(int*)(pic->slp_0c + pic->rows_10[frame].malloced_00);
        int cnt = 0;
        if (g_terrain_draw_mode_65e3c0 >= 2) {
            if (tile->terrain) {
                volatile int v;
                v = g_terrain_height_offsets_65e3ec[tile->terrain].b + r;
                v = g_terrain_height_offsets_65e3ec[tile->terrain].a + c;
                v = r - g_terrain_height_offsets_65e3ec[tile->terrain].b;
                v = c - g_terrain_height_offsets_65e3ec[tile->terrain].a;
            }
            for (k = 0; k < 8; k++) {
                int ny = g_terrain_neighbours_65e4d8[k].dy + r;
                int nx = g_terrain_neighbours_65e4d8[k].dx + c;
                heights[k] = ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height ? this->map->rows[ny][nx].terrain : -1;
            }
            switch (tile->terrain) {
            case 0:
                __asm int 3
                break;
            case 5: kind = 0; Elev_5DB780(heights, out, &cnt); break;
            case 6: kind = 0; Elev_5DB920(heights, out, &cnt); break;
            case 7: kind = 1; Elev_5DBAD0(heights, out, &cnt); break;
            case 8: kind = 1; Elev_5DBC70(heights, out, &cnt); break;
            case 1: case 9: kind = 2; Elev_5DB280(heights, out, &cnt); break;
            case 2: kind = 2; Elev_5DB400(heights, out, &cnt); break; case 10: kind = 2; Elev_5DB400(heights, out, &cnt); break;
            case 3: case 11: kind = 0; Elev_5DB580(heights, out, &cnt); break;
            case 4: case 12: kind = 1; Elev_5DB680(heights, out, &cnt); break;
            case 13: kind = 3; Elev_5DBDF0(heights, out, &cnt); break;
            case 14: kind = 3; Elev_5DBF90(heights, out, &cnt); break;
            case 15: kind = 1; Elev_5DC0F0(heights, out, &cnt); break;
            case 16: kind = 0; Elev_5DC270(heights, out, &cnt); break;
            }
            int i, j;
            for (i = 0; i < cnt - 1; i++) {
                for (j = i + 1; j < cnt; j++) {
                    if (out[j] == out[i]) {
                        if (j < cnt - 1)
                            out[j] = out[cnt - 1];
                        cnt--;
                        j--;
                    }
                }
            }
        }
        switch (g_terrain_draw_mode_65e3c0) {
        case 0: Elev_5D3930((ViewElevTile*)tile, data, 1); break;
        case 1: Elev_5D3930((ViewElevTile*)tile, data, 0); break;
        case 2: Elev_5D37E0((ViewElevTile*)tile, data, this->pattern_4b0[kind], out, cnt); break;
        case 3: Elev_5D3630((ViewElevTile*)tile, data, this->pattern_4b0[kind], out, cnt); break;
        }
    } else if (shp)
        tile->pic = shp;

    if (g_sed_cycle_772208 > 0 && !(flags & 0xdf) && g_game_6645c4->gameMode_1D8 == 7) {
        if (c % g_sed_cycle_772208 == 0)
            flags |= 0x20;
        if (r % g_sed_cycle_772208 == 0)
            flags |= 0x20;
        if (!(flags & 0xa0) && (char)((r + c) & 1) == 1)
            flags |= 0x81;
    }

    TShape* pic2 = tile->pic;
    int frame2;
    if (!pic2) {
        pic2 = this->map->terrains[terrain].pic;
        frame2 = Frame_5DA280(terrain, tile->terrain, c, r);
    } else
        frame2 = 0;
    if (pic2 && frame2 != -1) {
        DrawShape_5D9410(x, y, pic2, frame2, vis, flags, a8, a9);
        ret = 1;
    }
    if (this->map->drop_tile_cache_9038)
        tile->pic = 0;
    return ret;
#else
    return 0;
#endif
}

MATCH_FUNC(0x5D9410)
void RGE_View::DrawShape_5D9410(int x, int y, TShape* shape, int frame, unsigned char vis,
                              unsigned char flags, int fog, int lit)
{
#ifndef MATCHED_NATIVE
    if (shape) {
        int dx = x - shape->rows_10[frame].hotspot_x_18;
        int dy = y - shape->rows_10[frame].hotspot_y_1c;
        if ((flags & 0x10) == 0x10) {
            g_shape_draw_flags_74079c = 1;
            sub_619780(0xff00ff, 0x28002800, 0xff00ff00, 0x280028);
            shape->Draw_51EFF0(area_100, dx, dy, frame, 0);
            sub_619780(0xff00ff, 0, 0xff00ff00, 0);
            g_shape_draw_flags_74079c = 0;
            return;
        } else {
            if ((flags & 0x20) == 0x20)
                sub_619780(0xff00ff, 0x56005600, 0xff00ff00, 0x560056);
            if ((flags & 0x80) == 0x80) {
                int t = ((flags & 0xf) * 0x10001 << 12) + 0x4000400;
                sub_619780(0xff00ff, t, 0xff00ff00, t);
            }
            if (map->f8ece && vis == 0x80)
                g_shape_draw_flags_74079c = 1;
            if (lit) {
                area_100->CurClipSpans_D0 = (TClipSpan*)(clip_span_190);
                g_shape_draw_flags_74079c = 1;
                shape->Draw_51EFF0(area_100, x, y, frame, 0);
                g_shape_draw_flags_74079c = 0;
            }
            if (flags & 0xa0)
                g_shape_draw_flags_74079c = 1;
            if (fog) {
                area_100->CurClipSpans_D0 = (TClipSpan*)(clip_18c);
                shape->Draw_51EFF0(area_100, x, y, frame, 0);
            }
            area_100->CurClipSpans_D0 = (TClipSpan*)(((int)area_100->ClipSpans_CC));
            sub_619780(0xff00ff, 0, 0xff00ff00, 0);
            g_shape_draw_flags_74079c = 0;
            return;
        }
    }
#endif
}

MATCH_FUNC(0x5D95E0)
int RGE_View::MouseIn_5D95E0(ViewMousePt* pt, int dx, int dy)
{
    GetCursorPos(pt);
    if (((ViewDrawSys*)render_area_20->DrawSystem_0)->windowed_3d == 1) {
        ScreenToClient(render_area_20->Wnd_4, pt);
        if (pt->x > 0x7fff)
            pt->x -= 0x10000;
        if (pt->y > 0x7fff)
            pt->y -= 0x10000;
    }
    pt->x += dx;
    pt->y += dy;
    if (pt->x >= rect_l_90 && pt->x <= rect_r_98 && pt->y >= rect_t_94 && pt->y <= rect_b_9c)
        return 1;
    return 0;
}

// 0x5D9680 — screen point (x, y) -> map tile (c, r) on the diamond grid.
// Estimate the tile from the pixel row/column, clamp it into the map, then
// walk along the diagonal against each candidate's screen box (0x5D9990)
// until the point lies inside a tile's per-row span ({?, lo, hi} rows at
// spans[idx][span_set]); if not, try the right/left neighbour (by which half
// of the tile column the point is in) and the one below/above. -1/-1 and 0
// when nothing contains it. The two bare int3s are `__asm int 3` asserts.
MATCH_FUNC(0x5D9680)
int RGE_View::Tile_5D9680(int x, int y, int* out_c, int* out_r)
{
#ifndef MATCHED_NATIVE
    int w = map->width;
    int h = map->height;
    int x0 = 0;
    *out_c = -1;
    *out_r = -1;
    int px = scroll_x - rect_l_90 + x;
    int y0 = 0;
    int idx = 0;
    int py = scroll_y - half_h - rect_t_94 + y;
    int x1, y1, off;
    if (px < 0 || px >= tile_w * w)
        return 0;
    int c = px / tile_w;
    int r = c;
    int right = px - tile_w * c >= tile_w >> 1;
    int d = py / tile_h;
    c -= d;
    r += d;
    while (r < 0 || c >= w)
    {
        c--;
        r++;
    }
    while (r >= h || c < 0)
    {
        c++;
        r--;
    }
    for (;;)
    {
        if (!Bounds_5D9990(c, r, &idx, &x0, &y0, &x1, &y1))
            __asm int 3
        if (px < x0 || px > x1)
            __asm int 3
        if (py < y0)
        {
            if (r == 0 || c == w - 1)
                break;
            c++;
            r--;
        }
        else if (py > y1)
        {
            if (r == h - 1 || c == 0)
                break;
            c--;
            r++;
        }
        else
        {
            off = py - y0;
            unsigned char* p = (unsigned char*)spans[idx][span_set].rows;
            if (px >= x0 + p[off * 3 + 1] && px <= x0 + p[off * 3 + 2])
            {
                *out_c = c;
                *out_r = r;
                return 1;
            }
            break;
        }
    }
    int c2, r2;
    if (right)
    {
        c2 = c + 1;
        r2 = r + 1;
    }
    else
    {
        c2 = c - 1;
        r2 = r - 1;
    }
    if (Bounds_5D9990(c2, r, &idx, &x0, &y0, &x1, &y1) == 1 && px >= x0 && px <= x1 &&
        py >= y0 && py <= y1)
    {
        off = py - y0;
        unsigned char* p = (unsigned char*)spans[idx][span_set].rows;
        if (px >= x0 + p[off * 3 + 1] && px <= x0 + p[off * 3 + 2])
        {
            *out_c = c2;
            *out_r = r;
            return 1;
        }
    }
    if (Bounds_5D9990(c, r2, &idx, &x0, &y0, &x1, &y1) == 1 && px >= x0 && px <= x1 &&
        py >= y0 && py <= y1)
    {
        off = py - y0;
        unsigned char* p = (unsigned char*)spans[idx][span_set].rows;
        if (px >= x0 + p[off * 3 + 1] && px <= x0 + p[off * 3 + 2])
        {
            *out_c = c;
            *out_r = r2;
            return 1;
        }
    }
    return 0;
#else
    return 0;
#endif
}

// 0x5D9990 — screen box of tile (c, r): its tile-size index, left/top and
// inclusive right/bottom. Outside the map: 0 / 0xFFFF and returns 0.
MATCH_FUNC(0x5D9990)
int RGE_View::Bounds_5D9990(int c, int r, int* idx, int* x0, int* y0, int* x1, int* y1)
{
#ifndef MATCHED_NATIVE
    if (c < 0 || r < 0 || c >= this->map->width || r >= this->map->height) {
        *idx = 0;
        *x0 = 0xffff;
        *y0 = 0xffff;
        *x1 = *x0;
        *y1 = *y0;
        return 0;
    }
    ViewTile* t = &this->map->rows[r][c];
    int i = *idx = t->terrain;
    int x = *x0 = t->sx;
    *x1 = this->map->tile_sizes[i].w + x - 1;
    int y = *y0 = t->sy - this->half_h;
    switch (i) {
    case 1: case 5: case 7: case 9: case 13:
        *y1 = this->half_h + y;
        return 1;
    case 0: case 3: case 4: case 11: case 12: case 15: case 16:
        *y1 = this->tile_h + y;
        return 1;
    case 2: case 6: case 8: case 10: case 14:
        *y1 = this->half_h + this->tile_h + y;
        return 1;
    default:
        *y1 = y;
        __asm int 3
        return 1;
    }
#else
    return 0;
#endif
}

// 0x5D9B00 — collect the queued shapes under screen point (x, y) on draw
// layers lo..hi (clamped to 0..40), within `slop` pixels. Each hit gets a
// level: 4 = only in the slop margin, 3 = in the box, 2/1 = on a shadow/colour
// pixel (0x51ECE0). Levels above max_level are dropped; per object id only
// the best level (then highest prio) is kept. Hits go into four prio-sorted
// lists (nodes from the +0x310 pools, 64 per level), then are flattened into
// 0x771F08[64]; returns the count (64 when full).
// Remaining diff: the 16 list/pool-clear stores use one zero register (edx)
// that VC6 keeps live into the object loop (`cmp esi,edx` instead of
// `test esi,esi`); the original clears with two zero registers (ecx for
// head/spare, edx for tail/hit_used) and no zero across the loop. Moving
// `x -= clip_left` above the clears fixes the loop but not the split.
// Also tried (no change): chained `spare[k] = tail[k] = 0`, a `ViewHit* nil`
// local for the pointer clears; a k-loop clear stays a loop (worse).
// Bucket CONST (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// blk-near 2026-12-18: 13 tries + cached guided_search (no improvement), best blk 37 (baseline), no drop.
// Tried clears grouped (41), interleaved per level (46), x before clears (66), x between clear groups (37), split count init (37),
// swap count/found_level decl (39), scoped zero local (37), flatten direct count (44), hu pointer local (37), hoist count_s1 decl (37),
// layers pointer local (37), hoist count_s1 init (37), return count_s1 directly (37); guided_search 37 -> 37.
// WIP: 37 instructions differ (was 44; permute: split reassigned count in loop -> count_s1 kept for gain). Left: register/scheduling differences.
WIP_FUNC(0x5D9B00)
int RGE_View::Hits_5D9B00(int x, int y, int lo, int hi, int slop, int max_level, int need_id)
{
#ifndef MATCHED_NATIVE
    int found_level = 0;
    int count = 0;
    ViewHit* head[5];
    ViewHit* tail[5];
    ViewHit* spare[5];
    int k;
    if (slop < 0 || hi < lo)
        return 0;
    if (x < rect_l_90 || x > rect_r_98 || y < rect_t_94 || y > rect_b_9c)
        return 0;
    if (lo > 40 || hi < 0)
        return 0;
    if (lo < 0)
        lo = 0;
    if (hi > 40)
        hi = 40;
    y -= rect_t_94;
    spare[1] = 0;
    tail[1] = 0;
    spare[2] = 0;
    tail[2] = 0;
    spare[3] = 0;
    tail[3] = 0;
    spare[4] = 0;
    tail[4] = 0;
    head[1] = 0;
    hit_used[1] = 0;
    head[2] = 0;
    hit_used[2] = 0;
    head[3] = 0;
    hit_used[3] = 0;
    head[4] = 0;
    hit_used[4] = 0;
    x -= rect_l_90;
    for (int i = hi; i >= lo; i--)
    {
        for (ViewHitObj* o = overlay_348->layers[i]; o; o = o->next)
        {
            if (o->hidden)
                continue;
            if (need_id && o->id < 0)
                continue;
            int l = o->l;
            int t = o->t;
            int r = o->r;
            int b = o->b;
            if (x < l - slop || y < t - slop || x > slop + r || y > slop + b)
                continue;
            int level = 4;
            if (x >= l && y >= t && x <= r && y <= b)
            {
                char flip;
                int dx;
                level = 3;
                if (o->flags & 2)
                {
                    dx = r - x;
                    flip = 1;
                }
                else
                {
                    dx = x - l;
                    flip = 0;
                }
                switch (ShapeHit_51ECE0(o->data, o->row, dx, y - t, flip, 0))
                {
                case 2:
                    level = 2;
                    break;
                case 3:
                    level = 1;
                    break;
                }
            }
            if (level > max_level)
                continue;
            int id = o->id;
            int prio = o->prio;
            ViewHit* f = 0;
            for (k = 1; k < 5; k++)
            {
                if (f)
                    break;
                for (ViewHit* e = head[k]; e; e = e->next)
                {
                    if (e->id == id)
                    {
                        found_level = k;
                        f = e;
                        break;
                    }
                }
            }
            if (f)
            {
                if (found_level < level)
                    continue;
                if (found_level == level && prio < f->prio)
                    continue;
                if (head[found_level] == f)
                    head[found_level] = f->next;
                if (tail[found_level] == f)
                    tail[found_level] = f->prev;
                if (f->next)
                    f->next->prev = f->prev;
                if (f->prev)
                    f->prev->next = f->next;
                f->next = spare[found_level];
                f->prev = 0;
                spare[found_level] = f;
            }
            ViewHit* n = spare[level];
            if (n)
                spare[level] = n->next;
            else
            {
                int used = hit_used[level];
                if (used == 64)
                    continue;
                n = &hit_pool[level][used];
                hit_used[level] = used + 1;
            }
            n->id = id;
            n->level = (short)level;
            n->prio = (short)prio;
            n->s8 = o->w14;
            n->sa = o->w18;
            n->next = 0;
            n->prev = 0;
            ViewHit** p = &head[level];
            ViewHit* cur = *p;
            if (cur == 0)
            {
                *p = n;
                tail[level] = n;
            }
            else
            {
                while (cur)
                {
                    if (prio >= cur->prio)
                    {
                        n->next = cur;
                        n->prev = cur->prev;
                        if (n->prev == 0)
                        {
                            *p = n;
                            cur->prev = n;
                        }
                        else
                        {
                            n->prev->next = n;
                            cur->prev = n;
                        }
                        break;
                    }
                    if (cur->next == 0)
                    {
                        cur->next = n;
                        n->prev = cur;
                        tail[level] = n;
                        break;
                    }
                    cur = cur->next;
                }
            }
        }
    }
    for (k = 1; k <= 4; k++)
    {
        int count_s1 = count;
        for (ViewHit* e = head[k]; e; e = e->next)
        {
            g_view_hits_771f08[count_s1].id = e->id;
            g_view_hits_771f08[count_s1].level = e->level;
            g_view_hits_771f08[count_s1].prio = e->prio;
            g_view_hits_771f08[count_s1].s8 = e->s8;
            g_view_hits_771f08[count_s1].sa = e->sa;
            count_s1++;
            if (count_s1 >= 64)
                return 64;
        }
        count = count_s1;
    }
    return count;
#else
    return 0;
#endif
}

// 0x5D9F20 — slot +0x118: collect (into the 0x771F08 hit list, at most 64)
// the ids of live objects (state 2, master +0x95 >= min_level, owned by
// `player` unless -1) whose queued shape on draw layers hi..lo (clamped to
// 0..40) overlaps the screen box; a repeated id only lowers its level to 1.
MATCH_FUNC(0x5D9F20)
int RGE_View::Collect_5D9F20(int x0, int y0, int x1, int y1, int lo, int hi, int player,
                           unsigned char min_level, int a9)
{
#ifndef MATCHED_NATIVE
    int count = 0;
    if (x1 < rect_l_90 || x0 > rect_r_98 || y1 < rect_t_94 || y0 > rect_b_9c)
        return 0;
    if (lo > 40 || hi < 0)
        return 0;
    if (lo < 0)
        lo = 0;
    if (hi > 40)
        hi = 40;
    x0 -= rect_l_90;
    x1 -= rect_l_90;
    y0 -= rect_t_94;
    y1 -= rect_t_94;
    for (int i = hi; i >= lo; i--) {
        for (ViewHitObj* o = overlay_348->layers[i]; o; o = o->next) {
            if (o->hidden)
                continue;
            int id = o->id;
            if (id < 0)
                continue;
            if (x0 > o->r || x1 < o->l || y0 > o->b || y1 < o->t)
                continue;
            ViewObject* obj = table_108->objs[id];
            if (obj == 0)
                continue;
            if ((player == -1 || obj->owner_0c->f9c == player) && obj->f48 == 2 &&
                obj->f8->interaction_mode_95 >= min_level) {
                if (count > 0) {
                    for (int k = 0; k < count; k++) {
                        if (g_view_hits_771f08[k].id == id) {
                            if (g_view_hits_771f08[k].level > 1)
                                g_view_hits_771f08[k].level = 1;
                            goto check;
                        }
                    }
                }
                g_view_hits_771f08[count].id = id;
                g_view_hits_771f08[count].level = 1;
                g_view_hits_771f08[count].prio = 1;
                g_view_hits_771f08[count].s8 = o->w14;
                g_view_hits_771f08[count].sa = o->w18;
                count++;
            check:
                if (count >= 64)
                    return 64;
            }
        }
    }
    return count;
#else
    return 0;
#endif
}

// 0x5DA140 — is screen point (x, y) on a solid pixel of a queued shape on
// draw layers hi..lo (clamped to 0..40)? Walks draw list `l` top layer first;
// a shape counts when 0x51ECE0 returns 3. Stores the last hit id of the first
// layer with a hit in *out and returns 1, else 0. `t` is read before the
// mirror test as in the original.
MATCH_FUNC(0x5DA140)
int RGE_View::Find_5DA140(ViewOverlay* l, int x, int y, int lo, int hi, int* out)
{
#ifndef MATCHED_NATIVE
    *out = 0;
    if (hi < lo)
        return 0;
    if (x < rect_l_90 || x > rect_r_98 || y < rect_t_94 || y > rect_b_9c)
        return 0;
    if (lo > 40 || hi < 0)
        return 0;
    if (lo < 0)
        lo = 0;
    if (hi > 40)
        hi = 40;
    int found = 0;
    for (int i = hi; i >= lo; i--)
    {
        for (ViewHitObj* o = l->layers[i]; o; o = o->next)
        {
            if (o->hidden || o->id == -1)
                continue;
            unsigned char flip;
            int dx;
            int t = o->t;
            if (o->flags & 2)
            {
                dx = o->r - x;
                flip = 1;
            }
            else
            {
                dx = x - o->l;
                flip = 0;
            }
            if (ShapeHit_51ECE0(o->data, o->row, dx, y - t, flip, 0) == 3)
            {
                *out = o->id;
                found = 1;
            }
        }
        if (found == 1)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

// 0x5DA280 — shape frame of terrain `terrain` at tile-size `h` for tile
// (c, r): picks the variant from the terrain's c/r repeat pattern
// (+0xC4/+0xC2). -1 when the terrain has no shape or no frames for `h`.
MATCH_FUNC(0x5DA280)
short RGE_View::Frame_5DA280(unsigned char terrain, unsigned char h, short c, short r)
{
    ViewTerrain* t = &this->map->terrains[terrain];
    if (!t->pic)
        return -1;
    ViewFrameSet* fs = &t->frames[h];
    short n = fs->n;
    if (!n)
        return -1;
    short k = 0;
    if (n > 1) {
        unsigned char rr = t->rep_r;
        unsigned char rc = t->rep_c;
        if (rr > 1 || rc > 1) {
            unsigned char a = rr > 0 ? r % rr : 0;
            unsigned char b = rc > 0 ? c % rc : 0;
            k = a * rc + b;
        }
    }
    if (k > n - 1)
        k = 0;
    return fs->mul * k + fs->add;
}

// 0x5DA370 — is screen point pt inside the tile drawn at (sx, sy)? Box test
// against the tile size, then (with terrain 7 loaded) a pixel test on the
// tile's cached image or terrain 7's frame for (tx, ty).
MATCH_FUNC(0x5DA370)
int RGE_View::Hit_5DA370(ViewTile* tile, short sx, short sy, short tx, short ty, int* pt)
{
    short h = tile ? tile->terrain : 0;
    int x0 = sx;
    if (pt[0] < x0 || pt[0] >= this->map->tile_sizes[h].w + x0)
        return 0;
    int y0 = sy;
    if (pt[1] < y0 || pt[1] >= this->map->tile_sizes[h].h + y0)
        return 0;
    if (this->map->num_terrains > 7 && this->map->terrains[7].loaded) {
        TShape* pic;
        short frame;
        if (tile && (pic = tile->pic) != 0)
            frame = 0;
        else {
            pic = this->map->terrains[7].pic;
            frame = Frame_5DA280(7, h, tx, ty);
        }
        if (pic && frame != -1) {
            if (!pic->Hit_51EC30(pt[0] - x0, pt[1] - y0, frame, 0, 0, 0))
                return 0;
        }
    }
    return 1;
}

// 0x5DA460 — first pickable object on `tile` under point `pt` (tile origin
// sx/sy): skips dying objects (+0x48 >= 7), unselectable ones when `flag`, and
// those below the view's level (+0x145). Modes 0x2B/0x2C only take the
// player's own units; 0x2C box-tests against `a4` (0x52B670) and adds each hit
// to the selection (0x4AD680). Otherwise point-tests (0x52B590, 5 px slop) and
// prefers own units, then higher level; `prev` wins when nothing came before
// it. Writes the object's screen anchor (+0x28/+0x2A plus 0x52AD70's offset).
// WIP: 12 diff lines, stack slots only: the original homes the 0x52AD70 outs
// x0/y0/x1/y1 in sx-arg/frame/sy-arg/pt-arg and the loop index at [esp+0x1c];
// VC6 here assigns them in the reverse order (index at [esp+0x18]).
// Declaration order, function-scope outs, do/while; Scripts/permute.py: no change.
// W4-15: function-scope `int i` + outs, dy/dx zeroing order: no change.
// W7-9: all 24 declaration orders of dx/dy/w/h at block and function scope:
// always 12 lines; SymPad scan (0..63): no change.
// close2: 24 scope combos (dx/dy and w/h at function scope, loop top, tail,
// a call-only block for w/h; for-scope or function-scope i), dx = dy = 0,
// operand orders of the out sums: all 11. slotlog list: found, this, dx, dy,
// i, tile, pt, sy, sx, ..., h, w (orig homes dx->sx, w->sy, h->pt).
WIP_FUNC(0x5DA460)
ViewObject* RGE_View::Find_5DA460(ViewTile* tile, short sx, short sy, short tx, short ty,
                                ViewPoint* pt, int a4, short* out_x, short* out_y,
                                ViewObject* prev, char flag)
{
    ViewObject* found = 0;
    for (int i = 0; i < tile->num_objs; i++) {
        ViewObject* o = tile->objs[i];
        if (o->f48 >= 7)
            continue;
        if (flag && !o->f8->fog_visibility_6d)
            continue;
        if (o->f8->interaction_mode_95 < mode2)
            continue;
        if (mode == 0x2b || mode == 0x2c) {
            if (o->owner_0c != world)
                continue;
            if (mode == 0x2c) {
                if (!o->Hit_52B670(sx, sy, ((ViewPoint*)a4)->x, ((ViewPoint*)a4)->y, pt->x,
                                   pt->y))
                    continue;
                if (!world->Sel_4AD680(o, 0))
                    return found;
                found = o;
                continue;
            }
        }
        if (!o->Hit_52B590(sx, sy, pt->x, pt->y, 5))
            continue;
        if (prev && o == prev) {
            if (found)
                return found;
        } else if (found) {
            if (o->owner_0c != world && found->owner_0c == world)
                continue;
            if (o->f8->interaction_mode_95 < found->f8->interaction_mode_95)
                continue;
        }
        found = o;
        int dx, dy, w, h;
        if (!o->Bounds_52AD70(&dx, &dy, &w, &h)) {
            dx = 0;
            dy = 0;
        }
        *out_x = o->screen_x_28 + dx + sx;
        *out_y = o->f2a + dy + sy;
    }
    return found;
}

// 0x5DA620 — start mouse action `action` at (x, y): 3 = map rect on the
// picked tile, 9 = slot +0x108 click (0 aborts); remember the action and
// position, capture the mouse, 2 = rubber band (clears the selection unless
// a modifier keeps it), 6/8 = centre the view on the picked tile.
MATCH_FUNC(0x5DA620)
int RGE_View::MouseDown_5DA620(unsigned char action, int x, int y, int a4, int a5)
{
    ViewPick pick;
    if (action == 3) {
        if (Pick_5D5BD0(0x28, 0, x, y, &pick, 0) != 0x33)
            return 0;
        int ty = (int)pick.y;
        int tx = (int)pick.x;
        SetRect_5D40F0(tx, ty, tx, ty);
    } else if (action == 9) {
        Pick_5D5BD0(0x28, 0, x, y, &pick, 0);
        drag_tx_308 = (int)pick.x;
        drag_ty_30c = (int)pick.y;
        if (!this->Click_108(x, y, x, y, 1))
            return 0;
        this->SetRedraw_20(1);
    }
    int result = 0;
    drag_16c = action;
    drag_x_170 = x;
    down_x_c8 = x;
    drag_y_174 = y;
    down_y_cc = y;
    CaptureMouse_4A1C70();
    unsigned char m = drag_16c;
    if (m == 1 || m == 2 || m == 6 || m == 7 || m == 8)
        g_game_6645c4->M_41F920();
    if (drag_16c == 2) {
        if ((!a5 && !a4) || (world->sel_1a4 && world->sel_1a4->HasGroup_52C040()))
            world->Unsel_4AD800();
        this->SetRedraw_20(1);
    }
    if ((drag_16c == 6 || drag_16c == 8) && Pick_5D5BD0(0x28, 0, x, y, &pick, 0) == 0x33) {
        world->SetPos_4ACA30(pick.x + 0.5f, pick.y + 0.5f, 0);
        this->SetRedraw_20(1);
        result = 1;
    }
    return result;
}

#ifndef MATCHED_NATIVE
// WIP: 144 instructions differ (was 150; permute: if_negate_swap drag branch, removed parens around y condition, reordered m/edge declarations, swapped drag_x/drag_y stores, temp tmp1=pick.x; cleaned pads). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 33/34 = bug fixed: the permuter's `int tmp1 = pick.x` truncated the float x passed to sel_1a4->Move_38 (extra _ftol + fild); pick.x goes straight in, call counts now equal (144 -> 149)
// WIP: 144 instructions differ (was 149; permute: temp tmp1=pick.x kept for gain). Left: register/scheduling differences.
// 2026-12-17 big-WIP wave: logic bug fixed again (144 -> 149): a later permute
// round had put `int tmp1 = pick.x` back, truncating the float x for Move_38.
// 2026-12-18 slot wave 2 (blk 149 -> 94): one function-scope `pt` for the
// three cursor warps (the original keeps all three at [esp+0x18]; frame now
// 0x24 like the original) and the default arm ends with its own copy of the
// view-centre compare + return (the original's second copy at the end).
// Left: drag_x (+0x170, read at entry) is spilled to [esp+0x10] because the
// world pointer loaded for vx/vy is CSE'd into the default arm's first
// SetPos and takes edx (the original reloads world there; World() getter,
// a world local, vx/vy order, a px local did not change it); case 6 does not
// fall into the shared compare (case 8's `drag = x, y` arm is not
// cross-jumped into case 6's); scheduling of the default arm's warp and the
// m == 4 block order.
// 2026-12-21 (wave 5, 94 -> 29): the default arm reads the world through a slot pointer `pw = &world`
// at the first SetPos (object and view_x) and the second's view_y (a 2^6 cross product over the six
// world reads of the two edge-scroll SetPos lines; greedy from there over all 19 reads x {chain, pw,
// accessor} finds nothing more). It breaks the entry CSE of the world pointer the note above describes,
// so drag_x is no longer spilled; but it adds `mov eax,ecx` copies the original does not have (the
// original reloads [esi+0x10c] per SetPos without them). Left: those copies, case 6's shared tail.
// 2026-12-21 (wave 6, 29 -> 25): the warp's drag stores x before y like cases 7/8 (swap2.py). Case 6
// with its own copy of the view compare (+ return 0 / + the whole tail): 44 / 88.
// 2026-12-22 wave 9 (25, analysis): the original's compare after case 6 is the switch JOIN, laid out there
// (case 8's warp arm `jmp`s to it, case 8's `drag = x, y` arm `jle`s into case 6's identical two stores):
// in the original that 9-byte store tail cross-jumped (C2's cost estimate needs > 20, see
// docs/matching.md wave 9), ours keeps two copies and the join lands after case 8. pickdiff: the rr
// phase is right through case 8 (the default arm's `ox = drag_x` pick is one ahead). `goto redraw`
// into case 7's warp tail from a case-6 compare copy scores 20 but is not the original's shape.
WIP_FUNC(0x5DA7F0)
int C_viewMove::MouseMove_5DA7F0(int x, int y)
{
    if (x == drag_x_170 && y == drag_y_174)
        return 0;
    ViewWorld** pw = &world;
    float vx = world->view_x;
    float vy = world->view_y;
    int d;
    ViewPick pick;
    ViewPOINT pt;
    switch (drag_16c) {
    case 2:
        drag_x_170 = x;
        drag_y_174 = y;
        Clip_4A1D80(&drag_x_170, &drag_y_174);
        this->SetRedraw_20(1);
        return 0;
    case 6:
        if (this->Contains_CC(x, y) &&
            Pick_5D5BD0(0x28, 0, x, y, &pick, 0) == 0x33)
            world->SetPos_4ACA30(pick.x + 0.5f, pick.y + 0.5f, 0);
        drag_x_170 = x;
        drag_y_174 = y;
        break;
    case 7:
        d = y - drag_y_174;
        if (d != 0 && d < 100 && d > -100) {
            short s = (short)(d * 0.5f);
            ((ViewWorldScroll*)world)->s172 += s;
            ((ViewWorldScroll*)world)->s170 -= s;
        }
        d = x - drag_x_170;
        if (d != 0 && d < 100 && d > -100) {
            short s = (short)(d * 0.5f);
            ((ViewWorldScroll*)world)->s172 += s;
            ((ViewWorldScroll*)world)->s170 += s;
        }
        if (!(abs(y - down_y_cc) <= 8 && abs(x - down_x_c8) <= 8)) {
            pt.y = down_y_cc;
            pt.x = down_x_c8;
            ClientToScreen(render_area_20->Wnd_4, &pt);
            SetCursorPos(pt.x, pt.y);
            drag_x_170 = down_x_c8;
            drag_y_174 = down_y_cc;
            this->SetRedraw_20(1);
            return 1;
        } else {
            drag_x_170 = x;
            drag_y_174 = y;
            this->SetRedraw_20(1);
            return 1;
        }
    case 8:
        d = y - drag_y_174;
        if (d != 0 && d < 100 && d > -100) {
            float s = (float)(int)(d * 0.5f);
            world->SetPos_4ACA30(world->view_x - s, world->view_y + s, 0);
        }
        d = x - drag_x_170;
        if (d != 0 && d < 100 && d > -100) {
            float s = (float)(int)(d * 0.5f);
            world->SetPos_4ACA30(world->view_x + s, world->view_y + s, 0);
        }
        if (abs(y - down_y_cc) <= 8 && abs(x - down_x_c8) <= 8) {
            drag_x_170 = x;
            drag_y_174 = y;
        } else {
            pt.y = down_y_cc;
            pt.x = down_x_c8;
            ClientToScreen(render_area_20->Wnd_4, &pt);
            SetCursorPos(pt.x, pt.y);
            drag_x_170 = down_x_c8;
            drag_y_174 = down_y_cc;
        }
        break;
    default: {
        unsigned char m = drag_16c;
        int edge;
        if (m == 3 || m == 4 || m == 9) {
            if ((x < clip_rect_24[0] + tile_w && x < drag_x_170) ||
                (x > clip_rect_24[2] - tile_w && x > drag_x_170) ||
                y < clip_rect_24[1] + tile_h && y < drag_y_174 ||
                (y > clip_rect_24[3] - tile_h && y > drag_y_174))
                edge = 1;
            else
                edge = 0;
        } else
            edge = 1;
        d = y - drag_y_174;
        if (d != 0 && d < 200 && d > -200 && edge) {
            float s = d * 0.0625f;
            (*pw)->SetPos_4ACA30((*pw)->view_x - s, world->view_y + s, 0);
        }
        d = x - drag_x_170;
        if (d != 0 && d < 200 && d > -200 && edge) {
            float s = d * 0.0625f;
            world->SetPos_4ACA30(world->view_x + s, (*pw)->view_y + s, 0);
        }
        int ox = drag_x_170;
        int oy = drag_y_174;
        drag_x_170 = x;
        drag_y_174 = y;
        if (edge) {
            if (abs(y - down_y_cc) > 8 || abs(x - down_x_c8) > 8) {
                pt.y = down_y_cc;
                pt.x = down_x_c8;
                ClientToScreen(render_area_20->Wnd_4, &pt);
                SetCursorPos(pt.x, pt.y);
                drag_x_170 = down_x_c8;
                drag_y_174 = down_y_cc;
            }
        } else {
            down_x_c8 = x;
            down_y_cc = y;
        }
        m = drag_16c;
        if (m == 3) {
            if (Pick_5D5BD0(0x28, 0, x, y, &pick, 0) == 0x33 && world)
                SetRect_5D40F0(map_left_148, map_top_14c, (int)pick.x, (int)pick.y);
        } else if (m == 4) {
            if (((ViewWorldScroll*)world)->sel_1a4 &&
                Pick_5D5BD0(0x28, 0, x, y, &pick, 0) == 0x33) {
                ((ViewWorldScroll*)world)->sel_1a4->Move_38(pick.x, pick.y, 0);
                ViewSelMove* s = ((ViewWorldScroll*)world)->sel_1a4;
                unsigned char ok;
                if (s->f18)
                    ok = s->f18->Min_41ABD0();
                else if (s->f10)
                    ok = s->f10->MinType_526430();
                else
                    ok = 1;
                if (!ok)
                    this->SetRedraw_20(2);
                else
                    this->SetRedraw_20(1);
            }
        } else if (m == 9) {
            this->Click_108(ox, oy, x, y, 2);
            this->SetRedraw_20(1);
        }
        if (vx == world->view_x && vy == world->view_y)
            return 0;
        this->SetRedraw_20(1);
        return 1;
    }
    }
    if (vx == world->view_x && vy == world->view_y)
        return 0;
    this->SetRedraw_20(1);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5DAE90)
void RGE_View::MouseUp_5DAE90()
{
    switch (drag_16c) {
    case 2: {
        int x0, x1, y0, y1;
        if (down_x_c8 > drag_x_170) {
            x0 = drag_x_170;
            x1 = down_x_c8;
        } else {
            x0 = down_x_c8;
            x1 = drag_x_170;
        }
        if (down_y_cc > drag_y_174) {
            y0 = drag_y_174;
            y1 = down_y_cc;
        } else {
            y0 = down_y_cc;
            y1 = drag_y_174;
        }
        Select_5D5C70(4, x0, y0, x1, y1);
        this->SetRedraw_20(1);
        break;
    }
    case 1:
    case 6:
    case 7:
    case 8: {
        ViewPOINT pt;
        pt.x = down_x_c8;
        pt.y = down_y_cc;
        ClientToScreen(render_area_20->Wnd_4, &pt);
        SetCursorPos(pt.x, pt.y);
        break;
    }
    case 9:
        this->Click_108(down_x_c8, down_y_cc, down_x_c8, down_y_cc, 0);
        this->SetRedraw_20(1);
        break;
    }
    unsigned char m = drag_16c;
    if (m == 1 || m == 2 || m == 6 || m == 7 || m == 8)
        g_game_6645c4->M_41F8B0();
    Hook_4A1CD0();
    drag_16c = 0;
}
#endif

// 0x5DAFC0 — scenario-editor drag from (x0, y0) to tile under (x1, y1):
// screens 9/10 paint terrain/elevation with the brush (+0x42E) while the
// button is down, 19 draws cliffs (erase in mode +0x1E0 == 1), 22 a line;
// remembers the tile in +0x308/+0x30C.
MATCH_FUNC(0x5DAFC0)
int RGE_View::EditDrag_5DAFC0(int x0, int y0, int x1, int y1, int down)
{
    ViewPick pick;
    if (Pick_5D5BD0(0x28, 0, x1, y1, &pick, 0) != 0x33)
        return 0;
    int tx = (int)pick.x;
    int ty = (int)pick.y;
    Pick_5D5BD0(0x28, 0, x0, y0, &pick, 0);
    short brush = g_game_6645c4->editorBrushSize_42E;
    switch (g_game_6645c4->game_state_1DC) {
    case 9:
        if (down && g_game_6645c4->editorTerrain_42A != -1)
            ((ViewMapVt*)map)->Terrain_10(drag_tx_308, drag_ty_30c, tx, ty, brush, g_game_6645c4->editorTerrain_42A);
        break;
    case 10:
        if (down && g_game_6645c4->editorElevation_42C != -1)
            ((ViewMapVt*)map)->Elev_18(drag_tx_308, drag_ty_30c, tx, ty, brush, g_game_6645c4->editorElevation_42C);
        break;
    case 19:
        if (g_game_6645c4->field_1E0 == 1)
            ((ViewMapVt*)map)->Cliff_20(drag_tx_308, drag_ty_30c, tx, ty, 0, 1);
        else
            ((ViewMapVt*)map)->Cliff_20(drag_tx_308, drag_ty_30c, tx, ty, 0, 0);
        this->SetRedraw_20(2);
        break;
    case 22:
        if (down)
            ((ViewMapVt*)map)->Line_28(drag_tx_308, drag_ty_30c, tx, ty);
        break;
    }
    drag_tx_308 = tx;
    drag_ty_30c = ty;
    return 1;
}

// 0x5DB170 — slot +0xF0 hit query: nothing outside the panel (slot +0xCC);
// otherwise report the hovered id pair (+0x354/+0x360) or none (0, 0, -1).
MATCH_FUNC(0x5DB170)
int RGE_View::Hit_5DB170(int x, int y, int* a3, int* a4, int a5, int* a6, char* a7, int a8)
{
    if (!this->Contains_CC(x, y))
        return 0;
    if (this->f360) {
        *a3 = this->highlight_id_354;
        *a4 = this->f360;
        *a6 = this->f360;
    } else {
        *a3 = 0;
        *a4 = 0;
        *a6 = -1;
    }
    if (a7)
        *a7 = 0;
    return 1;
}

MATCH_FUNC(0x5DB200)
void RGE_View::FreeAnims_5DB200()
{
    ViewAnimNode* p = anims_368;
    while (p) {
        ViewAnimNode* n = p->next;
        free_5F90B0(p);
        p = n;
    }
    anims_368 = 0;
}

// 0x5DB240 — is object `id` in the last frame's draw list (+0x348, layer 6..40)
// and, unless `any`, not hidden (flag bit 0)?
MATCH_FUNC(0x5DB240)
char RGE_View::Visible_5DB240(int id, char any)
{
    ViewHitObj* o = overlay_348->Find_5DC9D0(id, 6, 0x28, 0);
    if (!o)
        return 0;
    if (!any && (o->flags & 1))
        return 0;
    return 1;
}

// 0x5DB280..0x5DBDF0 (and 0x5DBF90..0x5DC270) — elevation shape lists for the
// tile heights 1..16 (0x5D8B30): from the 8 neighbour heights `h` pick the
// PatternMasks (+0x4B0 table) that shade the slope; `out`/`*n` get the masks.
MATCH_FUNC(0x5DB280)
void RGE_View::Elev_5DB280(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[1] == 0) + (h[5] == 0) + (h[4] == 0);
    if (h[3]==0) {
        out[*n] = pattern_4b0[18];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[19];
        (*n)++;
    }
    if (h[4] == 0 || h[4] == 2 || h[4] == 10 || h[4] == 6 || h[4] == 3 || h[4] == 11) {
        out[*n] = pattern_4b0[8];
        (*n)++;
    } else if (h[0]==0) {
        out[*n] = pattern_4b0[26];
        (*n)++;
    }
    if (h[5] == 0 || h[5] == 4 || h[5] == 12 || h[5] == 8 || h[5] == 2 || h[5] == 10) {
        out[*n] = pattern_4b0[7];
        (*n)++;
    } else if (h[2]==0) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
    if (h[5]==13) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[6]==13) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[2]==0) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[4]==13) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[7]==13) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[0]==0) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
}

MATCH_FUNC(0x5DB400)
void RGE_View::Elev_5DB400(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[3] == 0) + (h[7] == 0) + (h[6] == 0);
    if (h[1]==0) {
        out[*n] = pattern_4b0[16];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[17];
        (*n)++;
    }
    if (h[7] == 0 || h[7] == 1 || h[7] == 9 || h[7] == 5 || h[7] == 3 || h[7] == 11) {
        out[*n] = pattern_4b0[10];
        (*n)++;
    } else if (h[0]==0) {
        out[*n] = pattern_4b0[26];
        (*n)++;
    }
    if (h[6] == 0 || h[6] == 1 || h[6] == 9 || h[6] == 7 || h[6] == 4 || h[6] == 12) {
        out[*n] = pattern_4b0[5];
        (*n)++;
    } else if (h[2]==0) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
    if (h[4]==14) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[7]==14) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[0]==0) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[6]==14) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[5]==14) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[2]==0) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
}

MATCH_FUNC(0x5DB580)
void RGE_View::Elev_5DB580(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[2] == 0) + (h[6] == 0) + (h[5] == 0);
    if (h[0]==0) {
        out[*n] = pattern_4b0[12];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[13];
        (*n)++;
    }
    if (h[5] == 0 || h[5] == 4 || h[5] == 12 || h[5] == 8 || h[5] == 2 || h[5] == 10) {
        out[*n] = pattern_4b0[7];
        (*n)++;
    } else if (h[1]==0) {
        out[*n] = pattern_4b0[34];
        (*n)++;
    }
    if (h[6] == 0 || h[6] == 1 || h[6] == 9 || h[6] == 7 || h[6] == 4 || h[6] == 12) {
        out[*n] = pattern_4b0[5];
        (*n)++;
    } else if (h[3]==0) {
        out[*n] = pattern_4b0[35];
        (*n)++;
    }
}

MATCH_FUNC(0x5DB680)
void RGE_View::Elev_5DB680(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[0] == 0) + (h[7] == 0) + (h[4] == 0);
    if (h[2]==0) {
        out[*n] = pattern_4b0[14];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[15];
        (*n)++;
    }
    if (h[7] == 0 || h[7] == 1 || h[7] == 9 || h[7] == 5 || h[7] == 3 || h[7] == 11) {
        out[*n] = pattern_4b0[10];
        (*n)++;
    } else if (h[3]==0) {
        out[*n] = pattern_4b0[37];
        (*n)++;
    }
    if (h[4] == 0 || h[4] == 2 || h[4] == 10 || h[4] == 6 || h[4] == 3 || h[4] == 11) {
        out[*n] = pattern_4b0[8];
        (*n)++;
    } else if (h[1]==0) {
        out[*n] = pattern_4b0[36];
        (*n)++;
    }
}

MATCH_FUNC(0x5DB780)
void RGE_View::Elev_5DB780(int* h, unsigned char** out, int* n)
{
    *n = 0;
    if (h[7] == 0 || h[7] == 8 || h[7] == 14 || h[7] == 15) {
        out[*n] = pattern_4b0[6];
        (*n)++;
    } else {
        if (h[0]==0) {
            out[*n] = pattern_4b0[12];
            (*n)++;
        }
        if (h[3]==0) {
            out[*n] = pattern_4b0[35];
            (*n)++;
        }
    }
    if (h[5] == 0 || h[5] == 4 || h[5] == 12 || h[5] == 8 || h[5] == 2 || h[5] == 10) {
        out[*n] = pattern_4b0[7];
        (*n)++;
    } else {
        if (h[1] == 0 || h[1] == 2 || h[1] == 10) {
            out[*n] = pattern_4b0[34];
            (*n)++;
        }
        if (h[2] == 0 || h[2] == 4 || h[2] == 12) {
            out[*n] = pattern_4b0[28];
            (*n)++;
        }
    }
    if ((h[3] == 1 || h[3] == 9) && (h[7] == 3 || h[7] == 11)) {
        out[*n] = pattern_4b0[35];
        (*n)++;
    }
    if ((h[7] == 1 || h[7] == 9) && (h[0] == 3 || h[0] == 11)) {
        out[*n] = pattern_4b0[12];
        (*n)++;
    }
    if (h[5]==13) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[6]==13) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[4]==1) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[4]==9) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[2]==0) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
}

MATCH_FUNC(0x5DB920)
void RGE_View::Elev_5DB920(int* h, unsigned char** out, int* n)
{
    *n = 0;
    if (h[4] == 0 || h[4] == 7 || h[4] == 13 || h[4] == 15) {
        out[*n] = pattern_4b0[4];
        (*n)++;
    } else {
        if (h[0]==0) {
            out[*n] = pattern_4b0[12];
            (*n)++;
        }
        if (h[1]==0) {
            out[*n] = pattern_4b0[34];
            (*n)++;
        }
    }
    if (h[6] == 0 || h[6] == 4 || h[6] == 12 || h[6] == 7 || h[6] == 1 || h[6] == 9) {
        out[*n] = pattern_4b0[5];
        (*n)++;
    } else {
        if (h[3] == 0 || h[3] == 1 || h[3] == 9) {
            out[*n] = pattern_4b0[35];
            (*n)++;
        }
        if (h[2] == 0 || h[2] == 4 || h[2] == 12) {
            out[*n] = pattern_4b0[28];
            (*n)++;
        }
    }
    if (h[7]==2) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[7]==10) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[0]==0) {
        out[*n] = pattern_4b0[12];
        (*n)++;
    }
    if (h[5]==14) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[2]==0) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
    if (h[1]==0) {
        out[*n] = pattern_4b0[34];
        (*n)++;
    }
    if ((h[0] == 3 || h[0] == 11) && (h[4] == 2 || h[4] == 10)) {
        out[*n] = pattern_4b0[12];
        (*n)++;
    }
    if ((h[4] == 3 || h[4] == 11) && (h[1] == 2 || h[1] == 10)) {
        out[*n] = pattern_4b0[34];
        (*n)++;
    }
}

MATCH_FUNC(0x5DBAD0)
void RGE_View::Elev_5DBAD0(int* h, unsigned char** out, int* n)
{
    *n = 0;
    if (h[4] == 0 || h[4] == 2 || h[4] == 10 || h[4] == 6 || h[4] == 3 || h[4] == 11) {
        out[*n] = pattern_4b0[8];
        (*n)++;
    } else {
        if (h[0] == 0 || h[0] == 3 || h[0] == 11) {
            out[*n] = pattern_4b0[26];
            (*n)++;
        }
        if (h[1] == 0 || h[1] == 2 || h[1] == 10) {
            out[*n] = pattern_4b0[36];
            (*n)++;
        }
    }
    if (h[6] == 0 || h[6] == 14 || h[6] == 16 || h[6] == 6) {
        out[*n] = pattern_4b0[9];
        (*n)++;
    } else {
        if (h[2]==0) {
            out[*n] = pattern_4b0[14];
            (*n)++;
        }
        if (h[3]==0) {
            out[*n] = pattern_4b0[37];
            (*n)++;
        }
    }
    if ((h[3] == 1 || h[3] == 9) && (h[6] == 4 || h[6] == 12)) {
        out[*n] = pattern_4b0[37];
        (*n)++;
    }
    if ((h[6] == 1 || h[6] == 9) && (h[2] == 4 || h[2] == 12)) {
        out[*n] = pattern_4b0[14];
        (*n)++;
    }
    if (h[5]==1) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[5]==9) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[0]==1) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[0]==9) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[4]==13) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
}

MATCH_FUNC(0x5DBC70)
void RGE_View::Elev_5DBC70(int* h, unsigned char** out, int* n)
{
    *n = 0;
    if (h[7] == 0 || h[7] == 1 || h[7] == 9 || h[7] == 5 || h[7] == 11 || h[7] == 3) {
        out[*n] = pattern_4b0[10];
        (*n)++;
    } else {
        if (h[0] == 0 || h[0] == 3 || h[0] == 11) {
            out[*n] = pattern_4b0[26];
            (*n)++;
        }
        if (h[3] == 0 || h[3] == 1 || h[3] == 9) {
            out[*n] = pattern_4b0[37];
            (*n)++;
        }
    }
    if (h[5] == 0 || h[5] == 5 || h[5] == 13 || h[5] == 16) {
        out[*n] = pattern_4b0[11];
        (*n)++;
    } else {
        if (h[1]==0) {
            out[*n] = pattern_4b0[36];
            (*n)++;
        }
        if (h[2]==0) {
            out[*n] = pattern_4b0[14];
            (*n)++;
        }
    }
    if ((h[2] == 4 || h[2] == 12) && (h[5] == 2 || h[5] == 10)) {
        out[*n] = pattern_4b0[14];
        (*n)++;
    }
    if ((h[5] == 4 || h[5] == 12) && (h[1] == 2 || h[1] == 10)) {
        out[*n] = pattern_4b0[36];
        (*n)++;
    }
    if (h[6]==2) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[6]==10) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[4]==14) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[0]==0) {
        out[*n] = pattern_4b0[26];
        (*n)++;
    }
}

MATCH_FUNC(0x5DBDF0)
void RGE_View::Elev_5DBDF0(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[3] == 0) + (h[7] == 0) + (h[6] == 0);
    if (h[1]==0) {
        out[*n] = pattern_4b0[30];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[31];
        (*n)++;
    }
    if (h[6] == 0 || h[6] == 6 || h[6] == 14 || h[6] == 16) {
        out[*n] = pattern_4b0[9];
        (*n)++;
    }
    if (h[7] == 0 || h[7] == 8 || h[6] == 14 || h[6] == 15) {
        out[*n] = pattern_4b0[6];
        (*n)++;
    }
    if (h[3]==1) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[3]==9) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[7]==1) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[7]==9) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[4]==1) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[4]==9) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[5]==1) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[5]==9) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[6]==1) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[6]==9) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
}

MATCH_FUNC(0x5DBF90)
void RGE_View::Elev_5DBF90(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[1] == 0) + (h[5] == 0) + (h[4] == 0);
    if (c > 1) {
        out[*n] = pattern_4b0[33];
        (*n)++;
    }
    if (h[3]==0) {
        out[*n] = pattern_4b0[32];
        (*n)++;
    }
    if (h[4]==0 || h[4]==15 || h[4]==13 || h[4]==7) {
        out[*n] = pattern_4b0[4];
        (*n)++;
    }
    if (h[5]==0 || h[5]==16 || h[5]==13 || h[5]==5) {
        out[*n] = pattern_4b0[11];
        (*n)++;
    }
    if (h[2]==0) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[0]==0) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[7]==2 || h[7]==10) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[4]==2 || h[4]==10) {
        out[*n] = pattern_4b0[23];
        (*n)++;
    }
    if (h[6]==2 || h[6]==10) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
    if (h[5]==2 || h[5]==10) {
        out[*n] = pattern_4b0[20];
        (*n)++;
    }
}

MATCH_FUNC(0x5DC0F0)
void RGE_View::Elev_5DC0F0(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[2] == 0) + (h[6] == 0) + (h[5] == 0);
    if (h[0]==0) {
        out[*n] = pattern_4b0[26];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[27];
        (*n)++;
    }
    if (h[0]==3 || h[0]==11 || h[0]==5 || h[0]==6) {
        out[*n] = pattern_4b0[26];
        (*n)++;
    }
    if (h[5]==0 || h[5]==16 || h[5]==13 || h[5]==5) {
        out[*n] = pattern_4b0[11];
        (*n)++;
    } else {
        if (h[1]==0) {
            out[*n] = pattern_4b0[36];
            (*n)++;
        }
        if (h[1]==2 || h[1]==10) {
            out[*n] = pattern_4b0[36];
            (*n)++;
        }
        if (h[5]==2 || h[5]==10) {
            out[*n] = pattern_4b0[14];
            (*n)++;
        }
    }
    if (h[6]==0 || h[6]==16 || h[6]==14 || h[6]==6) {
        out[*n] = pattern_4b0[9];
        (*n)++;
    } else {
        if (h[3]==0) {
            out[*n] = pattern_4b0[37];
            (*n)++;
        }
        if (h[6]==1 || h[6]==9) {
            out[*n] = pattern_4b0[14];
            (*n)++;
        }
    }
    if (h[4]==14) {
        out[*n] = pattern_4b0[21];
        (*n)++;
    }
    if (h[7]==13) {
        out[*n] = pattern_4b0[26];
        (*n)++;
    }
}

MATCH_FUNC(0x5DC270)
void RGE_View::Elev_5DC270(int* h, unsigned char** out, int* n)
{
    *n = 0;
    int c = (h[0] == 0) + (h[7] == 0) + (h[4] == 0);
    if (h[2]==0) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
    if (c > 1) {
        out[*n] = pattern_4b0[29];
        (*n)++;
    }
    if (h[2]==4 || h[2]==12 || h[2]==7 || h[2]==8) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
    if (h[4]==0 || h[4]==15 || h[4]==13 || h[4]==7) {
        out[*n] = pattern_4b0[4];
        (*n)++;
    } else {
        if (h[1]==0) {
            out[*n] = pattern_4b0[34];
            (*n)++;
        }
        if (h[1]==2 || h[1]==10) {
            out[*n] = pattern_4b0[34];
            (*n)++;
        }
        if (h[4]==2 || h[4]==10) {
            out[*n] = pattern_4b0[12];
            (*n)++;
        }
    }
    if (h[7]==0 || h[7]==15 || h[7]==14 || h[7]==8) {
        out[*n] = pattern_4b0[6];
        (*n)++;
    } else {
        if (h[3]==0) {
            out[*n] = pattern_4b0[35];
            (*n)++;
        }
        if (h[7]==1 || h[7]==9) {
            out[*n] = pattern_4b0[12];
            (*n)++;
        }
    }
    if (h[5]==14) {
        out[*n] = pattern_4b0[22];
        (*n)++;
    }
    if (h[6]==13) {
        out[*n] = pattern_4b0[28];
        (*n)++;
    }
}
