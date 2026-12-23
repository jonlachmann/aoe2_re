// RGE_Action_List — vtable class 0x61CAB4 (skeleton: Source/skeleton/app/
// C_vt61CAB4_61CAB4.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x4061C0 walks a linked list at
// +0x08 and dispatches slot +0x40 on each node object.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
class RGE_Static_Object;
struct O_409BD0;
struct E_409BD0;

class RGE_Action;
struct N4061C0 {
    RGE_Action* obj_0;
    N4061C0* next_4;
};


struct TKey405B70 {
    char pad_0[6];
    short type_6;                 // +0x06
    char pad_8[0x24 - 8];
    int field_24;                 // +0x24
    char pad_28[0x34 - 0x28];
    int field_34;                 // +0x34
    int field_38;                 // +0x38
};

struct TSrc405B70 {
    PTRINT pad_0;
    int field_04;                 // +0x04
    char pad_8[PAD(0x38 - 8, 84)];
    float field_38;                 // +0x38
    float field_3C;                 // +0x3C
    float field_40;                 // +0x40
};

struct TCfg405B70 {
    char pad_0[PAD(0x144, 436)];
    short field_144;              // +0x144
    char pad_146[0x14A - 0x146];
    short field_14A;              // +0x14A
    char pad_14C[0x158 - 0x14C];
    int field_158;                // +0x158
};

class TView405B70 {
public:
    void SetAction_412BF0(int a1);
    void M_416D50(PTRINT a1, float a2, float a3, float a4);
};

class TGame405B70 {
public:
    PTRINT pad_0;
    PTRINT pad_4;
    TCfg405B70* field_08;         // +0x08
    TView405B70* Get_52BDA0();
};

class TObj405B70 {
public:
    int vt_0;
};

class T4029C0 : public TObj405B70 { public: T4029C0(TGame405B70*, TKey405B70*, float, float, float); char pad_[PAD(0x40 - 4, 100)]; };
class T401170 : public TObj405B70 { public: T401170(TGame405B70*, TSrc405B70*, PTRINT, PTRINT, int, float, int, short, short); char pad_[PAD(0x68 - 4, 152)]; };
class T4012F0 : public TObj405B70 { public: T4012F0(TGame405B70*, float, float, float, int, int, int, int, int, short, short); char pad_[PAD(0x68 - 4, 152)]; };
class T4039E0 : public TObj405B70 { public: T4039E0(TGame405B70*, TKey405B70*, float, float, float); char pad_[PAD(0x40 - 4, 100)]; };
class T403DE0 : public TObj405B70 { public: T403DE0(TGame405B70*, TKey405B70*, TSrc405B70*); char pad_[PAD(0x54 - 4, 132)]; };
class T403EF0 : public TObj405B70 { public: T403EF0(TGame405B70*, TKey405B70*, float, float, float); char pad_[PAD(0x54 - 4, 116)]; };
class T4062D0 : public TObj405B70 { public: T4062D0(TGame405B70*, TKey405B70*); char pad_[PAD(0x44 - 4, 100)]; };
class T4056B0 : public TObj405B70 { public: T4056B0(TGame405B70*, TSrc405B70*); char pad_[PAD(0x40 - 4, 96)]; };

// engine: unit action list (RGE_Action_List)
// vtable 0x61CAB4 (was C_vt61CAB4)
class RGE_Action_List {
public:
    // vtable 0x61CAB4 (the bodies are the non-virtual _ADDR methods below; +0x00 is D_4057B0)
    virtual void vslot_00(); virtual void vslot_04(); virtual void vslot_08(); virtual void vslot_0c();
    virtual unsigned char Status_10();   // +0x10 status of the current action
    char* owner_04;               // +0x04
    N4061C0* head_08;            // +0x08 list head

    void M_4061C0(O_409BD0* v);
    void Clear_406220(char* p);
    void Init_4057D0();
    void Load_4057F0(int fd);
    void Save_405880(PTRINT fd);
    void Clear_4058C0();
    void Append_405F50(void* a1);
    void PopFront_405FD0();           // unresolved callee at 0x405FD0
    int IsBusy_4060F0();
    int M_406110(RGE_Static_Object* t, float x, float y, float z);
    int Retarget_406140(RGE_Static_Object* t, float x, float y, float z);
    bool Check_4060A0();
    int HasActionType_4060B0(int a1);
    void* FindByType_406180(int a1);
    PTRINT CurrentAction_406170();             // head node obj (current action)
    PTRINT CurrentTask_4061B0();               // current action +0x30
    void M_406060(PTRINT a1);
    void* M_406020();
    void Prepend_405F00(void* a1);
    char M_405E60();
    char Update_405EB0();
    void RemapTasks_4061F0(O_409BD0* a1, E_409BD0* a2, E_409BD0* a3);
    TObj405B70* Make_405B70(TKey405B70* a1, TSrc405B70* a2, float a3, float a4, float a5);
    RGE_Action_List* D_4057B0(int flags);   // 0x4057B0 scalar deleting dtor
    char* Make_4058E0(int fd, short type);
};
