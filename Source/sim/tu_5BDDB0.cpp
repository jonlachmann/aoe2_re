// S5BE940 — scenario trigger effect (methods 0x5BE8D0..0x5BEC40), moved out
// of free_sim.cpp. Layout and notes: sim/S5BE940.hpp.
#include "Function.hpp"
#include "globals.hpp"
#include "game/C_cluster_422A40.hpp"
#include "crt/crt_callees.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "sim/S5BE940.hpp"

extern void __cdecl sub_499C40(void** dst, char* src);   // replace heap string

extern double g_scenario_version_65dcf8;                                   // scenario file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write

// 0x5BDDB0 — ctor: field table, +0x08, no type / texts / units, fields -1.
MATCH_FUNC(0x5BDDB0)
S5BE940* S5BE940::Init_5BDDB0(int** table, int a2)
{
    array_0 = (S5BEItem**)table;
    type_4 = 0;
    field_6c = 0;
    field_70 = 0;
    field_8 = a2;
    field_68 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    return this;
}

#ifndef MATCHED_NATIVE   // guest file I/O / heap
// 0x5BDDF0 — load ctor: type, fields (16 before version 1.0+, else counted),
// the two texts and the unit list (one id before version 1.1).
MATCH_FUNC(0x5BDDF0)
S5BE940* S5BE940::Load_5BDDF0(int fd, int** table, int a3)
{
    array_0 = (S5BEItem**)table;
    field_8 = a3;
    type_4 = 0;
    field_6c = 0;
    field_70 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    sub_4BE980(fd, &type_4, 4);
    if (g_scenario_version_65dcf8 <= 1.0) {
        sub_4BE980(fd, (int*)this + 3, 0x40);
    } else {
        int n;
        sub_4BE980(fd, &n, 4);
        sub_4BE980(fd, (int*)this + 3, n * 4);
        for (; n < 0x17; n++)
            ((int*)this)[3 + n] = -1;
    }
    field_68 = 0;
    int len;
    sub_4BE980(fd, &len, 4);
    if (len > 0) {
        field_6c = (void*)(int)calloc_5F8FF0(1, len);
        sub_4BE980(fd, field_6c, len);
    }
    sub_4BE980(fd, &len, 4);
    if (len > 0) {
        field_70 = (void*)(int)calloc_5F8FF0(1, len);
        sub_4BE980(fd, field_70, len);
    }
    if (g_scenario_version_65dcf8 <= 1.1f) {
        if (numSelected_1c > -1) {
            AddUnit_5BEA60(numSelected_1c);
            numSelected_1c = 1;
        }
    } else if (numSelected_1c > 0) {
        field_68 = (void*)(int)new_5F8F60(numSelected_1c * 4);
        sub_4BE980(fd, field_68, numSelected_1c * 4);
    }
    return this;
}

// 0x5BDF70 — free the two texts and the unit list.
MATCH_FUNC(0x5BDF70)
void S5BE940::Free_5BDF70()
{
    if (field_70)
        free_5F90B0(field_70);
    if (field_6c)
        free_5F90B0(field_6c);
    if (field_68)
        free_5F90B0(field_68);
}

// 0x5BDFB0 — save: type, field count 23 + fields, the texts (length incl.
// NUL, 0 = none) and the unit list.
// The field count is its own local (it takes fd's dead home; n then gets
// the push ecx slot).
MATCH_FUNC(0x5BDFB0)
void S5BE940::Save_5BDFB0(int fd)
{
    int n;
    int cnt;
    sub_4BEBD0(fd, &type_4, 4);
    cnt = 0x17;
    sub_4BEBD0(fd, &cnt, 4);
    sub_4BEBD0(fd, (int*)this + 3, 0x5c);
    if (field_6c)
        n = strlen((char*)field_6c) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, field_6c, n);
    if (field_70)
        n = strlen((char*)field_70) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, field_70, n);
    if (field_68)
        sub_4BEBD0(fd, field_68, numSelected_1c * 4);
}
#endif

// 0x5BE0A0 — execute: validate (0x5BEC70, which resolves the units, object
// and players), then run the effect by type 1..23: diplomacy, research, chat,
// sound, tribute, gate unlock / lock, trigger on / off, AI goal, create,
// task, victory, kill, remove, view, unload, ownership, patrol, instructions
// on / off, freeze, advanced buttons. Always 1.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_vt62B5A0.hpp"
#include "sim/S5BFCC0.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "sim/C_vt62C7CC.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "game/C_cluster_422A40.hpp"
#include "game/C_vt61E8A0.hpp"
#include "ui/C_vt622368.hpp"
#include "ui/C_scr_game.hpp"
#include "app/C_vt61CE24.hpp"
#include "globals.hpp"
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
typedef int (__cdecl* Sprintf3_5BE0A0)(char* dst, char* fmt, int a);
// local view kept: the master's +0x24 create slot (TB5Proto has no vtable) and
// the unit AI's +0x54 slot (T61CE24AI has none modelled)
class T5BE0A0Master { public: virtual void V00(); virtual void V04(); virtual void V08();
    virtual void V0C(); virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20();
    virtual char Make_24(TRIBE_Player* p, float x, float y, int a, int b, int c, int d, int e, int f,
                         int g, int h, int i);   // +0x24
    int pad_04[0x34 / 4 - 1];
    float size_34;                // +0x34
    float size_38;                // +0x38
};
class T5BE0A0AI { public: virtual void V00(); virtual void V04(); virtual void V08();
    virtual void V0C(); virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C(); virtual void V30();
    virtual void V34(); virtual void V38(); virtual void V3C(); virtual void V40(); virtual void V44();
    virtual void V48(); virtual void V4C(); virtual void V50();
    virtual void Freeze_54(int on);   // +0x54
};
MATCH_FUNC(0x5BE0A0)
char S5BE940::Execute_5BE0A0(RGE_Game_World* world)
{
    TB5Obj* units[300];
    char buf[100];
    TB5Obj* obj = 0;
    TRIBE_Player* p1 = 0;
    TRIBE_Player* p2 = 0;
    int count = 0;
    int i;
    float x, y, fx, fy;
    if (!Valid_5BEC70(world, (RGE_Action_Object**)units, &count, (RGE_Action_Object**)&obj,
                      (RGE_Player**)&p1, (RGE_Player**)&p2))
        return 1;
    switch (type_4) {
    case 1:
        p1->Slot_028(p2->player_id, diplomacy_18);
        return 1;
    case 2:
        p1->tech_102c->Research_5904DD((short)tech_30);
        return 1;
    case 3: {
        if (p1 != (TRIBE_Player*)g_game_6645c4->CurrentPlayer_41F840())
            return 1;
        if (stringId_34 >= 0)
            g_chat_log_664524->AddLine_422A80(0, g_game_6645c4->GetStringStatic_020(stringId_34), -1, 0);
        else
            g_chat_log_664524->AddLine_422A80(0, (char*)field_6c, -1, 0);
        TSound_Driver* snd = g_game_6645c4->soundManager_90;
        if (!snd || !field_70)
            return 1;
        ((Sprintf3_5BE0A0)sub_5FCE14)(buf, "scenario\\%s.wav", (int)field_70);
        int idx = snd->LoadEx_521090((int)buf, 1, 0, 6);
        if (idx == -1) {
            ((Sprintf3_5BE0A0)sub_5FCE14)(buf, "scenario\\%s.mp3", (int)field_70);
            idx = snd->LoadEx_521090((int)buf, 1, 0, 6);
        }
        if (idx > -1)
            snd->Play_5215F0(idx);
        return 1;
    }
    case 4: {
        if (p1 != (TRIBE_Player*)g_game_6645c4->CurrentPlayer_41F840())
            return 1;
        TSound_Driver* snd = g_game_6645c4->soundManager_90;
        if (!snd || !field_70)
            return 1;
        ((Sprintf3_5BE0A0)sub_5FCE14)(buf, "scenario\\%s.wav", (int)field_70);
        int idx = snd->LoadEx_521090((int)buf, 1, 0, 6);
        if (idx == -1) {
            ((Sprintf3_5BE0A0)sub_5FCE14)(buf, "scenario\\%s.mp3", (int)field_70);
            idx = snd->LoadEx_521090((int)buf, 1, 0, 6);
        }
        if (idx > -1)
            snd->Play_5215F0_alias(idx);
        return 1;
    }
    case 5:
        p1->Tribute_5A4E90(p2->player_id, resource_14, (float)amount_10, 0, 0);
        return 1;
    case 6:
        for (i = 0; i < count; i++)
            units[i]->Lock_2DC(0);
        return 1;
    case 7:
        for (i = 0; i < count; i++)
            units[i]->Lock_2DC(1);
        return 1;
    case 8:
        ((S5BFCC0*)((TRIBE_World*)world)->obj_298)->Get_5C06B0(triggerIndex_40)->SetState_5BFB50(1);
        return 1;
    case 9:
        ((S5BFCC0*)((TRIBE_World*)world)->obj_298)->Get_5C06B0(triggerIndex_40)->SetState_5BFB50(0);
        return 1;
    case 10:
        p1->M_5A10E0(aiGoal_0c);
        return 1;
    case 11: {
        T5BE0A0Master* m = (T5BE0A0Master*)((TB5Proto**)p1->masters_74)[unitConst_24];
        if (!m)
            return 1;
        x = (float)locX_44;
        y = (float)locY_48;
        if (m->size_34 != 1.0f && m->size_34 != 2.0f)
            x += 0.5f;
        if (m->size_38 != 1.0f && m->size_38 != 2.0f)
            y += 0.5f;
        if (!m->Make_24(p1, x, y, 0, 0, 1, 0, 0, 1, 1, 0, 0))
            p1->Make_4AD4F0(unitConst_24, x, y, 0, 1);
        return 1;
    }
    case 12:
        for (i = 0; i < count; i++)
            if (units[i]->proto_08->type_04 != 0x3c)
                units[i]->Task_A0(obj, (float)locX_44, (float)locY_48, 0.0f);
        return 1;
    case 13:
        p1->SetOne_4ACB80();
        return 1;
    case 14:
        for (i = 0; i < count; i++)
            units[i]->Vb5_1d();
        return 1;
    case 15:
        for (i = 0; i < count; i++)
            units[i]->Built_70();
        return 1;
    case 16:
        p1->ScrollTo_4AED80((float)locX_44, (float)locY_48);
        return 1;
    case 17:
        for (i = 0; i < count; i++) {
            TB5Obj* u = units[i];
            unsigned char t = u->proto_08->type_04;
            if (t == 0x50) {
                if (u->kids_24) {
                    for (int k = u->kids_24->count_04 - 1; k >= 0; k--) {
                        TB5Obj* c = u->kids_24->items_00[k];
                        if (!u->EjectUnit_530460(c, (int)0xBF800000, (int)0xBF800000))
                            break;
                    }
                }
            } else if (t == 0x46) {
                u->Set_52C120();
                TRIBE_Player* o = u->owner_0c;
                o->Forward_4AB020(o->player_id, u->id_04, 0x2d1, u->id_04, o->player_id,
                    (float)locX_44, (float)locY_48, 0, 1.0f, 1, 0, 0x64);
            }
        }
        return 1;
    case 18:
        for (i = 0; i < count; i++) {
            units[i]->Give_4C(p2);
            if (p2 == (TRIBE_Player*)g_game_6645c4->CurrentPlayer_41F840()) {
                if (units[i]->proto_08->type_04 != 0x50 || units[i]->f_1c4 == 0) {
                    g_game_6645c4->PlaySound_4222C0(0x26, 0, 0);
                    C_vt62C7CC* v = (C_vt62C7CC*)g_game_6645c4->slot_011();
                    if (v)
                        v->Flash_5D3AA0(units[i]->id_04, 0x5dc, 2, 4);
                }
            }
        }
        return 1;
    case 19: {
        fx = (float)locX_44;
        fy = (float)locY_48;
        ((RGE_Command*)g_game_6645c4->world_41C->sim_68)->SendPatrol_43E0C0((TCmdObj**)units, (short)numSelected_1c, 1,
            (int*)&fx, (int*)&fy);
        return 1;
    }
    case 20: {
        TRIBE_Screen_Game* scr = g_game_6645c4->screen_game_149c;
        if (!scr)
            return 1;
        char* text = stringId_34 >= 0 ? g_game_6645c4->GetStringStatic_020(stringId_34) : (char*)field_6c;
        int line = 0;
        if (panel_64 >= 0 && panel_64 <= 2)
            line = panel_64;
        scr->SetMessage_4DCB30(text, (int)field_70, displayTime_3c, line);
        return 1;
    }
    case 21: {
        TRIBE_Screen_Game* scr = g_game_6645c4->screen_game_149c;
        if (!scr)
            return 1;
        int line = 0;
        if (panel_64 >= 0 && panel_64 <= 2)
            line = panel_64;
        scr->ClearMessage_4DCBD0(line);
        return 1;
    }
    case 22:
        for (i = 0; i < count; i++)
            if (units[i]->proto_08->type_04 != 0x3c && units[i]->Act_52BDA0()) {
                ((T5BE0A0AI*)units[i]->Act_52BDA0())->Freeze_54(1);
                ((T61CE24AI*)units[i]->Act_52BDA0())->SetStance_4174A0(3);
            }
        return 1;
    case 23:
        g_game_6645c4->field_1C8C = 1;
        if (g_game_6645c4->screen_game_149c)
            g_game_6645c4->screen_game_149c->M_4E8570();
        return 1;
    }
    return 1;
}
#endif

// 0x5BE880 — reset: no type, all 23 int fields -1, free the two strings.
MATCH_FUNC(0x5BE880)
void S5BE940::Reset_5BE880()
{
    type_4 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    if (field_6c) {
        free_5F90B0(field_6c);
        field_6c = 0;
    }
    if (field_70) {
        free_5F90B0(field_70);
        field_70 = 0;
    }
    Clear_5BEA30();
}

MATCH_FUNC(0x5BE8D0)
void S5BE940::SetIndex_5BE8D0(int index)
{
    type_4 = index;
}

// 0x5BE8E0 — set int field index when the effect type uses it (the
// location / area / trigger / text slots have their own setters).
MATCH_FUNC(0x5BE8E0)
bool S5BE940::SetField_5BE8E0(int index, int v)
{
    S5BEItem* item = array_0[type_4];
    if (((unsigned char*)item)[index] == 0 || index == 4 || index == 0xe || index == 0xf
        || index == 0x10 || index == 0x11 || index == 0x12 || index == 0x13 || index == 0xb
        || index == 0xa)
        return false;
    ((int*)this)[(0xc / 4) + index] = v;
    return true;
}

MATCH_FUNC(0x5BE940)
bool S5BE940::Set_5BE940(int a, int b)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_e == 0)
        return false;
    locX_44 = a;
    locY_48 = b;
    return true;
}

MATCH_FUNC(0x5BE970)
bool S5BE940::Set4_5BE970(int a, int b, int c, int d)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_10 == 0)
        return false;
    areaX1_4c = a;
    areaY1_50 = b;
    areaX2_54 = c;
    areaY2_58 = d;
    return true;
}

// 0x5BE9B0 / 0x5BE9F0 — set the message / sound text (+0x6C / +0x70) and
// its id (+0x34 / +0x38) when the type uses it.
MATCH_FUNC(0x5BE9B0)
bool S5BE940::SetText_5BE9B0(char* s, int v)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_a == 0)
        return false;
    sub_499C40(&field_6c, s);
    stringId_34 = v;
    return true;
}

MATCH_FUNC(0x5BE9F0)
bool S5BE940::SetText2_5BE9F0(char* s, int v)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_b == 0)
        return false;
    sub_499C40(&field_70, s);
    field_38 = v;
    return true;
}

// 0x5BEA30 — free the +0x68 unit list and reset its count (+0x1C = -1).
MATCH_FUNC(0x5BEA30)
void S5BE940::Clear_5BEA30()
{
    if (field_68)
        free_5F90B0(field_68);
    field_68 = 0;
    numSelected_1c = -1;
}

// 0x5BEA60 — append a unit id (must exist in the world) to the +0x68 list.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: T5BEA60World
static inline RGE_Game_World* W_5BEA60() { return g_game_6645c4->world_41C; }
MATCH_FUNC(0x5BEA60)
char S5BE940::AddUnit_5BEA60(int id)
{
    if (array_0[type_4]->flag_4 == 0)
        return 0;
    if (!W_5BEA60()->GetObject_5EA420(id))
        return 0;
    int n;
    if (numSelected_1c < 1)
        n = 1;
    else
        n = numSelected_1c + 1;
    int* a = (int*)new_5F8F60(n * 4);
    if (field_68) {
        memcpy(a, field_68, numSelected_1c * 4);
        free_5F90B0(field_68);
    }
    a[n - 1] = id;
    numSelected_1c = n;
    field_68 = (void*)(int)a;
    return 1;
}
#endif

MATCH_FUNC(0x5BEB10)
bool S5BE940::Read_5BEB10(int index, int* out)
{
    S5BEItem* item = array_0[type_4];
    if (((unsigned char*)item)[index] == 0)
        return false;
    *out = ((int*)this)[(0xc / 4) + index];
    return true;
}

MATCH_FUNC(0x5BEB40)
bool S5BE940::GetBoth_5BEB40(int* a, int* b)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_e == 0)
        return false;
    *a = locX_44;
    *b = locY_48;
    return true;
}

MATCH_FUNC(0x5BEB70)
bool S5BE940::Get4_5BEB70(int* a, int* b, int* c, int* d)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_10 == 0)
        return false;
    *a = areaX1_4c;
    *b = areaY1_50;
    *c = areaX2_54;
    *d = areaY2_58;
    return true;
}

MATCH_FUNC(0x5BEBB0)
bool S5BE940::GetFlags_5BEBB0(int* a, int* b)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_a == 0)
        return false;
    *a = (int)field_6c;
    *b = stringId_34;
    return true;
}

MATCH_FUNC(0x5BEBE0)
bool S5BE940::Get2_5BEBE0(int* a, int* b)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_b == 0)
        return false;
    *a = (int)field_70;
    *b = field_38;
    return true;
}

MATCH_FUNC(0x5BEC10)
bool S5BE940::GetFlag4_5BEC10(int* a, int* b)
{
    S5BEItem* item = array_0[type_4];
    if (item->flag_4 == 0)
        return false;
    *a = (int)field_68;
    *b = numSelected_1c;
    return true;
}

MATCH_FUNC(0x5BEC40)
void S5BE940::Adjust_5BEC40(int limit)
{
    if (type_4 == 8 || type_4 == 9) {
        if (triggerIndex_40 == limit)
            triggerIndex_40 = -1;
        int value = triggerIndex_40;
        if (value > limit)
            triggerIndex_40 = value - 1;
    }
}

// 0x5BEC70 — validate the effect: a type is set, unused fields are reset to
// -1 (and the +0x6C / +0x70 texts freed), required fields set (the texts count
// for fields 10/11); with a world, field 4 resolves the +0x68 unit list,
// field 5 an object, 7/8 players, 14/15 lie inside the map. Area effects
// (row byte 4) without explicit units collect them from player 1's two unit
// lists (0x49AC80). Hands back units / count / object / players.
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
#include "engine-late/T5E5CF0Map.hpp"
#include "ui/C_cluster_49A240.hpp"
// local view kept: the player's +0x78 / +0x7C unit lists (T5E5CF0Player is TU-local in engine-late)
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100
#define F_5BEC70(i) (((&this->aiGoal_0c))[i])
// WIP: structure matches; VC6 rotates the registers (ours ebx=0/ebp=n/edi=i, original
// edi=0/ebx=n/ebp=i), so the frame slots shift, and it moves the i==11 test of
// the v==-1 branch out of line. Tried ternary / nested-if / goto forms.
// W11: logic fix: the area collect reads the p1 local, not *player1 (192 -> 125).
// An `ok` flag local (this form, 104) gives the original n=ebx/i=ebp roles
// (ralog: n splits into two webs, the n=0 web takes ebx) but materialises the
// flag (setne) and pushes `used` to dl. The goto form with the unset block at
// the end of the if(used) arm (`if (0) { unset: ... }`) gives the original's
// block layout exactly (119) but n stays one web and i takes ebx. Tried also
// `v != -1 || (i==10 && f6c) || ...` with an else arm, `goto have`, a const
// ok flag (all fold to the 125 layout).
// blk-near 2026-12-18: 13 tries + cached guided_search (no improvement), best blk 34 (baseline), no drop.
// Tried move n init after early return (39), nested duplicated tails no ok (61), hoist used (34), unsigned char used (34),
// hoist ok (34), char ok (65), ok at top (34), inline ternary (34), raw field ok values (61), pointer-arith read (34),
// void* ok (61), ok=0 at declaration (34), swapped comparison operands (34); guided_search 34 -> 34.
// 2026-12-21 (wave 5): goto-unset forms 52/65/61; `v == -1 && (i == 10 ? !f6c : (i != 11 || !f70))`
// is 31 but materialises a sete the original does not have (not kept).
// 2026-12-22 (wave 7, 34 -> 15): the unset test as `if (v == -1 && (i == 10 ? !field_6c : (i != 11 ||
// !field_70))) goto unset;` with the unset block (`if (used != 2) return 0;`) after the switch behind a
// `continue` (the original's layout: unset at the end of the if(used) arm), and in the case-4 loop
// `found = 1` written before `if (units) *out = u;` (34 -> 18 alone; NOT the binary's order: the original
// sets bl=1 after the store, the binary-order forms are 34). Left: the ternary's i == 10 arm materialises
// `sete` (if/else-if goto forms 32..44, switch 44, inline helpers 18/19), cl vs dl for `used`.
// 2026-12-22 wave 8 (15): the binary's v == -1 test is nested ifs (i == 10 -> f6c test + jmp; else i == 11 &&
// f70), and nested forms give `used` the original's cl, but lay the i == 11 arm out of line (39; swapped arms
// 43, `v != -1` else-if 32, with the found store in binary order 65); `!(i == 10 ? f6c : (i == 11 && f70))`: 15.
WIP_FUNC(0x5BEC70)
char S5BE940::Valid_5BEC70(RGE_Game_World* world, RGE_Action_Object** units, int* count, RGE_Action_Object** obj,
                           RGE_Player** player1, RGE_Player** player2)
{
    RGE_Action_Object* o = 0;
    RGE_Player* p1 = 0;
    RGE_Player* p2 = 0;
    char optional = 0;
    int set = 0;
    int n = 0;
    if (type_4 == 0)
        return 0;
    for (int i = 0; i < 0x17; i++) {
        char used = ((char*)array_0[type_4])[i];
        if (used) {
            int v = F_5BEC70(i);
            if (v == -1 && (i == 10 ? !field_6c : (i != 11 || !field_70)))
                goto unset;
            if (used == 2) {
                optional = 1;
                set++;
            }
            if (world) {
                switch (i) {
                case 4:
                    if (v > 0) {
                        RGE_Action_Object** out = units + n;
                        char found;
                        int j = 0;
                        do {
                            found = 0;
                            RGE_Action_Object* u = world->GetObject_5EA420(((int*)field_68)[j]);
                            if (u) {
                                found = 1;
                                if (units)
                                    *out = u;
                                n++;
                                out++;
                            }
                            j++;
                        } while (j < F_5BEC70(i));
                        if (!found)
                            return 0;
                    }
                    break;
                case 5:
                    o = world->GetObject_5EA420(v);
                    if (o == 0)
                        return 0;
                    break;
                case 7:
                    if (world->player_count_48 <= v)
                        return 0;
                    p1 = world->players_4c[v];
                    break;
                case 8:
                    if (world->player_count_48 <= v)
                        return 0;
                    p2 = world->players_4c[v];
                    break;
                case 14:
                    if (v >= world->map_34->width)
                        return 0;
                    break;
                case 15:
                    if (v >= world->map_34->height)
                        return 0;
                    break;
                }
            }
            continue;
        unset:
            if (used != 2)
                return 0;
        } else {
            F_5BEC70(i) = -1;
            if (i == 10) {
                if (field_6c) {
                    free_5F90B0(field_6c);
                    field_6c = 0;
                }
            } else if (i == 11) {
                if (field_70) {
                    free_5F90B0(field_70);
                    field_70 = 0;
                }
            }
        }
    }
    if (optional && set == 0)
        return 0;
    if (obj)
        *obj = o;
    if (player1)
        *player1 = p1;
    if (player2)
        *player2 = p2;
    if (array_0[type_4]->flag_4 && n == 0 && units && player1) {
        RGE_Player* pl = p1;
        n = ((C_cluster_49A240*)pl->list_78)->Collect_49AC80(unitConst_24, unitGroup_5c, 2, areaX1_4c, areaY1_50, areaX2_54, areaY2_58,
                                        unitType_60, units);
        n += ((C_cluster_49A240*)pl->list_7c)->Collect_49AC80(unitConst_24, unitGroup_5c, 2, areaX1_4c, areaY1_50, areaX2_54, areaY2_58,
                                         unitType_60, units + n);
    }
    if (count)
        *count = n;
    return 1;
}
#undef F_5BEC70
#endif
