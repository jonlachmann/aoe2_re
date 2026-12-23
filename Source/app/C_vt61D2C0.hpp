// RGE_Action — the RGE unit-action base class, vtable 0x61D2C0 (ctor bodies 0x4095A0 load /
// 0x409600 new, dtor 0x409630, slot bodies 0x409560..0x409E40). Every action class derives from
// it: the 0x40-byte layout below is what infer.py finds for the base and for the 33 action
// classes whose ctors call 0x4095A0/0x409600 (data/types/inferred.json); RGE_Action_Attack (move-to,
// 0x68 bytes) and RGE_Action_Guard (0x40) derive from it here. The virtual slots are named after the
// bodies the source has (several after the move-to override that defines them).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Action_Object;
class RGE_Static_Object;   // sim/C_vt627094.hpp: the static object (any object can be a target)
class RGE_Task;   // sim/S589AF0.hpp: RGE task, an entry of the actor master's +0xF8 task list
class RGE_Sprite;   // engine-late/C_vt62D238.cpp: a world sprite (graphic) record
class RGE_Action_List;
class RGE_Master_Combat_Object;
struct O_409BD0;   // TU-local views in app/C_vt61C524.cpp (0x409BD0 owner / task)
struct E_409BD0;

// vtable 0x61D2C0 (was C_vt61D2C0)
class RGE_Action {
public:
    virtual RGE_Action* Delete_00(int flags);  // slot +0x00 scalar deleting dtor (0x4095E0)
    virtual int Init_4097C0(RGE_Action_Object* a1);  // slot +0x04
    virtual int Load_409660(int fd, PTRINT a2);   // slot +0x08 (0x409660)
    virtual RGE_Action_List* MakeActionList_409810(PTRINT a1);  // slot +0x0C
    virtual void Vt_4();
    virtual void Vt_5();
    virtual short Type_18();   // slot +0x18 (0x409A00: the +0x04 action type)
    virtual void M_401500(char a1);  // slot +0x1C
    virtual char Vt_8();       // slot +0x20 (0x409A40)
    virtual void Vt_9();
    virtual char Update_401930();   // slot +0x28 (0x401930)
    virtual int IsBusy_2C();   // slot +0x2C (0x409A10: return 0)
    virtual int MoveTo_30(RGE_Static_Object* t, float x, float y, float z);   // slot +0x30 (base 0x5C6880: return 0, ret 0x10)
    virtual int Work_34(RGE_Static_Object* t, float x, float y, float z);     // slot +0x34 (base 0x5C6880)
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void M_409BD0(O_409BD0* o);  // slot +0x40 (0x409BD0)
    virtual void V_44(O_409BD0* o, E_409BD0* from, E_409BD0* to);  // slot +0x44
    virtual void Vt_18();
    virtual RGE_Static_Object* Target_409E20();  // slot +0x4C (the +0x10 target by id: any object)
    virtual void Vt_20();
    virtual void SetTarget_402960(RGE_Static_Object* a1);  // slot +0x54 (base body 0x409AD0: reads +0x04 and calls slots +0xCC/+0xD0 on it)
    virtual void SetTarget2_409B50(RGE_Static_Object* t);  // slot +0x58 (reads +0x04, calls slots +0xCC/+0xD0: static-object level)
    virtual void SetState_4015F0(unsigned char st);   // slot +0x5C (base body 0x54ADD0 stores the byte at +0x0C; 0x4015F0 masks it with 0xFF)

    short actionType_04;      // +0x04 (0x4060B0 compares slot +0x18's result with movsx)
    char pad_06[2];               // +0x06
    RGE_Action_Object* actor_08;            // +0x08 actor unit
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    RGE_Static_Object* target_10;         // +0x10 (saved as its +0x04 id, relinked through 0x529B40)
    RGE_Static_Object* target2_14;        // +0x14 second (work) target: any object, like +0x10 (0x409B50; relinked through 0x529B40)
    int targetId_18;                 // +0x18
    int target2Id_1C;             // +0x1C
    float targetX_20;               // +0x20
    float targetY_24;               // +0x24
    float targetZ_28;               // +0x28
    float timer_2C;               // +0x2C (x87: 0x403250 fld/fst, 0x401930 fadd/fstp; 1.0f store in 0x402F50)
    RGE_Task* task_30;      // +0x30 (actor master +0xF8 list entry; saved as its +0x02 id)
    RGE_Action_List* subActions_34;         // +0x34
    RGE_Sprite* sprite_38;       // +0x38 (world +0x44 sprite table entry via 0x529B60; saved as its +0x72 id)
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    char pad_3e[2];

    int M_409560();
    void Save_4098D0(PTRINT fd);     // 0x4098D0 base save (slot +0x14)
    void SetTarget_409AD0(RGE_Static_Object* a1);     // 0x409AD0 (unresolved callee; the base's slot +0x54 body)
    void Relink_409880();         // slot +0x10
    bool Check_409A40();          // slots +0x20/+0x24
    bool Check_409A80();          // slot +0x24 of 0x61C9D4 / 0x61D2C4
    RGE_Static_Object* Target2_409E40();          // slot +0x50
    short GetActionType_409A00();
    bool M_409A20(int unused);
    bool M_409A30(int a, int b);
    void Dtor_409630();
    float TargetX_409DE0();
    float TargetY_409DF0();
    float TargetZ_409E00();
    void StateName_409CC0(char* buf);
    RGE_Action* Init_4095A0(int a1, PTRINT a2, int a3);   // 0x4095A0 base-action load ctor body (vptr 0x61D2C0)
    RGE_Action* Init_409600(PTRINT a1, int a2);           // 0x409600 base-action ctor body (vptr 0x61D2C0)
    RGE_Action* D_4095E0(int flags);   // 0x4095E0 scalar deleting dtor (slot 0)
};
