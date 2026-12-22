// C_cluster_4ED280 — ui cluster anchored at 0x4ED280. The free entry is a
// thiscall gate over an object with a +0x978 word and a +0x97C pointer, plus
// the 0x664524 global. Virtual slots +0x10C (67) and +0x120 (72) are used on
// the object itself; the +0x97C object's +0xF4 slot (61) is used last.
#pragma once

#include "Function.hpp"

// The +0x97C object.
class T4ED280Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void SetActive_14();
    virtual void Vt_06();
    virtual void Vt_07();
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
    virtual void SetState_F4(int a1);  // +0xF4
};

// Button controls at +0x8A4.. (slot +0x14, 0x4BBA80 colour setter).
class T4ED280Ctl {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void SetActive_14(int a1);   // +0x14
    void SetTextColors_4BBA80(int color, int a2);
};

class T4ED280Self {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void SetActive_14();
    virtual void Vt_06();
    virtual void Vt_07();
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
    virtual void SetState_F4();
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual int Vt_67(int a1, int* a2, int a3, int a4, int a5, int a6, int a7, int a8);  // +0x10C
    virtual int Vt_68(__int16** a1, __int16** a2, int a3, int a4, int a5, int a6, int a7, int a8);  // +0x110
    virtual void Vt_69();
    virtual void Vt_70();
    virtual void Vt_71();
    virtual int Vt_72(__int16** a1, __int16** a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);  // +0x120
    char pad_04[0x8a4 - 4];
    T4ED280Ctl* buttons_8a4[11];    // +0x8A4 screen buttons
    char pad_8d0[0x938 - 0x8d0];
    int* resTitle_938;               // +0x938 resolution panel title
    int* resLabels_93c[3];            // +0x93C resolution row labels
    int* title_948;               // +0x948 panel title control
    int* row_labels_94c[3];            // +0x94C row label controls
    int* resRadios_958[3];            // +0x958
    int* row_buttons_964[3];            // +0x964 row button controls (S4AF400)
    char pad_970[0x978 - 0x970];
    int field_978[1];             // +0x978 address passed as an argument
    int* field_97c;               // +0x97C object pointer
    char pad_980[0x988 - 0x980];
    T4ED280Ctl* field_988;        // +0x988 (0x4ED310 enable group)
    int field_98c;                // +0x98C
    T4ED280Ctl* field_990;        // +0x990
    T4ED280Ctl* field_994;        // +0x994
    T4ED280Ctl* field_998;        // +0x998
    T4ED280Ctl* field_99c;        // +0x99C

    void BuildOptions_4ED280();
    void BuildPanel948_4ED180();
    void BuildResolutionPanel_4ED000();
    void ActivateGroup_4ED310(int a1);
    void ActivateButtons_4ED630(int a1);
    void EnableRowButton_4F22F0(int* ctl, int a2);
};
#include "game/C_cluster_422A40.hpp"

// Result of 0x422A70, with the 0x58A800 entry.
class T4ED280Bulk {
public:
    int M_58A800();
    int Get_580B20(int unused);   // 0x580B20 (sim/C_vt62B5A0.cpp)
};
