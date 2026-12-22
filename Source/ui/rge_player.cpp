// rge_player.cpp: TU126 of the original link order (0x4A9FD0-0x4AF0E0), low confidence; name: inferred: core vt:0x622368 RGE_Player.
// Classes: vt:0x622368 nv:0x4ACB80 nv:0x4AC180 nv:0x4ACA10 nv:0x4AD860; RGE_Player
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4AC3E0.cpp, Source/ui/C_cluster_4ACA10.cpp, Source/ui/C_vt622368.cpp, Source/ui/S4ACC60.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4AEF90, 0x4AF020, 0x4AF060, 0x4AF0A0, 0x4AF0B0, 0x4AF0D0.

// ---- from Source/ui/C_vt622368.cpp
#include "C_vt622368.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "sim/C_vt62C1E0.hpp"
#include "ui/S4ACC84.hpp"
#include "ui/S4ACC84.hpp"
#include "sim/C_vt627094.hpp"
#include "sim/C_cluster_48F830.hpp"
#include "game/C_global_66451C.hpp"

extern float g_61c588;            // 0.5f
extern double g_6224c0;           // +0x4AB2C0 lower gate
extern double g_61c948;           // +0x4AB2C0 second gate
extern double g_6224b8;           // +0x4AB2C0/4AB660 stance gate
extern double g_6224d8;           // +0x4AB660 attribute gate
extern double g_6224c8;           // +0x4AB660 tail gate
extern float g_6224d0;           // +0x4AB660 tab gate
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern void __cdecl sub_5F90B0(void* p);

// 0x4ACB60 owner node view (shared authoritative header; body in ui/C_cluster_4ACA10.cpp).
#include "ui/S4ACB60.hpp"
// Fake vtable view for the +0x84 score subobject's slot +0xC stream hook.
class S4ACC84VT {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C(int stream);
};

// Views for 0x4AACE0's calls: the slot +0xB0 of a list item, the slot +0x20 of
// the two objects returned by the game object's +0x2C/+0x30 slots, and the
// group record returned by the world's 0x5EB0F0.
class T4AACE0Group { public: void Remove_46BE70(int id); };
class S4AACE0ObjVT {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(int v);      // +0x20
};

// 0x4BEBD0 — stream read helper (stream, dst, size).
extern void __cdecl sub_4BEBD0(int stream, void* dst, int size);
extern unsigned char g_6536d4;
extern unsigned char g_6536d5;
extern unsigned char g_6536d6;
extern int g_73e29c[];            // 4ADD70 collected-entry table

// 0x4AB240 — increment the dword at +0x10.

// 0x4AE910 — forward 1 through the object at +0x88.
class T5DDB90 {
public:
    char pad_00[0x38];            // size 0x38 (operator new push)
    int Fill_5DDB90(int a1);
    void Save_5DDAC0(int stream);  // 0x5DDAC0 (stream)
    T5DDB90(void* map, RGE_Player* parent);  // 0x5DD890 (map, parent)
    void D_5DDA80();              // 0x5DDA80
};

class Td4aab20 {
public:
    void Other_4aab20();
};
// 0x4AA600 — player constructor (world, player info, id, name, civ, full):
// mem-init +0x04/+0x08/+0x0C, the +0xAC/+0xC0 member vectors (0x4AF060(400),
// dtor 0x4AF0A0) and +0x1020/+0x1024/+0x1028, then the vtable, the group
// settings, name (0x499C40), diplomacy/stance tables, the cloned master-object
// table (slot +0x20), the three object lists + score + visible map when
// `full`, the +0x90/+0x94 helpers, the attribute copy, the start view and the
// cleared per-type counts.
class T4AA600MasterVT {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual S622368Obj* Copy_20();            // +0x20
};
class T4AA600SlotVT {
public:
    virtual void V00(); virtual void V04();
    virtual void V08(short id, void* player);  // +0x08
};
struct T4AA600Info {
    char pad_00[0x18];
    short obj_count_18;           // +0x18
    char pad_1a[2];
    T4AA600MasterVT** objs_1c;    // +0x1C
    short attr_count_20;          // +0x20
    char pad_22[2];
    float* attrs_24;              // +0x24
    unsigned char b_28;           // +0x28
    char pad_29;
    short s_2a;                   // +0x2A
    short s_2c;                   // +0x2C
};
struct T4AA600Def { char pad_00[0x20]; short attr_count_20; };
struct T4AA600World {
    char pad_00[0x34];
    S622368Map34* map_34;         // +0x34
    char pad_38[0x48 - 0x38];
    short player_count_48;        // +0x48
    char pad_4a[0x54 - 0x4a];
    T4AA600Def** defs_54;         // +0x54 (defs_54[0]->attr_count_20)
    T4AA600SlotVT* slot_58;       // +0x58
};
class T4AA600Vec_4AF060 {
public:
    char pad_00[0x14];
    T4AA600Vec_4AF060(int n);     // 0x4AF060
    ~T4AA600Vec_4AF060();         // 0x4AF0A0
};
class T4AA600List_49A160 { public: T4AA600List_49A160(int size, int grow); char pad_00[0x18]; };
class T4AA600Obj_45D960 { public: T4AA600Obj_45D960(void* p, int n); char pad_00[0x1c]; };
class T4AA600Obj_436E30 { public: T4AA600Obj_436E30(void* p); char pad_00[0x14]; };
// One field list for the player-ctor views (0x4A9FD0 load, 0x4AA600 new).
#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
extern int g_64d4cc;
extern int g_64d4f0;
extern void __cdecl sub_499C40(void** a1, char* a2);
#ifdef MATCHED_NATIVE
#include <string.h>
#else
extern "C" void* __cdecl memcpy(void* d, const void* s, unsigned int n);
extern "C" void* __cdecl memset(void* d, int c, unsigned int n);
#endif
class C_vt622368_4A9FD0 {
public:
    C622368_VIEW_FIELDS
    C_vt622368_4A9FD0(int fd, T4AA600World* world, unsigned char id);
};
extern float g_6611fc;            // loaded save version
extern float g_622364;
extern float g_622360;
extern float g_62235c;
extern float g_622358;

class C_vt622368_4AA600 {
public:
    C622368_VIEW_FIELDS
    C_vt622368_4AA600(T4AA600World* world, T4AA600Info* info, unsigned char id, char* name,
                      unsigned char civ, char full);
};

// 0x4AAB20 — player dtor: free the three object lists (+0x78/+0x7C/+0x80),
// the +0x84 subobject, the stance bytes, every +0x74 type record (slot 0
// deleting dtor), the +0x88/+0x90/+0x94/+0x164 owned objects, the name and
// the attribute array, then the two +0xAC/+0xC0 member vectors.
class T622368L_49A240 { public: void D_49A240(); };
#include "types/engine-late/C_cluster_5D03A0.h"
#include "engine-late/C_visgrid.hpp"
#include "gfx/C_cluster_45DAB0.hpp"
class T622368O_436E60 { public: void D_436E60(); };
#include "engine-late/C_objlists.hpp"
class T622368Rec_4AAB20 { public: virtual void Del(int flags); };
class V622368Vec_4AF0A0 {
public:
    char pad_00[0x14];
    ~V622368Vec_4AF0A0();
};
class C_vt622368_4AAB20 {
public:
    virtual void V00();
    char pad_04[0x70 - 0x04];
    int obj_count;                // +0x70
    T622368Rec_4AAB20** objs;     // +0x74
    T622368L_49A240* list_78;     // +0x78
    T622368L_49A240* list_7c;     // +0x7C
    T622368L_49A240* list_80;     // +0x80
    C_cluster_5D03A0* field_84;    // +0x84
    VisGrid* field_88;    // +0x88
    char pad_8c[4];
    C_cluster_45DAB0* field_90;    // +0x90
    T622368O_436E60* field_94;    // +0x94
    char* str_98;                 // +0x98
    char pad_9c[0xa4 - 0x9c];
    int attr_count;               // +0xA4
    float* attrs;                 // +0xA8
    V622368Vec_4AF0A0 member_ac;  // +0xAC
    V622368Vec_4AF0A0 member_c0;  // +0xC0
    char* diplomacy;              // +0xD4
    char pad_d8[0x164 - 0xd8];
    C_objlists* map_164;     // +0x164
    ~C_vt622368_4AAB20();
};

#include "app/C_vt61CE24.hpp"   // unit class (slot +0x210, +0x38..+0x40)

// 0x4AEC90 / 0x4AECC0 — the +0x40 / +0x50 per-resource floats (0..3), else 0.
extern float g_61c584;  // 0.0f

// 0x4AE9A0/0x4AEA10 — replace the +0x84 score subobject with a fresh 0x28-byte
// RGE_Victory_Conditions (its init 0x5D0370 / ctor 0x5CFFB0). Local placeholder
// constructors give the `new` EH frames; the object is only pointer-stored.
class TNew4AE9A0 {
public:
    char pad_00[0x28];
    TNew4AE9A0(RGE_Player* owner, int a1, int a2, int a3);
};

class TNew4AEA10 {
public:
    char pad_00[0x28];
    TNew4AEA10(RGE_Player* owner);
};

// Queue-side view of a unit (0x4AD5A0/0x4AD680): +0x36 queued flags, +0x37
// group byte, +0x48 state, +0x78 formation key, 0x52C040 "can group".
#include "ui/C_cluster_51FB60.hpp"
#include "ui/C_vt621200.hpp"   // folded: S622368QRec
struct S622368QOwner {
    char pad_00[0x9c];
    int player_id;                // +0x9C
    char pad_a0;
    unsigned char b_a1;           // +0xA1
    char pad_a2[0x155 - 0xa2];
    unsigned char b155;           // +0x155
};
extern int g_772248;
extern int g_65e578;

// 0x4AED80 — start a view scroll from the current point (+0x168/+0x16C) to
// (x, y) clamped to the map: start, end, delta, distance, elapsed = 0.
extern "C" double __cdecl sqrt(double v);

extern S622368View* g_mouse_pointer_66db7c;
extern TRIBE_Game* g_game_6645c4;

// Local thiscall view for the +0x84 score subobject's 0x5D03A0 clear.
#include "types/engine-late/C_cluster_5D03A0.h"

// 0x4AB9A0 — load the player's objects: the type-record table (count,
// pointers, then each present record through 0x4ABBD0), the +0x88 / +0x164
// helpers, then the three object lists (+0x78/+0x7C/+0x80, sized by gaia or
// not) and their contents.
class T4AB9A0Obj_5DD960 { public: T4AB9A0Obj_5DD960(int fd, void* w); char pad_00[0x38]; };
class T4AB9A0Obj_5DD310 { public: T4AB9A0Obj_5DD310(int fd, void* p); char pad_00[0x14]; };
class T4AB9A0List_49A160 {
public:
    T4AB9A0List_49A160(int size, int grow);
    void Load_49A1A0(int fd, void* w);
    char pad_00[0x18];
};
#include "engine-late/C_vt62D238.hpp"   // folded: T4AB9A0World, T4ABBD0World

// 0x4ABBD0 — load type record i of the given kind (10 basic, 20 animated,
// 25 doppelganger, 30 moving, 40 action, 50 combat, 60 missile); from save
// version 10.8 the ctor also gets the civ's graphics set (world +0x54[civ]
// ->+0x1C). Unknown kinds leave the slot untouched.
// Each case ends in `break` to one shared slot store: VC6 then keeps the
// original's second copy of the null/store exit (after the kind-20 case)
// that the kind-60/50 cases jump to; `return` per case duplicates every tail.
class N_477E60 { public: N_477E60(int fd, int set, int a, int b, int f); char pad_00[0xc4]; };
class N_474930 { public: N_474930(int fd, int set, int a, int b, int f); char pad_00[0xc8]; };
class N_477420 { public: N_477420(int fd, int set, int a, int b, int f); char pad_00[0xf8]; };
class N_476CA0 { public: N_476CA0(int fd, int set, int a, int b, int f); char pad_00[0x178]; };
class N_473DC0 { public: N_473DC0(int fd, int set, int a, int b, int f); char pad_00[0x11c]; };
class N_474E80 { public: N_474E80(int fd, int set, int a, int b, int f); char pad_00[0x16c]; };
class N_476860 { public: N_476860(int fd, int set, int a, int b, int f); char pad_00[0xc8]; };
class N_477DF0 { public: N_477DF0(int fd, int a, int b, int f); char pad_00[0xc4]; };
class N_474840 { public: N_474840(int fd, int a, int b, int f); char pad_00[0xc8]; };
class N_4772F0 { public: N_4772F0(int fd, int a, int b, int f); char pad_00[0xf8]; };
class N_476BB0 { public: N_476BB0(int fd, int a, int b, int f); char pad_00[0x178]; };
class N_473CD0 { public: N_473CD0(int fd, int a, int b, int f); char pad_00[0x11c]; };
class N_474D90 { public: N_474D90(int fd, int a, int b, int f); char pad_00[0x16c]; };
class N_476770 { public: N_476770(int fd, int a, int b, int f); char pad_00[0xc8]; };
struct T4ABBD0Civ { char pad_00[0x1c]; int set_1c; };

// 0x4AC420 — index the +0x74 type-record table by the signed short id and,
// when the record exists, store the arg byte through 0x47A910 (at +0x5A when
// the +0x5B flag is clear).
#include "ui/C_vt620C7C.hpp"

#include "sim/C_vt62B5A0.hpp"   // TRIBE_Player: the stance bytes live past RGE_Player's 0x102C

// ---- 0x5A5B10-0x5A5B50: small player methods (formerly sim/free_sim.cpp;
// 0x5A4800..0x5A5AD0 moved to sim/C_vt62B5A0.cpp).
#include "sim/C_cluster_520CE0.hpp"

// 0x5A5B10/0x5A5B50 — player (ui/C_vt622368) start-view x/y: the position of
// the first town centre (type 0x6D) in the +0x78 object list, else the stored
// +0x170/+0x172 words.
#include "ui/C_vt622368.hpp"

#undef C622368_VIEW_FIELDS

// ---- from Source/ui/C_cluster_4AC3E0.cpp
#include "C_cluster_4AC3E0.hpp"

// ---- from Source/ui/C_cluster_4ACA10.cpp
#include "C_vt622368.hpp"
#include "C_cluster_4ACA10.hpp"
#include "ui/S4ACB60.hpp"      // player owner-link view (4ACB60)
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include <string.h>

#ifdef MATCHED_NATIVE
#define INT3_4AF060() __builtin_trap()
#else
#define INT3_4AF060() __asm int 3
#endif

#undef INT3_4AF060

// ---- from Source/ui/S4ACC60.cpp
#include "Function.hpp"
#include "ui/C_vt622368.hpp"
#include "ui/S4ACC84.hpp"

// Local view of the +0x8C world for the 4ACBC0/4ACC80 scans.
#include "engine-late/C_vt62D238.hpp"   // folded: S4ACC60World


#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
// 0x4A9FD0 — player load constructor (fd, world, id): the same mem-init,
// vtable and +0x90/+0x94 helpers as 0x4AA600, then read the diplomacy,
// stance, name, attribute, view, count and group-setting blocks, gated on
// the save version (g_6611fc); a version-marker byte (0x73E33C) sits between
// the blocks.
#pragma intrinsic(memset)
MATCH_FUNC(0x4A9FD0)
C_vt622368_4A9FD0::C_vt622368_4A9FD0(int fd, T4AA600World* world, unsigned char id)
    : field_4(0), field_8(6), field_c(10), field_10(0), member_ac(400), member_c0(400),
      f1020(100), f1024(100), f1028(1)
{
    short len;
    char tab;
    vt_00 = 0x622368;
    field_8 = g_64d4cc;
    memset(shared_fc, 0, sizeof(shared_fc));
    b_a0 = 0;
    player_id = id;
    world_8c = world;
    ((RGE_Player*)this)->ResetSelection_4AD530();
    field_90 = new T4AA600Obj_45D960(this, 100);
    field_94 = new T4AA600Obj_436E30(this);
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    diplomacy = (char*)sub_5F8FF0(1, world_8c->player_count_48);
    sub_4BE980(fd, diplomacy, world_8c->player_count_48);
    sub_4BE980(fd, stance_d8, 0x24);
    sub_4BE980(fd, &ally_all_150, 4);
    sub_4BE980(fd, &b154, 1);
    sub_4BE980(fd, &len, 2);
    if (len > 0) {
        str_98 = (char*)sub_5F8FF0(len, 1);
        sub_4BE980(fd, str_98, len);
    } else
        str_98 = 0;
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    sub_4BE980(fd, &attr_count, 4);
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    if (attr_count > 0) {
        int n = world_8c->defs_54[0]->attr_count_20;
        if (n > attr_count)
            attrs = (float*)sub_5F8FF0(n, 4);
        else
            attrs = (float*)sub_5F8FF0(attr_count, 4);
        sub_4BE980(fd, attrs, attr_count * 4);
        if (n > attr_count)
            attr_count = n;
    } else
        attrs = 0;
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    sub_4BE980(fd, &view_x_168, 4);
    sub_4BE980(fd, &view_y_16c, 4);
    sub_4BE980(fd, &view_170, 2);
    sub_4BE980(fd, &view_172, 2);
    sub_4BE980(fd, &b_a1, 1);
    sub_4BE980(fd, &b155, 1);
    sub_4BE980(fd, &b_a2, 1);
    sub_4BE980(fd, &b_a3, 1);
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    sub_4BE980(fd, &tab, 1);
    ((RGE_Player*)this)->SetTab_4ACB40(tab);
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    sub_4BE980(fd, &field_8, 4);
    sub_4BE980(fd, &field_c, 4);
    sub_4BE980(fd, type_count_2d0, 0x5dc);
    sub_4BE980(fd, class_count_8ac, 0xc8);
    sub_4BE980(fd, type_count2_974, 0x5dc);
    sub_4BE980(fd, class_count2_f50, 0xc8);
    sub_4BE980(fd, &field_1018, 2);
    sub_4BE980(fd, &field_101a, 2);
    sub_4BE980(fd, &field_101c, 2);
    sub_4BE980(fd, &field_101e, 2);
    sub_4BE980(fd, &field_24, 4);
    sub_4BE980(fd, &field_28, 4);
    sub_4BE980(fd, &field_2c, 4);
    sub_4BE980(fd, &field_30, 4);
    sub_4BE980(fd, &field_34, 4);
    sub_4BE980(fd, &field_38, 4);
    if (g_6611fc >= g_622360)
        sub_4BE980(fd, &field_3c, 4);
    else
        field_3c = 0;
    sub_4BE980(fd, field_40, 0x10);
    sub_4BE980(fd, field_50, 0x10);
    sub_4BE980(fd, field_60, 0x10);
    if (g_6611fc >= g_62235c) {
        sub_4BE980(fd, &scroll_dx_174, 4);
        sub_4BE980(fd, &scroll_dy_178, 4);
        sub_4BE980(fd, &scroll_end_x_17c, 4);
        sub_4BE980(fd, &scroll_end_y_180, 4);
        sub_4BE980(fd, &scroll_start_x_184, 4);
        sub_4BE980(fd, &scroll_start_y_188, 4);
        sub_4BE980(fd, &scroll_time_18c, 4);
        sub_4BE980(fd, &scroll_elapsed_190, 4);
    } else
        scroll_time_18c = 0;
    if (g_6611fc >= g_622358) {
        sub_4BE980(fd, &f1020, 4);
        sub_4BE980(fd, &f1024, 4);
        sub_4BE980(fd, &f1028, 1);
    }
    if (g_6611fc >= g_622364)
        sub_4BE980(fd, &g_read_skip_73E33C, 1);
    b20 = 0;
    total_14 = 0;
}
#pragma function(memset)
#undef C622368_VIEW_FIELDS
#pragma function(memset)

MATCH_FUNC(0x4AA5D0)
void RGE_Player::AddSN_4AA5D0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}

MATCH_FUNC(0x4AA5E0)
RGE_Player* RGE_Player::D_4AA5E0(int flags)
{
    ((Td4aab20*)this)->Other_4aab20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma intrinsic(memcpy, memset)
MATCH_FUNC(0x4AA600)
C_vt622368_4AA600::C_vt622368_4AA600(T4AA600World* world, T4AA600Info* info, unsigned char id,
                                     char* name, unsigned char civ, char full)
    : field_4(0), field_8(6), field_c(10), member_ac(400), member_c0(400),
      f1020(100), f1024(100), f1028(1)
{
    int i;
    vt_00 = 0x622368;
    field_8 = g_64d4cc;
    memset(shared_fc, 0, sizeof(shared_fc));
    field_24 = 2;
    field_28 = 2;
    field_2c = 10;
    field_30 = 3;
    field_34 = g_64d4f0;
    field_38 = 7.0f;
    field_3c = 0;
    for (i = 0; i < 4; i++) {
        field_40[i] = 0;
        field_50[i] = 0;
        field_60[i] = 0;
    }
    scroll_time_18c = 0;
    b155 = civ;
    b_a0 = 0;
    world_8c = world;
    player_id = id;
    ((RGE_Player*)this)->ResetSelection_4AD530();
    str_98 = 0;
    if (name)
        sub_499C40((void**)&str_98, name);
    diplomacy = (char*)sub_5F8FF0(1, world_8c->player_count_48);
    memset(stance_d8, 0xff, sizeof(stance_d8));
    for (short p = 0; p < world_8c->player_count_48; p++) {
        if (p == player_id)
            diplomacy[p] = 0;
        else
            diplomacy[p] = 3;
        if (p == player_id)
            stance_d8[p] = 1;
        else if (p == 0)
            stance_d8[p] = 0;
        else
            stance_d8[p] = 4;
    }
    mask_120 = 0;
    mask_124 = 0;
    mask_128 = 0;
    ally_all_150 = 0;
    b154 = 0;
    obj_count = info->obj_count_18;
    if (obj_count > 0) {
        objs = (S622368Obj**)sub_5F8FF0(obj_count, 4);
        for (short k = 0; k < obj_count; k++) {
            if (info->objs_1c[k])
                objs[k] = info->objs_1c[k]->Copy_20();
        }
    }
    if (full) {
        list_78 = new T4AA600List_49A160(0x800, 0x200);
        if (player_id == 0)
            list_7c = new T4AA600List_49A160(0x4000, 0x2000);
        else
            list_7c = new T4AA600List_49A160(0x40, 0x80);
        list_80 = new T4AA600List_49A160(0x200, 0x200);
        ((RGE_Player*)this)->RGE_Player::NewScore_4AEA10();
        visible_88 = new T5DDB90(world->map_34, (RGE_Player*)this);
    } else {
        list_78 = 0;
        list_7c = 0;
        list_80 = 0;
        score_84 = 0;
        visible_88 = 0;
    }
    field_90 = new T4AA600Obj_45D960(this, 100);
    field_94 = new T4AA600Obj_436E30(this);
    attr_count = info->attr_count_20;
    if (attr_count > 0) {
        attrs = (float*)sub_5F8FF0(attr_count, 4);
        memcpy(attrs, info->attrs_24, attr_count * 4);
    } else
        attrs = 0;
    b_a1 = info->b_28;
    S622368Map34* m = world_8c->map_34;
    ((RGE_Player*)this)->SetPos_4ACA30((float)(m->w_08 / 2), (float)(m->h_0c / 2), 0);
    m = world_8c->map_34;
    ((RGE_Player*)this)->Set_4ACA10(m->w_08 / 2, m->h_0c / 2);
    memset(type_count_2d0, 0, sizeof(type_count_2d0));
    memset(class_count_8ac, 0, sizeof(class_count_8ac));
    memset(type_count2_974, 0, sizeof(type_count2_974));
    memset(class_count2_f50, 0, sizeof(class_count2_f50));
    field_1018 = 0;
    field_101a = 0;
    field_101c = 0;
    field_101e = 0;
    b_a2 = 0;
    b_a3 = 0;
    field_158 = 0;
    field_15c = info->s_2a;
    field_160 = info->s_2c;
    if (full && field_15c >= 0)
        world_8c->slot_58->V08((short)field_15c, this);
    b20 = 0;
    total_14 = 0;
}
#pragma function(memcpy, memset)
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)
#pragma function(memset)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAB20)
C_vt622368_4AAB20::~C_vt622368_4AAB20()
{
    T622368L_49A240* l;
    l = list_78;
    if (l) {
        l->D_49A240();
        sub_5F90B0(l);
    }
    l = list_7c;
    if (l) {
        l->D_49A240();
        sub_5F90B0(l);
    }
    l = list_80;
    if (l) {
        l->D_49A240();
        sub_5F90B0(l);
    }
    C_cluster_5D03A0* s = field_84;
    if (s) {
        s->D_5D03A0();
        sub_5F90B0(s);
    }
    sub_5F90B0(diplomacy);
    diplomacy = 0;
    if (obj_count > 0) {
        for (short i = 0; i < obj_count; i++) {
            if (objs[i])
                objs[i]->Del(1);
        }
        sub_5F90B0(objs);
        objs = 0;
        obj_count = 0;
    }
    VisGrid* o88 = field_88;
    if (o88) {
        o88->Free_5DDA80();
        sub_5F90B0(o88);
    }
    C_cluster_45DAB0* o90 = field_90;
    if (o90) {
        o90->Free_45D9B0();
        sub_5F90B0(o90);
    }
    T622368O_436E60* o94 = field_94;
    if (o94) {
        o94->D_436E60();
        sub_5F90B0(o94);
    }
    C_objlists* m = map_164;
    if (m) {
        m->Free_5DD430();
        sub_5F90B0(m);
    }
    if (str_98) {
        sub_5F90B0(str_98);
        str_98 = 0;
    }
    if (attr_count > 0) {
        sub_5F90B0(attrs);
        attr_count = 0;
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

// 0x4AACE0 — status-change slot (+4): adopt the new byte when it differs from
// b_a2, keep the store even on the reject path, then on status 2 and a clear
// b_a3 reset the game object's per-player state and walk the +0x78 list.
MATCH_FUNC(0x4AACE0)
void RGE_Player::SetState_4AACE0(char a1)
{
    int j;
    char guard;
    if (a1 == b_a2)
        goto done;
    guard = b_a3;
    if (guard && a1 != 2)
        goto done;
    b_a2 = a1;
    if (a1 != 2)
        goto done;
    if (!guard) {
        g_game_6645c4->Notify_40(6, player_id, 0, 0, 0);
        for (int i = 0; i < 9; i++) {
            if (g_game_6645c4->Get_422210(i) == player_id) {
                g_game_6645c4->array_1095[i] = 1;
                if (g_game_6645c4->Get9AA_4217C0() && i == g_game_6645c4->M_422440()) {
                    g_game_6645c4->M_421C70(1);
                    g_game_6645c4->M_421C90(0);
                    S4AACE0ObjVT* s = (S4AACE0ObjVT*)g_game_6645c4->slot_011();
                    if (s)
                        s->V20(2);
                    s = (S4AACE0ObjVT*)g_game_6645c4->slot_012();
                    if (s)
                        s->V20(2);
                }
            }
        }
    }
    if (!g_game_6645c4->Get9A9_4217B0() && world_8c->world_time_10 <= 0xea60)
        goto done;
    if (!list_78)
        goto done;
    for (j = 0; j < list_78->count; j++) {
        S622368Item* o = list_78->items[j];
        if (!o)
            continue;
        if (o->linked_78 != -1) {
            T4AACE0Group* grp = ((T4AACE0Group*)world_8c->FindEffect_5EB0F0(o->linked_78));
            if (grp)
                grp->Remove_46BE70(o->id_4);
        }
        ((C_cluster_48F830*)o)->Set_52C120();
        ((RGE_Static_Object*)o)->StopActions_4088A0();
        ((RGE_Static_Object*)o)->Halt_48F170();
    }
done:
    ;
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AAE60 — flag the +0xA3 guard, reset through the +4 vtable slot, and when
// the guard was previously clear notify game message 5 with the player and arg.
MATCH_FUNC(0x4AAE60)
void RGE_Player::M_4AAE60(int a1)
{
    char old = b_a3;
    b_a3 = 1;
    this->SetState_4AACE0(2);
    if (old == 0)
        g_game_6645c4->Notify_40(5, player_id, a1, 0, 0);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAEA0)
int RGE_Player::IsEnemy_4AAEA0(int p)
{
    if (p != player_id && p > 0 && p < world_8c->player_count_48 && diplomacy[p] == 3)
        return 1;
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAEE0)
int RGE_Player::IsSelf_4AAEE0(int p)
{
    if (p == player_id)
        return 1;
    if (p > 0 && p < world_8c->player_count_48 && diplomacy[p] == 0)
        return 1;
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAF30)
int RGE_Player::IsAlly_4AAF30(int p)
{
    if (p != player_id && p > 0 && p < world_8c->player_count_48 && diplomacy[p] == 1)
        return 1;
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAF70)
int RGE_Player::AllAllied_4AAF70()
{
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (i != player_id && !this->IsAlly_4AAF30(i))
            return 0;
    }
    return 1;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAFC0)
void RGE_Player::InitAI_4AAFC0(char* a, char* b, char* c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AAFD0)
int RGE_Player::Forward_4AAFD0(int a1, int a2, int a3, int a4, int a5, int a6,
                               int a7, int a8, int a9, int a10, int a11, int a12)
{
    return ((S622368WorldSub*)world_8c->sim_68)->Queue_43DA20(a1, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AB020)
void RGE_Player::Forward_4AB020(int a1, int a2, int a3, int a4, int a5, float a6,
                                float a7, float a8, float a9, int a10, int a11, int a12)
{
    RGE_Static_Object* o = world_8c->GetObject_5EA420(a2);
    if (o && o->GetAI_52BDA0() && o->owner_0c->player_id == player_id)
        ((S622368Act*)o->GetAI_52BDA0())->V10(a1, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB0B0 — rewrite the first argument into its stack home and relay
// (1, &a1, a2, a3, a4) to the world sub-object's 0x43D500.
MATCH_FUNC(0x4AB0B0)
void RGE_Player::CmdOrder_4AB0B0(int a1, int a2, int a3, int a4)
{
    int t = a1;
    ((S622368WorldSub*)world_8c->sim_68)->SendOrder_43D500(&t, 1, a2, a3, a4);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB0E0 — relay (player, a1, a2, a3) to the world sub-object's 0x43DC80.
MATCH_FUNC(0x4AB0E0)
void RGE_Player::Cmd0C_4AB0E0(int a1, int a2, int a3)
{
    ((S622368WorldSub*)world_8c->sim_68)->Send0C_43DC80(player_id, a1, a2, a3);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB110 — resolve an id through the world's Get_5EA420 and, for each of `n`
// three-byte triples starting at `p`, convert the three unsigned bytes to floats
// (rightmost byte first) and pass them to the object's +0x1EC slot.
MATCH_FUNC(0x4AB110)
void RGE_Player::M_4AB110(int id, unsigned char* p, int n)
{
    RGE_Static_Object* o = world_8c->GetObject_5EA420(id);
    if (!o || n <= 0)
        return;
    unsigned char* q = p + 1;
    for (; n != 0; n--) {
        o->AddWaypoint_48E370((float)q[-1], (float)q[0], (float)q[1]);
        q += 3;
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AB180)
int RGE_Player::M_4AB180(int id)
{
    if (!masters_74[id])
        return 0;
    int t = masters_74[id]->s14;
    S622368Obj* o = masters_74[t];
    if (o->type == 0x50) {
        short u = o->s1f8;
        if (u != -1) {
            t = u;
            if (!masters_74[t])
                return 0;
            t = masters_74[t]->s14;
        }
    }
    S622368Obj* o3 = masters_74[t];
    if (!o3)
        return 0;
    if (t == 0x26d && type_count_2d0[109] == 0)
        return 1;
    return o3->b5a;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AB200)
int RGE_Player::M_4AB200(int v)
{
    if (field_c != -1 && v > field_c)
        return 1;
    if (field_8 == -1)
        return 1;
    return field_10 < field_8;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AB240)
void RGE_Player::Inc_4AB240()
{
    ++field_10;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB250 — gate on the type record for the signed-short `a4`, query it through
// its +0x1C slot with (this,a1,a2,a3), then dispatch the returned object by the
// unsigned byte `a5` (>7 → +0x70, >2 → +0x74, else +0xC0(a6)) and return it.
// The result must be a `p = 0` initialiser returned once: the original prezeroes
// eax after saving esi (this in edx, receiver in ecx) and has no tail zeroing.
MATCH_FUNC(0x4AB250)
S622368ObjVT2* RGE_Player::Create_4AB250(float a1, float a2, float a3, short a4,
                                    unsigned char a5, int a6)
{
    S622368ObjVT2* p = 0;
    if (masters_74[a4]) {
        p = (S622368ObjVT2*)((S622368ObjVT*)masters_74[a4])->V1C(this, a1, a2, a3);
        if (a5 >= 7)
            p->V70();
        else if (a5 > 2)
            p->V74();
        else
            p->VC0(a6);
    }
    return p;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB2C0 — stream-load the full player record behind the a3 gates: the
// +0x98 name (two-byte count then a count-byte buffer allocated with
// 0x5F8FF0), the +0x168/+0x16C move floats and +0x170/+0x172 view shorts,
// the 1..8 ally scan flag, the +0x154 valid byte, the +0xA8 attributes,
// then the +0xD4 diplomacy bytes and +0xD8 stance classes, finally the
// +0x84 score subobject rebuild. Strict x87 comparisons: nothing is read
// when a3 > 0x6224C0; the valid byte and the stance block only when a3 is
// greater than 0x61C948 / 0x6224B8. The per-item diplomacy skip tests the
// ally flag (as in 0x4AB660); the item byte lands in fd's dead home.
// W8: matched after the flag-test logic fix, `int flag = 0` placed after the
// view reads, and the score_84 pointer cached in a local.
MATCH_FUNC(0x4AB2C0)
#ifndef MATCHED_NATIVE
void RGE_Player::Load_4AB2C0(int fd, int* players, float a3)
{
    if (a3 > g_6224c0)
        return;
    int i;
    short count;
    char c;
    sub_4BE980(fd, &count, 2);
    if (count > 0) {
        char* buf = (char*)sub_5F8FF0(count, 1);
        sub_4BE980(fd, buf, count);
        if ((int)str_98 == 0)
            str_98 = buf;
        else
            sub_5F90B0(buf);
    }
    sub_4BE980(fd, &view_x_168, 4);
    sub_4BE980(fd, &view_y_16c, 4);
    sub_4BE980(fd, &view_170, 2);
    sub_4BE980(fd, &view_172, 2);
    int flag = 0;
    if (g_game_6645c4->gameMode_1D8 != 7) {
        i = 1;
        while (i < 9) {
            if (g_game_6645c4->Get_422210(i) == player_id) {
                if (g_comm_handler_664520->PlayerState_42D580(i) == 2)
                    goto found;
                if (g_comm_handler_664520->PlayerState_42D580(i) == 4)
                    goto found;
            }
            i++;
        }
        goto after;
    found:
        if (g_game_6645c4->GetIndexed9C0_421A00(i - 1) > 1)
            flag = 1;
    after:;
    }
    if (a3 > g_61c948) {
        sub_4BE980(fd, &c, 1);
        if (flag == 0)
            b154 = c;
    }
    ally_all_150 = 0;
    if (attr_count > 0)
        sub_4BE980(fd, attrs, 0x74);
    short n;
    sub_4BE980(fd, &n, 2);
    int* pl = players;
    for (short k = 0; k < n; k++) {
        char v;
        sub_4BE980(fd, &v, 1);
        if (flag != 0)
            continue;
        if (pl[k] >= world_8c->player_count_48)
            continue;
        if (pl[k] < 0)
            continue;
        diplomacy[pl[k]] = v;
        if (pl[k] == 0) {
            stance_d8[pl[k]] = 0;
            continue;
        }
        if (k == player_id) {
            stance_d8[pl[k]] = 1;
            continue;
        }
        if (v == 0)
            stance_d8[pl[k]] = 2;
        else if (v == 1)
            stance_d8[pl[k]] = 3;
        else
            stance_d8[pl[k]] = 4;
    }
    if (a3 > g_6224b8)
        sub_4BE980(fd, stance_d8, 0x24);
    void* sc = score_84;
    if (sc) {
        ((C_cluster_5D03A0*)sc)->D_5D03A0();
        sub_5F90B0(sc);
    }
    this->NewScore_4AE9A0(fd, (int)pl, 0);
}
#endif
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB560 — stream-load the player state block: the +0x98 name with a
// two-byte length prefix, the +0x168/+0x16C move floats, the +0x170/+0x172
// view shorts, the +0x154 valid byte, the world's +0x48 player count, the
// +0xD4 diplomacy bytes and the +0xD8 stance block, then the +0x158 owner id
// and the +0x84 score subobject's +0xC stream hook.
MATCH_FUNC(0x4AB560)
void RGE_Player::LoadState_4AB560(int stream)
{
    short n = (short)(strlen(str_98) + 1);
    sub_4BEBD0(stream, &n, 2);
    sub_4BEBD0(stream, str_98, n);
    sub_4BEBD0(stream, &view_x_168, 4);
    sub_4BEBD0(stream, &view_y_16c, 4);
    sub_4BEBD0(stream, &view_170, 2);
    sub_4BEBD0(stream, &view_172, 2);
    sub_4BEBD0(stream, &b154, 1);
    sub_4BEBD0(stream, (char*)world_8c + 0x48, 2);
    sub_4BEBD0(stream, diplomacy, world_8c->player_count_48);
    sub_4BEBD0(stream, &stance_d8, 0x24);
    int v = ((S4ACB60*)this)->Get_4ACB60();
    sub_4BEBD0(stream, &v, 4);
    ((S4ACC84VT*)score_84)->V0C(stream);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AB660 — gated stream-load sibling of Load_4AB2C0: the +0x98 name count and
// buffer, the +0x168/+0x16C move floats and +0x170/+0x172 view shorts, the 1..8
// ally scan flag, the valid byte (only while a3 > 0x61C948), the +0xA4 attr
// count and the 0x74 attribute block (only while a3 <= 0x6224D8), the per-item
// byte and nth diplomacy/stance scan (players as shorts), the 0x24 stance block
// read+copy while a3 >= 0x6224B8, the 4-byte tab target while a3 >= 0x6224D0,
// the +0x84 score subobject rebuild, then the own +0x12C slot call with a3 == 1
// when a3 >= 0x6224C8 and 0 otherwise.
// W8: logic fix: players is read as the low short of 4-byte entries
// (`mov cx,[eax+ecx*4]`), not a short array (signature kept, cast in the body).
// With that, function-scope c, no n > 0 wrappers, if/else ids and a cached
// score_84: 129 -> 70 diff lines, frame now equal. Left: register roles: the
// original keeps flag in ebx (spill [esp+0x18]) and players in memory in the
// item loop; ours colours players (ralog prio 29) before flag (prio 20, w 2)
// so flag lives in memory. A gameMode local before flag: no change.
// W9-4 (70 -> 63, permute.py): reading score_84 directly (no sc local) frees
// the item loop: flag now ebx and the whole middle matches. Left: the original
// keeps score_84 in edi (one load) and players in ebx for the stance loop and
// slot call (ours edi, ebx saved only around the middle). sc local / `delete`
// through a dtor view both give 70 (players takes ebx in the item loop again).
// blk-near 2026-12-18: 5 tries + guided_search on improved base, best blk 23 (was 26), kept scoped sc improvement, no drop.
// Tried function-scope short* pl = players (26), int* pl = (int*)players cast view (26), scoped S5D03A0* sc inside score_84 block (26 -> 23),
// split flag decl/assign (23), move flag declaration before view loads (24); guided_search on improved base 23 -> 23 (22 -> 22).
// 2026-12-21 raforce: forcing `_players$` to any priority <= -31 (below the item loop's i) is a
// MATCH. In the colour pass that decides the item loop, the players piece (def at the item loop,
// prio 20, tie 127) and flag (prio 20, only ebx) tie and players wins on the tie, so players keeps
// ebx in the item loop and flag lives in memory; the original has flag in ebx (reloaded at the
// latch) and reads players from its home. Tried: a gameMode local, players/flag test spellings,
// the stance-loop id forms (S1/S3 53), sc forms: all 23. Needs flag +1 or the piece -1.
// 2026-12-21 wave 3 (prio log per block): the flag piece lives blk0..the stance `flag == 0`
// test, the players piece from the item loop to the end; both 20, players wins on tie 127/96.
// `short k = 0;` before the stance test (or before the 0x24 read) puts k's def in the flag-test
// block (N 3 -> 4: flag 22, players 19) and every register then matches, but VC6 hoists the
// `xor eax,eax` above `test ebx,ebx` (blk 3); `flag == 0 && 0 < n` gives the same RA with an
// explicit `cmp [n],bx` guard (blk 3). Named found-loop calls lower flag (18); named sc/v/players
// copies, int* players, the found loop as for/break, score/final-call forms: no move.
// 2026-12-21 wave 4: k-def spellings (comma test, `!flag`, k = flag, while forms), sibling 0x4AB2C0's
// function-scope i/c and sc shape, id ternaries/defaults, accessors at every member/global site: 23 (k forms 3/12).
// 2026-12-21 wave 5: took the `short k = 0;` before the stance test (23 -> 3; every register of the original).
// Left: `xor eax,eax` (k = 0) is scheduled above `test ebx,ebx` and the n guard compares with bx; k = 0 inside
// the if, k declared before the read, `!flag`, a do-while guard: 18..23.
WIP_FUNC(0x4AB660)
void RGE_Player::LoadGated_4AB660(int fd, short* players, float a3)
{
    short count;
    sub_4BE980(fd, &count, 2);
    if (count > 0) {
        char* buf = (char*)sub_5F8FF0(count, 1);
        sub_4BE980(fd, buf, count);
#ifndef MATCHED_NATIVE
        if ((int)str_98 == 0)
            str_98 = buf;
        else
            sub_5F90B0(buf);
#else
        sub_5F90B0(buf);
#endif
    }
    sub_4BE980(fd, &view_x_168, 4);
    sub_4BE980(fd, &view_y_16c, 4);
    sub_4BE980(fd, &view_170, 2);
    sub_4BE980(fd, &view_172, 2);
    int flag = 0;
    if (g_game_6645c4->gameMode_1D8 != 7) {
        int i = 1;
        while (i < 9) {
            if (g_game_6645c4->Get_422210(i) == player_id) {
                if (g_comm_handler_664520->PlayerState_42D580(i) == 2)
                    goto found;
                if (g_comm_handler_664520->PlayerState_42D580(i) == 4)
                    goto found;
            }
            i++;
        }
        goto after;
    found:
        if (g_game_6645c4->GetIndexed9C0_421A00(i - 1) > 1)
            flag = 1;
    after:;
    }
    char c;
    if (a3 > g_61c948) {
        sub_4BE980(fd, &c, 1);
        if (flag == 0)
            b154 = c;
    }
    if (a3 <= g_6224d8) {
        if (attr_count > 0)
            sub_4BE980(fd, attrs, 0x74);
    }
    short n;
    sub_4BE980(fd, &n, 2);
    for (short i = 0; i < n; i++) {
        char v;
        sub_4BE980(fd, &v, 1);
        if (flag != 0)
            continue;
        short id;
        if (players != 0)
            id = (short)((int*)players)[i];
        else
            id = i;
        if (id >= world_8c->player_count_48)
            continue;
        if (id < 0)
            continue;
        diplomacy[id] = v;
        if (id == 0) {
            stance_d8[id] = 0;
            continue;
        }
        if (id == player_id) {
            stance_d8[id] = 1;
            continue;
        }
        if (v == 0)
            stance_d8[id] = 2;
        else if (v == 1)
            stance_d8[id] = 3;
        else
            stance_d8[id] = 4;
    }
    if (a3 >= g_6224b8) {
        int st[9];
        sub_4BE980(fd, st, 0x24);
        short k = 0;
        if (flag == 0) {
            for (; k < n; k++) {
                short id;
                if (players != 0 && (short)((int*)players)[k] != -1)
                    id = (short)((int*)players)[k];
                else
                    id = k;
                stance_d8[id] = st[k];
            }
        }
    }
    if (a3 >= g_6224d0) {
        int v;
        sub_4BE980(fd, &v, 4);
        if (player_id != 0)
            SetTab_4ACB40((unsigned char)v);
    }
    if (score_84) {
        C_cluster_5D03A0* sc = (C_cluster_5D03A0*)score_84;
        sc->D_5D03A0();
        sub_5F90B0(sc);
    }
#ifndef MATCHED_NATIVE
    if (a3 >= g_6224c8)
        this->NewScore_4AE9A0(fd, (int)players, 1);
    else
        this->NewScore_4AE9A0(fd, (int)players, 0);
#endif
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AB9A0)
void RGE_Player::LoadObjs_4AB9A0(int fd)
{
    int kind;
    sub_4BE980(fd, &obj_count, 4);
    if (obj_count > 0) {
        masters_74 = (S622368Obj**)sub_5F8FF0(obj_count, 4);
        sub_4BE980(fd, masters_74, obj_count * 4);
        for (short i = 0; i < obj_count; i++) {
            if (masters_74[i]) {
                sub_4BE980(fd, &kind, 1);
                LoadRec_4ABBD0(fd, i, kind, ((int)world_8c->sprites_44),
                               ((int)world_8c->sounds_3c));
            }
        }
    } else {
        masters_74 = 0;
    }
    visible_88 = (T5DDB90*)new T4AB9A0Obj_5DD960(fd, world_8c);
    map_164 = (S622368Map*)new T4AB9A0Obj_5DD310(fd, this);
    list_78 = (S622368List*)new T4AB9A0List_49A160(0x800, 0x200);
    if (!player_id)
        list_7c = (S622368List*)new T4AB9A0List_49A160(0x4000, 0x2000);
    else
        list_7c = (S622368List*)new T4AB9A0List_49A160(0x40, 0x80);
    list_80 = (S622368List*)new T4AB9A0List_49A160(0x200, 0x200);
    ((T4AB9A0List_49A160*)list_78)->Load_49A1A0(fd, world_8c);
    ((T4AB9A0List_49A160*)list_7c)->Load_49A1A0(fd, world_8c);
    ((T4AB9A0List_49A160*)list_80)->Load_49A1A0(fd, world_8c);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ABBD0)
void RGE_Player::LoadRec_4ABBD0(int fd, short i, unsigned char kind, int a, int b)
{
    if (g_6611fc >= 10.8f) {
        switch (kind) {
        case 10:
            masters_74[i] = (S622368Obj*)new N_477E60(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        case 20:
            masters_74[i] = (S622368Obj*)new N_474930(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        case 30:
            masters_74[i] = (S622368Obj*)new N_477420(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        case 60:
            masters_74[i] = (S622368Obj*)new N_476CA0(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        case 40:
            masters_74[i] = (S622368Obj*)new N_473DC0(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        case 50:
            masters_74[i] = (S622368Obj*)new N_474E80(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        case 25:
            masters_74[i] = (S622368Obj*)new N_476860(fd, ((T4ABBD0Civ**)world_8c->entries_54)[b155]->set_1c, a, b, 1);
            break;
        }
    } else {
        switch (kind) {
        case 10:
            masters_74[i] = (S622368Obj*)new N_477DF0(fd, a, b, 1);
            break;
        case 20:
            masters_74[i] = (S622368Obj*)new N_474840(fd, a, b, 1);
            break;
        case 30:
            masters_74[i] = (S622368Obj*)new N_4772F0(fd, a, b, 1);
            break;
        case 60:
            masters_74[i] = (S622368Obj*)new N_476BB0(fd, a, b, 1);
            break;
        case 40:
            masters_74[i] = (S622368Obj*)new N_473CD0(fd, a, b, 1);
            break;
        case 50:
            masters_74[i] = (S622368Obj*)new N_474D90(fd, a, b, 1);
            break;
        case 25:
            masters_74[i] = (S622368Obj*)new N_476770(fd, a, b, 1);
            break;
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC140 — slot +0x12C (new score object) with (a1, 0, 1), then refresh
// the three object lists (0x49A670).
MATCH_FUNC(0x4AC140)
void RGE_Player::M_4AC140(int a1)
{
    this->NewScore_4AE9A0(a1, 0, 1);
    list_78->M_49A670();
    list_7c->M_49A670();
    list_80->M_49A670();
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC180 — the three cached totals (recomputed through 0x4AC1B0 when
// stale).
MATCH_FUNC(0x4AC180)
unsigned char RGE_Player::Totals_4AC180(int* a1, int* a2, int* a3)
{
    if (!b20)
        Recalc_4AC1B0();
    *a1 = total_14;
    *a2 = total_18;
    *a3 = total_1c;
    return 1;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC1B0 — recompute the totals: +0x14 = sum of the +0x78 units' slot
// +0x210 values, +0x18 = 1000 x the sum of their +0x38/+0x3C/+0x40, +0x1C = 0.
// The attribute sum is computed and dropped, as in the original.
MATCH_FUNC(0x4AC1B0)
int RGE_Player::Recalc_4AC1B0()
{
    int n = 0;
    int attrSum = 0;
    float pos = 0;
    b20 = 1;
    total_1c = 0;
    int i;
    for (i = 0; i < attr_count; i++)
        attrSum += (int)attrs[i];
    for (i = 0; i < list_78->count; i++) {
        RGE_Action_Object* u = (RGE_Action_Object*)list_78->items[i];
        n += u->PathTime_48E9F0();
        pos += u->world_x_38;
        pos += u->world_y_alias_3c;
        pos += u->world_z_40;
    }
    total_14 = n;
    total_18 = (int)(pos * 1000.0f);
    return n;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC250 — clamp and scale one attribute through the +0xA8 array.
MATCH_FUNC(0x4AC250)
void RGE_Player::SetAttr_4AC250(short i, float v)
{
    if (i < 0 || i >= attr_count)
        return;
    attrs[i] = v;
    if (!field_4)
        return;
    if (i == 0 || i == 1 || i == 2 || i == 3) {
        if (v > 0.0f && field_60[i] > 0.0f)
            field_50[i] = v * field_60[i];
        if (field_50[i] > attrs[i]) {
            if (attrs[i] < 0.0f)
                field_50[i] = 0;
            else
                field_50[i] = attrs[i];
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AC310)
void RGE_Player::AddAttr_4AC310(short i, float v, char unused)
{
    if (i < 0 || i >= attr_count)
        return;
    attrs[i] += v;
    if (!field_4)
        return;
    if (i == 0 || i == 1 || i == 2 || i == 3) {
        if (v > 0.0f && field_60[i] > 0.0f)
            field_50[i] += v * field_60[i];
        if (field_50[i] > attrs[i]) {
            if (attrs[i] < 0.0f)
                field_50[i] = 0;
            else
                field_50[i] = attrs[i];
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

// 0x4AC3E0 — bounded signed-word index; report dword i and success flag.
MATCH_FUNC(0x4AC3E0)
int C_cluster_4AC3E0::GetRecord_4AC3E0(__int16 index, int* out)
{
    if (index < 0 || index >= this->count)
        return 0;
    *out = *(int*)((char*)this->records + 4 * index);
    return 1;
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AC420)
void RGE_Player::M_4AC420(short id, int v)
{
    S622368Obj* o = masters_74[id];
    if (o != 0)
        ((S47A910*)o)->M_47A910((unsigned char)v);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AC440)
void RGE_Player::Update_4AC440()
{
    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Poll_48B5B0();
    Step_4AEE80();
    field_10 = 0;
    list_78->SweepDead_49A6A0();
    M_4ADEF0();
    if (((S4AC9Sub*)score_84)->Refresh_5D0700() == 1)
        this->SetState_4AACE0(2);
    b20 = 0;
    if (map_164)
        map_164->Scan_5DD520(member_ac);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC4B0 — drop the global 0x66DB7C owner, then flush lists 0x80 and 0x90.
MATCH_FUNC(0x4AC4B0)
void RGE_Player::M_4AC4B0()
{
    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Poll_48B5B0();
    list_80->SweepDead_49A6A0();
    field_90->Update_45DB50();
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC4E0 — stream-save the full player record in the mirror order of
// LoadState_4AB560/Load_4AB2C0: the +0xA0 byte, the tag bytes, the +0x8C player count
// through +0xD4, the +0xD8 stance block, the +0x150/+0x154 flags, the +0x98
// name with a 2-byte count (strlen+1) and its bytes, then the tagged +0xA4
// attribute count and the count*4 block at +0xA8, the +0x168/+0x16C move
// floats, the +0x170/+0x172 view shorts, the +0xA1/+0x155/+0xA2/+0xA3 bytes,
// the +0x158 owner's +4 byte, the +0x8/+0xC dwords, the four count arrays at
// +0x2D0/+0x8AC/+0x974/+0xF50, the +0x1018..+0x101E shorts, the +0x24..+0x3C
// dwords, the three 0x10 blocks at +0x40/+0x50/+0x60, the +0x174..+0x190
// floats and the +0x1020/+0x1024 dwords plus the +0x1028 byte, each group
// separated by a tag byte.
MATCH_FUNC(0x4AC4E0)
void RGE_Player::Save_4AC4E0(int stream)
{
    sub_4BEBD0(stream, (char*)this + 0xA0, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, diplomacy, world_8c->player_count_48);
    sub_4BEBD0(stream, (char*)this + 0xD8, 0x24);
    sub_4BEBD0(stream, (char*)this + 0x150, 4);
    sub_4BEBD0(stream, (char*)this + 0x154, 1);
    short n = (short)(strlen(str_98) + 1);
    sub_4BEBD0(stream, &n, 2);
    if (n > 0)
        sub_4BEBD0(stream, str_98, n);
    sub_4BEBD0(stream, &g_6536d5, 1);
    sub_4BEBD0(stream, &attr_count, 4);
    sub_4BEBD0(stream, &g_6536d6, 1);
    if (attr_count > 0)
        sub_4BEBD0(stream, attrs, attr_count * 4);
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, &view_x_168, 4);
    sub_4BEBD0(stream, &view_y_16c, 4);
    sub_4BEBD0(stream, &view_170, 2);
    sub_4BEBD0(stream, &view_172, 2);
    sub_4BEBD0(stream, (char*)this + 0xA1, 1);
    sub_4BEBD0(stream, (char*)this + 0x155, 1);
    sub_4BEBD0(stream, (char*)this + 0xA2, 1);
    sub_4BEBD0(stream, (char*)this + 0xA3, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
    unsigned char owner;
    if (color_table_158)
        owner = (unsigned char)color_table_158->type_04;
    else
        owner = 0;
    sub_4BEBD0(stream, &owner, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, &field_8, 4);
    sub_4BEBD0(stream, &field_c, 4);
    sub_4BEBD0(stream, type_count_2d0, 0x5dc);
    sub_4BEBD0(stream, class_count_8ac, 0xc8);
    sub_4BEBD0(stream, type_count2_974, 0x5dc);
    sub_4BEBD0(stream, class_count2_f50, 0xc8);
    sub_4BEBD0(stream, &field_1018, 2);
    sub_4BEBD0(stream, &field_101a, 2);
    sub_4BEBD0(stream, &field_101c, 2);
    sub_4BEBD0(stream, &field_101e, 2);
    sub_4BEBD0(stream, (char*)this + 0x24, 4);
    sub_4BEBD0(stream, (char*)this + 0x28, 4);
    sub_4BEBD0(stream, (char*)this + 0x2c, 4);
    sub_4BEBD0(stream, (char*)this + 0x30, 4);
    sub_4BEBD0(stream, (char*)this + 0x34, 4);
    sub_4BEBD0(stream, (char*)this + 0x38, 4);
    sub_4BEBD0(stream, (char*)this + 0x3c, 4);
    sub_4BEBD0(stream, (char*)this + 0x40, 0x10);
    sub_4BEBD0(stream, (char*)this + 0x50, 0x10);
    sub_4BEBD0(stream, (char*)this + 0x60, 0x10);
    sub_4BEBD0(stream, &scroll_dx_174, 4);
    sub_4BEBD0(stream, &scroll_dy_178, 4);
    sub_4BEBD0(stream, &scroll_end_x_17c, 4);
    sub_4BEBD0(stream, &scroll_end_y_180, 4);
    sub_4BEBD0(stream, &scroll_start_x_184, 4);
    sub_4BEBD0(stream, &scroll_start_y_188, 4);
    sub_4BEBD0(stream, &scroll_time_18c, 4);
    sub_4BEBD0(stream, &scroll_elapsed_190, 4);
    sub_4BEBD0(stream, &f1020, 4);
    sub_4BEBD0(stream, &f1024, 4);
    sub_4BEBD0(stream, &f1028, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AC890 — stream-load the +0x70 object table (each slot becomes 1 when the
// stored record is non-null, or the file's value), then the two map helpers and
// the three item lists, one tagged byte before each group.
MATCH_FUNC(0x4AC890)
void RGE_Player::LoadObjTable_4AC890(int stream)
{
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, &obj_count, 4);
    if (obj_count > 0) {
        int i;
        int v;
        for (i = 0; i < obj_count; i++) {
            v = (int)masters_74[i];
            if (v != 0)
                v = 1;
            sub_4BEBD0(stream, &v, 4);
        }
        sub_4BEBD0(stream, &g_6536d4, 1);
        short k;
        for (k = 0; k < obj_count; k++) {
            if (masters_74[k]) {
                sub_4BEBD0(stream, &g_6536d5, 1);
                ((S622368ObjVT*)masters_74[k])->V14(stream);
                sub_4BEBD0(stream, &g_6536d6, 1);
            }
        }
    }
    sub_4BEBD0(stream, &g_6536d4, 1);
    visible_88->Save_5DDAC0(stream);
    map_164->Save_5DD490(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
    list_78->Save_49A610(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
    list_7c->Save_49A610(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
    list_80->Save_49A610(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AC9F0)
void RGE_Player::Call_4AC9F0(int v)
{
    ((S4AC9Sub*)score_84)->V3(v);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

MATCH_FUNC(0x4ACA10)
void RGE_Player::Set_4ACA10(unsigned short a, unsigned short b)
{
    view_170 = a;
    view_172 = b;
}

// 0x4ACA30 — set the position, clamped to [0, size-1] of the map; ignored
// while the player settings say paused (+0x4 > 0, +0x528) unless forced or
// +0x29 of the owner is set. The 0.0f literal folds onto 0x61C584.
MATCH_FUNC(0x4ACA30)
void RGE_Player::SetPos_4ACA30(float x, float y, int force)
{
    TCommandLog* s = g_comm_handler_664520->cmdLog_1610;
    if (s->playing_4 > 0 && s->field_528 != 0 && force == 0 && world_8c->game_state_29 == 0)
        return;
    view_x_168 = x;
    view_y_16c = y;
    if (x < 0.0f)
        view_x_168 = 0.0f;
    else if (x > (float)(((S622368Map34*)world_8c->map_34)->w_08 - 1))
        view_x_168 = (float)(((S622368Map34*)world_8c->map_34)->w_08 - 1);
    if (y < 0.0f)
        view_y_16c = 0.0f;
    else if (y > (float)(((S622368Map34*)world_8c->map_34)->h_0c - 1))
        view_y_16c = (float)(((S622368Map34*)world_8c->map_34)->h_0c - 1);
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ACB10 — call slot +0x70 on every object of the +0x78 list.
MATCH_FUNC(0x4ACB10)
void RGE_Player::M_4ACB10()
{
    for (int i = 0; i < list_78->count; i++)
        list_78->items[i]->V70();
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

// 0x4ACB40 — +0x158 = owner table +0x7C entry i.
MATCH_FUNC(0x4ACB40)
void RGE_Player::SetTab_4ACB40(unsigned char i)
{
    color_table_158 = world_8c->colors_7c[i];
}

// 0x4ACB60 — owner link id: +0x158 entry's +0x04, or -1.
MATCH_FUNC(0x4ACB60)
int S4ACB60::Get_4ACB60()
{
    return owner_links_158 != 0 ? owner_links_158->owner_4 : -1;
}

// 0x4ACB80 — reset-slot one: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACB80)
void RGE_Player::SetOne_4ACB80()
{
    if (b_a2 == 0)
        SetState_4AACE0(1);
}

// 0x4ACBA0 — reset-slot two: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACBA0)
void RGE_Player::SetTwo_4ACBA0()
{
    if (b_a2 == 0)
        SetState_4AACE0(2);
}

// 0x4ACBC0 — reset slot one on this player, then per other player: slot one
// when both sides are valid (+0x154) and neither holds the other in its +0xD4
// table, else slot two.
MATCH_FUNC(0x4ACBC0)
void RGE_Player::M_4ACBC0()
{
    SetOne_4ACB80();
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (i == player_id)
            continue;
        if (b154 != 0 && Stance_4AD440(i) == 0 &&
            world_8c->players_4c[i]->Stance_4AD440(player_id) == 0 &&
            world_8c->players_4c[i]->b154 != 0)
            world_8c->players_4c[i]->SetOne_4ACB80();
        else
            world_8c->players_4c[i]->SetTwo_4ACBA0();
    }
}

// 0x4ACC60 — clear gate -> the +0x84 score subobject's 0x5D17D0 state query;
// gate value 2 reports true without the query.
MATCH_FUNC(0x4ACC60)
bool RGE_Player::Check_4ACC60()
{
    if (b_a2 != 2)
        return ((S4ACC84*)score_84)->Check_5D17D0();
    return true;
}

// 0x4ACC80 — reset/scan gate: with +0xA2 == 2 or a <=1 player count it returns
// the true flag untouched; otherwise it zeroes `out` and scans players 1..count-1,
// failing when a player with a zero +0xD4 byte also reports nonzero through
// 4AD440(player_id) or a zero +0x154 flag; `start` preserves the caller's `*out`
// so only an unchanged counter returns true. The `o` copy of `out` frees the
// argument home for `ret` (original keeps ret at [esp+0x14]).
MATCH_FUNC(0x4ACC80)
char RGE_Player::M_4ACC80(int* out)
{
    int start = *out;
    int* o = out;
    char ret = 1;
    if (b_a2 != 2) {
        *o = 0;
        for (int i = 1; i < world_8c->player_count_48; i++) {
            if (diplomacy[i] == 0 &&
                (world_8c->players_4c[i]->Stance_4AD440(player_id) != 0 ||
                 world_8c->players_4c[i]->b154 == 0)) {
                ret = 0;
                break;
            }
            (*o)++;
        }
    }
    if (start >= 0 && *o != start)
        return 0;
    return ret;
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ACD30)
unsigned char RGE_Player::State_4ACD30()
{
    int v = -1;
    int i;
    unsigned char valid;
    char lost;
    do {
        if (b_a2 == 2)
            break;
        if (!((S4ACC84*)score_84)->Check_5D17D0())
            break;
        valid = b154;
        lost = 0;
        if (valid != 0) {
            for (i = 1; i < world_8c->player_count_48; i++) {
                if (i == player_id || diplomacy[i] == 0) {
                    if (!world_8c->players_4c[i]->M_4ACC80(&v)) {
                        lost = 1;
                        break;
                    }
                }
            }
        }
        if (b154 != 0) {
            if (lost != 0)
                break;
            for (i = 1; i < world_8c->player_count_48; i++) {
                if (diplomacy[i] == 0) {
                    if (!world_8c->players_4c[i]->Check_4ACC60())
                        goto end;
                }
            }
        } else if (lost != 0)
            break;
        this->SetState_4AACE0(1);
        world_8c->game_over_2a = 2;
    } while (0);
end:
    return b_a2;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ACE30)
void RGE_Player::Notify_4ACE30(short id, short cls, int a, short b)
{
    int i = 0;
    if (id >= 0 && id < obj_count) {
        if (!masters_74[id])
            return;
        if (list_78) {
            for (i = 0; i < list_78->count; i++) {
                S622368Item* it = list_78->items[i];
                if (it->type_8 == masters_74[id])
                    it->V50(a, b);
            }
        }
        if (list_7c) {
            for (i = 0; i < list_7c->count; i++) {
                S622368Item* it = list_7c->items[i];
                if (it->type_8 == masters_74[id])
                    it->V50(a, b);
            }
        }
        ((S622368ObjVT*)masters_74[id])->V08(a, b);
        return;
    }
    if (cls < 0)
        return;
    for (int j = 0; j < obj_count; j++) {
        if (masters_74[j] && masters_74[j]->s16 == cls) {
            if (list_78) {
                for (i = 0; i < list_78->count; i++) {
                    S622368Item* it = list_78->items[i];
                    if (it->type_8 == masters_74[j])
                        it->V50(a, b);
                }
            }
            if (list_7c) {
                for (i = 0; i < list_7c->count; i++) {
                    S622368Item* it = list_7c->items[i];
                    if (it->type_8 == masters_74[j])
                        it->V50(a, b);
                }
            }
            ((S622368ObjVT*)masters_74[j])->V08(a, b);
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ACFC0)
void RGE_Player::Notify_4ACFC0(short id, short cls, int a, short b)
{
    int i;
    if (id >= 0 && id < obj_count) {
        if (!masters_74[id])
            return;
        if (list_78) {
            for (i = 0; i < list_78->count; i++) {
                S622368Item* it = list_78->items[i];
                if (it->type_8 == masters_74[id])
                    it->V54(a, b);
            }
        }
        if (list_7c) {
            for (i = 0; i < list_7c->count; i++) {
                S622368Item* it = list_7c->items[i];
                if (it->type_8 == masters_74[id])
                    it->V54(a, b);
            }
        }
        ((S622368ObjVT*)masters_74[id])->V0C(a, b);
        return;
    }
    if (cls < 0)
        return;
    for (int j = 0; j < obj_count; j++) {
        if (masters_74[j] && masters_74[j]->s16 == cls) {
            if (list_78) {
                for (i = 0; i < list_78->count; i++) {
                    S622368Item* it = list_78->items[i];
                    if (it->type_8 == masters_74[j])
                        it->V54(a, b);
                }
            }
            if (list_7c) {
                for (i = 0; i < list_7c->count; i++) {
                    S622368Item* it = list_7c->items[i];
                    if (it->type_8 == masters_74[j])
                        it->V54(a, b);
                }
            }
            ((S622368ObjVT*)masters_74[j])->V0C(a, b);
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AD150)
void RGE_Player::Notify_4AD150(short id, short cls, int a, short b)
{
    int i;
    if (id >= 0 && id < obj_count) {
        if (!masters_74[id])
            return;
        if (list_78) {
            for (i = 0; i < list_78->count; i++) {
                S622368Item* it = list_78->items[i];
                if (it->type_8 == masters_74[id])
                    it->V58(a, b);
            }
        }
        if (list_7c) {
            for (i = 0; i < list_7c->count; i++) {
                S622368Item* it = list_7c->items[i];
                if (it->type_8 == masters_74[id])
                    it->V58(a, b);
            }
        }
        ((S622368ObjVT*)masters_74[id])->V10(a, b);
        return;
    }
    if (cls < 0)
        return;
    for (int j = 0; j < obj_count; j++) {
        if (masters_74[j] && masters_74[j]->s16 == cls) {
            if (list_78) {
                for (i = 0; i < list_78->count; i++) {
                    S622368Item* it = list_78->items[i];
                    if (it->type_8 == masters_74[j])
                        it->V58(a, b);
                }
            }
            if (list_7c) {
                for (i = 0; i < list_7c->count; i++) {
                    S622368Item* it = list_7c->items[i];
                    if (it->type_8 == masters_74[j])
                        it->V58(a, b);
                }
            }
            ((S622368ObjVT*)masters_74[j])->V10(a, b);
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD2E0 — vtable slot +0xA0: gate on both type records, notify each list
// (0x78 then 0x7C) item whose type equals objs[a1] through the item slot
// +0x60 with objs[a2]; then adjust both per-type count tables by the type's
// base id (or a1 when b97 is 2/0xA) around the type's +0x04 slot call.
MATCH_FUNC(0x4AD2E0)
void RGE_Player::M_4AD2E0(short a1, short a2)
{
    if (!masters_74[a1])
        return;
    if (!masters_74[a2])
        return;
    if (list_78) {
        for (int i = 0; i < list_78->count; i++) {
            S622368Item* it = list_78->items[i];
            if (it->type_8 == masters_74[a1])
                it->V60(masters_74[a2]);
        }
    }
    if (list_7c) {
        for (int i = 0; i < list_7c->count; i++) {
            S622368Item* it = list_7c->items[i];
            if (it->type_8 == masters_74[a1])
                it->V60(masters_74[a2]);
        }
    }
    S622368Obj* t = masters_74[a1];
    short idx = t->s12;
    if (t->b97 == 2 || t->b97 == 0xA)
        idx = a1;
    short c1 = type_count_2d0[idx];
    if (c1 > 0)
        Count_4AEA70(a1, -c1);
    short c2 = type_count2_974[idx];
    if (c2 > 0)
        Count_4AEB80(a1, -c2);
    ((S622368ObjVT*)masters_74[a1])->V04(masters_74[a2]);
    if (c1 > 0)
        Count_4AEA70(a1, c1);
    if (c2 > 0)
        Count_4AEB80(a1, c2);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

// 0x4AD420/0x4AD430 — set/get the +0x154 per-player valid flag byte.
MATCH_FUNC(0x4AD420)
void RGE_Player::ResetStance_4AD420(char v)
{
    b154 = v;
}

MATCH_FUNC(0x4AD430)
unsigned char RGE_Player::Valid_4AD430()
{
    return b154;
}

// 0x4AD440 — byte table at +0xD4 indexed by the index argument.
MATCH_FUNC(0x4AD440)
char RGE_Player::Stance_4AD440(int index)
{
    char* base = diplomacy;
    return base[index];
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD450 — record a player's stance byte and its 0..4 class, then notify
// every object of list 0 through the item slot +0x9C.
MATCH_FUNC(0x4AD450)
void RGE_Player::SetDiplomacy_4AD450(int p, char v)
{
    diplomacy[p] = v;
    if (p == 0) {
        stance_d8[0] = p;
    } else if (p == player_id) {
        stance_d8[p] = 1;
    } else if (v == 0) {
        stance_d8[p] = 2;
    } else if (v == 1) {
        stance_d8[p] = 3;
    } else {
        stance_d8[p] = 4;
    }
    for (int i = 0; i < list_78->count; i++)
        list_78->items[i]->V9C(p, v);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AD4F0)
RGE_Static_Object* RGE_Player::Make_4AD4F0(int id, float a, float b, float c, int d)
{
    if (id >= 0 && masters_74[id])
        return ((S622368ObjVT*)masters_74[id])->V1C(this, a, b, c);
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD530 — set the seven +0x194 shorts to -1, zero +0x24C and +0x1A4, and
// clear the +0x1A8 int[40] and +0x250 char[0x7F] arrays. Matched with plain
// loops (VC6 turns them into rep stosd / stosw / stosb); memset on the char
// array schedules `mov ecx, 0x1f` before the `lea edi` and misses.
MATCH_FUNC(0x4AD530)
void RGE_Player::ResetSelection_4AD530()
{
    field_194[0] = -1;
    field_194[1] = -1;
    field_194[2] = -1;
    field_194[3] = -1;
    field_194[4] = -1;
    field_194[5] = -1;
    field_194[6] = -1;
    sel_count_24c = 0;
    selected_1a4 = 0;
    int i;
    for (i = 0; i < 40; i++)
        sel_list_1a8[i] = 0;
    for (i = 0; i < 0x7f; i++)
        field_250[i] = 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD5A0 — queue o (0x4AD680) and, for our own unit, everything idle of
// the same group (when > 10) or formation; o becomes the current entry.
MATCH_FUNC(0x4AD5A0)
int RGE_Player::SelectGroup_4AD5A0(S622368Item* item, int restart)
{
    RGE_Static_Object* o = (RGE_Static_Object*)item;
    if (!o)
        return 0;
    if (o->selected_36 & 1)
        return 1;
    if (!SelectAdd_4AD680(item, restart))
        return 0;
    if (o->owner_0c != this)
        return 1;
    unsigned char grp = o->sel_group_37;
    int key = -1;
    if (o->HasGroup_52C040())
        key = o->group_id_78;
    if (grp > 10 || key != -1) {
        for (int i = 0; i < list_78->count; i++) {
            RGE_Static_Object* p = (RGE_Static_Object*)list_78->items[i];
            if (p == o || (p->selected_36 & 1) || p->object_state_48 > 2)
                continue;
            if ((grp && p->sel_group_37 == grp) || (key != -1 && p->group_id_78 == key)) {
                if (!SelectAdd_4AD680((S622368Item*)p, 0))
                    break;
            }
        }
    }
    selected_1a4 = (int)o;
    return 1;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD680 — append o to the selection list (max 40) as the current entry,
// playing its selection sound when restarting; a queued-but-pending (+0x36
// bit 8) unit is only re-armed. Units sharing o's formation key follow it.
MATCH_FUNC(0x4AD680)
int RGE_Player::SelectAdd_4AD680(S622368Item* item, int restart)
{
    RGE_Static_Object* o = (RGE_Static_Object*)item;
    if (o) {
        g_65e578 = -1;
        g_772248 = 0;
        if (o->selected_36 & 1) {
            if (o->selected_36 & 8) {
                o->selected_36 = 1;
                if (restart && o->object_state_48 <= 2 && o->master_08->selection_sound_40) {
                    S622368QOwner* own = ((S622368QOwner*)o->owner_0c);
                    if ((RGE_Player*)own == this || own->player_id == 0)
                        o->master_08->selection_sound_40->Play_51FF10(1, 0, 0, own->b155, own->b_a1);
                }
            }
            return 1;
        }
        if (sel_count_24c < 40) {
            sel_list_1a8[sel_count_24c] = (int)o;
            selected_1a4 = (int)o;
            sel_count_24c++;
            o->selected_36 = 1;
            if (restart && o->object_state_48 <= 2 && o->master_08->selection_sound_40) {
                S622368QOwner* own = ((S622368QOwner*)o->owner_0c);
                if ((RGE_Player*)own == this || own->player_id == 0)
                    o->master_08->selection_sound_40->Play_51FF10(1, 0, 0, own->b155, own->b_a1);
            }
            if (o->HasGroup_52C040()) {
                int key = o->group_id_78;
                if (key != -1) {
                    for (int i = 0; i < list_78->count; i++) {
                        if (sel_count_24c >= 40)
                            break;
                        RGE_Static_Object* p = (RGE_Static_Object*)list_78->items[i];
                        if (p && p != o && !(p->selected_36 & 1) && p->HasGroup_52C040() && p->group_id_78 == key) {
                            sel_list_1a8[sel_count_24c] = (int)p;
                            sel_count_24c++;
                            p->selected_36 = 1;
                        }
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD800 — empty the selection list: clear each live entry's +0x36 flag
// and its slot, then the counts.
MATCH_FUNC(0x4AD800)
void RGE_Player::SelectClear_4AD800()
{
    if (sel_count_24c <= 0)
        return;
    short j = 0;
    selected_1a4 = 0;
    short i = 0;
    for (; j < 40; j++) {
        if (i >= sel_count_24c)
            break;
        int* p = &sel_list_1a8[j];
        if (*p) {
            ((char*)ADDR(*p))[0x36] = 0;
            i++;
            *p = 0;
        }
    }
    sel_count_24c = 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD860 — locate the +0x1A8 slot that holds `o` among the first field_24c
// non-null slots (scanning at most 40) and re-init it through 0x4AD8B0.
MATCH_FUNC(0x4AD860)
void RGE_Player::SelectRemove_4AD860(S622368Item* o)
{
    int n = sel_count_24c;
    if (n <= 0)
        return;
    short j = 0;
    short i = 0;
    for (; j < 40; j++) {
        if (i >= n)
            break;
        S622368Item* s = (S622368Item*)ADDR(sel_list_1a8[j]);
        if (s) {
            if (s == o) {
                SelectDrop_4AD8B0(j);
                return;
            }
            i++;
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AD8B0)
void RGE_Player::SelectDrop_4AD8B0(short i)
{
    int e = sel_list_1a8[i];
    if (e == 0)
        return;
    g_65e578 = 0;
    ((char*)ADDR(sel_list_1a8[i]))[0x36] = 0;
    sel_list_1a8[i] = 0;
    sel_count_24c--;
    short j = i;
    for (; j < sel_count_24c; j++)
        sel_list_1a8[j] = sel_list_1a8[j + 1];
    sel_list_1a8[j] = 0;
    if (selected_1a4 == e) {
        selected_1a4 = 0;
        for (short k = i; k >= 0; k--) {
            if (sel_list_1a8[k]) {
                selected_1a4 = sel_list_1a8[k];
                return;
            }
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AD970 — assign a control group: id -1 picks the first free group number
// (11..126, else rebuild the used-map from the object list and take 1..126),
// a given id first clears it from every object; then stamp every queued own
// entry (not +0x36 bit 8) with it (id -1 leaves groups 1..9 alone).
MATCH_FUNC(0x4AD970)
int RGE_Player::Select_4AD970(int id)
{
    unsigned char grp = 0;
    if (sel_count_24c == 0)
        return 0;
    if (id == -1) {
        int i;
        for (i = 11; i < 0x7f; i++) {
            if (!field_250[i]) {
                grp = (unsigned char)i;
                field_250[i] = 1;
                break;
            }
        }
        if (i == 0x7f) {
            for (i = 1; i < 0x7f; i++)
                field_250[i] = 0;
            for (int k = 0; k < list_78->count; k++) {
                grp = list_78->items[k]->b37;
                if (grp && !field_250[grp])
                    field_250[grp] = 1;
            }
            for (i = 1; i < 0x7f; i++) {
                if (!field_250[i]) {
                    grp = (unsigned char)i;
                    field_250[i] = 1;
                    break;
                }
            }
            if (i == 0x7f)
                return 0;
        }
    } else {
        grp = (unsigned char)id;
        for (int k = 0; k < list_78->count; k++) {
            RGE_Static_Object* u = (RGE_Static_Object*)list_78->items[k];
            if (u->sel_group_37 == (unsigned char)id)
                u->sel_group_37 = 0;
        }
    }
    int j = 0;
    int n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        RGE_Static_Object* p = (RGE_Static_Object*)ADDR(sel_list_1a8[j]);
        if (p && p->owner_0c == this && !(p->selected_36 & 8)) {
            n++;
            if (id != -1 || !p->sel_group_37 || p->sel_group_37 > 9)
                p->sel_group_37 = grp;
        }
    }
    return 1;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADAD0 — queue every +0x78 object whose +0x37 group byte is c: the
// first one restarts the queue (unless the current entry is ours with the
// same +0x95 rank) through 0x4AD680(o, 1), the rest append (0x4AD680(o, 0)).
// 1 when something was queued.
MATCH_FUNC(0x4ADAD0)
int RGE_Player::SelectGroupId_4ADAD0(char c)
{
    int first = 1;
    for (int i = 0; i < list_78->count; i++) {
        S622368Ent* o = (S622368Ent*)list_78->items[i];
        if (((char*)o)[0x37] != c)
            continue;
        if (first) {
            S622368Ent* cur = (S622368Ent*)selected_1a4;
            if (cur) {
                if ((RGE_Player*)cur->owner_c != this || MinB95_4ADD10() != o->rec_8->interaction_mode_95)
                    SelectClear_4AD800();
            }
            if (!SelectAdd_4AD680((S622368Item*)o, 1))
                break;
            first = 0;
        } else if (!SelectAdd_4AD680((S622368Item*)o, 0))
            return 1;
    }
    if (!first)
        return 1;
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADB70/0x4ADBC0/0x4ADC10/0x4ADC60 — is there a queued entry whose type
// record has id +0x10 / +0x16 / class byte +0x97, or that is `o` itself?
MATCH_FUNC(0x4ADB70)
int RGE_Player::HasId_4ADB70(short id)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(sel_list_1a8[j]);
        if (s) {
            n++;
            if (s->rec_8->id_10 == id)
                return 1;
        }
    }
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ADBC0)
int RGE_Player::HasId16_4ADBC0(short id)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(sel_list_1a8[j]);
        if (s) {
            n++;
            if (s->rec_8->cls_16 == id)
                return 1;
        }
    }
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ADC10)
int RGE_Player::HasClass_4ADC10(unsigned char c)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(sel_list_1a8[j]);
        if (s) {
            if (s->rec_8->interface_kind_97 == c)
                return 1;
            n++;
        }
    }
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ADC60)
int RGE_Player::Has_4ADC60(S622368Item* o)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        S622368Item* s = (S622368Item*)ADDR(sel_list_1a8[j]);
        if (s) {
            if (s == o)
                return 1;
            n++;
        }
    }
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADCB0 — the class byte (+0x97) shared by every queued entry, else 0.
MATCH_FUNC(0x4ADCB0)
unsigned char RGE_Player::CommonClass_4ADCB0()
{
    unsigned char v = 0;
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(sel_list_1a8[j]);
        if (s) {
            if (n != 0 && s->rec_8->interface_kind_97 != v)
                return 0;
            v = s->rec_8->interface_kind_97;
            n++;
        }
    }
    return v;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADD10 — the smallest +0x95 byte among the queued entries (0 if none).
MATCH_FUNC(0x4ADD10)
unsigned char RGE_Player::MinB95_4ADD10()
{
    unsigned char m = 0xff;
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= sel_count_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(sel_list_1a8[j]);
        if (s) {
            if (s->rec_8->interaction_mode_95 < m)
                m = s->rec_8->interaction_mode_95;
            n++;
        }
    }
    return (m == 0xff) ? (unsigned char)0 : m;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ADD70)
bool RGE_Player::GetSelected_4ADD70(int* outArr, short* outCount, short a3, short a4,
                          short a5, short a6, char a7, char a8)
{
    short found = 0;
    *outArr = 0;
    *outCount = 0;
    if (sel_count_24c == 0)
        return false;
    if (a3 == -1)
        a3 = 3;
    short cls = a6;
    if (cls == 2)
        cls = 10;
    int seen = 0;
    for (int j = 0; j < 40; j++) {
        if (seen >= sel_count_24c)
            break;
        S622368Item* s = (S622368Item*)ADDR(sel_list_1a8[j]);
        if (s) {
            do {
                if (s->b48 != 2)
                    break;
                if (s->owner_c != (S622368Owner*)this && !a7)
                    break;
                S622368Obj* r = s->type_8;
                if ((short)r->b95 < a3 && player_id != 0)
                    break;
                if (a4 != -1 && r->s16 != (short)(unsigned char)a4)
                    break;
                if (a5 != -1 && r->s10 != (short)(unsigned char)a5)
                    break;
                if (a6 != -1 && r->b97 != (char)a6)
                    break;
                if (cls != -1 && r->b97 != (char)cls)
                    break;
                if (r->type < 0x28)
                    break;
                if (a8 != 0 && r->s16 == 0x3a)
                    break;
                if (a8 == 2 && ((RGE_Static_Object*)s)->HasGroup_52C040())
                    break;
                g_73e29c[found] = sel_list_1a8[j];
                found++;
            } while (0);
            seen++;
        }
    }
    if (found == 0)
        return false;
    *outArr = (int)(g_73e29c);
    *outCount = found;
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ADEF0)
void RGE_Player::M_4ADEF0()
{
    short i = 0, n = 0;
    for (; i < 40; i++) {
        if (n >= sel_count_24c)
            break;
        S622368Slot* s = (S622368Slot*)ADDR(sel_list_1a8[i]);
        if (s) {
            if (s->b48 < 7 && s->f20 == 0)
                n++;
            else
                SelectDrop_4AD8B0(i);
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADF40 — reset the first four +0x194 short sentinels to -1.
MATCH_FUNC(0x4ADF40)
int RGE_Player::Reset_4ADF40()
{
    int result = -1;
    this->field_194[0] = -1;
    this->field_194[1] = -1;
    this->field_194[2] = -1;
    this->field_194[3] = -1;
    return result;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADF60 — clear the +0x37 flag of each live selected entry.
MATCH_FUNC(0x4ADF60)
void RGE_Player::ClearSelGroup_4ADF60()
{
    int i = 0;
    int n = 0;
    for (; i < 40; i++)
    {
        if (n >= sel_count_24c)
            return;
        char* e = (char*)sel_list_1a8[i];
        if (e)
        {
            n++;
            e[0x37] = 0;
        }
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4ADF90)
int __stdcall RGE_Player::GetHelp_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                   int* p6, int* p7)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    *p6 = 0;
    *p7 = 0;
    return 0;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4ADFB0 — out query (-1,-1,-1,-1,0,0), then slot +0xBC on the returned object
// and relay (out0, out1, a1, a2, a3) to the world sub's 0x43D830.
MATCH_FUNC(0x4ADFB0)
bool RGE_Player::CmdMove_4ADFB0(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V47();
        ((S622368WorldSub*)world_8c->sim_68)->SendMove_43D830(l0, l1, a1, a2, a3);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE030 — out query (-1,-1,-1,-1,0,0), then the +0xC8 query on the returned
// object; when it yields a pointer, call its +0x30 slot with `this`, relay
// (out0, out1, a1, a2, a3) to the world sub's 0x43D6D0, then for every element
// of the out array notify through the own +0x30 slot with the item/unit fields.
MATCH_FUNC(0x4AE030)
bool RGE_Player::CmdWork_4AE030(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        S622368Act2* e = ((C_vt622368_VT*)*(void**)l0)->V50(a1, a2, a3, 0);
        if (e)
            e->V30(this);
        ((S622368WorldSub*)world_8c->sim_68)->Send02_43D6D0(l0, l1, (void*)a1, a2, a3);
        if (a1) {
            for (int i = 0; i < (short)l1; i++) {
                int* p = ((int**)l0)[i];
                S622368Ent* u = (S622368Ent*)a1;
                ((C_vt622368_VT*)this)->s93(player_id, p[1], 0x2bd, u->id_4,
                    u->owner_c->player_id, u->f38, u->f3c, 1.0f,
                    u->rec_8->line_of_sight_2c * 0.5f, 0, 0, 0x64);
            }
        }
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE130 — out query (-1,-1,-1,-1,0,0), then a 4-argument +0xC8 query on the
// returned object; when that yields a pointer, call its +0x30 slot with `this`,
// then relay (out0, out1, a1, a2, a3) to the world sub's 0x43D500.
MATCH_FUNC(0x4AE130)
bool RGE_Player::CmdOrder_4AE130(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        S622368Act2* e = ((C_vt622368_VT*)*(void**)l0)->V50(a1, a2, a3, 0);
        if (e)
            e->V30(this);
        ((S622368WorldSub*)world_8c->sim_68)->SendOrder_43D500((int*)l0, l1, a1, a2, a3);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE1C0 — same 0x43D500 relay as 0x4AB0B0, but always reports success.
MATCH_FUNC(0x4AE1C0)
bool RGE_Player::CmdOrder_4AE1C0(int a1, int a2, int a3, int a4)
{
    int t = a1;
    ((S622368WorldSub*)world_8c->sim_68)->SendOrder_43D500(&t, 1, a2, a3, a4);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE200 — own-slot +0xA8 out query with (3,-1,-1,-1,0,0), then slot +0xB8
// on the returned object and relay (out0, out1) to the world sub's 0x43D620.
MATCH_FUNC(0x4AE200)
bool RGE_Player::CmdStop_4AE200()
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 3, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendStop_43D620(l0, l1);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE260 — gate on a valid type id and an existing type record, then relay
// (a1, player, a2, a3, a4) to the world sub-object's 0x43D950.
MATCH_FUNC(0x4AE260)
bool RGE_Player::CmdCreate_4AE260(int a1, int a2, int a3, int a4)
{
    short id = (short)a1;
    if (id != -1) {
        if (masters_74[id]) {
            ((S622368WorldSub*)world_8c->sim_68)->Send04_43D950(a1, (short)player_id, a2, a3, a4);
            return true;
        }
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE2B0 — relay an id and a nonzero float to the world sub-object's
// 0x43D9A0; -1 or a zero float returns false.
MATCH_FUNC(0x4AE2B0)
bool RGE_Player::CmdAddAttr_4AE2B0(int id, float v)
{
    if (id != -1 && v != 0.0f) {
        ((S622368WorldSub*)world_8c->sim_68)->SendAddAttribute_43D9A0(player_id, id, v);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE2F0 — gate on id != -1, a nonzero float and a float above the +0xA8
// attribute table entry for `a2`, then relay (player, a1, a2, a3) to the world
// sub-object's polymorphic +0x10 slot.
MATCH_FUNC(0x4AE2F0)
bool RGE_Player::M_4AE2F0(int a1, int a2, float a3)
{
    if (a2 != -1 && a3 != 0.0f && a3 <= attrs[a2]) {
        ((S622368SubVT*)world_8c->sim_68)->V10(player_id, a1, a2, a3);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE350 — relay a player order to the world sub-object's 0x43DC40 when the
// +0xA2 paused gate is clear.
MATCH_FUNC(0x4AE350)
bool RGE_Player::CmdResign_4AE350(int a, int b)
{
    if (b_a2 == 0) {
        ((S622368WorldSub*)world_8c->sim_68)->SendResign_43DC40(player_id, a, b);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE730 — three-argument relay to the world sub-object's 0x43E320.
// 0x4AE390 — own-slot +0xA8 out query with (-1,-1,-1,-1,0,0), then slot +0xB8
// on the returned object and relay (out0, out1, (int)a1, (int)a2) to 0x43DCF0.
MATCH_FUNC(0x4AE390)
bool RGE_Player::Cmd10_4AE390(float a1, float a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendWaypoint_43DCF0(l0, l1, (int)a1, (int)a2);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE410 — own-slot +0xA8 out query with (4,-1,-1,4,0,0), then slot +0xB8
// on the returned object and relay (out0, out1, a1) to the world sub's 0x43DEC0.
MATCH_FUNC(0x4AE410)
bool RGE_Player::CmdStance_4AE410(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 4, -1, -1, 4, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendStance_43DEC0(l0, l1, a1);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE480 — own-slot +0xA8 out query with (4,-1,-1,-1,0,2), then slot +0xB8
// on the returned object and relay (out0, out1, a1) to the world sub's 0x43DF60.
MATCH_FUNC(0x4AE480)
bool RGE_Player::CmdGuard_4AE480(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 4, -1, -1, -1, 0, 2)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendGuard_43DF60(l0, l1, a1);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE4F0 — same out query as 0x4AE480, relayed to the world sub's 0x43E010.
MATCH_FUNC(0x4AE4F0)
bool RGE_Player::CmdFollow_4AE4F0(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 4, -1, -1, -1, 0, 2)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendFollow_43E010(l0, l1, a1);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE560 — own-slot +0xA8 out query with (4,-1,-1,-1,0,0), then slot +0xB8
// on the returned object and relay (out0, out1, a1, a2, a3) to world sub's 0x43E0C0.
MATCH_FUNC(0x4AE560)
bool RGE_Player::CmdPatrol_4AE560(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 4, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendPatrol_43E0C0(l0, l1, a1, a2, a3);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE5E0 — same out query as 0x4AE560 with two int args, relayed to 0x43E1A0.
MATCH_FUNC(0x4AE5E0)
bool RGE_Player::Cmd16_4AE5E0(int a1, int a2)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 4, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->Send16_43E1A0(l0, l1, a1, a2);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE650 — out query (4,-1,-1,-1,0,1), relay (out0, out1, player, a1) to 0x43E240.
MATCH_FUNC(0x4AE650)
bool RGE_Player::CmdFormation_4AE650(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->GetSelected_A8(&l0, &l1, 4, -1, -1, -1, 0, 1)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sim_68)->SendFormation_43E240(l0, l1, (char)player_id, a1);
        return true;
    }
    return false;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE6C0 — for every list-0 item linked to `a1` that carries both the +1 and
// +8 update flags, clamp its +0x37 stance byte and re-init through 0x4AD860;
// then relay (player, a1) to the world sub-object's 0x43E2E0 and return true.
MATCH_FUNC(0x4AE6C0)
bool RGE_Player::Cmd18_4AE6C0(int a1)
{
    for (int i = 0; i < list_78->count; i++) {
        S622368Item* it = list_78->items[i];
        if (it) {
            if (it->linked_78 == a1) {
                if (it->b37 > 9)
                    it->b37 = 0;
                if (it->b36 & 1) {
                    if (it->b36 & 8)
                        SelectRemove_4AD860(it);
                }
            }
        }
    }
    ((S622368WorldSub*)world_8c->sim_68)->Send18_43E2E0((char)player_id, a1);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AE730)
bool RGE_Player::Cmd19_4AE730(int a, int b)
{
    ((S622368WorldSub*)world_8c->sim_68)->Send19_43E320((char)player_id, a, b);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE760 — three-argument relay to the world sub-object's 0x43E440.
MATCH_FUNC(0x4AE760)
bool RGE_Player::Cmd1E_4AE760(int a, int b)
{
    ((S622368WorldSub*)world_8c->sim_68)->Send1E_43E440((char)player_id, a, b);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE790 — two-argument relay to the world sub-object's 0x43E360.
MATCH_FUNC(0x4AE790)
bool RGE_Player::Cmd1A_4AE790(int a)
{
    ((S622368WorldSub*)world_8c->sim_68)->Send1A_43E360((char)player_id, a);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE7B0 — six-argument relay to the world sub-object's 0x43E3A0.
MATCH_FUNC(0x4AE7B0)
bool RGE_Player::Cmd1C_4AE7B0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    ((S622368WorldSub*)world_8c->sim_68)->Send1C_43E3A0((char)player_id, a1, a2, a3, a4, a5, a6);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE7F0 — two-argument relay to the world sub-object's 0x43E400.
MATCH_FUNC(0x4AE7F0)
bool RGE_Player::Cmd1D_4AE7F0(int a)
{
    ((S622368WorldSub*)world_8c->sim_68)->Send1D_43E400((char)player_id, a);
    return true;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AE810)
int RGE_Player::Added_4AE810(void* obj, int a, int b)
{
    S622368Ent* e = (S622368Ent*)obj;
    Count_4AEA70(e->rec_8->id_10, 1);
    Count_4AEB80(e->rec_8->id_10, 1);
    int r;
    if (a)
        r = list_7c->Add_49A260(obj);
    else if (b)
        r = list_80->Add_49A260(obj);
    else
        r = list_78->Add_49A260(obj);
    ((S622368WorldVT*)world_8c)->Added_114(obj);
    return r;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AE880)
void RGE_Player::Removed_4AE880(void* obj, int a, int b, int c)
{
    S622368Ent* e = (S622368Ent*)obj;
    Count_4AEA70(e->rec_8->id_10, -1);
    Count_4AEB80(e->rec_8->id_10, -1);
    if (a)
        list_7c->Remove_49A310(obj, c);
    else if (b)
        list_80->Remove_49A310(obj, c);
    else
        list_78->Remove_49A310(obj, c);
    ((S622368WorldVT*)world_8c)->Removed_118(e->id_4);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AE900)
void RGE_Player::Notify_4AE900(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AE910)
int RGE_Player::M_4AE910()
{
    return visible_88->Fill_5DDB90(1);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AE920 — release the owned +0x88 0x38-byte object (its dtor then free) and
// build a fresh one from the +0x8C world's +0x34 map, passing this as parent.
MATCH_FUNC(0x4AE920)
void RGE_Player::FreeVisible_4AE920()
{
    T5DDB90* old = visible_88;
    if (old != 0)
    {
        old->D_5DDA80();
        sub_5F90B0(old);
    }
    visible_88 = new T5DDB90(world_8c->map_34, this);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AE9A0)
void RGE_Player::NewScore_4AE9A0(int a1, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    score_84 = new TNew4AE9A0(this, a1, a2, a3);
#endif
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AEA10)
void RGE_Player::NewScore_4AEA10()
{
#ifndef MATCHED_NATIVE
    score_84 = new TNew4AEA10(this);
#endif
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AEA70 — add delta to the +0x2D0 counters for type id: resolve the base
// type (+0x12 unless +0x97 is 2/10), follow a type-0x50 redirect (+0x1C6),
// bump the per-type and (when 0<=class<100 and counted) per-class word, then
// the +0x1018/+0x101A totals for type >= 0x46 outside classes 27/39.
// Indexing the member table directly (no cached local) is what matches.
MATCH_FUNC(0x4AEA70)
void RGE_Player::Count_4AEA70(int id, int delta)
{
    if (id < 0 || id >= 750)
        return;
    if (!masters_74[id])
        return;
    char k = masters_74[id]->b97;
    if (k != 2 && k != 10)
        id = masters_74[id]->s12;
    S622368Obj* o = masters_74[id];
    if (!o)
        return;
    int counts = 1;
    if (o->type == 0x50) {
        short u = o->s1c6;
        if (u != -1) {
            id = u;
            if (!masters_74[id])
                return;
        }
        if (o->s1f8 != -1 && o->s1d0 == -1)
            counts = 0;
    }
    type_count_2d0[id] += delta;
    int cls = masters_74[id]->s16;
    if (cls < 0 || cls >= 100 || !counts)
        return;
    class_count_8ac[cls] += delta;
    S622368Obj* o2 = masters_74[id];
    if (o2->type < 0x46 || cls == 27 || cls == 39)
        return;
    if (o2->s180 == 0x76)
        field_101a += delta;
    else if (o2->s180 != -1)
        field_1018 += delta;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AEB80 — add delta to the +0x974 counters for type id: resolve the base
// type (+0x12 unless +0x97 is 2/10), follow a type-0x50 redirect (+0x1C6),
// bump the per-type and (when 0<=class<100 and counted) per-class word, then
// the +0x101C/+0x101E totals for type >= 0x46 outside classes 27/39.
// Indexing the member table directly (no cached local) is what matches.
MATCH_FUNC(0x4AEB80)
void RGE_Player::Count_4AEB80(int id, int delta)
{
    if (id < 0 || id >= 750)
        return;
    if (!masters_74[id])
        return;
    char k = masters_74[id]->b97;
    if (k != 2 && k != 10)
        id = masters_74[id]->s12;
    S622368Obj* o = masters_74[id];
    if (!o)
        return;
    int counts = 1;
    if (o->type == 0x50) {
        short u = o->s1c6;
        if (u != -1) {
            id = u;
            if (!masters_74[id])
                return;
        }
        if (o->s1f8 != -1 && o->s1d0 == -1)
            counts = 0;
    }
    type_count2_974[id] += delta;
    int cls = masters_74[id]->s16;
    if (cls < 0 || cls >= 100 || !counts)
        return;
    class_count2_f50[cls] += delta;
    S622368Obj* o2 = masters_74[id];
    if (o2->type < 0x46 || cls == 27 || cls == 39)
        return;
    if (o2->s180 == 0x76)
        field_101e += delta;
    else if (o2->s180 != -1)
        field_101c += delta;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AEC90)
float RGE_Player::Get40_4AEC90(int i)
{
    if (i == 0 || i == 1 || i == 2 || i == 3)
        return field_40[i];
    return g_61c584;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
MATCH_FUNC(0x4AECC0)
float RGE_Player::Get50_4AECC0(int i)
{
    if (i == 0 || i == 1 || i == 2 || i == 3)
        return field_50[i];
    return g_61c584;
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
// 0x4AECF0 — set the +0x60 percentage (0..100, stored * 0.01) of resource
// i (0..3).
MATCH_FUNC(0x4AECF0)
void RGE_Player::SetPct_4AECF0(int i, int v)
{
    if (i == 0 || i == 1 || i == 2 || i == 3) {
        if (v < 0)
            v = 0;
        else if (v > 100)
            v = 100;
        field_60[i] = v * 0.01f;
    }
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)

// 0x4AED50 — clear one of the four +0x50 float slots by index (0..3); the
// index is returned.
MATCH_FUNC(0x4AED50)
unsigned RGE_Player::Clear_4AED50(unsigned a2)
{
    unsigned result = a2;
    if (a2 == 0 || a2 == 1 || a2 == 2 || a2 == 3)
        this->field_50[a2] = 0;
    return result;
}

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
#pragma function(memcpy)
#pragma intrinsic(sqrt)
MATCH_FUNC(0x4AED80)
void RGE_Player::ScrollTo_4AED80(float x, float y)
{
    scroll_start_x_184 = view_x_168;
    scroll_start_y_188 = view_y_16c;
    scroll_end_x_17c = x;
    if (x < 0.0f)
        scroll_end_x_17c = 0;
    if ((float)((S622368Map34*)world_8c->map_34)->w_08 <= scroll_end_x_17c)
        scroll_end_x_17c = (float)((S622368Map34*)world_8c->map_34)->w_08 - 1.0f;
    scroll_end_y_180 = y;
    if (y < 0.0f)
        scroll_end_y_180 = 0;
    if ((float)((S622368Map34*)world_8c->map_34)->h_0c <= scroll_end_y_180)
        scroll_end_y_180 = (float)((S622368Map34*)world_8c->map_34)->h_0c - 1.0f;
    scroll_elapsed_190 = 0;
    float dx = scroll_dx_174 = scroll_end_x_17c - view_x_168;
    float dy = scroll_dy_178 = scroll_end_y_180 - view_y_16c;
    scroll_time_18c = (float)sqrt(dx * dx + dy * dy);
}
#undef C622368_VIEW_FIELDS
#pragma intrinsic(memcpy)
#pragma intrinsic(sqrt)

// 0x4AEE80 — advance the eased move: past the end (or with no time left)
// snap to the end point and clear the duration; otherwise advance elapsed by
// rate*duration*(3*remaining/duration + 0.5) and place at start + t*delta.
// `k` must be split into two statements or VC6 evaluates rate*duration first.
MATCH_FUNC(0x4AEE80)
void RGE_Player::Step_4AEE80()
{
    if (scroll_time_18c > 0.0f) {
        float r;
        if (scroll_time_18c * 0.5f < scroll_elapsed_190)
            r = scroll_time_18c - scroll_elapsed_190;
        else
            r = scroll_elapsed_190;
        if (r < 0.0f) {
            view_x_168 = scroll_end_x_17c;
            view_y_16c = scroll_end_y_180;
            Set_4ACA10((unsigned short)view_x_168, (unsigned short)view_y_16c);
            scroll_time_18c = 0.0f;
            return;
        }
        float k = r / scroll_time_18c;
        k = k * 3.0f + 0.5f;
        scroll_elapsed_190 += k * (world_8c->delta_sec_a8 * scroll_time_18c);
        float f = scroll_elapsed_190 / scroll_time_18c;
        float x = f * scroll_dx_174 + scroll_start_x_184;
        view_x_168 = x;
        view_y_16c = f * scroll_dy_178 + scroll_start_y_188;
        Set_4ACA10((unsigned short)x, (unsigned short)view_y_16c);
    }
}
