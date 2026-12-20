// C_vt61CAB4 — vtable class 0x61CAB4 (skeleton: Source/skeleton/app/
// C_vt61CAB4_61CAB4.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x4061C0 walks a linked list at
// +0x08 and dispatches slot +0x40 on each node object.
#pragma once

#include "Function.hpp"

struct N4061C0 {
    char* obj_0;
    N4061C0* next_4;
};

class T4061C0 {
public:
    virtual void Vt_0(int v);
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual short Vt_6();         // slot +0x18
    virtual void Vt_7(int v);     // slot +0x1C
    virtual char Vt_8();          // slot +0x20
    virtual void Vt_9();          // slot +0x24
    virtual char Vt_10();         // slot +0x28
    virtual int Vt_11();          // slot +0x2C
    virtual int Vt_12(int a1, int a2, int a3, int a4);  // slot +0x30
    virtual int Vt_13(int a1, int a2, int a3, int a4);  // slot +0x34
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vat_40(int v);
    virtual void Vat_44(int a1, int a2, int a3);  // slot +0x44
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
    int pad_0;
    int field_04;                 // +0x04
    char pad_8[0x38 - 8];
    int field_38;                 // +0x38
    int field_3C;                 // +0x3C
    int field_40;                 // +0x40
};

struct TCfg405B70 {
    char pad_0[0x144];
    short field_144;              // +0x144
    char pad_146[0x14A - 0x146];
    short field_14A;              // +0x14A
    char pad_14C[0x158 - 0x14C];
    int field_158;                // +0x158
};

class TView405B70 {
public:
    void SetAction_412BF0(int a1);
    void M_416D50(int a1, int a2, int a3, int a4);
};

class TGame405B70 {
public:
    int pad_0;
    int pad_4;
    TCfg405B70* field_08;         // +0x08
    TView405B70* Get_52BDA0();
};

class TObj405B70 {
public:
    int vt_0;
};

class T4029C0 : public TObj405B70 { public: T4029C0(TGame405B70*, TKey405B70*, int, int, int); char pad_[0x40 - 4]; };
class T401170 : public TObj405B70 { public: T401170(TGame405B70*, TSrc405B70*, int, int, int, float, int, short, short); char pad_[0x68 - 4]; };
class T4012F0 : public TObj405B70 { public: T4012F0(TGame405B70*, int, int, int, int, int, int, int, int, short, short); char pad_[0x68 - 4]; };
class T4039E0 : public TObj405B70 { public: T4039E0(TGame405B70*, TKey405B70*, int, int, int); char pad_[0x40 - 4]; };
class T403DE0 : public TObj405B70 { public: T403DE0(TGame405B70*, TKey405B70*, TSrc405B70*); char pad_[0x54 - 4]; };
class T403EF0 : public TObj405B70 { public: T403EF0(TGame405B70*, TKey405B70*, int, int, int); char pad_[0x54 - 4]; };
class T4062D0 : public TObj405B70 { public: T4062D0(TGame405B70*, TKey405B70*); char pad_[0x44 - 4]; };
class T4056B0 : public TObj405B70 { public: T4056B0(TGame405B70*, TSrc405B70*); char pad_[0x40 - 4]; };

// engine: unit action list (RGE_Action_List)
class C_vt61CAB4 {
public:
    // vtable 0x61CAB4 (the bodies are the non-virtual _ADDR methods below; +0x00 is D_4057B0)
    virtual void vslot_00(); virtual void vslot_04(); virtual void vslot_08(); virtual void vslot_0c();
    virtual unsigned char Status_10();   // +0x10 status of the current action
    char* owner_04;               // +0x04
    N4061C0* head_08;            // +0x08 list head

    void M_4061C0(int v);
    void Clear_406220(char* p);
    void Init_4057D0();
    void Load_4057F0(int fd);
    void Save_405880(int fd);
    void Clear_4058C0();
    void Append_405F50(void* a1);
    void PopFront_405FD0();           // unresolved callee at 0x405FD0
    int IsBusy_4060F0();
    int M_406110(int a1, int a2, int a3, int a4);
    int Retarget_406140(int a1, int a2, int a3, int a4);
    bool Check_4060A0();
    int HasActionType_4060B0(int a1);
    void* FindByType_406180(int a1);
    int CurrentAction_406170();             // head node obj (current action)
    int CurrentTask_4061B0();               // current action +0x30
    void M_406060(int a1);
    void* M_406020();
    void Prepend_405F00(void* a1);
    char M_405E60();
    char Update_405EB0();
    void RemapTasks_4061F0(int a1, int a2, int a3);
    TObj405B70* Make_405B70(TKey405B70* a1, TSrc405B70* a2, int a3, int a4, int a5);
    C_vt61CAB4* D_4057B0(int flags);   // 0x4057B0 scalar deleting dtor
    char* Make_4058E0(int fd, short type);
};
