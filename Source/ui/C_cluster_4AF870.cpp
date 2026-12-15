// C_cluster_4AF870 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x4AF870 — iterate the +0x208 item-pointer array up to the +0x20C short
// count, clear each item's +0x204 flag and drive its vtable slot 0xF4 with
// zero, then set the owner's own flag and drive its slot 0xF4 with one.
class T4AF870Item {
public:
    virtual void Vat_00();
    virtual void Vat_01();
    virtual void Vat_02();
    virtual void Vat_03();
    virtual void Vat_04();
    virtual void Vat_05();
    virtual void Vat_06();
    virtual void Vat_07();
    virtual void Vat_08();
    virtual void Vat_09();
    virtual void Vat_10();
    virtual void Vat_11();
    virtual void Vat_12();
    virtual void Vat_13();
    virtual void Vat_14();
    virtual void Vat_15();
    virtual void Vat_16();
    virtual void Vat_17();
    virtual void Vat_18();
    virtual void Vat_19();
    virtual void Vat_20();
    virtual void Vat_21();
    virtual void Vat_22();
    virtual void Vat_23();
    virtual void Vat_24();
    virtual void Vat_25();
    virtual void Vat_26();
    virtual void Vat_27();
    virtual void Vat_28();
    virtual void Vat_29();
    virtual void Vat_30();
    virtual void Vat_31();
    virtual void Vat_32();
    virtual void Vat_33();
    virtual void Vat_34();
    virtual void Vat_35();
    virtual void Vat_36();
    virtual void Vat_37();
    virtual void Vat_38();
    virtual void Vat_39();
    virtual void Vat_40();
    virtual void Vat_41();
    virtual void Vat_42();
    virtual void Vat_43();
    virtual void Vat_44();
    virtual void Vat_45();
    virtual void Vat_46();
    virtual void Vat_47();
    virtual void Vat_48();
    virtual void Vat_49();
    virtual void Vat_50();
    virtual void Vat_51();
    virtual void Vat_52();
    virtual void Vat_53();
    virtual void Vat_54();
    virtual void Vat_55();
    virtual void Vat_56();
    virtual void Vat_57();
    virtual void Vat_58();
    virtual void Vat_59();
    virtual void Vat_60();
    virtual int Dispatch_f4(int a1);

    char pad_04[0x204 - 0x04];    // +0x04..+0x204
    int field_204;                // +0x204 clear flag
};
#include "ui/C_cluster_4AF870.hpp"

MATCH_FUNC(0x4AF870)
int C_cluster_4AF870::SelectRadio_4AF870()
{
    for (int i = 0; i < radioCount_20c; i++)
    {
        radioGroup_208[i]->field_204 = 0;
        radioGroup_208[i]->Dispatch_f4(0);
    }
    isDown_204 = 1;
    return SetState_F4(1);
}
