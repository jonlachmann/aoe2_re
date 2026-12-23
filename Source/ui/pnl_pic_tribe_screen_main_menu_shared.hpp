// pnl_pic_tribe_screen_main_menu_shared.hpp: TU-local records the files ui/pnl_pic.cpp, ui/tribe_screen_main_menu.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"
#include "ui/C_pnl_pic.hpp"
#include "ui/C_pnl_lst.hpp"
#include "sim/C_tpnl_btn.hpp"

// Child panel interface used by the screen (vtable slots used here only).
class T6251Panel {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);                                     // +0x14
    virtual void Vt_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                       int a8, int a9, void* left, void* top, void* right, void* bottom);  // +0x18
    virtual void Vt_07(int x, int y, int w, int h);                 // +0x1C
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62(int id);                                     // +0xF8
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67(int a1, int a2, int a3, int a4, int a5, int a6, int a7);  // +0x10C

    void M_4A1E50(int a1, short a2);
    void SetTextColors_4BBA80(int a1, int a2);
    void SetBackground_4BBAC0(int a1, unsigned char a2);
    int GetTextRect_4BD6A0(TRect* r);
    void SetNotifyIds_4AF4B0(short a1, int a2, int a3);
    void SetSound_4AF860(PTRINT a1);
    void Sound_4B0EA0(int a1);
    void M_5A6780();
    void M_5A67A0();
    void M_5A67B0(int a1);
    void M_5A6830(int a1);

#include "ui/tpanel_fields.inc"

    void Set174(int v) { ((TListPanel*)this)->sorted_174 = v; }
};

// 0x244-byte picture (ctor 0x4B7F20). The name buffer and resource/flags the
// 0x4B8040 setter writes live at +0xF8/+0x1FC/+0x200/+0x204/+0x20C/+0x210/
// +0x214 are addressed as raw offsets so this declaration keeps the original
// 0x244-byte tail layout (naming them in the class changed the 4EB4B0 EH frame).
class T6251Pic : public T6251Panel {
public:
    T6251Pic();
    int Setup_4B8040(PTRINT a1, void* a2, int a3, int a4, int a5, int a6, char* a7,
                 int a8, int a9, int a10);
    int GetX_47DA00();
    int Get_5C07A0();
    char pad_f8[sizeof(TPicturePanel) - sizeof(TPanel)];
};
