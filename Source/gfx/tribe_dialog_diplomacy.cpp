// tribe_dialog_diplomacy.cpp: TU068 of the original link order (0x449290-0x44B400), medium confidence; name: inferred: core vt:0x61F084 TRIBE_Dialog_Diplomacy.
// Classes: vt:0x61F084
// Assembled by Scripts/tu_move.py from Source/gfx/C_vt61F084.cpp, Source/gfx/C_vt61F268.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_vt61F084.cpp
#include "C_vt61F084.hpp"
#include "sim/C_vt62C1E0.hpp"          // g_game_6645c4
#include "engine-late/C_vt62D238.hpp"  // the world

extern "C" void __cdecl sub_619860(int a1);

// Player view: +0x158 civ record (+0x0C palette/colour handle).
#include "game/C_vt61E15C.hpp"   // folded: Pal6203EC, T44B330Civ
#include "ui/C_vt622368.hpp"   // folded: T44B330Player

#include "ui/C_vt6225E0.hpp"
#include "game/C_global_66451C.hpp"
#ifndef MATCHED_NATIVE
// 0x449290 — constructor ("Diplomacy Dialog", dialog "dlg_dip"/0xC35E): clear
// the child tables, load "tradicon.shp" / "dlg_plbn.shp", build the labels,
// one row per other player (name, civ, stance text, the ally / neutral /
// enemy radio buttons and the four tribute buttons), the tribute amount
// texts, the ok / cancel / clear buttons and the tab ring.
// local view kept: the player objects' slot +0x1C, +0x155 civ and tech tree.
#include "types/sim/T59C600Tech.h"   // folded: EJ_List552, T449290Tree, T514980Tech, T514Tech, Tech52DD40
class T449290Obj78 {
public:
    int M_49A920(int a1, float a2, float a3, int a4, int a5, int a6);
};
class T449290Player {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int IsAlly_1C(int player);        // +0x1C
#define V449290F(n) virtual void f##n##0(); virtual void f##n##1(); virtual void f##n##2(); \
    virtual void f##n##3(); virtual void f##n##4();
    V449290F(0) V449290F(1) V449290F(2) V449290F(3) V449290F(4) V449290F(5) V449290F(6) V449290F(7)
    V449290F(8) V449290F(9) V449290F(a) V449290F(b) V449290F(c) V449290F(d) V449290F(e)
#undef V449290F
    virtual void Tribute_14C(int player, int attr, float amount, float fee);   // +0x14C (0x44A440)
    char pad_04[0x78 - 4];
    T449290Obj78* obj_78;         // +0x78
    char pad_7c[0x98 - 0x7c];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    char pad_a0[0xa2 - 0xa0];
    unsigned char type_a2;        // +0xA2
    char pad_a3[0xa8 - 0xa3];
    float* attrs_a8;              // +0xA8
    char pad_ac[0x155 - 0xac];
    unsigned char civ_155;        // +0x155
    char pad_156[0x102c - 0x156];
    T59C600Tech* tree_102c;       // +0x102C
    char M_4AD440(int player);    // stance towards a player
    unsigned char M_4AD430();
};
class B449290_4B0F30 {
public:
    B449290_4B0F30(char* name);   // 0x4B0F30
    ~B449290_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F084_449290 : public B449290_4B0F30 {
public:
    C_vt61F084_449290(TPanel* parent);
};
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);   // sprintf
typedef int (__cdecl* TSprintf449290)(char* buf, const char* fmt, long v);
typedef int (__cdecl* TSprintf449290s)(char* buf, char* fmt, long v);
extern "C" long __cdecl sub_5FCA14();
static inline int Human449290(int i)
{
    int any = 0;
    for (int j = 1; j <= g_game_6645c4->Get9B3_4219F0(); j++) {
        if (g_game_6645c4->Get_422210(j) == i) {
            int r = g_comm_handler_664520->PlayerState_42D580(j);
            if (r == 2 || r == 4)
                any = r;
        }
    }
    if (any == 2 || any == 4)
        return 1;
    return 0;
}
#endif

extern void __cdecl sub_5F90B0(void* p);
class Td44a260 {
public:
    void Other_44a260();
};

#ifndef MATCHED_NATIVE
// 0x44A260 — destructor body: delete every child panel (virtual dtor,
// slot 0) in the original order, the two shapes (dtor 0x51EAE0), then the
// screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class TChild44A260 {
public:
    virtual ~TChild44A260();
};
class TShape44A260 {
public:
    ~TShape44A260();              // 0x51EAE0
};
class B44A260_4B11A0 {
public:
    virtual void vslot_00();
    ~B44A260_4B11A0();            // 0x4B11A0
    char pad_04[0x800 - 4];
};
class C_vt61F084_44A260 : public B44A260_4B11A0 {
public:
    TChild44A260* p_800[11];      // +0x800
    TChild44A260* a_82c[8];       // +0x82C
    TChild44A260* b_84c[8];       // +0x84C
    TChild44A260* c_86c[8];       // +0x86C
    TChild44A260* d_88c[8];       // +0x88C
    TChild44A260* p_8ac;          // +0x8AC
    TChild44A260* e_8b0[8];       // +0x8B0 (buttons_8b0)
    TChild44A260* f_8d0[8];       // +0x8D0
    TChild44A260* g_8f0[8];       // +0x8F0
    TChild44A260* h_910[8];       // +0x910
    TChild44A260* p_930[0x18];    // +0x930
    TChild44A260* p_990;          // +0x990
    TChild44A260* p_994;          // +0x994
    TChild44A260* p_998;          // +0x998
    TChild44A260* p_99c;          // +0x99C
    TChild44A260* p_9a0;          // +0x9A0
    TShape44A260* shape_9a4;      // +0x9A4
    TShape44A260* shape_9a8;      // +0x9A8
    char pad_9ac[0x9bc - 0x9ac];
    TChild44A260* p_9bc;          // +0x9BC
    TChild44A260* p_9c0;          // +0x9C0
    TChild44A260* p_9c4;          // +0x9C4
    TChild44A260* p_9c8;          // +0x9C8
    virtual void vslot_00();
    ~C_vt61F084_44A260();
};
#endif

#ifndef MATCHED_NATIVE
// 0x44A440 — slot +0xC4 child notify (code 1 = pressed). Ok: send the cheat
// toggle and every changed stance, then the queued tributes (amount and
// fee), close the dialog. Cancel: close. Clear (+0x9A0): busy. Reset
// (+0x998): zero the queues and the button labels. A tribute button adds
// 100 (or what is left after the fee) to that player's queue.
#include "sim/C_vt62AAE0.hpp"
#include "ui/C_cluster_49F630.hpp"
extern int g_6542c0;
extern char g_662BE0[];
#endif

// ---- from Source/gfx/C_vt61F268.cpp
#include "C_vt61F268.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
#include "sim/C_vt62C1E0.hpp"         // g_game_6645c4

class Td44b470 {
public:
    void Other_44b470();
};

#ifndef MATCHED_NATIVE
// 0x44B400 — constructor: screen base 0x4B0F30("Help Dialog"), vtable
// 0x61F268, then the setup 0x44B500(a1..a6).
class B44B400_4B0F30 {
public:
    B44B400_4B0F30(char* name);   // 0x4B0F30
    ~B44B400_4B0F30();            // 0x4B11A0
    char pad_00[0x914];
};
class C_vt61F268_44B400 : public B44B400_4B0F30 {
public:
    C_vt61F268_44B400(int a1, int a2, int a3, int a4, int a5, int a6);
    void Setup_44B500(int a1, int a2, int a3, int a4, int a5, int a6);
};

// 0x44B470 — destructor body: delete the four buttons, then the screen
// base dtor 0x4B11A0.
class T44B470Child {
public:
    virtual ~T44B470Child();
};
class B44B470_4B11A0 {
public:
    virtual void vslot_00();
    ~B44B470_4B11A0();            // 0x4B11A0
    char pad_04[0x904 - 4];
};
class C_vt61F268_44B470 : public B44B470_4B11A0 {
public:
    T44B470Child* field_904;
    T44B470Child* field_908;
    T44B470Child* ok_90c;
    T44B470Child* help_910;
    virtual void vslot_00();
    ~C_vt61F268_44B470();
};
#ifndef MATCHED_NATIVE
C_vt61F268_44B470::~C_vt61F268_44B470();   // moved to Source/gfx/tribe_dialog_help.cpp
#endif

#endif

// 0x44B500 — setup: copy the return-screen name, keep the topic, build the
// 340-wide frame (0x4B0FA0 via slot +0x160), the message text (slot +0x128,
// font record 11) sized to its line count, place the dialog beside (x, y)
// clamped to the parent, then the optional more-help button (topic string
// set and 0x4217B0) and the ok button, focus ok and link the tab ring.
#include "ui/S4AGetBulk.hpp"
#include <stdlib.h>
#include <string.h>
struct T44B500Font { int f0, f4, height_8; };   // 12-byte 0x41F6A0 record

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall WinHelpA(void* hwnd, const char* file,
                                                          unsigned int cmd, unsigned long data);

#endif


#ifndef MATCHED_NATIVE
// logic-check 2026-12-17: +0x934 field flag is false positive; original
// [edx+esi+0x934] indexes stance_930[k+1] (0x938/0x930 are k+2/k), ours uses
// cached pointers in ebp/ebx/edi for the same slots; 3->1 0x4AF870 call count
// is tail merging of the three radio-select arms.
// WIP: 284 instructions differ (was 308; permute: moved any=0 earlier and removed tmp1 temp kept for gain; repaired invalid row++/flag swaps and restored neutral decl/tmp2/compound/comm/parens/pad/flag-if). Left: register/scheduling differences.
// 2026-12-21 wave 6 (264 -> 160): the third stance button's index `k + 2` named once (`int k2 = k + 2;`,
// namesub2) at the top of the stance block; naming `k + 1` as well is worse (196).
WIP_FUNC(0x449290) // 3968 vs 4001 B, ~450 diff lines, all in the per-player loop (prologue, labels and tail match): the orig keeps w spilled ([esp+0x20]) with ebp = &stance[k+2] and two spilled -esi constants (frame has 2 more dwords: tab[35] read off the frame), re-indexes stance[k+n] from a saved 12*(i-1) after 0x4AD440 (three separate 0x4AF870 calls); ours enregisters w in ebp and keeps &stance[k+n] live (one merged call). Tried 0-based loop, (i-1)*3 indices, block-scoped w, permute.py
C_vt61F084_449290::C_vt61F084_449290(TPanel* parent)
    : B449290_4B0F30("Diplomacy Dialog")
{
    TRIBE_Dialog_Diplomacy* s = (TRIBE_Dialog_Diplomacy*)this;
    int i;
    int n;
    int color;
    int any;
    int flag;
    int y;
    int row;
    int k;
    int j;
    char st;
    TButtonPanel* b;
    RGE_Game_World* w;
    char buf[100];
    TPanel* tab[35];

    *(int*)this = 0x61f084;
    for (i = 0; i < 11; i++)
        s->text_800[i] = 0;
    n = 0;
    for (i = 0; i < 8; i++) {
        s->name_82c[i] = 0;
        s->text_84c[i] = 0;
        s->civ_86c[i] = 0;
        s->stance_88c[i] = 0;
        s->buttons_8b0[i] = 0;
        s->buttons_8f0[i] = 0;
        s->buttons_8d0[i] = 0;
        s->buttons_910[i] = 0;
        s->arr_9cc[i] = 0;
        s->arr_9ec[i] = 0;
        s->arr_a0c[i] = 0;
        s->arr_a2c[i] = 0;
    }
    for (i = 0; i < 0x18; i++)
        s->stance_930[i] = 0;
    s->btn_990 = 0;
    s->btn_994 = 0;
    s->btn_99c = 0;
    s->btn_998 = 0;
    s->btn_9a0 = 0;
    s->text_8ac = 0;
    s->shape_9a4 = 0;
    s->shape_9a8 = 0;
    s->text_9c4 = 0;
    s->text_9c8 = 0;
    s->text_9c0 = 0;
    s->text_9bc = 0;
    s->time_9b0 = 0;
    s->time_9b8 = 0;
    s->time_9ac = 0;
    s->time_9b4 = 0;
    s->field_a50 = 0;
    if (!((TDialogPanel*)s)->Setup_4B0FA0((TDrawArea*)parent->GetRenderArea_460650(), parent, 0x31f, 0x211,
                                         "dlg_dip", 0xc35e, 1))
        return;
    s->M_4A0890(parent->GetWidth_5C07A0() / 2 - 0x17a, parent->GetHeight_5C05A0() / 2 - 0xed, 0x31f, 0x211);
    if (!(s->shape_9a4 = new TShape("tradicon.shp", 0xc62c)))
        return;
    if (!(s->shape_9a8 = (T44B330Shape*)new TShape("dlg_plbn.shp", 0xc63a)))
        return;
    if (!s->Text_4A4570(s, &s->text_800[0], 0x267b, 0x6e, 0x1f, 0x230, 0x1e, 1, 1, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_8ac, 0x2687, 0x228, 0x88, 0xaf, 0x3c, 0xb, 1, 1, 1))
        return;
    if (!s->Text_4A4570(s, &s->text_800[9], 0x2689, 0xf9, 0x60, 0x50, 0x14, 0xb, 0, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[10], 0x2688, 0x14c, 0x60, 0xd2, 0x14, 0xb, 1, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[1], 0x2686, 0x25, 0x6f, 0x82, 0x14, 0xb, 0, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[2], 0x267c, 0x95, 0x6f, 0x64, 0x14, 0xb, 0, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[3], 0x268a, 0xf9, 0x6f, 0x50, 0x14, 0xb, 0, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[4], 0x267d, 0x14c, 0x6f, 0x46, 0x14, 0xb, 1, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[5], 0x267e, 0x192, 0x6f, 0x46, 0x14, 0xb, 1, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[6], 0x267f, 0x1d8, 0x6f, 0x46, 0x14, 0xb, 1, 1, 0))
        return;
    ((TSprintf449290s)sub_5FCE14)(buf, s->GetString_4A2180(0x2680),
                                  (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46] * 100.0f));
    if (!s->Text_4A4830(s, &s->text_800[7], buf, 0x214, 0x88, 0xb4, 0x1e, 0xb, 0, 1, 0))
        return;
    if (!s->Text_4A4570(s, &s->text_800[8], 0x2681, 0x184, 0x182, 0x12c, 0x1e, 0xb, 0, 1, 0))
        return;
    s->selected_a4c = -1;
    w = g_game_6645c4->world_41C;
    row = 0;
    k = 0;
    y = 0x88;
    for (i = 1; i - 1 < w->player_count_48 - 1; i++) {
        if (i > 0) {
            if (g_game_6645c4->gameMode_1D8 == 5 || i == w->curr_player_94
                || ((T449290Player*)w->players_4c[i])->type_a2 != 0)
                flag = 1;
            else
                flag = 0;
            any = 0;
            if (i == w->curr_player_94)
                s->selected_a4c = row;
            if (((T449290Player*)w->players_4c[i])->type_a2 == 2)
                goto c8;
            if (!g_game_6645c4->Get9AA_4217C0())
                goto c11;
            for (j = 1; j <= g_game_6645c4->Get9B3_4219F0(); j++) {
                if (g_game_6645c4->Get_422210(j) == i) {
                    int r = g_comm_handler_664520->PlayerState_42D580(j);
                    if (r == 2 || r == 4)
                        any = r;
                }
            }
            if (any == 2 || any == 4)
                goto c11;
        c8:
            color = 8;
            goto cd;
        c11:
            color = 0xb;
        cd:
            if (!s->Text_4A4830(s, &s->name_82c[i - 1], w->players_4c[i]->str_98,
                                0x25, y, 0x82, 0x1e, color, 0, 1, 0))
                return;
            g_game_6645c4->GetMessageText_028(0x69, w->players_4c[i]->b155, 0, (int)buf, 100);
            if (!s->Text_4A4830(s, &s->civ_86c[i - 1], buf, 0xa9, y, 0x50, 0x1e, 0xb, 0, 1, 0))
                return;
            if (!s->Text_4A4570(s, &s->stance_88c[i - 1], -1, 0xf9, y, 0x50, 0x1e, 0xb, 0, 1, 0))
                return;
            if (((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->id_9c != i) {
                st = g_game_6645c4->world_41C->players_4c[i]->Stance_4AD440(((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->id_9c);
                if (i != w->curr_player_94 && st) {
                    if (st == 1)
                        s->stance_88c[i - 1]->SetTextId_F8(0x267e);
                    else
                        s->stance_88c[i - 1]->SetTextId_F8(0x267f);
                } else
                    s->stance_88c[i - 1]->SetTextId_F8(0x267d);
            } else
                s->stance_88c[i - 1]->SetActive_14(0);
            if (i != w->curr_player_94) {
                int k2 = k + 2;
                if (!s->Button_4A4270(s, &s->stance_930[k], 0x160, y, 0x1e, 0x1e, 0, 0))
                    return;
                s->stance_930[k]->SetHelp_4A21B0(0x768e, -1);
                if (!s->Button_4A4270(s, &s->stance_930[k + 1], 0x1a6, y, 0x1e, 0x1e, 0, 0))
                    return;
                s->stance_930[k + 1]->SetHelp_4A21B0(0x768f, -1);
                if (!s->Button_4A4270(s, &s->stance_930[k2], 0x1ec, y, 0x1e, 0x1e, 0, 0))
                    return;
                s->stance_930[k2]->SetHelp_4A21B0(0x7690, -1);
                if (g_game_6645c4->GetCA_421D60()) {
                    s->stance_930[k]->SetDisabled_4AF980(1);
                    s->stance_930[k + 1]->SetDisabled_4AF980(1);
                    s->stance_930[k2]->SetDisabled_4AF980(1);
                }
                for (j = k; j < k + 3; j++) {
                    s->stance_930[j]->SetRadioGroup_4AF400(&s->stance_930[k], 3);
                    if (g_game_6645c4->gameMode_1D8 == 5)
                        s->stance_930[j]->SetDisabled_4AF980(1);
                }
                st = ((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->M_4AD440(i);
                if (i != w->curr_player_94 && st) {
                    if (st == 1)
                        s->stance_930[k + 1]->SelectRadio_4AF870();
                    else
                        s->stance_930[k2]->SelectRadio_4AF870();
                } else
                    s->stance_930[k]->SelectRadio_4AF870();
            }
            if (!flag) {
                if (!g_game_6645c4->GetCA_421D60()
                    || ((T449290Player*)w->players_4c[w->curr_player_94])->IsAlly_1C(i)) {
                    if (!s->Button_4A3D40(s, &s->buttons_8d0[i - 1], -1, 0, 0x21c, y, 0x28, 0x1e, 0xb, 0, 0))
                        return;
                    if (!s->Button_4A3D40(s, &s->buttons_8f0[i - 1], -1, 0, 0x24d, y, 0x28, 0x1e, 0xb, 0, 0))
                        return;
                    if (!s->Button_4A3D40(s, &s->buttons_8b0[i - 1], -1, 0, 0x27c, y, 0x28, 0x1e, 0xb, 0, 0))
                        return;
                    if (!s->Button_4A3D40(s, &s->buttons_910[i - 1], -1, 0, 0x2af, y, 0x28, 0x1e, 0xb, 0, 0))
                        return;
                    s->buttons_8d0[i - 1]->SetShape_4AF4D0(0, s->shape_9a4, 0);
                    s->buttons_8f0[i - 1]->SetShape_4AF4D0(0, s->shape_9a4, 2);
                    s->buttons_8b0[i - 1]->SetShape_4AF4D0(0, s->shape_9a4, 3);
                    s->buttons_910[i - 1]->SetShape_4AF4D0(0, s->shape_9a4, 1);
                    s->buttons_8d0[i - 1]->SetInt_5AED50(10);
                    s->buttons_8f0[i - 1]->SetInt_5AED50(10);
                    s->buttons_8b0[i - 1]->SetInt_5AED50(10);
                    s->buttons_910[i - 1]->SetInt_5AED50(10);
                    s->buttons_8d0[i - 1]->SetHelp_4A21B0(0x7691, -1);
                    s->buttons_8f0[i - 1]->SetHelp_4A21B0(0x7692, -1);
                    s->buttons_8b0[i - 1]->SetHelp_4A21B0(0x7693, -1);
                    s->buttons_910[i - 1]->SetHelp_4A21B0(0x7694, -1);
                }
            }
            row++;
            y += 0x1e;
        }
        k += 3;
    }
    if (!s->Button_4A4010(s, &s->btn_990, 0x160, 0x17f, 0x1e, 0x1e, 0, 0))
        return;
    s->btn_990->SetState_F4(((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->M_4AD430());
    s->btn_990->SetHelp_4A21B0(0x7696, -1);
    if (g_game_6645c4->gameMode_1D8 == 5)
        s->btn_990->SetDisabled_4AF980(1);
    if (g_game_6645c4->gameMode_1D8 != 5) {
        if (!s->Button_4A3D40(s, &s->btn_994, 0xfa1, 0, 0x2a, 0x1a7, 0xd9, 0x1e, 0, 0, 0))
            return;
        s->btn_994->SetHelp_4A21B0(0x7531, -1);
        if (!s->Button_4A3D40(s, &s->btn_998, 0x2683, 0, 0x112, 0x1a7, 0xd9, 0x1e, 0, 0, 0))
            return;
        s->btn_998->SetHelp_4A21B0(0x7695, -1);
    }
    if (!s->Button_4A3D40(s, &s->btn_99c, 0xfa2, 0, 0x1fa, 0x1a7, 0xd9, 0x1e, 0, 0, 0))
        return;
    s->btn_99c->SetHelp_4A21B0(0x7532, -1);
    b = s->btn_99c;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    if (!s->Button_4A3D40(s, &s->btn_9a0, 0xfa9, 0, 0x2b4, 0x17f, 0x1e, 0x1e, 0, 0, 0))
        return;
    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1] - s->time_9b0));
    if (!s->Text_4A4830(s, &s->text_9c4, buf, 0x218, s->selected_a4c * 0x1e + 0x88, 0x31, 0x1e, 0xb, 0, 1, 0))
        return;
    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0] - s->time_9ac));
    if (!s->Text_4A4830(s, &s->text_9bc, buf, 0x249, s->selected_a4c * 0x1e + 0x88, 0x31, 0x1e, 0xb, 0, 1, 0))
        return;
    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3] - s->time_9b4));
    if (!s->Text_4A4830(s, &s->text_9c0, buf, 0x27a, s->selected_a4c * 0x1e + 0x88, 0x31, 0x1e, 0xb, 0, 1, 0))
        return;
    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2] - s->time_9b8));
    if (!s->Text_4A4830(s, &s->text_9c8, buf, 0x2ab, s->selected_a4c * 0x1e + 0x88, 0x31, 0x1e, 0xb, 0, 1, 0))
        return;
    if (((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_78->M_49A920(0x54, -1.0f, -1.0f, 1, 2, 0)) {
        s->field_a50 = 1;
        s->text_8ac->SetActive_14(0);
        s->text_800[7]->SetActive_14(1);
        s->text_9c4->SetActive_14(1);
        s->text_9bc->SetActive_14(1);
        s->text_9c0->SetActive_14(1);
        s->text_9c8->SetActive_14(1);
    } else {
        s->field_a50 = 0;
        s->text_8ac->SetActive_14(1);
        s->text_800[7]->SetActive_14(0);
        s->text_9c4->SetActive_14(0);
        s->text_9bc->SetActive_14(0);
        s->text_9c0->SetActive_14(0);
        s->text_9c8->SetActive_14(0);
    }
    if (((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->tree_102c->M_5903AB(0x1e) == 3)
        s->text_800[7]->SetActive_14(0);
    s->EnableAttr3_44B0F0();
    s->EnableAttr1_44B180();
    s->EnableAttr0_44B210();
    s->EnableButtons_44B2A0();
    s->SetCurrChild_4A1DD0(s->btn_994);
    if (s->btn_994) {
        tab[0] = s->btn_994;
        n = 1;
    }
    if (s->btn_998)
        tab[n++] = s->btn_998;
    if (s->btn_99c)
        tab[n++] = s->btn_99c;
    s->TPanel::slot54_4A1FF0(tab, n);
    s->SetInt_4A38F0(0);
}
#endif

MATCH_FUNC(0x44A240)
TRIBE_Dialog_Diplomacy* TRIBE_Dialog_Diplomacy::D_44A240(int flags)
{
    ((Td44a260*)this)->Other_44a260();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x44A260)
C_vt61F084_44A260::~C_vt61F084_44A260()
{
    int i;
    for (i = 0; i < 11; i++)
        delete p_800[i];
    for (i = 0; i < 8; i++) {
        delete b_84c[i];
        delete a_82c[i];
        delete c_86c[i];
        delete d_88c[i];
        delete f_8d0[i];
        delete g_8f0[i];
        delete e_8b0[i];
        delete h_910[i];
    }
    for (i = 0; i < 0x18; i++)
        delete p_930[i];
    delete p_990;
    delete p_994;
    delete p_99c;
    delete p_998;
    delete p_9a0;
    delete p_9bc;
    delete p_9c0;
    delete p_9c4;
    delete p_9c8;
    delete p_8ac;
    delete shape_9a4;
    delete shape_9a8;
}
#endif

#ifndef MATCHED_NATIVE
// WIP: 64 instructions differ (was 94; permute: split reassigned fee into fee_s1 in loop and expanded time += fee). Left: ebx/ebp roles swapped and remaining scheduling differences.
// W13: alias who local w (64), nested ifs (64), condition reorder (70); guided baseline no gain.
WIP_FUNC(0x44A440) // 3248 vs 3235 B, 287 diff (was 414): the parenthesised fee argument `(...->attrs_a8[46])` now gives the original fld/fstp [esp] in the four Tribute_14C calls. Left: ebx/ebp roles swapped (orig: who in ebp, no zero register until the reset block's local xor ebx; ours: who in ebx, zero in ebp from entry, cheat spilled). Tried: inline Fee()/Me() (hoists the fee above the object call), int/char cheat, inline reset/close helpers, float 0.0f stores, shared loop counters, permute.py
int TRIBE_Dialog_Diplomacy::Notify_44A440(TPanel* who, int code, int id1, int id2)
{
    char buf[256];
    int i;
    int p;
    int k;
    char st;
    float fee;
    float rate;
    double q;
    TRIBE_Command* sim;

    if (who && code == 1) {
        if (who == btn_994) {
            sim = (TRIBE_Command*)g_game_6645c4->world_41C->sim_68;
            if (g_6542c0) {
                unsigned char cheat = ((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->M_4AD430();
                if (btn_990->GetState_4AF9F0() != cheat)
                    sim->Send103Sub5_58DE30(((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->id_9c,
                                  btn_990->GetState_4AF9F0());
            }
            k = 0;
            for (i = 1; i - 1 < g_game_6645c4->world_41C->player_count_48 - 1; i++) {
                if (i != g_game_6645c4->world_41C->curr_player_94 && stance_930[k]) {
                    if (stance_930[k]->GetState_4AF9F0() == 1)
                        st = 0;
                    else
                        st = stance_930[k + 1]->GetState_4AF9F0() == 1 ? 1 : 3;
                    if (g_6542c0) {
                        if (((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->M_4AD440(i) != st)
                            sim->SendStance_58DE90(((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->id_9c, i,
                                          (unsigned char)st);
                        if (arr_9cc[i - 1] > 0.0f)
                            ((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->Tribute_14C(i, 3, arr_9cc[i - 1],
                                (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46]));
                        if (arr_a2c[i - 1] > 0.0f)
                            ((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->Tribute_14C(i, 1, arr_a2c[i - 1],
                                (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46]));
                        if (arr_9ec[i - 1] > 0.0f)
                            ((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->Tribute_14C(i, 0, arr_9ec[i - 1],
                                (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46]));
                        if (arr_a0c[i - 1] > 0.0f)
                            ((T449290Player*)g_game_6645c4->CurrentPlayer_41F840())->Tribute_14C(i, 2, arr_a0c[i - 1],
                                (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46]));
                    }
                }
                k += 3;
            }
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Diplomacy Dialog");
            return 1;
        }
        if (who == btn_99c) {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Diplomacy Dialog");
            return 1;
        }
        if (who == btn_9a0) {
            BusyOn_4A61E0();
            return 1;
        }
        if (who == btn_998) {
            time_9ac = 0;
            time_9b4 = 0;
            time_9b8 = 0;
            time_9b0 = 0;
            for (i = 0; i < 8; i++) {
                if (buttons_8b0[i])
                    buttons_8b0[i]->SetText_4AF510(0, g_662BE0);
                if (buttons_8f0[i])
                    buttons_8f0[i]->SetText_4AF510(0, g_662BE0);
                if (buttons_8d0[i])
                    buttons_8d0[i]->SetText_4AF510(0, g_662BE0);
                if (buttons_910[i])
                    buttons_910[i]->SetText_4AF510(0, g_662BE0);
                arr_9cc[i] = 0;
                arr_9ec[i] = 0;
                arr_a0c[i] = 0;
                arr_a2c[i] = 0;
            }
            ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3]);
            text_9c0->SetTextLines_FC(buf, 0);
            ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0]);
            text_9bc->SetTextLines_FC(buf, 0);
            ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1]);
            text_9c4->SetTextLines_FC(buf, 0);
            ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2]);
            text_9c8->SetTextLines_FC(buf, 0);
            EnableAttr3_44B0F0();
            EnableAttr1_44B180();
            EnableButtons_44B2A0();
            EnableAttr0_44B210();
            return 1;
        }
        fee = 0;
        if (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46] > 0.0)
            fee = g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[46];
        float fee_s1 = fee;
        for (i = 0, p = 1; i < g_game_6645c4->world_41C->player_count_48 - 1; i++, p++) {
            if (who == buttons_8b0[i]) {
                if (!EnableAttr3_44B0F0()) {
                    rate = fee_s1 + 1.0f;
                    fee_s1 = rate * 100.0f;
                    if (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3] - time_9b4 < fee_s1) {
                        q = (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3] - time_9b4) / rate;
                        arr_9cc[p - 1] += (float)q;
                        time_9b4 += rate * q;
                    } else {
                        arr_9cc[p - 1] += 100.0f;
                        time_9b4 = time_9b4 + fee_s1;
                    }
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld",
                        (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3] - time_9b4));
                    text_9c0->SetTextLines_FC(buf, 0);
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)arr_9cc[p - 1]);
                    buttons_8b0[i]->SetText_4AF510(0, buf);
                    EnableAttr3_44B0F0();
                    return 1;
                }
                float left = g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3] - time_9b4;
                if (left < 0.0f)
                    left = 0.0f;
                ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)left);
                text_9c0->SetTextLines_FC(buf, 0);
                EnableAttr3_44B0F0();
                return 1;
            }
            if (who == buttons_8d0[i]) {
                if (!EnableAttr1_44B180()) {
                    rate = fee_s1 + 1.0f;
                    fee_s1 = rate * 100.0f;
                    if (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1] - time_9b0 < fee_s1) {
                        q = (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1] - time_9b0) / rate;
                        arr_a2c[p - 1] += (float)q;
                        time_9b0 += rate * q;
                    } else {
                        arr_a2c[p - 1] += 100.0f;
                        time_9b0 += fee_s1;
                    }
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld",
                        (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1] - time_9b0));
                    text_9c4->SetTextLines_FC(buf, 0);
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)arr_a2c[p - 1]);
                    buttons_8d0[i]->SetText_4AF510(0, buf);
                    EnableAttr1_44B180();
                    return 1;
                }
                float left = g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1] - time_9b0;
                if (left < 0.0f)
                    left = 0.0f;
                ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)left);
                text_9c4->SetTextLines_FC(buf, 0);
                EnableAttr1_44B180();
                return 1;
            }
            if (who == buttons_8f0[i]) {
                if (!EnableAttr0_44B210()) {
                    rate = fee_s1 + 1.0f;
                    fee_s1 = rate * 100.0f;
                    if (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0] - time_9ac < fee_s1) {
                        q = (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0] - time_9ac) / rate;
                        arr_9ec[p - 1] += (float)q;
                        time_9ac += rate * q;
                    } else {
                        arr_9ec[p - 1] += 100.0f;
                        time_9ac += fee_s1;
                    }
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld",
                        (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0] - time_9ac));
                    text_9bc->SetTextLines_FC(buf, 0);
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)arr_9ec[p - 1]);
                    buttons_8f0[i]->SetText_4AF510(0, buf);
                    EnableAttr0_44B210();
                    return 1;
                }
                float left = g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0] - time_9ac;
                if (left < 0.0f)
                    left = 0.0f;
                ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)left);
                text_9bc->SetTextLines_FC(buf, 0);
                EnableAttr0_44B210();
                return 1;
            }
            if (who == buttons_910[i]) {
                if (!EnableButtons_44B2A0()) {
                    rate = fee_s1 + 1.0f;
                    fee_s1 = rate * 100.0f;
                    if (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2] - time_9b8 < fee_s1) {
                        q = (g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2] - time_9b8) / rate;
                        arr_a0c[p - 1] += (float)q;
                        time_9b8 += rate * q;
                    } else {
                        arr_a0c[p - 1] += 100.0f;
                        time_9b8 += fee_s1;
                    }
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld",
                        (long)(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2] - time_9b8));
                    text_9c8->SetTextLines_FC(buf, 0);
                    ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)arr_a0c[p - 1]);
                    buttons_910[i]->SetText_4AF510(0, buf);
                    EnableButtons_44B2A0();
                    return 1;
                }
                float left = g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2] - time_9b8;
                if (left < 0.0f)
                    left = 0.0f;
                ((TSprintf449290)sub_5FCE14)(buf, "%ld", (long)left);
                text_9c8->SetTextLines_FC(buf, 0);
                EnableButtons_44B2A0();
                return 1;
            }
        }
        fee = fee_s1;
    }
    return Forward_4A1BE0(who, code, id1, id2);
}
#endif

// 0x44B0F0 / 0x44B180 / 0x44B210 — 0x44B2A0's twins for the other three
// button rows (attributes 3, 1, 0 against +0x9B4, +0x9B0, +0x9AC).
MATCH_FUNC(0x44B0F0)
int TRIBE_Dialog_Diplomacy::EnableAttr3_44B0F0()
{
    int on;
    if (g_game_6645c4->gameMode_1D8 == 5 || !(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[3] - time_9b4 > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_8b0[i]) {
            if (i == selected_a4c)
                buttons_8b0[i]->SetDisabled_4AF980(1);
            else
                buttons_8b0[i]->SetDisabled_4AF980(on);
            if (field_a50)
                buttons_8b0[i]->SetActive_14(1);
            else
                buttons_8b0[i]->SetActive_14(0);
        }
    }
    return on;
}

MATCH_FUNC(0x44B180)
int TRIBE_Dialog_Diplomacy::EnableAttr1_44B180()
{
    int on;
    if (g_game_6645c4->gameMode_1D8 == 5 || !(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[1] - time_9b0 > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_8d0[i]) {
            if (i == selected_a4c)
                buttons_8d0[i]->SetDisabled_4AF980(1);
            else
                buttons_8d0[i]->SetDisabled_4AF980(on);
            if (field_a50)
                buttons_8d0[i]->SetActive_14(1);
            else
                buttons_8d0[i]->SetActive_14(0);
        }
    }
    return on;
}

MATCH_FUNC(0x44B210)
int TRIBE_Dialog_Diplomacy::EnableAttr0_44B210()
{
    int on;
    if (g_game_6645c4->gameMode_1D8 == 5 || !(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[0] - time_9ac > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_8f0[i]) {
            if (i == selected_a4c)
                buttons_8f0[i]->SetDisabled_4AF980(1);
            else
                buttons_8f0[i]->SetDisabled_4AF980(on);
            if (field_a50)
                buttons_8f0[i]->SetActive_14(1);
            else
                buttons_8f0[i]->SetActive_14(0);
        }
    }
    return on;
}

// 0x44B2A0 — enable state: in game mode 5 or once attribute 2 has not
// grown past +0x9B8, every button is enabled; otherwise only +0xA4C is.
// +0xA50 picks the slot_05 argument.
MATCH_FUNC(0x44B2A0)
int TRIBE_Dialog_Diplomacy::EnableButtons_44B2A0()
{
    int on;
    if (g_game_6645c4->gameMode_1D8 == 5 || !(g_game_6645c4->CurrentPlayer_41F840()->attrs_a8[2] - time_9b8 > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_910[i]) {
            if (i == selected_a4c)
                buttons_910[i]->SetDisabled_4AF980(1);
            else
                buttons_910[i]->SetDisabled_4AF980(on);
            if (field_a50)
                buttons_910[i]->SetActive_14(1);
            else
                buttons_910[i]->SetActive_14(0);
        }
    }
    return on;
}

// 0x44B330 — draw: the panel_ez body, then one civ icon per player (from
// player 1) in 0x1E-pixel rows at x + 0x2A, y + 0x88.
MATCH_FUNC(0x44B330)
void TRIBE_Dialog_Diplomacy::Draw_44B330()
{
    Draw_4A2F40();
    if (!shape_9a8)
        return;
    RGE_Game_World* w = g_game_6645c4->world_41C;
    BeginDraw_28(0);
    for (int i = 0; i < w->player_count_48 - 1; i++) {
        if (w->players_4c[i + 1]->color_table_158) {
            sub_619860(w->players_4c[i + 1]->color_table_158->f_0C);
            shape_9a8->Draw_51EFF0(render_area_20, x_0c + 0x2a, y_10 + i * 0x1e + 0x88, 0, 0);
        }
    }
    EndDraw_2C();
}

MATCH_FUNC(0x44B3E0)
TRIBE_Dialog_Help* TRIBE_Dialog_Help::D_44B3E0(int flags)
{
    ((Td44b470*)this)->Other_44b470();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
