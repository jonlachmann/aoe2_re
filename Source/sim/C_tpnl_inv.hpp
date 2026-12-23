// TRIBE_Panel_Inven — class; layout promoted from the TU-local view TRIBE_Panel_Inven
// (sim/C_tpnl_inv.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TPanel;
class TDrawArea;
struct C_tpnl_inv_Player;   // sim/C_tpnl_inv.cpp

// engine: tpnl_inv ("tpnl_inv::draw" / "draw2" in 0x5A6B60)
// vtable 0x62BAEC (was C_tpnl_inv)
class TRIBE_Panel_Inven {
public:
    virtual void Delete_00();
    virtual void v_004();
    virtual void v_008();
    virtual void SetPosSize_0C();
    virtual void v_010();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void v_01c();
    virtual void SetRedraw_20(int a);
    virtual void v_024();
    virtual void v_028(int a);                                 // +0x28 pre/post hook
    virtual void v_02c();                                      // +0x2C post-draw
    virtual void Draw_30();
    virtual void DrawBackground_34();
    virtual void DrawOffset_38();
    virtual void DrawBackground_3C();
    virtual void v_040();
    virtual void Present_44();
    virtual void v_048();
    virtual void v_04c();
    virtual void Resize_50();
    virtual void v_054();
    virtual void Key_58();
    virtual void Char_5C();
    virtual void Command_60();
    virtual void User_64();
    virtual void Timer_68();
    virtual void v_06c();
    virtual void MouseDown_70();
    virtual void MouseMove_74();
    virtual void MouseUp_78();
    virtual void DblClick_7C();
    virtual void Wheel_80();
    virtual void v_084();
    virtual void v_088();
    virtual void v_08c();
    virtual void v_090();
    virtual void v_094();
    virtual void v_098();
    virtual void v_09c();
    virtual void v_0a0();
    virtual void LeftDblClick_A4();
    virtual void v_0a8();
    virtual void v_0ac();
    virtual void v_0b0();
    virtual void v_0b4();
    virtual void RightDblClick_B8();
    virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual void Notify_C4();
    virtual void v_0c8();
    virtual int Contains_CC(int x, int y);                           // +0xCC hit test
    char pad_04[0x0c - 0x04];
    int x_0c;                  // +0x0C x
    int y_10;                  // +0x10 y
    char pad_14[0x20 - 0x14];
    TDrawArea* render_area_20;         // +0x20 draw area
    int rect_24[4];                // +0x24 panel rect
    char pad_34[0x38 - 0x34];
    int need_redraw_38;                  // +0x38 redraw state
    char pad_3c[0x40 - 0x3c];
    TPanel* parent_40;          // +0x40 parent panel
    char pad_44[0x6c - 0x44];
    int active_6c;                  // +0x6C active
    int visible_70;                  // +0x70 visible
    char pad_74[0x8c - 0x74];
    PTRINT background_mode_8c;                  // +0x8C background mode
    char pad_90[0xf8 - 0x90];
#include "sim/tribe_panel_inven_fields.inc"
    void Base_4A1160();
    void SetPlayer_5A70E0(void* p);
    void SetRowFlag_5A72E0(unsigned int a1, char a2);
    int RowAt_5A73C0(int x, int y, int a3);
    int GetHelp_5A7340(int x, int y, int* help, int* a4, int* page, int* id, char* flag, int a8);
    void Refresh_5A7100();
    char HelpAt_5A7180(char** text, int* flag, int x, int y);   // 0x5A7180 vtable +0xDC tooltip
    char* GetString_4A2180(int id);                        // 0x4A2180 inner string lookup
    void DrawRow_5A6E80(int a1, int a2, int a3, char a4, int a5, int a6);
    void Draw_5A6B60();
    int HandleIdle_5A6F90();
    TRIBE_Panel_Inven* D_5A6A80(int flags);   // 0x5A6A80 scalar deleting dtor (slot 0)
    void M_5A6AA0(int a1, int a2);
};
