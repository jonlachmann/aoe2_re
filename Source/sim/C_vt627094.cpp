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
class T49B660 {
public:
    void Add_49B660(RGE_Static_Object* o);
    void Remove_49BBB0(RGE_Static_Object* o);
    void UnlinkAll_49C1D0(RGE_Static_Object* o);
    void DrawShape_49EAE0(struct TObNode* s, int y, int color, int a4);
};
extern T49B660* g_object_manager_66db74;

extern int g_7407a8;
extern int g_7407a0;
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
extern float g_61c584;
extern float g_61c598;              // 1.0f
extern float g_61c588;              // 0.5f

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
extern int g_7407ac;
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
extern unsigned char g_65e3c5;
extern unsigned char g_65e3c7;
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
// above it (frame g_65E3C4, background g_65E3C7, fill g_65E3C8).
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
                                    ((T627094Map*)owner_0c->world_8c->map_34)->ToScreen_482270(&sx, &sy, ax, ay, world_z_40, 0, 0);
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

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x52A9E0 — vtable +0x74: deselect, stop, zero hit points.
MATCH_FUNC(0x52A9E0)
void RGE_Static_Object::ZeroHp_52A9E0()
{
    if (selected_36 & 1)
        owner_0c->SelectRemove_4AD860((S622368Item*)this);
    SetSleep_52C190(0);
    hp_30 = 0;
}
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x52AD50 — true unless the state byte (+0x48) is below 3 or equal to 6.
MATCH_FUNC(0x52AD50)
bool RGE_Static_Object::M_52AD50()
{
    unsigned char c = object_state_48;
    if (c < 3 || c == 6)
        return false;
    return true;
}
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x52AF90 — detach o from this object's +0x24 attached list and clear its
// +0x20 owner link.
MATCH_FUNC(0x52AF90)
void RGE_Static_Object::Detach_52AF90(RGE_Static_Object* o)
{
    objects_24->Remove_49AE60((int)o);
    o->inside_obj_20 = 0;
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x52B400)
void RGE_Static_Object::AddWorker_52B400(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    if (worker_num_4f < 0xfa)
        worker_num_4f++;
    SetSleep_52C190(0);
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// Edge-to-edge distance to another object (footprint radii subtracted, each
// axis clamped at 0); FLT_MAX when there is none.
MATCH_FUNC(0x52B460)
float RGE_Static_Object::Dist_52B460(RGE_Static_Object* o)
{
    return Dist_52B480(o, world_x_38, world_y_3c);
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x52B820 — set the stored position (+0x38/+0x3c/+0x40) without the
// SetLocation side effects.
MATCH_FUNC(0x52B820)
void RGE_Static_Object::SetPos_52B820(float x, float y, float z)
{
    world_x_38 = x;
    world_y_3c = y;
    world_z_40 = z;
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x52BC00)
S52BC00* S52BC00::Init_52BC00()
{
    *(int*)((char*)this) = 0;
    return this;
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x52BDA0 — the unit's action/AI object (+0x6C).
MATCH_FUNC(0x52BDA0)
T52BDA0Pos* RGE_Static_Object::GetAI_52BDA0()
{
    return (T52BDA0Pos*)ai_6c;
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x52C130 — mark the map rectangle covered by the unit's footprint
// (radius +0x34/+0x38, height +0x3c) via map 0x47C740.
MATCH_FUNC(0x52C130)
void RGE_Static_Object::Set_52C130()
{
    RGE_Master_Static_Object* u = master_08;
    ((T627094Map*)owner_0c->world_8c->map_34)->Fill_47C740((int)(world_x_38 - u->radius_x_34) - 1,
        (int)(world_y_3c - u->radius_y_38) - (int)u->height_3c - 1,
        (int)(u->radius_x_34 + world_x_38), (int)(u->radius_y_38 + world_y_3c), 0);
}
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10

#define T52A460_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AE50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define T52AF50_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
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
#undef T52A460_PAD10
#undef T52AE50_PAD10
#undef T52AF50_PAD10
