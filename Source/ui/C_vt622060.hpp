// TEasy_Panel — panel_ez, the RGE "easy panel" screen base: vtable 0x622060,
// 87 slots (ctor 0x4A2370 calls the panel-base ctor 0x4A00E0;
// see C_vt622060_4A2370 in ui/C_vt621F6C.hpp). Derives from the panel base
// TPanel (slots 0..60, fields to +0xF8, base methods 0x4A0xxx..0x4A22xx);
// this class adds the panel_ez slots from 61, the fields from +0xF8 and the
// 0x4A23E0..0x4A6570 methods. The game screens (TRIBE_Screen_Options and
// the other 87/89/93-slot panel_ez vtables) derive from it.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/T51E7F0Entry.hpp"

class T4A2F90Shape {
public:
    char pad_00[0x18];
    int width_18;                 // +0x18 width
    int height_1c;                 // +0x1C height
    void Blt_460880(TDrawArea* area, int x, int y, int a4, int a5);
};

// Button object created by 0x4A3DE0: 0x2D4 bytes, ctor 0x4AF0E0.
class T4A3DE0Button {
public:
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x2d4 - 0xe0];
    T4A3DE0Button();              // 0x4AF0E0
    int Setup_4AF2E0(TDrawArea* area, PTRINT parent, int x, int y, int w, int h,
                 int a7, PTRINT font, int a9, int id);
    void Sound_4B0EA0(int sound);
    void Setup_4AF3A0(PTRINT text, int c0, int c1, int c2, int a5, int a6);
    void SetText_4AF510_4AF510(int a1, PTRINT text2);
    void SetBevel_4AF930(int n, int c0, int c1, int c2, int c3, int c4, int c5);
    void SetTextColors_4AF800(int index, int a, int b);
    void SetHiTextColors_4AF830(int index, int a, int b);
    void SetMultiState_4AF490(int a1);        // used by 0x4A4010
    void SetInt_5AED50(int a1);        // used by 0x4A4010/0x4A4270
    void SetShape_4AF4D0(int index, PTRINT shape, int frame); // used by 0x4A4010/0x4A4270
};

// Text panel created by 0x4A4600 (0x1A8 bytes, ctor 0x4B9F70) and list panel
// created by 0x4A5230 (0x1CC bytes, ctor 0x4B5950).
class T4A4600Txt;
class T4A5230Lst;


// engine: "panel_ez" (scoped strings panel_ez::draw_background etc.)
class T4A3A50Shape;
// vtable 0x622060 (was C_vt622060)
class TEasy_Panel : public TPanel {
public:
    virtual void GetDesignH_F4();
    virtual void GetDesignW_F8();
    virtual void DrawBackground_FC();
    virtual void SetDesignSize_100(int w, int h);                       // +0x100 resize to (w, h)
    virtual int CreateButtonFromIds_104(TPanel* parent, void* out, int text, int text2,
                        int x, int y, int w, int h, int a9, int a10, int a11); // +0x104 (0x4A3D40)
    virtual int CreateButton_108(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4, PTRINT a5, int a6,
                         int a7, int a8, int a9, int a10, int a11);
    virtual int CreateShapeButton_10C(TPanel* parent, void* out, int x, int y, int w,
                        int h, int font, int id);              // +0x10C (0x4A4010)
    virtual void CreateShapeButton2_110();
    virtual void CreateTextFromId_114();
    virtual int slot_70(int a1, void* out, int a3, int a4, int x, int y, int w,
                        int h, int* fonts, int a10, int a11, int a12, int a13); // +0x118 (0x4A4890)
    virtual int CreateText_11C(int a1, PTRINT a2, PTRINT a3, int a4, int a5, int a6, int a7,
                         int* a8, int a9, int a10, int a11, int c1, int c2);
    virtual int slot_72(TPanel* parent, void* out, int text, int x, int y,
                        int w, int h, int a8, int a9, int a10, int a11); // +0x120 (0x4A4570)
    virtual void slot_73();
    virtual int slot_74(PTRINT a1, PTRINT a2, PTRINT a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11);  // +0x128 (0x4A4830)
    virtual void CreateInput_12C();                                   // +0x12C (0x4A4B20)
    virtual void CreateEdit_130();                                   // +0x130 (0x4A4CE0)
    virtual int CreateDropDown_134(TPanel* parent, void* out, int a3, int a4, int x,
                        int y, int w, int h, int font);       // +0x134 (0x4A4ED0) create drop-down

    int design_w_F8;                 // +0xF8
    int design_h_FC;                 // +0xFC
    char name_100[0x103];         // +0x100 background picture name (0x4A33C0)
    unsigned char terminator_203;      // +0x203 terminator
    int bg_id_204;                // +0x204 background picture id
    TShape* bg_pic_208;      // +0x208 background picture (normal)
    TShape* bg_pic_alt_20C;      // +0x20C background picture (alternate)
    PTRINT palette_210;                // +0x210 cached palette (0x49FB60/0x49FE00)
    char name_214[0x104];         // +0x214 alternate picture name (0x4A38A0)
    int alt_bg_id_318;                // +0x318 alternate picture id
    int bg_mode_31C;                // +0x31C background mode: 0 at pos, 1 centred, 2 tiled
    int draw_fill_320;                // +0x320 fill/bevel enable
    int draw_bevel_324;                // +0x324 bevel enable
    unsigned char bevel_colors_328[6];   // +0x328 bevel colours
    char pad_32E[0x330 - 0x32E];
    int btn_color0_330;                // +0x330 button colour pair 0
    int btn_color0b_334;                // +0x334
    int btn_color1_338;                // +0x338 button colour pair 1
    int btn_color1b_33C;                // +0x33C
    int btn_color2_340;                // +0x340 button colour pair 2
    int btn_color2b_344;                // +0x344
    int text_color_348;                // +0x348 text colour pair
    int text_color2_34C;                // +0x34C
    int text_style_350;                // +0x350 text style
    char name_354[0x104];         // +0x354 button shape name (0x4A39F0)
    int btn_shape_id_458;                // +0x458 button shape id
    T4A3A50Shape* btn_shape_45C;                // +0x45C button shape (0x4A4010/0x4A4270)
    PTRINT bg_remap_460;                // +0x460 remap table for the background
    char pad_464[0x468 - 0x464];
    unsigned char fill_color_468;      // +0x468 fill colour (normal)
    unsigned char fill_color_alt_469;      // +0x469 fill colour (alternate)
    char pad_46A_2[0x2];
    int f_46c;  // +0x46C
    unsigned char modal_470;      // +0x470 modal flag (the game screen 0x4E2C00)
    char pad_471[0x474 - 0x471];
    int field_474;                // +0x474 (0x4A3710)
    PTRINT edit_color_478;                // +0x478 edit colour pair (0x4A4CE0)
    int edit_color2_47C;                // +0x47C
    T4A2F90Shape* bg_shape_480;      // +0x480 background shape
    // fields beyond +0x484 (to at least +0x7E0, 0x4A2AC0) are not named yet

    // Setup/teardown and loaders (bodies in ui/C_vt621F6C.cpp).
    int M_4A23E0(PTRINT a1, PTRINT a2, char* a3, int a4, int a5,
                 int a6, int a7, int a8, int a9, int a10);
    void Init_4A2AC0();
    void Teardown_4A2C70();
    void SetupShadowArea_4A2D50(int force);
    void Draw_4A2F40();           // 0x4A2F40 panel_ez draw
    int M_4A3370(int a1, int a2, int a3, int a4, int a5);
    void SetBackground_4A33C0(char* a1, int a2);
    int M_4A3430(char* Str, int FileHandle);
    int M_4A35A0(char* Str, int FileHandle);
    void M_4A3710(int a1, int a2);
    int M_4A3760(char* String1, int Delimiter);
    int SetAltBackground_4A38A0(char* a1, int a2);
    void SetInt_4A38F0(int v);
    void SetInt_4A3900(int v);
    void SetInt_4A3910(int v);
    void Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f);
    void Set_4A3960(int a, int b);
    void Set_4A3980(int a, int b);
    void Set_4A39A0(int a, int b);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetButtonShape_4A39F0(char* a1, int a2);
    void Get_4A3CF0(int* a, int* b);
    void M_4A6160(PTRINT a1, char* a2, int a3, int a4, int a5);
    int M_4A6290(char a1, int a2, int a3);
    int M_4A6360(class T4A6360Panel* a1, int a2, int a3, int a4);
    int M_4A6570(int a1, int a2, int a3, int a4);
    void ApplyTextColors_4A66A0(class S4BBA00* a1);   // apply text colours/style to a text panel
    void Redraw_4A66F0(class S4BBA00* a1);   // apply the +0x330 colour pair, style 2
    int M_4A55F0(void* out, void* list, int w);   // slot +0x13C create *out (scroll bar of list, width w) + 0x4BA530 attach
    int M_4A6730(TPanel* parent, class TRIBE_Panel_Timeline** out, int a3, int a4,
                 int a5, int a6, int c7, int c8, int c9, int c10, int a11,
                 int a12);                              // slot +0x154
    void Place_4A5BB0(TPanel* child, int x, int y, int w, int h); // slot +0x158
    void MessageBoxId_4A5CE0(int text, PTRINT a2, int a3, int a4, int a5);   // message box by string id
    void MessageBox_4A5D40(char* text, PTRINT a2, int a3, int a4, int a5); // message box by text
    void M_4A5D40_alias(char* text, int a2, int a3, int a4, int a5); // 0x4A5D40, second name (keeps 0x4F8000's two civ checks apart)
    int YesNoBoxId_4A5E50(int text, char* name, int w, int h);          // yes/no box by string id
    int YesNoBox_4A5EA0(char* text, char* name, int w, int h);        // yes/no box
    int M_4A5F70(char* text, int a2, char* name, int w, int h);
    int YesNoCancelId_4A6040(int text, char* name, int w, int h);          // yes/no/cancel by string id
    int YesNoCancel_4A6090(char* text, char* name, int w, int h);        // yes/no/cancel box
    void BusyOn_4A61E0();
    void BusyOff_4A6240();
    void M_4A4570(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11);
    void CreateButtonFromIds_4A3D40(int a1, int a2, int a3, int a4, PTRINT a5, int a6, int a7,
                  int a8, int a9, int a10, int a11);
    void M_4A4830(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
    void SetDesignSize_4A3410(int a, int b);
    void DrawBackground_4A2F90(int alt);
    int CreateButton_4A3DE0(PTRINT parent, T4A3DE0Button** out, PTRINT text, int text2,
                            PTRINT x, int y, int w, int h, int style, int font,
                            int id);
    int CreateShapeButton_4A4010(int parent, T4A3DE0Button** out, int x, int y, int w, int h,
                 int font, int id);
    int CreateShapeButton_4A4270(int parent, T4A3DE0Button** out, int x, int y, int w, int h,
                 int font, int id);
    int CreateText_4A4600(int parent, T4A4600Txt** out, int text, int x, int y, int w,
                 int h, int* fonts, int a9, int a10, int a11, int a12, int a13);
    int CreateTextFromId_4A44D0(int a1, void* out, int id, int a4, int a5, int a6, int a7,
                 int* a8, int a9, int a10, int a11, int a12, int a13); // slot +0x114
    int M_4A4890(int a1, T4A4600Txt** out, int a3, int a4, int x, int y, int w,
                 int h, int* fonts, int a10, int a11, int a12, int a13); // slot +0x118
    int M_4A4AC0(int a1, void* out, int a3, int a4, int x, int y, int w,
                 int h, int font, int a10, int a11);  // slot +0x124
    int CreateInput_4A4B20(int a1, class T4A4B20Txt** out, int a3, int a4, int a5,
                 int x, int y, int w, int h, int font); // slot +0x12C
    int CreateScrollbar_4A57B0(int a1, class T4A57B0Scroll** out, int a3, int a4, int a5,
                 int x, int y, int w, int h);         // slot +0x148
    int M_4A5920(int a1, class T4A5920Ctl** out, int a3, int a4, int x, int y,
                 int w, int h, int a9, int a10, int a11, int a12, int a13); // slot +0x150
    int M_4A5A60(int a1, class T4A5920Ctl** out, int a3, int x, int y, int w,
                 int h, int a8, int a9, int a10, int a11, int a12); // slot +0x14C
    int CreateList_4A5230(int parent, T4A5230Lst** out, int x, int y, int w, int h,
                 int font);
    void LoadButtonShape_4A3A50(char* name, int id);
    int CreateEdit_4A4CE0(int parent, class T4A4CE0Edit** out, int a3, int a4, int a5,
                 int x, int y, int w, int h, int font, int a11, int a12,
                 int a13);
    int CreateDropDown_4A4ED0(PTRINT parent, class T4A4ED0Drop** out, int a3, int a4, int x,
                 int y, int w, int h, int font);
    int CreateScrollbar_4A5480(int parent, class T4A5480Scroll** out,
                 class T4A5480Owner* owner, int a4, int x, int y, int w,
                 int h);
    void Set_4A64F0();
    void SetHelp_4A6520(TPanel* child, int id, int a3);
    int CreateScrollbar_4A5640(int parent, class T4A5640Scroll** out, int a3, int a4,
                 int a5, int x, int y, int w, int h);
    TEasy_Panel* D_4A23C0(int flags);   // 0x4A23C0 scalar deleting dtor (slot 0)
    void M_4A2F30(int a1);
};
