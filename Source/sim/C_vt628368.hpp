// C_vt628368 — 24-slot unit action (vtable 0x628368, code 0x68; init wrapper
// 0x53F520 and dtor 0x53F450 live in sim/free_sim.cpp): +0x08 unit, +0x0C
// state, +0x10 target, +0x20.. goal, +0x44 range, +0x4C target-engaged flag,
// +0x54/+0x58 last seen target position, +0x5C target id.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"   // TActList

#define T628368_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

class T628368Master { public: char pad_00[0x2c]; float range_2c; };
class T628368Vis { public: char M_416E20(int a1, int x, int y); };
class C_vt627094;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T628368Owner {
public:
    char pad_00[0x88];
    int f88;                      // +0x88
    C_vt62D238* world_8c;       // +0x8C
};
#include "sim/C_vt627094.hpp"   // folded: T628368Obj

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628368_Base
class C_vt628368 : public C_vt61D2C0 {
public:

    char byte_40;                 // +0x40
    char pad_41[0x3];
    float range_44;               // +0x44
    float field_48;               // +0x48
    unsigned char engaged_4c;     // +0x4C
    char byte_4d;                 // +0x4d
    char pad_4e[0x2];
    int field_50;                 // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C

    void Save_53F5E0(int file);                  // slot +0x14
    void SetState_53FB30(unsigned char s);       // slot +0x5C
    int Target_540510(C_vt627094* o, float x, float y, float z);
    int Update_540580();
    int Engage_540700();
    void Release_540730();
    C_vt628368* D_53F450(int flags);   // 0x53F450 scalar deleting dtor
    C_vt628368* Init_53F520(int a1, int a2, int a3, int a4, int a5);
};
