// C_vt623C5C — bodies; the class lives in the authoritative C_vt623C5C.hpp.
#include "C_vt623C5C.hpp"
#include "sim/C_vt62C1E0.hpp"     // g_6645c4 and its inherited M_41F840
#include "engine-late/C_vt62D238.hpp"

// The player object returned by g_6645c4->M_41F840 is C_vt61E8A0; only this
// member is needed here (the full class lives in game/C_vt61E8A0.cpp).
class T4AD800Player {
public:
    void ClearSel_4AD800();
};

extern void __cdecl sub_5F90B0(void* p);
class Td4ccaf0 {
public:
    void Other_4ccaf0();
};
MATCH_FUNC(0x4CCAD0)
C_vt623C5C* C_vt623C5C::D_4CCAD0(int flags)
{
    ((Td4ccaf0*)this)->Other_4ccaf0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4CCAF0 — destructor: delete the seven +0x104..+0x11C child controls
// (through their slot 0 with 1), then the automatic panel-base dtor 0x4A03B0.
// The shadow base gives the compiler-emitted vptr store + EH frame.
class SdBase4CCAF0 {
public:
    virtual void Vt_00();
    ~SdBase4CCAF0();               // 0x4A03B0
    char pad_04[0x104 - 4];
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
int C_vt623C5C::Notify_4CCBB0(C_vt621F6C* who, int code, int id1, int id2)
{
    if (who) {
        if (who == (C_vt621F6C*)obj_104 && code == 1) {
            g_6645c4->slot_004(0, 0);
            return code;
        }
        if (who == (C_vt621F6C*)object_list_btn_108 && code == 1) {
            dialog_120 = new C_vt6234C8("Object List Dialog");
            if (dialog_120) {
                if (!dialog_120->Setup_4BD9B0(field_f8, (int)((S4AGetBulk*)field_f8)->Get_4A3D20(),
                                          ((S4AGetBulk*)field_f8)->Get_4A3D30(), 1,
                                          (int)GetString_4A2180(0x232a))) {
                    if (dialog_120)
                        dialog_120->Delete_00(1);
                    dialog_120 = 0;
                    return 1;
                }
            }
            return 1;
        }
        if (who == (C_vt621F6C*)obj_110 && code == 1) {
            g_6645c4->slot_004(0x12, 0);
            return code;
        }
        if (who == (C_vt621F6C*)obj_10c && code == 1) {
            g_6645c4->slot_004(0xe, 0);
            return code;
        }
        if (who == (C_vt621F6C*)obj_114 && code == 1) {
            g_6645c4->slot_004(0x14, 0);
            return code;
        }
        if (who == (C_vt621F6C*)obj_118 && code == 1) {
            g_6645c4->slot_004(3, 0);
            return code;
        }
        if (who == (C_vt621F6C*)obj_11c && code == 1) {
            if (g_6645c4->gameMode_1D8 == 4) {
                g_6645c4->SetGameMode_00C(6);
                g_6645c4->world_41C->resync_28 = (char)code;
                return code;
            }
            g_6645c4->SetGameMode_00C(4);
            return 1;
        }
        if (who == (C_vt621F6C*)dialog_120) {
            if (strcmp((char*)((S4A2060*)dialog_120)->Get_4A2060(), "Object List Dialog") == 0) {
                if (code == 1) {
                    int sel = dialog_120->SelectedId_164();
                    C_vt62C1E0* g = g_6645c4;
                    g->field_424 = sel;
                    g->field_428 = 0;
                    g->field_426 = 0;
                    g_6645c4->Destroy_4A2120(&dialog_120);
                    g_6645c4->slot_004(code, 0);
                    ((T4AD800Player*)g_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
                    return code;
                }
            } else if (strcmp((char*)((S4A2060*)dialog_120)->Get_4A2060(), "Terrain List Dialog") == 0) {
                if (code == 1) {
                    g_6645c4->editorTerrain_42A = dialog_120->SelectedId_164();
                    g_6645c4->Destroy_4A2120(&dialog_120);
                    g_6645c4->slot_004(2, 0);
                    return code;
                }
            } else {
                return 1;
            }
            if (code == 2) {
                g_6645c4->Destroy_4A2120(&dialog_120);
                SelectTool_4CD0F0(g_6645c4->field_1DC, g_6645c4->field_1DC);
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
    if (g_6645c4->Hook_41F660(0))
        return 0;
    int mode = g_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7)
        return 0;
    switch (key) {
    case 0x2e:
        if (g_6645c4->field_1DC == 0x12) {
            C_vt61CE24* u = (C_vt61CE24*)g_6645c4->CurrentPlayer_41F840()->field_1a4;
            if (u) {
                unsigned char level;
                if (u->sprite_list_18)
                    level = ((C_vt61DDB0*)u->sprite_list_18)->Min_41ABD0();
                else if (u->sprite_10)
                    level = ((C_cluster_525610*)u->sprite_10)->MinType_526430();
                else
                    level = 20;
                u->M_408030();
                if (!level)
                    view_fc->SetRedraw_20(2);
            }
            return 1;
        }
        break;
    case 0x21:
        if (g_6645c4->field_1DC == 3) {
            view_fc->GetRect_5D4190(&y1, &x1, &y0, &x0, 1);
            g_6645c4->world_41C->map_34->Elevate_4817A0(y1, x1, y0, x0, 0, 1, 1);
            g_6645c4->world_41C->map_34->Settle_47E0D0(y1, x1, y0, x0, 8);
            view_fc->SetRedraw_20(2);
            if (panel_100)
                panel_100->SetRedraw_20(2);
            return 1;
        }
        break;
    case 0x22:
        if (g_6645c4->field_1DC == 3) {
            view_fc->GetRect_5D4190(&y1, &x1, &y0, &x0, 1);
            g_6645c4->world_41C->map_34->Elevate_4817A0(y1, x1, y0, x0, 0, -1, 1);
            g_6645c4->world_41C->map_34->Settle_47E0D0(y1, x1, y0, x0, 8);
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
        ((T4AD800Player*)g_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
        break;
    case 18:
        ((T4AD800Player*)g_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
        break;
    case 2:
        view_fc->M_5D40F0(-1, -1, -1, -1);
        break;
    case 3:
        view_fc->M_5D40F0(-1, -1, -1, -1);
        break;
    default:
        break;
    }
    switch (a2)
    {
    case 1:
        object_list_btn_108->M_4AF870();
        return;
    case 18:
        obj_110->M_4AF870();
        return;
    case 14:
        obj_10c->M_4AF870();
        return;
    case 20:
        obj_114->M_4AF870();
        return;
    case 2:
        obj_114->M_4AF870();
        break;
    case 3:
        obj_118->M_4AF870();
        break;
    default:
        obj_104->M_4AF870();
        return;
    }
    ((T4AD800Player*)g_6645c4->CurrentPlayer_41F840())->ClearSel_4AD800();
}

// 0x4CD220 — slot +0x30 draw: when it has a draw area and is visible and
// active, clear the panel rect to colour 0 between the pre/post draw slots.
MATCH_FUNC(0x4CD220)
void C_vt623C5C::Draw_4CD220()
{
    if (render_area_20 && visible_70 && active_6c) {
        slot_10(0);
        render_area_20->Fill_460180(clip_rect_24, 0);
        slot_11();
    }
}
