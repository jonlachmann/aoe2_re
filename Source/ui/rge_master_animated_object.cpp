// rge_master_animated_object.cpp: TU095 of the original link order (0x474790-0x474D10), medium confidence; name: inferred: core vt:0x620D6C RGE_Master_Animated_Object.
// Classes: vt:0x620D6C nv:0x473C10; RGE_Master_Animated_Object
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/app/C_vt61DA40.cpp, Source/ui/C_cluster_473C10.cpp, Source/ui/C_vt620C7C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_cluster_473C10.cpp
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt621028.hpp"   // type 60 (and type 50 RGE_Master_Combat_Object)

// Genie master object-type record loaders (DAT unit-type chain), cluster
// C_cluster_473C10. Each derived Load_ calls its base loader, then sets the
// type byte (+4) and reads its own fields from fd via sub_4BE980; fields are
// gated on the data version float g_6611fc. Type 20 = 0x4749E0, type 10 =
// 0x4781E0 (S4781E0, below). Callers: load ctors 0x474D10 / 0x476D20 /
// 0x597CE0.

void __cdecl sub_4BE980(int fd, void* buf, int n);
extern int __cdecl sub_5FE1FC(void* f, char* fmt, ...);    // fscanf
typedef int (__cdecl* TMasterScanF1)(void* f, char* fmt, float* a);
typedef int (__cdecl* TMasterScan8)(void* f, char* fmt, short*, short*, float*, short*, short*, short*, float*, short*);
typedef int (__cdecl* TMasterScan8b)(void* f, char* fmt, float*, float*, short*, short*, short*, short*, short*, short*);
typedef int (__cdecl* TMasterScan2)(void* f, char* fmt, short*, short*);
typedef int (__cdecl* TMasterScan18)(void* f, char* fmt, short*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, float*, float*);
typedef int (__cdecl* TMasterScan6)(void* f, char* fmt, short*, short*, short*, short*, short*, float*);
#include "matched_mem.h"
extern float g_6611fc;
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_vt621200.hpp"       // type-10 base record (vtable 0x621200)

// Type 30 (moving) = RGE_Master_Moving_Object (ui/C_vt621110.hpp), type 40 (action) =
// RGE_Master_Action_Object (ui/C_vt620C7C.hpp, with its action list TMasterActList).

#ifndef MATCHED_NATIVE
// The chain's constructors, written as real C++ constructors so VC6 emits the
// EH frame (base subobject = state 0). Each takes (src, copy) or
// (fd, tbl2, tbl3, load): base ctor with 0, the literal vtable store, then the
// level's Copy_/Load_ when the flag is set. The base classes forward to the
// parent level's ctor; their dtors are empty stand-ins for the unwind path.
// Copy ctors: 10 0x477DA0, 20 0x474790, 25 0x4766F0, 30 0x477240,
// 40 0x473C10, 50 0x474D10, 60 0x476B30, 70 0x5979C0, 80 0x596130.
// Load ctors: 10 0x477DF0, 20 0x474840, 30 0x4772F0, 40 0x473CD0,
// 50 0x474D90, 60 0x476BB0.
class TMasterCtorCalls {
public:
    void CopyCtor10(void* src, int copy);
    void CopyCtor20(void* src, int copy);
    void CopyCtor30(void* src, int copy);
    void CopyCtor40(void* src, int copy);
    void CopyCtor50(void* src, int copy);
    void LoadCtor10(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor20(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor30(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor40(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor50(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
TMASTER_COPY_BASE(TMasterCopyBase10, CopyCtor10)
TMASTER_COPY_BASE(TMasterCopyBase20, CopyCtor20)
TMASTER_COPY_BASE(TMasterCopyBase30, CopyCtor30)
TMASTER_COPY_BASE(TMasterCopyBase40, CopyCtor40)
TMASTER_COPY_BASE(TMasterCopyBase50, CopyCtor50)
TMASTER_LOAD_BASE(TMasterLoadBase10, LoadCtor10)
TMASTER_LOAD_BASE(TMasterLoadBase20, LoadCtor20)
TMASTER_LOAD_BASE(TMasterLoadBase30, LoadCtor30)
TMASTER_LOAD_BASE(TMasterLoadBase40, LoadCtor40)
TMASTER_LOAD_BASE(TMasterLoadBase50, LoadCtor50)

class TMasterCopy20_474790 : public TMasterCopyBase10 {
public:
    TMasterCopy20_474790(void* src, int copy);
    char body_[0xc8];      // EBO: the empty base adds nothing
};
class TMasterLoad20_474840 : public TMasterLoadBase10 {
public:
    TMasterLoad20_474840(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};

// Text-read ctors (f, a2, a3, a4, read): 10 0x477E20, 20 0x4748B0,
// 25 0x4767E0, 30 0x477380, 40 0x473D40, 50 0x474E00, 60 0x476C20.
// Table-load ctors (fd, tbl, a3, a4, load): 10 0x477E60, 20 0x474930,
// 25 0x476860, 30 0x477420, 40 0x473DC0, 50 0x474E80, 60 0x476CA0.
class TMasterCtorCalls4 {
public:
    void ReadCtor10(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor20(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor30(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor40(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor50(void* f, int a2, int a3, int a4, int rd);
    void TblCtor10(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor20(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor30(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor40(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor50(int fd, void** tbl, int a3, int a4, int ld);
};
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
TMASTER_READ_BASE(TMasterReadBase10, ReadCtor10)
TMASTER_READ_BASE(TMasterReadBase20, ReadCtor20)
TMASTER_READ_BASE(TMasterReadBase30, ReadCtor30)
TMASTER_READ_BASE(TMasterReadBase40, ReadCtor40)
TMASTER_READ_BASE(TMasterReadBase50, ReadCtor50)
TMASTER_TBL_BASE(TMasterTblBase10, TblCtor10)
TMASTER_TBL_BASE(TMasterTblBase20, TblCtor20)
TMASTER_TBL_BASE(TMasterTblBase30, TblCtor30)
TMASTER_TBL_BASE(TMasterTblBase40, TblCtor40)
TMASTER_TBL_BASE(TMasterTblBase50, TblCtor50)
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
TMASTER_READ_CTOR(TMasterRead40_473D40, TMasterReadBase30)
TMASTER_TBL_CTOR(TMasterTbl40_473DC0, TMasterTblBase30)
TMASTER_READ_CTOR(TMasterRead20_4748B0, TMasterReadBase10)
TMASTER_TBL_CTOR(TMasterTbl20_474930, TMasterTblBase10)
TMASTER_READ_CTOR(TMasterRead50_474E00, TMasterReadBase40)
TMASTER_TBL_CTOR(TMasterTbl50_474E80, TMasterTblBase40)
TMASTER_READ_CTOR(TMasterRead25_4767E0, TMasterReadBase20)
TMASTER_TBL_CTOR(TMasterTbl25_476860, TMasterTblBase20)
TMASTER_READ_CTOR(TMasterRead60_476C20, TMasterReadBase50)
TMASTER_TBL_CTOR(TMasterTbl60_476CA0, TMasterTblBase50)
TMASTER_READ_CTOR(TMasterRead30_477380, TMasterReadBase20)
TMASTER_TBL_CTOR(TMasterTbl30_477420, TMasterTblBase20)
#endif

// 0x474050 — text-read the type-40 (action) record after the type-30 read;
// the action list comes from the world table, +0xfc = first entry with +4 set.
#include "sim/S589AF0.hpp"   // the action list's entries (RGE task)

#ifndef MATCHED_NATIVE
// 0x475980 — type-50 dtor body (vtable 0x620E50): free the two attack arrays,
// then run the type-40 dtor body 0x474250.
#include "types/ui/TMasterDtorCalls.h"

// 0x475E70 — type-50 slot +0x0C: add v to the attribute selected by the low
// byte of id (6 +0xD0, 10 +0x140, 11 +0x146, 12 +0x134, 15 +0x120, 16 +0x144,
// 18 sets +0x130, 20 +0x158, 22 +0x138); ids 8/9 add the low byte of (int)v to
// the attack/armour entry whose class is the next byte. Other ids go to the
// type-40 slot 0x474550 (RGE_Master_Action_Object::Add_474550).

#endif

// 0x476450 — save the type-50 record after the type-40 save 0x474610; the
// +0x11C object is saved as its +0x72 id (-1 when absent).
struct TMasterId72 {
    char pad_00[0x72];
    short id_72;                  // +0x72
};

#ifndef MATCHED_NATIVE
// 0x4769B0 / 0x476A90 — type-25 master record factory and clone.
// The returned pool object is a vtable-0x6205D0 unit; slot +0x2EC (index 187)
// takes the type record, world, x, y, a5 and the target as stack args.

#endif

#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

// 0x4788C0 — text-read the type-10 base record from the DAT text dump f
// (fscanf). Short temporaries narrow into the byte fields; the index shorts
// resolve through tbl2/tbl3 (negative -> NULL); zero fb8/fbc/fc0 default to
// f34/f38/f3c; a non-empty name is copied into buf8 via 0x499C40.
typedef int (__cdecl* TMasterScan53)(void* f, char* fmt, char*,
    short*, short*, short*, short*, short*, short*, short*, short*, short*, float*, short*,
    float*, float*, float*, short*, short*, short*, short*, short*, short*, short*, short*,
    short*, short*, short*, float*, float*, short*, short*, short*, short*, short*, short*,
    float*, float*, short*, short*, short*, short*, short*, short*, int*, int*, int*,
    short*, short*, short*, short*, short*, float*, float*, float*);
typedef int (__cdecl* TMasterScan3m)(void* f, char* fmt, short*, float*, short*);
typedef int (__cdecl* TMasterScan1)(void* f, char* fmt, short*);
typedef int (__cdecl* TMasterScan3)(void* f, char* fmt, short*, short*, short*);
typedef int (__cdecl* TMasterScan8s)(void* f, char* fmt, short*, short*, short*, short*, short*, short*, short*, short*);

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f

#include <string.h>

#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_TBL_CTOR

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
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

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;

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
extern T48D550Map* g_object_manager_66db74;

extern int g_66dfd4;
extern int g_66e3f4;
extern void* g_66e380[];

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

#include "sim/C_vt627844.hpp"

#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites

class TRIBE_Combat_Object;

#include "sim/C_vt627094.hpp"

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).

#undef UNIT
#undef OWNER
#undef P48
#undef OW48
#undef CLS48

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

#undef V41A210_S8

// ---- from Source/ui/C_vt620C7C.cpp
#include "ui/C_vt621200.hpp"
#include "C_vt620E50.hpp"
#include "C_vt621028.hpp"
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt620C7C.hpp"
#include "C_cluster_51FB60.hpp"

#include "ui/S47GetBulk.hpp"

// sub_474400 (VA 0x474400) - member getter: dword id of the object at +0xf8,
// bounded by its signed word count at +8; 0 for id -1 or out of range.
// S474400: RGE_Master_Action_Object::GetAct_474400 (ui/C_vt620C7C.hpp)

// sub_47A910 (VA 0x47A910, 0x11 bytes) - member: stores the arg byte at +0x5a
// only when the +0x5b flag byte is 0.
// S47A910: ui/C_vt620C7C.hpp

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;

#include "ui/C_vt620C7C_views.hpp"   // forwarder views shared with host/matched_pe_aliases.cpp

#include "ui/C_vt621028.hpp"

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x4771A0 — type-50 write 0x476350, then the byte at +0x16d.

// 0x477C60 — helper call then three-argument call on the subobject at +0xd0.

#include "ui/C_vt620D6C.hpp"

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();

// 0x474AC0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0xA8-byte object through its ctor 0x419FA0.
class SNew474AC0 {
public:
    SNew474AC0(RGE_Master_Animated_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xa8 - 4];
};

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

#include "ui/C_vt620F40.hpp"

#include "ui/C_vt621200.hpp"

extern float g_62128c;

#include "engine-late/C_vt62D238.hpp"   // folded: S47A080World, T47AC40World
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

class T47AC40List {
public:
    void* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                     int a10, int a11, int a12, int a13);
};
extern T47AC40List* g_7407b0;
extern int g_7407a8;

extern double g_61c690;
extern double g_61c948;

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474790 — type-20 copy ctor (vtable 0x620D6C).
MATCH_FUNC(0x474790)
TMasterCopy20_474790::TMasterCopy20_474790(void* src, int copy) : TMasterCopyBase10(src)
{
    *(int*)this = 0x620d6c;
    if (copy)
        ((RGE_Master_Animated_Object*)this)->Copy_4749B0((RGE_Master_Animated_Object*)src);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x4747F0)
float RGE_Action_Object::Get_4747F0(int unused)
{
    (void)unused;
    return g_61c584;
}

MATCH_FUNC(0x474800)
float RGE_Action_Object::Get_474800()
{
    return g_61c584;
}

MATCH_FUNC(0x474810)
float RGE_Animated_Object::Get_474810()
{
    return g_61dd2c;
}

MATCH_FUNC(0x474820)
RGE_Master_Animated_Object* RGE_Master_Animated_Object::D_474820(int flags)
{
    (this)->Dtor_474AB0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474840 — type-20 load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474840)
TMasterLoad20_474840::TMasterLoad20_474840(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
    : TMasterLoadBase10(fd, tbl2, tbl3)
{
    *(int*)this = 0x620d6c;
    if (load)
        ((RGE_Master_Animated_Object*)this)->Load_4749E0(fd, tbl2, tbl3);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x4748B0 — type-20 text-read ctor (vtable 0x620D6C).
MATCH_FUNC(0x4748B0)
TMasterRead20_4748B0::TMasterRead20_4748B0(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase10(f, a2, a3, a4)
{
    *(int*)this = 0x620d6c;
    if (rd)
        ((RGE_Master_Animated_Object*)this)->Read_474A20(f, a2, a3, a4);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474930 — type-20 table-load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474930)
TMasterTbl20_474930::TMasterTbl20_474930(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase10(fd, tbl, a3, a4)
{
    *(int*)this = 0x620d6c;
    if (ld)
        ((RGE_Master_Animated_Object*)this)->Load_474A70(fd, tbl, a3, a4);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x4749B0 — copy the type-20 record: base copy, then the float at +0xc4.
MATCH_FUNC(0x4749B0)
int RGE_Master_Animated_Object::Copy_4749B0(RGE_Master_Animated_Object* src)
{
    Copy_477EA0(src);
    type = 20;
    speed = src->speed;
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x4749E0 — load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x4749E0)
int RGE_Master_Animated_Object::Load_4749E0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
    Load_4781E0(fd, tbl2, tbl3);
    type = 20;
    sub_4BE980(fd, &speed, 4);
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474A20 — text-read the type-20 record: base read, then the float at +0xc4.
MATCH_FUNC(0x474A20)
int RGE_Master_Animated_Object::Read_474A20(void* f, int a2, int a3, int a4)
{
    Read_4788C0(f, a2, a3, a4);
    type = 20;
    ((TMasterScanF1)sub_5FE1FC)(f, g_str_f_652DA8, &speed);
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474A70 — table-load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x474A70)
int RGE_Master_Animated_Object::Load_474A70(int fd, void** tbl, int a3, int a4)
{
    Load_478DD0(fd, tbl, a3, a4);
    type = 20;
    sub_4BE980(fd, &speed, 4);
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x474AB0)
void RGE_Master_Animated_Object::Dtor_474AB0()
{
    *(void**)this = (void*)0x620D6C;
    sub_4791D0();
}

MATCH_FUNC(0x474AC0)
void* RGE_Master_Animated_Object::Make_474AC0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew474AC0(this, arg, a2, a3, a4, 1);
}

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474B90 — clone: new 0xC8-byte type-20 record copied from this.
MATCH_FUNC(0x474B90)
RGE_Master_Animated_Object* RGE_Master_Animated_Object::Clone_474B90()
{
#ifndef MATCHED_NATIVE
    return (RGE_Master_Animated_Object*)new TMasterCopy20_474790(this, 1);
#else
    return 0;
#endif
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474C00 — type-20 update-from: base update 0x479350, then the float at +0xc4.
MATCH_FUNC(0x474C00)
void RGE_Master_Animated_Object::Update_474C00(RGE_Master_Animated_Object* src)
{
    Update_479350(src);
    speed = src->speed;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474C20 — attribute set: 5 sets the float at +0xc4, else the base.
MATCH_FUNC(0x474C20)
void RGE_Master_Animated_Object::Set_474C20(float v, unsigned char attr)
{
    if (attr != 5) {
        Set_479760(v, attr);
        return;
    }
    speed = v;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474C50 — attribute add: 5 adds to the float at +0xc4, else the base.
MATCH_FUNC(0x474C50)
void RGE_Master_Animated_Object::Add_474C50(float v, unsigned char attr)
{
    if (attr != 5) {
        Add_479830(v, attr);
        return;
    }
    speed = v + speed;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474C80 — attribute multiply: 5 scales the float at +0xc4, else the base.
MATCH_FUNC(0x474C80)
void RGE_Master_Animated_Object::Mul_474C80(float v, unsigned char attr)
{
    if (attr != 5) {
        Mul_479910(v, attr);
        return;
    }
    speed = v * speed;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x474CB0)
void Sb474CB0::M_474CB0(int a1)
{
    ((RGE_Master_Static_Object*)this)->Save_479A30(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

MATCH_FUNC(0x474CE0)
void Sb474CE0::M_474CE0(int a1)
{
    ((RGE_Master_Static_Object*)this)->SaveAll_479B10(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}
