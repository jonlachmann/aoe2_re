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
// vtable 0x62CC3C, clear the view state (scroll mirrored to g_77221c/g_772220,
// last cursor -9999.0f, rect -1 via 0x5D40F0), 8-entry +0x36C table
// (calloc 8 x 0x14), clear the hit/level tables. Written as a real ctor whose
// clears sit in an inline Mid ctor (so the EH state store lands late).
#ifndef MATCHED_NATIVE
extern int g_77221c;
extern int g_772220;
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
        f_100 = 0;
        f_104 = 0;
        f_108 = 0;
        f_10c = 0;
        f_110 = 0;
        f_114 = 0;
        f_116 = 0;
        f_11a = 0;
        f_118 = 0;
        f_11c = 0;
        f_122 = 0;
        f_124 = 0;
        f_126 = 0;
        f_128 = 0;
        f_12a = 0;
        f_12c = 0;
        f_12e = 0;
        f_130 = 0;
        f_132 = 0;
        f_134 = 0;
        f_136 = 0;
        f_138 = 0;
        f_f8 = 0;
        f_fc = 0;
        g_77221c = f_f8;
        g_772220 = f_fc;
        f_13c = -9999.0f;
        f_140 = -9999.0f;
        f_144 = 0;
        f_146 = 0;
        f_338 = 0;
        f_158 = -1;
        f_15c = 0;
        f_160 = 0;
        f_164 = 0;
        f_168 = 0;
        f_16c = 0;
        f_170 = -1;
        f_174 = -1;
        f_178 = 0;
        for (int z = 0; z < 4; z++)
            f_17c[z] = 0;
    }
    char pad_4[0xf8 - 0x4];
    int f_f8;               // +0xF8
    int f_fc;               // +0xFC
    int f_100;              // +0x100
    int f_104;              // +0x104
    int f_108;              // +0x108
    int f_10c;              // +0x10C
    int f_110;              // +0x110
    short f_114;            // +0x114
    short f_116;            // +0x116
    short f_118;            // +0x118
    short f_11a;            // +0x11A
    short f_11c;            // +0x11C
    char pad_11e[0x122 - 0x11e];
    short f_122;            // +0x122
    short f_124;            // +0x124
    short f_126;            // +0x126
    short f_128;            // +0x128
    short f_12a;            // +0x12A
    short f_12c;            // +0x12C
    short f_12e;            // +0x12E
    short f_130;            // +0x130
    short f_132;            // +0x132
    short f_134;            // +0x134
    short f_136;            // +0x136
    short f_138;            // +0x138
    char pad_13a[0x13c - 0x13a];
    float f_13c;            // +0x13C
    float f_140;            // +0x140
    unsigned char f_144;    // +0x144
    char pad_145[0x146 - 0x145];
    unsigned char f_146;    // +0x146
    char pad_147[0x158 - 0x147];
    short f_158;            // +0x158
    char pad_15a[0x15c - 0x15a];
    int f_15c;              // +0x15C
    int f_160;              // +0x160
    int f_164;              // +0x164
    int f_168;              // +0x168
    unsigned char f_16c;    // +0x16C
    char pad_16d[0x170 - 0x16d];
    int f_170;              // +0x170
    int f_174;              // +0x174
    int f_178;              // +0x178
    int f_17c[4];            // +0x17C..+0x188
    int f_18c;              // +0x18C
    int f_190;              // +0x190
    int f_194;              // +0x194
    int f_198;              // +0x198
    int f_19c;              // +0x19C
    char pad_1a0[0x2dc - 0x1a0];
    int f_2dc;              // +0x2DC
    int f_2e0;              // +0x2E0
    int f_2e4;              // +0x2E4
    int f_2e8;              // +0x2E8
    int f_2ec;              // +0x2EC
    int f_2f0;              // +0x2F0
    int f_2f4;              // +0x2F4
    char pad_2f8[0x2fc - 0x2f8];
    int f_2fc;              // +0x2FC
    int f_300;              // +0x300
    int f_304;              // +0x304
    char pad_308[0x310 - 0x308];
    int f_310[5];          // +0x310
    int f_324[5];          // +0x324
    int f_338;              // +0x338
    int f_33c;              // +0x33C
    int f_340;              // +0x340
    int f_344;              // +0x344
    int f_348;              // +0x348
    int f_34c;              // +0x34C
    int f_350;              // +0x350
    int f_354;              // +0x354
    int f_358;              // +0x358
    int f_35c;              // +0x35C
    int f_360;              // +0x360
    int f_364;              // +0x364
    int f_368;              // +0x368
    void* f_36c;            // +0x36C
    int f_370;              // +0x370
    int f_374;              // +0x374
    int f_378[9];          // +0x378
    int f_39c[17];          // +0x39C
    int f_3e0[17];          // +0x3E0
    int f_424[17];          // +0x424
    int f_468[18];          // +0x468
    int f_4b0[40];          // +0x4B0
    char pad_550[0x8a4 - 0x550];
    int f_8a4;              // +0x8A4
    int f_8a8;              // +0x8A8
    int f_8ac;              // +0x8AC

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
extern int g_772238;
extern unsigned char** g_771600;
class C_view_DtorBase {
public:
    virtual void Vt_00();
    ~C_view_DtorBase();           // 0x4A03B0
    void Other_4A03B0();          // 0x4A03B0 same body, named
};
class C_view_Dtor_5D2230 : public C_view_DtorBase {
public:
    char pad_04[0x160 - 4];
    void* f160;                   // +0x160 pen
    char pad_164[4];
    TShape* f168;           // +0x168
    char pad_16c[0x18c - 0x16c];
    TClipSpan* f18c;       // +0x18C
    TClipSpan* f190;       // +0x190
    TClipSpan* f194;       // +0x194
    void* f198;                   // +0x198
    void* f19c;                   // +0x19C
    char pad_1a0[0x2dc - 0x1a0];
    void* f2dc;                   // +0x2DC
    char pad_2e0[0x2f0 - 0x2e0];
    void* f2f0;                   // +0x2F0
    char pad_2f4[0x310 - 0x2f4];
    void* hit_pool[5];            // +0x310
    char pad_324[0x340 - 0x324];
    void* f340;                   // +0x340
    char pad_344[0x348 - 0x344];
    ViewOverlay* f348;            // +0x348
    ViewOverlay* f34c;            // +0x34C
    char pad_350[0x36c - 0x350];
    void* f36c;                   // +0x36C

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
// VIEW_ICM (9 remap tables, published as g_771600), STEMPLET (17 templates,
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
extern int g_772238;
extern unsigned char** g_771600;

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

extern int g_66c1b0[];

extern unsigned char g_771604[];
extern int g_66bdb0[];
extern int g_66c1b0[];
extern unsigned char* g_772230;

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
struct ViewSurfaceVt {            // IDirectDrawSurface
    void* s00[7];
    long(__stdcall* BltFast)(ViewSurface* self, int x, int y, ViewSurface* src, TRect* rc,
                             int flags);   // +0x1C
    void* s20[5];
    long(__stdcall* GetBltStatus)(ViewSurface* self, int flags);   // +0x34
};
struct ViewSurface {
    ViewSurfaceVt* vt;
};

extern int g_74079c;

extern int g_77222c;
extern int g_772228;
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern int g_77221c;
extern int g_772220;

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
extern int g_74079C;
extern int g_7407A0;
extern char g_65E3C5;
extern char g_65E3C7;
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
struct ViewHitOut {               // 0x771F08 hit list entry (0x5D9B00)
    int id;
    short level;
    short prio;
    short s8;
    short sa;
};
extern ViewHitOut g_771f08[64];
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
// 4 a rectangle in g_65e3c4, 5 one line, 6 an octagon, 7/8 an open/closed
// polyline of +0x2D points (x[8] then y[8]). Twin of the clip-span pass 0x5D8340.
extern unsigned char g_65e3c4;
extern unsigned char g_65e3c7;
extern int g_65e3c8;

// 0x5D8990 — fog/explored edge shape of tile (c, r): one bit per 8-neighbour
// whose g_77227c[row][col] lacks `mask` (0x80 N/up row, 0x40 right, 0x20 down
// row, 0x10 left, 8/4/2/1 diagonals); off-map neighbours count when `edge`.
// Interior tiles take a straight-line fast path. Returns the shape index from
// the byte table at +0x1B4.
#include "globals.hpp"

// 0x5D8B30 — draw one terrain tile: blends the neighbouring higher-priority
// terrains into a cached tile image (+0x10), builds the elevation shape list
// (switch on tile height, mode g_65e3c0), grid overlay, then blits (0x5D9410).
struct ViewNb { int dx, dy, bit; };
extern ViewNb g_65e4d8[8];
extern int g_65e474[][5];
extern int g_65e3c0;
struct ViewHOff { int a, b; };
extern ViewHOff g_65e3ec[];
extern int g_772208;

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

// 0x5E1A50 — object pick at screen (x, y) for modes 0x29/0x2A. 0x29: collect
// candidates through view slot 0x114 into the 0x771F08 hit list (0x5D9B00), map buildings to
// their owner id, move class-15 entries to the front, then pick: with no `sel`
// the best-scoring (slot 0xF8) selectable object, otherwise the object after
// `sel` (cycling) or the first one. 0x2A tries 0x29 with `any`, then falls back
// to the tile pick 0x5D5BD0(0x28). Returns 0x34 object, 0x32 nothing.
// The partition copies 20 bytes per 12-byte entry (sizeof(ViewPick)), as the original.
MATCH_FUNC(0x5E1A50)
char RGE_View::Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                         ViewObject* sel, int any)
{
    ViewObject* best;
    int count;
    int i;
    int j;
    int k;
    short bx;
    short by;
    ViewHitOut list[64];
    int scores[64];
    ViewObject* obj;

    bx = 0;
    by = 0;
    if (mode == 0x29) {
    out->x = 0;
    out->y = 0;
    out->sx = 0;
    out->sy = 0;
    out->obj = 0;
    out->f10 = 0;
    if (level == 0)
        count = this->Collect_114(x, y, 0, 0x28, 0xf, 4, 1);
    else
        count = this->Collect_114(x, y, 10, 0x1e, 0xf, 4, 1);
    if (count == 0)
        return 0x32;

    for (i = 0; i < count; i++) {
        if (g_771f08[i].id >= 0) {
            obj = this->table_108->objs[g_771f08[i].id];
            if (obj != 0 && obj->f8->type_04 == 0x50 && obj->f1c4 != 0)
                g_771f08[i].id = obj->f1c4->id_04;
        }
    }

    j = 0;
    k = count - 1;
    for (i = count - 1; i >= 0; i--) {
        if (g_771f08[i].id >= 0 &&
            (obj = this->table_108->objs[g_771f08[j].id]) != 0 &&
            obj->f8->cls_16 == 0xf) {
            memcpy(&list[j], &g_771f08[i], sizeof(ViewPick));
            j++;
        } else {
            memcpy(&list[k], &g_771f08[i], sizeof(ViewPick));
            k--;
        }
    }

    if (sel == 0) {
        int best_score;
        best = 0;
        by = 0;
        best_score = 0;
        bx = 0;
        for (i = 0; i < count; i++) {
            scores[i] = 0;
            if (list[i].id >= 0 && (obj = this->table_108->objs[list[i].id]) != 0 &&
                obj->f48 < 7 && obj->f8->interaction_mode_95 >= level) {
                if (any != 0 || this->map->f8ecd != 0 ||
                    this->IsLocal_f4(obj) != 0 ||
                    ((ViewObjVt*)obj)->Kind_fc(this->world) == 0xf) {
                    int s = this->Score_f8(obj, list[i].level);
                    scores[i] = s;
                    if (s > best_score) {
                        bx = list[i].s8 + this->rect_l_90;
                        by = list[i].sa + this->rect_t_94;
                        best = obj;
                        best_score = s;
                    }
                }
            }
        }
        if (best != 0) {
            out->obj = best;
            out->sx = bx;
            out->sy = by;
            out->x = best->f38;
            out->y = best->f3c;
            return 0x34;
        }
    } else {
        int found = 0;
        best = 0;
        for (i = 0; i < count; i++) {
            if (list[i].id >= 0 && (obj = this->table_108->objs[list[i].id]) != 0 &&
                obj->f48 < 7 && obj->f8->interaction_mode_95 >= level &&
                this->Score_f8(obj, list[i].level) > 0) {
                if (any != 0 || this->map->f8ecd != 0 ||
                    this->IsLocal_f4(obj) != 0 ||
                    ((ViewObjVt*)obj)->Kind_fc(this->world) == 0xf) {
                    if (obj == sel) {
                        found = 1;
                    } else if (found) {
                        best = obj;
                        bx = list[i].s8 + this->rect_l_90;
                        by = list[i].sa + this->rect_t_94;
                        break;
                    } else if (best == 0) {
                        best = obj;
                        bx = list[i].s8 + this->rect_l_90;
                        by = list[i].sa + this->rect_t_94;
                    }
                }
            }
        }
        if (found && best == 0) {
            best = sel;
            bx = list[i].s8 + this->rect_l_90;
            by = list[i].sa + this->rect_t_94;
        }
        if (best != 0) {
            out->obj = best;
            out->sx = bx;
            out->sy = by;
            out->x = best->f38;
            out->y = best->f3c;
            return 0x34;
        }
    }
    return 0x32;
    }
    if (mode == 0x2a &&
        this->Pick_5E1A50(0x29, level, x, y, out, sel, 1) == 0x34)
        return 0x34;
    return this->Pick_5D5BD0(0x28, level, x, y, out, sel);
}
