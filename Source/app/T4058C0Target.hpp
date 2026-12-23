// T4058C0Target - the unit's action list (0x61CAB4 object) as the unit
// (app/C_vt61CE24) calls it: slots +0x08..+0x18 and the 0x4057F0..0x4061B0
// methods. Clear_405860 is matched in app/C_vt61CAB4.cpp on this class.
#pragma once
#include "ptrint.h"

class RGE_Action_Object;
// Forward target used by the 0x407E30/407FB0/408010/408030 wrappers.
class T61CE24Action;
class T4058C0Target {
public:
    virtual void Vt_00();
    virtual void Vt_04();
    virtual T61CE24Action* Add_08(void* task, void* target, float x, float y, float z);  // slot +0x08 (0x408370)
    virtual void Vt_0C();         // slot +0x0C (0x4088C0)
    virtual unsigned char State_10();  // slot +0x10 (0x4088C0)
    virtual void Vt_14();
    virtual void Update_18(PTRINT a1);    // slot +0x18 (0x408990)
    T4058C0Target(RGE_Action_Object* owner);  // 0x405790 (0x407F50)
    char pad_04[4];
    void* head_08;               // +0x08 (0x4088C0)

    void Clear_4058C0();          // unresolved callee at 0x4058C0
    void PopFront_405FD0();           // unresolved callee at 0x405FD0
    void Clear_405860();          // unresolved callee at 0x405860
    void Method_405880(void* a1); // unresolved callee at 0x405880
    int IsBusy_4060F0();             // 0x4060F0 (0x4088A0)
    int Find_4060B0(int a1);      // 0x4060B0 (0x4087D0)
    void Load_4057F0(int fd);     // 0x4057F0 (0x407ED0)
    int Find_406110(void* target, float x, float y, float z);  // 0x406110 (0x408200)
    int Can_406140(void* target, float x, float y, float z);   // 0x406140 (0x408370)
    T61CE24Action* Cur_406170();  // 0x406170 current action
    void* CurrentTask_4061B0();           // 0x4061B0 (0x408370)
    unsigned char State_4060A0(); // 0x4060A0 action count
};
