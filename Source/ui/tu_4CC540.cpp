// C_vt623C5C — bodies; the class lives in the authoritative C_vt623C5C.hpp.
#include "ptrint.h"
#include "C_vt623C5C.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"     // g_game_6645c4 and its inherited CurrentPlayer_41F840
#include "engine-late/C_vt62D238.hpp"

// 0x4CC540 — constructor (13 args, ret 0x34): panel base ctor, keep the owner
// panel (+0xF8), the map view (+0xFC) and the mini-map panel (+0x100), install
// the vtable, zero the controls, then base setup (0x4A0460); without a view
// it fails (+0xDC = 1). Builds six radio tool buttons Game/Obj/Move/Del/Turn/
// Elev (0x2D4-byte pnl_btn, ctor 0x4AF0E0) at x = 0, 0x34, .. 0x104, joins
// them in one radio group, disables Elev, adds the two-state Cmd toggle at
// 0x13A and selects the game object's current editor tool (+0x1DC).
class SdBase4CC540 {             // panel base: ctor 0x4A0270, dtor 0x4A03B0
public:
    virtual void Delete_00();
    SdBase4CC540();                // 0x4A0270
    ~SdBase4CC540();               // 0x4A03B0
    char pad_04[PAD(0x20 - 4, 40)];
    TDrawArea* render_area_20;  // +0x20
    char pad_24[PAD(0xdc - 0x24, 236)];
    int error_dc;                 // +0xDC
    char pad_e0[0xf8 - 0xe0];
};
class Btn4CC540 {                // pnl_btn (0x2D4 bytes)
public:
    virtual void Vt_00();
    virtual void Vt_04();
    virtual void Vt_08();
    virtual void Vt_0c();
    virtual void Vt_10();
    virtual void SetActive_14(int active);
    Btn4CC540();                   // 0x4AF0E0
    int Setup_4AF2E0(TDrawArea* area, void* parent, int x, int y, int w, int h,
                     int a7, PTRINT font, int a9, int a10);
    void Setup_4AF3A0(const char* text, int c0, int c1, int c2, int a5, int a6);
    int SetText_4AF510(short index, const char* text);
    void SetRadioGroup_4AF400(Btn4CC540** group, short n);
    void SetMultiState_4AF490(short n);
    char pad_04[PAD(0x2d4 - 4, 912)];
};
class C_vt623C5C_4CC540 : public SdBase4CC540 {
public:
    PTRINT field_f8;                 // +0xF8
    S5D40F0View* view_fc;         // +0xFC
    TPanel* panel_100;        // +0x100
    Btn4CC540* obj_104;           // +0x104 Game
    Btn4CC540* obj_108;           // +0x108 Obj
    Btn4CC540* obj_10c;           // +0x10C Del
    Btn4CC540* obj_110;           // +0x110 Move
    Btn4CC540* obj_114;           // +0x114 Turn
    Btn4CC540* obj_118;           // +0x118 Elev
    Btn4CC540* obj_11c;           // +0x11C Cmd
    TRIBE_Dialog_Object_List* dialog_120;       // +0x120
    virtual void Delete_00();
    C_vt623C5C_4CC540(TDrawArea* area, TPanel* parent, int x, int y, int w, int h,
                      int c0, int c1, int c2, PTRINT font, PTRINT owner, S5D40F0View* view,
                      TPanel* panel);
};
MATCH_FUNC(0x4CC540)
C_vt623C5C_4CC540::C_vt623C5C_4CC540(TDrawArea* area, TPanel* parent, int x, int y,
                                     int w, int h, int c0, int c1, int c2, PTRINT font,
                                     PTRINT owner, S5D40F0View* view, TPanel* panel)
    : field_f8(owner), view_fc(view), panel_100(panel)
{
    Btn4CC540* group[6];
    obj_104 = 0;
    obj_108 = 0;
    obj_10c = 0;
    obj_110 = 0;
    obj_114 = 0;
    obj_118 = 0;
    obj_11c = 0;
    dialog_120 = 0;
    if (!((TPanel*)this)->Setup_4A0460((PTRINT)area, (PTRINT)parent, x, y, w, h, 0))
        error_dc = 1;
    if (!view_fc) {
        error_dc = 1;
        return;
    }
    obj_104 = new Btn4CC540;
    if (!obj_104) {
        error_dc = 1;
        return;
    }
    obj_104->Setup_4AF2E0(render_area_20, this, 0, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_104->Setup_4AF3A0("Game", c0, c1, c2, -1, -1);
    obj_104->SetText_4AF510(1, "<Game>");
    obj_108 = new Btn4CC540;
    if (!obj_108) {
        error_dc = 1;
        return;
    }
    obj_108->Setup_4AF2E0(render_area_20, this, 0x34, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_108->Setup_4AF3A0("Obj", c0, c1, c2, -1, -1);
    obj_108->SetText_4AF510(1, "<Obj>");
    obj_110 = new Btn4CC540;
    if (!obj_110) {
        error_dc = 1;
        return;
    }
    obj_110->Setup_4AF2E0(render_area_20, this, 0x68, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_110->Setup_4AF3A0("Move", c0, c1, c2, -1, -1);
    obj_110->SetText_4AF510(1, "<Move>");
    obj_10c = new Btn4CC540;
    if (!obj_10c) {
        error_dc = 1;
        return;
    }
    obj_10c->Setup_4AF2E0(render_area_20, this, 0x9c, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_10c->Setup_4AF3A0("Del", c0, c1, c2, -1, -1);
    obj_10c->SetText_4AF510(1, "<Del>");
    obj_114 = new Btn4CC540;
    if (!obj_114) {
        error_dc = 1;
        return;
    }
    obj_114->Setup_4AF2E0(render_area_20, this, 0xd0, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_114->Setup_4AF3A0("Turn", c0, c1, c2, -1, -1);
    obj_114->SetText_4AF510(1, "<Turn>");
    obj_118 = new Btn4CC540;
    if (!obj_118) {
        error_dc = 1;
        return;
    }
    obj_118->Setup_4AF2E0(render_area_20, this, 0x104, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_118->Setup_4AF3A0("Elev", c0, c1, c2, -1, -1);
    obj_118->SetText_4AF510(1, "<Elev>");
    obj_118->SetActive_14(0);
    group[0] = obj_104;
    group[1] = obj_108;
    group[2] = obj_110;
    group[3] = obj_10c;
    group[4] = obj_114;
    group[5] = obj_118;
    obj_104->SetRadioGroup_4AF400(group, 6);
    obj_108->SetRadioGroup_4AF400(group, 6);
    obj_110->SetRadioGroup_4AF400(group, 6);
    obj_10c->SetRadioGroup_4AF400(group, 6);
    obj_114->SetRadioGroup_4AF400(group, 6);
    obj_118->SetRadioGroup_4AF400(group, 6);
    obj_11c = new Btn4CC540;
    if (!obj_11c) {
        error_dc = 1;
        return;
    }
    obj_11c->Setup_4AF2E0(render_area_20, this, 0x13a, 0, 0x32, 0x1e, 3, font, 1, 0);
    obj_11c->Setup_4AF3A0("Cmd", c0, c1, c2, -1, -1);
    obj_11c->SetText_4AF510(1, "<Cmd>");
    obj_11c->SetMultiState_4AF490(2);
    ((C_vt623C5C*)this)->SelectTool_4CD0F0(g_game_6645c4->game_state_1DC, g_game_6645c4->game_state_1DC);
}

// The player object returned by g_game_6645c4->CurrentPlayer_41F840 is RGE_Command; only this
// member is needed here (the full class lives in game/C_vt61E8A0.cpp).
class T4AD800Player {
public:
    void ClearSel_4AD800();
};

class Td4ccaf0 {
public:
    void Other_4ccaf0();
};
MATCH_FUNC(0x4CCAD0)
C_vt623C5C* C_vt623C5C::D_4CCAD0(int flags)
{
    ((Td4ccaf0*)this)->Other_4ccaf0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4CCAF0 — destructor: delete the seven +0x104..+0x11C child controls
// (through their slot 0 with 1), then the automatic panel-base dtor 0x4A03B0.
// The shadow base gives the compiler-emitted vptr store + EH frame.
class SdBase4CCAF0 {
public:
    virtual void Vt_00();
    ~SdBase4CCAF0();               // 0x4A03B0
    char pad_04[PAD(0x104 - 4, 336)];
};
class TDel4CCAF0 {               // child control: slot 0 = scalar deleting dtor
public:
    virtual void Delete(int flags);
};
class C_vt623C5C_4CCAF0 : public SdBase4CCAF0 {
public:
    TDel4CCAF0* obj_104;
    TDel4CCAF0* obj_108;
    TDel4CCAF0* obj_10c;
    TDel4CCAF0* obj_110;
    TDel4CCAF0* obj_114;
    TDel4CCAF0* obj_118;
    TDel4CCAF0* obj_11c;
    virtual void Vt_00();
    ~C_vt623C5C_4CCAF0();
};
MATCH_FUNC(0x4CCAF0)
C_vt623C5C_4CCAF0::~C_vt623C5C_4CCAF0()
{
    if (obj_104)
        obj_104->Delete(1);
    if (obj_108)
        obj_108->Delete(1);
    if (obj_110)
        obj_110->Delete(1);
    if (obj_10c)
        obj_10c->Delete(1);
    if (obj_114)
        obj_114->Delete(1);
    if (obj_118)
        obj_118->Delete(1);
    if (obj_11c)
        obj_11c->Delete(1);
}

// 0x4CD0F0 — message dispatch: a1==1/18 clears the current player selection,
// a1==2/3 pass -1,-1,-1,-1 to the +0xFC view (the byte-index switch table maps
// 3 to the same view arm); then a2 selects one of the six +0x104..+0x118
// controls (2/3 share the selection-clear tail, others return). The first
// switch needs four non-empty arms to make VC6 pick a jump table; separate
// 1/18 and 2/3 arms collapse to the same two targets.
// 0x4CCBB0 — slot +0xC4 child notify: the six tool buttons switch the game
// object's editor mode (+0x10 slot), +0x11C toggles map mode 4/6, +0x108 opens
// the "Object List Dialog"; when the dialog reports, store its selection
// (object +0x424 / terrain +0x42A) and close it (code 1) or just close and
// re-dispatch the current screen (code 2).
#include "ui/C_vt621F6C_views.hpp"
#include "ui/S4AGetBulk.hpp"
MATCH_FUNC(0x4CCBB0)
int C_vt623C5C::Notify_4CCBB0(TPanel* who, int code, int id1, int id2)
{
    if (who) {
        if (who == (TPanel*)obj_104 && code == 1) {
            g_game_6645c4->slot_004(0, 0);
            return code;
        }
        if (who == (TPanel*)object_list_btn_108 && code == 1) {
            dialog_120 = new TRIBE_Dialog_Object_List("Object List Dialog");
            if (dialog_120) {
                if (!dialog_120->Setup_4BD9B0(field_f8, (PTRINT)((S4AGetBulk*)field_f8)->Get_4A3D20(),
                                          ((S4AGetBulk*)field_f8)->Get_4A3D30(), 1,
                                          (PTRINT)GetString_4A2180(0x232a))) {
                    if (dialog_120)
                        dialog_120->Delete_00(1);
                    dialog_120 = 0;
                    return 1;
                }
            }
            return 1;
        }
        if (who == (TPanel*)obj_110 && code == 1) {
            g_game_6645c4->slot_004(0x12, 0);
            return code;
        }
        if (who == (TPanel*)obj_10c && code == 1) {
            g_game_6645c4->slot_004(0xe, 0);
            return code;
        }
        if (who == (TPanel*)obj_114 && code == 1) {
            g_game_6645c4->slot_004(0x14, 0);
            return code;
        }
        if (who == (TPanel*)obj_118 && code == 1) {
            g_game_6645c4->slot_004(3, 0);
            return code;
        }
        if (who == (TPanel*)obj_11c && code == 1) {
            if (g_game_6645c4->gameMode_1D8 == 4) {
                g_game_6645c4->SetGameMode_00C(6);
                g_game_6645c4->world_41C->resync_28 = (char)code;
                return code;
            }
            g_game_6645c4->SetGameMode_00C(4);
            return 1;
        }
        if (who == (TPanel*)dialog_120) {
            if (strcmp((char*)((TPanel*)dialog_120)->Get_4A2060(), "Object List Dialog") == 0) {
                if (code == 1) {
                    int sel = dialog_120->SelectedId_164();
                    TRIBE_Game* g = g_game_6645c4;
                    g->field_424 = sel;
                    g->field_428 = 0;
                    g->field_426 = 0;
                    g_game_6645c4->Destroy_4A2120(&dialog_120);
                    g_game_6645c4->slot_004(code, 0);
                    ((T4AD800Player*)g_game_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
                    return code;
                }
            } else if (strcmp((char*)((TPanel*)dialog_120)->Get_4A2060(), "Terrain List Dialog") == 0) {
                if (code == 1) {
                    g_game_6645c4->editorTerrain_42A = dialog_120->SelectedId_164();
                    g_game_6645c4->Destroy_4A2120(&dialog_120);
                    g_game_6645c4->slot_004(2, 0);
                    return code;
                }
            } else {
                return 1;
            }
            if (code == 2) {
                g_game_6645c4->Destroy_4A2120(&dialog_120);
                SelectTool_4CD0F0(g_game_6645c4->game_state_1DC, g_game_6645c4->game_state_1DC);
            }
            return 1;
        }
    }
    return 0;
}

// 0x4CCEF0 — slot +0xBC key handler (editor map modes 4/6/7 only, and only
// when 0x41F660(0) is clear): PgUp/PgDn raise/lower the selected map rect on
// the elevation screen (3), Delete removes the selected object on the unit
// screen (0x12) and redraws the view when the object's draw level is 0.
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61DDB0.hpp"
#include "sim/C_cluster_525610.hpp"
#include "engine-late/T5E5CF0Map.hpp"
MATCH_FUNC(0x4CCEF0)
int C_vt623C5C::Key_4CCEF0(unsigned key, int a5, int alt, int ctrl, int shift)
{
    int x0, y0, x1, y1;
    if (g_game_6645c4->Hook_41F660(0))
        return 0;
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7)
        return 0;
    switch (key) {
    case 0x2e:
        if (g_game_6645c4->game_state_1DC == 0x12) {
            RGE_Action_Object* u = (RGE_Action_Object*)g_game_6645c4->CurrentPlayer_41F840()->field_1a4;
            if (u) {
                unsigned char level;
                if (u->sprite_list_18)
                    level = ((RGE_Active_Sprite_List*)u->sprite_list_18)->Min_41ABD0();
                else if (u->sprite_10)
                    level = u->sprite_10->MinType_526430();
                else
                    level = 20;
                u->Kill_408030();
                if (!level)
                    view_fc->SetRedraw_20(2);
            }
            return 1;
        }
        break;
    case 0x21:
        if (g_game_6645c4->game_state_1DC == 3) {
            view_fc->GetRect_5D4190(&y1, &x1, &y0, &x0, 1);
            g_game_6645c4->world_41C->map_34->Elevate_4817A0(y1, x1, y0, x0, 0, 1, 1);
            g_game_6645c4->world_41C->map_34->Settle_47E0D0(y1, x1, y0, x0, 8);
            view_fc->SetRedraw_20(2);
            if (panel_100)
                panel_100->SetRedraw_20(2);
            return 1;
        }
        break;
    case 0x22:
        if (g_game_6645c4->game_state_1DC == 3) {
            view_fc->GetRect_5D4190(&y1, &x1, &y0, &x0, 1);
            g_game_6645c4->world_41C->map_34->Elevate_4817A0(y1, x1, y0, x0, 0, -1, 1);
            g_game_6645c4->world_41C->map_34->Settle_47E0D0(y1, x1, y0, x0, 8);
            view_fc->SetRedraw_20(2);
            if (panel_100)
                panel_100->SetRedraw_20(2);
            return 1;
        }
        break;
    }
    return 0;
}

MATCH_FUNC(0x4CD0F0)
void C_vt623C5C::SelectTool_4CD0F0(int a1, int a2)
{
    switch (a1)
    {
    case 1:
        ((T4AD800Player*)g_game_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
        break;
    case 18:
        ((T4AD800Player*)g_game_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
        break;
    case 2:
        view_fc->SetRect_5D40F0(-1, -1, -1, -1);
        break;
    case 3:
        view_fc->SetRect_5D40F0(-1, -1, -1, -1);
        break;
    default:
        break;
    }
    switch (a2)
    {
    case 1:
        object_list_btn_108->SelectRadio_4AF870();
        return;
    case 18:
        obj_110->SelectRadio_4AF870();
        return;
    case 14:
        obj_10c->SelectRadio_4AF870();
        return;
    case 20:
        obj_114->SelectRadio_4AF870();
        return;
    case 2:
        obj_114->SelectRadio_4AF870();
        break;
    case 3:
        obj_118->SelectRadio_4AF870();
        break;
    default:
        obj_104->SelectRadio_4AF870();
        return;
    }
    ((T4AD800Player*)g_game_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
}

// 0x4CD220 — slot +0x30 draw: when it has a draw area and is visible and
// active, clear the panel rect to colour 0 between the pre/post draw slots.
MATCH_FUNC(0x4CD220)
void C_vt623C5C::Draw_4CD220()
{
    if (render_area_20 && visible_70 && active_6c) {
        BeginDraw_28(0);
        render_area_20->Fill_460180(clip_rect_24, 0);
        EndDraw_2C();
    }
}
