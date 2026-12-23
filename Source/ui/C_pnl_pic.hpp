// TPicturePanel — pnl_pic, vtable 0x622D6C (61 slots: no slots of its own).
// The ctor 0x4B7F20 calls the panel-base ctor 0x4A0270: derives from
// TPanel (slots and fields to +0xF8); fields from +0xF8 are pnl_pic's.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/T51E7F0Entry.hpp"

// vtable 0x622D6C (was C_pnl_pic)
class C_cluster_4A9AE0;
class TPicturePanel : public TPanel {
public:
#include "ui/tpicture_panel_fields.inc"

    TPicturePanel* Init_4B7F20();
    void Tick_4B8510();
    int LoadPicture_4B81C0();
    void FreePicture_4B83D0();
    void Draw_4B8580();          // 0x4B8580 pnl_pic::draw (slot +0x30)
    TPicturePanel* D_4B7FD0(int flags);   // 0x4B7FD0 scalar deleting dtor
    void SetFrame_4B8440(int frame);    // 0x4B8440 show frame (resize to it)
    void M_4B84F0(PTRINT v);        // 0x4B84F0 set the +0x238 background shape, redraw
};
