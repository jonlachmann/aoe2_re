// C_vt628B7C — 24-slot unit action (vtable 0x628B7C, dtor 0x546830): makes
// one object of type +0x40 (train/research). +0x44 accumulates progress
// against the type's build time, +0x2C counts down in state 10.
#pragma once

#include "Function.hpp"

#define T628B7C_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

class T628B7CType { public: char pad_00[0x17e]; short time_17e; short w180; };
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T628B7CPlayer {
public:
    T628B7C_PAD4(a) T628B7C_PAD4(b) T628B7C_PAD4(c) T628B7C_PAD4(d)
    T628B7C_PAD4(e) T628B7C_PAD4(f) T628B7C_PAD4(g)
    virtual void h0(); virtual void h1();
    virtual void AddAttr_78(short i, float v);   // +0x78
    T628B7C_PAD4(i0) T628B7C_PAD4(i1) T628B7C_PAD4(i2) T628B7C_PAD4(i3)
    T628B7C_PAD4(j0) T628B7C_PAD4(j1) T628B7C_PAD4(j2) T628B7C_PAD4(j3)
    T628B7C_PAD4(k0) T628B7C_PAD4(k1) T628B7C_PAD4(k2) T628B7C_PAD4(k3)
    T628B7C_PAD4(l0) T628B7C_PAD4(l1) T628B7C_PAD4(l2)
    virtual void Refund_16C(int a1, int id, int unit, int a4);   // +0x16C
    char pad_04[0x74 - 4];
    T628B7CType** types_74;       // +0x74
    char pad_78[0x8c - 0x78];
    C_vt62D238* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C player id
    int IsHuman_48F970();
    void Count_4AEA70(int id, int delta);
    char CanMake_59F980(short id, float n, int a3);
    float Attr_5A5AD0(int id, int a2);
    void Release_59FA00(short id);
};
#include "app/C_vt61CE24.hpp"   // folded: U403FC0, T628B7CUnit, T54B2B0Obj, T53FE60Obj

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628B7C_Base
class C_vt628B7C : public C_vt61D2C0 {
public:

    short type_40;                // +0x40
    char pad_42[2];
    float progress_44;            // +0x44
    int f48;                      // +0x48

    void Save_5469F0(int file);                  // slot +0x14
    void Done_546A30(unsigned char ok);
    void SetState_546B40(unsigned char s);
    char Update_546BA0();
    char Finish_546CC0();
    int Cancel_547080();
    char Make_546FF0(int* out);
    void Progress_547130(short* type, short* pct, int a3, int a4);
    C_vt628B7C* D_546830(int flags);   // 0x546830 scalar deleting dtor
};
