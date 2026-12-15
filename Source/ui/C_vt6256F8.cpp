#include "C_vt6256F8.hpp"
#include "globals.hpp"
#include "C_pnl_btn.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl *Sprintf3Fn_4F6850)(char*, int, int);

class T4F6850Ctl {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void SetVisible_14(int v);
    void SetColor_4BBA80(int color, int b);
};
// +0xFC is far down the vtable: declare via padding slots.
class T4F6850Text : public T4F6850Ctl {
public:
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void s61(); virtual void s62();
    virtual void SetText_fc(char* text, int b);
    void M_4BBA80(int color, int shadow);
};
class T6256Label {
public:
    char pad_00[0x108];
    int field_108;                  // +0x108
    int M_4B2A10(int a1);
    int M_4B2810(int a1);
    int M_4B2A50();
    int M_4B28B0(int v);
    int M_4B2A90();
};
#include "game/C_global_66451C.hpp"   // g_664520
#include "game/S438120.hpp"
#include "sim/C_cluster_520CE0.hpp"
class T4F6850Btn { public: void M_4AF980(int v); };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4f37c0 {
public:
    void Other_4f37c0();
};
MATCH_FUNC(0x4F3440)
C_vt6256F8* C_vt6256F8::D_4F3440(int flags)
{
    ((Td4f37c0*)this)->Other_4f37c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4F37C0 — destructor: release the eight +0xDBC controls (0x4A2120), then
// the setup-screen base dtor 0x4F6080 (shadow base for the compiler-emitted
// vptr store and EH frame).
class SdBase4F37C0 {             // local view kept: real base dtor (0x4F6080) for the EH frame
public:
    virtual void Vt_00();
    ~SdBase4F37C0();
    char pad_04[0xda4 - 4];
};
class C_vt6256F8_4F37C0 : public SdBase4F37C0 {
public:
    int f_da4;                    // +0xDA4
    char pad_da8[0xdbc - 0xda8];
    void* f_dbc[8];               // +0xDBC
    virtual void Vt_00();
    ~C_vt6256F8_4F37C0();
    void Destroy_4A2120(void* slot);
};

// 0x4F3460 — constructor: setup-screen base ctor 0x4F4920, then eight hidden
// "hourglas.slp" pictures down the player column (+0xDBC), blank the eight
// +0x840 player name texts, and with a game name load it (0x4F3560).
class SdBase4F3460 {             // local view kept: real base ctor (0x4F4920) / dtor (0x4F6080) for the EH frame
public:
    virtual void Vt_00();
    SdBase4F3460();
    ~SdBase4F3460();
    char pad_04[0x840 - 4];
    T4F6850Text* name_840[8];     // +0x840
    char pad_860[0xda4 - 0x860];
};
class TPic4F3460 : public T4F6850Ctl {   // local view kept: real ctor 0x4B7F20 for the new-expression EH state
public:
    TPic4F3460();
    int M_4B8040(int a1, void* parent, int x, int y, int w, int h, char* file,
                 int id, int a9, int a10);
    char pad_04[0x244 - 4];
};
class C_vt6256F8_4F3460 : public SdBase4F3460 {
public:
    int f_da4;                    // +0xDA4
    char pad_da8[0xdbc - 0xda8];
    TPic4F3460* f_dbc[8];         // +0xDBC
    virtual void Vt_00();
    C_vt6256F8_4F3460(char* game);
    void Load_4F3560(char* game);
};
extern char g_662be0[];
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F3460)
C_vt6256F8_4F3460::C_vt6256F8_4F3460(char* game)
{
    int i;
    f_da4 = 0;
    for (i = 0; i < 8; i++) {
        f_dbc[i] = 0;
        f_dbc[i] = new TPic4F3460;
        f_dbc[i]->M_4B8040(*(int*)((char*)this + 0x20), this, 0xc6, 0x54 + i * 0x18,
                           0x64, 0x64, "hourglas.slp", 0xcf09, 1, 1);
        f_dbc[i]->SetVisible_14(0);
    }
    for (i = 0; i < 8; i++)
        name_840[i]->SetText_fc(g_662be0, 0);
    if (game)
        Load_4F3560(game);
}
#endif

// 0x4F3560 — load saved game `game` into the +0xDDC header, take over our
// name, player number and checksum, copy our civ/colour/team into the
// screen and the game object and the controls, blank the name labels,
// refresh, then mark every saved human/computer slot's state.
extern C_cluster_438F10* g_66450c;
MATCH_FUNC(0x4F3560)
void C_vt6256F8::Load_4F3560(char* game)
{
    g_66450c->Default_439410(&hdr_ddc);
    g_66450c->Load_439C90(&hdr_ddc, game);
    g_664520->M_42E2F0(hdr_ddc.players_5c4[hdr_ddc.field_590].name_10);
    g_664520->M_433520(g_664520->M_42D470(), hdr_ddc.field_590);
    g_664520->M_4329C0(hdr_ddc.field_58c + 1);
    int me = hdr_ddc.field_590;
    field_bac = hdr_ddc.players_5c4[me].civ_98;
    field_bb4 = hdr_ddc.players_5c4[me].colour_94;
    field_bb8 = hdr_ddc.players_5c4[me].team_9c;
    g_6645c4->SetByte_5BAFA0(me - 1, field_bac);
    g_6645c4->Set_5BB000(hdr_ddc.field_590 - 1, field_bb4);
    g_6645c4->Set_421C30(hdr_ddc.field_590 - 1, field_bb8);
    if (array_9c0[g_664520->M_42D470() - 1])
        array_9c0[g_664520->M_42D470() - 1]->M_4B28B0(field_bac);
    if (array_960[g_664520->M_42D470() - 1])
        array_960[g_664520->M_42D470() - 1]->M_4AF8F0(field_bb4);
    if (array_980[g_664520->M_42D470() - 1])
        array_980[g_664520->M_42D470() - 1]->SetState_F4((short)(field_bb8 - 1));
    field_da4 = 1;
    int i;
    for (i = 0; i < 8; i++)
        ((T4F6850Text*)array_840[i])->SetText_fc(g_662be0, 0);
    s87();
    s88();
    for (i = 0; i < 8; i++) {
        int p = i + 1;
        if (!field_da4)
            continue;
        int slot = g_664520->M_4323F0((char*)&hdr_ddc, p);
        if (slot == 14)
            continue;
        int st = g_664520->M_42D580(p);
        if (st == 2) {
            g_664520->M_42D5B0(p, st);
            continue;
        }
        if (!hdr_ddc.players_5c4[slot].used_00)
            continue;
        int t = hdr_ddc.players_5c4[slot].type_04;
        if (t == 2)
            g_664520->M_42D5B0(p, 3);
        else if (t == 3)
            g_664520->M_42D5B0(p, 4);
        else if (t == 4)
            g_664520->M_42D5B0(p, 3);
    }
}
MATCH_FUNC(0x4F37C0)
C_vt6256F8_4F37C0::~C_vt6256F8_4F37C0()
{
    for (int i = 0; i < 8; i++)
        Destroy_4A2120(&f_dbc[i]);
}

// 0x4F3830 — show the loaded saved game's settings in the option controls
// (map type / scenario name, the drop-downs and check buttons), all disabled.
MATCH_FUNC(0x4F3830)
void C_vt6256F8::M_4F3830()
{
    if (!field_da4)
        return;
    if (hdr_ddc.field_e00)
        Base()->field_aec->M_4B28B0(1);
    else if (hdr_ddc.field_dfc)
        Base()->field_aec->M_4B28B0(2);
    else if (hdr_ddc.field_c04) {
        Base()->field_aec->M_4B28B0(3);
        Base()->field_af4->slot_05(0);
        Base()->field_afc->slot_05(0);
        Base()->field_af0->slot_05(0);
        Base()->field_af8->slot_05(0);
        Base()->field_a14->slot_05(1);
        Base()->field_a14->slot_63(hdr_ddc.text_c08, 0);
    } else if (hdr_ddc.field_e04)
        Base()->field_aec->M_4B28B0(0);
    else
        Base()->field_aec->M_4B2810(0);
    Base()->field_aec->M_4B2AF0(1);
    Base()->field_af4->M_4B28B0(hdr_ddc.field_e0c);
    Base()->field_af4->M_4B2AF0(1);
    Base()->field_afc->M_4B28B0(hdr_ddc.field_e08);
    Base()->field_afc->M_4B2AF0(1);
    Base()->field_b04->M_4B28B0(hdr_ddc.field_e20);
    Base()->field_b04->M_4B2AF0(1);
    Base()->field_b0c->M_4B28B0(hdr_ddc.field_e1c);
    Base()->field_b0c->M_4B2AF0(1);
    Base()->field_b1c->M_4B28B0(hdr_ddc.field_e38);
    Base()->field_b1c->M_4B2AF0(1);
    if (hdr_ddc.field_e3c < 1.5)
        Base()->field_b64->M_4B28B0(0);
    else if (hdr_ddc.field_e3c > 1.5)
        Base()->field_b64->M_4B28B0(2);
    else
        Base()->field_b64->M_4B28B0(1);
    Base()->field_b64->M_4B2AF0(1);
    Base()->field_b14->M_4B28B0(hdr_ddc.field_e18);
    Base()->field_b14->M_4B2AF0(1);
    Base()->field_b24->M_4B28B0(hdr_ddc.field_e10);
    Base()->field_b24->M_4B2AF0(1);
    if (Base()->field_b2c)
        Base()->field_b2c->M_4B2AF0(1);
    if (Base()->field_b34)
        Base()->field_b34->M_4B2AF0(1);
    if (hdr_ddc.field_e10 == 7) {
        if (Base()->field_b34)
            Base()->field_b34->M_4B28B0(hdr_ddc.field_e14);
    } else if (hdr_ddc.field_e10 == 8) {
        if (Base()->field_b2c)
            Base()->field_b2c->M_4B28B0(hdr_ddc.field_e14);
    }
    Base()->field_b3c->SetState_F4(hdr_ddc.field_e24 == 0);
    Base()->field_b3c->M_4AF980(1);
    Base()->field_b7c->SetState_F4((short)hdr_ddc.field_e44);
    Base()->field_b7c->M_4AF980(1);
    Base()->field_b6c->M_4B28B0(hdr_ddc.field_e28);
    Base()->field_b6c->M_4B2AF0(1);
    Base()->field_b44->SetState_F4((short)hdr_ddc.field_e2c);
    Base()->field_b44->M_4AF980(1);
    Base()->field_b48->SetState_F4((short)hdr_ddc.field_e30);
    Base()->field_b48->M_4AF980(1);
    Base()->field_b74->SetState_F4((short)hdr_ddc.field_e40);
    Base()->field_b74->M_4AF980(1);
}

// 0x4F3B70 — slot +0x15C override (fillPlayers): with a saved game loaded,
// show each player slot's saved number, colour, team, name and civ in the
// player rows (the +0x840.. control columns of the 0x6258F8 base).
// WIP (full size, ~210 diff lines): register roles differ (original: this
// in ebp at entry, p in esi, slot in edi; ours this/edi, p/ebp, slot/esi;
// ralog: the row-pointer IV (prio 883) takes ebx, then c is coloured with
// ebp), which also stops the hoisted `push slot` before the valid/not-valid
// log branch. Drop-down fill: VC6 sinks the M_4B2910 call of the three
// type arms into one copy, the original keeps the type-3 call and lets the
// type-2/4 arm jump into the default arm's copy; the select (0x4B2A10 ->
// 0x4B2810) follows the st==2 arm in the original. Tried: nested/switch/
// goto shapes, per-arm select, callee alias for the type-3 call.
extern void __cdecl sub_4378C0(int a1, char* fmt, ...);
typedef void (__cdecl *Log4_4F3B70)(int, int, char*, int);
typedef void (__cdecl *Log5_4F3B70)(int, int, char*, int, int);
typedef void (__cdecl *LogS_4F3B70)(int, int, char*, int, char*);
typedef int (__cdecl *Sprintf2_4F3B70)(char*, char*);
typedef int (__cdecl *Sprintf3_4F3B70)(char*, char*, int);
typedef int (__cdecl *Sprintf3s_4F3B70)(char*, char*, char*);
#define REC hdr_ddc.players_5c4[slot]
WIP_FUNC(0x4F3B70)
void C_vt6256F8::M_4F3B70()
{
    char buf[500];
    if (!field_da4)
        return;
    for (int i = 0; i < 8; i++) {
        int p = i + 1;
        if (!field_da4)
            return;
        int slot = g_664520->M_4323F0((char*)&hdr_ddc, p);
        if (slot == 14 || slot < 0 || slot > 8)
            return;
        int st = g_664520->M_42D580(p);
        int mine = g_664520->M_42D470() == p;
        if (st == 2) {
            ((C_vt621F6C*)pics_dbc[i])->slot_05(0);
            Base()->field_8c0[i]->slot_05(g_6645c4->M_421860(i));
            Base()->field_8e0[i]->slot_63((char*)g_6645c4->M_4218A0(i), 0);
            Base()->field_8e0[i]->slot_05(1);
        } else {
            Base()->field_940[i]->M_5AC1C0(0);
            Base()->field_8c0[i]->slot_05(0);
            Base()->field_8e0[i]->slot_05(0);
            if (hdr_ddc.players_5c4[p].type_04 == 3 || hdr_ddc.players_5c4[p].type_04 == 4)
                st = 4;
        }
        int colour;
        if (REC.used_00)
            colour = REC.colour_94;
        else
            colour = 0;
        ((Sprintf3_4F3B70)sub_5FCE14)(buf, "%d", colour);
        Base()->field_900[i]->slot_63(buf, 0);
        switch (colour) {
        case 1: Base()->field_900[i]->M_4BBA80(0xff0000, 0); break;
        case 2: Base()->field_900[i]->M_4BBA80(0xff, 0); break;
        case 3: Base()->field_900[i]->M_4BBA80(0xff00, 0); break;
        case 4: Base()->field_900[i]->M_4BBA80(0xffff, 0); break;
        case 5: Base()->field_900[i]->M_4BBA80(0xffff00, 0); break;
        case 6: Base()->field_900[i]->M_4BBA80(0xff00ff, 0); break;
        case 7: Base()->field_900[i]->M_4BBA80(0xdfdfdf, 0); break;
        case 8: Base()->field_900[i]->M_4BBA80(0x182ff, 0); break;
        }
        if (st == 2 || st == 4)
            Base()->field_900[i]->slot_05(1);
        else
            Base()->field_900[i]->slot_05(0);
        Base()->field_960[i]->M_4AF980(1);
        int team;
        if (REC.used_00)
            team = REC.team_9c;
        else
            team = 1;
        team--;
        if (team == 0)
            strcpy(buf, "-");
        else
            ((Sprintf3_4F3B70)sub_5FCE14)(buf, "%d", team);
        Base()->field_920[i]->slot_63(buf, 0);
        Base()->field_920[i]->slot_05(0);
        if (st == 2 || st == 4)
            Base()->field_920[i]->slot_05(1);
        Base()->field_980[i]->M_4AF980(1);
        Base()->field_980[i]->SetState_F4(team);
        int c;
        if (st == 2 && !g_664520->M_42F5C0(p))
            c = 0xff;
        else
            c = 0xff00;
        Base()->field_9a0[i]->M_4B1AB0(c, 0);
        Base()->field_840[i]->M_4BBA80(c, 0);
        Base()->field_9a0[i]->M_4B2AD0();
        if (st == 2) {
            Base()->field_9a0[i]->M_4B2910((char*)g_664520->M_42DB70(p), st);
            Base()->field_9a0[i]->M_4B2940(0x25d4, 1);
        } else if (!REC.used_00) {
            Base()->field_9a0[i]->M_4B2940(0x25d4, 1);
        } else if (REC.type_04 == 2 || REC.type_04 == 4) {
            ((Sprintf2_4F3B70)sub_5FCE14)(buf, REC.name_10);
            Base()->field_9a0[i]->M_4B2910(buf, 0);
        } else if (REC.type_04 == 3) {
            ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
            Base()->field_9a0[i]->M_4B2910(buf, 4);
        } else {
            ((C_vt621F6C*)pics_dbc[i])->slot_05(1);
            ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
            Base()->field_9a0[i]->M_4B2940(0x25d4, 1);
            Base()->field_9a0[i]->M_4B2910(buf, 0);
        }
        Base()->field_9a0[i]->M_4B2810(Base()->field_9a0[i]->M_4B2A10(REC.type_04 == 3 ? 4 : st));
        int ready = 0;
        if (REC.used_00) {
            ((Log4_4F3B70)sub_4378C0)(g_664520->field_160c, 8, "fillPlayers: headerIndex is valid - %d", slot);
            if (st == 2) {
                if (g_664520->M_42F5C0(p))
                    c = 0xff00;
                else
                    c = 0xff;
                strcpy(buf, REC.name_10);
            } else {
                int t = REC.type_04;
                if (t != 2 && t != 4) {
                    if (t == 3) {
                        ((Log5_4F3B70)sub_4378C0)(g_664520->field_160c, 8, "mHeaderInfo.playerSave[%d].type = %d", slot, t);
                        ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
                        c = 0xff00;
                    } else {
                        ((Log5_4F3B70)sub_4378C0)(g_664520->field_160c, 8, "mHeaderInfo.playerSave[%d].type = %d", slot, t);
                        ((C_vt621F6C*)pics_dbc[i])->slot_05(1);
                        ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", REC.name_10);
                        c = 0xffff;
                    }
                } else {
                    ((Log5_4F3B70)sub_4378C0)(g_664520->field_160c, 8, "mHeaderInfo.playerSave[%d].type = %d", slot, t);
                    ((Sprintf2_4F3B70)sub_5FCE14)(buf, REC.name_10);
                    ready = 1;
                    c = 0xff00;
                }
            }
        } else {
            ((Log4_4F3B70)sub_4378C0)(g_664520->field_160c, 8, "fillPlayers: headerIndex is NOT valid - %d", slot);
            strcpy(buf, Base()->GetString_4A2180(0x25d4));
            c = 0xff00;
        }
        Base()->field_840[i]->slot_63(buf, 0);
        ((LogS_4F3B70)sub_4378C0)(g_664520->field_160c, 8, "playerNameText[%d]->set_text(%s)", i, buf);
        Base()->field_9a0[i]->M_4B1AB0(c, 0);
        Base()->field_840[i]->M_4BBA80(c, 0);
        if (ready)
            Base()->field_840[i]->M_4BB930(8);
        int civ;
        if (REC.used_00)
            civ = REC.civ_98;
        else
            civ = 1;
        ((Sprintf3s_4F3B70)sub_5FCE14)(buf, "%s", Base()->GetString_4A2180(civ + 0x27f6));
        Base()->field_880[i]->slot_63(buf, 0);
        Base()->field_880[i]->slot_05(0);
        if (st == 2 || st == 4)
            Base()->field_880[i]->slot_05(1);
        Base()->field_9c0[i]->slot_05(0);
        if (g_664520->M_42D490() && !mine && !field_d34
            && (REC.type_04 == 1 || REC.type_04 == 3) && REC.used_00) {
            Base()->field_9a0[i]->slot_05(1);
            Base()->field_840[i]->slot_05(0);
        } else {
            Base()->field_9a0[i]->slot_05(0);
            Base()->field_840[i]->slot_05(1);
        }
        Base()->field_8a0[i]->slot_05(0);
    }
}

#undef REC

// 0x4F4300 — slot +0x170 override: with a saved game loaded, run the base
// refresh (0x4FE3B0), disable +0xD30, then per player show the +0x9A0
// drop-down instead of the name label when another, open (type 1/3, used)
// slot of the saved game may be taken.
MATCH_FUNC(0x4F4300)
void C_vt6256F8::M_4F4300(int a1)
{
    if (!field_da4)
        return;
    M_4FE3B0(a1);
    ((C_pnl_btn*)field_d30)->M_4AF980(1);
    for (int i = 0; i < 8; i++) {
        int p = i + 1;
        int slot;
        if (!field_da4)
            slot = 14;
        else
            slot = g_664520->M_4323F0((char*)&hdr_ddc, p);
        g_664520->M_42D580(p);
        int mine = g_664520->M_42D470() == p;
        if (slot != 14 && g_664520->M_42D490() && !mine && !field_d34
            && (hdr_ddc.players_5c4[slot].type_04 == 1
                || hdr_ddc.players_5c4[slot].type_04 == 3)
            && hdr_ddc.players_5c4[slot].used_00) {
            ((T4F6850Ctl*)array_9a0[i])->SetVisible_14(1);
            ((T4F6850Ctl*)array_840[i])->SetVisible_14(0);
        } else {
            ((T4F6850Ctl*)array_9a0[i])->SetVisible_14(0);
            ((T4F6850Ctl*)array_840[i])->SetVisible_14(1);
        }
    }
}

// 0x4F4420 — slot +0x64 override: COMM_LAUNCH_GAME (0x17AF) starts the saved
// game (stop the +0xB9C sound, reset the chat, load the comm object's save
// name); everything else goes to the base handler 0x4F9AE0.
#include "game/S422D50.hpp"
extern S422D50* g_664524;
extern int g_664528;
extern void __cdecl sub_4378C0(int a1, char* fmt, ...);
typedef void (__cdecl *Log4_4F4420)(int, char*, int, int);
MATCH_FUNC(0x4F4420)
int C_vt6256F8::M_4F4420(unsigned msg, int arg)
{
    if (field_da8)
        return 1;
    if (msg != 0x17af)
        return M_4F9AE0(msg, arg);
    ((Log4_4F4420)sub_4378C0)(g_669558, "$$$ USER_COMMAND: COMM_LAUNCH_GAME (%d,%d)", 0x17af, arg);
    if (g_6645c4->field_90 && g_6645c4->field_90->M_5217F0(field_b9c)) {
        g_6645c4->field_90->M_521720(field_b9c);
        g_6645c4->field_90->M_521470(field_b9c);
    }
    g_664524->M_422D40(g_664528);
    g_664520->M_42E3D0(g_664528);
    g_6645c4->M_5B7D90(g_664520->text_26cc);
    return 1;
}

#include "ui/C_cluster_49F630.hpp"
// 0x4F4500 — launch check for a saved game: reset the chat filters, then
// refuse (message box) unless everyone is ready (0x42F680), the saved
// computer slots and the human slots each still form valid teams, at least
// two humans are present and the game object accepts the human count; on
// success close "Status Screen" and start the countdown (or launch).
MATCH_FUNC(0x4F4500)
int C_vt6256F8::M_4F4500(int a1)
{
    int i;
    for (i = 1; i < 9; i++)
        g_664524->M_422D50(i, 1);
    if (!g_664520->M_42D490())
        return 0;
    if (!g_664520->M_42F680()) {
        M_4A5CE0(0x25c1, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    int bad_ai = 0;
    int team_ai = -1;
    int team_human = -1;
    int bad_human = 0;
    for (i = 0; i < g_6645c4->Get9B3_4219F0(); i++) {
        int p = i + 1;
        int st = g_664520->M_42D580(p);
        g_664520->M_42D470();
        int slot = p;
        int host = g_664520->array_2014[1];
        if (host != 1) {
            if (i == 0)
                slot = host;
            else if (hdr_ddc.players_5c4[i + 1].used_00 && p == host)
                slot = 1;
        }
        if (hdr_ddc.players_5c4[slot].used_00 && hdr_ddc.players_5c4[slot].type_04 == 1) {
            if (team_ai == -1)
                team_ai = hdr_ddc.players_5c4[slot].team_9c;
            else if (team_ai != hdr_ddc.players_5c4[slot].team_9c || (team_ai == 1 && hdr_ddc.players_5c4[slot].team_9c == 1))
                bad_ai = 1;
        }
        if (st == 2 && hdr_ddc.players_5c4[slot].used_00) {
            if (team_human == -1)
                team_human = hdr_ddc.players_5c4[slot].team_9c;
            else if (team_human != hdr_ddc.players_5c4[slot].team_9c || (team_human == 1 && hdr_ddc.players_5c4[slot].team_9c == 1))
                bad_human = 1;
        }
    }
    if (bad_ai && !bad_human) {
        M_4A5CE0(0x263d, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    int humans = 0;
    for (i = 0; i < g_6645c4->Get9B3_4219F0(); ) {
        i++;
        if (g_664520->M_42D580(i) == 2)
            humans++;
    }
    if (humans < 2) {
        M_4A5CE0(0x25c6, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    g_6645c4->SetBit_421BB0(g_664520->M_42D470() - 1, g_6645c4->M_41F0C0(0));
    if (!g_6645c4->M_41F0C0(humans)) {
        M_4A5CE0(0x7d9, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    g_66EA48.M_49F960("Status Screen");
    if (g_6645c4->Get9AA_4217C0() && a1) {
        field_dac = timeGetTime();
        return 1;
    }
    return s91();
}

// 0x4F47C0 — slot +0x16C override: launch the saved game. Flush pending
// settings, stop the +0xB9C sound, mark the saved computer slots, start the
// session, reset the chat and load the save (string 0x961 on failure).
MATCH_FUNC(0x4F47C0)
int C_vt6256F8::M_4F47C0()
{
    if (field_d88) {
        g_6645c4->slot_019();
        field_d88 = 0;
    }
    if (g_6645c4->field_90 && g_6645c4->field_90->M_5217F0(field_b9c)) {
        g_6645c4->field_90->M_521720(field_b9c);
        g_6645c4->field_90->M_521470(field_b9c);
    }
    for (int i = 0; i < 8; i++) {
        int p = i + 1;
        if (!field_da4)
            continue;
        int slot = g_664520->M_4323F0((char*)&hdr_ddc, p);
        if (slot == 14)
            continue;
        if (g_664520->M_42D580(p) == 2)
            continue;
        if (!hdr_ddc.players_5c4[slot].used_00)
            continue;
        int t = hdr_ddc.players_5c4[slot].type_04;
        if (t == 2)
            g_664520->M_42D5B0(p, 3);
        else if (t == 3)
            g_664520->M_42D5B0(p, 4);
        else if (t == 4)
            g_664520->M_42D5B0(p, 3);
    }
    g_664520->M_42EE70();
    g_664524->M_422D40(g_664528);
    g_664520->M_42E3D0(g_664528);
    if (!g_6645c4->M_5B7D90(g_664520->text_26cc)) {
        M_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    return 1;
}

// 0x4F5AB0 — reset the setup screen's state (slot 89, shared by the 0x6256F8
// and 0x6258F8 vtables): clear the control/value fields, then reset the game
// object's settings and the eight player slots (multiplayer: colours, teams,
// civs; single-player: the scenario defaults). Matched with the 15-array
// clear loop in the original's store order (Scripts/hc_order.py); the
// +0xB60..+0xB7C block really is cleared twice.
extern unsigned char g_64d4ac;
extern "C" void __cdecl sub_5FCA3B(unsigned int seed);   // srand
class T4F5AB0Prof {
public:
    void M_465110();
    void M_465140();
};
MATCH_FUNC(0x4F5AB0)
void C_vt6256F8::M_4F5AB0()
{
    int i;

    field_7f8 = 0;
    field_7fc = 0;
    field_800 = 0;
    field_808 = 0;
    field_80c = 0;
    field_810 = 0;
    field_814 = 0;
    field_818 = 0;
    field_d64 = 0;
    field_7e4 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    field_7f0 = 0;
    field_7f4 = 0;
    field_dac = 0;
    field_db0 = 0;
    field_da8 = 0;
    field_b9c = -1;
    field_ba0 = -1;
    for (i = 0; i < 8; i++) {
        latency_time_d68[i] = 0;
        array_9a0[i] = 0;
        array_9c0[i] = 0;
        array_9e0[i] = 0;
        array_940[i] = 0;
        array_960[i] = 0;
        array_980[i] = 0;
        array_840[i] = 0;
        latency_860[i] = 0;
        array_880[i] = 0;
        array_8a0[i] = 0;
        array_8c0[i] = 0;
        array_8e0[i] = 0;
        array_900[i] = 0;
        array_920[i] = 0;
    }
    field_a00 = 0;
    field_a04 = 0;
    field_a0c = 0;
    field_a08 = 0;
    field_b90 = 0;
    field_a10 = 0;
    field_a14 = 0;
    field_a18 = 0;
    for (i = 0; i < 20; i++) {
        array_a1c[i] = 0;
        array_a6c[i] = 0;
        array_cc8[i] = 1;
    }
    field_abc = 0;
    field_ac0 = 0;
    field_ac4 = 0;
    field_ae4 = 0;
    field_ac8 = 0;
    field_acc = 0;
    field_ad0 = 0;
    field_ad4 = 0;
    field_ad8 = 0;
    field_adc = 0;
    field_ae0 = 0;
    field_ae8 = 0;
    field_aec = 0;
    field_af0 = 0;
    field_af4 = 0;
    field_af8 = 0;
    field_afc = 0;
    field_b20 = 0;
    field_b24 = 0;
    field_b28 = 0;
    field_b2c = 0;
    field_b30 = 0;
    field_b34 = 0;
    field_b00 = 0;
    field_b04 = 0;
    field_b10 = 0;
    field_b14 = 0;
    field_b08 = 0;
    field_b0c = 0;
    field_b18 = 0;
    field_b1c = 0;
    field_b60 = 0;
    field_b64 = 0;
    field_b70 = 0;
    field_b74 = 0;
    field_b78 = 0;
    field_b7c = 0;
    field_b84 = 0;
    for (i = 0; i < 5; i++) {
        array_b38[i] = 0;
        array_b4c[i] = 0;
    }
    field_b60 = 0;
    field_b64 = 0;
    field_b70 = 0;
    field_b74 = 0;
    field_b78 = 0;
    field_b7c = 0;
    field_b94 = -2;
    field_b98 = 0;
    field_ba4 = 0;
    field_bac = 0;
    field_bb0 = -1;
    field_bb4 = 0;
    field_bb8 = 0;
    field_bbc = 0;
    field_bc0 = 0;
    field_cc0 = g_6645c4->IsZero928_421770();
    field_d20 = 8;
    field_ba8 = 8;
    field_cc4 = 0;
    field_d18 = 0;
    field_d1c = 0;
    field_d24 = 0;
    field_d28 = 0;
    field_d2c = 0;
    field_d30 = 0;
    field_d34 = 0;
    for (i = 0; i < 8; i++)
        array_d40[i] = 0;
    field_d60 = 0;
    field_d88 = 0;
    g_6645c4->Set9D0_421B60(0);
    if (g_6645c4->Get9AA_4217C0()) {
        g_6645c4->Set9D4_421AB0(0);
        g_6645c4->Set9D8_421AC0(0);
        g_6645c4->Set928_421A60(0);
        g_6645c4->M_421A80(g_662be0);
        ((T4F5AB0Prof*)g_6645c4->field_1C)->M_465140();
        g_6645c4->SetInt_5BAF20(1);
        g_6645c4->SetInt_5BAF40(1);
        g_6645c4->Set9B3_421B90(8);
        g_6645c4->Set9B1_421B70(1);
        g_6645c4->Set9AE_421B40(0);
        g_6645c4->SetByte_5BB180(0);
        g_6645c4->SetByte_5BB170(1);
        g_6645c4->Set9BF_421710(0);
        g_6645c4->SetByte_5BB1D0(0);
        g_6645c4->SetByte_5BB1E0(0);
        g_6645c4->SetByte_5BB1F0(0);
        g_6645c4->SetByte_5BB210(0);
        g_6645c4->Set9AE_421B40(0);
        sub_5FCA3B(timeGetTime());
        for (i = 0; i < 8; i++) {
            array_d38[i] = (unsigned char)(i + 1);
            g_6645c4->SetByte_5BAFA0(i, 0x1e);
            g_6645c4->SetInt_5BAFD0(i, i);
            g_6645c4->SetBit_421BB0(i, 0);
            g_6645c4->M_421BD0(i, g_64d4ac);
            g_6645c4->Set_5BB000(i, array_d38[i]);
            g_6645c4->Set_421C30(i, 1);
            g_6645c4->SetByte2_5BB040(i, 0);
            g_6645c4->M_5BB080(i, 0);
        }
        if (g_664520->M_42D490()) {
            g_6645c4->M_421BD0(0, g_64d4ac);
            g_6645c4->slot_019();
            field_d88 = 0;
        }
    } else {
        sub_5FCA3B(timeGetTime());
        ((T4F5AB0Prof*)g_6645c4->field_1C)->M_465110();
        g_6645c4->Set9D4_421AB0(0);
        g_6645c4->Set9D8_421AC0(0);
        g_6645c4->SetInt_5BAF20(1);
        g_6645c4->SetInt_5BAF40(1);
        g_6645c4->Set9B1_421B70(1);
        g_6645c4->Set9AE_421B40(1);
        g_6645c4->SetByte_5BB180(0);
        g_6645c4->SetByte_5BB170(1);
        g_6645c4->SetByte_5BB1D0(0);
        g_6645c4->SetByte_5BB210(0);
        for (i = 0; i < 8; i++) {
            g_6645c4->SetBit_421BB0(i, 0);
            g_6645c4->M_421BD0(i, g_64d4ac);
        }
        if (g_6645c4->Get928_421760())
            g_6645c4->Set_5BAF70(0, 0);
    }
}

// 0x4F6610 — when our civ selection changed (or nothing plays), stop the
// +0xB9C stream and start the civ's music (stream\\<civ>.mp3).
// WIP: switch and prologue exact; the restart tail's block layout differs. The
// original keeps the ba0 == -1 block first (snd load via ecx) and the "civ
// changed" arm jumps back into it; the "same civ" arm loads snd via eax. Tried
// three PLAY copies, a goto, arm orders, an snd local per arm.
WIP_FUNC(0x4F6610)
int C_vt6256F8::M_4F6610()
{
    char buf[0x400];
    if (!g_6645c4->field_90)
        return 0;
    g_6645c4->Hook_421E60();
    int p = g_664520->M_42D470() - 1;
    if (p < 0 || p > 7)
        return 0;
    if (!array_9c0[p])
        return 0;
    switch (array_9c0[p]->M_4B2A90()) {
    case 1: sub_5FCE14(buf, "stream\\british.mp3"); break;
    case 7: sub_5FCE14(buf, "stream\\byzantin.mp3"); break;
    case 13: sub_5FCE14(buf, "stream\\celt.mp3"); break;
    case 6: sub_5FCE14(buf, "stream\\chinese.mp3"); break;
    case 2: sub_5FCE14(buf, "stream\\french.mp3"); break;
    case 3: sub_5FCE14(buf, "stream\\goth.mp3"); break;
    case 5: sub_5FCE14(buf, "stream\\japanese.mp3"); break;
    case 12: sub_5FCE14(buf, "stream\\mongol.mp3"); break;
    case 8: sub_5FCE14(buf, "stream\\persian.mp3"); break;
    case 9: sub_5FCE14(buf, "stream\\saracen.mp3"); break;
    case 4: sub_5FCE14(buf, "stream\\teuton.mp3"); break;
    case 10: sub_5FCE14(buf, "stream\\turk.mp3"); break;
    case 11: sub_5FCE14(buf, "stream\\viking.mp3"); break;
    case 30: sub_5FCE14(buf, "stream\\random.mp3"); break;
    default: return 0;
    }
    C_cluster_520CE0* snd;
    if (field_ba0 == -1) {
        field_ba0 = array_9c0[p]->M_4B2A90();
        snd = g_6645c4->field_90;
    } else if (field_ba0 != array_9c0[p]->M_4B2A90()) {
        if (g_6645c4->field_90->M_5217F0(field_b9c)) {
            g_6645c4->field_90->M_521720(field_b9c);
            g_6645c4->field_90->M_521470(field_b9c);
        }
        field_ba0 = array_9c0[p]->M_4B2A90();
        snd = g_6645c4->field_90;
    } else {
        if (g_6645c4->field_90->M_5217F0(field_b9c))
            return 0;
        snd = g_6645c4->field_90;
    }
    field_b9c = snd->M_521090((int)buf, 1, 0, 6);
    g_6645c4->field_90->M_5215F0(field_b9c);
    return 0;
}

MATCH_FUNC(0x4F6850)
int C_vt6256F8::M_4F6850()
{
#ifndef MATCHED_NATIVE
    unsigned long now = timeGetTime();
    if (field_7e4 && g_6645c4->field_90) {
        if (!g_6645c4->field_90->M_5217F0(field_b9c)) {
            V_c4(field_7e8, field_7ec, field_7f0, field_7f4);
            return 1;
        }
    } else {
        if (!g_6645c4->field_200)
            g_6645c4->Hook_421EC0();
        if (g_6645c4->Get9AA_4217C0()) {
            g_664520->M_433350();
            if (field_d64 == 0) {
                field_d64 = now;
            } else if (now - field_d64 > 200) {
                field_d64 = now;
                for (int i = 0; i < 8; i++) {
                    char buf[20];
                    C_global_66451C* g = g_664520;
                    int lat = g->field_15f8->Latency_438910(i + 1);
                    if (lat >= 0 && i != g_664520->M_42D470() - 1) {
                        if (latency_time_d68[i] == 0)
                            latency_time_d68[i] = now;
                        ((Sprintf3Fn_4F6850)sub_5FCE14)(buf, 0x64daf4, lat);
                        latency_860[i]->SetVisible_14(1);
                    } else {
                        latency_time_d68[i] = 0;
                        buf[0] = 0;
                        latency_860[i]->SetText_fc(g_662be0, 0);
                        latency_860[i]->SetVisible_14(0);
                    }
                    if ((unsigned int)lat <= 400)
                        latency_860[i]->SetColor_4BBA80(0xff00, 0);
                    else if ((unsigned int)lat <= 1000)
                        latency_860[i]->SetColor_4BBA80(0xffff, 0);
                    else
                        latency_860[i]->SetColor_4BBA80(0xff, 0);
                    if (now - latency_time_d68[i] > 5000)
                        latency_860[i]->SetText_fc(buf, 0);
                }
            }
            if (field_d60 && g_664520->M_42D490())
                g_664520->M_428C20(0, 1);
            field_d60 = now;
            if (field_dac) {
                if (!g_664520->M_42F680() && g_664520->M_42D490()) {
                    M_4F6B70(1);
                } else {
                    unsigned int secs = 10 - (timeGetTime() - field_dac) / 1000;
                    if (secs == 0 || secs > 10) {
                        field_dac = 0;
                        field_db0 = 0;
                        if (g_664520->M_42D490() && !V_168(0)) {
                            field_ac8->M_4AF980(0);
                            M_4F6BE0(0x29a);
                        }
                        return 1;
                    }
                    if (secs != field_db0) {
                        field_db0 = secs;
                        if (g_664520->M_42D490()) {
                            M_4F6BE0(field_db0);
                            return M_4A1160();
                        }
                        if (field_db0 == 10 || field_db0 == 5 || field_db0 == 1) {
                            M_4F9520(field_db0);
                            return M_4A1160();
                        }
                    }
                }
            }
        }
        return M_4A1160();
    }
    return 1;
#else
    return 1;
#endif
}

MATCH_FUNC(0x4FA920)
int C_vt6256F8::M_4FA920(int a, int b)
{
    (void)a; (void)b;
    return 1;
}

MATCH_FUNC(0x4FA930)
void C_vt6256F8::M_4FA930(int index, int flag)
{
    if (flag == 1 && field_bb4 != 0)
        array_960[index]->M_4AF8F0(field_bb4);
    else
        array_960[index]->M_4AF8F0(g_6645c4->Get_5BAFF0(index));
    int id = array_960[index]->Get_4AF9F0();
    char* line1;
    char* line2;
    array_960[index]->GetText_4AFA20((short)id, &line1, &line2);
    int color;
    int shadow;
    array_960[index]->GetColors_4AFA60((short)id, &color, &shadow);
    ((T4F6850Text*)array_900[index])->SetText_fc(line1, 0);
    ((T4F6850Text*)array_900[index])->M_4BBA80(color, shadow);
}

MATCH_FUNC(0x4FA9E0)
void C_vt6256F8::M_4FA9E0(int index, int flag)
{
    if (flag == 1 && field_bb8 != 0) {
        array_980[index]->SetState_F4(field_bb8 - 1);
    } else {
        int v = g_6645c4->GetIndexed9C0_421A00(index);
        if (v >= 0x32)
            v -= 0x32;
        array_980[index]->SetState_F4(v - 1);
    }
    int id = array_980[index]->Get_4AF9F0();
    char* line1;
    char* line2;
    array_980[index]->GetText_4AFA20((short)id, &line1, &line2);
    ((T4F6850Text*)array_920[index])->SetText_fc(line1, 0);
}

MATCH_FUNC(0x4FAA80)
void C_vt6256F8::M_4FAA80(int index, int flag)
{
    if (array_9c0[index]->field_108 != 2) {
        int r;
        if (flag == 1 && field_bac != 0)
            r = array_9c0[index]->M_4B2A10(field_bac);
        else {
            int v = g_6645c4->GetId_5BAF90(index);
            if (v >= 0x32)
                v -= 0x32;
            r = array_9c0[index]->M_4B2A10(v);
        }
        array_9c0[index]->M_4B2810(r);
    }
    array_880[index]->SetText_fc((char*)array_9c0[index]->M_4B2A50(), 0);
}
