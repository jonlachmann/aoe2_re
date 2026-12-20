// C_vt62B198 — vtable class 0x62B198: the type-70 (creatable) master object
// record of the DAT unit-type chain (see the class comment below).
#pragma once

#include "Function.hpp"
#include "guest_ptr.hpp"
#include "ui/C_vt620E50.hpp"

// Shared shapes for the creatable-object-type placement checks
// (0x598B10 here, 0x597230 in C_vt62B0A8).
class C_vt622368;
struct SObjType98 {
    char pad0[4];
    unsigned char kind_4;   // +0x04 object kind (0x46 creatable, 0x50 building)
    char pad5[0x10 - 5];
    short id_10;            // +0x10
    char pad12[0x16 - 0x12];
    short class_16;         // +0x16
    char pad18[0x34 - 0x18];
    float rx_34;            // +0x34
    float ry_38;            // +0x38
    float rz_3c;            // +0x3c
    char pad40[0x53 - 0x40];
    char f53;               // +0x53
    char pad54[0xc4 - 0x54];
    float fc4;              // +0xc4
};
#include "app/C_vt61CE24.hpp"   // folded: SObj98
struct STile98 {            // 28 bytes
    char pad0[0xd];
    unsigned char count_d;  // +0x0d
    char pade[0x14 - 0xe];
    C_vt61CE24** objs_14;       // +0x14
    char pad18[4];
};
struct SMap98 {
    char pad0[8];
    int w_8;                // +0x08
    int h_c;                // +0x0c
    char pad10[0x8e8c - 0x10];
    STile98** rows_8e8c;    // +0x8e8c
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
class SObjB98 {
public:
    char pad0[8];
    SObjType98* type_8;     // +0x08
    int CanUse_537330(void* player, int idx, int z);
};

class T47A080 {
public:
    char Check_47A080(C_vt622368* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, C_vt61CE24* skip, char mode);
};

// Type 70 (creatable, type byte 0x46) master object record (vtable 0x62B198),
// size 0x1B8 (0x598AA0 clones 0x1B8 bytes). Base = type 50 (C_vt620E50: the
// ctors 0x5979C0/0x597A40/0x597AB0/0x597B30 run the type-50 ctors first);
// derived = type 80 (C_vt62B0A8). Formerly also the view S7CE0
// (copy 0x597BB0 / load 0x597CE0, bodies in sim/S7CE0.cpp).
// engine: TRIBE_Master_Combat_Object (type 70)
class C_vt62B198 : public C_vt620E50 {
public:
    struct Ent6 { short type; short val; char on; char pad; };
    Ent6 ent_16c[3];        // +0x16c three 6-byte cost entries (type, amount, on)
    short f17e;             // +0x17e
    short f180;             // +0x180
    char f182;              // +0x182
    char pad183;
    short f184;             // +0x184
    char pad186[2];
    float f188;             // +0x188 ('%f' in the 0x597FC0 text read)
    float f18c;             // +0x18c ('%f' in the 0x597FC0 text read)
    char f190;              // +0x190
    char pad191[3];
    float f194;             // +0x194
    char f198;              // +0x198
    char pad199[3];
    float f19c;             // +0x19c (0x597CE0 default 2.0)
    float f1a0;             // +0x1a0 (default 0.5)
    float f1a4;             // +0x1a4 (default 1.0)
    int f1a8;               // +0x1a8
    int f1ac;               // +0x1ac
    char f1b0;              // +0x1b0
    char f1b1;              // +0x1b1
    char pad1b2[2];
    GPTR(char) f1b4;        // +0x1b4 (record with its id short at +0x72)

    int Copy_597BB0(C_vt62B198* src);
    int Load_597CE0(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3);
    int Read_597FC0(void* f, int a2, int a3, int a4);
    int Load_5981A0(int fd, void** tbl, int a3, int a4);
    void Init_598350();
    void Copy_5983B0(C_vt62B198* src);
    void Set_5984D0(float v, int id);
    void Save_5988C0(int fd);
    C_vt62B198* Clone_598AA0();
    void* Make_598A20(int a1, int a2, int a3, int a4);
    void Add_5985E0(float v, int id);
    void Mul_598700(float v, int id);
    void Write_598850(int a1);
    char Check_598B10(C_vt622368* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, C_vt61CE24* skip, char mode);
    C_vt62B198* D_597A20(int flags);   // 0x597A20 scalar deleting dtor
};
