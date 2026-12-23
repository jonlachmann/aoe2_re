// TRIBE_Dialog_Object_List — vtable class 0x6234C8 (skeleton: Source/skeleton/ui/
// C_vt6234C8_6234C8.h). This TU carries the 14-byte short getter 0x4BDE70.
// 0x4BD9B0 copies the +0x824 name records and builds the dialog (0x44BAB0).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// vtable 0x6234C8 (was C_vt6234C8)
class TRIBE_Dialog_Object_List {
public:
    virtual void Delete_00(int flags);   // +0x00 scalar deleting dtor (0x4BD990)
    virtual void slot_01();
    virtual void SetRect_08();
    virtual void SetPosSize_0C();
    virtual void slot_04();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void slot_07();
    virtual void SetRedraw_20();
    virtual void slot_09();
    virtual void PreDraw_28();
    virtual void PostDraw_2C();
    virtual void Draw_30();
    virtual void DrawBackground_34();
    virtual void DrawOffset_38();
    virtual void DrawBackground_3C();
    virtual void slot_16();
    virtual void Present_44();
    virtual void Input_48();
    virtual void slot_19();
    virtual void Resize_50();
    virtual void slot_21();
    virtual void Key_58();
    virtual void Char_5C();
    virtual void Command_60();
    virtual void User_64();
    virtual void Timer_68();
    virtual void slot_27();
    virtual void MouseDown_70();
    virtual void MouseMove_74();
    virtual void MouseUp_78();
    virtual void DblClick_7C();
    virtual void Wheel_80();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void LeftDblClick_A4();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void RightDblClick_B8();
    virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual void Notify_C4();
    virtual void slot_50();
    virtual void Contains_CC();
    virtual void SetFocus_D0();
    virtual void SetTabLinks_D4();
    virtual void LinkTabRing_D8();
    virtual void HelpAt_DC();
    virtual void slot_56();
    virtual void AllOk_E4();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71();
    virtual void MakeText_120();
    virtual void slot_73();
    virtual void slot_74();
    virtual void slot_75();
    virtual void MakeEdit_130();
    virtual void CreateDropDown_134();
    virtual void MakeList_138();
    virtual void slot_79();
    virtual void slot_80();
    virtual void slot_81();
    virtual void slot_82();
    virtual void slot_83();
    virtual void slot_84();
    virtual void slot_85();
    virtual void slot_86();
    virtual void slot_87();
    virtual void slot_88();
    virtual int SelectedId_164();          // +0x164 selected entry id
    virtual void slot_90();
    virtual int Load_16C();          // +0x16C
    virtual short CurrentId_170();        // +0x170 current entry id (0x4BDE70)
    char pad_04[PAD(0xdc - 0x04, 284)];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x814 - 0xe0];
    short selected_814;              // +0x814 selected row (-1 = none)
    char pad_816[0x81c - 0x816];
    int mode_81c;                // +0x81C
    short count_820;              // +0x820 entry count
    short current_822;              // +0x822
    char* records_824;              // +0x824 0x66-byte name records
    char** names_828;             // +0x828 copied names

    TRIBE_Dialog_Object_List(char* title);      // 0x4BD970 ctor (0x82C bytes)
    int Setup_4BD9B0(PTRINT a1, PTRINT a2, int a3, int a4, PTRINT a5);
    void Destroy_4BDB20();              // 0x4BDB20 dtor body
    short Sel_4BDBB0();           // slot +0x164
    int Load_4BDBE0();               // slot +0x16C
    int LoadUnitTypes_4BDC00();               // fill the name records from the 0x41F840 list
    static int __cdecl Cmp_4BDDB0(const void* a, const void* b);
    void Sort_4BDDE0();
    void FindCurrent_4BDE00();
    short CurrentId_4BDE70();
    TRIBE_Dialog_Object_List* Init_4BD970(PTRINT a1);   // 0x4BD970 ctor: base 0x44B980, vptr 0x6234C8
    TRIBE_Dialog_Object_List* D_4BD990(int flags);   // 0x4BD990 scalar deleting dtor
};
