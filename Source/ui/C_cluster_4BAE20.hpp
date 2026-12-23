// C_cluster_4BAE20 — cluster anchored at 0x4BAE20 (ui region).
// This TU carries the single byte-verified slot forwarder (method 0x4BD000).
// Slot +0x118 sits after 70 placeholder entries, so placeholders precede it.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_4BAE20 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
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
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67();
    virtual void Vt_68();
    virtual void Vt_69();
    virtual void InsertLine_118(int a, PTRINT b, int zero, int c, PTRINT d);

    char pad_04[0xfc - 4];
    short lineCount_fc;               // +0xFC

    void InsertLineText_4BD000(int a, PTRINT b, int c, PTRINT d);
    void AddLine_4BCF90(PTRINT a1, int a2, PTRINT a3);
    void Other_4A2140(PTRINT a1, char* a2, int a3);
    int AppendLineId_4BCFE0(int a1, int a2);
    int InsertLineId_4BD260(int a1, int a2, int a3, int a4);
};
