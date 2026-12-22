// tu_40B6B0.cpp: TU019 of the original link order (0x40B6B0-0x40CA70), low confidence; name: placeholder.
// Classes: vt:0x61D384 nv:0x40C880
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/app/C_vt61D384.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D384.cpp
// C_vt61D384 — "ConAI" module (vtable 0x61D384, id 0x3EA): AI module base
// 0x411450 plus two build lists whose sentinels are C_vt61D380 nodes
// (+0xF4 and +0x178).
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_vt61D384.hpp"
#include "C_vt61D380.hpp"
#include "matched_mem.h"
#include <string.h>

// Build-list node accessors as 0x40C530 calls them (out-of-line getters).
class N40C530 {
public:
    virtual void Delete(int flags);
    float GetX_40A0E0();
    float GetY_40A0F0();
    float GetZ_40A100();
    float GetW_40A110();
    float GetH_40A120();
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    char pad_04[0x6c - 4];
    N40C530* next_6c;             // +0x6C
    N40C530* prev_70;             // +0x70
};

// Folded 4-byte getter / setter of +0x0C as the build-list bodies call them.
class N40C770 { public: int GetX_47DA00(); void Set_43A090(int v); };
// Folded getters the save/load bodies call on build-list nodes.
class N40BD60 { public: int Get_48F970(); int Get_47D9F0(); int GetX_47DA00(); int Get_40A310(); };
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);

extern void __cdecl sub_5F90B0(void* p);
class Td40bce0 {
public:
    void Other_40bce0();
};

#ifndef MATCHED_NATIVE
int SamePos_40B600(const C_vt61D380* a, const C_vt61D380* b);

#endif

#ifndef MATCHED_NATIVE

// 0x40B7D0 — load ctor (a1, fd): AI module base 0x411450 and the two empty
// build lists, then read the first-list count, the name, origin/size, and
// each list's nodes (name + 13 fields; new 0x40B540 node + setters, linked
// at the tail); the second list's count comes after the first list.
// The per-loop locals are block-scoped: each loop gets its own slot layout.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class N40B7D0 {
public:
    N40B7D0(float x, float y, float z, float a4, float a5, float a6, int a7, char* name);   // 0x40B540
    void SetInt_40B650(int v);
    void SetInt_40B660(int v);
    void SetInt_40B6A0(int v);
    void SetInt_5BFB20(int v);
    void SetInt_43A090(int v);
    void SetInt_40A180(int v);
    char pad_00[0x6c];
    N40B7D0* next_6c;             // +0x6C
    N40B7D0* prev_70;             // +0x70
    char pad_74[0x80 - 0x74];
};

// 0x40BCE0 — dtor: drop both build lists, then the sentinels and the base.
class B40BCE0 {
public:
    virtual void V0();
    ~B40BCE0();                   // 0x4114F0
    char pad_04[0xf0 - 4];
};
class T_40BCE0 : public B40BCE0 {
public:
    int field_f0;                 // +0xF0
    N40B6B0 list_f4;              // +0xF4
    int field_174;                // +0x174
    N40B6B0 list_178;             // +0x178

    ~T_40BCE0();
    void Clear_40C9D0();
    void Clear_40CA20();
};

// 0x40C240 — load a construction plan text file: reset origin/size, drop both
// lists, then add one first-list node per "%f %f %f %f %f %f %d %s" line that
// isn't a "//" comment and isn't at a known position; .tmp plans get deleted.
class N40C240 {
public:
    N40C240(float x, float y, float z, float a4, float a5, float a6, int a7, char* name);   // 0x40B540
    char pad_00[0x80];
};
typedef void (__cdecl* FnLog_40C240)(C_vt61D384* m, char* fmt, char* a);
typedef void (__cdecl* FnLog2_40C240)(C_vt61D384* m, char* fmt);
extern "C" void __cdecl Log_40C240(C_vt61D384* m, char* fmt, ...);   // 0x411630
extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);       // strncpy
extern "C" int __cdecl sub_5FCE14(char* buf, char* fmt, char* a);     // sprintf
extern "C" void* __cdecl sub_5FCE01(char* path, char* mode);          // fopen
extern "C" char* __cdecl sub_5FCD8A(char* buf, int n, void* f);       // fgets
extern "C" int __cdecl sub_5FCD56(char* s, char* fmt, ...);           // sscanf
typedef int (__cdecl* FnScan2_40C240)(char* s, char* fmt, char* a, char* b);
typedef int (__cdecl* FnScan8_40C240)(char* s, char* fmt, float* a, float* b, float* c,
                                      float* d, float* e, float* f, int* g, char* h);
extern "C" int __cdecl sub_5FCD00(void* f);                           // fclose
extern "C" char* __cdecl sub_5FCC80(char* s, char* sub);              // strstr
extern "C" int __cdecl sub_5FCC68(char* path);                        // remove
#endif

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
#include "C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "C_vt61D704.hpp"
#include "C_vt61D6C8.hpp"
#include "C_vt61CE24.hpp"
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

// 0x408C20 — one-argument call on the field at +0x130, zero when null.
class Tc4060B0 {
public:
    int HasActionType_4060B0(int a1);
};

// 0x408830 — conditional call on the object referenced at +0x130.
class T405F00 {
public:
    void Prepend_405F00(int a1);     // unresolved callee at 0x405F00
};

// 0x408880 — conditional call on the object referenced at +0x130.
class T405F50 {
public:
    void Append_405F50(int a1);     // unresolved callee at 0x405F50
};

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
#endif

#ifndef MATCHED_NATIVE
// 0x407DC0 — unit destructor body: delete the +0x130 action list, then the
// base 0x48C1F0. Real C++ dtor (EH state 0), named by class suffix.
class L407DC0 {
public:
    virtual ~L407DC0();
};
class B407DC0 {
public:
    ~B407DC0();                   // 0x48C1F0
    virtual void V0();
};
class T_407DC0 : public B407DC0 {
public:
    ~T_407DC0();
    char pad_04[0x130 - 4];
    L407DC0* list_130;            // +0x130
};
#endif

extern float g_6611fc;

// 0x408770 — vtable +0x30C: look up object type id in the unit's owner list
// (field_08 +0x474400); if the +0x130 list doesn't hold its class yet, add it
// and hand the new entry to slot +0x318.
class T408770Type {
public:
    char pad_00[6];
    short field_06;               // +0x06
};
class T408770Types {
public:
    T408770Type* Find_474400(short id);
};
class T408770List {
public:
    virtual void s00(); virtual void s04();
    virtual void* Add_08(T408770Type* t, int a, float b, float c, float d); // +0x08
    int Find_4060B0(int a1);
};

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
#include "ui/C_vt621200.hpp"   // folded: T48D580Type, T48CB20Proto, T48F990Master, T4087D0Types

// 0x408A00 — vtable +0x164: is the unit idle? With a resolved target (+0x78)
// its +0x33C must be -1; else the current action's state (+0x0C) is one of
// 0/1/2/3/13/14, or it is a targetless type 107 action at time -1.
struct T408A00Unit {
    char pad_00[0x33c];
    int field_33c;
};
#include "engine-late/C_vt62D238.hpp"   // folded: T408A00World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T4926B0World
struct T408A00Owner {
    char pad_00[0x8c];
    RGE_Game_World* world_8c;
};
// 0x408A90 — vtable +0xD8: forward to slot +0x4C of the +0x130 list's current
// entry, zero when there is none.
class T408A90Entry {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual RGE_Static_Object* V4C();    // +0x4C (the action's target: RGE_Action::Target_409E20)
};
class T408A90List {
public:
    T408A90Entry* CurrentAction_406170();
};

// 0x408B90 — vtable +0x150: the current entry's +0x0C byte when the +0x130
// list has one, else 0.
struct T408B90Entry {
    char pad_00[0xc];
    unsigned char byte_0c;        // +0x0C
};

#ifndef MATCHED_NATIVE
// Actions queued by 0x408200 (both 0x44 bytes): 0x407460 move to an object,
// 0x4073F0 move to a point.
class N61CE24MoveObj {
public:
    N61CE24MoveObj(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4);
    char pad_00[0x44];
};
class N61CE24MovePt {
public:
    N61CE24MovePt(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
#endif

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

struct T4080A0Diplo {
    char pad_00[0x70];
    float f70;                    // +0x70
};
struct T4080A0Task {
    char pad_00[6];
    short type_06;                // +0x06
    char pad_08[0x24 - 8];
    float f24;                    // +0x24
};

#ifndef MATCHED_NATIVE
// 0x407AA0 — unit constructor: base 0x48BF30(a1..a5, 0), vtable 0x61CE24,
// and with a6 != 0 the 0x407E80 setup (a1..a5). Real C++ ctor (EH state 0).
class B407AA0 {
public:
    B407AA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x48BF30
    ~B407AA0();
    virtual void V0();
};
class T_407AA0 : public B407AA0 {
public:
    T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6);
    int M_407E80(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
extern double g_621d30;
extern float g_62117c;

// 0x48C430 — vtable load slot (base load of the 0x48C860 save): reset via
// 0x492340, base load 0x41A280, +0x4E = 0x1E, the movement fields, the +0x108
// path chain (each node new'd and loaded through 0x4A6C90, linked in front),
// the +0x10C path and +0x110 mover (presence flags, version >= 10.1), the
// three vectors, +0x114, the +0xD8 record array (grown by 0x48E4F0) and the
// version-gated +0x118/+0x11C/+0x128 fields. Returns 0 when an allocation fails.
struct T48C860Vec {
    float x, y, z;
    T48C860Vec() : x(0), y(0), z(0) {}
};
class T48C860Path {
public:
    char pad_00[4];
    T48C860Path* next_04;         // +0x04
    char pad_08[0x34 - 8];
    T48C860Path();                // 0x4A6930
    void Load_4A6C90(int fd);
    void Save_4A6BF0(void* fd);
};
class T48C860Mover {
public:
    T48C860Vec vel;               // +0x00
    T48C860Vec acc;               // +0x0C
    T48C860Mover();               // 0x4A68A0
};

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;

// 0x48CC70 — vtable +0x2F0: turn toward a unit / point. True when already
// facing it (delta within [c5a4, c588]). With no turn rate (type +0xD0) snap
// to it; else turn one facing step per rate interval of world time.
// Remaining diff (x87 scheduling only): snap path, the original stores +0xB8
// after the < 0 compare (fcom; fst) with no fxch; step path, it computes the
// step once before the d < 0 branch (fsubr/fadd [+0xB8]) and hoists the
// fld +0xB8 shared by the wrap arms. Tried: a double step local, a float
// temp for the snap value, field = field + c / c + field forms.
// W6-3: `double d` fixes the snap-path fxch and the step block shape but turns
// every d compare into `fcom qword` (original: dword), so d is a float the
// original keeps on the x87 stack; (c / n) * d order, float-global compares
// and a double step local before the branch did not close it either.
// W8 (float d): (c/n)*d, a separate d2 for the second Diff, a ternary
// `angle = d < 0 ? angle - c/n : angle + c/n` keep the fxch and the per-arm
// step; float/double step locals spill d to memory. Park.
struct T48CC70Gfx { char pad_00[0x60]; short field_60; };
struct T48CC70Type { char pad_00[0xd0]; float rate_d0; };
struct T48CC70Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
extern float g_61c588;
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

// 0x48D580 — vtable +0x134: can this unit stand at (x, y)? The tile must be
// on the map and visible to the owner; then scan the obstruction map with
// the unit's radius (type +0x34), ignoring the unit itself.
// Remaining diff: the original loads the colour index (type +0x6E) before the
// owner chain +0x0C->+0x8C->+0x60; ours loads the chain first. Tried: a local
// int/short index, *(i + tab), an inline Get(i) on the table holder, an inline
// index getter on the type.
// Sweep 2: caching the player (`pl`) gives the original's registers (index in
// edx, chain in eax; 28 -> 24 diff lines) but VC6 then interleaves the two
// load chains; idx-first locals, inline Get on the owner, idx[tab], byte-
// offset forms and a cached type local do not separate them.
// W8 sched.sh: table chain prio 72 > index chain 70 (one load longer), so any
// source shape with the same IL loads the chain first; inline TabAt(idx, owner)
// is worse. Recommend park.
struct T48D580Owner { char pad_00[0x8c]; RGE_Game_World* f8c; };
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
struct T48DC00Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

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

class T48DA30Zone {
public:
    unsigned char Get_5EC090(int x, int y);
    int Check_5EC0B0(int x0, int y0, int x1, int y1, int a5, int a6);
};
class T48DA30Zones {
public:
    void Make_5EC5D0(void* p, int a2, int* out);
    T48DA30Zone* Get_5EC6E0(int id);
};
struct T48DA30Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct T48DA30Out { int f0; int f4; };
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
struct T48E120Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
class T48E6A0Pts {
public:
    float Dist_4A71D0(Vector3 p);
};
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.
#ifndef MATCHED_NATIVE
class T48E5C0Pts {
public:
    void Copy_4A72F0(T48D8D0Pts* dst);
};
#endif

// 0x48E9F0 — vtable +0x210: world time at the end of the path (sum over all
// path nodes' point coordinates, plus +0x114).
struct T48E9F0Node {
    char pad_00[4];
    T48E9F0Node* next_04;         // +0x04
    char pad_08[0x10 - 8];
    class T48E9F0Pts* pts_10;     // +0x10
    int id_14;                    // +0x14
};
class T48E9F0Pts {
public:
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
};
struct T48E9F0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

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
class T48EAE0Path {               // 0x34 bytes
public:
    T48EAE0Path();                // 0x4A6930
    char pad_00[4];
    int f04;                      // +0x04
    int f08;                      // +0x08
    int mode_0c;                  // +0x0C
    T48EAE0Pts* pts_10;           // +0x10
    char pad_14[4];
    int f18;                      // +0x18
    int state_1c;                 // +0x1C
    int f20;                      // +0x20
    int f24;                      // +0x24
    char pad_28[0x34 - 0x28];
    void Reset_4A6990();
    void Set_4A6AC0(T48EAE0Pts* p, int a5, int a1);
    void Set_4A6B10(T48EAE0Pts* p);
    void M_4A6B50(int a, int b);
};
extern unsigned int g_6219a8;
extern unsigned int g_6219ac;
#endif
// x87 shape: `double dz` keeps d.z on the stack for the first length, an
// inline Z() accessor called twice gives the second square from the stack,
// and the GetAt index in a named local fixes the scratch-register rotation.
static inline float Z_48EAE0(const Vector3& v) { return v.z; }

// 0x48F230..0x48F3C0 — vtable +0x260..+0x26C: get/set the position and
// velocity of the +0x110 movement record (allocated on the first non-zero).
class T48F490Path {
public:
    float f[6];
    T48F490Path();                // 0x4A68A0
};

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
struct T48F990Obj {               // object found by the obstruction scan
    char pad_00[4];
    int id_04;                    // +0x04
    RGE_Master_Static_Object* master_08;     // +0x08
};
struct T48F990Hit { char pad_00[8]; T48F990Obj* obj_08; };
class T48F990Quad {
public:
    unsigned char FindPath_483F00(T48EAE0Pts* path, float sx, float sy, float gx, float gy,
                                  float r1, float r2, int unused, int nblk, int* blk);
};
class T48F990Quads {
public:
    T48F990Quad* GetQuadtree_487370(RGE_Master_Static_Object* m);
};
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
struct V48F990 : Vector3 {
    V48F990() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
#undef P48
#undef OW48
#undef CLS48
#endif

#ifndef MATCHED_NATIVE
// 0x4915B0 — push the candidate position *pos out of every unit found by the
// last obstruction scan (g_66e380[0..g_66e3f4)) along the line from the
// unit's position (+0xE4); returns the number of pushes (*pos updated when > 0).
struct T4915B0Node { char pad_00[4]; int id_04; };
struct T4915B0Hit { char pad_00[8]; T4915B0Node* node_08; };
#endif

// Unit type at [this+0x08]: slot +0x58 gives the turn rate.
class T491AA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15();
    virtual float TurnRate();              // +0x58
};

// 0x491CA0 — vtable +0x2B8: movement record speed (+0x08) scaled by the unit
// type's slot +0x48 over slot +0x4C; 0 without a record.
class T491CA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11();
    virtual float V48();          // +0x48
    virtual float V4C();          // +0x4C
};

// Unit type at [this+0x08]: slots +0x40/+0x44 give the min/max speed on a
// terrain id.
class T491CF0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual float MinSpeed(int terrain);   // +0x40
    virtual float MaxSpeed(int terrain);   // +0x44
};

// Distance from the unit to a point (0x52B510) and the map size behind the
// owner (+0x0C -> +0x8C world -> +0x34 map).
struct T4926B0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
class T4926B0Proto {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20();
    virtual char Blocked_24(int owner, float x, float y, float z, int a5, int a6, int a7,
                            int a8, int a9, int a10, RGE_Action_Object* u, int a12);
};

class S57SetBulk {
public:
    void SetInt_573F50(int v);
};

// 0x53CC50 — thiscall forwarder to 0x52AC50.
class T52AC50 {
public:
    void Other_52AC50(int a1);
};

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

// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).
#ifndef MATCHED_NATIVE
class B53CBC0 {
public:
    B53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B53CBC0();
    virtual void V0();
    void Init_526E10(int a1, int a2, int a3, int a4, int a5);
};
class T_53CBC0 : public B53CBC0 {
public:
    T_53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);
};
#endif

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

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40B6B0)
T_40B6B0::T_40B6B0(int a1, int a2)
    : B40B6B0((char*)0x64d250, 0x3ea, a2, a1), field_f0(0), field_174(0)
{
    field_2fc = -1.0f;
    field_300 = -1.0f;
    field_304 = -1.0f;
    field_308 = -1;
    field_30c = -1;
    field_310 = 0;
    list_178.next_6c = &list_178;
    list_178.prev_70 = &list_178;
    vtbl_00 = (void*)0x61d384;
    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    strcpy(name_1f8, g_str_empty_662BE0);
}
#endif

MATCH_FUNC(0x40B7B0)
C_vt61D384* C_vt61D384::D_40B7B0(int flags)
{
    ((Td40bce0*)this)->Other_40bce0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40B7D0)
T_40B7D0::T_40B7D0(int a1, int fd)
    : B40B6B0((char*)0x64d250, 0x3ea, a1, 0), field_f0(0), field_174(0)
{
    int len;
    int i;
    char name[0x104];

    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    field_2fc = -1.0f;
    field_300 = -1.0f;
    field_304 = -1.0f;
    field_308 = -1;
    field_30c = -1;
    field_310 = 0;
    vtbl_00 = (void*)0x61d384;
    list_178.next_6c = &list_178;
    list_178.prev_70 = &list_178;
    sub_4BE980(fd, &field_f0, 4);
    sub_4BE980(fd, &len, 4);
    sub_4BE980(fd, name_1f8, len);
    name_1f8[len] = 0;
    sub_4BE980(fd, &field_2fc, 4);
    sub_4BE980(fd, &field_300, 4);
    sub_4BE980(fd, &field_304, 4);
    sub_4BE980(fd, &field_308, 4);
    sub_4BE980(fd, &field_30c, 4);
    for (i = 0; i < field_f0; i++) {
        int type, f9f0, id;
        float x, y, z, w, h, d;
        int f140, f650, f660, f6a0;
        N40B7D0* n;
        sub_4BE980(fd, &len, 4);
        sub_4BE980(fd, name, len);
        name[len] = 0;
        sub_4BE980(fd, &type, 4);
        sub_4BE980(fd, &f9f0, 4);
        sub_4BE980(fd, &id, 4);
        sub_4BE980(fd, &x, 4);
        sub_4BE980(fd, &y, 4);
        sub_4BE980(fd, &z, 4);
        sub_4BE980(fd, &w, 4);
        sub_4BE980(fd, &h, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &f140, 4);
        sub_4BE980(fd, &f650, 4);
        sub_4BE980(fd, &f660, 4);
        sub_4BE980(fd, &f6a0, 4);
        n = new N40B7D0(x, y, z, w, h, d, type, name);
        n->SetInt_40B650(f650);
        n->SetInt_40B660(f660);
        n->SetInt_40B6A0(f6a0);
        n->SetInt_5BFB20(f9f0);
        n->SetInt_43A090(id);
        n->SetInt_40A180(f140);
        n->next_6c = (N40B7D0*)&list_f4;
        n->prev_70 = (N40B7D0*)list_f4.prev_70;
        n->prev_70->next_6c = n;
        list_f4.prev_70 = (N40B6B0*)n;
    }
    sub_4BE980(fd, &field_174, 4);
    for (i = 0; i < field_174; i++) {
        int type, f9f0, id;
        float x, y, z, w, h, d;
        int f140, f650, f660, f6a0;
        N40B7D0* n;
        sub_4BE980(fd, &len, 4);
        sub_4BE980(fd, name, len);
        name[len] = 0;
        sub_4BE980(fd, &type, 4);
        sub_4BE980(fd, &f9f0, 4);
        sub_4BE980(fd, &id, 4);
        sub_4BE980(fd, &x, 4);
        sub_4BE980(fd, &y, 4);
        sub_4BE980(fd, &z, 4);
        sub_4BE980(fd, &w, 4);
        sub_4BE980(fd, &h, 4);
        sub_4BE980(fd, &d, 4);
        sub_4BE980(fd, &f140, 4);
        sub_4BE980(fd, &f650, 4);
        sub_4BE980(fd, &f660, 4);
        sub_4BE980(fd, &f6a0, 4);
        n = new N40B7D0(x, y, z, w, h, d, type, name);
        n->SetInt_40B650(f650);
        n->SetInt_40B660(f660);
        n->SetInt_40B6A0(f6a0);
        n->SetInt_5BFB20(f9f0);
        n->SetInt_43A090(id);
        n->SetInt_40A180(f140);
        n->next_6c = (N40B7D0*)&list_178;
        n->prev_70 = (N40B7D0*)list_178.prev_70;
        n->prev_70->next_6c = n;
        list_178.prev_70 = (N40B6B0*)n;
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40BCE0)
T_40BCE0::~T_40BCE0()
{
    if (field_f0 > 0)
        Clear_40C9D0();
    Clear_40CA20();
}
#endif

#ifndef MATCHED_NATIVE
// 0x40BD60 — save: count, name, origin/size, then both build lists node by node.
MATCH_FUNC(0x40BD60)
int C_vt61D384::Save_40BD60(int fd)
{
    char buf[0x104];
    int iv;
    int jv;
    C_vt61D380* n;
    sub_4BEBD0(fd, &count_f0, 4);
    strcpy(buf, name_1f8);
    iv = strlen(buf);
    sub_4BEBD0(fd, &iv, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    sub_4BEBD0(fd, &off_2fc, 4);
    sub_4BEBD0(fd, &off_300, 4);
    sub_4BEBD0(fd, &off_304, 4);
    sub_4BEBD0(fd, &width_308, 4);
    sub_4BEBD0(fd, &height_30c, 4);
    for (n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        float fv;
        strcpy(buf, n->Name_40A0D0());
        iv = strlen(buf);
        sub_4BEBD0(fd, &iv, 4);
        sub_4BEBD0(fd, buf, iv);
        iv = ((N40BD60*)n)->Get_48F970();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->Get_47D9F0();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->GetX_47DA00();
        sub_4BEBD0(fd, &iv, 4);
        fv = n->Get_40A0E0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A0F0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A100();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A110();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A120();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A130();
        sub_4BEBD0(fd, &fv, 4);
        jv = n->Get_40A140();
        sub_4BEBD0(fd, &jv, 4);
        jv = ((N40BD60*)n)->Get_40A310();
        sub_4BEBD0(fd, &jv, 4);
        jv = n->Get_40B630();
        sub_4BEBD0(fd, &jv, 4);
        iv = n->Get_40B640();
        sub_4BEBD0(fd, &iv, 4);
    }
    sub_4BEBD0(fd, &count_174, 4);
    for (n = list_178.next_6c; n != &list_178 && n; n = n->next_6c) {
        float fv;
        strcpy(buf, n->Name_40A0D0());
        iv = strlen(buf);
        sub_4BEBD0(fd, &iv, 4);
        sub_4BEBD0(fd, buf, iv);
        iv = ((N40BD60*)n)->Get_48F970();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->Get_47D9F0();
        sub_4BEBD0(fd, &iv, 4);
        iv = ((N40BD60*)n)->GetX_47DA00();
        sub_4BEBD0(fd, &iv, 4);
        fv = n->Get_40A0E0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A0F0();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A100();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A110();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A120();
        sub_4BEBD0(fd, &fv, 4);
        fv = n->Get_40A130();
        sub_4BEBD0(fd, &fv, 4);
        jv = n->Get_40A140();
        sub_4BEBD0(fd, &jv, 4);
        jv = ((N40BD60*)n)->Get_40A310();
        sub_4BEBD0(fd, &jv, 4);
        jv = n->Get_40B630();
        sub_4BEBD0(fd, &jv, 4);
        iv = n->Get_40B640();
        sub_4BEBD0(fd, &iv, 4);
    }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40C240)
int C_vt61D384::Load_40C240(char* name, int w, int h, float dx, float dy, float dz)
{
    Shift_40C530(w, h, dx, dy, dz);
    if (count_f0 > 0)
        Clear_40C9D0();
    Clear_40CA20();
    sub_5FCB40(name_1f8, name, 0x3f);
    if (strcmp(name_1f8, (char*)0x64d2e4) != 0 && name_1f8[0] != 0) {
        char c2, c1;
        float y, x, z;
        int d;
        float a4, a5, a6;
        char nm[64];
        char line[0x100];
        ((FnLog_40C240)Log_40C240)(this, (char*)0x64d2bc, name);
        sub_5FCE14(line, (char*)0x64d2b8, name_1f8);
        void* f = sub_5FCE01(line, (char*)0x64d2b4);
        if (f == 0)
            return 0;
        while (sub_5FCD8A(line, 0x100, f)) {
            ((FnScan2_40C240)sub_5FCD56)(line, (char*)0x64d2ac, &c1, &c2);
            if (c1 == '/' && c2 == '/')
                continue;
            ((FnScan8_40C240)sub_5FCD56)(line, (char*)0x64d290, &x, &y, &z, &a4, &a5, &a6, &d, nm);
            x += off_2fc;
            y += off_300;
            z += off_304;
            if (Find_40C8E0(*(int*)&x, *(int*)&y) == 0) {
                C_vt61D380* p = (C_vt61D380*)new N40C240(x, y, z, a4, a5, a6, d, nm);
                p->next_6c = &list_f4;
                p->prev_70 = list_f4.prev_70;
                p->prev_70->next_6c = p;
                list_f4.prev_70 = p;
                count_f0++;
            }
        }
        sub_5FCD00(f);
        if (sub_5FCC80(name_1f8, (char*)0x64d288))
            sub_5FCC68(name_1f8);
    } else {
        if (name_1f8[0] == 0)
            strcpy(name_1f8, (char*)0x64d280);
        ((FnLog2_40C240)Log_40C240)(this, (char*)0x64d258);
    }
    return 1;
}
#endif

MATCH_FUNC(0x40C520)
char* S40GetBulk::Get_40C520()
{
    return (char*)this + 0x1f8;
}

// New map size and origin shift: move every planned building by (dx, dy, dz)
// and drop the ones whose footprint leaves the map; bad sizes clear the list.
MATCH_FUNC(0x40C530)
void C_vt61D384::Shift_40C530(int w, int h, float dx, float dy, float dz)
{
    width_308 = w;
    height_30c = h;
    off_2fc = dx;
    off_300 = dy;
    off_304 = dz;
    if (dx > 0.0 && dy > 0.0 && w > dx && h > dy) {
        N40C530* n = (N40C530*)list_f4.next_6c;
        while (n != (N40C530*)&list_f4) {
            if (n == 0)
                break;
            n->SetX_40A150(n->GetX_40A0E0() + dx);
            n->SetY_40A160(n->GetY_40A0F0() + dy);
            n->SetZ_40A170(n->GetZ_40A100() + dz);
            if (n->GetX_40A0E0() - n->GetW_40A110() * 0.5f < 0.0f ||
                n->GetY_40A0F0() - n->GetH_40A120() * 0.5f < 0.0f ||
                n->GetW_40A110() * 0.5f + n->GetX_40A0E0() > width_308 - 1 ||
                n->GetH_40A120() * 0.5f + n->GetY_40A0F0() > height_30c - 1) {
                count_f0--;
                N40C530* next = n->next_6c;
                n->prev_70->next_6c = n->next_6c;
                n->next_6c->prev_70 = n->prev_70;
                n->Delete(1);
                n = next;
            } else
                n = n->next_6c;
        }
        return;
    }
    Clear_40C9D0();
}

#ifndef MATCHED_NATIVE
// 0x40C720 — slot: set +0x78 of the first-list node at key's position.
MATCH_FUNC(0x40C720)
void C_vt61D384::SetAt_40C720(C_vt61D380* key, int v)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (SamePos_40B600(n, key)) {
            n->SetInt_40B660(v);
            return;
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x40C770 / 0x40C7F0 — take the first-list node matching key (or at x,y):
// clear its +0x74/+0x78, return its +0x0C value after setting it to -1, and
// count +0x7C down when flag == 1; -1 when none matches.
MATCH_FUNC(0x40C770)
int C_vt61D384::Take_40C770(C_vt61D380* key, int flag)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (SamePos_40B600(n, key)) {
            n->SetInt_40B650(0);
            n->SetInt_40B660(0);
            int r = ((N40C770*)n)->GetX_47DA00();
            ((N40C770*)n)->Set_43A090(-1);
            if (flag == 1)
                n->M_40B680();
            return r;
        }
    }
    return -1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40C7F0)
int C_vt61D384::TakeAt_40C7F0(float x, float y, int flag)
{
    for (C_vt61D380* n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c) {
        if (n->Get_40A0E0() == x && n->Get_40A0F0() == y) {
            n->SetInt_40B650(0);
            n->SetInt_40B660(0);
            int r = ((N40C770*)n)->GetX_47DA00();
            ((N40C770*)n)->Set_43A090(-1);
            if (flag == 1)
                n->M_40B680();
            return r;
        }
    }
    return -1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x40C880 / 0x40C8B0 — slots: count the 0x40C8E0 node's +0x7C down / up n times.
MATCH_FUNC(0x40C880)
void C_vt61D384::Dec_40C880(int a1, int a2, int n)
{
    C_vt61D380* p = Find_40C8E0(a1, a2);
    if (p)
        for (int i = n; i > 0; i--)
            p->M_40B680();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40C8B0)
void C_vt61D384::Inc_40C8B0(int a1, int a2, int n)
{
    C_vt61D380* p = Find_40C8E0(a1, a2);
    if (p)
        for (int i = n; i > 0; i--)
            p->Inc_40B670();
}
#endif

#ifndef MATCHED_NATIVE
// 0x40C8E0 — node at (x, y) (float bits passed as ints) in the first list,
// else in the second; 0 when none.
MATCH_FUNC(0x40C8E0)
C_vt61D380* C_vt61D384::Find_40C8E0(int a1, int a2)
{
    C_vt61D380* n;
    for (n = list_f4.next_6c; n != &list_f4 && n; n = n->next_6c)
        if (n->Get_40A0E0() == *(float*)&a1 && n->Get_40A0F0() == *(float*)&a2)
            return n;
    for (n = list_178.next_6c; n != &list_178 && n; n = n->next_6c)
        if (n->Get_40A0E0() == *(float*)&a1 && n->Get_40A0F0() == *(float*)&a2)
            return n;
    return 0;
}
#endif

// 0x40C980 — second-list node at (x, y), else 0.
MATCH_FUNC(0x40C980)
N40C530* C_vt61D384::FindAt_40C980(float x, float y)
{
    for (N40C530* n = (N40C530*)list_178.next_6c; n != (N40C530*)&list_178 && n; n = n->next_6c)
        if (n->GetX_40A0E0() == x && n->GetY_40A0F0() == y)
            return n;
    return 0;
}

// 0x40C9D0 / 0x40CA20 — drop every node of the first (sentinel at +0xF4) or
// second (+0x178) build list through its virtual slot-0 delete(1), then reset
// the sentinel links and the matching length. The second body only runs when
// its +0x174 count is nonzero.
MATCH_FUNC(0x40C9D0)
void C_vt61D384::Clear_40C9D0()
{
    N40C530* n = (N40C530*)list_f4.next_6c;
    while (n != (N40C530*)&list_f4) {
        if (n == 0)
            break;
        N40C530* next = n->next_6c;
        n->Delete(1);
        n = next;
    }
    list_f4.next_6c = &list_f4;
    list_f4.prev_70 = &list_f4;
    count_f0 = 0;
}

MATCH_FUNC(0x40CA20)
void C_vt61D384::Clear_40CA20()
{
    if (count_174 != 0) {
        N40C530* n = (N40C530*)list_178.next_6c;
        while (n != (N40C530*)&list_178) {
            if (n == 0)
                break;
            N40C530* next = n->next_6c;
            n->Delete(1);
            n = next;
        }
        list_178.next_6c = &list_178;
        list_178.prev_70 = &list_178;
        count_174 = 0;
    }
}
