// C_vt6205D0 — 190-slot unit class (kind byte +0x4E = 0x19) derived from the
// sim base C_vt61DA40 (dtor 0x45D0F0 -> 0x41A150, init 0x41A210, update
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
class C_vt6205D0;
struct T6205D0Map {
    char pad_00[0x8e8c];
    T6205D0Tile** rows_8e8c;      // +0x8E8C
    char pad_8e90[0x8edc - 0x8e90];
    T6205D0LosOffsets** los_8edc; // +0x8EDC
};
struct T6205D0Tile {              // 28 bytes
    char pad_00[0x0d];
    unsigned char obj_count_0d;   // +0x0D
    char pad_0e[0x14 - 0x0e];
    C_vt6205D0** objs_14;         // +0x14
    char pad_18[0x1c - 0x18];
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct T6205D0Master {
    char pad_00[0x18];
    int sprite_18;                // +0x18
};
struct T6205D0Civ {
    char pad_00[0x1c];
    unsigned char color_1c;       // +0x1C
};
struct T6205D0Player {
    char pad_00[0x70];
    int master_count_70;          // +0x70
    T6205D0Master** masters_74;   // +0x74
    char pad_78[0x8c - 0x78];
    C_vt62D238* world_8c;       // +0x8C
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
    C_vt62B0A8* type_08;         // +0x08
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
MATCH_FUNC(0x45CEA0)
C_vt6205D0_Ctor_45CEA0::C_vt6205D0_Ctor_45CEA0(int a1, int a2, float a3, float a4, int a5, int a6, T6205D0Target* t)
    : C_vt6205D0_Base(a1, a2, a3, a4, a5, 0)
{
    C_vt6205D0* self = (C_vt6205D0*)this;
    *(int*)this = 0x6205d0;
    self->target_a8 = 0;
    self->civ_ac = 0;
    self->type_b0 = 0;
    self->owner_b4 = 0;
    self->vis_b8 = 0;
    self->seen_bc = 0;
    self->mask_c0 = 0;
    self->b_c4 = 0;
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
            self->sprite_10 = t->owner_0c->masters_74[t->type_08->f1f8]->sprite_18;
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
        self->b_c4 = tg->type_08->minimap_mode_96;
        if (self->b_c4 == 3)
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
// 0x45D110 — load constructor: base load ctor 0x41A160(fd, a2, 0), clear the
// fields, with a3 the 0x45D520 load; then read the saved target id, the
// colour bytes, type, owner, and (data 7.06 / 9.09 on) the mask and radius.
#include "gfx/C_vt6205D0_Ctor_45D110.hpp"
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
MATCH_FUNC(0x45D110)
C_vt6205D0_Ctor_45D110::C_vt6205D0_Ctor_45D110(int fd, int a2, int a3)
    : C_vt6205D0_LBase(fd, a2, 0)
{
    C_vt6205D0* self = (C_vt6205D0*)this;
    *(int*)this = 0x6205d0;
    self->target_a8 = 0;
    self->civ_ac = 0;
    self->type_b0 = 0;
    self->owner_b4 = 0;
    self->vis_b8 = 0;
    self->seen_bc = 0;
    self->mask_c0 = 0;
    self->b_c4 = 0;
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
    sub_4BE980(fd, &self->b_c4, 1);
    sub_4BE980(fd, &self->color_c5, 4);
    sub_4BE980(fd, &v, 4);
    self->type_b0 = (C_vt62B0A8*)v;
    sub_4BE980(fd, &self->owner_b4, 4);
    if (g_6611fc >= 7.06f)
        sub_4BE980(fd, &self->mask_c0, 4);
    if (g_6611fc >= 9.09f)
        sub_4BE980(fd, &self->radius_c6, 1);
}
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
MATCH_FUNC(0x45D280)
void C_vt6205D0::Reinit_45D280(int a1, int a2, float x, float y, int a5, T6205D0Target* t)
{
    target_a8 = 0;
    civ_ac = 0;
    type_b0 = 0;
    owner_b4 = 0;
    vis_b8 = 0;
    seen_bc = 0;
    mask_c0 = 0;
    b_c4 = 0;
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
            sprite_10 = t->owner_0c->masters_74[t->type_08->f1f8]->sprite_18;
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
        b_c4 = tg->type_08->minimap_mode_96;
        if (b_c4 == 3)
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

// 0x45D7A0 — save: base save 0x41A3B0, the target id (or -1 - owner when
// gone), colour bytes, type id, owner, (7.06+) mask and the radius.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern float g_6611fc;
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45D7A0)
void C_vt6205D0::Save_45D7A0(int fd)
{
    int v;
    Save_41A3B0(fd);
    if (target_a8)
        v = target_a8->id_04;
    else
        v = -1 - owner_b4;
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, &b_c4, 1);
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

// 0x45D4B0 — init: base init, kind 0x19, bind the visibility cell.
MATCH_FUNC(0x45D4B0)
int C_vt6205D0::Init_45D4B0(int a1, int a2, float x, float y, int a5)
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
int C_vt6205D0::Load_45D520(int a1, int a2)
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
void C_vt6205D0::Relink_45D580()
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
            type_b0 = (C_vt62B0A8*)p->masters_74[m];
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
char C_vt6205D0::Update_45D630()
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
        for (int i = 1; i <= ((T6205D0Map*)owner_0c->world_8c->map_34)->los_8edc[radius_c6 - 1]->count_00; i++)
            vis |= g_77227C[((T6205D0Map*)owner_0c->world_8c->map_34)->los_8edc[radius_c6 - 1]->cell_08[i - 1].dy + y]
                           [((T6205D0Map*)owner_0c->world_8c->map_34)->los_8edc[radius_c6 - 1]->cell_08[i - 1].dx + x];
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

// 0x45D880 — meet the other kind-0x19 objects of the same group on our tile:
// same owner -> remove it; else both learn of each other's owner.
MATCH_FUNC(0x45D880)
void C_vt6205D0::Meet_45D880()
{
    T6205D0Tile* t = &((T6205D0Map*)owner_0c->world_8c->map_34)->rows_8e8c[(int)y_3c][(int)x_38];
    int count = t->obj_count_0d;
    if (count == 0)
        return;
    for (int i = 0; i < count; i++) {
        C_vt6205D0* o = t->objs_14[i];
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
