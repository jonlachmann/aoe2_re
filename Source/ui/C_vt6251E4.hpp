// TRIBE_Screen_Main_Menu — the main-menu screen (vtable 0x6251E4, panel_ez family; the
// 0x66EA48 screen-manager calls below go back to the "Main Menu" panel).
// Its 0x4EDC70 tick lives in free_ui.cpp; this TU holds the 0x4EFD70 mode
// switch that swaps the menu's sub-panels by the +0xC24 mode byte.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// Child controls of the menu (text/picture panels): slot 5 (+0x14) shows or
// hides, slot 7 (+0x1C) sets the rect, slot 63 (+0xFC) takes a picture id.
class T6251Ctl {
public:
    void ClearSelection_4BD5E0();              // 0x4BD5E0 clear selection
    virtual void Delete_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void SetPosSize_0C();
    virtual void Vt_04();
    virtual void SetActive_14(int a1);                          // +0x14
    virtual void SetPositioning_18();
    virtual void SetRect_1C(int a1, int a2, int a3, int a4);  // +0x1C
    virtual void SetRedraw_20();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Draw_30();
    virtual void DrawBackground_34();
    virtual void DrawOffset_38();
    virtual void DrawBackground_3C();
    virtual void Vt_16();
    virtual void Present_44();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Resize_50();
    virtual void Vt_21();
    virtual void Key_58();
    virtual void Char_5C();
    virtual void Command_60();
    virtual void User_64();
    virtual void Timer_68();
    virtual void Vt_27();
    virtual void MouseDown_70();
    virtual void MouseMove_74();
    virtual void MouseUp_78();
    virtual void DblClick_7C();
    virtual void Wheel_80();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void LeftDblClick_A4();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void RightDblClick_B8();
    virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual void Notify_C4();
    virtual void Vt_50();
    virtual void Contains_CC();
    virtual void SetFocus_D0();
    virtual void SetTabLinks_D4();
    virtual void Vt_54();
    virtual void HelpAt_DC();
    virtual void Vt_56();
    virtual void AllOk_E4();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void SetTextId_F8(int id);                          // +0xF8 set text id
    virtual void SetPicture_FC(PTRINT a1, int a2);                  // +0xFC

    void M_4A1E50(int a1, int a2);
    void SetNotifyIds_4AF4B0(int a1, int a2, int a3);
    void SetText_4AF510_4AF510(int a1, char* text2);
    void SetTextId_4AF720_4AF720(int a1, int id);
    void SetTextColor_4BBA80(int c0, int c1);   // 0x4BBA80 set the text colour pair (pnl_txt)

    char pad_04[0x6c - 0x04];
    int active_6c;                     // +0x6C active
    char pad_70[0x2c8 - 0x70];
    int f_2c8;                    // +0x2C8 (0x4F0F70: skip in the tab ring when set)
};

// Menu buttons (pnl_btn): 0x5A67D0 sets the pressed state.
class T6251Btn {
public:
    int Switch_5A67D0(int a1);
};

// Dialog constructed when the game has no player profile (0x828 bytes).
class T44CBD0_44CBD0 {
public:
    virtual void slot_000();
    char pad_04[PAD(0x828 - 0x04, 2524)];
    T44CBD0_44CBD0(void* parent, char* text, int a3, int mode);
};

// Matchmaking-service dialog opened by 0x4F1010 (0x880 bytes, ctor 0x4477D0).
class T4477D0_4477D0 {
public:
    virtual void slot_000();
    char pad_04[0x880 - 0x04];
    T4477D0_4477D0(void* parent);
};

// "History Screen" (0x810 bytes).
class T4EA260_4EA260 {
public:
    virtual void Delete_00();
    char pad_04[PAD(0x810 - 0x04, 2500)];
    T4EA260_4EA260();
};

// "Game Mission Dialog" (0x978 bytes).
class T4E91A0_4E91A0 {
public:
    virtual void Delete_00();
    char pad_04[PAD(0x978 - 0x04, 2916)];
    T4E91A0_4E91A0(void* a1, int a2, int a3, int a4);
};

class T4EE340Svcs;
class T4A2280Node;
class TDrawArea;
class TShape;
class T4A2F90Shape;
class T4A3A50Shape;
// vtable 0x6251E4 (was C_vt6251E4)
class TRIBE_Screen_Main_Menu {
public:
    virtual void Delete_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void SetPosSize_0C();
    virtual void Vt_04();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void Vt_07();
    virtual void SetRedraw_20(int a1);                          // +0x20 redraw
    virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11(); virtual void Draw_30();
    virtual void DrawBackground_34(); virtual void DrawOffset_38(); virtual void DrawBackground_3C(); virtual void Vt_16();
    virtual void Present_44(); virtual void Vt_18(); virtual void Vt_19(); virtual void Resize_50();
    virtual void Vt_21(); virtual void Key_58(); virtual void Char_5C(); virtual void Command_60();
    virtual void User_64(); virtual void Timer_68(); virtual void Vt_27(); virtual void MouseDown_70();
    virtual void MouseMove_74(); virtual void MouseUp_78(); virtual void DblClick_7C(); virtual void Wheel_80();
    virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35(); virtual void Vt_36();
    virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39(); virtual void Vt_40();
    virtual void LeftDblClick_A4(); virtual void Vt_42(); virtual void Vt_43(); virtual void Vt_44();
    virtual void Vt_45(); virtual void RightDblClick_B8(); virtual void OwnKey_BC(); virtual void OwnChar_C0();
    virtual int Notify_C4(T6251Ctl* who, int code, int id1, int id2);  // +0xC4 child notify (0x4EE340)
    virtual void Vt_50(); virtual void Contains_CC(); virtual void SetFocus_D0();
    virtual void SetTabLinks_D4();
    virtual void SetTabRing_D8(T6251Ctl** list, int n);   // +0xD8 set tab order (panel base 0x4A1FF0)
    virtual void HelpAt_DC(); virtual void Vt_56(); virtual void AllOk_E4(); virtual void Vt_58();
    virtual void Vt_59(); virtual void Vt_60(); virtual void Vt_61(); virtual void Vt_62();
    virtual void Vt_63(); virtual void Vt_64(); virtual void Vt_65(); virtual void Vt_66();
    virtual int MakePicButton_10C(void* parent, void* out, int x, int y, int w, int h, int a7,
                      int a8);                  // +0x10C create picture button (panel_ez 0x4A4010)
    virtual int MakeRadioButton_110(void* parent, void* out, int x, int y, int w, int h, int a7,
                      int a8);                  // +0x110 (panel_ez 0x4A4270)
    virtual void Vt_69(); virtual void Vt_70(); virtual void Vt_71();
    virtual int MakeText_120(void* parent, void* out, int text, int x, int y, int w, int h,
                      int a8, int a9, int a10, int a11);   // +0x120 create text (0x4A4570)
    typedef T6251Ctl Ctl;
    typedef T6251Btn Btn;
    typedef T6251Ctl Pic;
    typedef class TScrollBarPanel Slider;
    typedef class TListPanel List;
    typedef class T6251Join9F4 Join;
    typedef T4EE340Svcs Services;
    typedef class T6251Shape Shape;
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
    char pad_7e4[8];
#include "ui/main_menu_fields.inc"

    // panel_ez helpers (this-based)
    char* GetString_4A2180(int id);
    PTRINT GetString_4A2140(PTRINT id, char* buf, int len);
    void MessageBoxId_4A5CE0(int a1, PTRINT a2, int a3, int a4, int a5);
    void MessageBox_4A5D40(char* text, PTRINT a2, int a3, int a4, int a5); // message box by text
    void Set_4A64F0();
    void SetHelp_4A6520(T6251Btn* btn, int id, int a3);
    void SetCurrChild_4A1DD0(T6251Ctl* ctl);  // set current child
    void Redraw_4A66F0(T6251Ctl* ctl);  // redraw

    // menu-local
    void LeaveSession_4ECE90();
    void M_4ECF00();              // 0x4ECF00 +0x934/+0x930 pair
    void M_4ECF80();              // 0x4ECF80 +0x974/+0x970 pair
    void BuildResolutionPanel_4ED000();
    void BuildPanel948_4ED180();
    void BuildOptions_4ED280();
    void ActivateGroup_4ED310(int a1);
    void ShowAll_4ED360(int a1);
    void ActivateButtons_4ED630(int a1);
    int M_4EDC70();
    int RefreshSessions_4EDD40();               // 0x4EDD40 refresh the session list
    int Key_4EE0A0(int key, int a2, int alt, int ctrl, int shift); // slot +0xBC
    void M_4EE2D0();
    int M_4EDC50();
    int OptionsPanel_4EEC90();               // 0x4EEC90 mode 7 (options) sub-panel
    int ZonePanel_4EEFC0();
    void FillNameList_4EF0D0();              // 0x4EF0D0 (called when the PlayerName dialog closes)
    int Setup_4EF220();           // 0x4EF220 enable the mode-0 buttons, tab order
    int MultiplayerPanel_4EF780();               // 0x4EF780 multiplayer sub-panel
    void HostService_4F1010();              // 0x4F1010 host on the selected service
    int EditorPanel_4EFB00();
    void AboutPanel_4EFCA0();
    void SetMode_4EFD70(int mode);
    void SetTabRing_4F0F70(int a1);
    void JoinNamed_4F1280(char* name);
    void Join_4F1390(PTRINT a1);
    int JoinSession_4F1440();               // 0x4F1440 join the selected session
    int HostSavedGame_4F1C80(PTRINT a1);         // 0x4F1C80 host saved game a1 (char*)
    int Msg_4F1F50(unsigned msg, int wp);   // slot +0x64 (WM_USER)
    void EnableRowButton_4F22F0(T6251Ctl* ctl, int a2);
    void FillServiceList_4F0D70();
    TRIBE_Screen_Main_Menu* D_4ECE70(int flags);   // 0x4ECE70 scalar deleting dtor
    void M_4EDC60(int a1);
    void M_4F2350();
    void M_4F2370();
};
