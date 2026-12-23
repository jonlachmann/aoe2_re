// TRIBE_Screen_Options — recovered name TRIBE_Screen_Options; vtable
// 0x625F80, 87 slots; skeleton: Source/skeleton/ui/C_TRIBE_Screen_Options_625F80.h.
// A panel_ez screen: derives from TEasy_Panel (ui/C_vt622060.hpp, panel_ez),
// which derives from the panel base TPanel (ui/C_vt621F6C.hpp).
// Declared here: the COMDAT-folded tiny getters this TU carries (they are
// shared with unrelated classes, see ui/C_TRIBE_Screen_Options.cpp) and the
// options screen's own 0x503xxx slots/fields (dtor 0x503E00 is a local view
// in the .cpp).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class T503FE0Txt;                 // pnl_txt-like child (0x4BCBC0), ui/C_TRIBE_Screen_Options.cpp
class TListPanel;                  // ui/C_pnl_lst.hpp
class THotkeyTable;            // hotkey table, game/C_global_6645C4.hpp

// vtable 0x625F80 (was C_TRIBE_Screen_Options)
class TRIBE_Screen_Options : public TEasy_Panel {
public:
    // Own fields (ctor 0x5038A0, dtor 0x503E00); the panel_ez part ends
    // below +0x7E4.
#include "ui/options_fields.inc"

    TRIBE_Screen_Options(int mode);   // 0x5038A0
    int Tick_503F40();            // slot +0x4C
    void Draw_503FE0();           // slot +0x30
    void Draw_4B9B90();           // base draw thunk (jmp 0x4A2F40)
    int DblClick_5047E0(int button, int x, int y, int ctrl, int shift); // slot +0x7C
    int MouseDown_504810(int button, int x, int y, int ctrl, int shift); // slot +0x70
    int Msg_504870(unsigned msg, unsigned w, int l);  // slot +0x88
    int Msg_5048C0(unsigned msg, unsigned w, int l);  // slot +0x8C
    int Msg_504920(unsigned msg, unsigned w, int l);  // slot +0x80
    int Wheel_504970(unsigned msg, unsigned w, int l); // slot +0x84
    void Bind_5049E0(int key, int a2, int a3, int ctrl, int shift); // rebind the selected hotkey
    int Key_504BB0(int key, int a5, int alt, int ctrl, int shift); // slot +0x58
    int Notify_504110(TPanel* who, int code, int id1, int id2); // slot +0xC4

    int Nop_407C00(int a, int b);
    int Nop_407C10(int a, int b, int c, int d);
    void Nop_4237A0();
    int Nop_4364F0(PTRINT a, PTRINT b);
    int GetDesignH_4474F0();
    int GetDesignW_447500();
    int Nop_5C6890(int a, int b, int c, int d, int e);
    TRIBE_Screen_Options* D_503880(int flags);   // 0x503880 scalar deleting dtor
    void FillKeys_504560(int group);
    void FillGroups_504720();
    void Reload_5047A0();
    void M_5047D0();
    void LogName_505380(char* out);
};
