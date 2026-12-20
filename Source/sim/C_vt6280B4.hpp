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
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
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
