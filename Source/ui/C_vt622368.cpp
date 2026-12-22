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

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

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

// 0x4ADD70 — collect the +0x1A8 entries matching the optional type filters:
// scan at most 40 slots but stop after field_24c non-null entries, and when an
// entry of kind 2 passes every gate store it in the 0x73E29C table. Return the
// table address and count through the two out params.
// The tier test is a signed 16-bit compare ((short)b95 < a3), the class/
// type filters compare shorts against (short)(unsigned char) args (cmp word
// with movzx dx) and bytes against (char); `found` is a short declared first,
// and the table gets the slot re-read (field_1a8[j]).
// 0x4AD8B0 — drop queue slot i: clear the entry's +0x36 flag, close the gap
// (shift the later slots down), and when it was the +0x1A4 current entry
// make the nearest live slot at or below i current.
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
extern float g_6611fc;            // save-file version
struct T4ABBD0Civ { char pad_00[0x1c]; int set_1c; };

// 0x4AC420 — index the +0x74 type-record table by the signed short id and,
// when the record exists, store the arg byte through 0x47A910 (at +0x5A when
// the +0x5B flag is clear).
#include "ui/C_vt620C7C.hpp"

#include "sim/C_vt62B5A0.hpp"   // TRIBE_Player: the stance bytes live past RGE_Player's 0x102C
// 0x5A47A0 — set one player's +0x16C6 stance byte, then map stances 1..5 to
// the 3/1/0 stance class through 0x4AD450.
MATCH_FUNC(0x5A47A0)
void TRIBE_Player::SetStance_5A47A0(short p, char v)
{
    this->stance_16c6[p] = v;
    switch ((unsigned char)v) {
    case 1:
    case 2:
        SetDiplomacy_4AD450(p, 3);
        break;
    case 3:
        SetDiplomacy_4AD450(p, 1);
        break;
    case 4:
    case 5:
        SetDiplomacy_4AD450(p, 0);
        break;
    }
}

// ---- 0x5A5B10-0x5A5B50: small player methods (formerly sim/free_sim.cpp;
// 0x5A4800..0x5A5AD0 moved to sim/C_vt62B5A0.cpp).
#include "sim/C_cluster_520CE0.hpp"

// 0x5A5B10/0x5A5B50 — player (ui/C_vt622368) start-view x/y: the position of
// the first town centre (type 0x6D) in the +0x78 object list, else the stored
// +0x170/+0x172 words.
#include "ui/C_vt622368.hpp"

MATCH_FUNC(0x5A5B10)
int TRIBE_Player::ViewX_5A5B10()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->x_38;
    return view_170;
}

MATCH_FUNC(0x5A5B50)
int TRIBE_Player::ViewY_5A5B50()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->y_3c;
    return view_172;
}
