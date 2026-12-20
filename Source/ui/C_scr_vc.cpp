// C_scr_vc — the scr_vc panel_ez screen, vtable 0x626B28 (87 slots). Deleting
// dtor 0x51E500 (slot 0) runs the dtor body 0x51E520.
#include "Function.hpp"
#include "ui/C_scr_vc.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"

extern void __cdecl sub_5F90B0(void* p);

// 0x51E060 — ctor ("Mission Dialog", background "scr9"/0xC38C): title from
// the scenario file name (extension cut) or string 0x2655, the text panel with
// its scroll bar, OK and the three page buttons (radio group); show the first
// available page (scenario / victory / hints text), hide the page buttons when
// only one exists and the text panel when none does.
// The member clears are body statements after `count = 0` (not a mem-init
// list), in the order 7E4, 7F0, 7E8, 7EC, 800, 804: that puts the count store
// right after the EH state and +0x800 after the vptr (W7-6).
#ifndef MATCHED_NATIVE
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_btn.hpp"
#include <string.h>
#pragma intrinsic(strcpy, strlen)
class B51E060 {                   // local view kept: real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void vslot_00(int a1);
    B51E060(char* name);          // 0x4B9B30
    ~B51E060();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetupShadowArea_4A2D50(int force);
    char* Str_4A2180(int id);
    int M_4A4830(void* parent, void* out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, void* out, int text, int text2, int x, int y, int w, int h,
                 int a9, int a10, int a11);
    void SetCurrChild_4A1DD0(void* child);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x328 - 0xe0];
    unsigned char field_328[6];   // +0x328 bevel colours
    char pad_32e[0x7e4 - 0x32e];
};
class T51E060Scn {
public:
    char* Name_4CE680();
    char* Text_4CFA00(int i);
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class C_scr_vc_51E060 : public B51E060 {
public:
    virtual void vslot_00(int a1);
    C_scr_vc_51E060(char* text, char fromGame, int pic);
    C_vt621F6C* field_7e4;        // +0x7E4
    C_pnl_txt* field_7e8;         // +0x7E8
    C_vt621F6C* field_7ec;        // +0x7EC
    C_pnl_btn* field_7f0;         // +0x7F0
    C_pnl_btn* field_7f4[3];      // +0x7F4
    unsigned char field_800;      // +0x800
    char pad_801[3];
    int field_804;                // +0x804
};
static inline C_vt62D238* W51E060() { return (C_vt62D238*)g_6645c4->world_41C; }
MATCH_FUNC(0x51E060)
C_scr_vc_51E060::C_scr_vc_51E060(char* text, char fromGame, int pic)
    : B51E060("Mission Dialog")
{
    char count = 0;
    field_7e4 = 0;
    field_7f0 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    field_800 = fromGame;
    field_804 = 0;
    char title[260];
    char bg[260];
    for (int i = 0; i < 3; i++)
        field_7f4[i] = 0;
    strcpy(bg, "scr9");
    int dd = g_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, bg, 0xc38c, 1)) {
        field_dc = 1;
        return;
    }
    SetupShadowArea_4A2D50(0);
    char* n = ((T51E060Scn*)W51E060()->obj_6c)->Name_4CE680();
    if (n && *n) {
        strcpy(title, n);
        title[strlen(n) - 4] = 0;
    } else {
        strcpy(title, Str_4A2180(0x2655));
    }
    M_4A4830(this, &field_7e4, title, 3, 0xc, 0x31a, 0x28, 1, 1, 1, 0);
    M_4A4830(this, &field_7e8, text, 0x8e, 0x195, 0x229, 0x7a, 0xb, 0, 0, 1);
    ((C_vt622060*)this)->M_4A55F0(&field_7ec, field_7e8, 0x14);
    field_7e8->SetBevel_10C(0, field_328[0], field_328[1], field_328[2], field_328[3],
                       field_328[4], field_328[5]);
    field_7e8->SetTextColors_4BBA80(0, 0xc8c8c8);
    M_4A3D40(this, &field_7f0, 0xfa1, 0, 0x25d, 0x230, 0xbe, 0x25, 0, 0, 0);
    M_4A3D40(this, &field_7f4[0], 0x2a31, 0, 5, 0x230, 0xbe, 0x25, 0, -1, 0);
    M_4A3D40(this, &field_7f4[1], 0x2a32, 0, 0xcd, 0x230, 0xbe, 0x25, 0, -1, 0);
    M_4A3D40(this, &field_7f4[2], 0x2a37, 0, 0x195, 0x230, 0xbe, 0x25, 0, -1, 0);
    for (int k = 0; k < 3; k++)
        field_7f4[k]->SetRadioGroup_4AF400(field_7f4, 3);
    if (((T51E060Scn*)W51E060()->obj_6c)->Text_4CFA00(0)) {
        field_7e8->SetTextLines_FC(((T51E060Scn*)W51E060()->obj_6c)->Text_4CFA00(0), 0);
        field_7f4[1]->SelectRadio_4AF870();
        count = 1;
    } else {
        field_7f4[1]->SetActive_14(0);
    }
    if (((T51E060Scn*)W51E060()->obj_6c)->Text_4CFA00(4)) {
        if (!count) {
            field_7e8->SetTextLines_FC(((T51E060Scn*)W51E060()->obj_6c)->Text_4CFA00(4), 0);
            field_7f4[0]->SelectRadio_4AF870();
        }
        count++;
    } else {
        field_7f4[0]->SetActive_14(0);
    }
    if (((T51E060Scn*)W51E060()->obj_6c)->Text_4CFA00(1)) {
        if (!count) {
            field_7e8->SetTextLines_FC(((T51E060Scn*)W51E060()->obj_6c)->Text_4CFA00(1), 0);
            field_7f4[2]->SelectRadio_4AF870();
        }
        count++;
    } else {
        field_7f4[2]->SetActive_14(0);
        if (!count)
            field_7e8->SetActive_14(0);
    }
    if (count == 1) {
        field_7f4[0]->SetActive_14(0);
        field_7f4[1]->SetActive_14(0);
        field_7f4[2]->SetActive_14(0);
    }
    SetCurrChild_4A1DD0(field_7f0);
    field_804 = pic;
}
#pragma function(strcpy, strlen)
#endif

class Td51e520 {
public:
    void Other_51e520();
};
MATCH_FUNC(0x51E500)
C_scr_vc* C_scr_vc::D_51E500(int flags)
{
    ((Td51e520*)this)->Other_51e520();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x51E520 — dtor: delete the child panels (+0x7E4..+0x7F0, +0x7F4[3]),
// then the screen base dtor 0x4B9B50. Address-suffixed dtor view over a local
// vptr-carrying base (like 0x503E00).
class T51E520Obj {
public:
    virtual ~T51E520Obj();
};
class B51E520 {
public:
    virtual void vslot_00(int a1);
    ~B51E520();                   // 0x4B9B50
    char pad_04[0x7e4 - 4];
};
class C_scr_vc_51E520 : public B51E520 {
public:
    virtual void vslot_00(int a1);
    ~C_scr_vc_51E520();
    T51E520Obj* field_7e4;        // +0x7E4
    T51E520Obj* field_7e8;        // +0x7E8
    T51E520Obj* field_7ec;        // +0x7EC
    T51E520Obj* field_7f0;        // +0x7F0
    T51E520Obj* field_7f4[3];     // +0x7F4
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51E520)
C_scr_vc_51E520::~C_scr_vc_51E520()
{
    delete field_7e4;
    delete field_7e8;
    delete field_7ec;
    delete field_7f0;
    for (int i = 0; i < 3; i++)
        delete field_7f4[i];
}
#endif

// 0x51E5D0 — slot +0x30 (draw): base draw; with the picture: full redraw
// fill, then draw the picture clipped to (x+0x90, y+0x61)..(x+0x2B3, y+0x180).
class T51E5D0Pic {
public:
    void Draw_4A9F30(TField20Obj* area, int x, int y, int a4, int a5);
};
MATCH_FUNC(0x51E5D0)
void C_scr_vc::Draw_51E5D0()
{
    Draw_4B9B90();
    if (picture_804)
    {
        slot_10(0);
        if (need_redraw_38 == 2)
            render_area_20->Fill_460180(clip_rect_24, fill_color_468);
        if (render_area_20->Lock_45FD90("scr_vc::draw", 1))
        {
            render_area_20->SetClipBounds_460740(x_0c + 0x90, y_10 + 0x61,
                                           x_0c + 0x2b3, y_10 + 0x180);
            picture_804->Draw_4A9F30(render_area_20, x_0c + 0x90, y_10 + 0x61, 0, 0);
            render_area_20->SetClipRect_460660((int)clip_rect_24);
            render_area_20->Unlock_45FE10("scr_vc::draw");
        }
        slot_11();
    }
}

// 0x51E690 — slot +0xC4 (child notify): the three page buttons show the
// victory / scenario / hints text (world +0x6C strings 4, 0, 1); OK closes
// the dialog: back to the game (restarting a paused single-player game), or
// 0x5B9430 when shown before the game started.
class T51E690Str {
public:
    char* GetStr_4CFA00(int a1, int a2);
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
static inline C_vt62D238* W51E690() { return (C_vt62D238*)g_6645c4->world_41C; }
class T51E690Txt : public C_vt621F6C {
public:
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63(char* text);   // +0xFC set text
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51E690)
int C_scr_vc::Notify_51E690(C_vt621F6C* who, int code, int a3, int a4)
{
    if (code == 1)
    {
        if (who == page_btns_7f4[0])
            text_7e8->slot_63(((T51E690Str*)W51E690()->obj_6c)->GetStr_4CFA00(4, 0));
        if (who == page_btns_7f4[1])
            text_7e8->slot_63(((T51E690Str*)W51E690()->obj_6c)->GetStr_4CFA00(0, 0));
        if (who == page_btns_7f4[2])
            text_7e8->slot_63(((T51E690Str*)W51E690()->obj_6c)->GetStr_4CFA00(1, 0));
        if (who == ok_btn_7f0)
        {
            if (in_game_800)
            {
                if (g_6645c4->Get9A9_4217B0() == 1 && g_6645c4->field_B3C == 0)
                    g_6645c4->Hook_41F730(0, 0);
                g_66EA48.SetCurrentPanel_49F770("Blank Screen", 0);
                g_6645c4->M_421F20();
                g_66EA48.SetCurrentPanel_49F770("Game Screen", 0);
            }
            else
                g_6645c4->M_5B9430();
            g_66EA48.DestroyPanel_49F960("Mission Dialog");
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
