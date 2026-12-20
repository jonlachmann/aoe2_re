// S62AExpert — VC6 views shared by the AI expert-family unit AIs 0x586A00..
// (C_vt62A298, C_vt62A37C, ...; base app/C_vt61D890.hpp): notify record, the
// unit at +0x04, its master type and player. The real unit/player views
// (S413Obj/S413Player) are TU-local to app/C_vt61D890.cpp, so these stay views.
#pragma once

#include "Function.hpp"

#ifndef MATCHED_NATIVE
class T4058C0Target;   // app/C_vt61CE24.hpp (unit action list)
class Vector3;         // app/C_vt61CE24.hpp
struct S62ANote { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
// +0x16 unit class
struct S62AObj { char pad_00[8]; C_vt621200* type_08; char pad_0c[0x38 - 0xc]; float x_38, y_3c, z_40; };
class S62ATerrain { public: unsigned char Terrain_481740(short x, short y); char pad_00[8]; int w_8; int h_c; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class S62AMap { public: char Get_5DDB50(int x, int y); };   // terrain map
class S62APlayer {
public:
    virtual void p_00(); virtual void p_04(); virtual void p_08(); virtual void p_0C(); virtual void p_10(); virtual void p_14(); virtual void p_18();
    virtual int Ally_1C(int id);   // +0x1C
    virtual void p_20(); virtual void p_24(); virtual void p_28(); virtual void p_2C(); virtual void p_30(); virtual void p_34(); virtual void p_38(); virtual void p_3C();
    virtual void p_40(); virtual void p_44(); virtual void p_48(); virtual void p_4C(); virtual void p_50(); virtual void p_54(); virtual void p_58(); virtual void p_5C();
    virtual void p_60(); virtual void p_64(); virtual void p_68(); virtual void p_6C(); virtual void p_70(); virtual void p_74(); virtual void p_78(); virtual void p_7C();
    virtual void p_80(); virtual void p_84(); virtual void p_88(); virtual void p_8C(); virtual void p_90(); virtual void p_94(); virtual void p_98(); virtual void p_9C();
    virtual void p_A0(); virtual void p_A4(); virtual void p_A8(); virtual void p_AC(); virtual void p_B0(); virtual void p_B4(); virtual void p_B8(); virtual void p_BC();
    virtual void p_C0(); virtual void p_C4(); virtual void p_C8(); virtual void p_CC(); virtual void p_D0(); virtual void p_D4(); virtual void p_D8(); virtual void p_DC();
    virtual void p_E0(); virtual void p_E4(); virtual void p_E8(); virtual void p_EC(); virtual void p_F0(); virtual void p_F4(); virtual void p_F8(); virtual void p_FC();
    virtual void p_100(); virtual void p_104(); virtual void p_108(); virtual void p_10C(); virtual void p_110(); virtual void p_114(); virtual void p_118();
    virtual void Notify_11C(int a, int b, int type, int caller, int p2, int p3);   // +0x11C
    int F_48F970();
    char M_4AD440(int id);
    char pad_04[0x84];
    S62AMap* map_88;                 // +0x88
    C_vt62D238* world_8c;             // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                       // +0x9C
    char pad_a0[0x16c4 - 0xa0];
    unsigned char stance_16c4;       // +0x16C4
    unsigned char f16c5;             // +0x16C5
};
class S62AUnit {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014(); virtual void u_018(); virtual void u_01C();
    virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C(); virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C();
    virtual void u_040(); virtual void u_044(); virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070(); virtual void u_074(); virtual void u_078(); virtual void u_07C();
    virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C(); virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C();
    virtual void u_0A0(); virtual void u_0A4(); virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void u_0C0(); virtual void u_0C4(); virtual void u_0C8(); virtual void u_0CC(); virtual void u_0D0(); virtual void u_0D4(); virtual void u_0D8(); virtual void u_0DC();
    virtual void u_0E0(); virtual void u_0E4(); virtual void u_0E8(); virtual void u_0EC(); virtual void u_0F0(); virtual void u_0F4(); virtual void u_0F8(); virtual void u_0FC();
    virtual void u_100(); virtual void u_104();
    virtual void SetByte_108(unsigned char v);   // +0x108 (0x52BC90)
    virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual double Get_118();                    // +0x118 (0x48E2D0)
    virtual float Get_11C();                     // +0x11C
    virtual void u_120(); virtual void u_124();
    virtual float Range_128();                   // +0x128
    virtual float Range_12C();                   // +0x12C
    virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148();
    virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164(); virtual void u_168();
    virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C(); virtual void u_180(); virtual void u_184(); virtual void u_188();
    virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8();
    virtual void u_1AC(); virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC(); virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8();
    virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC(); virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8();
    virtual void u_1EC(); virtual void u_1F0(); virtual void u_1F4(); virtual void u_1F8(); virtual void u_1FC();
    virtual float Dist_200(Vector3 p);           // +0x200
    virtual void u_204(); virtual void u_208(); virtual void u_20C(); virtual void u_210(); virtual void u_214(); virtual void u_218(); virtual void u_21C(); virtual void u_220();
    virtual void u_224(); virtual void u_228(); virtual void u_22C(); virtual void u_230(); virtual void u_234(); virtual void u_238();
    virtual Vector3 Pos_23C();                   // +0x23C (0x407CB0)
    virtual void u_240(); virtual void u_244(); virtual void u_248(); virtual void u_24C(); virtual void u_250(); virtual void u_254(); virtual void u_258(); virtual void u_25C();
    virtual void u_260(); virtual void u_264(); virtual void u_268(); virtual void u_26C(); virtual void u_270(); virtual void u_274(); virtual void u_278(); virtual void u_27C();
    virtual void u_280(); virtual void u_284(); virtual void u_288(); virtual void u_28C(); virtual void u_290(); virtual void u_294(); virtual void u_298(); virtual void u_29C();
    virtual void u_2A0(); virtual void u_2A4(); virtual void u_2A8(); virtual void u_2AC(); virtual void u_2B0(); virtual void u_2B4(); virtual void u_2B8(); virtual void u_2BC();
    virtual void u_2C0();
    virtual int V_2C4();                         // +0x2C4
    float Dist_52B460(S62AUnit* o);
    float Dist_52B510(float x, float y, float z);
    int id_04;                       // +0x04
    C_vt621200* type_08;               // +0x08
    S62APlayer* owner_0c;            // +0x0C
    char pad_10[0x24 - 0x10];
    struct S62AList* list_24;        // +0x24 group members
    char pad_28[0x38 - 0x28];
    float x_38, y_3c, z_40;          // +0x38
    float f44;                       // +0x44
    unsigned char f48;               // +0x48
    char pad_49[3];
    short f4c;                       // +0x4C
    char pad_4e[0x130 - 0x4e];
    T4058C0Target* actions_130;      // +0x130
    char pad_134[0x1c4 - 0x134];
    S62AUnit* f1c4;                  // +0x1C4
    char pad_1c8[0x21d - 0x1c8];
    char f21d;                       // +0x21D
};
struct S62AList { S62AUnit** p_0; int n_4; };
#endif
