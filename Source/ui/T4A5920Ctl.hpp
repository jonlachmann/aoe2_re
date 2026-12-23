// T4A5920Ctl - the 0x244-byte picture/value control built by
// TEasy_Panel::M_4A5920 / M_4A5A60 (ui/C_TRIBE_Screen_Options.cpp; ctor
// 0x4B7F20, setup 0x4B8040; the TPicturePanel layout). The 0x4B8160..0x4B84A0
// bodies are matched on this class in ui/C_pnl_pic.cpp.
#pragma once
#include "ptrint.h"
#include "ui/C_vt621F6C.hpp"

class T4A5920Shape;           // ui/C_pnl_pic.cpp (0x51EB40 frame size)
class TShape;           // ui/T51E7F0Entry.hpp

class C_cluster_4A9AE0;
class T4A5920Ctl {
public:
    virtual void Delete_00();
    virtual void Vt_01();
    virtual void SetRect_08();
    virtual void SetPosSize_0C(int x, int y, int w, int h);   // +0x0C
    virtual void Vt_04();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void Vt_07();
    virtual int SetRedraw_20(int v);                          // +0x20
    T4A5920Ctl();                 // 0x4B7F20
    int Setup_4B8040(void* a1, PTRINT a2, int x, int y, int w, int h, PTRINT a7,
                     int a8, int a9, int a10);
#include "ui/tpanel_fields.inc"
#include "ui/tpicture_panel_fields.inc"
    void FreePicture_4B83D0();              // release (TPicturePanel)
    void M_4B8160(PTRINT a1, int a2);
    void M_4B81A0(int a1, int a2);
    void SetFrame_4B8440(int a1);
    void M_4B84A0(int a1, int a2, int a3);
    void M_4B84F0(TShape* pic);
};
