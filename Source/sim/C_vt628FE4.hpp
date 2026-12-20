// C_vt628FE4 — unit action, vtable 0x628FE4 (dtor 0x549330), code 0x95.
// +0x30 = target id, +0x20..+0x28 = target position.
#pragma once

#include "Function.hpp"

#define T628FE4_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();

class T628FE4Obj;
class T628FE4Tile {
public:
    char pad_00[0x0d];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0x0e];
    T628FE4Obj** objs_14;         // +0x14
    char pad_18[4];
};
class T628FE4Map {
public:
    char pad_00[0x08];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T628FE4Tile** rows_8e8c;      // +0x8E8C
};
class T628FE4Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T628FE4Vis { public: char Get_5DDB50(int x, int y); };
class T628FE4List {
public:
    T628FE4Obj* Find_49A6F0(int a1, int id, float x, float y, int a5, int a6, int a7);
};
class T628FE4Player {
public:
    T628FE4_P4(p0) T628FE4_P4(p1) T628FE4_P4(p2) T628FE4_P4(p3) T628FE4_P4(p4)
    virtual void p5_0(); virtual void p5_1();
    virtual void Notify_58(int id, int res, int amount);   // +0x58
    virtual void p5_3();
    T628FE4_P4(p6)
    virtual void p7_0(); virtual void p7_1();
    virtual void AddAttr_78(short res, float amount, int flag);  // +0x78
    char pad_04[0x78 - 0x04];
    T628FE4List* objects_78;      // +0x78
    char pad_7c[0x88 - 0x7c];
    T628FE4Vis* vis_88;           // +0x88
    C_vt62D238* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int f9c;                      // +0x9C
    char pad_a0[0xa8 - 0xa0];
    float* attrs_a8;              // +0xA8 attribute amounts
    int IsHuman_48F970();
};
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class T51FF10;
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T628FE4Sub {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual unsigned char State_10();  // +0x10
    void Clear_4058C0();
    void Prepend_405F00(void* a);
};
// The 0x44-byte move actions queued on +0x34 (0x4073F0 to a point,
// 0x407460 to an object).
class T628FE4Move {
public:
    T628FE4Move(T628FE4Obj* unit, float x, float y, float z, float range, int a6);  // 0x4073F0
    T628FE4Move(T628FE4Obj* unit, T628FE4Obj* target, float range, int a4);        // 0x407460
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T628FE4Obj {
public:
    T628FE4_P4(a0) T628FE4_P4(a1) T628FE4_P4(a2) T628FE4_P4(a3)
    virtual void ax0(); virtual void ax1(); virtual void ax2();
    virtual void SetOwner_4C(T628FE4Player* p);      // +0x4C
    T628FE4_P4(b0) T628FE4_P4(b1)
    virtual void b2_0();
    virtual void V_74();                              // +0x74
    virtual void b2_2(); virtual void b2_3();
    virtual void b3_0(); virtual void b3_1();
    virtual void Set_88(int a, float b);                // +0x88
    virtual void AddAttr_8C(float amount, int a, int b); // +0x8C
    T628FE4_P4(b4)
    virtual void bx0(); virtual void bx1();
    virtual void Notify_A8(T628FE4Obj* o, float x, float y, float z); // +0xA8
    int id_04;
    C_vt620C7C* master_08;     // +0x08
    T628FE4Player* owner_0c;      // +0x0C
    char pad_10[0x20 - 0x10];
    T628FE4Obj* holder_20;        // +0x20
    char pad_24[0x38 - 0x24];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short res_4c;                 // +0x4C
    char pad_4e[0x170 - 0x4e];
    short carry_170[5];           // +0x170 (indexed by 0x536FF0)
    short Group_536FF0(int res);  // 0x536FF0 (C_vt627428)
    int DropId() {
        int id = -1;
        switch (res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
};
#include "app/C_vt61D2C0.hpp"   // folded: C_vt628FE4_Base
class C_vt628FE4 : public C_vt61D2C0 {
public:
    char Update_549B20();         // slot +0x28
    void Scan_54A7B0();           // claim nearby 0x252 objects
    void Take_54A8F0(T628FE4Obj* o);
    void Activate_549480(char ok);
    void SetState_5495B0(unsigned char s);   // slot +0x5C
    int MoveTo_54A470(T628FE4Obj* o, float x, float y, float z);
    int Work_54A5A0(T628FE4Obj* o, float x, float y, float z);
    void Stop_54A720(int force);
    C_vt628FE4* D_549330(int flags);   // 0x549330 scalar deleting dtor
};
