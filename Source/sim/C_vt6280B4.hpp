// C_vt6280B4 — vtable class 0x6280B4 (skeleton: Source/skeleton/app/
// C_vt6280B4_6280B4.h holds all 24 slots). A unit-task/action object: +0x0C
// state byte, +0x34 the owning action list (0x4058C0 clear, 0x405F00 push).
#pragma once

#include "Function.hpp"

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
struct T6280B4Res {               // player +0xA8 attribute floats
    char pad_00[0x184];
    float f184;                   // +0x184
};
struct T6280B4Tile {              // 28-byte map tile
    char pad_00[0xd];
    unsigned char count_d;        // +0x0D objects on the tile
    char pad_0e[0x14 - 0xe];
    struct T6280B4Unit** objs_14; // +0x14
    char pad_18[0x1c - 0x18];
};
struct T6280B4Map {               // world +0x34
    char pad_00[8];
    int width_8;                  // +0x08
    int height_c;                 // +0x0C
    char pad_10[0x8e8c - 0x10];
    T6280B4Tile** rows_8e8c;      // +0x8E8C
};
struct T6280B4World {             // player +0x8C
    char pad_00[0x34];
    T6280B4Map* map_34;           // +0x34
    char pad_38[0x48 - 0x38];
    short players_48;             // +0x48 player count
    char pad_4a[2];
    int* field_4c;                // +0x4C player table
    char pad_50[0xa8 - 0x50];
    float tick_a8;                // +0xA8 elapsed time
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct T6280B4Unit {              // +0x08
    char pad_00[8];
    C_vt621200* proto_08;       // +0x08
    C_vt622368* player_0c;     // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
    float Dist_52B460(T6280B4Unit* o);
};
struct T6280B4Target {            // +0x10
    char pad_00[8];
    C_vt621200* proto_08; // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T6280B4ActionList {         // +0x34
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual unsigned char Status_10();   // +0x10
    bool Check_4060A0();
    void Clear_4058C0();
    void Prepend_405F00(void* a1);
};
// Virtual view of the +0x08 unit (slots used by 0x53CF70).
class T6280B4UnitV {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual unsigned char Update_53CF70();        // +0x28
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void Set_4C(int a1);          // +0x4C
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
    virtual void Stop_B0();               // +0xB0
};
// 0x44-byte actions built by 0x53CD90 (ctors 0x407460 / 0x4073F0).
class T53CD90Action5 {
public:
    char pad_00[0x44];
    T53CD90Action5(T6280B4Unit* unit, T6280B4Target* target, float range, int a4);
};
class T53CD90Action4 {
public:
    char pad_00[0x44];
    T53CD90Action4(T6280B4Unit* unit, float x, float y, float z, int a5, int a6);
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt6280B4_Base
class C_vt6280B4 : public C_vt61D2C0 {
public:
    void Activate_53CD50(unsigned char on); // +0x1C   // slot body (the slot is the base's)
    unsigned char Update_53CF70();        // +0x28   // slot body (the slot is the base's)
    int Stop_53D750();                   // +0x2C   // slot body (the slot is the base's)
    int MoveTo_53D790(T6280B4Target* t, float x, float y, float z); // +0x30   // slot body (the slot is the base's)
    int Work_53D7F0(T6280B4Target* t, float x, float y, float z); // +0x34   // slot body (the slot is the base's)
    void SetState_53CD90(unsigned char s); // +0x5C   // slot body (the slot is the base's)

    int PickEnemy_53D0E0();               // find the next target (948 bytes)
    void M_53D4A0(int a1);

    // +0x00 vtable
    C_vt6280B4* Init_53CC60(int a1, int a2);
    C_vt6280B4* Init_53CD00(int a1, S589AF0* a2, float x, float y, float z);
};
