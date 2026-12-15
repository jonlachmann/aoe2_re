// C_vt61F268 — the "Help Dialog" screen (vtable 0x61F268, panel_ez-derived:
// base ctor 0x4B0F30 / dtor 0x4B11A0). Setup 0x44B500 builds the buttons;
// +0x800 is the help topic string id, +0x804 the screen to return to.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_txt.hpp"

class C_vt61F268 : public C_vt622060 {
public:
    // panel_ez slots 78..86 and the 0x6225E0 screen-base slots 87/88
    virtual void MakeList_138(); virtual void slot_79(); virtual void MakeScrollBar_140();
    virtual void slot_81(); virtual void slot_82(); virtual void slot_83();
    virtual void slot_84(); virtual void slot_85(); virtual void slot_86();
    virtual void slot_87();
    virtual int SetupFrame_160(void* area, C_vt621F6C* parent, int w, int h, char* pic,
                        int pal, int a7);   // +0x160 dialog frame (0x4B0FA0)
    char pad_484[0x800 - 0x484];
    int topic_800;                // +0x800 help topic (string id)
    char back_804[0x100];         // +0x804 screen to reactivate on close
    C_vt621F6C* child_904;        // +0x904
    C_pnl_txt* text_908;          // +0x908 message text
    C_pnl_btn* ok_90c;            // +0x90C ok button
    C_pnl_btn* help_910;         // +0x910 more-help button (WinHelp)

    void Setup_44B500(C_vt621F6C* parent, char* back, int text, int topic, int x, int y);
    int Notify_44B860(void* who, int code, int a3, int a4);
    int Mouse_44B920(int a1, int x, int y, int a4, int a5);
    C_vt61F268* D_44B3E0(int flags);   // 0x44B3E0 scalar deleting dtor (slot 0)
};
