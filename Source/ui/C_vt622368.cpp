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

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4BEBD0 — stream read helper (stream, dst, size).
extern void __cdecl sub_4BEBD0(int stream, void* dst, int size);
extern unsigned char g_6536d4;
extern unsigned char g_6536d5;
extern unsigned char g_6536d6;
extern int g_73e29c[];            // 4ADD70 collected-entry table

// 0x4AB240 — increment the dword at +0x10.

class T4AA600SlotVT {
public:
    virtual void V00(); virtual void V04();
    virtual void V08(short id, void* player);  // +0x08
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
extern float g_6611fc;            // loaded save version
extern float g_622364;
extern float g_622360;
extern float g_62235c;
extern float g_622358;

#include "types/engine-late/C_cluster_5D03A0.h"
#include "engine-late/C_visgrid.hpp"
#include "gfx/C_cluster_45DAB0.hpp"
#include "engine-late/C_objlists.hpp"

#include "app/C_vt61CE24.hpp"   // unit class (slot +0x210, +0x38..+0x40)

// 0x4AEC90 / 0x4AECC0 — the +0x40 / +0x50 per-resource floats (0..3), else 0.
extern float g_61c584;  // 0.0f

// Queue-side view of a unit (0x4AD5A0/0x4AD680): +0x36 queued flags, +0x37
// group byte, +0x48 state, +0x78 formation key, 0x52C040 "can group".
#include "ui/C_cluster_51FB60.hpp"
#include "ui/C_vt621200.hpp"   // folded: S622368QRec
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

#include "engine-late/C_vt62D238.hpp"   // folded: T4AB9A0World, T4ABBD0World

extern float g_6611fc;            // save-file version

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
