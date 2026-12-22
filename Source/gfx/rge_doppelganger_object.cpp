// rge_doppelganger_object.cpp: TU079 of the original link order (0x45CEA0-0x45D960), low confidence; name: inferred: core vt:0x6205D0 RGE_Doppelganger_Object.
// Classes: vt:0x6205D0
// Assembled by Scripts/tu_move.py from Source/app/C_vt61DA40.cpp, Source/gfx/C_vt6205D0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_vt6205D0.cpp
// RGE_Doppelganger_Object — 190-slot unit class (kind byte +0x4E = 0x19) derived from the
// sim base RGE_Animated_Object (dtor 0x45D0F0 -> 0x41A150, init 0x41A210, update
// 0x41A2C0). It tracks which players can see its tile: +0xB8 points at its
// cell in the visibility bitmask map g_77227C[y][x].
#include "Function.hpp"
#include "C_vt6205D0.hpp"

extern int* g_77227C[];           // per-row visibility bitmasks [y][x]

struct T6205D0LosOffsets {        // map +0x8EDC[radius - 1]
    int count_00;
    int pad_04;
    struct { int dx, dy; } cell_08[1];
};
struct T6205D0Tile;
class RGE_Doppelganger_Object;
#include "ui/C_vt6213C0.hpp"   // folded: T6205D0Map
struct T6205D0Tile {              // 28 bytes
    char pad_00[0x0d];
    unsigned char obj_count_0d;   // +0x0D
    char pad_0e[0x14 - 0x0e];
    RGE_Doppelganger_Object** objs_14;         // +0x14
    char pad_18[0x1c - 0x18];
};
#include "engine-late/C_vt62D238.hpp"   // folded: T6205D0World
#include "sim/C_vt62B0A8.hpp"   // folded: T6205D0Master
struct T6205D0Civ {
    char pad_00[0x1c];
    unsigned char color_1c;       // +0x1C
};
struct T6205D0Player {
    char pad_00[0x70];
    int master_count_70;          // +0x70
    TRIBE_Master_Building_Object** masters_74;   // +0x74
    char pad_78[0x8c - 0x78];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0x124 - 0xa0];
    int explored_124;             // +0x124
    int allies_128;               // +0x128
    int ally_masks_12c[9];        // +0x12C
    char pad_150[0x158 - 0x150];
    T6205D0Civ* civ_158;          // +0x158
};
#include "sim/C_vt62B0A8.hpp"   // folded: T6205D0Type, DmMaster, O5AADType, T541A80Master, TlMaster62B214
class T6205D0Sprite {
public:
    int Take_41A6F0();
    void Set_41A740(int v);
    void Clear_41A690();
    void Add_41A760(int g, int a, int b, int c, short d);
};
struct T6205D0Target {
    char pad_00[4];
    int id_04;                    // +0x04
    TRIBE_Master_Building_Object* type_08;         // +0x08
    T6205D0Player* owner_0c;      // +0x0C
    int sprite_10;                // +0x10
    char pad_14[4];
    T6205D0Sprite* sprite_18;     // +0x18
    char pad_1c[0x35 - 0x1c];
    unsigned char color_35;       // +0x35
    char pad_36[0x48 - 0x36];
    unsigned char state_48;       // +0x48
    char pad_49[0x15c - 0x49];
    int vis_mask_15c;             // +0x15C
    unsigned char b_160;          // +0x160
    short M_52AE00();
};

extern unsigned char g_7407cc;

#ifndef MATCHED_NATIVE
// 0x45CEA0 — constructor: base 0x419FA0(a1..a5, 0) (dtor 0x41A150), clear the
// fields, with a6 the 0x45D4B0 init; copy the target's type/owner/group and
// sprite (a kind-0x50 target's master sprite unless id 0x27), colour, civ.
class C_vt6205D0_Base {
public:
    C_vt6205D0_Base(int a1, int a2, float a3, float a4, int a5, int a6);   // 0x419FA0
    ~C_vt6205D0_Base();                                                    // 0x41A150
    virtual void vslot_00();
};
class C_vt6205D0_Ctor_45CEA0 : public C_vt6205D0_Base {
public:
    C_vt6205D0_Ctor_45CEA0(int a1, int a2, float a3, float a4, int a5, int a6, T6205D0Target* t);
};
#endif

#ifndef MATCHED_NATIVE
// 0x45D110 — load constructor: base load ctor 0x41A160(fd, a2, 0), clear the
// fields, with a3 the 0x45D520 load; then read the saved target id, the
// colour bytes, type, owner, and (data 7.06 / 9.09 on) the mask and radius.
#include "gfx/C_vt6205D0_Ctor_45D110.hpp"
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
#endif

// 0x45D280 — re-init (slot): clear the fields, base init 0x41A1D0, kind 0x19,
// then take over target t as the 0x45CEA0 constructor does, binding the
// visibility cell after the colours; finish with slot +0x2F0 (0x45D880).
class V45D280Vt {
public:
    virtual void s000();
    virtual void s001();
    virtual void s002();
    virtual void s003();
    virtual void s004();
    virtual void s005();
    virtual void s006();
    virtual void s007();
    virtual void s008();
    virtual void s009();
    virtual void s010();
    virtual void s011();
    virtual void s012();
    virtual void s013();
    virtual void s014();
    virtual void s015();
    virtual void s016();
    virtual void s017();
    virtual void s018();
    virtual void s019();
    virtual void s020();
    virtual void s021();
    virtual void s022();
    virtual void s023();
    virtual void s024();
    virtual void s025();
    virtual void s026();
    virtual void s027();
    virtual void s028();
    virtual void s029();
    virtual void s030();
    virtual void s031();
    virtual void s032();
    virtual void s033();
    virtual void s034();
    virtual void s035();
    virtual void s036();
    virtual void s037();
    virtual void s038();
    virtual void s039();
    virtual void s040();
    virtual void s041();
    virtual void s042();
    virtual void s043();
    virtual void s044();
    virtual void s045();
    virtual void s046();
    virtual void s047();
    virtual void s048();
    virtual void s049();
    virtual void s050();
    virtual void s051();
    virtual void s052();
    virtual void s053();
    virtual void s054();
    virtual void s055();
    virtual void s056();
    virtual void s057();
    virtual void s058();
    virtual void s059();
    virtual void s060();
    virtual void s061();
    virtual void s062();
    virtual void s063();
    virtual void s064();
    virtual void s065();
    virtual void s066();
    virtual void s067();
    virtual void s068();
    virtual void s069();
    virtual void s070();
    virtual void s071();
    virtual void s072();
    virtual void s073();
    virtual void s074();
    virtual void s075();
    virtual void s076();
    virtual void s077();
    virtual void s078();
    virtual void s079();
    virtual void s080();
    virtual void s081();
    virtual void s082();
    virtual void s083();
    virtual void s084();
    virtual void s085();
    virtual void s086();
    virtual void s087();
    virtual void s088();
    virtual void s089();
    virtual void s090();
    virtual void s091();
    virtual void s092();
    virtual void s093();
    virtual void s094();
    virtual void s095();
    virtual void s096();
    virtual void s097();
    virtual void s098();
    virtual void s099();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual void s178();
    virtual void s179();
    virtual void s180();
    virtual void s181();
    virtual void s182();
    virtual void s183();
    virtual void s184();
    virtual void s185();
    virtual void s186();
    virtual void s187();
    virtual void Meet_2F0();      // +0x2F0 (0x45D880)
};

// 0x45D7A0 — save: base save 0x41A3B0, the target id (or -1 - owner when
// gone), colour bytes, type id, owner, (7.06+) mask and the radius.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern float g_6611fc;

// ---- from Source/app/C_vt61DA40.cpp
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61DA40.hpp"

extern float g_61dd2c;

#ifndef MATCHED_NATIVE
// 0x419FA0 — constructor: base 0x526890(a1..a5, 0), then this class's vtable
// (0x61DA40); a6 != 0 also runs the 0x41A210 setup with a1..a5. A real C++
// ctor (EH state 0 after the base); the base dtor is non-virtual so no
// deleting-dtor COMDAT shares the _419FA0 suffix.
class B419FA0 {
public:
    B419FA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B419FA0();
    virtual void V0();
};
class T_419FA0 : public B419FA0 {
public:
    T_419FA0(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_41A210(int a1, int a2, int a3, int a4, int a5);
};
#endif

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

// 0x41A2C0 — slot +0x24 update override: base update 0x529640, then the
// state 3/4 transitions and the random retarget between owner ids +0x18/+0x1C.
// Helper view of the object with its vtable (the RGE_Animated_Object shape has none).
class C_vt61DA40_UpdTgt {
public:
    virtual void V_00(); virtual void V_04();
    virtual void Set_08(float a, float b);
    virtual void V_0C(); virtual void V_10(); virtual void V_14();
    virtual unsigned char Test_18(int id);
    virtual void V_1C(); virtual void V_20(); virtual void V_24();
    virtual unsigned char Test_28(int id);
};
struct C_vt61DA40_UpdOwner {
    char pad_00[0x18];
    int id_18;
    int id_1c;
    int field_20;
};
struct C_vt61DA40_UpdInner { char pad_00[0xa8]; float field_a8; };   // +0xA8 passed as dt to slot +0x08 (0x41A890 Update(float dt, float speed))
struct C_vt61DA40_UpdOuter { char pad_00[0x8c]; C_vt61DA40_UpdInner* field_8c; };

class C_vt61DA40_Upd {
public:
    virtual void V_00(); virtual void V_04(); virtual void V_08(); virtual void V_0C();
    virtual void V_10(); virtual void V_14(); virtual void V_18(); virtual void V_1C();
    virtual void V_20(); virtual void V_24(); virtual void V_28(); virtual void V_2C();
    virtual void V_30(); virtual void V_34(); virtual void V_38(); virtual void V_3C();
    virtual void Target_40(int id);
    virtual void V_44(); virtual void V_48(); virtual void V_4C(); virtual void V_50();
    virtual void V_54(); virtual void V_58(); virtual void V_5C(); virtual void V_60();
    virtual void SetState_64(int s);
};

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
extern void __cdecl sub_5F90B0(void* p);
#include "app/C_cluster_41A150.hpp"
#endif

#undef V41A210_S8

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45CEA0)
C_vt6205D0_Ctor_45CEA0::C_vt6205D0_Ctor_45CEA0(int a1, int a2, float a3, float a4, int a5, int a6, T6205D0Target* t)
    : C_vt6205D0_Base(a1, a2, a3, a4, a5, 0)
{
    RGE_Doppelganger_Object* self = (RGE_Doppelganger_Object*)this;
    *(int*)this = 0x6205d0;
    self->target_a8 = 0;
    self->civ_ac = 0;
    self->type_b0 = 0;
    self->owner_b4 = 0;
    self->vis_b8 = 0;
    self->seen_bc = 0;
    self->mask_c0 = 0;
    self->minimap_mode_c4 = 0;
    self->color_c5 = 0;
    self->group_c8 = -1;
    self->radius_c6 = 0;
    self->hidden_c7 = 0;
    if (a6)
        self->Init_45D4B0(a1, a2, a3, a4, a5);
    self->target_a8 = t;
    if (t) {
        self->type_b0 = t->type_08;
        self->owner_b4 = t->owner_0c->id_9c;
        self->group_c8 = t->id_04;
        self->sprite_10 = t->sprite_10;
        char master = 0;
        if (t->type_08->type_04 == 0x50 && t->type_08->cls_16 != 0x27 && t->type_08->f1f8 > -1) {
            self->sprite_10 = ((int)t->owner_0c->masters_74[t->type_08->f1f8]->standing_graphic_18);
            master = 1;
        }
        unsigned char saved = g_7407cc;
        g_7407cc = 1;
        if (self->target_a8->sprite_18 != 0 && master == 0)
            self->sprite_18->Set_41A740(self->target_a8->sprite_18->Take_41A6F0());
        else {
            self->sprite_18->Clear_41A690();
            if (self->sprite_10 != 0)
                self->sprite_18->Add_41A760(self->sprite_10, 0, 0, 0, 0);
        }
        g_7407cc = saved;
        self->color_35 = self->target_a8->color_35;
        self->SetColor_52ADE0(self->target_a8->M_52AE00());
        T6205D0Target* tg = self->target_a8;
        self->civ_ac = tg->owner_0c->civ_158;
        self->minimap_mode_c4 = tg->type_08->minimap_mode_96;
        if (self->minimap_mode_c4 == 3)
            self->color_c5 = tg->type_08->minimap_color_98;
        else
            self->color_c5 = tg->owner_0c->civ_158->color_1c;
        if (self->type_b0->type_04 >= 0x32)
            self->radius_c6 = tg->b_160;
        if (tg->state_48 >= 7) {
            self->target_a8 = 0;
            self->group_c8 = -1;
        }
    } else {
        self->group_c8 = -1;
        self->type_b0 = 0;
        self->owner_b4 = 0;
        self->Kill_52A990();
    }
    self->Meet_45D880();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45D0F0)
RGE_Animated_Object* RGE_Animated_Object::D_45D0F0(int flags)
{
    ((C_cluster_41A150*)this)->M_41A150();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45D110)
C_vt6205D0_Ctor_45D110::C_vt6205D0_Ctor_45D110(int fd, int a2, int a3)
    : C_vt6205D0_LBase(fd, a2, 0)
{
    RGE_Doppelganger_Object* self = (RGE_Doppelganger_Object*)this;
    *(int*)this = 0x6205d0;
    self->target_a8 = 0;
    self->civ_ac = 0;
    self->type_b0 = 0;
    self->owner_b4 = 0;
    self->vis_b8 = 0;
    self->seen_bc = 0;
    self->mask_c0 = 0;
    self->minimap_mode_c4 = 0;
    self->color_c5 = 0;
    self->group_c8 = -1;
    self->radius_c6 = 0;
    self->hidden_c7 = 0;
    if (a3)
        self->Load_45D520(fd, a2);
    int v;
    sub_4BE980(fd, &v, 4);
    self->target_a8 = (T6205D0Target*)v;
    self->group_c8 = -1;
    sub_4BE980(fd, &self->minimap_mode_c4, 1);
    sub_4BE980(fd, &self->color_c5, 4);
    sub_4BE980(fd, &v, 4);
    self->type_b0 = (TRIBE_Master_Building_Object*)v;
    sub_4BE980(fd, &self->owner_b4, 4);
    if (g_6611fc >= 7.06f)
        sub_4BE980(fd, &self->mask_c0, 4);
    if (g_6611fc >= 9.09f)
        sub_4BE980(fd, &self->radius_c6, 1);
}
#endif

MATCH_FUNC(0x45D280)
void RGE_Doppelganger_Object::Reinit_45D280(int a1, int a2, float x, float y, int a5, T6205D0Target* t)
{
    target_a8 = 0;
    civ_ac = 0;
    type_b0 = 0;
    owner_b4 = 0;
    vis_b8 = 0;
    seen_bc = 0;
    mask_c0 = 0;
    minimap_mode_c4 = 0;
    color_c5 = 0;
    group_c8 = -1;
    radius_c6 = 0;
    hidden_c7 = 0;
    Init_41A1D0(a1, a2, x, y, a5);
    kind_4e = 0x19;
    target_a8 = t;
    if (t) {
        type_b0 = t->type_08;
        owner_b4 = t->owner_0c->id_9c;
        group_c8 = t->id_04;
        sprite_10 = t->sprite_10;
        char master = 0;
        if (t->type_08->type_04 == 0x50 && t->type_08->cls_16 != 0x27 && t->type_08->f1f8 > -1) {
            sprite_10 = ((int)(RGE_Sprite*)t->owner_0c->masters_74[t->type_08->f1f8]->standing_graphic_18);
            master = 1;
        }
        unsigned char saved = g_7407cc;
        g_7407cc = 1;
        if (target_a8->sprite_18 != 0 && master == 0)
            sprite_18->Set_41A740(target_a8->sprite_18->Take_41A6F0());
        else {
            sprite_18->Clear_41A690();
            if (sprite_10 != 0)
                sprite_18->Add_41A760(sprite_10, 0, 0, 0, 0);
        }
        g_7407cc = saved;
        color_35 = target_a8->color_35;
        SetColor_52ADE0(target_a8->M_52AE00());
        T6205D0Target* tg = target_a8;
        civ_ac = tg->owner_0c->civ_158;
        minimap_mode_c4 = tg->type_08->minimap_mode_96;
        if (minimap_mode_c4 == 3)
            color_c5 = tg->type_08->minimap_color_98;
        else
            color_c5 = tg->owner_0c->civ_158->color_1c;
        vis_b8 = &g_77227C[(int)y][(int)x];
        seen_bc = 0;
        mask_c0 = 0;
        if (type_b0->type_04 >= 0x32)
            radius_c6 = tg->b_160;
        if (tg->state_48 >= 7) {
            target_a8 = 0;
            group_c8 = -1;
        }
    } else {
        group_c8 = -1;
        type_b0 = 0;
        owner_b4 = 0;
        Remove_70();
    }
    ((V45D280Vt*)this)->Meet_2F0();
}

// 0x45D4B0 — init: base init, kind 0x19, bind the visibility cell.
MATCH_FUNC(0x45D4B0)
int RGE_Doppelganger_Object::Init_45D4B0(int a1, int a2, float x, float y, int a5)
{
    Init_41A210(a1, a2, x, y, a5);
    kind_4e = 0x19;
    vis_b8 = &g_77227C[(int)y][(int)x];
    seen_bc = 0;
    mask_c0 = 0;
    return 1;
}

// 0x45D520 — load: base load 0x41A280, kind 0x19, bind the visibility cell.
MATCH_FUNC(0x45D520)
int RGE_Doppelganger_Object::Load_45D520(int a1, int a2)
{
    Load_41A280(a1, a2);
    kind_4e = 0x19;
    vis_b8 = &g_77227C[(int)y_3c][(int)x_38];
    seen_bc = 0;
    mask_c0 = 0;
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x45D580 — after load: turn the saved target id (+0xA8; negative = player
// -1 - id) and master index (+0xB0) back into pointers; remove itself when
// the master is gone.
MATCH_FUNC(0x45D580)
void RGE_Doppelganger_Object::Relink_45D580()
{
    Relink_529AF0();
    int id = (int)target_a8;
    if (id >= 0) {
        T6205D0Target* t = Find_529B40(id);
        target_a8 = t;
        if (t) {
            group_c8 = t->id_04;
            civ_ac = t->owner_0c->civ_158;
        }
    } else {
        int pl = -1 - (int)target_a8;
        target_a8 = 0;
        group_c8 = -1;
        civ_ac = ((T6205D0Player**)owner_0c->world_8c->players_4c)[pl]->civ_158;
    }
    int m = (int)type_b0;
    if (m >= 0) {
        T6205D0Player* p = ((T6205D0Player**)owner_0c->world_8c->players_4c)[owner_b4];
        if (m < p->master_count_70) {
            type_b0 = p->masters_74[m];
            return;
        }
    }
    type_b0 = 0;
    Remove_70();
}
#endif

// 0x45D630 — slot 9 (update): remove once hidden; when the set of players
// seeing its surroundings changes, hide or remove it and tell allies.
// Matched by re-reading the LOS table through radius_c6 (no cached offsets
// pointer: frees a register) and a 1-based loop (`cmp count,1; jl` entry test).
MATCH_FUNC(0x45D630)
char RGE_Doppelganger_Object::Update_45D630()
{
    char r = Update_41A2C0();
    if (hidden_c7 && state_48 < 3) {
        Remove_70();
        return r;
    }
    if (target_a8) {
        if (target_a8->state_48 >= 7) {
            target_a8 = 0;
            group_c8 = -1;
        }
    } else
        group_c8 = -1;
    unsigned char radius = radius_c6;
    int own = *vis_b8;
    int vis = own;
    if (radius > 0) {
        int x = (int)x_38;
        int y = (int)y_3c;
        for (int i = 1; i <= ((T6205D0LosOffsets**)owner_0c->world_8c->map_34->pairs_8edc)[radius_c6 - 1]->count_00; i++)
            vis |= g_77227C[((T6205D0LosOffsets**)owner_0c->world_8c->map_34->pairs_8edc)[radius_c6 - 1]->cell_08[i - 1].dy + y]
                           [((T6205D0LosOffsets**)owner_0c->world_8c->map_34->pairs_8edc)[radius_c6 - 1]->cell_08[i - 1].dx + x];
    }
    if (vis != seen_bc) {
        int mask = owner_0c->explored_124;
        if ((vis & mask) && state_48 < 3) {
            if (radius_c6 > 0 && target_a8 && !(target_a8->vis_mask_15c & mask) && !(own & mask))
                hidden_c7 = 1;
            if (!hidden_c7)
                Remove_70();
        }
        unsigned int bits = owner_0c->allies_128 & vis;
        if (bits) {
            int* m = owner_0c->ally_masks_12c;
            do {
                if ((bits & 1) == 1)
                    mask_c0 |= *m;
                m++;
                bits >>= 1;
            } while (bits);
        }
        seen_bc = vis;
    }
    return r;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45D7A0)
void RGE_Doppelganger_Object::Save_45D7A0(int fd)
{
    int v;
    Save_41A3B0(fd);
    if (target_a8)
        v = target_a8->id_04;
    else
        v = -1 - owner_b4;
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, &minimap_mode_c4, 1);
    sub_4BEBD0(fd, &color_c5, 4);
    if (type_b0)
        v = type_b0->id_10;
    else
        v = -1;
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, &owner_b4, 4);
    if (g_6611fc >= 7.06f)
        sub_4BEBD0(fd, &mask_c0, 4);
    sub_4BEBD0(fd, &radius_c6, 1);
}
#endif

// 0x45D880 — meet the other kind-0x19 objects of the same group on our tile:
// same owner -> remove it; else both learn of each other's owner.
MATCH_FUNC(0x45D880)
void RGE_Doppelganger_Object::Meet_45D880()
{
    T6205D0Tile* t = &((T6205D0Tile**)owner_0c->world_8c->map_34->rows)[(int)y_3c][(int)x_38];
    int count = t->obj_count_0d;
    if (count == 0)
        return;
    for (int i = 0; i < count; i++) {
        RGE_Doppelganger_Object* o = t->objs_14[i];
        if (o && o->kind_4e == 0x19 && o->id_04 != id_04 && o->group_c8 == group_c8
            && o->state_48 == 2) {
            if (o->owner_0c->id_9c == owner_0c->id_9c)
                o->Remove_70();
            else {
                o->mask_c0 |= 1 << owner_0c->id_9c;
                mask_c0 |= 1 << o->owner_0c->id_9c;
            }
        }
    }
}
