// C_vt62694C — vtable class 0x62694C (skeleton: Source/skeleton/ui/
// C_vt62694C_62694C.h). This TU carries the 5-byte tail-jump thunk into the
// thiscall target at 0x4A1160. The target is a placeholder until its class TU
// carries the body.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"   // TEasy_Panel

#include "ui/C_TribePopUpHelp.hpp"   // folded: T4A1160, T4A1440

class TTextPanel;
class TPanel;

class C_vt62694C {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9)
    V4(10) V4(11) V4(12) V4(13) V4(14) V4(15) V4(16) V4(17)
#undef V4
    virtual void MakeText_120();
    virtual void slot_73();
    virtual int MakeText_128(C_vt62694C* parent, TPanel** out, char* name, int x, int y,
                        int w, int h, int font, int a9, int a10, int a11);   // +0x128
    virtual void slot_75(); virtual void MakeEdit_130(); virtual void CreateDropDown_134();
    virtual void MakeList_138(); virtual void slot_79(); virtual void slot_80();
    virtual void slot_81(); virtual void slot_82(); virtual void slot_83();
    virtual void slot_84(); virtual void slot_85();
    virtual void SetChildRect_158(TTextPanel* child, int x, int y, int w, int h);       // +0x158
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
    TTextPanel* text_7e4;          // +0x7E4
    TPanel* rows_7e8[20];     // +0x7E8
    char pad_838[0x840 - 0x838];  // +0x838: sizeof 0x840 (new(0x840) before the ctors 0x51CFE0/0x51D140 in 0x58BA90, 0x5B17D0, 0x5B4420)
    void Show_51D400(char* text, char show);
    void Refresh_51D500();
    int Msg_51DFC0(unsigned a4, int a5);   // slot +0x64
    void Init_51E050();
    C_vt62694C* D_51D120(int flags);   // 0x51D120 scalar deleting dtor
};
