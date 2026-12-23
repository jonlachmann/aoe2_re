#include "vtable.h"
#include "ptrint.h"
#include "C_vt61FEAC.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"


// 0x44EE00 — constructor: screen base 0x4B0F30("Send Quick Message
// Dialog"), mode a2 at +0x808, then the dialog frame (0x4B0FA0, 540x35),
// the label (0x4A4570, string 0x2668 / 0x266D by mode) and the message edit
// box (0x4A4CE0), focused (0x4A1DD0).
// The label id as an if/else-assigned local (not an inline ternary argument)
// gives the original's eax/ecx picks in the label call.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
class S44EE00Area { public: PTRINT GetPitch_460650(); char* Get_4A3D20(); int Get_4A3D30(); };
extern int g_quick_msg_ime_66BDAC;
class B44EE00_4B0F30 {
public:
    B44EE00_4B0F30(char* name);   // 0x4B0F30
    ~B44EE00_4B0F30();            // 0x4B11A0
    int Setup_4B0FA0(PTRINT area, S44EE00Area* owner, int w, int h, char* pic, int picId, int a7);
    int AddLabel_4A4570(void* owner, void* slot, PTRINT str, int x, int y, int w, int h,
                        int a8, int a9, int a10, int a11);
    int AddEdit_4A4CE0(void* owner, void* slot, void* font, int a4, int a5, int x, int y,
                       int w, int h, int a10, int a11, int a12, int a13);
    void Focus_4A1DD0(void* p);
    PTRINT field_00;              // +0x00 vtable word
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61FEAC_44EE00 : public B44EE00_4B0F30 {
public:
    void* edit_800;
    void* label_804;
    int mode_808;
    C_vt61FEAC_44EE00(S44EE00Area* area, int mode);
};
MATCH_FUNC(0x44EE00)
C_vt61FEAC_44EE00::C_vt61FEAC_44EE00(S44EE00Area* area, int mode)
    : B44EE00_4B0F30("Send Quick Message Dialog"), mode_808(mode)
{
    SET_VTABLE(this, 61FEAC);
    if (!Setup_4B0FA0(area->GetPitch_460650(), area, 0x21c, 0x23, area->Get_4A3D20(), area->Get_4A3D30(), 1))
        return;
    int text;
    if (mode_808 == 0)
        text = 0x2668;
    else
        text = 0x266d;
    if (!AddLabel_4A4570(this, &label_804, text, 5, 5, 0x78, 0x19, 4, 1, 1, 0))
        return;
    if (!AddEdit_4A4CE0(this, &edit_800, g_str_empty_662BE0, 0x41, 0, 0x82, 5, 0x195, 0x19, 0xb, 1,
                        g_quick_msg_ime_66BDAC, 1))
        return;
    Focus_4A1DD0(edit_800);
}

class Td44ef20 {
public:
    void Other_44ef20();
};
MATCH_FUNC(0x44EF00)
TRIBE_Dialog_Send_Quick_Message* TRIBE_Dialog_Send_Quick_Message::D_44EF00(int flags)
{
    ((Td44ef20*)this)->Other_44ef20();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x44EF20 — destructor body: delete the two children, then the screen base
// dtor 0x4B11A0.
class T44EF20Child {
public:
    virtual ~T44EF20Child();
};
class B44EF20_4B11A0 {
public:
    virtual void vslot_00();
    ~B44EF20_4B11A0();            // 0x4B11A0
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61FEAC_44EF20 : public B44EF20_4B11A0 {
public:
    T44EF20Child* ok_800;
    T44EF20Child* label_804;
    virtual void vslot_00();
    ~C_vt61FEAC_44EF20();
};
MATCH_FUNC(0x44EF20)
C_vt61FEAC_44EF20::~C_vt61FEAC_44EF20()
{
    delete ok_800;
    delete label_804;
}

// 0x44EF90 — edit box notify: Enter (code 0) sends a non-empty message
// (chat: unless the game object takes it as a command (+0x5C), to all or to
// allies by 0x44ED50; command mode: 0x429930 in 0x4217C0 mode, else the
// debug sink), then both Enter and Esc (code 1) keep the edit state in
// 0x66BDAC, unpause (0x41F730) and close the dialog.
// Each exit carries its own copy of the close sequence (VC6 cross-jumps them
// from the compare on, after the send arm's esi/edi pops), and the player id
// comes through an inline world getter so &buf takes esi like the original.
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_49F630.hpp"
#include <string.h>
extern int g_quick_msg_ime_66BDAC;
typedef void (__cdecl* Fn44EF90Log)(void* self, const char* fmt, char* s);
static inline RGE_Game_World* W44EF90() { return g_game_6645c4->world_41C; }
MATCH_FUNC(0x44EF90)
int TRIBE_Dialog_Send_Quick_Message::Notify_44EF90(TPanel* who, int code, int a3, int a4)
{
#define CLOSE44EF90() \
            g_quick_msg_ime_66BDAC = edit_800->GetImeOpenStatus_4B4550(); \
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->last_41F660_B3C) \
                g_game_6645c4->Hook_41F730(0, 0); \
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0); \
            g_panel_system_66ea48.DestroyPanel_49F960("Send Quick Message Dialog"); \
            return 1;
    if (who && who == edit_800) {
        if (code == 0) {
            if (edit_800->GetText_4B32E0() && *edit_800->GetText_4B32E0()) {
                char buf[68];
                strcpy(buf, edit_800->GetText_4B32E0());
                if (!mode_808) {
                    if (!g_game_6645c4->slot_023(W44EF90()->curr_player_94, buf)) {
                        if (g_game_6645c4->Get9AA_4217C0())
                            Send_44ED50(buf);
                        else
                            Send_44ED50(buf);
                    }
                } else if (g_game_6645c4->Get9AA_4217C0()) {
                    g_comm_handler_664520->SendChat_429930(buf);
                } else {
                    ((Fn44EF90Log)sub_4378C0)(g_game_6645c4->log_sink_1CC, "%s", buf);
                }
                CLOSE44EF90()
            }
            CLOSE44EF90()
        }
        if (code == 1) {
            CLOSE44EF90()
        }
    }
#undef CLOSE44EF90
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

// 0x44F170 — mouse handler: a press outside the dialog (slot +0xCC) acts as
// the ok button; otherwise the panel_ez handler 0x4A3370.
MATCH_FUNC(0x44F170)
int TRIBE_Dialog_Send_Quick_Message::Mouse_44F170(int a1, int x, int y, int a4, int a5)
{
    if (!Contains_CC(x, y)) {
        Notify_C4(edit_800, 1, 0, 0);
        return 1;
    }
    return M_4A3370(a1, x, y, a4, a5);
}
