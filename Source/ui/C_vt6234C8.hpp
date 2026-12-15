// C_vt6234C8 — vtable class 0x6234C8 (skeleton: Source/skeleton/ui/
// C_vt6234C8_6234C8.h). This TU carries the 14-byte short getter 0x4BDE70.
// 0x4BD9B0 copies the +0x824 name records and builds the dialog (0x44BAB0).
#pragma once

#include "Function.hpp"

class C_vt6234C8 {
public:
    virtual void slot_00(int flags);   // +0x00 scalar deleting dtor (0x4BD990)
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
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
    virtual void slot_72();
    virtual void slot_73();
    virtual void slot_74();
    virtual void slot_75();
    virtual void slot_76();
    virtual void slot_77();
    virtual void slot_78();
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
    virtual int slot_89();          // +0x164 selected entry id
    virtual void slot_90();
    virtual int slot_91();          // +0x16C
    virtual short slot_92();        // +0x170 current entry id (0x4BDE70)
    char pad_04[0xdc - 0x04];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x814 - 0xe0];
    short field_814;              // +0x814 selected row (-1 = none)
    char pad_816[0x81c - 0x816];
    int field_81C;                // +0x81C
    short field_820;              // +0x820 entry count
    short field_822;              // +0x822
    char* field_824;              // +0x824 0x66-byte name records
    char** field_828;             // +0x828 copied names

    C_vt6234C8(char* title);      // 0x4BD970 ctor (0x82C bytes)
    int M_4BD9B0(int a1, int a2, int a3, int a4, int a5);
    void M_4BDB20();              // 0x4BDB20 dtor body
    short Sel_4BDBB0();           // slot +0x164
    int M_4BDBE0();               // slot +0x16C
    int M_4BDC00();               // fill the name records from the 0x41F840 list
    static int __cdecl Cmp_4BDDB0(const void* a, const void* b);
    void M_4BDDE0();
    void M_4BDE00();
    short M_4BDE70();
    C_vt6234C8* Init_4BD970(int a1);   // 0x4BD970 ctor: base 0x44B980, vptr 0x6234C8
    C_vt6234C8* D_4BD990(int flags);   // 0x4BD990 scalar deleting dtor
};
