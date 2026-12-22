// stat_obj.cpp: TU192 of the original link order (0x526890-0x52C6B0), low confidence; name: stem.
// Classes: vt:0x627094 nv:0x527A10 nv:0x527A90 nv:0x409CB0 nv:0x52B300 nv:0x436BE0; RGE_Static_Object (source stat_obj)
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/app/C_vt61DA40.cpp, Source/sim/C_cluster_48F830.cpp, Source/sim/C_vt627094.cpp, Source/sim/C_vt627428.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x52C6A0.

// ---- from Source/sim/C_vt627094.cpp
#include "C_vt627094.hpp"
#include "ui/C_cluster_49B030.hpp"   // RGE_Object_Manager, TObNode
#include "crt/crt_callees.hpp"
#include "ui/C_vt622368.hpp"    // authoritative owner-player header (SelectRemove_4AD860)
#include "sim/C_cluster_525610.hpp"   // +0x10 sprite record (0x526920.., 0x52AD70..)
#include <math.h>

class T627094Grid {
public:
    void Remove_482760(T627094Tile* t, RGE_Static_Object* o);
    void Add_482860(T627094Tile* t, RGE_Static_Object* o);
};
#include "engine-late/C_vt62D238.hpp"   // folded: T627094GroupWorld, T627094World, World52C240
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern char g_772214;
extern char g_772215;
extern int g_772218;
#include "globals.hpp"

// Scalar deleting destructor wrappers.

// 0x526890 — constructor (6 args): field defaults, vtable 0x627094, then
// Init_526E10(u, o, x, y, z) when `init`. The vtable is a literal store in
// the middle of the field stores, so it is written through a vptr-only view.
extern char g_vt_627094;
class C_vt627094_526890 {
public:
    void* vptr;
    C_vt627094_526890* Init_526890(RGE_Master_Static_Object* u, RGE_Player* o, float x, float y, float z, int init);
};

class Td526980 {
public:
    void Other_526980();
};

// The +0x18 sprite player (0x41A420 family) as these methods use it.
class T627094bSprite {
public:
    virtual void s00();
    virtual short Frame(RGE_Sprite* rec);                     // +0x04
    virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05();
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s0a();
    virtual void SetFacing(RGE_Sprite* rec, short facing);    // +0x2c
    unsigned char Box_41AB80(int* x0, int* y0, int* x1, int* y1, RGE_Sprite* rec, int facing);
};

#include "sim/C_vt627094_526920.hpp"

// 0x526CA0 — vtable +0x08: remove from the world. Objects that cannot be
// recycled (+0xb0 clear or 0x5EA770 refuses) are deleted outright.
class T627094Cells { public: void Notify_5D0760(RGE_Static_Object* o); };
#include "ui/T49AD80List.hpp"   // +0x24 attached-object list (unit pointers)
class T627094Del { public: virtual ~T627094Del(); };
extern float g_61c598;              // 1.0f

// 0x526980 — destructor body (vtable 0x627094 re-installed by the compiler):
// 0x52AA10 teardown, return carried attributes, delete the sprite, detach
// from owner/map/grid/obstruction lists, the attached objects and the group
// (+0x78, world 0x5EB0F0 -> 0x46BE70), free +0x6c and the +0x5c buffer.
// The destructor symbol carries the address in its class name.
#include "types/gfx/C_cluster_46BE70.h"   // folded: T4AACE0Group, T627094Group
class C_vt627094_526980 {
public:
    virtual void v00(int flags);
    ~C_vt627094_526980();
};

// 0x526FD0 — load from a saved game (versioned by g_6611fc): owner player,
// unit type, sprite record, sub-action index, position/state bytes, the
// dropped pre-10.85 fields, the pushed values, the linked object id, then the
// sprite object and the owner's object lists.
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* p, int n);
class T526FD0Proto {              // local view kept: the world's +0x8C object is non-polymorphic in T627094Proto
public:
#define V526FD0_4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V526FD0_4(0) V526FD0_4(1) V526FD0_4(2) V526FD0_4(3) V526FD0_4(4) V526FD0_4(5)
    V526FD0_4(6) V526FD0_4(7) V526FD0_4(8) V526FD0_4(9) V526FD0_4(10) V526FD0_4(11)
    V526FD0_4(12) V526FD0_4(13) V526FD0_4(14) V526FD0_4(15) V526FD0_4(16)
#undef V526FD0_4
    virtual void v44();
    virtual void V114(RGE_Static_Object* o);                          // +0x114
};

// 0x5276E0 — draw: set the selection/player-colour globals, draw the sprite
// (field_18) or the static graphic (field_10) at the screen offsets.
// Fields of the type-0x19 derived object read by 0x5276E0 (past the static
// object's 0xA4 bytes; kept as a view so the base keeps its real size).
struct T5276E0Ext {
    char pad_00[0xa8];
    T627094Hit* field_a8;         // +0xa8
    char pad_ac[0xc0 - 0xac];
    unsigned int field_c0;        // +0xc0
};

// 0x527AE0 — draw the object's shadow/outline when enabled (0x7407AC) and
// not on game screen 1: game modes 0/1 go to two empty (linker-folded
// 0x409CB0) hooks, 2/3 to 0x527B60.
class S527AE0Hooks {
public:
    void Hook0_409CB0(int area, short x, short y);
    void Hook1_409CB0(int area, short x, short y);
    void Draw_527B60(int area, short x, short y);
};

// 0x527B60 — selection overlay (game modes 2/3): pick the outline colour
// (selected / player / flashing 0x772218 toggles), queue the footprint
// diamond (obstruction shape via 0x49EAE0 when it has one), the selection
// group digit, the hit-point bar, and the debug object/link id digits.
// WIP: full size, structurally complete. Remaining diff (ours vs original):
// (1) scratch round-robin one pick behind from the x/y adds at +0x110 (ours
// x eax / y ecx / -h edx, original ecx / edx / eax) through the first
// ToScreen_482270 calls; writing the toggles with an `unsigned char off` local fixes
// that rotation but then widens `off` through a stack slot (ralog -l: the
// toggles' temp picks are where the count differs); (2) hp bar block: ours
// keeps sx0+23 in a register and computes sy1/sy0 with `dec edx`, the
// original reloads sx1 ([ebp-4]) and uses lea eax,[edx-1] / lea edx,[eax-1],
// and stores hp (ecx) for sy2 where ours constant-folds 0.
// W8-7 (301 -> 261): the hp-bar arms store sx2, sy2, sx3, sy3 in that order
// (the original's store order) and `sy0 = by - 2` lines the block up to the
// same size; left in that block: the original computes sy1 with `lea eax,
// [edx-1]` / sy0 `lea edx,[eax-1]` (ours dec edx / add edx,-2) and reloads sx1
// for sx2 (`sx2 = sx1` reproduces the reload but costs 313 elsewhere).
// W11 (232 -> 134): `int c = color;` in both toggles fixes the rr phase (1)
// from the x/y adds to the end (the toggles then reload color as a dword +
// `and eax,0xff` where the original zero-extends the global byte in edx: the
// only diff left up there; one toggle in that form, an `off` local for
// g_65e3c7, a named byte local, or `c` first: worse). `sy0 = sy1 - 1` puts
// bx/by in the original's slots; left in the hp block: sy1/sy0 as dec edx
// (orig lea eax,[edx-1] / lea edx,[eax-1]), the early `cmp hp,max`, and the
// sx1 reload in the hp==max arm (`sx2 = sx1` reloads it but re-rotates: 147).
// 2026-12-17 (20 -> 9): each toggle reads the global twice (`color = g;
// int c = g;`: the byte is zero-extended from al like the original) and
// stores g_772218 in both arms (if/else), which restores the rr phase for the
// x/y adds. Left: the hp block only (sy1/sy0 via dec edx vs the original's
// lea eax,[edx-1] / lea edx,[eax-1], and the early `cmp hp,max`); `sx2 = sx1`
// now 21, sy0 = by - 2 18, sy1 before sx1 10.
// blk-near 2026-12-18: 2 tries, best blk 9 (baseline), no drop.
// Left: hp block sy1/sy0 use dec edx vs orig lea eax,[edx-1]/lea edx,[eax-1], and early cmp hp,max.
// Tried sy0 = sy1; sy0 -= 1 (9), invert hp==max and swap arms (90).
// close-WIP 2026-12-18: ralog: the `sx0 + 23` CSE temp (prio 52) holds eax into the hp==max arm, so sy1 (prio 28)
// can't take eax (orig sy1 = eax, sy0 = edx, sx2 reloaded from sx1's home). `sx2 = sx1` gives an sx1 web in edi
// instead (21, hp/max colours swap). Store orders of the 4 statements 10-15, sx1 = bx + 11 64, arm reorder 33.
#include "engine-late/V5D_List.hpp"
#include "ui/T51E7F0Entry.hpp"
extern int g_655bc0;
extern unsigned char g_65e3c4;
extern unsigned char g_65e3c8;
extern unsigned char g_65e3c9;
extern V5D_List* g_7407b0;

// 0x5283B0 — stat_obj::draw_frame_3d_square_back: with the game's main view
// panel, draw the two back edges of the unit's +0xB8/+0xBC footprint square
// in white through GDI, clipped to the view's region.
#include "ui/C_vt621F6C.hpp"   // TField20Obj draw area, main view panel
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
#include "crt/win32_imports.hpp"

// 0x5294D0 — draw the selection frame around the frame box at (x, y) and,
// for live objects (state <= 2) whose type has hit points, a 26x5 hp bar
// above it (frame g_65E3C4, background g_65e3c7, fill g_65E3C8).
#include "types/gfx/C_cluster_461130.h"
class T5294D0Box { public: int Box_52AD70(short* x0, short* y0, short* x1, short* y1); };
class T5294D0Sprite {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a();
    virtual short SetFacing(RGE_Sprite* rec, short facing);   // +0x2c
};

// 0x529E50 — move to (x, y, z): clamp to the map, relink into the tile's
// object list when the tile changes, derive the terrain height from the tile
// shape (field_04) and elevation, and refresh the screen offsets.
// 0x529AB0 — vtable +0xC4: spawn the dead-unit object (+0x50 of the type)
// at this position through its graphic factory slot +0x1C.
class T627094Gfx {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual int Make_1C(RGE_Player* o, float x, float y, float z);  // +0x1c
};

// 0x529AF0 — vtable +0x2C: after load, re-run SetLocation and resolve the
// saved +0x20 owner id (stored as id + 1) back to an object, re-attaching
// through vtable +0xE0.
class S529AF0Ids { public: RGE_Static_Object* GetObject_529B40(int id); };

// sub_529B40 (VA 0x529B40) - member: two-hop pointer: field_c -> +0x8c object,
// called with the arg.
class T5EA420 {
public:
    int GetObject_5EA420(int v);
};

// 0x529B60 — word-indexed dword table through a member object.

// 0x529B90 — save: owner/type/target/link ids, the position and state
// fields, the +0x5C id list and the sprite record (0x41A630).
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);
struct Target529B90 { char pad_00[0x72]; short id_72; };
#include "sim/C_vt627094.hpp"   // folded: Link529B90, T52A460Self, T52B9C0Obj
#include "app/C_vt61DDB0.hpp"

// 0x52A680 / 0x52A710 — vtable +0x54 / +0x58: add v to / scale by v either
// the hit points (mode 0, kept whole) or the line of sight (mode 1, placed
// and alive: drop and re-add visibility through vtable +0xF4 / +0xF0).
// 0x52A460 — vtable +0x4C: give the object to owner o (when o has this
// type): deselect, keep the hit-point fraction, move the visibility, the
// owner registrations (+0x114 / +0x110) and the graphic over to o's version
// of the type, then report it through vtable +0x170 (event 0x20B).
#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
static inline int PickGfx_52A460(int cur, RGE_Master_Static_Object* from, RGE_Master_Static_Object* to)
{
    if (cur == ((int)(RGE_Sprite*)from->standing_graphic_18))
        return ((int)(RGE_Sprite*)to->standing_graphic_18);
    if (cur == ((int)(void*)from->dying_graphic_20))
        return ((int)(void*)to->dying_graphic_20);
    if (cur == ((int)(void*)from->undead_graphic_24))
        return ((int)(void*)to->undead_graphic_24);
    return ((int)(RGE_Sprite*)to->standing_graphic_18);
}

// 0x52AA10 — vtable +0x68 (also run by the destructor): for a unit type that
// reveals or is tracked (+0xB1/+0xB2), walk the players whose bit is set in
// the tile's visibility word (0x77227C rows; high half seen, low half
// explored): notify each one's visibility object (+0x164, 0x5DD6E0) and, for
// +0xB2 == 1 on an unexplored bit, its +0x74 handler slot +0x64. +0xB2 == 2
// finally reports to the owner's +0x90 object (0x45DAB0).
// Remaining diff: register roles in the loop. The original keeps hi in ebp
// (copied to eax for the bit test) and lo cached in ebx (spilled to the stack
// around the +0x64 call, whose float pushes reuse ebx); ours keeps hi in ebx
// and lo only in memory, pushing through ebp. Declaring hi before lo is
// needed for the test/jbe guard. Tried: lo first, lo = v; lo &= 0xffff,
// char/uchar bit tests, (lo & 1) == 0.
#include "engine-late/C_objlists.hpp"   // player +0x164
class T627094Handler {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual void V64(RGE_Player* p, float x, float y, float z, RGE_Static_Object* o);  // +0x64
};
struct T627094PlayerSub { char pad_00[0x3cc]; T627094Handler* field_3cc; };
class T627094Notify { public: void Remove_45DAB0(RGE_Static_Object* o); int Add_45DA00(RGE_Static_Object* o, unsigned int* cell); };

// 0x52AD70 — the current frame's box: through the sprite player when there
// is one, else straight from the sprite record (0x526160).
#include "types/ui/C_cluster_499BC0.h"

// 0x52AE50 — vtable +0xE0: board o (unless o's vtable +0xDC refuses and not
// forced): leave any current carrier, take this object off the map and the
// obstruction lists, leave its group (vtable +0x258), then attach to o
// (o's vtable +0xE8) and deselect.
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#include "sim/C_vt627094.hpp"   // folded: T52AE50Self

// 0x52AF50 — vtable +0xE8: attach o to this object's +0x24 list (created on
// first use through vtable +0x234), link it back and move it here.
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

// 0x52B2C0 — vtable +0x7C: sum of scale * the second shorts of n pairs.
struct T52B2C0Pair { short a; short b; };

class T52B9C0Type {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08();
    virtual char CanPlace(RGE_Player* o, float x, float y, int a3, int a4, int a5, int a6,
                          int a7, int a8, int a9, int a10, int a11);       // +0x24
    char pad_04[0x34 - 4];
    float f34;                    // +0x34 half width
    float f38;                    // +0x38 half height
};
struct T52BDA0Pos {
    char pad_00[0x16c];
    float x_16c;                  // +0x16C
    float y_170;                  // +0x170
    void Set(float x, float y) { x_16c = x; y_170 = y; }
};

#include "sim/S52BC00.hpp"

// 0x52BCA0 — vtable +0x168: variadic unit debug log (cdecl, this on the
// stack). When logging is on (0x664560) and the unit's player passes the
// filter (0x64D4D4, -1 = all), append to c:\aoeunit.txt (opened on first use
// with a world-time header).
#ifndef MATCHED_NATIVE
typedef int (__cdecl* Fn627094Vsprintf)(char* buf, char* fmt, void* args);
typedef int (__cdecl* Fn627094Printf3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn627094Printf5)(void* f, const char* fmt, int a, int b, char* c);
extern "C" int __cdecl sub_5FD58E(void* f, const char* fmt, ...);
extern int g_664560;
extern int g_64d4d4;
extern void* g_7408e4;
#endif

// 0x52BDB0 — test the unit's terrain sound at (a, b); the sound handle is
// created on first use and cached in field_70.
class T627094SoundEntry { public: char M_5EC090(int a, int b); char M_5EB8B0(char z, int zone);
    int Find_5EC0F0(int a, int x, int y, int b, int c); int Nearest_5EC270(int a, int b, int c, int d, int e, int f); };
class T627094Sounds {
public:
    T627094SoundEntry* M_5EC5D0(int entry, int n, int* out);
    T627094SoundEntry* M_5EC6E0(int id);
};

// 0x52C240 — screen position of the object for a positional sound: pan in *x
// (from the view-relative tile offset), volume in *y (depth + off-screen
// falloff); 0 when the tile is not visible to the viewing player.
// WIP: everything matches except one block: the original keeps a second copy of
// the "*x = 0; *y = -5000; return 0;" fail block (own epilogue, placed after the
// visibility tests); ours folds the !vis path into the tx<0 copy at the end.
// Tried: goto/|| forms (fail block lands after the 0x80 arm), nested ifs,
// inline helper, if(vis) arms, permute.py (no gain).
extern float g_626f8c;
#include "engine-late/C_visgrid.hpp"
struct Player52C240 { char pad_00[0x88]; VisGrid* vis_88; char pad_8c[0x168 - 0x8c]; float x_168; float y_16c; };
#include "ui/C_vt6213C0.hpp"   // folded: Map52C240
#include "gfx/C_cluster_45DF20.hpp"   // folded: Cfg524F30, Cfg52C240, T5E5CF0Cfg, S45DDB0, C_cluster_45F8A0

#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
#include "crt/crt_callees.hpp"
#include "app/C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "app/C_vt61D704.hpp"
#include "app/C_vt61D6C8.hpp"
#include "app/C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c5a8;

#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

#include "app/S410840.hpp"

// 0x4107F0 / 0x411980 / 0x4119E0 — AI module ctors: base 0x411450 with the
// module's name string and id (0x3ED / 0x3F0 / 0x3F1), then the derived vtable.
#include "app/C_vt61D604.hpp"
#include "matched_mem.h"
// (ctors declared in app/C_vt61D4E8.hpp, C_vt61D6C8.hpp, C_vt61D704.hpp)

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
#include "app/T4060A0.hpp"

// Scalar deleting destructor wrappers.

#include "app/C_vt61D604.hpp"

#include "app/C_vt61D6C8.hpp"

#include "app/C_vt61D704.hpp"

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
#endif

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
#include "ui/C_vt621200.hpp"   // folded: T48D580Type, T48CB20Proto, T48F990Master, T4087D0Types

#include "engine-late/C_vt62D238.hpp"   // folded: T408A00World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T4926B0World

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
class T408370Master;
class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(RGE_Action_Object* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};
class T408370Master {
public:
    char pad_00[4];
    char b_04;                    // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16 class
    char pad_18[0xc4 - 0x18];
    float range_c4;               // +0xC4
    char pad_c8[0xf8 - 0xc8];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
extern double g_621d30;
extern float g_62117c;

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;

extern float g_61c5a4;
extern float g_61e158;

// 0x48CE80 — vtable +0x2F4: derive the facing index from the facing angle
// field_B8 for the graphic's facing count (min 8); 0 without a graphic.
extern float g_620b10;

#define UNIT ((T48CF00Unit*)master_08)
#define OWNER ((T48CF00Owner*)owner_0c)

#undef UNIT
#undef OWNER

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_object_manager_66db74, matched as stdcall sub_49BCA0 in ui/C_cluster_49B030.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.
#ifndef MATCHED_NATIVE
class T48D550Map {
public:
    int Mark_49BCA0(RGE_Action_Object* u, char v);
    int Color_49C070(void* p);                          // 0x48D580
    void Set_49C270(unsigned char a, int* b, int c);    // 0x48D580
    void Set_49C2F0(unsigned char on, float v);         // 0x48D580
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     void** hits, int max, int p9, int p10, int p11);
    char pad_00[8];
    int w_08;                     // +0x08 map width
    int h_0c;                     // +0x0C map height
    char pad_10[0x1c - 0x10];
    unsigned int** rows_1c;       // +0x1C per-tile visibility bits
    char pad_20[0x1b8 - 0x20];
    class T48D8D0Obst* obst_1b8;  // +0x1B8 (0x48D8D0)
};

extern int g_66dfd4;
extern int g_66e3f4;

// 0x48D680 — vtable +0x130: 0x48D580 with a caller-supplied ignore list
// (ids, n), else just the unit's owner.
// Remaining diff: same as 0x48D580 (the original loads the colour index
// before the owner chain); the rest matches.
// W8: not retried (scheduler priority, see 0x48D580). Park with 0x48D580.
extern int g_66dfcc;
#endif

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map

// Point list (TPtList_4A6E60, 0x34 bytes) used as path output.
class T48D8D0Pts {
public:
    T48D8D0Pts(int id);           // 0x4A6E60
    ~T48D8D0Pts();                // 0x4A6ED0
    void Len_4A70C0();            // 0x4A70C0 computes +0x18
    Vector3 GetAt_4A6EE0(int i);
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[0x18 - 0x10];
    float len_18;                 // +0x18
    char pad_1c[0x34 - 0x1c];
};
class T48D8D0Obst {
public:
    void Set_494A80(int a1, int* ids, int n, int c);
    int Find_496480(float x0, float y0, float r, float x1, float y1, int id, float a2, int c,
                    T48D8D0Pts* pts, int z0, int a10, int z1, int z2, int one);
};
#include "ui/C_vt622368.hpp"   // folded: T48D8D0Owner
extern int g_66dfc0;

class T4A83B0Finder {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Action_Object* u, int a6, int a7,
                              int a8, int a9, int a10, void* pts, int a12);
    void CopyIds_4A9A00(void* out);
};
extern T4A83B0Finder g_66FA50;

extern int g_73e28c;
extern int g_73e290;
extern int g_73e294;

#endif

// 0x48E120 — vtable +0x1DC: first tile on the line whose terrain is a4 or a5
// and (a6 == 1) is standable -> out, 1; else 0.
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map

// 0x48E4C0 — vtable +0x1F4: free the 12-byte record array.

// 0x48E4F0 — grow the +0xD8 12-byte record array to n entries: reject n <= 0
// and the already-sufficient case, allocate n*0xC, zero every entry, copy the
// live +0xDC entries, free the old array, then store the new pointer/capacity.

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.

// 0x48EAE0 — vtable +0x304: build the movement path. Create (or reset) the
// path object at +0x108 and take a point list from the world pool. A pending
// computed path at +0x10C (state 2) is copied over (prefixed with the unit's
// position when it is far enough from the first point); otherwise the
// waypoints at +0xD8 are used, ending at (x, y, z) when a8 == -1.
// a6 / a7 == 1 set the list flags 0x6219A8 / 0x6219AC, else clear them.
// Remaining diff: x87 CSE of d.z in both 2D-distance tests (original loads z
// once and reuses it: fld z; ... fld st(1); fmul st(2) / fld st(0); fmulp),
// plus edx/ecx swaps in the second GetAt call and the flag updates. Tried: a
// float dz local, field = g | field forms, volatile flags.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
struct T48EAE0Flags {
    unsigned int v;
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};
class T48EAE0Pts {                // point list (TPtList_4A6E60)
public:
    T48EAE0Pts(int id);           // 0x4A6E60
    ~T48EAE0Pts();                // 0x4A6ED0
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    Vector3* data_14;             // +0x14
    float length_18;              // +0x18
    unsigned int time_1c;         // +0x1C
    T48EAE0Flags flags_20;        // +0x20
    char pad_24[0x2c - 0x24];
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    Vector3 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const Vector3& p);
    int Append_4A6FF0(const Vector3& p);
    void SetIndex_4A7270(int a, int b);
    void ComputeLength_4A70C0();
    int M_4A7140(int a1, int a2);
    int FindIndex_4A7240(int id);
};
extern unsigned int g_6219a8;
extern unsigned int g_6219ac;
#endif
// x87 shape: `double dz` keeps d.z on the stack for the first length, an
// inline Z() accessor called twice gives the second square from the stack,
// and the GetAt index in a named local fixes the scratch-register rotation.
static inline float Z_48EAE0(const Vector3& v) { return v.z; }

#ifndef MATCHED_NATIVE
// 0x48F990 — follow the movement path (+0x108, a chain of C_cluster_4A6990
// segments over world point lists); reached through the slot +0x2A4 jmp at
// 0x48F980. Count down the wait time (+0x28), measure the target (+0x24, a
// class-0x27 target also through its two 0x2E4 sub-objects) or the path end,
// advance the step index past reached or off-map points, pop finished
// segments (+0x08 link kind 1..3), re-plan a blocked leg (state 2: quadtree
// 0x483F00, fine obstruction path 0x4A7720, tile search 0x4A83B0) into a new
// segment chained in front, then steer toward the current point: scan for
// blockers (lower-id units get a 0.5 wait, blockers go to the 0x66DBC0 list),
// turn and pick the speed. 0 = moving, 1 = stopped/failed, 2 = arrived.
// Original quirks kept: the re-plan step after the 2nd quadtree search clears
// the new list and smooths it (the 0x483F00 result list is unused), the
// second bounds test reads collision z (+0x3C), and the failure path computes
// two distances it never uses.
// WIP (7184 vs 7189 bytes, ~1150 diff lines): logic, callees and block layout
// match; the rest is register allocation and the frame layout that follows
// from it. The original keeps `planned` in ebx through the whole state-2
// block (target, np, both quadtree pointers and the second FindPath result
// live in their stack homes); ours spills planned (its main web, prio 76 in
// ralog, loses ebx to the np split piece, quad, res and target pieces), and in
// the first target loop the original gives i ebx and splits target, ours the
// reverse. Frame 0x334 vs 0x344: our legDist vector d shares fwd's slot and
// one dword slot fewer. Small open items: the original rematerialises n-1
// (`lea ecx,[ebx-1]` ... `dec ebx`) at the two last-point distances where we
// CSE it; the l2 > l0 compare loads `fld st0; fld [cse]; fxch` (ours
// `fld [cse]; fld st1`); the original reloads +0x108 before the link-kind test
// and the state for the state-2 test. Tried: function/loop-scope locals,
// declaration orders, switch vs if-chain, a shared loop counter, permute.py
// (12 rounds, no gain), per-function pragmas.
#include "engine-late/T5E5CF0Map.hpp"
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/gfx/C_cluster_46BE70.h"
class T48F990Finder {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r, int target,
                              float* len, int a9, int a10, T48EAE0Pts* path, char a12);
};
extern T48F990Finder g_66fa50;
extern unsigned int g_6219b0;
extern int g_64d4dc;
extern int g_64d4e0;
extern int g_64d4e4;
extern float g_653268;
extern int g_66e3fc;
extern int g_66dfe4[128];
extern int g_66dbc0[256];
extern Vector3 g_66f630;
#define P48 ((C_cluster_4A6990*)path_108)
#define OW48 ((RGE_Game_World*)owner_0c->world_8c)
#define CLS48(o) (((RGE_Master_Static_Object*)(o)->master_08)->cls_16)
static inline RGE_Game_World* W48() { return g_game_6645c4->world_41C; }
#undef P48
#undef OW48
#undef CLS48
#endif

class Td532eb0 {
public:
    void Other_532eb0();
};
#include "sim/C_vt627844.hpp"

// sub_5336C0 (VA 0x5336C0) - TRIBE_Combat_Object slot +0x24 update: class-specific
// resource gain/decay on field_44, the +0x19d sprite overlay toggle, then the
// base update 0x435AD0 and hp regeneration for ids 0x2b4/0x2b6.
// master (prototype) object
class T5336C0Master {
public:
    char pad_00[0x10];
    short field_10;               // +0x10 id
    char pad_12[0x16 - 0x12];
    short field_16;               // +0x16 class
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2a max hp
    char pad_2c[0x1ac - 0x2c];
    int field_1ac;                // +0x1ac
    unsigned char field_1b0;      // +0x1b0
};
class T5336C0World {
public:
    char pad_00[0x18];
    short field_18;               // +0x18
    char pad_1a[0x44 - 0x1a];
    int* field_44;                // +0x44
    char pad_48[0xa8 - 0x48];
    float field_a8;               // +0xa8
};
class T5336C0Attr {
public:
    char pad_00[0x8c];
    float field_8c;               // +0x8c
    char pad_90[0xa8 - 0x90];
    float field_a8;               // +0xa8
    char pad_ac[0x104 - 0xac];
    float field_104;              // +0x104
    char pad_108[0x14c - 0x108];
    float field_14c;              // +0x14c
    char pad_150[0x180 - 0x150];
    float field_180;              // +0x180
};
class T5336C0Player {
public:
    char pad_00[0x8c];
    T5336C0World* field_8c;       // +0x8c
    char pad_90[0xa8 - 0x90];
    T5336C0Attr* field_a8;        // +0xa8
};
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
class T5336C0Check4175B0 { public: int Check_4175B0(); };
class T5336C0Check4060A0 { public: bool Check_4060A0(); };

class TRIBE_Combat_Object;
class T5336C0Vt {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288(); virtual void v28c(); virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c();
    virtual void v2a0(); virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8(); virtual void v2cc();
    virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc(); virtual void v2e0(); virtual void v2e4();
    virtual void v2e8(); virtual void v2ec(); virtual void v2f0(); virtual void v2f4(); virtual void v2f8(); virtual void v2fc();
    virtual void v300(); virtual void v304(); virtual void v308(); virtual void v30c(); virtual void v310(); virtual void v314();
    virtual void v318(); virtual void v31c(); virtual void v320(); virtual void v324(); virtual void v328(); virtual void v32c();
    virtual void V330(float x, float y, float z, TRIBE_Combat_Object* o, int a, int b);  // +0x330
};

class Td55cd10 {
public:
    void Other_55cd10();
};

#include "sim/C_vt627094.hpp"

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

// 0x5274A0 — vtable +0x234: allocate a growable pointer list (8, step 8).
class T5274A0List {               // 0x14 bytes
public:
    T5274A0List(int n, int grow); // 0x49AD80
    void** items_00;
    int count_04;
    int cap_08;
    int grow_0c;
    char flag_10;
};

#undef UNIT
#undef OWNER
#undef P48
#undef OW48
#undef CLS48

// ---- from Source/sim/C_vt627428.cpp
#include "C_vt627428.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt6213C0.hpp"
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt6289FC.hpp"
#include "ui/C_vt620E50.hpp"
#include <math.h>
#include <stdlib.h>

// 0x52C930 — constructor (7 args): base ctor 0x532CD0(a1..a5, 0), field
// defaults +0x1B4..+0x254, vtable 0x627428, optional Init_52D2E0(a1..a5)
// when a7, then a map-cell registration via owner->+0x90 (0x45DA00).
// Local base/derived view (the shared header has no base class); guest-only.
// WIP: only scheduling differs: the original materialises ecx=1 / eax=-1
// before the +0x1E0 stores and stores +0x240 after +0x238; ours stores +0x240
// right after +0x1E6. Hill-climbed all 43 store orders (scratch hc over
// ctor variants): plateau at 24 diff lines. Callees/branches all match.
// Rewritten as a mem-init list (b35: those stores precede the vptr): same plateau.
// (w4_08) C52CD90x/B52CD90x sub-objects fix the +0x240 position (13 -> 9 diff
// lines); left: ecx=1/eax=-1 load two stores early, loop `xor edx` after +0x244.
// (w5_09) +0x1DC/+0x1E6 plain, S52C930v{+0x1E0..+0x1E4}: 4 lines. Left: `or eax,-1`
// two stores late (sched.sh: prio 40.0 vs the sub-object's 40.1, it must win
// the cycle after ecx=1) and the loop `xor edx` (prio tie with +0x23C, lower node
// number wins). Brute-forced every grouping of +0x1DC..+0x1EE into sub-objects
// and B52CD90x orders/splits; f1c8 loop forms: no better.
// (close2) T52C930 sub-object for +0x20C/+0x210 fixes `or eax,-1` (4 -> 2).
// Left: loop `xor edx` (prio 32 tie with the B52CD90x +0x23C store, IL order).
// Tried: f1c8 via pointer/sub-object ctor, +0x1FC group via pointer or a
// sub-object, B52CD90x store orders, {f23c,f240}/{f240,f244}/One(f240) splits.
#ifndef MATCHED_NATIVE
extern char g_vt_627428;
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
struct Map52C930 { int Add_45DA00(void* o, unsigned int* cell); };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/T49AD80List.hpp"
class B52C930 {
public:
    B52C930(int a1, int a2, int a3, int a4, int a5, int a6);
    ~B52C930();
    void* vptr_00;            // +0x00
    char pad_04[4];
    RGE_Master_Action_Object* field_08;     // +0x08
    RGE_Player* field_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float f38;
    float f3c;
    char pad_40[0x1b4 - 0x40];
};
// Inline-ctor sub-objects shared by the three ctors (0x52C930/0x52CB90/0x52CD90):
// they keep the +0x240 = 1 store after +0x238 as in the original.
struct B52CD90x { int f23c, f240, f244; B52CD90x() { f240 = 1; f23c = 0; f244 = 0; } };
// (w5_09) +0x1E6 = 1 as a plain member init (not in the sub-object) fixes the
// ecx=1 position; 0x52C930/0x52CB90 also want +0x1DC plain and only the three
// shorts +0x1E0..+0x1E4 in a sub-object (S52C930v).
#pragma pack(push, 2)
struct C52CD90x { int f1dc; short f1e0, f1e2, f1e4; C52CD90x() { f1dc = 0; f1e0 = 0; f1e2 = 0; f1e4 = 0; } };
#pragma pack(pop)
// +0x20C/+0x210 (id, index) pair reset by an inline member: the stores go
// through the sub-object's base, which chains them behind the other field
// stores in C2's scheduler like the original (the -1 then loads right after
// ecx=1, before the +0x1E0 shorts).
struct T52C930 {
    int id_20c;
    short index_210;
    void Reset() { id_20c = -1; index_210 = -1; }
};
struct S52C930v { short f1e0, f1e2, f1e4; S52C930v() { f1e0 = 0; f1e2 = 0; f1e4 = 0; } };
class U_52C930 : public B52C930 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    int f1dc;
    S52C930v c1e0;
    unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208;
    T52C930 t20c;
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238;
    B52CD90x b23c;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52C930(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void Init_52D2E0(int a1, int a2, int a3, int a4, int a5);
    void M_408770(short v);
};
#endif

#include "globals.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x527A10 — vtable +0x18: game-screen gate. If the game object is in state
// 1 (or the +0x70 mode is 1) forward to 0x528BB0; mode 0 forwards through this
// vtable's +0x20 slot; modes 2/3 forward to 0x528570; else ignore.
class T527A10Base {
public:
    void DrawFrame3D_528BB0(int a1, int a2, int a3);
    void DrawFrameFront_528570(int a1, int a2, int a3);
    void DrawFrameBack_5283B0(int a1, int a2, int a3);
    void DrawFrame3DBack_5287F0(int a1, int a2, int a3);
};
#include "sim/C_vt627094.hpp"   // folded: B52AF50, T537510Call, T537590Call, Vt527A10Slots

struct Res531120 {
    float f[0x148 / 4];
};
#define VO531120(n) virtual void vo_##n();
class Obs531120 {
public:
    void Add_436F10(void* unit);
    void Remove_436FC0(void* unit);
};
class Master627428;
class Owner531120 {
public:
    VO531120(00) VO531120(01) VO531120(02) VO531120(03) VO531120(04) VO531120(05) VO531120(06)
    virtual int Vt_1c(int player);                                  // +0x1C
    VO531120(08) VO531120(09) VO531120(0a) VO531120(0b) VO531120(0c) VO531120(0d) VO531120(0e) VO531120(0f)
    VO531120(10) VO531120(11) VO531120(12) VO531120(13) VO531120(14) VO531120(15) VO531120(16) VO531120(17)
    VO531120(18) VO531120(19) VO531120(1a) VO531120(1b) VO531120(1c) VO531120(1d)
    virtual void Vt_78(short id, float v, int z);                   // +0x78
    VO531120(1f) VO531120(20) VO531120(21) VO531120(22) VO531120(23) VO531120(24) VO531120(25) VO531120(26)
    VO531120(27) VO531120(28)
    virtual void* Vt_A4(int a1, float x, float y, float z, int a5); // +0xA4
    VO531120(2a) VO531120(2b) VO531120(2c) VO531120(2d) VO531120(2e)
    VO531120(2f) VO531120(30) VO531120(31) VO531120(32) VO531120(33) VO531120(34) VO531120(35) VO531120(36)
    VO531120(37) VO531120(38) VO531120(39) VO531120(3a) VO531120(3b) VO531120(3c) VO531120(3d) VO531120(3e)
    VO531120(3f) VO531120(40) VO531120(41) VO531120(42) VO531120(43)
    virtual int Vt_110(void* unit, int a, int b);                   // +0x110
    virtual void Vt_114(void* unit, int a, int b, int c);           // +0x114
    int F_48F970();
    float Sum_5A5AD0(int id);
    void SelectRemove_4AD860(TRIBE_Building_Object* u);
    char pad_04[0x70 - 0x04];
    int f70;                   // +0x70
    class Master627428** types_74; // +0x74 master type table
    char pad_78[0x8c - 0x78];
    class Map531550* map_8c;   // +8C
    char pad_90[0x94 - 0x90];
    class Obs531120* obs_94;   // +94
    char pad_98[0x9c - 0x98];
    int id_9c;             // +9C
    char pad_a0[0xa1 - 0xa0];
    unsigned char fA1;     // +A1 busy flag
    char pad_a2[0xa8 - 0xa2];
    Res531120* res_a8;     // +A8
    char pad_ac[0x1674 - 0xac];
    class S538660* f1674;  // +0x1674 AI site tracker (0x52F8A0)
};

class Act531120 {
public:
    Act531120(void* unit, short id, int a, int b);
    char pad[0x50];
};

class Acts531120 {
public:
    virtual void v00(); virtual void v04();
    virtual class Act627428* Make_08(void* task, TRIBE_Building_Object* t, float x, float y, float z); // +0x08
    virtual void v0c();
    virtual char State_10();
    char pad_04[4];
    int f8;                // +8
    void Prepend_405F00(Act531120* a);
    char M_4060A0();
    void PopFront_405FD0();
    class Act627428* Top_406170();
    void Clear_4058C0();
    void* Task_4061B0();
    int Retarget_406140(TRIBE_Building_Object* t, float x, float y, float z);
};

#define VS531120(n) virtual void vs_##n();
#define V16_531120(p) VS531120(p##0) VS531120(p##1) VS531120(p##2) VS531120(p##3) VS531120(p##4) VS531120(p##5) VS531120(p##6) VS531120(p##7) VS531120(p##8) VS531120(p##9) VS531120(p##a) VS531120(p##b) VS531120(p##c) VS531120(p##d) VS531120(p##e) VS531120(p##f)
// Slot 0xDB (+0x36C) of the 0x627428 vtable.
class T548220;
class Vt531120 {
public:
    V16_531120(0)
    VS531120(10) VS531120(11) VS531120(12) VS531120(13) VS531120(14) VS531120(15) VS531120(16)
    virtual void V_5C(void* type);                                  // +0x5C
    VS531120(18) VS531120(19) VS531120(1a) VS531120(1b) VS531120(1c)
    virtual void V74();                                             // +0x74
    virtual void V78(int a1, int a2, float a3, void* a4, int a5, int a6); // +0x78
    VS531120(1f)
    VS531120(20) VS531120(21) VS531120(22)
    virtual void V8C(float v, char add, char clamp);                // +0x8C
    VS531120(24) VS531120(25) VS531120(26) VS531120(27) VS531120(28) VS531120(29) VS531120(2a) VS531120(2b)
    VS531120(2c) VS531120(2d) VS531120(2e) VS531120(2f)
    V16_531120(3)
    VS531120(40) VS531120(41) VS531120(42)
    virtual float V10C(TRIBE_Building_Object* a1);                             // +0x10C
    VS531120(44) VS531120(45) VS531120(46) VS531120(47) VS531120(48) VS531120(49) VS531120(4a) VS531120(4b)
    VS531120(4c) VS531120(4d) VS531120(4e) VS531120(4f)
    VS531120(50) VS531120(51) VS531120(52) VS531120(53) VS531120(54) VS531120(55) VS531120(56) VS531120(57)
    VS531120(58) VS531120(59) VS531120(5a) VS531120(5b)
    virtual void V170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    VS531120(5d) VS531120(5e) VS531120(5f)
    V16_531120(6)
    V16_531120(7) V16_531120(8) V16_531120(9) V16_531120(a) V16_531120(b)
    VS531120(c0) VS531120(c1)
    virtual void V_308(void* t, float x, float y, float z, int a5, int a6); // +0x308
    VS531120(c3) VS531120(c4) VS531120(c5)
    virtual void V_318(T548220* p);                                 // +0x318
    VS531120(c7)
    virtual TKey545850* V_320(TRIBE_Building_Object* t, float x, float y, float z, int a5); // +0x320
    VS531120(c9) VS531120(ca) VS531120(cb)
    virtual void V330(int a1, int a2, int a3, int a4, TRIBE_Building_Object* a5, int a6); // +0x330
    VS531120(cd) VS531120(ce)
    virtual void V_33C(void* target, int a2, float x, float y, float z, float f); // +0x33C
    VS531120(d0) VS531120(d1) VS531120(d2) VS531120(d3)
    virtual int Vt_350(void* a1, int* out);                        // +0x350
    VS531120(d5) VS531120(d6)
    VS531120(d7) VS531120(d8)
    virtual int Vt_364(TRIBE_Building_Object* from, int x, int y, float x0, float y0, float x1, float y1,
                       void* map, TRIBE_Building_Object* last, float* angle, int* count); // +0x364
    virtual int Vt_368(TRIBE_Building_Object* a1);

    virtual int Vt_36c(short* a, short* b, short* c, int d, int e);
    VS531120(dc)
    virtual void Vt_374();
};

// 0x52F020 — thiscall forwarder to 0x533A60.
#include "sim/C_vt627844.hpp"   // folded: T533A60, T534700Call, T536B20Call, T5370E0Call, T537710

// 0x532CC0 — thiscall forwarder to 0x537710.

// Scalar deleting destructor wrappers.

class Td52cf70 {
public:
    void Other_52cf70();
};

// 0x52CB90 — constructor (6 args): the 0x52C930 body without the +0x24C
// argument (+0x24C = -1) and with Init_52D2E0 gated on a6.
// WIP: same scheduling plateau as 0x52C930: the original materialises
// ecx=1 / eax=-1 before the +0x1E0 stores and stores +0x240 next to +0x238;
// ours loads them at first use and stores +0x240 early. Brute-forced 98
// positions of the 1/-1 stores (+0x1E6/+0x1EE/+0x240/+0x24C): no change.
// Mem-init list form (b35): same plateau, 14 diff lines.
// (w4_08) C52CD90x/B52CD90x sub-objects fix the +0x240 position (11 -> 9 diff
// lines); left: ecx=1/eax=-1 load two stores early, loop `xor ecx` after +0x244.
// (w5_09) same layout as 0x52C930 (4 lines): `or eax,-1` late, loop `xor ecx` late.
// (close2) T52C930 fixes `or eax,-1` (4 -> 2); the loop `xor` is left, as in 0x52C930.
#ifndef MATCHED_NATIVE
class U_52CB90 : public B52C930 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    int f1dc;
    S52C930v c1e0;
    unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208;
    T52C930 t20c;
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238;
    B52CD90x b23c;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52CB90(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_52D2E0(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x52CD90 — stream constructor (fd, a2, load): base 0x532DE0(fd, a2, 0),
// the 0x52CB90 defaults (no +0x24C), Load_52D630(fd, a2) when load, then the
// map-cell registration.
#ifndef MATCHED_NATIVE
class B52CD90 {
public:
    B52CD90(int a1, int a2, int a3);   // 0x532DE0
    ~B52CD90();                        // 0x532EB0
    void* vptr_00;            // +0x00
    char pad_04[4];
    RGE_Master_Action_Object* field_08;     // +0x08
    RGE_Player* field_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float f38;
    float f3c;
    char pad_40[0x1b4 - 0x40];
};
class U_52CD90 : public B52CD90 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    int f1b8, f1bc, f1c0, f1c4;
    int f1c8[4];
    int f1d8;
    C52CD90x c1dc;
    unsigned char f1e6; char p1e7;
    int f1e8;
    unsigned char f1ec, f1ed; short f1ee;
    int f1f0, f1f4, f1f8, f1fc, f200, f204, f208;
    T52C930 t20c;
    int f214; int f218;
    unsigned char f21c, f21d; char p21e[2];
    int f220, f224, f228, f22c, f230, f234, f238;
    B52CD90x b23c;
    unsigned char f248, f249; char p24a[2];
    int f24c; int f250; int f254;
    U_52CD90(int a1, int a2, int a3);
    int Load_52D630(int fd, int a2);
};
#endif

// 0x52CF70 — 0x627428 destructor: unregister from the map cell (0x45DAB0)
// and the owner's observer list, unlink the four +0x1C8 links and the
// +0x1C4 back link, delete the +0x1B8/+0x1BC children, clear the action
// lists (0x531050), delete +0x1E8, free +0x1DC, drop the +0x214 group entry,
// the type-0x165 notice (0x531470), re-place the footprint, then the
// 0x627844 destructor 0x532EB0.
#ifndef MATCHED_NATIVE
class T52CF70Del { public: virtual void Delete(int flags); };
struct T52CF70Group { TRIBE_Building_Object* Find_499E40(int id); void Remove_499DD0(void* u, int a2); };
struct T52CF70World {
    char pad_00[0x29]; char f29; char pad_2a[0x34 - 0x2a]; RGE_Map* map_34;
    char pad_38[0x2a0 - 0x38]; T52CF70Group* group_2a0;
};
struct T52CF70Cells { void Remove_45DAB0(void* u); };
struct T52CF70Obs { void Remove_436FC0(void* u); };
struct T52CF70Own { char pad_00[0x8c]; T52CF70World* world_8c; T52CF70Cells* cells_90; T52CF70Obs* obs_94; };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class B52CF70 {
public:
    virtual void V00();
    ~B52CF70();               // 0x532EB0
    int field_04;             // +0x04
    RGE_Master_Static_Object* field_08;    // +0x08
    T52CF70Own* field_0c;     // +0x0C
    char pad_10[0x1c - 0x10];
    int field_1c;             // +0x1C
    char pad_20[0x38 - 0x20];
    float f38;                // +0x38
    float f3c;                // +0x3C
    char pad_40[0x7c - 0x40];
    char f7c;                 // +0x7C
    char pad_7d[0x1b4 - 0x7d];
};
class U_52CF70 : public B52CF70 {
public:
    unsigned char f1b4, f1b5; char p1b6[2];
    T52CF70Del* f1b8;         // +0x1B8
    T52CF70Del* f1bc;         // +0x1BC
    int f1c0;
    U_52CF70* f1c4;           // +0x1C4
    U_52CF70* f1c8[4];        // +0x1C8
    int f1d8;
    void* f1dc;               // +0x1DC
    char p1e0[0x1e8 - 0x1e0];
    T52CF70Del* f1e8;         // +0x1E8
    char p1ec[0x214 - 0x1ec];
    int f214;                 // +0x214
    char p218[0x249 - 0x218];
    unsigned char f249;       // +0x249
    ~U_52CF70();
    void DrainCarried_531050();
    void M_531470(char a1);
};
#endif

// 0x52D170 — reset on death/conversion: clear the three action lists and the
// carried list, drop the +0x214 group entry, the type-0x165 / blocked
// type-0x32 notice (0x531470), clear +0x224..+0x248, then base 0x407E30.
#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"
class T52D170List { public: void Clear_4058C0(); };
#endif

// 0x52D2E0 — vtable +0x384: init for master m, owner o at (x, y, z). Flags
// class 0x33/0x36 (walls/gates) in +0x251, runs the 0x532FB0 base init, then
// sets up a building: construction progress +0x218 (finished types get their
// full +0x17E build time; others start at 0 with the foundation 0x52F480),
// the +0x1C2 icon byte, the owner's +0xA1 flag in +0x250, the four annex
// units of master +0x1D0 at +0x1D8/+0x1E8 offsets (linked back via +0x1C4),
// three fresh action lists (slot +0x32C), the type-0x114 group entry, the
// +0x224.. defaults, and for AI-visible game modes the 0x532C60 mark on
// types 0x75/0x9B/0x46. Returns 1.
struct Ext52D2E0 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];    // +0x1AC
    int f1b0;                   // +0x1B0
    char p1b4[0x1d8 - 0x1b4];
    int f1d8;                   // +0x1D8
    char p1dc[0x250 - 0x1dc];
    unsigned char f250;         // +0x250
};
struct Annex52D2E0 { char pad_00[0x1c4]; TRIBE_Building_Object* host_1c4; };
class Type52D2E0 {
public:
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5(); virtual void t6();
    virtual Annex52D2E0* Make_1C(Owner531120* o, float x, float y, float z);   // +0x1C
};
struct Master52D2E0 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    char pad_18[0x17e - 0x18];
    short build_17e;            // +0x17E build time
    char pad_180[0x1bc - 0x180];
    int f1bc;                   // +0x1BC
    char b1c0;                  // +0x1C0
    char pad_1c1;
    char b1c2;                  // +0x1C2
    char pad_1c3[0x1d0 - 0x1c3];
    short annex_1d0[4];         // +0x1D0 annex master types
    float ax_1d8[4];            // +0x1D8 annex x offsets
    float ay_1e8[4];            // +0x1E8 annex y offsets
    short f1f8;                 // +0x1F8
};
struct Group52D2E0 { int AddHead_499D90(TRIBE_Building_Object* u); };
struct World52D2E0 {
    char pad_00[0x29];
    char f29;                   // +0x29 game type
    char pad_2a[0x8c - 0x2a];
    char f8c;                   // +0x8C
    char pad_8d[0x2a0 - 0x8d];
    Group52D2E0* group_2a0;     // +0x2A0
    int ClearFootprint_5C9E10(short player, short type, float x, float y, int a5);
};
struct Cells52D2E0 { void Remove_45DAB0(void* u); };
#include "ui/C_vt622368.hpp"   // folded: Own52D2E0, T538150Own, Own5371A0, S537710Owner
class Base52D2E0 { public: int Setup_532FB0(Master52D2E0* m, Owner531120* o, float x, float y, float z); };
class Found52D2E0 { public: void Found_52F480(); };

struct Ext52D630 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];    // +0x1AC
    int f1b0;                   // +0x1B0
    char p1b4;
    char f1b5; char p1b6[2];    // +0x1B5
    char p1b8[0x1d8 - 0x1b8];
    int f1d8;                   // +0x1D8
    char p1dc[0x208 - 0x1dc];
    int f208;                   // +0x208
    char p20c[4];
    short f210; char p212[2];   // +0x210
    char p214[0x220 - 0x214];
    int f220;                   // +0x220
    char p224[0x250 - 0x224];
    unsigned char f250;         // +0x250
};
// v10.64 dropped 3-float block: a zeroing ctor gives the original's immediate stores.
struct Vec52D630 { float v[3]; Vec52D630() { v[0] = 0; v[1] = 0; v[2] = 0; } };
class List52D630 { public: void Load_4057F0(int fd); };

// 0x530A20 — start researching: queue a 0x48 research action (ctor
// 0x54ABE0) as the only entry of the +0x1BC list; 0 when it cannot be built.
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
class T530A20Act {
public:
    T530A20Act(TRIBE_Building_Object* unit, int tech, int a3);
    char pad_00[0x48];
};

// ---- batch 14 (q9) ----
class T545050 {
public:
    T545050(TRIBE_Building_Object* unit);
    char pad[0xc];
};
class Obj406170 {
public:
    char pad_00[4];
    short id_4;                // +4
    int Progress_54AFA0(short* b, short* c, int d, int e);
    int Progress_547130(short* b, short* c, int d, int e);
    void Progress_545000(short* c);
    void Percent_548550(short* c);
    void M_548550_alias(short* c);   // identical callee; case 0x7d keeps its own body
};
class T406170 {
public:
    Obj406170* M_406170();
    void IsBusy_4060F0();
    void Clear_4058C0();
};

// Master (unit type) view of field_08.
struct Cost627428 { short type; short amount; char flag; char pad; };
struct R534FB0 { short kind_0; short value_2; };
class Master627428 {
public:
    char pad_00[4];
    unsigned char kind_4;      // +4
    char pad_05[0x10 - 5];
    short f10;                 // +10
    char pad_12[0x16 - 0x12];
    short class_16;            // +16
    char pad_18[0x2a - 0x18];
    short hp_2a;               // +2A
    int f2c;                   // +0x2C
    unsigned char b_30;        // +0x30
    char pad_31[0x34 - 0x31];
    float f34;                 // +0x34 radius
    float f38;                 // +0x38 radius
    char pad_3c[0x44 - 0x3c];
    float f44;                 // +0x44
    char pad_48[0x64 - 0x48];
    float rx_64;               // +64
    float ry_68;               // +68
    char pad_6c;
    char f6d;                  // +0x6D
    char pad_6e[0xf8 - 0x6e];
    struct TaskList627428* tasks_f8; // +0xF8 task (work) list
    char pad_fc[0x10c - 0xfc];
    char f10c;                 // +0x10C
    char pad_10d[0x120 - 0x10d];
    unsigned char b_120;       // +0x120
    char pad_121;
    short n_122;               // +0x122
    R534FB0* arr_124;          // +0x124
    short field_128;           // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;             // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;           // +0x134
    float field_138;           // +0x138
    char pad_13c[0x140 - 0x13c];
    float f140;                // +0x140 work rate (0x5371A0)
    short f144;                // +0x144
    short field_146;           // +0x146
    char pad_148[0x14c - 0x148];
    float f14c;                // +0x14C
    float f150;                // +0x150
    float f154;                // +0x154
    char pad_158[0x15c - 0x158];
    short w_15c;               // +0x15C
    char pad_15e[0x16c - 0x15e];
    Cost627428 cost[3];        // +16C
    short f17e;                // +17E
    char pad_180[0x184 - 0x180];
    short w_184;               // +0x184
    char pad_186[0x198 - 0x186];
    unsigned char f198;        // +0x198 max count
    char pad_199[0x19c - 0x199];
    float f19c;                // +0x19C
    float f1a0;                // +0x1A0
    float f1a4;                // +0x1A4 launch speed divisor (0x534C10)
    int f1a8;                  // +0x1A8
    char pad_1ac[0x1b0 - 0x1ac];
    unsigned char f1b0;        // +0x1B0 stance/mode
    char pad_1b1[0x1bc - 0x1b1];
    int field_1bc;             // +0x1BC
    char field_1c0;            // +0x1C0
    char pad_1c1[0x200 - 0x1c1];
    unsigned char f200;        // +0x200 allowed target classes
};

#define VS627428(n) virtual void vs_##n();
class Vt627428 {
public:
    VS627428(00) VS627428(01) VS627428(02) VS627428(03) VS627428(04) VS627428(05) VS627428(06) VS627428(07)
    VS627428(08) VS627428(09) VS627428(0a) VS627428(0b) VS627428(0c) VS627428(0d) VS627428(0e) VS627428(0f)
    virtual void Vt_40(int a);                                      // +0x40
    VS627428(11) VS627428(12) VS627428(13) VS627428(14)
    VS627428(15) VS627428(16) VS627428(17) VS627428(18)
    virtual void Vt_64(int a);                                      // +0x64
};
// Deeper vtable views: +0xEC..+0xF4 (garrison / visibility) and +0x37C.
#define VS10_627428(p) VS627428(p##0) VS627428(p##1) VS627428(p##2) VS627428(p##3) VS627428(p##4) \
    VS627428(p##5) VS627428(p##6) VS627428(p##7) VS627428(p##8) VS627428(p##9)
#include "sim/C_vt627428.hpp"   // folded: Vt627428G

extern float g_61c950;
extern float g_61d23c;  // distance threshold
extern float g_623e70;
extern float g_61e690;   // 0x434FB0 distance bias
extern float g_621494;
extern float g_6277c0;
extern float g_6277bc;

// 0x530460 — unload unit u from this holder at (x, y): find a free spot
// (0x532030), play the unload sound, place u there and redraw it. With no
// explicit target (x == -1) a rally point (+0x1FC/+0x200/+0x204) sends u on
// to the rally object +0x20C (garrison into a kind-0x50 building via the
// master handler, else move); an explicit (x, y) moves u there; otherwise its
// AI is reset and its stance re-applied. Returns 0 when no spot was found.
class AI530460 {
public:
    virtual void va_00(); virtual void va_01(); virtual void va_02(); virtual void va_03(); virtual void va_04(); virtual void va_05();
    virtual void va_06(); virtual void va_07(); virtual void va_08(); virtual void va_09(); virtual void va_0a(); virtual void va_0b();
    virtual void va_0c(); virtual void va_0d(); virtual void va_0e(); virtual void va_0f(); virtual void va_10(); virtual void va_11();
    virtual void va_12(); virtual void va_13(); virtual void va_14();
    virtual void Vt_54(int a1);  // +0x54
    char pad_04[0x169 - 4];
    unsigned char stance_169;     // +0x169
    void M_416D20();
    void SetStance_4174A0(unsigned char v);
};
class RGE_Action_Object;
class Handler530460 {
public:
    virtual void v00();
    virtual int Vt_04(RGE_Action_Object* u, class Master530460* m, RGE_Action_Object* t, float x, float y,
                      int a6, int a7, int a8);                     // +0x04
};
class Master530460 {
public:
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0xf8 - 5];
    Handler530460* f8;            // +0xF8
};
#include "engine-late/C_vt62D238.hpp"   // folded: S537710World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, World52E420, World530460, World531470, World531550, World533B00, World533FF0

// 0x5306A0 — if the unit's voice pan/volume resolves and the owner's world
// has a sound player, play sound mode 1 at that pan/volume.
#include "ui/C_cluster_51FB60.hpp"
class T5306A0Outer {
public:
    char pad_00[0x65C];
    RGE_Sound* snd_65C;      // +0x65C
};

// 0x530FA0 — remove the first carried resource entry: notify the owner's
// Vt_78 with id 0x50 and the negated 5A5AD0 value, decrement its amount and
// the carried total, advance the change counter, then drop the entry and
// compact the +0x1DC pair array.
struct P530FA0 { short type; short amount; };

// 0x531050 — drain the carried list: for each {type, amount} entry call the
// owner's 59FA00 `amount` times, notify Vt_78(0x50, -value*amount, 0), then
// clear the stance notify, the acts list, count/total, and bump the change
// counter.
class T531050Owner { public: void AddCost_59FA00(int type); };
class T531050Acts { public: void Clear_4058C0(); };

// 0x530CA0 — drop up to `amt` of carried resource `type`: find its entry in
// the +0x1DC {type, amount} pairs (from the back), call the owner's 59FA00
// once per unit, notify Vt_78(0x50, -value*n, 0), decrement the entry and the
// carried total, bump the change counter and compact the list when the entry
// empties; removing entry 0 also clears the stance notify and the acts list.
class T530CA0Owner { public: void AddCost_59FA00(short type); };

// 0x52F480 / 0x52F510 — swap to / back from the foundation (construction
// site) unit type: 0x52F480 clones the type (slot +0x20), zeroes its +0x3c /
// +0x93 and unregisters from the obstruction map; 0x52F510 deletes the clone,
// restores the owner's type (+0x74[id]) and re-registers the map cell.
// Local vptr-carrying view (the shared header has no vtable); guest-only.
#ifndef MATCHED_NATIVE
extern char g_655c58;
#define VF52F(n) virtual void vf_##n();
#define VF52F16(p) VF52F(p##0) VF52F(p##1) VF52F(p##2) VF52F(p##3) VF52F(p##4) VF52F(p##5) VF52F(p##6) VF52F(p##7) VF52F(p##8) VF52F(p##9) VF52F(p##a) VF52F(p##b) VF52F(p##c) VF52F(p##d) VF52F(p##e) VF52F(p##f)
class Kind52F480 {
public:
    VF52F(00) VF52F(01) VF52F(02) VF52F(03) VF52F(04) VF52F(05) VF52F(06) VF52F(07)
    virtual Kind52F480* Clone_20();                     // +0x20
    char pad_04[0x10 - 4];
    short f10;                                          // +0x10 type id
    char pad_12[0x16 - 0x12];
    short f16;                                          // +0x16 class
    char pad_18[0x3c - 0x18];
    float f3c;                                          // +0x3C
    char pad_40[0x93 - 0x40];
    unsigned char f93;                                  // +0x93
};
class KindDel52F510 { public: virtual ~KindDel52F510(); };
struct Map52F480 { int Add_45DA00(void* o, unsigned int* cell); void Remove_45DAB0(void* o); };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class C_vt627428_52F480 {
public:
    VF52F16(0) VF52F16(1) VF52F16(2) VF52F16(3) VF52F16(4)
    VF52F(50) VF52F(51) VF52F(52) VF52F(53) VF52F(54) VF52F(55) VF52F(56) VF52F(57) VF52F(58) VF52F(59)
    virtual void __cdecl Log_168(void* a);              // +0x168
    char pad_04[0x08 - 4];
    Kind52F480* field_08;         // +0x08
    RGE_Player* field_0c;          // +0x0C
    char pad_10[0x38 - 0x10];
    float field_38;                   // +0x38
    float field_3c;                   // +0x3C
    char pad_40[0x114 - 0x40];
    int field_114;                // +0x114
    char pad_118[0x195 - 0x118];
    char field_195;               // +0x195
    char pad_196[0x1c4 - 0x196];
    int field_1c4;                // +0x1C4
    char pad_1c8[0x218 - 0x1c8];
    float field_218;              // +0x218
    char pad_21c;
    char field_21d;               // +0x21D
    char pad_21e[0x254 - 0x21e];
    int field_254;                // +0x254
    void Found_52F480();
    void Unfound_52F510();
};
// 0x52F030 — wall neighbours: for the 8 tiles around this object (N, S, W, E,
// NW, NE, SW, SE) store an object of the same type (gates 0x75 and wall
// class 0x27 also connect to each other) owned by the same player; returns
// how many were found.
#include "sim/C_vt627094.hpp"

// 0x52F320 — cancel/destroy before completion: refund the cost resources
// (the not-yet-built fraction of an unfinished object, everything for a
// +0x21D object with hp), drop attached state, zero hp, an unfinished
// +0x21D object removes itself (slot +0x70), then notify the owner (+0x160).
// WIP: only block layout: the original places the `frac = 0` path out of line
// (after the +0x21D block, jumping back); ours stores 0 up front. Tried
// if/else, inverted condition, goto into the refund loop; (w4_08) a `zero:`
// label placed after the +0x21D block (VC6 still hoists it behind the
// compute block, 28 lines), `if (0) { zero: ... }`, ternary + inline helper.
class Vt52F320Owner {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS10_627428(d) VS10_627428(e)
    VS10_627428(f) VS10_627428(g) VS10_627428(h) VS627428(i0) VS627428(i1) VS627428(i2)
    VS627428(i3) VS627428(i4) VS627428(i5) VS627428(i6) VS627428(i7)
    virtual void Notify_160(int code, int a2, int a3, float x, float y, int a6, int a7);  // +0x160
};
class Vt52F320Self {
public:
    VS10_627428(a) VS10_627428(b) VS627428(c0) VS627428(c1) VS627428(c2) VS627428(c3)
    VS627428(c4) VS627428(c5) VS627428(c6) VS627428(c7)
    virtual void Remove_70();                                       // +0x70
};

#endif

// 0x52F8A0 — take damage (slot +0x78): forwarded to the +0x1C4 object when
// a6 is set; otherwise the RGE_Combat_Object base applies it (at least 1 hp), and a
// kill credits the attacking player a4 and this owner: kill/loss counters by
// target class and civ, plus the target's resource value. Then the hp is
// mirrored into the four attached objects.
#include "game/C_vt61E328.hpp"
#include "sim/S538660.hpp"
class Vt52F8A0Fwd {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c)
    virtual void Damage_78(int a1, int a2, float a3, Owner531120* a4, RGE_Combat_Object* a5, int a6);  // +0x78
};
#define IS_SET_52F8A0(id) ((id) == 0x2a || (id) == 0x14b || (id) == 0x2aa || (id) == 0x2da || (id) == 0x2ab || (id) == 0x2d9)

// Map view for 0x531550 (tiles are 28 bytes, terrain id at +5).
struct Tile531550 {
    char pad_00[5];
    char terrain_5;            // +5
    char pad_06[0xd - 6];
    unsigned char count_d;     // +0xD objects on the tile
    char pad_0e[0x14 - 0xe];
    TRIBE_Building_Object** objs_14;      // +0x14
    char pad_18[0x1c - 0x18];
};
class Map531550 {
public:
    char pad_00[8];
    int width_8;               // +8
    int height_c;              // +C
    int f10;                   // +0x10
    char pad_14[0x8e8c - 0x14];
    Tile531550** rows;         // +8E8C
    void Paint_481BA0(int a, int b, int x0, int y0, int x1, int y1, char terrain, int c, int d);
    TRIBE_Building_Object* Get_5EA420(int id);
    int HasEntry_5CE6E0(int player, int type, int a3, int a4);
};
extern double g_61deb0;  // 0.001

// 0x534E10 — vtable +0x??; ...
extern float g_627c00;   // 0.99f
class T4354E0 {
public:
    char M_4354E0(TRIBE_Building_Object* a1, int a2, int a3, int a4, int a5, float a6);
};
// The int-typed +0x78 view gives the original's store-to-a6-home + push (a
// float param stores straight into the arg slot). The parenthesised +0x10C
// call adds a no-op node that delays the fmul past the owner/master loads
// (W7-6; without it the fmul is scheduled right after the call).
class V78I534E10 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c)
    virtual void V78(int a1, int a2, int a3, void* a4, int a5, int a6);  // +0x78
};

// 0x534580 — change owner (TRIBE_Combat_Object slot +0x4C): recolour the attached
// sprites, leave the old owner's tables, rejoin the new owner's, refresh the
// master copy fields and announce order 0x20B. Class 1 relays to 0x408960.
#include "types/app/C_cluster_416ED0.h"

// Helpers for 0x534940.
#include "ui/C_vt621200.hpp"   // folded: Unit627428, GarMaster52E420, Item537510Master, S534940Gfx, S537150Master, S537C90Kind, Master537610
struct S534940Obj { char pad_00[0x44]; float f44; };

class T434FB0Obj {
public:
    void TargetObj_487C50(int a2, RGE_Static_Object* target, float d, int counter);
};

// Master type object's +0x1C spawn slot (7 virtuals precede it).
class VtMFB0 {
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6();
    virtual void* V_1C(Owner531120* o, float x, float y, float z);
};

extern float g_61cca0;

// 0x534C10 — launch one projectile: rotate the (fa, fb) offset by the +0xB8
// heading onto (x, y), lift z by dz; scale the master's +0x14C/+0x150/+0x154
// launch offsets by 1/+0x1A4 when it is positive, spawn through the owner's
// +0x74 type entry (+0x1A8 row if valid, else +0x144), hand it the point and
// counter (0x487D10), tag it with our id and report 0x200 unless 0x49/0x22F.
class T534C10Obj {
public:
    void TargetPoint_487D10(int a1, float x, float y, float z, float d, int ctr, RGE_Static_Object* t);
    char pad_00[0x178];
    int f178;
};

// 0x5350A0 — drop this unit on the nearest free tile around its container
// (+0x20) or itself: grow a square ring tile by tile, skip tiles whose
// terrain class (0x481740) is 1 or 2, ask the master's +0x24 placement test
// at each tile centre, and fall back to the start point when the ring covers
// the whole map; then move there (0x52B820, +0xE4, +0x38), re-home to the
// world's first player (+0x4C), announce +0xA8 and reset +0x30 to 1.
#define VP5350A0(n) virtual void vp_##n();
#include "ui/C_vt6213C0.hpp"
class Master5350A0 {
public:
    VP5350A0(0) VP5350A0(1) VP5350A0(2) VP5350A0(3) VP5350A0(4) VP5350A0(5) VP5350A0(6)
    VP5350A0(7) VP5350A0(8)
    virtual char V24(Owner531120* o, float x, float y, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12);   // +0x24
};

// 0x531BC0 — record mode a1; on mode 1 pull the +0x41C object's +0x10 value
// into +0x114.
struct S531BC0Lookup { char pad_00[0x10]; int f10; };

// 0x531BF0 / 0x531D80 — two-ended (gate/wall-pair) open/close logic: the two
// +0x1C8/+0x1CC end objects' positions are cached at +0x224/+0x230 when
// +0x240 is set; 0x531D80 scans the obstruction grid between the ends
// (skipping this and both ends, margin 0.4) for live units and counts those
// the owner treats as allied (vtable +0x1C == 1). Guest-only (g_object_manager_66db74 view).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62B0A8.hpp"   // folded: M531BF0, M5482B0, M548440, T628E24Master, T54C3D0Master
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "ui/C_cluster_49B030.hpp"   // folded: H531D80, THit_488930, T621518Hit, T48F990Hit, T4915B0Hit
extern float g_61d998;
extern int g_7408ec[3];
extern int g_7408fc[];

#endif

// 0x533170 — load (TRIBE_Combat_Object, called by the 0x532DE0 stream ctor): base
// load 0x4349F0, +0x4E = 0x46, then the version-gated +0x170.. state; the
// +0x195 own-master flag reads a private type-70 (0x597A40) or type-80
// (0x5961B0) master against the owner's tables, a set +0x6C flag re-inits
// the AI (slot +0x374) and loads it.
#ifndef MATCHED_NATIVE
extern float g_6611fc;                                         // save version
class T533170Master70 {           // local view kept: real load ctor (0x597A40) for the new-expression EH state
public:
    T533170Master70(int fd, void* t44, void* t3c, int load);
    char body_[0x1b8];
};
class T533170Master80 {           // local view kept: real load ctor (0x5961B0) for the new-expression EH state
public:
    T533170Master80(int fd, void* t44, void* t3c, int load);
    char body_[0x214];
};
class Load6C533170 { public: virtual void v0(); virtual void v1(); virtual void Load(int fd); };
#endif

class SaveV08 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Save(int fd); };
class SaveV6C { public: virtual void v0(); virtual void Save(int fd); };

// 0x5354D0..0x537DE0 — "work on unit `id`" orders (vtable +0x18C.. slots): skip
// when the current action already targets it (a2 = 0), retarget a current
// action of the same kind, else build the action (ctor(this, r, target),
// r from slot +0x320) and queue it through slot +0x318. 0x535980 (kind 0x6A)
// first upgrades the master through slot +0x5C.
// local view kept: the action base (0x409600 family) has no header yet.
class Act627428 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual short Kind_18();                                         // +0x18
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2c(); virtual void v30();
    virtual void Retarget_34(TRIBE_Building_Object* t, float x, float y, float z); // +0x34
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48();
    virtual TRIBE_Building_Object* Target_4C();                                 // +0x4C
    short id_4;                                                      // +0x04
};

// 0x535EE0 — (re)build the unit's AI object at +0x6C: delete the old one,
// then pick the AI class by the master's class (+0x16) and id (+0x10).
#ifndef MATCHED_NATIVE
class RGE_Action_Object;
struct T62A544Unit;
#define AI535EE0(cls, sz, ctor) class cls { public: ctor; char pad_00[sz]; };
AI535EE0(C_vt62A628_588330, 0x1a0, C_vt62A628_588330(int a, int b))
AI535EE0(C_vt62A0C0_584C90, 0x1a0, C_vt62A0C0_584C90(int a, int b))
AI535EE0(C_vt62A1AC_585DE0, 0x1a0, C_vt62A1AC_585DE0(int a, int b))
AI535EE0(C_vt629E10_583FA0, 0x1ac, C_vt629E10_583FA0(RGE_Action_Object* unit, int b))
AI535EE0(C_vt629EF4_584580, 0x1ac, C_vt629EF4_584580(RGE_Action_Object* unit, int b))
AI535EE0(C_vt629FD8_584870, 0x1a4, C_vt629FD8_584870(int a, int b))
AI535EE0(C_vt62A460_587300, 0x1a0, C_vt62A460_587300(int a, int b))
AI535EE0(C_vt62A298_586A00, 0x1a0, C_vt62A298_586A00(int a, int b))
AI535EE0(C_vt62A37C_586FC0, 0x1a0, C_vt62A37C_586FC0(int a, int b))
AI535EE0(C_vt62A70C_5888D0, 0x1a0, C_vt62A70C_5888D0(int a, int b))
AI535EE0(C_vt62A8D8_589520, 0x1a0, C_vt62A8D8_589520(int a, int b))
AI535EE0(C_vt62A544_5876D0, 0x1a0, C_vt62A544_5876D0(T62A544Unit* unit, int b))
AI535EE0(C_vt62A7F0_588CF0, 0x1a0, C_vt62A7F0_588CF0(RGE_Action_Object* a, int b))
class Del535EE0 { public: virtual ~Del535EE0(); };
#endif
// 0x536CE0 / 0x536E80 — start the master's task (kind 0x6A repair / 0x7A
// gather or 0x87 build, from the +0xF8 task list) on unit t: retarget the
// current action when it is that task (0x406140), else build it through the
// action list's slot +8 and queue it (slot +0x318); then tell the unit AI.
// 0x536CE0 first upgrades the master (slot +0x5C) unless it is 0x9C/0xDE.
struct Task627428 { char pad_00[6]; short w6; short w8; };
struct TaskList627428 { char pad_00[4]; Task627428** items_4; short count_8; };

// 0x537330 — vtable +0x260 (can unit type `type` of player p use this?):
// own or mutually allied players (a3 = 1) only; a kind-0x46 type at a class
// 0x14 building, or a kind-0x50 holder (or its +0x1C4 transport) that is
// healthy and has room and whose +0x200 class mask allows the type's class;
// then slot +0xDC must report 1.
// WIP: layout matches; registers only: the original loads +0x1C4 into eax
// then ebp (ours straight into ebp) and keeps the class mask in al with the
// switch value in ecx (ours cl/eax). An `int ok = mask & N` switch fixed both
// registers but not the per-case test/je; char/int mask, if/else u tried.
// W4-09: ralog shows the switch temp (prio 22) coloured before mask (21);
// `int mask` gets al but adds an xor; tried if(!u)/ternary/t-copy u forms, cls/
// types locals, um->f200 per case, permute 6x40: all 72 lines.
class VtDC627428 {
public:
    V16_531120(0) V16_531120(1) V16_531120(2)
    VS531120(30) VS531120(31) VS531120(32) VS531120(33) VS531120(34) VS531120(35) VS531120(36)
    virtual char V_DC();                                            // +0xDC
};

// 0x5362A0 — vtable +0x364: scan the objects on map tile (x, y) for a new
// class-0x22 object whose direction sector (table 0x655C70 by its +0x35
// byte) box overlaps (x0..y1); then count +1/-1 into *count depending on
// whether the angle to `from` lies in that sector's primary/secondary arc.
struct Dir655C70 { float a0, a1, b0, b1; float off[4]; };
extern Dir655C70 g_655c70[];

// 0x536730 — splash damage around (x, y): walk the tiles within the master's
// +0x138 radius (plus a 6-tile margin), skip `skip`, this, units whose
// master +0x93 rank is below our +0x13C and (for a +0x134 of at most 1) our
// owner's allies; deal the +0x10C damage, scaled by distance falloff, through
// each victim's +0x78 slot and kill those left below 1 hp (+0x8C).
struct Master536730 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x34 - 0x12];
    float f34;                    // +0x34
    float f38;                    // +0x38
    char pad_3c[0x93 - 0x3c];
    unsigned char b93;            // +0x93
    char pad_94[0x128 - 0x94];
    short field_128;              // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;                // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;              // +0x134
    float field_138;              // +0x138 splash radius
    unsigned char b13c;           // +0x13C
    char pad_13d[0x144 - 0x13d];
    short f144;                   // +0x144
    short field_146;              // +0x146
};

// 0x5339E0 / 0x533A00 / 0x533A30 — slot +0x198 setters used by the +0x50
// dispatch: on id 0x66 replace / add / multiply the field by v, then forward
// (v, id) to 0x52A5A0 / 0x52A680 / 0x52A710.
class T5339Call {
public:
    void SetHp_52A5A0(int a1, char a2);
    void AddHp_52A680(float a1, char a2);
    void MulHp_52A710(float a1, char a2);
};

// ---- batch 17: further 0x627428 slots ----
extern unsigned char g_740960;
#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units
struct AttachOwner627428 {
    char pad_00[0x9c];
    int id_9c;                    // +0x9C
};
#define V_AT(n) virtual void va_##n();
class AttachUnit627428 {
public:
    V_AT(00) V_AT(01) V_AT(02) V_AT(03) V_AT(04) V_AT(05) V_AT(06) V_AT(07)
    V_AT(08) V_AT(09) V_AT(0a) V_AT(0b) V_AT(0c) V_AT(0d) V_AT(0e) V_AT(0f)
    V_AT(10) V_AT(11) V_AT(12) V_AT(13) V_AT(14) V_AT(15) V_AT(16) V_AT(17)
    V_AT(18) V_AT(19) V_AT(1a) V_AT(1b)
    virtual void V70();                                        // +0x70
    V_AT(1d) V_AT(1e) V_AT(1f) V_AT(20) V_AT(21) V_AT(22) V_AT(23)
    V_AT(24) V_AT(25) V_AT(26) V_AT(27) V_AT(28) V_AT(29) V_AT(2a) V_AT(2b)
    V_AT(2c) V_AT(2d) V_AT(2e) V_AT(2f) V_AT(30) V_AT(31) V_AT(32) V_AT(33)
    V_AT(34) V_AT(35) V_AT(36) V_AT(37) V_AT(38)
    virtual void VE4();                                        // +0xE4
    char pad_04[0x0c - 4];
    AttachOwner627428* f0c;       // +0x0C
    char pad_10[0x20 - 0x10];
    int f20;                      // +0x20
};
class T530460Call { public: void M_530460(AttachUnit627428* p, float a, float b); };
class T41A3F0Call { public: void M_41A3F0(int a1, int a2, int a3); };
class T408200Call { public: void MoveTo_408200(int a1, int a2, int a3, int a4); };
class T48CE80Call { public: void Sync_48CE80(); };
class T52ExploreCall {
public:
    int Explore_52AFE0(void* p, char area, int r, int d);
    void Unexplore_52B110(void* p, char area, int r, int d);
};
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
class T52F850Sprite {
public:
    virtual void v00();
    virtual short GetNext(RGE_Sprite* t);                    // +0x04
    virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18();
    virtual void Set(RGE_Sprite* t, short n);                // +0x1C
};
class T533A80Call { public: void SetType_533A80(void* src); };
#include "types/sim/C_cluster_52F030.h"
class T48E940Call { public: void M_48E940(int a1); };

struct Vt1cItem627428 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int Vt_1c(int a);                                  // +0x1C
};

// 0x52DD40 — vtable +0x64: set the build state st (also applied to the four
// annex units). Entering st >= 2 from 0 adds the type to the owner's count
// (0x4AEB80); leaving 0 un-founds (0x52F510); 0 -> 2 finishes construction:
// full progress, slot +0x380, first-time visibility switch, the +0x18 master
// graphic, the +0x1C2 icon, the +0x1C6 annex master (pathing block and map
// placement), the +0x1C8 terrain notice, the +0x1CC tech, the "building
// complete" sound / 0x69 notice, owner slot +0x164, the per-type attribute
// bumps (0x52 / 0x114 / 0x68) and the resource-cost totals; 2 -> 3 is the
// death path (slot +0x37C, map cell, attribute drops). Then the 0x533B00 base,
// the 0x49A920 count check on death, and slot +0x70 when a finished +0x1C4
// master is set. The pathing-block reads go through field_08 each time: a
// cached master local flips one x87 fadd operand order in the death block.
class Own52DD40 {
public:
    virtual void vo_00(); virtual void vo_01(); virtual void vo_02(); virtual void vo_03(); virtual void vo_04(); virtual void vo_05();
    virtual void vo_06(); virtual void vo_07(); virtual void vo_08(); virtual void vo_09(); virtual void vo_0a(); virtual void vo_0b();
    virtual void vo_0c(); virtual void vo_0d(); virtual void vo_0e(); virtual void vo_0f(); virtual void vo_10(); virtual void vo_11();
    virtual void vo_12(); virtual void vo_13(); virtual void vo_14(); virtual void vo_15(); virtual void vo_16(); virtual void vo_17();
    virtual void vo_18(); virtual void vo_19(); virtual void vo_1a(); virtual void vo_1b(); virtual void vo_1c();
    virtual void Vt_74(int id, int a2);  // +0x74
    virtual void Vt_78(short id, float v, int z);  // +0x78
    virtual void vo_1f(); virtual void vo_20(); virtual void vo_21(); virtual void vo_22(); virtual void vo_23(); virtual void vo_24();
    virtual void vo_25(); virtual void vo_26(); virtual void vo_27(); virtual void vo_28(); virtual void vo_29(); virtual void vo_2a();
    virtual void vo_2b(); virtual void vo_2c(); virtual void vo_2d(); virtual void vo_2e(); virtual void vo_2f(); virtual void vo_30();
    virtual void vo_31(); virtual void vo_32(); virtual void vo_33(); virtual void vo_34(); virtual void vo_35(); virtual void vo_36();
    virtual void vo_37(); virtual void vo_38(); virtual void vo_39(); virtual void vo_3a(); virtual void vo_3b(); virtual void vo_3c();
    virtual void vo_3d(); virtual void vo_3e(); virtual void vo_3f(); virtual void vo_40(); virtual void vo_41(); virtual void vo_42();
    virtual void vo_43(); virtual void vo_44(); virtual void vo_45(); virtual void vo_46(); virtual void vo_47(); virtual void vo_48();
    virtual void vo_49(); virtual void vo_4a(); virtual void vo_4b(); virtual void vo_4c(); virtual void vo_4d(); virtual void vo_4e();
    virtual void vo_4f(); virtual void vo_50(); virtual void vo_51(); virtual void vo_52(); virtual void vo_53(); virtual void vo_54();
    virtual void vo_55(); virtual void vo_56(); virtual void vo_57(); virtual void vo_58();
    virtual void Vt_164(void* u, int a2);  // +0x164
};
struct Cost52DD40 { short type; short amount; char flag; char pad; };
struct Master52DD40 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    int f18;                    // +0x18 graphic
    char pad_1c[0x34 - 0x1c];
    float f34;                  // +0x34 x radius
    float f38;                  // +0x38 y radius
    char pad_3c[0x16c - 0x3c];
    Cost52DD40 cost_16c[3];     // +0x16C
    short build_17e;            // +0x17E
    char pad_180[0x1b8 - 0x180];
    RGE_Sound* sound_1b8;    // +0x1B8 completion sound
    char pad_1bc[0x1c0 - 0x1bc];
    char b1c0;                  // +0x1C0
    char pad_1c1;
    char b1c2;                  // +0x1C2
    char pad_1c3;
    char b1c4;                  // +0x1C4
    char pad_1c5;
    short type_1c6;             // +0x1C6 annex master
    short f1c8;                 // +0x1C8 terrain notice
    char pad_1ca[2];
    short tech_1cc;             // +0x1CC
};
class Spr52DD40 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual void Vt_1C(void* a1, short a2);                         // +0x1C
};
class Type52DD40 {
public:
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5(); virtual void t6();
    virtual void* Make_1C(void* o, float x, float y, float z);       // +0x1C
};
struct Ext52DD40 {
    char pad_00[0x7c];
    char f7c;                   // +0x7C
    char pad_7d[0x21c - 0x7d];
    unsigned char f21c;         // +0x21C
};
struct Res52DD40 { char pad_00[0xa8]; float fa8; char pad_ac[0xd0 - 0xac]; float fd0; char pad_d4[0x218 - 0xd4]; float f218; };
struct Map52DD40 { void Place_47CB80(int x0, int y0, int x1, int y1); };
struct World52DD40 { char pad_00[0x34]; Map52DD40* map_34; char pad_38[0x94 - 0x38]; short f94; };
struct Count52DD40 { int M_49A920(int type, float x, float y, int a4, int a5, int a6); };
#include "types/sim/T59C600Tech.h"   // folded: EJ_List552, T449290Tree, T514980Tech, T514Tech, Tech52DD40
struct Site52DD40 { void AddSite_5397F0(int kind, float v, int a3, int a4); };
struct OwnF52DD40 {
    char pad_00[0x74];
    Type52DD40** types_74;      // +0x74
    Count52DD40* count_78;      // +0x78
    char pad_7c[0x8c - 0x7c];
    World52DD40* world_8c;      // +0x8C
    Cells52D2E0* cells_90;      // +0x90
    char pad_94[0x9c - 0x94];
    int id_9c;                  // +0x9C
    char pad_a0[0xa8 - 0xa0];
    Res52DD40* res_a8;          // +0xA8
    char pad_ac[0x102c - 0xac];
    T59C600Tech* tech_102c;      // +0x102C
    char pad_1030[0x1674 - 0x1030];
    Site52DD40* site_1674;      // +0x1674
};
#define M52DD40 ((Master52DD40*)master_08)
#define O52DD40 ((OwnF52DD40*)owner_0c)
#define VO52DD40 ((Own52DD40*)owner_0c)
#undef M52DD40
#undef O52DD40
#undef VO52DD40

// 0x52E380 — vtable +0x2C override: base 0x407FB0, then (game running) remap
// the +0x1C4/+0x1C8[4] table ids via 0x529B40 and re-register the map cell
// (non-class-0x27); finally clear the +0x1B8/+0x1BC/+0x1E8 action lists.
// 2026-12-17 MATCH: the named `id` (field_1c4 - 1) adds a live range to the
// first remap block, which raises this from 40 to 46 over the table pointer
// (44), so this takes esi as in the original (prio-hit study, usediff).
#include "sim/C_vt627094.hpp"

class Spr52E420 {
public:
    virtual void s0();
    virtual short Frame_04(void* t);                                // +0x04
    virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual void SetFrame_1C(void* t, short f);                     // +0x1C
};
struct Tgt52E420 { char pad_00[0x5e]; short frames_5e; short icons_60; };
struct Master52E420 {
    char pad_00[0x10];
    short f10;                  // +0x10 type id
    char pad_12[0x16 - 0x12];
    short class_16;             // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                // +0x2A
    char pad_2c[0x34 - 0x2c];
    float f34;                  // +0x34 x radius
    float f38;                  // +0x38 y radius
    char pad_3c[0x17e - 0x3c];
    short build_17e;            // +0x17E
    char pad_180[0x204 - 0x180];
    float heal_204;             // +0x204
};
struct OwnA2_52E420 { char pad_00[0x8c]; RGE_Game_World* world_8c; char pad_90[0xa2 - 0x90]; char fA2; };
class List52E420 { public: char pad_00[8]; int f8; void Clear_4058C0(); char Purge_546180(); };
#define M52E420 ((Master52E420*)master_08)
#undef M52E420

// 0x52EAF0 — vtable +0x30: save. Base 0x533570, then the +0x1AC..+0x251
// state; the +0x1C4 and four +0x1C8 object links are written as their ids
// (+0x04, -1 when unset), the three action lists save themselves (0x405880),
// and the carried {type, amount} pairs follow their +0x1E0 count. The +0x224
// block is written twice (the original repeats the same address).
class List52EAF0 { public: void Save_405880(int fd); };
#include "sim/C_vt627428.hpp"
struct Save52EAF0 {
    char pad_00[0x1ac];
    char f1ac; char p1ad[3];
    int f1b0;                   // +0x1B0
    char p1b4;
    char f1b5; char p1b6[2];    // +0x1B5
    List52EAF0* list_1b8;       // +0x1B8
    List52EAF0* list_1bc;       // +0x1BC
    char p1c0[4];
    TRIBE_Building_Object* link_1c4;       // +0x1C4
    TRIBE_Building_Object* link_1c8[4];    // +0x1C8
    int f1d8;                   // +0x1D8
    char p1dc[4];               // +0x1DC pairs (this->id_1DC)
    short n_1e0;                // +0x1E0
    short f1e2;                 // +0x1E2
    short f1e4;                 // +0x1E4
    char f1e6; char p1e7;       // +0x1E6
    List52EAF0* list_1e8;       // +0x1E8
    char p1ec[4];
    int f1f0, f1f4;             // +0x1F0
    char p1f8[4];
    int f1fc, f200, f204, f208, f20c; // +0x1FC
    short f210; char p212[2];   // +0x210
    char p214[4];
    int f218;                   // +0x218
    char p21c;
    char f21d; char p21e[2];    // +0x21D
    int f220;                   // +0x220
    int f224[3];                // +0x224
    char p230[0x23c - 0x230];
    int f23c, f240, f244;       // +0x23C
    char f248;                  // +0x248
    char f249;                  // +0x249
    char p24a[2];
    int f24c;                   // +0x24C
    char f250;                  // +0x250
    char f251;                  // +0x251
};

// 0x52EDA0 — vtable +0x4C: change owner to p. A completed building (+0x48
// == 2) hands its master's stored resources (+0x72 ids, +0x78 amounts, +0x90
// modes >= 4) and its +0x44 pop slot back from the old owner; hidden units
// leave the old owner's view; the three action lists are cleared and the
// carried goods dropped (0x531050); then the 0x534580 base re-homes the unit,
// the new owner gains the storage, its +0x1C6 master type and +0x1CC tech,
// and every garrisoned unit is unloaded (0x530460) and redrawn.
struct Master52EDA0 {
    char pad_00[0x72];
    short res_72[3];           // +0x72 stored resource ids
    float amt_78[3];           // +0x78 stored amounts
    char pad_84[0x90 - 0x84];
    unsigned char mode_90[3];  // +0x90 storage modes
    char pad_93[0x1c6 - 0x93];
    short type_1c6;            // +0x1C6 owner master type to add
    char pad_1c8[0x1cc - 0x1c8];
    short tech_1cc;            // +0x1CC tech to grant
};
class Type52EDA0 {
public:
    VS627428(t0) VS627428(t1) VS627428(t2) VS627428(t3) VS627428(t4) VS627428(t5) VS627428(t6)
    virtual void Vt_1C(Owner531120* o, float x, float y, float z);   // +0x1C
};
#include "types/sim/T59C600Tech.h"
struct Own52EDA0 { char pad_00[0x102c]; T59C600Tech* tech_102c; };
class Clr52EDA0 { public: void Clear_4058C0(); };

// T532C10Proto — object type view: blocked test (slot +0x24), radii +0x34/+0x38.
class T532C10Proto {
public:
    VS627428(a0) VS627428(a1) VS627428(a2) VS627428(a3) VS627428(a4)
    VS627428(a5) VS627428(a6) VS627428(a7) VS627428(a8)
    virtual char Blocked_24(void* owner, float x, float y, int a4, int a5, int a6,
                            int a7, int a8, int a9, int a10, int a11, int a12);  // +0x24
    char pad_04[0x34 - 4];
    float f34;                    // +0x34 radius x (0x532030)
    float f38;                    // +0x38 radius y
};

// 0x532030 — find a free spot for type p next to this object: mark the four
// corners of the ring (this footprint grown by p's) that touch a wall (class
// 0x1B tile objects), then walk the free edges with 0x532B80 in steps of p's
// size, preferring the side facing *ox/*oy (or the +0x200 rally point) on
// the first pass; finally walk the tight ring (+0.5) tile by tile (0x532C10).
// WIP: structure complete, full size minus folds (2784 vs 2893 B). Left: (1) corner setup:
// the original keeps field_38, field_3c and (ry + py) on the x87 stack, (rx + px) in p's dead
// home, and computes y0 and y1 separately; ours CSEs y0 == y1 and uses memory operands
// (same in the +0.5 ring). (2) `rx * 0.25f + rx + x0` (orig fld rx; fmul .25; fadd rx;
// fadd x0): SP5 folds a*0.25+a to a*1.25 for every spelling tried (literal, / 4.0f,
// 0.25f * r, x0 + rx + rx*.25, an extern 0.25 global -> a*(g+1)); only the inline helper
// with a local keeps the three ops, but adds x0 before rx. (3) register roles: orig p=edi,
// ebx = 0 then ox, ebp = 1 then oy; ours p=ebp, edi = 0.
#include "engine-late/C_vt62D238.hpp"

// 0x533A60 — refresh the field_08 type pointer (0x537C90) then forward to the
// same object's 0x434BF0 with a1.
#include "game/C_vt61E328.hpp"

// 0x536B20 / 0x536BE0 — repair by amount (base 0x52B3A0) for building /
// ship classes only when the owner (0x536B20) or the payer (0x536BE0) can
// pay for the hit points actually restored (half the cost per full hp);
// 2 = cannot afford. 0x536B20 scales the amount by hp / build time.
struct M536B20 {
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                  // +0x2A
    char pad_2c[0x17e - 0x2c];
    short time_17e;               // +0x17E
};
class Own536B20 { public: char CanMake_59F980(short id, float n, int a3); };

// 0x536CA0 — can the owner afford repairing the missing hit points (half
// the type's cost scaled by the damaged fraction; owner 0x59F7F0)?
class Own536CA0 { public: char CanAfford_59F7F0(short id, int a2, float n, int a4, int a5, int a6); };

// 0x5371A0 — gather rate: the carried-resource amounts (kind 3; any kind for
// class 4) of the +0x1A8 master (own master for class 4 / no link: kinds 4
// and 3) divided by the +0x140 rate; class 4 without a link is 2.5.
extern float g_627c0c;  // 2.5f

// 0x537770 — ask the +0x130 action list for code 0x85.
class T537770Call { public: bool HasActionType_4060B0(int a); };

// 0x537880 — vtable +0x308 override: gate on master class/active action, then
// either publish a 0x48 0x548220 node (class 0x36) or a 0x4C 0x54C060 node
// (class 0x33) through slot +0x318, or raise the 0x1FE order; afterwards the
// stance/owner gates and the final six-argument relay to base 0x408370.
class T548220 {
public:
    T548220(TRIBE_Building_Object* owner, int a2);
    ~T548220();
    char pad_00[0x48];
};

// 0x537C90 — refresh field_08 from the owner's +0x74 type table indexed by the
// current type's +0x10 short, clear +0x195, and notify the old type vtable
// slot 0 with 1 when it was non-null.
class S537C90Vt {
public:
    virtual void Vt_00(int a);
};

// 0x5377F0 — kind-3 units guard a target: queue a 0x40 guard action (ctor
// 0x540790) as the only entry of the +0x130 list.
class T5377F0Act {
public:
    T5377F0Act(TRIBE_Building_Object* unit, void* target);
    char pad_00[0x40];
};
struct M5377F0 { char pad_00[0x1b0]; unsigned char kind_1b0; };

// 0x537CD0 — clear the acts list, allocate a 0x44 act (0x54C740) with
// (this, a1), and register it through the acts list's 0x405F00.
class T537CD0Acts {
public:
    void Clear_4058C0();
    void Prepend_405F00(int a1);
};
class T54C740 {
public:
    T54C740(TRIBE_Building_Object* unit, int a2);
    char pad_00[0x44];
};

// 0x538150 / 0x538200 — alert: remember the current target (slot +0xD8,
// else the AI's 0x419F60 object) or the unit's own position at +0x188..
// +0x190 under priority +0x184; resume: go back to it (slot +0x308).
class T538150Obj { public: char pad_00[4]; int id_04; char pad_08[0x38 - 8]; float field_38, field_3c; };
class T538150AI { public: int M_419F60(); };

// 0x537150 — class-0x28 stance: pick 2/1/0 from the +0x44 float vs the two
// 0x627C04/08 thresholds, then store at +0x35 when below the +0x10 target's
// +0x60 count and changed.
extern float g_627c08;
extern float g_627c04;
struct S537150Target {
    char pad_00[0x60];
    short count_60;               // +0x60
};

// 0x537710 — retarget the +0x10 target: when changed and +0x19D is set, pick
// the owner's +0x8C/+0x44 entry indexed by the master's +0x1AC, notify the
// +0x18 object (0x41A820), clear +0x19D, then refresh +0x35 around 0x48CAE0.
struct S537710Master {
    char pad_00[0x1ac];
    int f1ac;                     // +0x1AC
};
class T41A820Call { public: void Remove_41A820(void* p); };
class T48CAE0Call { public: void SetGraphic_48CAE0(int a1); };

// 0x52DBA0 — travel-time probe: convert master speed*amount/f17e into a
// distance, clamp around +0x30, ask the owner's 0x59F980 pick, then 0x536B20.
class T59F980Owner {
public:
    char M_59F980(short idx, float value, int zero);
};

// 0x52DA70 — withdraw the three attribute contributions (negated values)
// from the owner, plus attribute 4 (+0x44) when +0x4C is 4, then slot +0x88(-1, 0).
class Vt52DA70 {
public:
    VS10_627428(a) VS10_627428(b) VS10_627428(c) VS627428(d0) VS627428(d1)
    VS627428(d2) VS627428(d3)
    virtual void Set_88(int a, float b);                              // +0x88
};

// 0x532EB0 — 0x627844 destructor: vtable store, refresh type pointer
// (0x537C90), credit -1.0 (0x532F10), then base destructor 0x434860.
// Ownership fact: 0x532DC0 is the scalar deleting destructor that calls it.
#include "game/C_vt61E328.hpp"
#ifdef MATCHED_NATIVE
class U_532EB0 {
public:
    char pad_00[0x1AC];
    void M_537C90();
    ~U_532EB0();
};
#else
class B532EB0 {
public:
    virtual void v00();
    ~B532EB0();
};
extern void sub_ThrowDummy();
class U_532EB0 : public B532EB0 {
public:
    char pad_04[0x1AC - 4];
    void M_537C90();
    ~U_532EB0();
};
#endif

// ---- batch 18 (u1): 0x627428 / 0x627844 bodies ----
struct Pair627428 { short type; short amount; };
class Own530AD0 {
public:
    char M_59F980(short idx, float value, int one);
};

// 0x531380 — what the unit is carrying: a gather action's resource, else
// the first carried pair.
class Obj531380 {
public:
    char pad_00[4];
    short id_4;                // +4
    int Progress_547130(short* b, short* c, int d, int e);
};

// 0x531470 — change the terrain under the building now, or defer it to
// +0x248 while the tile is hidden from the viewing player.
// WIP: same size, only block order: the original places the shared
// M_531550 call (reached by the early tests) before the +0x248 store; VC6
// always emits the store first here. Tried: goto into the else-if block,
// goto defer/change labels, if/else chains, early returns, fused conditions.
// (w4_08) A plain if/else tree with three M_531550 calls and two stores gives
// the right [call1][call2][store] order, but the first-test call stays a third
// copy at the end: jumps.sh shows it never cross-jumps with call2 (their IL
// tails differ in push/mov-ecx order), and the two stores do merge.
#include "engine-late/C_visgrid.hpp"
#include "ui/C_vt622368.hpp"   // folded: T530770Player, Player531470

// 0x531960 — call 0x52F320 on every kind-0x50 object with +0x21D set whose
// footprint overlaps ours (tiles scanned with a 5-tile margin).
struct Tile531960 {
    char pad_00[0xd];
    unsigned char count_d;     // +0x0D
    char pad_0e[0x14 - 0xe];
    TRIBE_Building_Object** objs_14;      // +0x14
    char pad_18[0x1c - 0x18];
};

// 0x532CD0 — 0x627844 constructor: base 0x434740(a1..a5, 0), defaults for
// +0x17C..+0x1A0 (mem-init list: stored before the vptr), the +0x170 triple
// cleared in the body (intrinsic memset: `lea ecx` + fresh `xor eax,eax`
// after the vptr store), then Init 0x532FB0(a1..a5) when a6.
#ifndef MATCHED_NATIVE
class B532CD0 {
public:
    B532CD0(int a1, int a2, int a3, int a4, int a5, int a6);
    ~B532CD0();
    virtual void V00();
    char pad_04[0x170 - 4];
};
class U_532CD0 : public B532CD0 {
public:
    Vector3 f170;            // +0x170
    short f17c; char p17e[2];  // +0x17C
    int f180;                  // +0x180
    unsigned char f184; char p185[3];
    int f188;                  // +0x188
    float f18c, f190;          // +0x18C
    unsigned char f194, f195; char p196[2];
    int f198;                  // +0x198
    unsigned char f19c, f19d; char p19e[2];
    int f1a0;                  // +0x1A0
    U_532CD0(int a1, int a2, int a3, int a4, int a5, int a6);
    int Init_532FB0(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x532DE0 — 0x627844 stream constructor (fd, a2, load): base 0x4347F0(fd,
// a2, 0), the 0x532CD0 defaults, then Load_533170(fd, a2) when load.
#ifndef MATCHED_NATIVE
class B532DE0 {
public:
    B532DE0(int a1, int a2, int a3);   // 0x4347F0
    ~B532DE0();                        // 0x434860
    virtual void V00();
    char pad_04[0x170 - 4];
};
class U_532DE0 : public B532DE0 {
public:
    Vector3 f170;            // +0x170
    short f17c; char p17e[2];  // +0x17C
    int f180;                  // +0x180
    unsigned char f184; char p185[3];
    int f188;                  // +0x188
    float f18c, f190;          // +0x18C
    unsigned char f194, f195; char p196[2];
    int f198;                  // +0x198
    unsigned char f19c, f19d; char p19e[2];
    int f1a0;                  // +0x1A0
    U_532DE0(int a1, int a2, int a3);
    int Load_533170(int fd, int a2);
};
#endif

// 0x532F10 — credit `f` to the owner's resource +0x94 or +0xA0 by the
// object's class (+0x16 of its master).
struct Res532F10 { char pad_00[0x94]; float f94; char pad_98[0xa0 - 0x98]; float fa0; };

// 0x533A80 / 0x537510 / 0x537590 — buildings with a looping work sound
// (type +0x1B4) and attached workers (+0x24 list): a type change swaps the
// running sound and drops the class-0x2F AI hook (then base 0x435DF0);
// attaching / detaching a kind-0x46 worker adds / removes its share of the
// work rate (+0x198) and starts / stops the sound with the first / last one.
class M533A80 {
public:
    char pad_00[0x16];
    short class_16;               // +0x16
    char pad_18[0x194 - 0x18];
    int rate_194;                 // +0x194
    char pad_198[0x1b4 - 0x198];
    int sound_1b4;                // +0x1B4
};
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
#include "ui/T49AD80List.hpp"   // folded: List533A80
#include "app/C_vt61D890.hpp"   // unit AI (stance 0x4174A0)
class B435DF0 { public: void SetType_435DF0(M533A80* t); };

// 0x533B00 — state change (TRIBE_Combat_Object slot +0x64): a dying unit of id 0x80
// with a positive +0x44 morphs into type 0xCC; in game types without +0x29 a
// class-1 unit is relocated (0x5350A0) instead; on death stop the +0x1B4 and
// +0x9C sounds, zero hp, spawn the class-0x2B wonder-like death effect on
// player 0, and on state 3 refund the +0x16C costs into resources 0x62 and
// 0xA4/0xA5; then the base 0x52AC50.
struct Cost533B00 { short type; short amount; unsigned char flag; char pad; };
#include "ui/S4781E0Entry.hpp"   // folded: Snd533B00
struct M533B00 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x9b - 0x18];
    unsigned char nsnd_9b;        // +0x9B
    S4781E0Entry* snd_9c;            // +0x9C
    char pad_a0[0x16c - 0xa0];
    Cost533B00 cost[3];           // +0x16C
    char pad_17e[0x1b4 - 0x17e];
    int sound_1b4;                // +0x1B4
};

// 0x533FF0 — take damage (TRIBE_Combat_Object slot +0x78): a facing (0x48CBC0
// within +-1.2) defender of stance 1 takes a third less and plays its +0x1AC
// block sound; stance 2 units with a ready AI hit a weak attacker back
// first; then the base 0x4355E0. A kill credits the attacker a4 and this
// owner: kill/loss counters per civ slot and the resource value.
#ifndef MATCHED_NATIVE
struct M533FF0 {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short f10;                    // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x128 - 0x18];
    short field_128;              // +0x128
    char pad_12a[0x12c - 0x12a];
    int field_12c;                // +0x12C
    char pad_130[0x134 - 0x130];
    float field_134;              // +0x134
    char pad_138[0x16c - 0x138];
    Cost533B00 cost[3];           // +0x16C
    char pad_17e[0x1ac - 0x17e];
    int snd_1ac;                  // +0x1AC block sound
    unsigned char f1b0;           // +0x1B0 stance
};
class Spr533FF0 {
public:
    char Has_41AC30(void* snd);
    void Play_41A760(void* snd, int a2, int a3, int a4, short a5);
    void M_41AC00(void* snd, int a2);
};
class AI533FF0 { public: int M_4175B0(); };
#endif

// 0x5370E0 — vtable +0x9C (0x627844): base 0x408050, then leave the
// building we are garrisoned in when its owner is a1.
#include "ui/C_pnl_inp.hpp"

// 0x537C50 — swap in a private copy of the master (+0x195; 0x537C90 undoes it).
class MasterCopy537C50 {
public:
    virtual void Delete(int flags);
    virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c();
    virtual MasterCopy537C50* Copy();                          // +0x20
    char pad_04[0x10 - 4];
    short f10;                 // +0x10
};

// 0x530770 — leave the master's corpse object (+0x20C type of the gaia
// player, created at the unit's position into g_object_74098c) holding 30% (+0.5)
// of each cost resource; with nothing to hold it is removed again (slot
// +0x70). Then the 0x538140 base step.
// WIP: the original keeps the world in eax and reloads world->list[0] for the
// Make_1c owner argument (ours caches the gaia player), and its cost loop
// uses a 0-based i*6 induction with +0x16C/+0x16E displacements and r in bx
// (ours CSEs field_08 + i). Tried: Master cost[i], short[9] view, inline getter;
// (w4_08) *(int*)/`*list` arg, direct types_74 lookup, re-reading g_game_6645c4,
// (i + 0x16C) grouping, Cost627428 cast. Fixed: Done_360 was declared at +0x364.
class T530770Type {
public:
    VS627428(a0) VS627428(a1) VS627428(a2) VS627428(a3) VS627428(a4) VS627428(a5) VS627428(a6)
    virtual RGE_Action_Object* Make_1c(void* owner, float x, float y, float z);  // +0x1C
};
struct T530770Game { char pad_00[0x41c]; RGE_Game_World* world_41c; };
extern RGE_Action_Object* g_object_74098c;
class T538140Call { public: void M_538140(); };

// 0x5308A0 — vtable +0x38: when footprint-active (+0x1C) and not cleared
// (+0x1C4), clear the map cells in the master's radius footprint; run the
// three-argument 0x436D50 move and, when the footprint guard still holds,
// stamp and intern the same footprint around the unit tile, store the extent
// and the 0x160/0x161 nearest-tile bytes, then return the move result.
// Master and map are re-read inside each guard (no hoist). The radius byte is
// `* 0.5f + g_flt_0_5_61C588`: the same constant twice lets VC6 fold x*c + c into
// (x + 1)*c (fadd before fmul), the literal/global pair keeps fmul, fadd.
class T436D50Call { public: float M_436D50(float a1, float a2, float a3); };

// 0x5382B0 — vtable +0x180 (use unit `id`): for kinds 0x36/0x33 with no
// active 0x7C/0x7D action, kind 0x36 moves to the unit through slot +0x308;
// otherwise (owner flag 0x48F970 set) slot +0x350 picks a 0x548220 node
// (kind 0x36) or a 0x54C060 node (kind 0x33) for slot +0x318. Else base 0x435EB0.
#include "game/C_vt61E328.hpp"

// 0x538470 — vtable +0x184: same kind 0x36/0x33 gate as 0x538560, then relays
// (a1, a2) to base 0x436220.
class T436220Call { public: int M_436220(int a1, int a2); };

// 0x538560 — vtable +0x17C: for unit kinds 0x36/0x33 an active action whose
// object kind is 0x7C/0x7D cancels; kind 0x36 creates the 0x48-byte 0x628E24
// node (ctor 0x548220(this,-1)) through operator new and hands it to slot
// +0x318; other kinds relay the six move args to 0x436370.
#include "game/C_vt61E328.hpp"

#undef VO531120
#undef VS531120
#undef V16_531120
#undef VS627428
#undef VS10_627428
#undef VF52F
#undef VF52F16
#undef IS_SET_52F8A0
#undef VP5350A0
#undef AI535EE0
#undef V_AT
#undef M52DD40
#undef O52DD40
#undef VO52DD40
#undef M52E420

// ---- from Source/sim/C_cluster_48F830.cpp
#include "C_cluster_48F830.hpp"

// ---- from Source/app/C_vt61DA40.cpp
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61DA40.hpp"

extern float g_61dd2c;

#ifndef MATCHED_NATIVE
// 0x41A160 — load constructor: base 0x526920(fd, a2, 0), then this class's
// vtable (0x61DA40); a3 != 0 also runs the 0x41A280 load.
#include "app/T_41A160.hpp"
#endif

// 0x41A210 — slot +0x2E8 init: base init 0x526E10, object kind 0x14, then
// create the sprite (slot +0x238) and reset the graphic (slot +0x40) when
// there is none yet. View with the two dispatched slots.
#define V41A210_S8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7();
#include "app/C_vt61DA40.hpp"   // folded: C_vt61DA40_InitUnit
#include "sim/C_vt627094.hpp"   // folded: C_vt61DA40_Init
#undef V41A210_S8

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
#include "app/C_cluster_41A150.hpp"
#endif

MATCH_FUNC(0x526890)
C_vt627094_526890* C_vt627094_526890::Init_526890(RGE_Master_Static_Object* u, RGE_Player* o, float x, float y, float z, int init)
{
    RGE_Static_Object* t = (RGE_Static_Object*)this;
    t->sound_id_70 = -1;
    t->sprite_10 = 0;
    t->group_id_78 = -1;
    t->old_sprite_14 = 0;
    t->outline_shape_50 = 0;
    t->node2_54 = 0;
    t->id_list_5c = 0;
    t->id_list_count_60 = 0;
    t->id_list_cap_64 = 0;
    t->ai_6c = 0;
    t->field_74 = 0;
    t->field_75 = 0;
    t->field_76 = 0;
    t->field_7c = 0;
    vptr = &g_vt_627094;
    t->owner_node_58 = 0;
    if (init)
        t->Init_526E10(u, o, x, y, z);
    return this;
}

MATCH_FUNC(0x526900)
RGE_Static_Object* RGE_Static_Object::D_526900(int flags)
{
    ((Td526980*)this)->Other_526980();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x526920)
C_vt627094_526920* C_vt627094_526920::Init_526920(int fd, RGE_Player* o, int load)
{
#ifndef MATCHED_NATIVE
    RGE_Static_Object* t = (RGE_Static_Object*)this;
    t->sound_id_70 = -1;
    t->sprite_10 = 0;
    t->group_id_78 = -1;
    t->old_sprite_14 = 0;
    t->outline_shape_50 = 0;
    t->node2_54 = 0;
    t->id_list_5c = 0;
    t->id_list_count_60 = 0;
    t->id_list_cap_64 = 0;
    t->ai_6c = 0;
    t->field_74 = 0;
    t->field_75 = 0;
    t->field_76 = 0;
    t->field_7c = 0;
    vptr = &g_vt_627094;
    t->owner_node_58 = 0;
    if (load)
        t->Load_526FD0(fd, o);
#endif
    return this;
}

MATCH_FUNC(0x526980)
C_vt627094_526980::~C_vt627094_526980()
{
    RGE_Static_Object* t = (RGE_Static_Object*)this;
    t->NotifyVis_52AA10();
    if (t->owner_0c) {
        if (t->object_state_48 < 3)
            t->TakeMode2Attrs_527680();
        if (t->object_state_48 < 7)
            ((T627094Cells*)t->owner_0c->score_84)->Notify_5D0760(t);
    }
    if (t->sprite_list_18) {
        delete (T627094Del*)t->sprite_list_18;
        t->sprite_list_18 = 0;
    }
    if (t->owner_0c) {
        if (t->selected_36 & 1)
            t->owner_0c->SelectRemove_4AD860((S622368Item*)t);
        t->owner_0c->Removed_4AE880(t, t->sleep_flag_49, t->dopple_flag_4a, t->owner_node_58);
        t->owner_0c = 0;
    }
    if (t->tile_1c && !t->tile_1c->field_0f) {
        ((T627094Grid*)g_game_6645c4->world_41C->map_34)->Remove_482760(t->tile_1c, t);
        t->tile_1c = 0;
    }
    if (t->master_08 && t->master_08->height_3c > g_61c584 && !t->field_7c)
        g_object_manager_66db74->Remove_49BBB0(t);
    if (t->node2_54)
        g_object_manager_66db74->UnlinkAll_49C1D0(t);
    if (t->inside_obj_20) {
        t->inside_obj_20->objects_24->Remove_49AE60((int)t);
        t->inside_obj_20 = 0;
    }
    if (t->objects_24) {
        for (int i = t->objects_24->count_4 - 1; i >= 0; i--)
            ((RGE_Static_Object*)t->objects_24->data_0[i])->M_52AF30();
        { T49AD80List* l = t->objects_24; if (l) { l->Free_49ADC0(); operator delete(l); } }
        t->objects_24 = 0;
    }
    if (t->group_id_78 != -1) {
        RGE_Game_World* w = g_game_6645c4->world_41C;
        C_cluster_46BE70* g = ((C_cluster_46BE70*)w->FindEffect_5EB0F0(t->group_id_78));
        if (g)
            g->Remove_46BE70(t->id_04);
    }
    if (t->ai_6c) {
        delete t->ai_6c;
        t->ai_6c = 0;
    }
    if (t->id_list_5c) {
        free_5F90B0(t->id_list_5c);
        t->id_list_5c = 0;
    }
    t->id_list_count_60 = 0;
    t->id_list_cap_64 = 0;
}

// 0x526B00 — re-init on an existing object id (vtable slot): bind unit/owner,
// reset the draw state, place at (x, y, z) and re-attach to the owner.
MATCH_FUNC(0x526B00)
void RGE_Static_Object::Reinit_526B00(RGE_Master_Static_Object* u, RGE_Player* o, float x, float y, float z)
{
    old_sprite_14 = 0;
    ai_6c = 0;
    field_76 = 0;
    sprite_10 = 0;
    owner_0c = o;
    master_08 = u;
    tile_1c = 0;
    inside_obj_20 = 0;
    hp_30 = u->hit_points_2a;
    sleep_flag_49 = hp_30 > 0.0f;
    dopple_flag_4a = u->type_04 == 0x19;
    facet_35 = 0;
    world_x_38 = -999.0f;
    world_y_3c = -999.0f;
    world_z_40 = 0;
    screen_x_offset_28 = 0;
    screen_y_offset_2a = 0;
    shadow_x_offset_2c = 0;
    shadow_y_offset_2e = 0;
    selected_36 = 0;
    sel_group_37 = 0;
    worker_num_4f = 0;
    object_state_48 = 2;
    curr_damage_percent_34 = 0;
    goto_sleep_flag_4b = 0;
    owner_node_58 = 0;
    outline_shape_50 = 0;
    node2_54 = 0;
    group_id_78 = -1;
    field_7c = 0;
    InitCarried_527560();
    GiveAttrs_5275B0();
    world_x_38 = x;
    world_y_3c = y;
    world_z_40 = z;
    SetGraphic_52A380(((int)(RGE_Sprite*)master_08->standing_graphic_18));
    old_sprite_14 = 0;
    if (sprite_10 && (sprite_10->field_70 & 4) && sprite_10->count_60 > 0) {
        facet_35 = rand_5FCA45() * sprite_10->count_60 / 32767;
        if (facet_35 >= sprite_10->count_60)
            facet_35 = sprite_10->count_60 - 1;
    }
    SetLocation_48CF00(x, y, z);
    owner_node_58 = owner_0c->Added_4AE810(this, sleep_flag_49, dopple_flag_4a);
    Set_52C120();
    if (!g_664544 && master_08->train_sound_44 && owner_0c->player_id == owner_0c->world_8c->curr_player_94)
        ((T51FF10*)(void*)master_08->train_sound_44)->Play_51FF10(1, 0, 0, -1, -1);
}

// (0x526CA0 — see the comment above the helper classes.)
MATCH_FUNC(0x526CA0)
void RGE_Static_Object::Destroy_526CA0()
{
    if (master_08->recyclable_b0 && owner_0c->world_8c->PushList_5EA770(master_08->type_04, (int)this)) {
        if (object_state_48 < 3)
            TakeMode2Attrs_527680();
        if (object_state_48 < 7)
            ((T627094Cells*)owner_0c->score_84)->Notify_5D0760(this);
        if (sprite_list_18)
            sprite_list_18->Clear_41A690();
        if (owner_0c) {
            if (selected_36 & 1)
                owner_0c->SelectRemove_4AD860((S622368Item*)this);
            owner_0c->Removed_4AE880(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
            owner_0c = 0;
        }
        if (tile_1c && !tile_1c->field_0f) {
            ((T627094Grid*)g_game_6645c4->world_41C->map_34)->Remove_482760(tile_1c, this);
            tile_1c = 0;
        }
        if (inside_obj_20) {
            inside_obj_20->objects_24->Remove_49AE60((int)this);
            inside_obj_20 = 0;
        }
        if (objects_24) {
            for (int i = objects_24->count_4 - 1; i >= 0; i--)
                ((RGE_Static_Object*)objects_24->data_0[i])->M_52AF30();
            { T49AD80List* l = objects_24; if (l) { l->Free_49ADC0(); operator delete(l); } }
            objects_24 = 0;
        }
        if (ai_6c) {
            delete ai_6c;
            ai_6c = 0;
        }
        Set_52C120();
        if (master_08 && master_08->height_3c > g_61c584)
            g_object_manager_66db74->Remove_49BBB0(this);
        if (node2_54)
            g_object_manager_66db74->UnlinkAll_49C1D0(this);
        master_08 = 0;
    } else {
        if (this)
            Del(1);
    }
}

// 0x526E10 — init: bind unit/owner, reset draw state, take a fresh object id,
// pick a random starting frame and place at (x, y, z).
MATCH_FUNC(0x526E10)
int RGE_Static_Object::Init_526E10(RGE_Master_Static_Object* u, RGE_Player* o, float x, float y, float z)
{
    type_4e = 10;
    owner_0c = o;
    master_08 = u;
    tile_1c = 0;
    inside_obj_20 = 0;
    objects_24 = 0;
    hp_30 = u->hit_points_2a;
    sleep_flag_49 = hp_30 > 0.0f;
    dopple_flag_4a = u->type_04 == 0x19;
    facet_35 = 0;
    world_x_38 = -999.0f;
    world_y_3c = -999.0f;
    world_z_40 = 0;
    screen_x_offset_28 = 0;
    screen_y_offset_2a = 0;
    shadow_x_offset_2c = 0;
    shadow_y_offset_2e = 0;
    selected_36 = 0;
    sel_group_37 = 0;
    worker_num_4f = 0;
    object_state_48 = 2;
    curr_damage_percent_34 = 0;
    goto_sleep_flag_4b = 0;
    field_68 = 0;
    InitCarried_527560();
    GiveAttrs_5275B0();
    if (master_08->recyclable_b0)
        id_04 = owner_0c->world_8c->NextNegId_5EA4D0();
    else
        id_04 = owner_0c->world_8c->NextId_5EA470();
    sprite_list_18 = 0;
    world_x_38 = x;
    world_y_3c = y;
    world_z_40 = z;
    SetGraphic_52A380(((int)(RGE_Sprite*)master_08->standing_graphic_18));
    old_sprite_14 = 0;
    if (sprite_10 && (sprite_10->field_70 & 4) && sprite_10->count_60 > 0) {
        facet_35 = rand_5FCA45() * sprite_10->count_60 / 32767;
        if (facet_35 >= sprite_10->count_60)
            facet_35 = sprite_10->count_60 - 1;
    }
    SetLocation_48CF00(x, y, z);
    owner_node_58 = owner_0c->Added_4AE810(this, sleep_flag_49, dopple_flag_4a);
    if (!g_664544 && master_08->train_sound_44 && owner_0c->player_id == owner_0c->world_8c->curr_player_94)
        ((T51FF10*)(void*)master_08->train_sound_44)->Play_51FF10(1, 0, 0, -1, -1);
    Set_52C120();
    return 1;
}

MATCH_FUNC(0x526FD0)
int RGE_Static_Object::Load_526FD0(int fd, RGE_Player* o)
{
#ifndef MATCHED_NATIVE
    RGE_Game_World* w = (RGE_Game_World*)o;
    unsigned char player;
    short id;
    int sub;
    int n;
    int t1, t2, t3;
    type_4e = 10;
    sub_4BE980(fd, &player, 1);
    owner_0c = w->players_4c[player];
    sub_4BE980(fd, &id, 2);
    master_08 = (RGE_Master_Static_Object*)((T627094Gfx**)owner_0c->masters_74)[id];
    sub_4BE980(fd, &id, 2);
    if (id >= 0)
        sprite_10 = w->sprites_44[id];
    else
        sprite_10 = 0;
    old_sprite_14 = 0;
    sub_4BE980(fd, &sub, 4);
    if (sub == -1)
        inside_obj_20 = 0;
    else
        inside_obj_20 = (RGE_Static_Object*)(sub + 1);
    sub_4BE980(fd, &hp_30, 4);
    sub_4BE980(fd, &object_state_48, 1);
    sub_4BE980(fd, &sleep_flag_49, 1);
    if (g_6611fc >= 7.09f)
        sub_4BE980(fd, &dopple_flag_4a, 1);
    sub_4BE980(fd, &goto_sleep_flag_4b, 1);
    if (goto_sleep_flag_4b)
        sleep_flag_49 = 0;
    sub_4BE980(fd, &id_04, 4);
    sub_4BE980(fd, &facet_35, 1);
    sub_4BE980(fd, &world_x_38, 4);
    sub_4BE980(fd, &world_y_3c, 4);
    sub_4BE980(fd, &world_z_40, 4);
    sub_4BE980(fd, &screen_x_offset_28, 2);
    sub_4BE980(fd, &screen_y_offset_2a, 2);
    sub_4BE980(fd, &shadow_x_offset_2c, 2);
    sub_4BE980(fd, &shadow_y_offset_2e, 2);
    sub_4BE980(fd, &sel_group_37, 1);
    sub_4BE980(fd, &attribute_type_held_4c, 2);
    sub_4BE980(fd, &attribute_amount_held_44, 4);
    sub_4BE980(fd, &worker_num_4f, 1);
    sub_4BE980(fd, &curr_damage_percent_34, 1);
    if (g_6611fc >= 9.85f)
        sub_4BE980(fd, &field_68, 1);
    else
        field_68 = 0;
    sub_4BE980(fd, &field_76, 1);
    tile_1c = 0;
    if (g_6611fc < 10.85f) {
        int d;
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &d, 4);
    }
    if (g_6611fc == 6.991f) {
        int d;
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &t1, 4);
        sub_4BE980(fd, &t2, 4);
        sub_4BE980(fd, &t2, 4);
    }
    int i;
    if (g_6611fc < 10.85f) {
        sub_4BE980(fd, &n, 4);
        for (i = 0; i < n; i++) {
            int d;
            sub_4BE980(fd, &d, 4);
        }
    }
    sub_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        int v;
        sub_4BE980(fd, &v, 4);
        Push_52C080(v);
    }
    if (g_6611fc >= 9.11f && g_6611fc <= 9.62f)
        sub_4BE980(fd, &t3, 4);
    if (g_6611fc >= 9.66f)
        sub_4BE980(fd, &group_id_78, 4);
    if (g_6611fc >= 11.33f)
        sub_4BE980(fd, &field_7c, 1);
    else
        field_7c = 0;
    if (g_6611fc >= 11.11f) {
        unsigned char has;
        sub_4BE980(fd, &has, 1);
        if (has) {
            sprite_list_18 = NewSprite_238();
            sprite_list_18->Load_41A480(fd, w->sprites_44);
        } else {
            sprite_list_18 = 0;
        }
    } else {
        sprite_list_18 = NewSprite_238();
        sprite_list_18->Load_41A480(fd, w->sprites_44);
    }
    if (!owner_0c->player_id) {
        owner_0c->Added_4AE810(this, sleep_flag_49, dopple_flag_4a);
    } else {
        if (sleep_flag_49)
            ((T627094ObjList*)owner_0c->list_7c)->Add_49A260(this);
        else if (dopple_flag_4a)
            ((T627094ObjList*)owner_0c->list_80)->Add_49A260(this);
        else
            ((T627094ObjList*)owner_0c->list_78)->Add_49A260(this);
        ((T526FD0Proto*)owner_0c->world_8c)->V114(this);
    }
    objects_24 = 0;
    selected_36 = 0;
#endif
    return 1;
}

// 0x527430 — re-register with the owner under a fresh object id: detach
// (+0x114), draw a new id (0x5EA4D0 when the unit's +0xB0 flag is set, else
// 0x5EA470) and re-attach (+0x110, the result kept in +0x58).
MATCH_FUNC(0x527430)
void RGE_Static_Object::Reid_527430()
{
    owner_0c->Removed_4AE880(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
    if (master_08->recyclable_b0)
        id_04 = owner_0c->world_8c->NextNegId_5EA4D0();
    else
        id_04 = owner_0c->world_8c->NextId_5EA470();
    owner_node_58 = owner_0c->Added_4AE810(this, sleep_flag_49, dopple_flag_4a);
}

MATCH_FUNC(0x5274A0)
void* RGE_Action_Object::Make_5274A0()
{
    return new T5274A0List(8, 8);
}

// 0x527500 — vtable +0x238: create the sprite object for this unit.
MATCH_FUNC(0x527500)
T627094Sprite* RGE_Static_Object::NewSprite_527500()
{
    return new T627094Sprite(this);
}

// 0x527560 — take the last unflagged attribute slot of the unit type as the
// carried attribute (id +0x4C, amount +0x44).
MATCH_FUNC(0x527560)
void RGE_Static_Object::InitCarried_527560()
{
    attribute_type_held_4c = -1;
    attribute_amount_held_44 = 0;
    for (int i = 0; i < 3; i++) {
        if (master_08->resource_mode_90[i] == 0 && master_08->resource_type_72[i] != -1) {
            attribute_type_held_4c = master_08->resource_type_72[i];
            attribute_amount_held_44 = master_08->resource_amount_78[i];
        }
    }
}

// 0x5275B0 — hand the unit type's flagged (1/2) attribute slots to the owner
// (slot +0x78).
MATCH_FUNC(0x5275B0)
void RGE_Static_Object::GiveAttrs_5275B0()
{
    for (int i = 0; i < 3; i++) {
        unsigned char f = master_08->resource_mode_90[i];
        if (f >= 1 && f <= 2) {
            if (master_08->resource_type_72[i] >= 0)
                owner_0c->AddAttr_4AC310(master_08->resource_type_72[i], master_08->resource_amount_78[i], 0);
        }
    }
}

// 0x527620 — hand the unit type's mode-2 attribute slots to the owner.
MATCH_FUNC(0x527620)
void RGE_Static_Object::GiveMode2Attrs_527620()
{
    for (int i = 0; i < 3; i++) {
        if (master_08->resource_mode_90[i] == 2 && master_08->resource_type_72[i] >= 0)
            owner_0c->AddAttr_4AC310(master_08->resource_type_72[i], master_08->resource_amount_78[i], 0);
    }
}

// 0x527680 — take the mode-2 attribute slots back from the owner.
MATCH_FUNC(0x527680)
void RGE_Static_Object::TakeMode2Attrs_527680()
{
    for (int i = 0; i < 3; i++) {
        if (master_08->resource_mode_90[i] == 2 && master_08->resource_type_72[i] >= 0)
            owner_0c->AddAttr_4AC310(master_08->resource_type_72[i], -master_08->resource_amount_78[i], 0);
    }
}

MATCH_FUNC(0x5276E0)
void RGE_Static_Object::Draw_5276E0(int area, short x, short y, int d)
{
    g_7407a8 = id_04;
    if (master_08->occlusion_mode_a0 & 1) {
        g_772214 = 1;
        g_772218 = owner_0c->color_table_158->f_10;
    }
    if ((master_08->occlusion_mode_a0 & 4) && object_state_48 < 2) {
        g_772214 = 1;
        g_772218 = owner_0c->color_table_158->f_10;
    }
    if (master_08->occlusion_mode_a0 & 2)
        g_772215 = 1;
    if (type_4e == 0x19) {
        if (((T5276E0Ext*)this)->field_c0 & (1 << owner_0c->world_8c->curr_player_94))
            goto done;
        if (((T5276E0Ext*)this)->field_a8)
            g_7407a8 = ((T5276E0Ext*)this)->field_a8->field_04;
        else
            g_7407a8 = -1;
    }
    if (tile_1c && object_state_48 < 7) {
        if (selected_36 || g_game_6645c4->field_70 == 3 ||
            ((master_08->selection_effect_b4 & 1) == 1 && g_game_6645c4->gameMode_1D8 == 7))
            DrawOutline_527AE0(area, x, y);
        g_7407a0 = shadow_y_offset_2e + y;
        if (sprite_list_18)
            sprite_list_18->Draw(facet_35, screen_x_offset_28 + x, screen_y_offset_2a + y, shadow_x_offset_2c + x, shadow_y_offset_2e + y, d, area);
        else if (sprite_10)
            sprite_10->Draw_525D20(facet_35, 0, screen_x_offset_28 + x, screen_y_offset_2a + y, shadow_x_offset_2c + x, shadow_y_offset_2e + y, (RGE_Color_Table*)d, (TDrawArea*)area, 0);
    }
done:
    g_7407a8 = -1;
    g_772214 = 0;
    g_772215 = 0;
}

// 0x5278A0 — vtable +0x10: draw pass through the sprite player (+0x14) or
// the sprite record (0x525F50) at the screen offsets +0x2C/+0x2E.
MATCH_FUNC(0x5278A0)
void RGE_Static_Object::Draw_5278A0(int a1, short x, short y, int a4)
{
    if (!tile_1c || object_state_48 >= 7)
        return;
    if (sprite_list_18)
    {
        sprite_list_18->Draw14(facet_35, shadow_x_offset_2c + x, shadow_y_offset_2e + y, owner_0c->color_table_158, a1, a4);
        return;
    }
    if (sprite_10)
        sprite_10->Draw_525F50(facet_35, 0, shadow_x_offset_2c + x, shadow_y_offset_2e + y, owner_0c->color_table_158, (TDrawArea*)a1, a4);
}

// 0x527940 — vtable +0x14: draw pass at +0x28/+0x2A, bracketed by vtable
// +0x1C / +0x18 when selected (+0x36) or in game mode 3.
MATCH_FUNC(0x527940)
void RGE_Static_Object::Draw_527940(int a1, short x, short y)
{
    if (!tile_1c || object_state_48 >= 7)
        return;
    char hl;
    if (!selected_36 && g_game_6645c4->field_70 != 3)
        hl = 0;
    else
    {
        hl = 1;
        DrawPre_1C(a1, x, y);
    }
    if (sprite_list_18)
        sprite_list_18->Draw10(facet_35, screen_x_offset_28 + x, screen_y_offset_2a + y, owner_0c->color_table_158, a1);
    else if (sprite_10)
        sprite_10->Draw_525E50(facet_35, 0, screen_x_offset_28 + x, screen_y_offset_2a + y, owner_0c->color_table_158, (TDrawArea*)a1);
    if (hl)
        DrawPost_18(a1, x, y);
}

MATCH_FUNC(0x527A10)
void TRIBE_Building_Object::DrawFrame_527A10(int a1, int a2, int a3)
{
    if (g_game_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->DrawFrame3D_528BB0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_game_6645c4->field_70) {
    case 0:
        this->DrawBox_20(a1, a2, a3);
        return;
    case 1:
        ((T527A10Base*)this)->DrawFrame3D_528BB0(a1, a2, a3);
        return;
    case 2:
    case 3:
        ((T527A10Base*)this)->DrawFrameFront_528570(a1, a2, a3);
        return;
    }
}

// 0x527A90 — vtable +0x1C: same game-screen gate family. State 1 or mode 1
// forwards to 0x5287F0; modes 2/3 forward to 0x5283B0; else ignore.
// Same switch shape as 0x527A10 (the two 0x5287F0 calls are tail-merged).
MATCH_FUNC(0x527A90)
void TRIBE_Building_Object::DrawFrame2_527A90(int a1, int a2, int a3)
{
    if (g_game_6645c4->field_1DC == 1) {
        ((T527A10Base*)this)->DrawFrame3DBack_5287F0(a1, a2, a3);
        return;
    }
    switch ((unsigned char)g_game_6645c4->field_70) {
    case 1:
        ((T527A10Base*)this)->DrawFrame3DBack_5287F0(a1, a2, a3);
        return;
    case 2:
    case 3:
        ((T527A10Base*)this)->DrawFrameBack_5283B0(a1, a2, a3);
        return;
    }
}

MATCH_FUNC(0x527AE0)
void RGE_Static_Object::DrawOutline_527AE0(int area, short x, short y)
{
    if (!g_7407ac)
        return;
    if (g_game_6645c4->field_1DC == 1)
        return;
    switch ((unsigned char)g_game_6645c4->field_70) {
    case 0:
        ((S527AE0Hooks*)this)->Hook0_409CB0(area, x, y);
        break;
    case 1:
        ((S527AE0Hooks*)this)->Hook1_409CB0(area, x, y);
        break;
    case 2:
    case 3:
        DrawSel_527B60(area, x, y);
        break;
    }
}

WIP_FUNC(0x527B60)
void RGE_Static_Object::DrawSel_527B60(int area, short x, short y)
{
    short sx0, sy0, sx1, sy1, sx2, sy2, sx3, sy3;
    short bx, by;
    int digits[6];
    int id, n;
    T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
    if (id_04 == g_655bc0)
#ifndef MATCHED_NATIVE
        __asm int 3
#else
        ;
#endif
    float w, h, z;
    unsigned char color;
    if (g_game_6645c4->field_70 == 3)
    {
        w = master_08->radius_x_34;
        h = master_08->radius_y_38;
        z = master_08->height_3c;
    }
    else
    {
        w = master_08->outline_x_b8;
        h = master_08->outline_y_bc;
        z = master_08->outline_z_c0;
    }
    if (selected_36 & 1)
    {
        if (selected_36 & 8)
            color = 0xf3;
        else
            color = g_65e3c4;
    }
    else if (g_game_6645c4->field_70 == 3)
        color = g_65e3c5;
    else if ((master_08->selection_effect_b4 & 1) == 1 && g_game_6645c4->gameMode_1D8 == 7)
        color = master_08->editor_color_b5;
    else
        color = g_65e3c4;
    if (selected_36 & 2)
    {
        color = g_65e3c8;
        int c = g_65e3c8;
        if (g_772218 == c)
            g_772218 = g_65e3c7;
        else
            g_772218 = c;
    }
    if (selected_36 & 4)
    {
        color = g_65e3c9;
        int c = g_65e3c9;
        if (g_772218 == c)
            g_772218 = g_65e3c7;
        else
            g_772218 = c;
    }
    x += screen_x_offset_28;
    y += screen_y_offset_2a;
    map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
    map->ToScreen_482270(&sx1, &sy1, w, h, 0.0f, x, y);
    map->ToScreen_482270(&sx2, &sy2, -w, h, 0.0f, x, y);
    map->ToScreen_482270(&sx3, &sy3, -w, -h, 0.0f, x, y);
    if (outline_shape_50 && outline_shape_50->cls_4 >= 5)
    {
        if (color == g_65e3c4 && !selected_36)
            color = g_65e3c5;
        float r = outline_shape_50->x1_28;
        if (master_08->outline_x_b8 > 0.0f)
            outline_shape_50->x1_28 = master_08->outline_x_b8;
        g_object_manager_66db74->DrawShape_49EAE0(outline_shape_50, y, color, g_7407a8);
        outline_shape_50->x1_28 = r;
    }
    else
    {
        map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx2, &sy2, -w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx3, &sy3, -w, -h, 0.0f, x, y);
        g_7407b0->Add_5DC8F0(1, y, sx0, sy0, sx1, sy1, sx2, sy2, sx3, sy3, 0xb, color, g_7407a8);
    }
    if ((selected_36 & 1) && !(selected_36 & 8) && sel_group_37 > 0 && sel_group_37 < 10
        && owner_0c->player_id == owner_0c->world_8c->curr_player_94)
    {
        TShape* sh = (TShape*)g_game_6645c4->Shape_41F6C0(0);
        if (sh)
            g_7407b0->Add_5DC6D0(sh->slp_0c, sh->slp_0c + sel_group_37 * 32, y, sx3 - 6, sy3 - 8,
                               0, 0, 0, 0x1e, g_7407a8, 0, 0);
    }
    short tx = sx1;
    short ty = sy1;
    if ((selected_36 & 1) && !(selected_36 & 8) && !(master_08->selection_effect_b4 & 2))
    {
        int hp = (int)hp_30;
        if (hp > 0)
        {
            map->ToScreen_482270(&bx, &by, w, -h, z, x, y);
            if (hp < 1)
                hp = 0;
            int max = master_08->hit_points_2a;
            if (max > 0)
            {
                sx0 = bx - 12;
                sx1 = sx0 + 23;
                sy1 = by - 1;
                sy0 = sy1 - 1;
                if (hp == max)
                {
                    sx2 = sx0 + 23;
                    sy2 = 1;
                    sx3 = -1;
                    sy3 = 0;
                }
                else if (hp == 0)
                {
                    sx2 = -1;
                    sy2 = hp;
                    sx3 = sx0;
                    sy3 = 1;
                }
                else
                {
                    sx2 = hp * 24 / max + sx0;
                    sy2 = 1;
                    if (sx2 >= sx1)
                        sx2 = sx1 - 1;
                    sx3 = sx2 + 1;
                    sy3 = 1;
                }
                if ((selected_36 & 1) == 1 && !(master_08->selection_effect_b4 & 2))
                    g_7407b0->Add_5DC8F0(2, y, sx0, sy0, sx1, sy1, sx2, sy2, sx3, sy3, 0x1e, color, g_7407a8);
            }
        }
    }
    sx1 = tx;
    sy1 = ty;
    if (g_game_6645c4->array_9E4[9] == 1)
    {
        TShape* sh = (TShape*)g_game_6645c4->Shape_41F6C0(0);
        id = id_04;
        n = id < 0 ? -id : id;
        digits[0] = n / 10000;
        n -= digits[0] * 10000;
        digits[1] = n / 1000;
        n -= digits[1] * 1000;
        digits[2] = n / 100;
        n -= digits[2] * 100;
        digits[3] = n / 10;
        digits[4] = n - digits[3] * 10;
        int i = 0;
        if (id < 10000)
            i = 1;
        if (id < 1000)
            i = 2;
        if (id < 100)
            i = 3;
        if (id < 10)
            i = 4;
        if (id < 0)
        {
            sx1 += 7;
            g_7407b0->Add_5DC8F0(4, y, sx1 + 1, sy1 + 3, sx1 + 5, sy1 + 3, 0, 0, 0, 0, 0x1e, g_65e3c7, g_7407a8);
        }
        for (; i <= 4; i++)
        {
            sx1 += 7;
            if (digits[i])
                g_7407b0->Add_5DC6D0(sh->slp_0c, sh->slp_0c + digits[i] * 32, y, sx1, sy1,
                                   0, 0, 0, 0x1e, g_7407a8, 0, 0);
            else
                g_7407b0->Add_5DC8F0(4, y, sx1 + 1, sy1, sx1 + 5, sy1 + 5, 0, 0, 0, 0, 0x1e, g_65e3c4, g_7407a8);
        }
    }
    else if (g_game_6645c4->array_9E4[10] == 1 && group_id_78 != -1)
    {
        TShape* sh = (TShape*)g_game_6645c4->Shape_41F6C0(0);
        id = group_id_78;
        n = group_id_78;
        digits[0] = n / 10000;
        n -= digits[0] * 10000;
        digits[1] = n / 1000;
        n -= digits[1] * 1000;
        digits[2] = n / 100;
        n -= digits[2] * 100;
        digits[3] = n / 10;
        digits[4] = n - digits[3] * 10;
        int i = 0;
        if (id < 10000)
            i = 1;
        if (id < 1000)
            i = 2;
        if (id < 100)
            i = 3;
        if (id < 10)
            i = 4;
        for (; i <= 4; i++)
        {
            sx1 += 7;
            if (digits[i])
                g_7407b0->Add_5DC6D0(sh->slp_0c, sh->slp_0c + digits[i] * 32, y, sx1, sy1,
                                   0, 0, 0, 0x1e, g_7407a8, 0, 0);
            else
                g_7407b0->Add_5DC8F0(4, y, sx1 + 1, sy1, sx1 + 5, sy1 + 5, 0, 0, 0, 0, 0x1e, g_65e3c4, g_7407a8);
        }
    }
}

MATCH_FUNC(0x5283B0)
void RGE_Static_Object::DrawFrameBack_5283B0(TDrawArea* area, short x, short y)
{
    short sx0, sy0, sx1, sy1;
    T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
    float w = master_08->outline_x_b8;
    float h = master_08->outline_y_bc;
    TPanel* view = (TPanel*)g_game_6645c4->slot_011();
    if (!view)
        return;
    area->Unlock_45FE10("stat_obj::draw_frame_3d_square_back");
    if (area->GetDC_45FE50("stat_obj::draw_frame_3d_square_back"))
    {
        SelectClipRgn(area->DC_38, (void*)view->clip_rgn_8c);
        SelectObject(area->DC_38, GetStockObject(6));
        x += screen_x_offset_28;
        y += screen_y_offset_2a;
        map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, -h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        SelectClipRgn(area->DC_38, 0);
        area->ReleaseDC_45FEA0("stat_obj::draw_frame_3d_square_back");
    }
    area->Lock_45FD90("stat_obj::draw_frame_3d_square_back", 1);
}

// 0x528570 — stat_obj::draw_frame_3d_square_front: with the game's main view
// panel, draw the two front edges of the unit's +0xB8/+0xBC footprint square
// in white through GDI, then the hit-point bar (0x461490) above the front
// corner at the unit's height.
// WIP: all but the two bar FillRects match: the first needs `add ecx,-0xc`
// (ours `sub ecx,0xc` for bx = sx0 - 12), the second loads sy0/sx0 before the
// idiv (ours after). Tried direct expressions, an inline Bar() helper, `+ -12`,
// short/int locals, reassigned locals.
// Wave 5: `int sx = sx0` locals for both calls, bx = sx + -12, a w temp:
// no gain (31).
// W7-6: a static inline Bar(area, x, y, w, c) in 7 spellings (int/short x,y,
// by local, x -= 12, + -12): 14..69 lines, no gain.
// W8-7 (29 -> 25): `by = sy0 - 1` re-read for the second bar gives the
// original's `lea ecx,[eax-1]` / `dec ecx` pair; left: the first bar's `add
// ecx,-0xc` (ours sub) and the second bar's sy0/sx0 loads before the idiv
// (ours after; named sx/len locals and sx0 + 12 forms did not move them).
// W9-4: sx0 + 12 as the first bar's right edge (29), sx/c locals for the
// second bar (25, loads still after the idiv).
// close2 (7 -> 6): a named `half` width (`sx0 - half` twice, `+ 24`) gives the
// first bar's `add ecx,-0xc` / `lea edx,[ecx+0x18]`; a literal folds to sub or
// to `sx0 + 12`. Left: the second bar's sy0/sx0 loads land after the idiv
// (sched: they hang off the call with height 44 vs the colour load's 148; the
// original loads sy0 into eax and `lea ecx,[eax-1]`, ours `movsx ecx; dec`).
// by2/block-scoped/function-scope by, half in bar 2, operand orders: no change.
WIP_FUNC(0x528570)
void RGE_Static_Object::DrawFrameFront_528570(TDrawArea* area, short x, short y)
{
    short sy0, sx0, sy1, sx1;
    T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
    float w = master_08->outline_x_b8;
    float h = master_08->outline_y_bc;
    float z = master_08->height_3c;
    TPanel* view = (TPanel*)g_game_6645c4->slot_011();
    if (!view)
        return;
    area->Unlock_45FE10("stat_obj::draw_frame_3d_square_front");
    x += screen_x_offset_28;
    y += screen_y_offset_2a;
    if (area->GetDC_45FE50("stat_obj::draw_frame_3d_square_front"))
    {
        SelectClipRgn(area->DC_38, (void*)view->clip_rgn_8c);
        SelectObject(area->DC_38, GetStockObject(6));
        float nw = -w;
        map->ToScreen_482270(&sx0, &sy0, nw, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, nw, h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, nw, h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        SelectClipRgn(area->DC_38, 0);
        area->ReleaseDC_45FEA0("stat_obj::draw_frame_3d_square_front");
    }
    area->Lock_45FD90("stat_obj::draw_frame_3d_square_front", 1);
    int hp = (int)hp_30;
    if (hp > 0) {
        map->ToScreen_482270(&sx0, &sy0, w, -h, z, x, y);
        if (hp < 1)
            hp = 0;
        int max = master_08->hit_points_2a;
        if (max > 0) {
            int by = sy0 - 1;
            int half = 12;
            area->FillRect_461490(sx0 - half, by - 1, sx0 - half + 24, by, g_65e3c7);
            by = sy0 - 1;
            area->FillRect_461490(sx0 - 12, by - 1, hp * 24 / max + sx0 - 12, by, g_65e3c8);
        }
    }
}

// 0x5287F0 — the back half of the 3D footprint box outline (0x528BB0 draws
// the front): with the main view panel, short white ticks at the
// back corners (at heights 0, 1/4, 3/4 and full) through GDI.
MATCH_FUNC(0x5287F0)
void RGE_Static_Object::DrawFrame3DBack_5287F0(TDrawArea* area, short x, short y)
{
    short sx0, sy0, sx1, sy1;
    T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
    float w = master_08->outline_x_b8;
    float h = master_08->outline_y_bc;
    float z = master_08->outline_z_c0;
    float wk = master_08->outline_x_b8 * 0.25f;
    float hk = master_08->outline_y_bc * 0.25f;
    float zk = master_08->outline_z_c0 * 0.25f;
    float zk2 = master_08->outline_z_c0 * 0.75f;
    TPanel* view = (TPanel*)g_game_6645c4->slot_011();
    if (!view)
        return;
    area->Unlock_45FE10(0);
    if (area->GetDC_45FE50(0))
    {
        SelectClipRgn(area->DC_38, (void*)view->clip_rgn_8c);
        SelectObject(area->DC_38, GetStockObject(6));
        x += screen_x_offset_28;
        y += screen_y_offset_2a;
        map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, -h, zk, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, -h, zk2, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, -h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, wk, -h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -wk, -h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, -hk, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, hk, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        SelectClipRgn(area->DC_38, 0);
        area->ReleaseDC_45FEA0(0);
    }
    area->Lock_45FD90(0, 1);
}

// 0x528BB0 — debug outline of the unit's 3D footprint box: with the main view
// panel, draw 18 short white edge/corner ticks of the +0xB8/+0xBC/+0xC0
// (half-width, half-depth, height) box through GDI, clipped to the view.
MATCH_FUNC(0x528BB0)
void RGE_Static_Object::DrawFrame3D_528BB0(TDrawArea* area, short x, short y)
{
    short sx0, sy0, sx1, sy1;
    T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
    float w = master_08->outline_x_b8;
    float h = master_08->outline_y_bc;
    float z = master_08->outline_z_c0;
    float wk = master_08->outline_x_b8 * 0.25f;
    float hk = master_08->outline_y_bc * 0.25f;
    float zk = master_08->outline_z_c0 * 0.25f;
    float zk2 = master_08->outline_z_c0 * 0.75f;
    TPanel* view = (TPanel*)g_game_6645c4->slot_011();
    if (!view)
        return;
    area->Unlock_45FE10(0);
    if (area->GetDC_45FE50(0))
    {
        SelectClipRgn(area->DC_38, (void*)view->clip_rgn_8c);
        SelectObject(area->DC_38, GetStockObject(6));
        x += screen_x_offset_28;
        y += screen_y_offset_2a - 16;
        map->ToScreen_482270(&sx0, &sy0, w, -h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, wk, -h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, -h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, -wk, -h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, wk, h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, -wk, h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, hk, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, -h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, -hk, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, hk, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, -h, z, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, -hk, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, -hk, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, hk, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, wk, h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -wk, h, 0.0f, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, h, zk, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, h, zk2, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, -h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, -h, zk, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, -w, -h, zk2, x, y);
        map->ToScreen_482270(&sx1, &sy1, -w, -h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, 0.0f, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, h, zk, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        map->ToScreen_482270(&sx0, &sy0, w, h, zk2, x, y);
        map->ToScreen_482270(&sx1, &sy1, w, h, z, x, y);
        MoveToEx(area->DC_38, sx0, sy0, 0);
        LineTo(area->DC_38, sx1, sy1);
        SelectClipRgn(area->DC_38, 0);
        area->ReleaseDC_45FEA0(0);
    }
    area->Lock_45FD90(0, 1);
}

MATCH_FUNC(0x5294D0)
void RGE_Static_Object::DrawBox_5294D0(int area, short x, short y)
{
    if (!sprite_10)
        return;
    int frame;
    if (sprite_list_18) {
        frame = ((T5294D0Sprite*)sprite_list_18)->SetFacing(sprite_10, facet_35);
    } else {
        frame = 0;
        sprite_10->Frame_525A40(facet_35, 0, &frame);
    }
    short x0, y0, y1, x1;
    if (!((T5294D0Box*)this)->Box_52AD70(&x0, &y0, &x1, &y1))
        return;
    int left = x0 + x + screen_x_offset_28 - 1;
    int top = y0 + y + screen_y_offset_2a - 1;
    ((TDrawArea*)area)->FrameRect_461130(left, top, x1 + x + screen_x_offset_28 + 1,
        y1 + y + screen_y_offset_2a + 1, g_65e3c4);
    if (object_state_48 <= 2) {
        int hp = (int)hp_30;
        if (hp < 1)
            hp = 0;
        int max = master_08->hit_points_2a;
        if (max > 0) {
            top -= 6;
            int right = left + 0x1a;
            int bottom = top + 5;
            ((TDrawArea*)area)->FrameRect_461130(left, top, right, bottom, g_65e3c4);
            int bx = left + 1;
            int by = top + 1;
            ((TDrawArea*)area)->FillRect_461490(bx, by, right - 2, bottom - 2, g_65e3c7);
            ((TDrawArea*)area)->FillRect_461490(bx, by, hp * 25 / max + bx - 1, by + 3, g_65e3c8);
        }
    }
}

// 0x529640 — action update tick (vtable slot +0x24): replay pending owner
// notifications, else advance the state machine in field_48.
MATCH_FUNC(0x529640)
char RGE_Static_Object::Update_529640()
{
    char result = 0;
    if (goto_sleep_flag_4b) {
        goto_sleep_flag_4b = 0;
        sleep_flag_49 = 1;
        owner_0c->Removed_4AE880(this, 0, dopple_flag_4a, owner_node_58);
        owner_node_58 = owner_0c->Added_4AE810(this, 1, dopple_flag_4a);
        return 0;
    }
    if (inside_obj_20 == 0) {
        switch (object_state_48) {
        case 2:
            UpdateDamage_28();
        case 0:
            if (hp_30 < 1.0f) {
                SetState_52AC50(3);
                SetGraphic_52A380(((int)(void*)master_08->dying_graphic_20));
                if (sprite_list_18 == 0 && sprite_10 && (sprite_10->field_70 & 4) && sprite_10->count_60 > 0) {
                    facet_35 = rand_5FCA45() * sprite_10->count_60 / 32767;
                    if (facet_35 >= sprite_10->count_60)
                        facet_35 = sprite_10->count_60 - 1;
                }
                if (master_08->dying_sound_48) {
                    int seed = rand_5FCA45();
                    if (owner_0c->player_id == owner_0c->world_8c->curr_player_94)
                        ((T51FF10*)(void*)master_08->dying_sound_48)->Play_51FF10(1, 0, 0, -1, -1);
                    srand_5FCA3B(seed);
                }
            }
            break;
        case 3:
        case 5:
            if (attribute_type_held_4c != -1 && attribute_amount_held_44 > 0.0f) {
                if (master_08->resource_decay_88 > 0.0f) {
                    attribute_amount_held_44 -= owner_0c->world_8c->delta_sec_a8 * master_08->resource_decay_88;
                    if (attribute_amount_held_44 < 0.0f)
                        attribute_amount_held_44 = 0;
                }
                break;
            }
            if (master_08->death_mode_28) {
                SetState_52AC50(6);
                SetGraphic_52A380(((int)(void*)master_08->undead_graphic_24));
            } else {
                SetState_52AC50(7);
                Corpse_529AB0();
            }
            break;
        case 7:
            SetState_52AC50(8);
            break;
        case 8:
            result = master_08->recyclable_b0 ? 2 : 1;
            break;
        }
    } else {
        RGE_Static_Object* a = inside_obj_20;
        if (a->object_state_48 > 2)
            SetState_52AC50(a->object_state_48);
    }
    return result;
}

// 0x529870 — hit-point change: pick the damage graphic for the new damage
// percent and swap overlays (field_18) or the base graphic accordingly.
MATCH_FUNC(0x529870)
void RGE_Static_Object::UpdateDamage_529870()
{
    int newIdx = -1;
    int oldIdx = -1;
    if (master_08->hit_points_2a <= 0 || master_08->damage_graphic_count_9b == 0)
        return;
    unsigned char pct = 100 - (unsigned char)(hp_30 * 100.0f / master_08->hit_points_2a);
    if (pct != curr_damage_percent_34) {
        if (pct < 100) {
                for (unsigned char i = 0; i < master_08->damage_graphic_count_9b; i++) {
                    if (((T627094DamageGfx*)(S4781E0Entry*)master_08->damage_graphics_9c)[i].field_04 < pct)
                        newIdx = i;
                    if (((T627094DamageGfx*)(S4781E0Entry*)master_08->damage_graphics_9c)[i].field_04 < curr_damage_percent_34)
                        oldIdx = i;
                }
                if (newIdx != oldIdx) {
                    if (newIdx > -1) {
                        int g = ((T627094DamageGfx*)(S4781E0Entry*)master_08->damage_graphics_9c)[newIdx].field_00;
                        if (g) {
                            switch (((T627094DamageGfx*)(S4781E0Entry*)master_08->damage_graphics_9c)[newIdx].field_05) {
                            case 2:
                                SetGraphic_52A380(g);
                                break;
                            case 1:
                                if (sprite_list_18) {
                                    short sx, sy;
                                    float ax = rand_5FCA45() * master_08->radius_x_34 * (2.0f / 32767.0f) - master_08->radius_x_34
                                        + (world_x_38 - (short)world_x_38);
                                    float ay = rand_5FCA45() * master_08->radius_y_38 * (2.0f / 32767.0f) - master_08->radius_y_38
                                        + (world_y_3c - (short)world_y_3c);
                                    owner_0c->world_8c->map_34->ToScreen_482270(&sx, &sy, ax, ay, world_z_40, 0, 0);
                                    sprite_list_18->Add_41A760(((T627094DamageGfx*)(S4781E0Entry*)master_08->damage_graphics_9c)[newIdx].field_00, 0x5a, sx, sy, 0);
                                }
                                break;
                            case 0:
                                if (sprite_list_18)
                                    sprite_list_18->Add_41A760(g, 0x5a, 0, 0, 0);
                                break;
                            }
                        }
                    }
                    if (oldIdx > -1) {
                        RGE_Master_Static_Object* w = master_08;
                        int g = ((T627094DamageGfx*)(S4781E0Entry*)w->damage_graphics_9c)[oldIdx].field_00;
                        if (g) {
                            switch (((T627094DamageGfx*)(S4781E0Entry*)w->damage_graphics_9c)[oldIdx].field_05) {
                            case 2:
                                if (newIdx < 0 || ((T627094DamageGfx*)(S4781E0Entry*)w->damage_graphics_9c)[newIdx].field_05 != 2)
                                    SetGraphic_52A380(((int)(RGE_Sprite*)w->standing_graphic_18));
                                break;
                            case 0:
                            case 1:
                                if (sprite_list_18)
                                    sprite_list_18->Remove_41A820(g);
                                break;
                            }
                        }
                    }
                }
            }
            curr_damage_percent_34 = pct;
    }
}

MATCH_FUNC(0x529AB0)
int RGE_Static_Object::Corpse_529AB0()
{
    short id = master_08->dead_unit_id_50;
    if (id >= 0) {
        T627094Gfx* g = ((T627094Gfx**)owner_0c->masters_74)[id];
        if (g)
            return g->Make_1C(owner_0c, world_x_38, world_y_3c, world_z_40);
    }
    return 0;
}

MATCH_FUNC(0x529AF0)
void RGE_Static_Object::Relink_529AF0()
{
    SetLocation_48CF00(world_x_38, world_y_3c, world_z_40);
    int id = (int)inside_obj_20;
    if (id)
    {
        inside_obj_20 = 0;
        RGE_Static_Object* o = ((S529AF0Ids*)this)->GetObject_529B40(id - 1);
        if (o)
            Attach_E0(o, 1);
    }
}

MATCH_FUNC(0x529B40)
int RGE_Static_Object::GetObject_529B40(int v)
{
    return ((T5EA420*)*(char**)((*(char **)&owner_0c) + 0x8c))->GetObject_5EA420(v);
}

MATCH_FUNC(0x529B60)
int RGE_Static_Object::Get_529B60(__int16 a2)
{
    if (a2 >= 0) {
        int* v2 = ((int *)this->owner_0c->world_8c);
        if (a2 < *(__int16*)((char*)v2 + 64))
            return *(int*)((char*)*(int*)((char*)v2 + 68) + 4 * a2);
    }
    return 0;
}

MATCH_FUNC(0x529B90)
void RGE_Static_Object::Save_529B90(int fd)
{
    sub_4BEBD0(fd, &type_4e, 1);
    sub_4BEBD0(fd, &owner_0c->player_id, 1);
    sub_4BEBD0(fd, &master_08->id_10, 2);
    short target;
    if (!sprite_10)
        target = -1;
    else
        target = sprite_10->field_72;
    sub_4BEBD0(fd, &target, 2);
    int link;
    if (!inside_obj_20)
        link = -1;
    else
        link = inside_obj_20->id_04;
    sub_4BEBD0(fd, &link, 4);
    sub_4BEBD0(fd, &hp_30, 4);
    sub_4BEBD0(fd, &object_state_48, 1);
    sub_4BEBD0(fd, &sleep_flag_49, 1);
    sub_4BEBD0(fd, &dopple_flag_4a, 1);
    sub_4BEBD0(fd, &goto_sleep_flag_4b, 1);
    sub_4BEBD0(fd, &id_04, 4);
    sub_4BEBD0(fd, &facet_35, 1);
    sub_4BEBD0(fd, &world_x_38, 4);
    sub_4BEBD0(fd, &world_y_3c, 4);
    sub_4BEBD0(fd, &world_z_40, 4);
    sub_4BEBD0(fd, &screen_x_offset_28, 2);
    sub_4BEBD0(fd, &screen_y_offset_2a, 2);
    sub_4BEBD0(fd, &shadow_x_offset_2c, 2);
    sub_4BEBD0(fd, &shadow_y_offset_2e, 2);
    sub_4BEBD0(fd, &sel_group_37, 1);
    sub_4BEBD0(fd, &attribute_type_held_4c, 2);
    sub_4BEBD0(fd, &attribute_amount_held_44, 4);
    sub_4BEBD0(fd, &worker_num_4f, 1);
    sub_4BEBD0(fd, &curr_damage_percent_34, 1);
    sub_4BEBD0(fd, &field_68, 1);
    sub_4BEBD0(fd, &field_76, 1);
    sub_4BEBD0(fd, &id_list_count_60, 4);
    for (int i = 0; i < id_list_count_60; i++) {
        int id = id_list_5c[i];
        sub_4BEBD0(fd, &id, 4);
    }
    sub_4BEBD0(fd, &group_id_78, 4);
    sub_4BEBD0(fd, &field_7c, 1);
    char has = sprite_list_18 != 0;
    sub_4BEBD0(fd, &has, 1);
    if (sprite_list_18)
        ((RGE_Active_Sprite_List*)sprite_list_18)->Save_41A630(fd);
}

// 0x529DB0 — vtable +0x34: take the object off the map: obstruction and
// +0x54 entries, the tile's object list, visibility (vtable +0xF4), position
// reset to -1 and deselect.
MATCH_FUNC(0x529DB0)
void RGE_Static_Object::Unplace_529DB0()
{
    if (!tile_1c)
        return;
    if (master_08->height_3c > g_61c584)
        g_object_manager_66db74->Remove_49BBB0(this);
    if (node2_54)
        g_object_manager_66db74->UnlinkAll_49C1D0(this);
    ((T627094Grid*)g_game_6645c4->world_41C->map_34)->Remove_482760(tile_1c, this);
    Unexplore_F4(owner_0c, 0, -1, 0);
    tile_1c = 0;
    world_x_38 = -1.0f;
    world_y_3c = -1.0f;
    world_z_40 = -1.0f;
    owner_0c->SelectRemove_4AD860((S622368Item*)this);
    sel_group_37 = 0;
}

MATCH_FUNC(0x529E50)
float RGE_Static_Object::SetLocation_529E50(float x, float y, float z)
{
    float dz = 0.0f;
    T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
    if (inside_obj_20)
        return 0.0f;
    if (x < 0.0f)
        x = 0;
    if (!(x < map->field_8e98))
        x = map->field_8e98 - 0.001f;
    if (y < 0.0f)
        y = 0;
    if (!(y < map->field_8e9c))
        y = map->field_8e9c - 0.001f;
    int ix = (int)x;
    int iy = (int)y;
    float fx = x - ix;
    float fy = y - iy;
    if (ix >= map->field_08)
        ix = map->field_08 - 1;
    if (ix < 0)
        ix = 0;
    if (iy >= map->field_0c)
        iy = map->field_0c - 1;
    if (iy < 0)
        iy = 0;
    T627094Tile* tile = &map->field_8e8c[iy][ix];
    if (tile != tile_1c) {
        if (tile_1c)
            ((T627094Grid*)g_game_6645c4->world_41C->map_34)->Remove_482760(tile_1c, this);
        ((T627094Grid*)g_game_6645c4->world_41C->map_34)->Add_482860(tile, this);
        if (tile_1c)
            Unexplore_F4(owner_0c, 0, -1, 0);
        world_x_38 = x;
        world_y_3c = y;
        world_z_40 = z;
        tile_1c = tile;
        if (object_state_48 == 2)
            Explore_F0(owner_0c, 0, -1, 0);
    } else {
        world_x_38 = x;
        world_y_3c = y;
        world_z_40 = z;
    }
    if (master_08->height_3c > 0.0f)
        g_object_manager_66db74->Add_49B660(this);
    float v = 0;
    switch (tile->field_04) {
    case 0:
        dz = 0;
        break;
    case 1:
        if (fy + fx < 1.0f) dz = fy; else dz = 1.0f - fx;
        break;
    case 2:
        if (fy + fx < 1.0f) dz = fx; else dz = 1.0f - fy;
        v = 1.0f;
        break;
    case 3:
        if (fx > fy) dz = 1.0f - fx; else dz = 1.0f - fy;
        break;
    case 4:
        if (fx > fy) dz = fy; else dz = fx;
        break;
    case 5:
        dz = 1.0f - fx;
        break;
    case 6:
        dz = 1.0f - fy;
        v = 1.0f;
        break;
    case 7:
        dz = fy;
        break;
    case 8:
        dz = fx;
        v = 1.0f;
        break;
    case 9:
        dz = fx - fy;
        if (dz < 0.0f) dz = -dz; else dz = 0;
        break;
    case 10:
        dz = fx - fy;
        if (!(dz > 0.0f)) dz = 0;
        v = 1.0f;
        break;
    case 11:
        dz = fy + fx;
        if (dz < 1.0f) dz = 1.0f - dz; else dz = 0;
        break;
    case 12:
        dz = fy + fx;
        if (dz > 1.0f) dz = dz - 1.0f; else dz = 0;
        break;
    case 13:
        if (fy + fx < 1.0f) dz = 1.0f - fx; else dz = fy;
        break;
    case 14:
        if (fy + fx < 1.0f) dz = 1.0f - fy; else dz = fx;
        v = 1.0f;
        break;
    case 15:
        if (fx > fy) dz = fx; else dz = fy;
        v = 1.0f;
        break;
    case 16:
        if (fx > fy) dz = 1.0f - fy; else dz = 1.0f - fx;
        v = 1.0f;
        break;
    }
    z = tile_1c->field_06 + dz;
    SetZ_52A340(z);
    float a = v + fy + 1.0f - fx;
    screen_x_offset_28 = (short)((fy + fx) * map->field_8eb4);
    screen_y_offset_2a = (short)((a - world_z_40) * map->field_8eb2);
    shadow_x_offset_2c = screen_x_offset_28;
    shadow_y_offset_2e = (short)((a - z) * map->field_8eb2);
    return z;
}

// 0x52AFE0 — reveal the map around this object for owner o: a circle of
// radius r (default: the unit's line of sight) or, in area mode, the
// footprint rectangle.
// 0x52A340 — vtable +0x3C: set the height by the type's elevation mode
// (0 always, 1 only upward).
// The default arm reads field_40 into a local and jumps to the shared return:
// that gives the original's hoisted `fld` above the case-1 `dec eax`.
MATCH_FUNC(0x52A340)
float RGE_Static_Object::SetZ_52A340(float z)
{
    float r;
    switch (master_08->fly_mode_70) {
    case 0:
        world_z_40 = z;
        break;
    case 1:
        if (world_z_40 < z)
            world_z_40 = z;
        break;
    default:
        r = world_z_40;
        goto out;
    }
    r = world_z_40;
out:
    return r;
}

// 0x52A380 — vtable +0x40: switch the graphic (0 = the type's standing one),
// moving the sprite or the shadow state over to it.
MATCH_FUNC(0x52A380)
void RGE_Static_Object::SetGraphic_52A380(int g)
{
    if (!g)
        g = ((int)(RGE_Sprite*)master_08->standing_graphic_18);
    if ((int)sprite_10 != g) {
        old_sprite_14 = sprite_10;
        if (sprite_list_18)
            sprite_list_18->Remove_41A820((int)sprite_10);
        else if (sprite_10 && sprite_10->Small_5267D0())
            Set_52C130();
        sprite_10 = (RGE_Sprite*)g;
        if (sprite_list_18)
            sprite_list_18->Add_41A760(g, 0x3c, 0, 0, facet_35);
        else if (g && ((RGE_Sprite*)g)->Small_5267D0())
            Set_52C130();
        facet_35 = 0;
    }
}

// 0x52A410 — vtable +0x44: hand graphic g / a to the sprite at the current
// facing.
MATCH_FUNC(0x52A410)
void RGE_Static_Object::SpriteGraphic_52A410(int g, int a)
{
    if (sprite_list_18)
        sprite_list_18->Add_41A760(g, a, 0, 0, facet_35);
}

MATCH_FUNC(0x52A440)
void RGE_Action_Object::M_52A440(int v)
{
    if (sprite_list_18 != 0)
        sprite_list_18->Remove_41A820(v);
}

// WIP (2 bytes short): the original loads field_08 into edx and copies it
// to eax (`mov eax, edx`) for the graphic compares, with field_10 in ecx;
// ours uses one register. Tried: direct field_08 reads, a u local, u read
// before the field_58 store, this inline helper (no change).
// Wave 5: helpers reading s->field_08 themselves / other param orders, and
// passing field_08 re-read: 13-17 lines, the `mov eax,edx` copy never appears.
// W8-7: ternary-chain PickGfx: 17 (ralog: u ecx, from coalesced with u).
// WIP: 13 instructions differ (was 17; permute: owner_node_58 = r before u = master_08). Left: ternary-chain PickGfx register roles (u ecx, from coalesced with u).
// close2 (now 5): orig loads u (edx) before the +0x58 store and copies it
// (`mov eax,edx`) as PickGfx's `from`; u before the store (9), a `from = u`
// copy (9), inline if-chain (9), master_08 passed directly (5): no hit.
// 2026-12-21 wave 6 (5 -> MATCH): the wave-4 slot-pointer copy lever: `from` read through
// `RGE_Master_Static_Object** pu = &master_08;` (`*pu`) while the index reads master_08 directly; C2 then loads the
// master once into edx and copies it (`mov eax,edx`) for PickGfx like the original.
MATCH_FUNC(0x52A460)
void RGE_Static_Object::ChangeOwner_52A460(RGE_Player* o)
{
    if (!((T627094Gfx**)o->masters_74)[master_08->id_10])
        return;
    if (selected_36 & 1)
        owner_0c->SelectRemove_4AD860((S622368Item*)this);
    float frac = hp_30 / master_08->hit_points_2a;
    TakeMode2Attrs_527680();
    if (object_state_48 == 2)
        Unexplore_F4(owner_0c, 0, -1, 0);
    owner_0c->Removed_4AE880(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
    int r = o->Added_4AE810(this, sleep_flag_49, dopple_flag_4a);
    owner_node_58 = r;
    RGE_Master_Static_Object** pu = &master_08;
    RGE_Master_Static_Object* t = (RGE_Master_Static_Object*)((T627094Gfx**)o->masters_74)[master_08->id_10];
    int g = PickGfx_52A460((int)sprite_10, *pu, t);
    if (g)
        SetGraphic_52A380(g);
    owner_0c = o;
    master_08 = t;
    hp_30 = t->hit_points_2a * frac;
    if (object_state_48 == 2)
        Explore_F0(o, 0, -1, 0);
    GiveAttrs_5275B0();
    this->M_407BF0(id_04, id_04, 0x20b, o->player_id, 0, 0);
}

// 0x52A5A0 — vtable +0x50: set attribute mode to v: 0 = maximum hit points
// (current hit points keep their fraction), 1 = line of sight (visibility
// redone through vtable +0xF4 / +0xF0), 0x15 = the carried attribute amount
// for a type whose attribute 0 is stored (flag 2) via the owner's +0x78.
MATCH_FUNC(0x52A5A0)
void RGE_Static_Object::SetHp_52A5A0(float v, unsigned char mode)
{
    switch (mode) {
    case 0x15:
        if (master_08->resource_mode_90[0] == 2) {
            short id = master_08->resource_type_72[0];
            if (id >= 0)
                owner_0c->AddAttr_4AC310(id, -master_08->resource_amount_78[0], 0);
            owner_0c->AddAttr_4AC310(master_08->resource_type_72[0], v, 0);
        }
        break;
    case 1:
        if (tile_1c && object_state_48 == 2) {
            Unexplore_F4(owner_0c, 0, -1, 0);
            Explore_F0(owner_0c, 0, (int)v, 0);
        }
        break;
    case 0:
        hp_30 = (short)(v * hp_30 / master_08->hit_points_2a);
        break;
    }
}

MATCH_FUNC(0x52A680)
void RGE_Static_Object::AddHp_52A680(float v, unsigned char mode)
{
    switch (mode) {
    case 1:
        if (tile_1c && object_state_48 == 2) {
            Unexplore_F4(owner_0c, 0, -1, 0);
            Explore_F0(owner_0c, 0, (int)(v + master_08->line_of_sight_2c), 0);
        }
        break;
    case 0: {
        float m = (float)master_08->hit_points_2a;
        hp_30 = (short)((m + v) * hp_30 / m);
        break;
    }
    }
}

MATCH_FUNC(0x52A710)
void RGE_Static_Object::MulHp_52A710(float v, unsigned char mode)
{
    switch (mode) {
    case 1:
        if (tile_1c && object_state_48 == 2) {
            Unexplore_F4(owner_0c, 0, -1, 0);
            Explore_F0(owner_0c, 0, (int)(v * master_08->line_of_sight_2c), 0);
        }
        break;
    case 0:
        { float t = hp_30; t *= v; hp_30 = (short)(t + 0.5f); }
        break;
    }
}

// 0x52A7A0 — change the object's type to t (alive states only): keep the
// hit-point fraction, move the owner's per-type counts and the obstruction
// entries over, switch to the new type's graphic.
MATCH_FUNC(0x52A7A0)
void RGE_Static_Object::SetType_52A7A0(RGE_Master_Static_Object* t)
{
    if (object_state_48 > 2)
        return;
    TakeMode2Attrs_527680();
    float maxhp = master_08->hit_points_2a;
    float frac = hp_30 / maxhp;
    hp_30 = maxhp;
    if (object_state_48 == 2)
        UpdateDamage_28();
    if (tile_1c)
        Unexplore_F4(owner_0c, 0, -1, 0);
    owner_0c->Count_4AEA70(master_08->id_10, -1);
    owner_0c->Count_4AEB80(master_08->id_10, -1);
    g_object_manager_66db74->Remove_49BBB0(this);
    master_08 = t;
    owner_0c->Count_4AEA70(t->id_10, 1);
    owner_0c->Count_4AEB80(master_08->id_10, 1);
    if (tile_1c)
        Explore_F0(owner_0c, 0, -1, 0);
    g_object_manager_66db74->Add_49B660(this);
    SetGraphic_52A380(((int)(RGE_Sprite*)t->standing_graphic_18));
    hp_30 = t->hit_points_2a * frac;
    if (object_state_48 == 2)
        UpdateDamage_28();
    GiveMode2Attrs_527620();
}

// 0x52A8B0 — vtable +0x60: switch to type t: redo visibility for its line
// of sight, keep the hit-point fraction, carry the standing/walking/dying
// graphic over (vtable +0x40), and run vtable +0x28 under each type.
MATCH_FUNC(0x52A8B0)
void RGE_Static_Object::Retype_52A8B0(RGE_Master_Static_Object* t)
{
    int g = 0;
    if (tile_1c && object_state_48 == 2) {
        Unexplore_F4(owner_0c, 0, -1, 0);
        Explore_F0(owner_0c, 0, (int)t->line_of_sight_2c, 0);
    }
    float m = master_08->hit_points_2a;
    float frac = hp_30 / m;
    hp_30 = m;
    if (object_state_48 == 2)
        UpdateDamage_28();
    if ((int)sprite_10 == ((int)(RGE_Sprite*)master_08->standing_graphic_18))
        g = ((int)(RGE_Sprite*)t->standing_graphic_18);
    else if ((int)sprite_10 == ((int)(void*)master_08->dying_graphic_20))
        g = ((int)(void*)t->dying_graphic_20);
    else if ((int)sprite_10 == ((int)(void*)master_08->undead_graphic_24))
        g = ((int)(void*)t->undead_graphic_24);
    hp_30 = t->hit_points_2a * frac;
    if (g)
        SetGraphic_52A380(g);
    RGE_Master_Static_Object* old = master_08;
    master_08 = t;
    if (object_state_48 == 2)
        UpdateDamage_28();
    master_08 = old;
}

// 0x52A990 — vtable +0x70: kill (detach, zero hit points, state 7).
MATCH_FUNC(0x52A990)
void RGE_Static_Object::Kill_52A990()
{
    if (object_state_48 < 7) {
        if (inside_obj_20)
            M_52AF30();
        if (selected_36 & 1)
            owner_0c->SelectRemove_4AD860((S622368Item*)this);
        hp_30 = 0;
        SetSleep_52C190(0);
        SetState_52AC50(7);
    }
}

// 0x52A9E0 — vtable +0x74: deselect, stop, zero hit points.
MATCH_FUNC(0x52A9E0)
void RGE_Static_Object::ZeroHp_52A9E0()
{
    if (selected_36 & 1)
        owner_0c->SelectRemove_4AD860((S622368Item*)this);
    SetSleep_52C190(0);
    hp_30 = 0;
}

// v is reused as the low half (`v &= 0xffff`) and the bit test is
// `(hi & 1) == 1`: a separate `lo` local / a char cast moved hi into ebx.
MATCH_FUNC(0x52AA10)
void RGE_Static_Object::NotifyVis_52AA10()
{
    int res[9];
    if (id_04 < 0 || !owner_0c || !master_08)
        return;
    unsigned char mode = owner_0c->world_8c->game_state_29;
    if (mode != 0 && mode != 3)
        return;
    if (!master_08->doppelganger_b2 && !master_08->auto_gather_b1)
        return;
    unsigned int v = g_77227c[(int)world_y_3c][(int)world_x_38];
    unsigned int hi = v >> 16;
    v &= 0xffff;
    for (int i = 0; hi > 0; i++, v >>= 1, hi >>= 1) {
        if ((hi & 1) == 1) {
            if (master_08->auto_gather_b1)
                res[i] = ((C_objlists*)owner_0c->world_8c->players_4c[i]->map_164)->Remove_5DD6E0(id_04, master_08->gather_group_b3);
            if (master_08->doppelganger_b2 == 1 && !(v & 1) && i > 0) {
                RGE_Player* p = owner_0c->world_8c->players_4c[i];
                ((T627094PlayerSub*)p->masters_74)->field_3cc->V64(p, world_x_38, world_y_3c, world_z_40, this);
            }
        }
    }
    if (master_08->doppelganger_b2 == 2)
        ((T627094Notify*)owner_0c->field_90)->Remove_45DAB0(this);
}

// 0x52AB60 — for a tracked unit type (+0xB2 == 2): give every non-gaia
// player that sees but has not explored the tile its +0x74 handler slot
// +0x64 call, then register the unit in its map cell (0x45DA00).
// WIP (26 lines): `int b` + `char l` fixed the roles (hi edi, i*4 ebp); left:
// the original keeps lo cached in eax at the loop head (bottom reloads it in
// eax) with b in edx, ours b in eax and reloads lo into dl (bottom uses ecx).
// Tried: v reused as lo (0x52AA10's fix: 31), char/uchar b, operand orders,
// loop shapes (while, shifts in body).
// W8-7: 5 for-increment orders (18..25), l before b, `l & (char)b`: no gain;
// ralog: b is a global range coloured eax (prio 56), nothing penalises eax.
// W9-4: unsigned short lo (59), char b with (char)lo inline (54): no gain.
WIP_FUNC(0x52AB60)
void RGE_Static_Object::TrackVis_52AB60()
{
    if (id_04 < 0 || !owner_0c || !master_08)
        return;
    if (master_08->doppelganger_b2 != 2)
        return;
    unsigned int v = g_77227c[(int)world_y_3c][(int)world_x_38];
    unsigned int hi = v >> 16;
    unsigned int lo = v & 0xffff;
    for (int i = 0; hi > 0; i++, lo >>= 1, hi >>= 1) {
        int b = hi & 1;
        char l = (char)lo;
        if ((char)b == 1 && !((char)b & l) && i > 0) {
            RGE_Player* p = owner_0c->world_8c->players_4c[i];
            ((T627094PlayerSub*)p->masters_74)->field_3cc->V64(p, world_x_38, world_y_3c, world_z_40, this);
        }
    }
    ((T627094Notify*)owner_0c->field_90)->Add_45DA00(this, &g_77227c[(int)world_y_3c][(int)world_x_38]);
}

// 0x52AC50 — vtable +0x64: state change with the enter-dying / visibility
// side effects.
MATCH_FUNC(0x52AC50)
void RGE_Static_Object::SetState_52AC50(unsigned char s)
{
    if (s == object_state_48)
        return;
    if (s < object_state_48 && s != 0)
        return;
    if (s >= 3 && object_state_48 < 3) {
        TakeMode2Attrs_527680();
        if (master_08->doppelganger_b2 == 2)
            TrackVis_6C();
    }
    if (object_state_48 <= 3 && s >= 7)
        NotifyVis_68();
    if ((s >= 3 || s == 0) && object_state_48 == 2 && tile_1c) {
        Unexplore_F4(owner_0c, 0, -1, 0);
        if (master_08->line_of_sight_2c > g_61c584)
            Explore_F0(owner_0c, 1, -1, 0);
    }
    if (object_state_48 < 7 && s == 7 && tile_1c) {
        if (master_08->line_of_sight_2c > g_61c584)
            Unexplore_F4(owner_0c, 1, -1, 0);
    }
    object_state_48 = s;
    if (sleep_flag_49 && s != 2 && s != 6)
        SetSleep_52C190(0);
}

// 0x52AD50 — true unless the state byte (+0x48) is below 3 or equal to 6.
MATCH_FUNC(0x52AD50)
bool RGE_Static_Object::M_52AD50()
{
    unsigned char c = object_state_48;
    if (c < 3 || c == 6)
        return false;
    return true;
}

MATCH_FUNC(0x52AD70)
int RGE_Static_Object::Box_52AD70(int* x0, int* y0, int* x1, int* y1)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (!sprite_10)
        return 0;
    if (sprite_list_18)
        return ((T627094bSprite*)sprite_list_18)->Box_41AB80(x0, y0, x1, y1, sprite_10, facet_35);
    return ((C_cluster_499BC0*)sprite_10)->Box_526160(x0, y0, x1, y1, facet_35, 0);
#endif
}

MATCH_FUNC(0x52ADE0)
void RGE_Static_Object::Call_52ADE0(int v)
{
    if (sprite_10 != 0 && sprite_list_18 != 0)
        sprite_list_18->Set_1C((int)sprite_10, v);
}

MATCH_FUNC(0x52AE00)
short RGE_Static_Object::M_52AE00()
{
    if (sprite_10 != 0 && sprite_list_18 != 0)
        return sprite_list_18->Frame_04((int)sprite_10);
    return 0;
}

MATCH_FUNC(0x52AE20)
bool RGE_Action_Object::Less_52AE20()
{
    if (Value() < master_08->garrison_capacity_30)
        return true;
    return false;
}

MATCH_FUNC(0x52AE50)
void RGE_Static_Object::Attach_52AE50(RGE_Static_Object* o, char force)
{
    if (!force && !o->CanAttach_DC())
        return;
    if (inside_obj_20)
        inside_obj_20->M_52AF30();
    if (tile_1c) {
        Unexplore_F4(owner_0c, 0, -1, 0);
        ((T627094Grid*)g_game_6645c4->world_41C->map_34)->Remove_482760(tile_1c, this);
        tile_1c = 0;
    }
    g_object_manager_66db74->Remove_49BBB0(this);
    if (node2_54)
        g_object_manager_66db74->UnlinkAll_49C1D0(this);
    if (group_id_78 != -1) {
        C_cluster_46BE70* g = ((C_cluster_46BE70*)owner_0c->world_8c->FindEffect_5EB0F0(group_id_78));
        if (g)
            g->Remove_46BE70(id_04);
        this->Halt_48F170();
    }
    o->Attach_E8(this);
    if (selected_36 & 1)
        owner_0c->SelectRemove_4AD860((S622368Item*)this);
}

MATCH_FUNC(0x52AF30)
void RGE_Action_Object::M_52AF30()
{
    RGE_Static_Object* sub = inside_obj_20;
    if (sub)
        sub->Detach_EC(this);
}

MATCH_FUNC(0x52AF50)
void RGE_Static_Object::Attach_52AF50(RGE_Static_Object* o)
{
    if (!objects_24)
        objects_24 = ((T49AD80List*)this->Make_5274A0());
    objects_24->Add_49ADD0((int)o);
    o->inside_obj_20 = this;
    o->world_x_38 = world_x_38;
    o->world_y_3c = world_y_3c;
}

// 0x52AF90 — detach o from this object's +0x24 attached list and clear its
// +0x20 owner link.
MATCH_FUNC(0x52AF90)
void RGE_Static_Object::Detach_52AF90(RGE_Static_Object* o)
{
    objects_24->Remove_49AE60((int)o);
    o->inside_obj_20 = 0;
}

// 0x52AFB0 — vtable +0xF8: the owner's visibility span table for this
// type's line of sight.
MATCH_FUNC(0x52AFB0)
void* RGE_Static_Object::Spans_52AFB0()
{
    RGE_Player* o = owner_0c;
    if (!o)
        return 0;
    int r = (int)master_08->line_of_sight_2c;
    return ((T627094Vis*)o->visible_88)->Spans_5DDD00(r, 0);
}

MATCH_FUNC(0x52AFE0)
int RGE_Static_Object::Explore_52AFE0(RGE_Player* o, char area, int r, int d)
{
    if (o) {
        RGE_Master_Static_Object* u = master_08;
        if (u->id_10 == 0x70)
            area = 0;
        if (r == -1)
            r = (int)u->line_of_sight_2c;
        if (r > 0) {
            T627094Vis* vis = ((T627094Vis*)o->visible_88);
            int me = o->player_id == o->world_8c->curr_player_94;
            if (!area)
                return vis->Explore_5DDD40((int)world_x_38, (int)world_y_3c, r, d, me, id_04, field_80);
            if (u->radius_x_34 > 0.0f && u->radius_y_38 > 0.0f) {
                int x0 = (int)(world_x_38 - u->radius_x_34);
                int y0 = (int)(world_y_3c - u->radius_y_38);
                int x1 = (int)(u->radius_x_34 + world_x_38 - 0.01f);
                int y1 = (int)(u->radius_y_38 + world_y_3c - 0.01f);
                return vis->ExploreRect_5DE120(x0, y0, x1, y1, me, id_04, field_80);
            }
        }
    }
    return 0;
}

// 0x52B110 — the inverse of 0x52AFE0: drop this object's visibility.
// WIP: only o/vis swap registers (original o=ebx, vis=ebp); 20 variants tried.
// Batch 12 also tried (no change): the exact 0x52AFE0 shape (x0..y1 temps,
// early return), int return with `return vis->...` (callees int), locals
// declared at top, an o copy, me via if. Note 0x52AFE0 itself uses o=ebp.
// Sweep 2 (no change): vis defined earlier (after if (o) / before r), me
// before vis, early returns, a proto local for me, o->field_88 re-read in
// one or both calls (both: area moves into bl, worse).
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Wave 5 (ralog): char `area` wants only ebx (+200), so whichever of o/vis is
// coloured first takes ebp; ours o prio 26 > vis 24. vis must outrank o.
// W7-6: SymPad scan 0..63: no change.
// W8-7: inline IsMe(o) helper (12), area arms swapped (95): no gain.
// 2026-12-17 prio hits: o (26) must fall under vis/me (24); 14 spellings of me/area/r/o tests: no move.
// o = 2*3*N(blk7=5) + live-through -10; only a block-7 range fewer (N 5 -> 4) or vis +2 would flip it.
WIP_FUNC(0x52B110)
void RGE_Static_Object::Unexplore_52B110(RGE_Player* o, char area, int r, int d)
{
    if (o) {
        RGE_Master_Static_Object* u = master_08;
        if (u->id_10 == 0x70)
            area = 0;
        if (r == -1)
            r = (int)u->line_of_sight_2c;
        if (r > 0) {
            T627094Vis* vis = ((T627094Vis*)o->visible_88);
            int me = o->player_id == o->world_8c->curr_player_94;
            if (!area)
                vis->Unexplore_5DE000((int)world_x_38, (int)world_y_3c, r, d, me, id_04, field_80);
            else if (u->radius_x_34 > 0.0f && u->radius_y_38 > 0.0f)
                vis->UnexploreRect_5DE320((int)(world_x_38 - u->radius_x_34), (int)(world_y_3c - u->radius_y_38),
                    (int)(u->radius_x_34 + world_x_38 - 0.01f), (int)(u->radius_y_38 + world_y_3c - 0.01f), me, id_04, field_80);
        }
    }
}

// 0x52B220 — vtable +0x78: take the vtable +0x7C damage; below one hit
// point die (0x52C190(0)); play the type's +0x4C hit sound at the 0x52C240
// position without disturbing the random sequence.
MATCH_FUNC(0x52B220)
void RGE_Static_Object::Damage_52B220(int n, T52B2C0Pair* p, float scale, int a4, int a5, int a6)
{
    hp_30 = hp_30 - Sum_7C(n, p, scale, a4, a5);
    if (hp_30 < g_61c598) {
        hp_30 = 0;
        SetSleep_52C190(0);
    }
    if (master_08->damage_sound_4c) {
        int seed = rand_5FCA45();
        int x;
        int y;
        if (SoundPos_52C240(&x, &y))
            ((T51FF10*)(void*)master_08->damage_sound_4c)->Play_51FF10(1, x, y, -1, -1);
        srand_5FCA3B(seed);
    }
}

MATCH_FUNC(0x52B2C0)
float RGE_Static_Object::Sum_52B2C0(int n, T52B2C0Pair* p, float scale, int a4, int a5)
{
    float sum = g_61c584;
    if (p && n > 0)
    {
        for (int i = 0; i < n; i++)
            sum += p[i].b * scale;
    }
    return sum;
}

// 0x52B300 — vtable +0x80: turn by d facings, wrapped to the graphic's
// +0x60 facing count.
MATCH_FUNC(0x52B300)
void RGE_Static_Object::Turn_52B300(int d)
{
    int n = sprite_10->count_60;
    int f = facet_35 + d;
    while (f < 0)
        f += n;
    while (f >= n)
        f -= n;
    SetFacing_52C200(f);
}

MATCH_FUNC(0x52B330)
void RGE_Action_Object::Set_52B330(unsigned short a, float b)
{
    attribute_type_u_4c = a;
    attribute_amount_held_44 = b;
}

// 0x52B350 — vtable +0x8C: set or add to the carried attribute amount,
// optionally capped at the type's +0x84.
MATCH_FUNC(0x52B350)
void RGE_Static_Object::SetAttr_52B350(float v, char add, char clamp)
{
    if (add)
        attribute_amount_held_44 += v;
    else
        attribute_amount_held_44 = v;
    if (clamp) {
        float m = (float)master_08->resource_capacity_84;
        if (m < attribute_amount_held_44)
            attribute_amount_held_44 = m;
    }
}

// 0x52B3A0 — vtable +0x94: add v hit points (damage never leaves less than
// one), capped at the type's maximum; 1 when capped.
MATCH_FUNC(0x52B3A0)
char RGE_Static_Object::Heal_52B3A0(float v)
{
    hp_30 += v;
    if (v < g_61c584 && hp_30 < g_61c598)
        hp_30 = 1.0f;
    float hp = master_08->hit_points_2a;
    if (hp <= hp_30)
    {
        hp_30 = hp;
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x52B400)
void RGE_Static_Object::AddWorker_52B400(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    if (worker_num_4f < 0xfa)
        worker_num_4f++;
    SetSleep_52C190(0);
}

// 0x52B420 — vtable +0xD0: count the +0x4F timer down; at zero, restart
// (0x52C190(1)) when alive with hit points left or in state 6.
MATCH_FUNC(0x52B420)
void RGE_Static_Object::Tick_52B420(int a)
{
    (void)a;
    if (worker_num_4f > 0)
        worker_num_4f--;
    if (worker_num_4f == 0)
    {
        if ((object_state_48 == 2 && hp_30 >= g_61c584) || object_state_48 == 6)
            SetSleep_52C190(1);
    }
}

// Edge-to-edge distance to another object (footprint radii subtracted, each
// axis clamped at 0); FLT_MAX when there is none.
MATCH_FUNC(0x52B460)
float RGE_Static_Object::Dist_52B460(RGE_Static_Object* o)
{
    return Dist_52B480(o, world_x_38, world_y_3c);
}

MATCH_FUNC(0x52B480)
float RGE_Static_Object::Dist_52B480(RGE_Static_Object* o, float x, float y)
{
    if (!o)
        return 3.402823466e+38f;
    float dx = (float)fabs(o->world_x_38 - x) - master_08->radius_x_34 - o->master_08->radius_x_34;
    float dy = (float)fabs(o->world_y_3c - y) - master_08->radius_y_38 - o->master_08->radius_y_38;
    if (dx < 0.0f)
        dx = 0.0f;
    if (dy < 0.0f)
        dy = 0.0f;
    float d = (float)sqrt(dy * dy + dx * dx);
    if (d <= 0.0f)
        d = 0.0f;
    return d;
}

// Distance from this object's footprint edge to a point (z unused).
MATCH_FUNC(0x52B510)
float RGE_Static_Object::Dist_52B510(float x, float y, float z)
{
    (void)z;
    float dx = (float)fabs(x - world_x_38) - master_08->radius_x_34;
    float dy = (float)fabs(y - world_y_3c) - master_08->radius_y_38;
    if (dx < 0.0f)
        dx = 0.0f;
    if (dy < 0.0f)
        dy = 0.0f;
    float d = (float)sqrt(dy * dy + dx * dx);
    if (d <= 0.0f)
        d = 0.0f;
    return d;
}

// 0x52B590 — hit test the sprite at (x, y) relative to the object's screen
// position minus (ox, oy); with a radius r, also every offset in [-r, r).
MATCH_FUNC(0x52B590)
char RGE_Static_Object::Hit_52B590(int ox, int oy, short x, short y, short r)
{
    if (sprite_10) {
        short frame;
        if (sprite_list_18)
            frame = ((T627094bSprite*)sprite_list_18)->Frame(sprite_10);
        else
            frame = 0;
        short dx = x - screen_x_offset_28 - ox;
        short dy = y - screen_y_offset_2a - oy;
        if (sprite_10->Hit_526470(dx, dy, facet_35, frame))
            return 1;
        if (r) {
            for (short i = -r; i < r; i++) {
                for (short j = -r; j < r; j++) {
                    if (sprite_10->Hit_526470(dx + i, dy + j, facet_35, frame))
                        return 1;
                }
            }
        }
    }
    return 0;
}

// 0x52B670 — does the sprite's frame box (at the screen position plus
// (ox, oy)) intersect the rectangle (l, t)-(r, b)?
// WIP (~52 lines): structure, stack slots and branch layout match; only the
// corner registers differ (original: left edi, top ebx, right ecx, bottom
// eax, field_28+ox kept twice). Tried all 24 corner orders x 4 expression
// forms (incl. X/Y temps, in-place x0 +=); the || pairing fixed the layout.
// W8-7: opdump: VC6 builds x0 + (sx+ox); the 2-leaf sum outranks x0 in C2's
// add reshaping, the original has x0 first. Dead-store X/Y ids, ox += sx,
// operand swaps: 48..94.
// WIP: blk 58 -> 48 via guided_search L2440 comm swap `right <= r` -> `r >= right`;
// guided on blk 48 no gain. Flat 52 instructions differ (was 49; blk 58).
// WIP: permute: swapped left/right declaration statements; cleaned neutral right paren. Left: register/scheduling differences.
// 2026-12-20: the frame slots differ too: the original has x0,y0,x1,y1 at ascending homes
// (0x14..0x20, frame temp at 0x10); declaring the corners left,top,right,bottom gives those slots
// exactly but scores 50 (corner registers: ralog colours left (prio 104) eax first; the
// original gives left edi, top ebx, right ecx, bottom eax and keeps ox/oy in ecx/edx). All 24
// orders, 9 add spellings (canonicalised), int[4]/struct box: 47..61.
// 2026-12-21 (blk 48 -> 45): the original's second test is `cmp cx,[r]; jg` = `right <= r` (the guided
// `r >= right` swap was against the binary); with it the corner order left, top, bottom, right scores best
// (72 orders x 3 add spellings). The original computes sx+ox and sy+oy twice (lea, then add), ours once;
// an inline Corner(c, off, o) helper did not stop that CSE (45).
WIP_FUNC(0x52B670)
char RGE_Static_Object::HitRect_52B670(int ox, int oy, short l, short t, short r, short b)
{
    if (sprite_10) {
        if (sprite_list_18) {
            ((T627094bSprite*)sprite_list_18)->SetFacing(sprite_10, facet_35);
        } else {
            int frame = 0;
            sprite_10->Frame_525A40(facet_35, 0, &frame);
        }
        int x0, y0, x1, y1;
        if (Box_52AD70(&x0, &y0, &x1, &y1)) {
            short left = x0 + screen_x_offset_28 + ox;
            short top = y0 + screen_y_offset_2a + oy;
            short bottom = y1 + screen_y_offset_2a + oy;
            short right = x1 + screen_x_offset_28 + ox;
            if (left >= l && left <= r && top >= t && top <= b)
                return 1;
            if (right >= l && right <= r && bottom >= t && bottom <= b)
                return 1;
            if (l >= left && l <= right && t >= top && t <= bottom)
                return 1;
            if (r >= left && r <= right && b >= top && b <= bottom)
                return 1;
            if (l < left && r > right && ((t > top && t < bottom) || (b > top && b < bottom)))
                return 1;
            if (t < top && b > bottom && ((l > left && l < right) || (r > left && r < right)))
                return 1;
        }
    }
    return 0;
}

// 0x52B820 — set the stored position (+0x38/+0x3c/+0x40) without the
// SetLocation side effects.
MATCH_FUNC(0x52B820)
void RGE_Static_Object::SetPos_52B820(float x, float y, float z)
{
    world_x_38 = x;
    world_y_3c = y;
    world_z_40 = z;
}

// 0x52B840 — scatter the attached objects (+0x24, last first) around this
// one: each is placed next to the most recently placed object on a stack of
// up to 29 anchors (0x52B9C0), popping anchors that have no room left.
MATCH_FUNC(0x52B840)
char RGE_Static_Object::Scatter_52B840(int zone)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    float h[30], w[30], x[30], y[30];
    float px, py;
    int k = 1;
    char n = 0;
    x[1] = world_x_38;
    y[1] = world_y_3c;
    w[1] = master_08->radius_x_34;
    h[1] = master_08->radius_y_38;
    if (!objects_24)
        return 0;
    for (int i = objects_24->count_4 - 1; i >= 0; i--) {
        RGE_Static_Object* t = (RGE_Static_Object*)objects_24->data_0[i];
        while (k > 0) {
            if (Place_52B9C0(zone, &px, &py, (T52B9C0Type*)t->master_08, t, x[k], y[k], w[k], h[k])) {
                t->SetPos_52B820(world_x_38, world_y_3c, world_z_40);
                t->M_52AF30();
                t->SetLocation_48CF00(px, py, world_z_40);
                if (t->GetAI_52BDA0())
                    t->GetAI_52BDA0()->Set(px, py);
                n++;
                if (k < 29) {
                    k++;
                    x[k] = px;
                    y[k] = py;
                    w[k] = t->master_08->radius_x_34;
                    h[k] = t->master_08->radius_y_38;
                }
                break;
            }
            k--;
        }
    }
    return n;
#endif
}

// 0x52B9C0 — try up to 50 random spots on the four sides of the (w, h) box
// around (ox, oy), padded by the type's half size: on the map, in `zone` (or
// a zone 0x52BE30 accepts) when zone != -1, placeable by the type (+0x24)
// and accepted by the object (+0x134). Cases 0/1 differ in source shape only
// (the original does not tail-merge them).
MATCH_FUNC(0x52B9C0)
char RGE_Static_Object::Place_52B9C0(int zone, float* px, float* py, T52B9C0Type* tt, RGE_Static_Object* t, float ox, float oy, float w, float h)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    float w2 = w + w;
    float w0 = w;
    float h2 = h + h;
    float h0 = h;
    w = w + tt->f34 + 0.01f;
    h = h + tt->f38 + 0.01f;
    for (short i = 0; i < 50; i++) {
        switch (rand_5FCA45() * 4 / 32767) {
        case 0:
            *px = ox + w;
            *py = rand_5FCA45() * h2 * 3.0518509e-05f - h0 + oy;
            break;
        case 1:
            *px = ox - w;
            *py = oy + (rand_5FCA45() * h2 * 3.0518509e-05f - h0);
            break;
        case 2:
            *py = oy + h;
            *px = rand_5FCA45() * w2 * 3.0518509e-05f - w0 + ox;
            break;
        case 3:
            *py = oy - h;
            *px = rand_5FCA45() * w2 * 3.0518509e-05f - w0 + ox;
            break;
        }
        if (*px < 0.0f || *py < 0.0f)
            continue;
        T627094Map* map = ((T627094Map*)owner_0c->world_8c->map_34);
        if (!(map->field_08 > *px) || !(map->field_0c > *py))
            continue;
        if (zone != -1) {
            char z = Sound_52BDB0((int)*px, (int)*py);
            if ((unsigned char)z != zone && !M_52BE30(z, zone))
                continue;
        }
        if (tt->CanPlace(owner_0c, *px, *py, 0, 1, 1, 1, 0, 1, 1, 0, 0))
            continue;
        if (t->CanStand_48D580(*px, *py) == 1)
            return 1;
    }
    return 0;
#endif
}

MATCH_FUNC(0x52BC00)
S52BC00* S52BC00::Init_52BC00()
{
    *(int*)((char*)this) = 0;
    return this;
}

// 0x52BC10 / 0x52BC40 — free / push onto the singly linked list at +0x00.
MATCH_FUNC(0x52BC10)
void S52BC00::Free_52BC10()
{
    while (head_00)
    {
        T52BC00Node* next = head_00->next_10;
        free_5F90B0(head_00);
        head_00 = next;
    }
}

MATCH_FUNC(0x52BC40)
void S52BC00::Push_52BC40(int a, int b, int c, char d)
{
    T52BC00Node** head = (T52BC00Node**)this;
    T52BC00Node* n = (T52BC00Node*)calloc_5F8FF0(1, 0x14);
    n->next_10 = *head;
    n->a_00 = a;
    n->b_04 = b;
    n->c_08 = c;
    n->d_0c = d;
    *head = n;
}

MATCH_FUNC(0x52BC80)
char RGE_Action_Object::Get_52BC80()
{
    return field_76;
}

MATCH_FUNC(0x52BC90)
void RGE_Action_Object::SetByte_52BC90(unsigned char v)
{
    field_76 = v;
}

MATCH_FUNC(0x52BCA0)
void RGE_Static_Object::Log_52BCA0(char* fmt, ...)
{
#ifndef MATCHED_NATIVE
    char buf[0x400];
    if (!g_664560)
        return;
    if (g_64d4d4 != -1 && g_64d4d4 != id_04)
        return;
    if (!g_7408e4) {
        g_7408e4 = fopen_5FCE01("c:\\aoeunit.txt", "w");
        if (!g_7408e4)
            return;
        ((Fn627094Printf3)sub_5FD58E)(g_7408e4, "WORLD TIME: %ld\n", owner_0c->world_8c->world_time_10);
    }
    vsprintf_5FD11E(buf, fmt, (char*)&fmt + 4);
    if (strlen(buf) != 0 && owner_0c && owner_0c->world_8c)
        ((Fn627094Printf5)sub_5FD58E)(g_7408e4, "UNIT #%5d (U=%ld): %s\n", id_04, owner_0c->world_8c->world_time_10, buf);
    else
        ((Fn627094Printf3)sub_5FD58E)(g_7408e4, "UNIT #%5d\n", id_04);
#endif
}

// 0x52BDA0 — the unit's action/AI object (+0x6C).
MATCH_FUNC(0x52BDA0)
T52BDA0Pos* RGE_Static_Object::GetAI_52BDA0()
{
    return (T52BDA0Pos*)ai_6c;
}

// Matched with both table args in locals (entry, then n): evaluation order.
MATCH_FUNC(0x52BDB0)
char RGE_Static_Object::Sound_52BDB0(int a, int b)
{
    if (a < 0 || b < 0)
        return 0;
    T627094SoundEntry* e;
    if (sound_id_70 == -1) {
        int entry = ((int*)owner_0c->world_8c->tbl_60)[master_08->terrain_table_6E];
        int n = owner_0c->world_8c->tbl_cols_5e;
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC5D0(entry, n, &sound_id_70);
    } else
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC6E0(sound_id_70);
    if (e)
        return e->M_5EC090(a, b);
    return 0;
}

// 0x52BE30 — the sound entry's 0x5EB8B0(z, zone) test (entry resolved as
// in 0x52BDB0).
MATCH_FUNC(0x52BE30)
char RGE_Static_Object::M_52BE30(char z, int zone)
{
    T627094SoundEntry* e;
    if (sound_id_70 == -1) {
        int entry = ((int*)owner_0c->world_8c->tbl_60)[master_08->terrain_table_6E];
        int n = owner_0c->world_8c->tbl_cols_5e;
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC5D0(entry, n, &sound_id_70);
    } else
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC6E0(sound_id_70);
    if (e)
        return e->M_5EB8B0(z, zone);
    return 0;
}

// 0x52BEA0 — 0x52BDB0 at the object's own tile position.
// Matched with both table args in locals (entry, then n): evaluation order.
MATCH_FUNC(0x52BEA0)
char RGE_Static_Object::Sound_52BEA0()
{
    T627094SoundEntry* e;
    if (sound_id_70 == -1) {
        int entry = ((int*)owner_0c->world_8c->tbl_60)[master_08->terrain_table_6E];
        int n = owner_0c->world_8c->tbl_cols_5e;
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC5D0(entry, n, &sound_id_70);
    } else
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC6E0(sound_id_70);
    if (e)
        return e->M_5EC090((int)world_x_38, (int)world_y_3c);
    return 0;
}

// 0x52BF20 / 0x52BFB0 — the sound entry's 0x5EC0F0 (at the object's tile)
// and 0x5EC270 calls (entry resolved as in 0x52BDB0).
MATCH_FUNC(0x52BF20)
int RGE_Static_Object::Sound_52BF20(int a, int b)
{
    int x = (int)world_x_38;
    int y = (int)world_y_3c;
    T627094SoundEntry* e;
    if (sound_id_70 == -1) {
        int entry = ((int*)owner_0c->world_8c->tbl_60)[master_08->terrain_table_6E];
        int n = owner_0c->world_8c->tbl_cols_5e;
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC5D0(entry, n, &sound_id_70);
    } else
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC6E0(sound_id_70);
    if (e)
        return e->Find_5EC0F0(a, x, y, b, 0);
    return 0;
}

MATCH_FUNC(0x52BFB0)
int RGE_Static_Object::Sound_52BFB0(int a, int b, int c, int d, int f, int g)
{
    T627094SoundEntry* e;
    if (sound_id_70 == -1) {
        int entry = ((int*)owner_0c->world_8c->tbl_60)[master_08->terrain_table_6E];
        int n = owner_0c->world_8c->tbl_cols_5e;
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC5D0(entry, n, &sound_id_70);
    } else
        e = ((T627094Map*)owner_0c->world_8c->map_34)->field_8eec->M_5EC6E0(sound_id_70);
    if (e)
        return e->Nearest_5EC270(a, b, c, d, f, g);
    return 0;
}

// 0x52C040 — 1 when the object's group (+0x78) exists and has +0xf4 set.
MATCH_FUNC(0x52C040)
int RGE_Static_Object::HasGroup_52C040()
{
    int r = 0;
    if (group_id_78 != -1) {
        C_cluster_46BE70* g = ((C_cluster_46BE70*)owner_0c->world_8c->FindEffect_5EB0F0(group_id_78));
        if (g && g->f_f4)
            r = 1;
    }
    return r;
}

// 0x52C080 — append v to the growable int list (+0x5C items, +0x60 count,
// +0x64 capacity; first 24, then doubled, new slots -1).
MATCH_FUNC(0x52C080)
void RGE_Static_Object::Push_52C080(int v)
{
    if (id_list_count_60 >= id_list_cap_64) {
        if (id_list_cap_64 == 0)
            id_list_cap_64 = 0x18;
        else
            id_list_cap_64 = id_list_count_60 * 2;
        int* p = (int*)new_5F8F60(id_list_cap_64 * 4);
        if (!p)
            return;
        if (id_list_5c) {
            int i;
            for (i = 0; i < id_list_count_60; i++)
                p[i] = id_list_5c[i];
            for (; i < id_list_cap_64; i++)
                p[i] = -1;
            free_5F90B0(id_list_5c);
        }
        id_list_5c = p;
    }
    id_list_5c[id_list_count_60] = v;
    id_list_count_60++;
}

MATCH_FUNC(0x52C120)
void C_cluster_48F830::Set_52C120()
{
    this->field_60 = 0x0;
}

// 0x52C130 — mark the map rectangle covered by the unit's footprint
// (radius +0x34/+0x38, height +0x3c) via map 0x47C740.
MATCH_FUNC(0x52C130)
void RGE_Static_Object::Set_52C130()
{
    RGE_Master_Static_Object* u = master_08;
    owner_0c->world_8c->map_34->Fill_47C740((int)(world_x_38 - u->radius_x_34) - 1,
        (int)(world_y_3c - u->radius_y_38) - (int)u->height_3c - 1,
        (int)(u->radius_x_34 + world_x_38), (int)(u->radius_y_38 + world_y_3c), 0);
}

MATCH_FUNC(0x52C190)
void RGE_Static_Object::SetSleep_52C190(unsigned char v)
{
    if (sleep_flag_49 == v)
        return;
    if (v == 0) {
        if (goto_sleep_flag_4b) {
            sleep_flag_49 = 0;
            goto_sleep_flag_4b = 0;
            return;
        }
        owner_0C->Vt_114(this, sleep_flag_49, dopple_flag_4a, owner_node_58);
        sleep_flag_49 = 0;
        owner_node_58 = owner_0C->Vt_110(this, 0, dopple_flag_4a);
        return;
    }
    goto_sleep_flag_4b = 1;
    sleep_flag_49 = v;
}

// Set the facing byte and re-orient the sprite at the current tile position.
MATCH_FUNC(0x52C200)
void RGE_Static_Object::SetFacing_52C200(unsigned char facing)
{
    if (facet_35 != facing) {
        facet_35 = facing;
        if (sprite_list_18)
            sprite_list_18->SetFacing(facing, (int)world_x_38, (int)world_y_3c);
    }
}

// Wave 5: `goto ok` from the vis tests keeps a separate fail block (IL-level
// merge avoided) but VC6 places it after the 0x80 arm (94 lines); return vis,
// inline fail helper on either copy and an outer tx>=0 if still merge.
// W8-7: explicit goto ok/fail chain (fail after the c==0 arm in source): VC6
// still lays fail after the 0x80 arm (91).
// W9-4: the merge survives `*x = vis; return vis` (const-propagated first), a
// goto to an end-of-function fail, and nesting under `if (p && vis_88)` with
// the tx<0 stores falling into the shared `return 0` (all 44); a switch keeps
// a separate fail but after the 0x80 arm (98). Note: the original's end fail
// shares the !p path's epilogue (je 0x1e6), the inline one has its own.
WIP_FUNC(0x52C240)
char RGE_Static_Object::SoundPos_52C240(int* x, int* y)
{
    int tx = (int)world_x_38;
    int ty = (int)world_y_3c;
    Player52C240* p = (Player52C240*)g_game_6645c4->CurrentPlayer_41F840();
    if (!p || !p->vis_88)
        return 0;
    if (tx < 0 || ty < 0) {
        *x = 0;
        *y = -5000;
        return 0;
    }
    char vis = 0;
    if (tx < owner_0c->world_8c->map_34->width &&
        ty < owner_0c->world_8c->map_34->height) {
        unsigned char c = p->vis_88->Get_5DDB50(tx, ty);
        if (c == 0xf)
            vis = 1;
        else if (c == 0x80) {
            if (!owner_0c->world_8c->map_34->no_fog_8ece)
                vis = 1;
        } else if (c == 0) {
            RGE_Map* m = owner_0c->world_8c->map_34;
            if (m->all_visible_8ecd && !m->no_fog_8ece)
                vis = 1;
        }
    }
    if (!vis) {
        *x = 0;
        *y = -5000;
        return 0;
    }
    float px = p->x_168;
    float dx = world_x_38 - px;
    float py = p->y_16c;
    float dy = world_y_3c - py;
    *x = (int)((dy + dx) * owner_0c->world_8c->tile_scale_a0);
    int d = (int)(screen_y_offset_2a * g_626f8c / g_game_6645c4->drawSystem_68->width_2c +
                  (dy - dx) * owner_0c->world_8c->tile_scale_a0);
    if (d > 0)
        *y = 1000 - d;
    else
        *y = d + 1000;
    if (*y > 0)
        *y = 0;
    else
        *y = *y * 3;
    if (*x < -1000) {
        *y += (*x + 1000) * 6;
        *x = -1000;
    } else if (*x > 1000) {
        *y += (1000 - *x) * 6;
        *x = 1000;
    }
    return *y > -5000;
}

MATCH_FUNC(0x52C430)
S41A0D0Triple RGE_Animated_Object::Copy_52C430()
{
    S41A0D0Triple t(field_38, field_40, field_3C);
    return t;
}

// 0x52C470 — face along a direction: flatten it to the ground plane, take the
// angle to the (1,0,1) diagonal, quantise it to the sprite's facing count
// (at least 8; mirrored when the cross product points down) and set it.
MATCH_FUNC(0x52C470)
void RGE_Animated_Object::Face_52C470(const V3_52C470& dir, int unused)
{
#ifndef MATCHED_NATIVE   // calls out (acos, Cross, SetFacing); keeps the TU probe-linkable
    V3_52C470 v = dir;
    v.y = 0.0f;
    v.Normalize();
    V3_52C470 w(1.0f, 0.0f, 1.0f);
    w.Normalize();
    float ang = v.Dot(w);
    if (ang == 1.0f)
        ang = 0.0f;
    else if (ang == -1.0f)
        ang = 3.1415927f;
    else
        ang = (float)acos(ang);
    V3_52C470 c;
    c = v.Cross(w);
    int pos = 1;
    if (c.y < 0.0f)
        pos = 0;
    int n;
    if (field_10 && field_10->count_60 > 8)
        n = field_10->count_60;
    else
        n = 8;
    ang = ang / (6.2831855f / n);
    int k = (int)floor(ang);
    if ((float)k + 0.5f <= ang)
        k++;
    if (!pos)
        k = n - k;
    SetFacing_52C200(k);
#endif
}

MATCH_FUNC(0x52C610)
float RGE_Animated_Object::Get_52C610()
{
    return *(float*)((char*)field_08 + 0x2c);
}

// 0x52C620 — movement-mode test: 2 = not moving (slot +0x118 speed == 0),
// 1 = the type has a non-zero 3D size (+0x34/+0x38/+0x3C all > 0), 3/4 always.
MATCH_FUNC(0x52C620)
int RGE_Static_Object::IsMode_52C620(int mode)
{
    if (mode == 2) {
        if (Get_48E2D0() == 0.0f)
            return 1;
        return 0;
    }
    if (mode == 1) {
        if (master_08->height_3c > 0.0f && master_08->radius_x_34 > 0.0f && master_08->radius_y_38 > 0.0f)
            return 1;
        return 0;
    }
    if (mode == 3 || mode == 4)
        return 1;
    return 0;
}
