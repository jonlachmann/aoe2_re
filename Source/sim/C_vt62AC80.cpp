// C_vt62AC80 — vtable class 0x62AC80 ("panel_ez" in the class map; 89 slots,
// most inherited from the panel base in ui/). This TU carries its scalar
// deleting destructor 0x58EE40, moved out of sim/free_sim.cpp; the real
// destructor 0x58EE60 is still lifted.
#include "Function.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "C_vt62AC80.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include <string.h>
#include "sim/S5BFCC0.hpp"

extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
// 0x58EA60 — "Objective Dialog" constructor (vtable 0x62AC80): dlg_obj
// background, objtabs.slp tab shapes (+0x818), title, objectives text with
// scroll bar, the two tab buttons (+0x810/+0x814, hidden without a second
// page) and the close button (+0x80C).
extern char g_662be0[];
class T58EA60Aux {                // 0x1C bytes: shape file (ctor 0x51E7F0, dtor 0x51EAE0)
public:
    T58EA60Aux(char* name, int id);
    ~T58EA60Aux();
    char pad_00[0x14];
    unsigned char valid_14;       // +0x14
    char pad_15[0x1c - 0x15];
};
class T58EA60Btn {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C(); virtual void V10();
    virtual void Show_14(int on);   // +0x14
    char pad_04[0x2a8 - 4];
    int f_2a8;                    // +0x2A8
    int f_2ac;                    // +0x2AC
    int f_2b0;                    // +0x2B0
    int f_2b4;                    // +0x2B4
    void SetShape_4AF4D0(int index, T58EA60Aux* shape, int frame);
    void SetInt_5AED50(int a1);
    void SetInt_4AF350(int v);
    void SetRadioGroup_4AF400(T58EA60Btn** list, short n);
    int SelectRadio_4AF870();
};
class T58EA60List {
public:
    char pad_00[0x138];
    int f_138;                    // +0x138
    int f_13c;                    // +0x13C
    void SetTextColors_4BBA80(int color, int a2);
    void M_4BBA40(int v);
    void M_4BBA60(int v);
    void M_4BBAA0(int a1, int a2);
    void SetFont_4BB990(int* a1, int a2, int a3);
};
class T58EA60Obj6C { public: char* GetStr_4CFA00(int which); };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class B58EA60_4B0F30 {
public:
    B58EA60_4B0F30(char* name);   // 0x4B0F30
    ~B58EA60_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt62AC80_58EA60 : public B58EA60_4B0F30 {
public:
    void* p_800;                  // +0x800 title
    T58EA60List* p_804;           // +0x804 objectives text
    void* p_808;                  // +0x808 scroll bar
    T58EA60Btn* p_80c;            // +0x80C close button
    T58EA60Btn* p_810;            // +0x810 tab 0
    T58EA60Btn* p_814;            // +0x814 tab 1
    T58EA60Aux* aux_818;          // +0x818 tab shapes
    int f_81c;                    // +0x81C
    C_vt62AC80_58EA60(C_vt621F6C* parent);
    int Setup_4B0FA0(void* area, C_vt621F6C* parent, int w, int h, char* pic, int pal, int a7);
    int Label_4A4570(void* parent, void** out, int text, int x, int y, int w, int h, int a8,
                     int a9, int a10, int a11);
    int Text_4A4830(void* parent, T58EA60List** out, char* text, int x, int y, int w, int h, int a8,
                    int a9, int a10, int a11);
    int Scroll_4A55F0(void** out, T58EA60List* list, int w);
    int Add_4A3D40(void* parent, T58EA60Btn** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void M_58EF30(int mode);
    void Tabs_4A1FF0(void** list, short n);
    void SetCurrChild_4A1DD0(void* child);
    void SetInt_4A38F0(int v);
};

// WIP (992 vs 985): in this TU only a scratch-register rotation is left: the
// two slot +0x14 calls use edx/eax (original eax/edx) and the 0x41F6A0 colour
// loads ecx/edx/eax (original eax/ecx/edx, stored in call order). Alone in a
// scratch TU &p_804/&p_810 also swap edi/ebp. Tried: all 6 orders of the
// p_810/p_814/p_804 zero stores, named GetStr result, world local, void 4AF870.
// w8: the original makes one more rr pick between GetStr and Show (both
// Show and colour picks are one ahead); == 0 test, W() getter, direct p_80c
// stores: no gain.
// close2: ralog -l: GetStr's g_6645c4/world loads are rr picks edx, eax
// (cursor 1 at the first Show; orig needs 0, i.e. one rr pick fewer there or
// two more). world local (34), world + obj locals (57), `== 0` (17): no hit.
// pickwhatif 2026-12-17: rr cursor -1 just before the first Show_14 vptr (pick 10) alone matches, Font colours included (pure count).
// WIP 2026-12-17 goto-join study (20 tries, build/study/goto_join_log.txt): best 17 (baseline), no drop. Inverted/no-Show tail copies shift Show vptrs but copies do not merge and the extra block swaps colored p_810/p_804 registers (43-91); full-tail if/else variants 43-46.
WIP_FUNC(0x58EA60)
C_vt62AC80_58EA60::C_vt62AC80_58EA60(C_vt621F6C* parent)
    : B58EA60_4B0F30("Objective Dialog")
{
    int colors[4];
    void* tabs[3];
    *(int*)this = 0x62ac80;
    p_800 = 0;
    p_80c = 0;
    p_810 = 0;
    p_814 = 0;
    p_804 = 0;
    p_808 = 0;
    f_81c = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x1e5, 0x20b, "dlg_obj", 0xc360, 1))
        return;
    aux_818 = new T58EA60Aux("objtabs.slp", 0xcf0d);
    if (aux_818 && !aux_818->valid_14) {
        delete aux_818;
        aux_818 = 0;
    }
    if (!Label_4A4570(this, &p_800, 0x2a9e, 0x28, 0x12, 0x18c, 0x28, 1, 1, 1, 0))
        return;
    if (!Text_4A4830(this, &p_804, g_662be0, 0x28, 0x42, 0x181, 0x167, 0x16, 0, 0, 1))
        return;
    if (!Scroll_4A55F0(&p_808, p_804, 0x14))
        return;
    p_804->SetTextColors_4BBA80(p_804->f_138, p_804->f_13c);
    p_804->M_4BBA40(0);
    p_804->SetTextColors_4BBA80(0, 0);
    p_804->M_4BBA60(0);
    p_804->M_4BBAA0(0, 0);
    if (!Add_4A3D40(this, &p_810, 0x2a9e, 0, 0x1f, 0x1a9, 0x74, 0x3f, 0xb, 0, 0))
        return;
    p_810->SetShape_4AF4D0(0, aux_818, 0);
    p_810->SetShape_4AF4D0(1, aux_818, 0);
    p_810->SetInt_5AED50(4);
    p_810->SetInt_4AF350(0);
    if (!Add_4A3D40(this, &p_814, 0x2aa0, 0, 0x94, 0x1a9, 0x74, 0x3f, 0xb, 0, 0))
        return;
    p_814->SetShape_4AF4D0(0, aux_818, 2);
    p_814->SetShape_4AF4D0(1, aux_818, 2);
    p_814->SetInt_5AED50(4);
    p_814->SetInt_4AF350(0);
    if (!Add_4A3D40(this, &p_80c, 0xfa1, 0, 0x10e, 0x1bd, 0x91, 0x1e, 0, 0, 0))
        return;
    p_810->SetRadioGroup_4AF400(&p_810, 2);
    p_814->SetRadioGroup_4AF400(&p_810, 2);
    p_810->SelectRadio_4AF870();
    if (!((T58EA60Obj6C*)g_6645c4->world_41C->obj_6c)->GetStr_4CFA00(1)) {
        p_810->Show_14(0);
        p_814->Show_14(0);
    }
    T58EA60Btn* b = p_80c;
    b->f_2a8 = 0x1b;
    b->f_2ac = 0;
    b->f_2b0 = 0;
    b->f_2b4 = 0;
    colors[0] = *(int*)g_6645c4->Font_41F6A0(0x16);
    colors[1] = *(int*)g_6645c4->Font_41F6A0(0x1c);
    colors[2] = *(int*)g_6645c4->Font_41F6A0(0x16);
    int* e = (int*)g_6645c4->Font_41F6A0(0x16);
    colors[3] = e[0];
    p_804->SetFont_4BB990(colors, e[1], e[2]);
    M_58EF30(0);
    tabs[0] = p_80c;
    tabs[1] = p_804;
    Tabs_4A1FF0(tabs, 2);
    SetCurrChild_4A1DD0(p_80c);
    SetInt_4A38F0(0);
}
#endif

class Td58ee60 {
public:
    void Other_58ee60();
};
MATCH_FUNC(0x58EE40)
C_vt62AC80* C_vt62AC80::D_58EE40(int flags)
{
    ((Td58ee60*)this)->Other_58ee60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x58EE60 — destructor body: delete the six child panels (+0x800..+0x814,
// virtual deleting dtors) and the +0x818 helper (dtor 0x51EAE0), then the
// screen base dtor 0x4B11A0.
class T58EE60Panel { public: virtual ~T58EE60Panel(); };
class T58EE60Aux { public: ~T58EE60Aux(); };   // 0x51EAE0
class B58EE60 {
public:
    virtual ~B58EE60();           // 0x4B11A0
    char pad_04[0x800 - 4];
};
class C_vt62AC80_58EE60 : public B58EE60 {
public:
    T58EE60Panel* p_800;          // +0x800
    T58EE60Panel* p_804;          // +0x804
    T58EE60Panel* p_808;          // +0x808
    T58EE60Panel* p_80c;          // +0x80C
    T58EE60Panel* p_810;          // +0x810
    T58EE60Panel* p_814;          // +0x814
    T58EE60Aux* aux_818;          // +0x818
    ~C_vt62AC80_58EE60();
};
MATCH_FUNC(0x58EE60)
C_vt62AC80_58EE60::~C_vt62AC80_58EE60()
{
    if (p_800)
        delete p_800;
    if (p_804)
        delete p_804;
    if (p_808)
        delete p_808;
    if (p_80c)
        delete p_80c;
    if (p_810)
        delete p_810;
    if (p_814)
        delete p_814;
    if (aux_818) {
        delete aux_818;
        aux_818 = 0;
    }
}
#endif

// 0x58EF30 — fill the objectives list: mode 1 shows the scenario
// instructions (title 0x2AA0, string 0x2A9F, history text 1); mode 0 lists
// the trigger objectives (title 0x2A9E; is2 rows highlighted), or the
// history text 0 when there are none.
// local view kept: pnl_txt (slot +0xF8 set title, 0x4BD5E0 clear,
// 0x4BA810/0x4BA7C0 word-wrap append) and the world fields have no header.
class T58EF30Txt {
public:
    virtual void t_000(); virtual void t_004(); virtual void t_008(); virtual void t_00C(); virtual void t_010(); virtual void t_014(); virtual void t_018(); virtual void t_01C();
    virtual void t_020(); virtual void t_024(); virtual void t_028(); virtual void t_02C(); virtual void t_030(); virtual void t_034(); virtual void t_038(); virtual void t_03C();
    virtual void t_040(); virtual void t_044(); virtual void t_048(); virtual void t_04C(); virtual void t_050(); virtual void t_054(); virtual void t_058(); virtual void t_05C();
    virtual void t_060(); virtual void t_064(); virtual void t_068(); virtual void t_06C(); virtual void t_070(); virtual void t_074(); virtual void t_078(); virtual void t_07C();
    virtual void t_080(); virtual void t_084(); virtual void t_088(); virtual void t_08C(); virtual void t_090(); virtual void t_094(); virtual void t_098(); virtual void t_09C();
    virtual void t_0A0(); virtual void t_0A4(); virtual void t_0A8(); virtual void t_0AC(); virtual void t_0B0(); virtual void t_0B4(); virtual void t_0B8(); virtual void t_0BC();
    virtual void t_0C0(); virtual void t_0C4(); virtual void t_0C8(); virtual void t_0CC(); virtual void t_0D0(); virtual void t_0D4(); virtual void t_0D8(); virtual void t_0DC();
    virtual void t_0E0(); virtual void t_0E4(); virtual void t_0E8(); virtual void t_0EC(); virtual void t_0F0(); virtual void t_0F4();
    virtual void SetTitle_F8(int id);   // +0xF8
    void Clear_4BD5E0();
    int WordWrapAppendId_4BA7C0(int id, void* style, int a3);
    int Hook_4BA810(void* text, void* style, int a3);
};
class T58EF30Hist { public: char* GetStr_4CFA00(int which); };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
// The trigger loop is a do/while (no rotation, `any` kept in bl); the two
// GetStr chains go through an inline world getter (cross-jump point).
static inline C_vt62D238* W_58EF30() { return (C_vt62D238*)g_6645c4->world_41C; }
MATCH_FUNC(0x58EF30)
void C_vt62AC80::M_58EF30(int mode)
{
#ifndef MATCHED_NATIVE
    if (mode == 1) {
        ((T58EF30Txt*)p_800)->SetTitle_F8(0x2aa0);
        ((T58EF30Txt*)p_804)->Clear_4BD5E0();
        ((T58EF30Txt*)p_804)->Hook_4BA810(" ", 0, 0);
        ((T58EF30Txt*)p_804)->WordWrapAppendId_4BA7C0(0x2a9f, 0, 0);
        ((T58EF30Txt*)p_804)->Hook_4BA810(((T58EF30Hist*)W_58EF30()->obj_6c)->GetStr_4CFA00(1), 0, 0);
    } else {
        ((T58EF30Txt*)p_800)->SetTitle_F8(0x2a9e);
        ((T58EF30Txt*)p_804)->Clear_4BD5E0();
        char any = 0;
        char is2;
        S5BFCC0* tr = ((S5BFCC0*)((C_vt62C9CC*)g_6645c4->world_41C)->obj_298);
        if (tr) {
            tr->flag_04 = 0;
            tr->Restart_5C0840();
            int st[3];
            st[0] = 0;
            st[2] = 0;
            char* s;
            do {
                s = tr->Next_5C0850(&is2);
                st[1] = is2 != 0;
                if (s) {
                    ((T58EF30Txt*)p_804)->Hook_4BA810(s, st, 1);
                    st[1] = 0;
                    ((T58EF30Txt*)p_804)->Hook_4BA810(" ", st, 1);
                    any = 1;
                }
            } while (s);
            if (any)
                return;
        }
        ((T58EF30Txt*)p_804)->Hook_4BA810(" ", 0, 0);
        ((T58EF30Txt*)p_804)->Hook_4BA810(((T58EF30Hist*)W_58EF30()->obj_6c)->GetStr_4CFA00(0), 0, 0);
    }
#endif
}

// 0x58F080 — panel action: the "CloseProgramDialog" answer (stop sounds;
// no = destroy it and quit 0x41F5F0, yes = destroy it, resume a paused game
// and re-arm +0x81C); a click on the close button returns to "Game Screen"
// (dropping "Objective Dialog"), the two mode buttons refill the list
// (0x58EF30); the rest go to the panel_ez handler 0x4A6360.
MATCH_FUNC(0x58F080)
int C_vt62AC80::Action_58F080(C_vt621F6C* p, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    if (((S4A2060*)p)->Get_4A2060() && !strcmp((char*)((S4A2060*)p)->Get_4A2060(), "CloseProgramDialog")) {
        if (g_6645c4->soundManager_90)
            g_6645c4->soundManager_90->StopAll_520F10();
        if (!a2) {
            g_66EA48.DestroyPanel_49F960("CloseProgramDialog");
            g_6645c4->M_41F5F0();
            return 1;
        }
        g_66EA48.DestroyPanel_49F960("CloseProgramDialog");
        if (g_6645c4->Get9A9_4217B0() == 1 && !g_6645c4->field_B3C)
            g_6645c4->Hook_41F730(0, 0);
        f81c = 0;
        return 1;
    }
    if (a2 == 1) {
        if (p == p_80c) {
            if (g_6645c4->Get9A9_4217B0() == a2 && !g_6645c4->field_B3C)
                g_6645c4->Hook_41F730(0, 0);
            g_66EA48.SetCurrentPanel_49F770("Game Screen", 0);
            g_66EA48.DestroyPanel_49F960("Objective Dialog");
            return 1;
        }
        if (p == p_814)
            M_58EF30(1);
        else if (p == p_810)
            M_58EF30(0);
    }
    return M_4A6360((T4A6360Panel*)p, a2, a3, a4);
#else
    return 0;
#endif
}

// 0x58F200 — slot +0x48 (input): key 0x10 opens the "CloseProgramDialog"
// yes/no box (string 0xC1D, 450x100) once; everything else goes to the
// panel base dispatcher 0x4A0CD0.
MATCH_FUNC(0x58F200)
int C_vt62AC80::Input_58F200(int a1, unsigned a2, unsigned a3, int a4)
{
    if (a2 == 0x10 && f81c != 1) {
        f81c = 1;
        YesNoBoxId_4A5E50(0xc1d, "CloseProgramDialog", 0x1c2, 0x64);
        return 1;
    }
    return C_vt621F6C::M_4A0CD0(a1, a2, a3, a4);
}
