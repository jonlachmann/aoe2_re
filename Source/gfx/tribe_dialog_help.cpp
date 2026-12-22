// tribe_dialog_help.cpp: TU069 of the original link order (0x44B400-0x44B980), medium confidence; name: inferred: core vt:0x61F268 TRIBE_Dialog_Help.
// Classes: vt:0x61F268
// Assembled by Scripts/tu_move.py from Source/gfx/C_vt61F268.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_vt61F268.cpp
#include "C_vt61F268.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
#include "sim/C_vt62C1E0.hpp"         // g_game_6645c4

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
MATCH_FUNC(0x44B400)
C_vt61F268_44B400::C_vt61F268_44B400(int a1, int a2, int a3, int a4, int a5, int a6)
    : B44B400_4B0F30("Help Dialog")
{
    *(int*)this = 0x61f268;
    Setup_44B500(a1, a2, a3, a4, a5, a6);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x44B470)
C_vt61F268_44B470::~C_vt61F268_44B470()
{
    delete ok_90c;
    delete help_910;
    delete field_908;
    delete field_904;
}
#endif

MATCH_FUNC(0x44B500)
void TRIBE_Dialog_Help::Setup_44B500(TPanel* parent, char* back, int text, int topic, int x, int y)
{
    TPanel* list[2];
    ok_90c = 0;
    help_910 = 0;
    child_904 = 0;
    text_908 = 0;
    strcpy(back_804, back);
    topic_800 = topic;
    T44B500Font* font = (T44B500Font*)g_game_6645c4->Font_41F6A0(11);
    if (!SetupFrame_160(parent->GetRenderArea_460650(), parent, 0x154, 0x190,
                 ((S4AGetBulk*)parent)->Get_4A3D20(), ((S4AGetBulk*)parent)->Get_4A3D30(), 1))
        return;
    slot_74((int)this, (int)&text_908, text, 10, 10, 0x14a, 0x186, 0xb, 0, 0, 1);
    int lines = text_908->bottomLine_102 + 2;
    int h = font->height_8 * lines + 0x37;
    int px;
    if (parent->GetWidth_5C07A0() + parent->GetX_47DA00() >= x + 0x163)   // VC6 calls these in the other order (check_calls KNOWN)
        px = abs(parent->GetX_47DA00() - 5 - x);
    else if (parent->GetX_47DA00() + 10 <= x - 0x159)
        px = abs(x - parent->GetX_47DA00() - 0x159);
    else
        px = parent->GetWidth_5C07A0() / 2 - 0xaa;
    if (px < 0)
        px = 0;
    int py;
    int top = y - h;
    if (parent->GetY_49F620() <= top - 10)
        py = abs(top - parent->GetY_49F620() - 10);
    else if (h + y + 10 <= parent->GetHeight_5C05A0() + parent->GetY_49F620())
        py = abs(y - parent->GetY_49F620() + 10);
    else
        py = parent->GetHeight_5C05A0() / 2 - h / 2;
    if (py < 0)
        py = 0;
    slot_07(px, py, 0x154, h);
    slot_64(field_b4, field_bc);
    text_908->slot_07(10, 10, 0x14a, font->height_8 * lines);
    if (g_game_6645c4->Get9A9_4217B0() && topic >= 0) {
        char* s = GetString_4A2180(topic);
        if (s && *s)
            slot_65(this, &help_910, 0x243d, 0, 0x19, font->height_8 * lines + 0x14, 0x78, 0x19, 0xb, 0, 0);
    }
    if (!help_910)
        slot_65(this, &ok_90c, 0xfa1, 0, 0x6e, font->height_8 * lines + 0x14, 0x78, 0x19, 0xb, 0, 0);
    else
        slot_65(this, &ok_90c, 0xfa1, 0, 0xc3, font->height_8 * lines + 0x14, 0x78, 0x19, 0xb, 0, 0);
    TButtonPanel* ok = ok_90c;
    ok->hotkey_2a8 = 0x1b;
    ok->hotkeyShift_2ac = 0;
    ok->hotkeyCtrl_2b0 = 0;
    ok->hotkeyAlt_2b4 = 0;
    SetCurrChild_4A1DD0(ok_90c);
    list[0] = ok_90c;
    short n = 1;
    if (help_910) {
        list[1] = help_910;
        n = 2;
    }
    slot54_4A1FF0(list, n);
}

#ifndef MATCHED_NATIVE
// 0x44B860 — child notify: ok closes the dialog (reactivate +0x804, destroy
// "Help Dialog"); the help button does the same and opens empires.hlp at
// the +0x800 topic (HELP_KEY).
MATCH_FUNC(0x44B860)
int TRIBE_Dialog_Help::Notify_44B860(void* who, int code, int a3, int a4)
{
    int topic = topic_800;
    if (code == 1) {
        if (who == ok_90c) {
            g_panel_system_66ea48.SetCurrentPanel_49F770(back_804, 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Help Dialog");
            return 1;
        }
        if (who == help_910) {
            g_panel_system_66ea48.SetCurrentPanel_49F770(back_804, 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Help Dialog");
            void* hwnd = g_game_6645c4->hwnd_28;
            WinHelpA(hwnd, "empires.hlp", 0x101, (unsigned long)GetString_4A2180(topic));
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif

// 0x44B920 — mouse handler: a press outside the dialog (slot +0xCC) acts as
// the ok button; otherwise the panel_ez handler 0x4A3370.
MATCH_FUNC(0x44B920)
int TRIBE_Dialog_Help::Mouse_44B920(int a1, int x, int y, int a4, int a5)
{
    if (!Contains_CC(x, y)) {
        Notify_C4(ok_90c, 1, 0, 0);
        return 1;
    }
    return M_4A3370(a1, x, y, a4, a5);
}
