// C_vt6288B8 — 24-slot unit action (vtable 0x6288B8) on the RGE action base
// (0x409xxx slots; +0x08 unit, +0x0C state, +0x10 target, +0x20..+0x28 goal,
// +0x34 sub-action list, slot +0x5C set state).
#pragma once

#include "Function.hpp"

class T6288B8Master {             // unit +0x08
public:
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x34 - 0x12];
    float size_34;                // +0x34 half-width (0x543560)
    float size_38;                // +0x38 half-depth
    char pad_3c[0x108 - 0x3c];
    short work_id_108;            // +0x108
    short work_id_10a;            // +0x10A
    char pad_10c[0x134 - 0x10c];
    float f134;                   // +0x134 range (passed as bits to 0x543560)
    char pad_138[0x144 - 0x138];
    short w144;                   // +0x144
    char pad_146[0x14a - 0x146];
    short w14a;                   // +0x14A
    char pad_14c[0x158 - 0x14c];
    int f158;                     // +0x158
};
class C_vt61CE24;
class T6288B8Arr { public: C_vt61CE24* Find_49A6F0(int type1, int type2, float x, float y, int a5, int a6, C_vt61CE24* ref); };
struct T6288B8Gfx { char pad_00[0x35b4]; int f35b4; char pad_35b8[4]; int f35bc; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T6288B8Player {             // unit +0x0C
public:
    char pad_00[0x78];
    T6288B8Arr* arr_78;           // +0x78
    char pad_7c[0x8c - 0x7c];
    C_vt62D238* world_8c;       // +0x8C
    int M_48F970();
};
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
class T6288B8List { public: void Clear_4058C0(); void Prepend_405F00(void* a); };
#define T6288B8_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#include "app/C_vt61CE24.hpp"   // folded: T6288B8Unit
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
// Sub-actions 0x543560 queues on +0x34 (0x407460 move to an object,
// 0x4073F0 move to a point: 0x44 bytes; 0x401170: 0x68 bytes).
class T6288B8MoveObj {
public:
    T6288B8MoveObj(C_vt61CE24* unit, C_vt627094* target, float range, int a4);   // 0x407460 move to an object (any object)
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class T6288B8MovePt {
public:
    T6288B8MovePt(C_vt61CE24* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x44 - 0x3e];
};
class T6288B8Attack {
public:
    T6288B8Attack(C_vt61CE24* unit, C_vt61CE24* target, int a3, int a4, int a5, float a6, float a7, short a8, short a9);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char f3d;            // +0x3D
    char pad_3e[0x68 - 0x3e];
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt6288B8_Base
class C_vt6288B8 : public C_vt61D2C0 {
public:

    int f40;                      // +0x40 target class (10: none)
    int f44;                      // +0x44 group gathered (0x544AE0)
    int f48;                      // +0x48 drop-site id
    short w4c;                    // +0x4C
    char pad_4e[2];
    float f50;                    // +0x50
    float f54;                    // +0x54

    C_vt6288B8* Init_5433C0(int a1, S589AF0* a2, float x, float y, float z);
    void Save_543420(int file);                  // slot +0x14
    int Stop_544990();                              // slot +0x2C
    int Work_5449D0(class U5449D0Obj* o, float x, float y, float z);   // slot +0x30
    void Hook_409AD0(C_vt61CE24* t);
    void Done_543480(unsigned char ok);
    int M_544960();
    void SetTarget_544AB0(C_vt61CE24* t);
    void Collect_544AE0(class T544AE0Unit* u, T544AE0Unit* origin);
    int Value_547F20();           // 0x547F20 (C_vt628D40 helper)
    void SetState_543560(unsigned char s);
};
