// C_vt61F3CC — vtable class 0x61F3CC (skeleton: Source/skeleton/gfx/
// C_vt61F3CC_61F3CC.h holds all slots and lifted methods). A panel_ez game
// screen (base ctor 0x4B0F30 / dtor 0x4B11A0) with one list (+0x804) and
// four more child panels; picking a list entry stores its +0x814/+0x818
// values and notifies the parent (+0x40).
#pragma once

#include "Function.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_vt622060.hpp"

class C_vt61F3CC : public C_vt622060 {
public:
    // panel_ez slots 78..80 (0x4A5230 list, 0x4A5480, 0x4A55F0 scroll bar)
    virtual int MakeList_138(C_vt621F6C* parent, void* out, int x, int y, int w, int h, int font); // +0x138
    virtual void slot_79();
    virtual int MakeScrollBar_140(void* out, C_vt621F6C* owner, int w);   // +0x140
    char pad_484[0x800 - 0x484];
    C_vt621F6C* field_800;        // +0x800
    C_pnl_lst* list_804;         // +0x804 list
    C_vt621F6C* field_808;        // +0x808
    C_pnl_btn* ok_80c;         // +0x80C ok button
    C_pnl_btn* cancel_810;         // +0x810 cancel button
    unsigned short picked_814;     // +0x814 picked entry (0x4BCE60)
    int picked_data_818;                // +0x818 picked entry data (0x4BCE80)

    int Setup_4B0FA0(void* area, C_vt621F6C* parent, int w, int h, char* pic, int pal, int a7);
    int Setup_44BAB0(C_vt621F6C* parent, char* pic, int pal, int w, int h, int tx, int ty, int tw,
                     int th, char* title, int lx, int ly, int lw, int lh, int ca, int cb, short sel,
                     int okx, int cancelx, int by, int bw, int bh);
    unsigned short Get_44B9D0();
    int Get_44B9E0();
    int Notify_44BC70(void* who, int code, int a3, int a4);
    int M_4A6360(void* who, int code, int a3, int a4);
    C_vt61F3CC* D_44B9F0(int flags);   // 0x44B9F0 scalar deleting dtor
};
