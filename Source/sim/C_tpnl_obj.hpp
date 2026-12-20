// C_tpnl_obj — the game-panel object (vtable 0x62BC64), a C_vt621F6C panel
// derivative. Authoritative header for the class; the bodies live in
// sim/C_tpnl_obj.cpp.
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "C_cluster_520720.hpp"

class O5AADHit { public: char pad_0[0x2c]; float f2c; };
class O5AADSub130 { public: O5AADHit* CurrentAction_406170(); };
class O5AADOrd { public: char pad_0[0x169]; char b169; };
#include "sim/C_vt62B0A8.hpp"   // folded: T6205D0Type, DmMaster, O5AADType, T541A80Master, TlMaster62B214
#include "engine-late/C_visgrid.hpp"
class O5AADWld { public: char pad_0[0x8ece]; char b8ece; };
class O5AADObj;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class O5AADGrp { public: char pad_0[0xc4]; int fc4; };
class O5AADPal { public: char pad_0[0xc]; int fc; };
class O5AADFound { public: char pad_0[0x38]; float f38; float f3c; };
class O5AADList { public: O5AADFound* Find_49A920(int type, float a, float b, int c, int d, int e); };
class O5AADAttr { public: char pad_0[0xc]; float fc; float f10; char pad_14[0x2c - 0x14]; float f2c; };
class O5AADObj;
class O5AADPlr {
public:
    char pad_0[0x78];
    O5AADList* f78; // 0x78
    char pad_7c[0xc];
    VisGrid* f88; // 0x88
    C_vt62D238* f8c; // 0x8c
    char pad_90[8];
    char* f98; // 0x98 name
    int f9c; // 0x9c player id
    char pad_a0[8];
    O5AADAttr* fa8; // 0xa8
    char pad_ac[0xa9];
    unsigned char b155; // 0x155 civ
    char pad_156[2];
    O5AADPal* f158; // 0x158
    char pad_15c[0x48];
    O5AADObj* f1a4; // 0x1a4
    O5AADObj* sel_1a8[0x28]; // 0x1a8 selection
    char pad_248[0x24c - 0x248];
    int f24c; // 0x24c
    void Select_4AD860(O5AADObj* o);
    void Clear_4AD800();
    void Set_4AD680(O5AADObj* o, int a2);
};
class O5AADObj {
public:
    virtual void Del();
    virtual void v_004();
    virtual void Destroy_526CA0();
    virtual void Draw_0C();
    virtual void DrawShadow_10();
    virtual void DrawObj_14();
    virtual void DrawPost_18();
    virtual void DrawPre_1C();
    virtual void DrawBox_20();
    virtual void Update_4088C0();
    virtual void UpdateDamage_28();
    virtual void v_02c();
    virtual void v_030();
    virtual void Unplace_34();
    virtual void SetLocation_48CF00();
    virtual void SetZ_52A340();
    virtual void SetGraphic_52A380();
    virtual void SpriteGraphic_44();
    virtual void v_048();
    virtual void v_04c();
    virtual void SetHp_50();
    virtual void AddHp_54();
    virtual void MulHp_58();
    virtual void v_05c();
    virtual void v_060();
    virtual void SetState_52AC50();
    virtual void NotifyVis_68();
    virtual void TrackVis_6C();
    virtual void v_070();
    virtual void ZeroHp_74();
    virtual void Damage_78();
    virtual void Sum_7C();
    virtual void Turn_48E940();
    virtual void v_084();
    virtual void Set_52B330();
    virtual void SetAttr_52B350();
    virtual void v_090();
    virtual void Heal_94();
    virtual void v_098();
    virtual void v_09c();
    virtual void v_0a0();
    virtual void v_0a4();
    virtual void v_0a8();
    virtual void v_0ac();
    virtual void v_0b0();
    virtual void v_0b4();
    virtual void Wrap_408660();
    virtual void Wrap_408670();
    virtual void v_0c0();
    virtual void Corpse_529AB0();
    virtual void v_0c8();
    virtual void AddWorker_CC();
    virtual void Dec_41A410();
    virtual void v_0d4();
    virtual void v_0d8();
    virtual void CanAttach_DC();
    virtual void Attach_E0();
    virtual void v_0e4();
    virtual void Attach_E8();
    virtual void Detach_EC();
    virtual void Explore_F0();
    virtual void Unexplore_F4();
    virtual void Spans_F8();
    virtual void v_0fc();
    virtual void v_100();
    virtual void Get_52BC80();
    virtual void SetByte_52BC90();
    virtual void Get_407B90();
    virtual void Get_407C70();
    virtual void Angle_407C80();
    virtual void Get_48E2D0();
    virtual void Get_474800();
    virtual void Get_4747F0();
    virtual void v_124();
    virtual void v_128();
    virtual void v_12c();
    virtual void CanStand_48D680();
    virtual void CanStand_48D580();
    virtual void v_138();
    virtual void Get_407BB0();
    virtual void v_140();
    virtual void v_144();
    virtual void SetByte_48E330();
    virtual void v_14c();
    virtual void v_150();
    virtual void v_154();
    virtual void v_158();
    virtual void v_15c();
    virtual void Get_408BC0();
    virtual unsigned char v_164();
    virtual void Log_168();
    virtual void v_16c();
    virtual void v_170();
    virtual void v_174();
    virtual void v_178();
    virtual void v_17c();
    virtual void v_180();
    virtual void v_184();
    virtual void v_188();
    virtual void v_18c();
    virtual void v_190();
    virtual void v_194();
    virtual void v_198();
    virtual void v_19c();
    virtual void v_1a0();
    virtual void v_1a4();
    virtual void v_1a8();
    virtual void v_1ac();
    virtual void v_1b0();
    virtual void v_1b4();
    virtual void v_1b8();
    virtual void Path_48D820();
    virtual void Path_48D790();
    virtual void Path_48D8D0();
    virtual void Path_48DA30();
    virtual void Path_48DC00();
    virtual void Line_48DCD0();
    virtual void v_1d4();
    virtual void v_1d8();
    virtual void Line_48E120();
    virtual void v_1e0();
    virtual void v_1e4();
    virtual void Waypoint_48E340();
    virtual void AddWaypoint_48E370();
    virtual void ResetWaypoints_407C90();
    virtual void ClearWaypoints_48E4C0();
    virtual void WaypointCount_407CA0();
    virtual void CopyPath_48E5C0();
    virtual void PathDist_48E710();
    virtual void PathDist_48E6A0();
    virtual void PathTo_48E790();
    virtual void v_20c();
    virtual void PathTime_48E9F0();
    virtual void v_214();
    virtual int Get_52C6A0();
    virtual void v_21c();
    virtual void v_220();
    virtual void v_224();
    virtual void Get_41A0A0();
    virtual void Load_407ED0();
    virtual void Init_230();
    virtual void Make_5274A0();
    virtual void NewSprite_238();
    virtual void Position_407CB0();
    virtual void GetPath_407CE0();
    virtual void v_244();
    virtual void v_248();
    virtual void v_24c();
    virtual void SetPath_48EEB0();
    virtual void SetPending_48EFC0();
    virtual void Halt_48F170();
    virtual void Face_48F190();
    virtual void PathPos_48F230();
    virtual void SetPathPos_48F2A0();
    virtual void PathVel_48F350();
    virtual void SetPathVel_48F3C0();
    virtual void v_270();
    virtual void SetPathZ_48F490();
    virtual void v_278();
    virtual void SetSpeed_48F540();
    virtual void Advance_48F5D0();
    virtual void SetPos_48F660();
    virtual void Rotate_48F6A0();
    virtual void Moving_48F7F0();
    virtual void Stop_48F830();
    virtual void Range_48F860();
    virtual void MoveTime_407CF0();
    virtual void v_29c();
    virtual void Get_48F970();
    virtual void v_2a4();
    virtual void Get_4919A0();
    virtual void Dir_4919E0();
    virtual void TurnAngle_491AA0();
    virtual void Classify_491B50();
    virtual void Speed_491CA0();
    virtual void UpdateSpeed_491CF0();
    virtual void Project_492040();
    virtual void PathFlag_492180();
    virtual void Forward_407D00();
    virtual void UseCC_4921B0();
    virtual void UseC8_4921D0();
    virtual void v_2d4();
    virtual void v_2d8();
    virtual void v_2dc();
    virtual void v_2e0();
    virtual void v_2e4();
    virtual void v_2e8();
    virtual void Set_48CBB0();
    virtual void Turn_48CC70();
    virtual void SyncFacing_48CE80();
    virtual void Clear_48DFC0();
    virtual void Line_48DE30();
    virtual void Init_48C330();
    virtual void SetPath_48EAE0();
    virtual void Order_408370();
    virtual void Attach_408770();
    virtual void v_310();
    virtual void v_314();
    virtual void v_318();
    virtual void v_31c();
    virtual void v_320();
    virtual void v_324();
    virtual void v_328();
    virtual void Make_407F50();
    virtual void v_330();
    virtual void v_334();
    virtual void v_338();
    virtual void v_33c();
    virtual void v_340(short* a, short* b);
    virtual void v_344(short* a, short* b);
    virtual void v_348(float* a, float* b);
    virtual void v_34c(float* a, float* b);
    virtual void v_350();
    virtual void v_354();
    virtual void v_358();
    virtual void v_35c(short* a, short* b);
    virtual void v_360();
    virtual void v_364();
    virtual void v_368();
    virtual void v_36c(short* a, short* b, short* c, int d, int e);
    int id_04; // 0x4
    C_vt62B0A8* master_08; // 0x8
    O5AADPlr* owner_0c; // 0xc
    char pad_10[0x20];
    float hp_30; // 0x30
    char pad_34[0x1];
    char facet_35; // 0x35
    char pad_36[0x1];
    char sel_group_37; // 0x37
    float world_x_38; // 0x38
    float world_y_3c; // 0x3c
    char pad_40[0x4];
    float attribute_amount_held_44; // 0x44
    char object_state_48; // 0x48
    char pad_49[0x3];
    short attribute_type_held_4c; // 0x4c
    char pad_4e[0x2a];
    int group_id_78; // 0x78
    char pad_7c[0xb8 - 0x7c];
    float fb8; // 0xb8
    char pad_bc[0x130 - 0xbc];
    O5AADSub130* f130; // 0x130
    char pad_134[0x28];
    int f15c; // 0x15c
    char b160; // 0x160
    char pad_161[0xf];
    short w170[6]; // 0x170 carried resources
    char pad_17c[0x39];
    char b1b5; // 0x1b5
    char pad_1b6[0x36];
    char b1ec; // 0x1ec
    char pad_1ed[0x1];
    short w1ee; // 0x1ee
    char pad_1f0[0x60];
    unsigned char b250; // 0x250 colour
    O5AADOrd* Order_52BDA0();
    float Diff_48CBC0(O5AADFound* t, float x, float y);
    int M_531740();
    short Hp_52F7A0();
    int Busy_531380(short* a, short* b);
};
class O5AADPc { public: int Get_4A2060(); };
// Player diplomacy slots used by 0x5A7950 (the O5AADPlr view has no vptr).
class O5AADPlrVt {
public:
    virtual void p00(); virtual void p04(); virtual void p08(); virtual void p0c();
    virtual void p10(); virtual void p14(); virtual void p18();
    virtual int IsAlly_1c(int id);    // +0x1C
    virtual int IsEnemy_20(int id);   // +0x20
};
class O5AADPe { public: char pad_0[0x84]; O5AADPc* f84; };
class O5AADWs { public: char pad_0[0x48]; short w48; char pad_4a[2]; O5AADPe** f4c; };
class O5AADG {
public:
    char pad_0[0x1d8];
    int f1d8; // 0x1d8
    int f1dc; // 0x1dc
    char pad_1e0[0x23c];
    O5AADWs* f41c; // 0x41c
    char pad_420[0x1078];
    int f1498; // 0x1498
    int Player_422210(int i);
};
class C_tpnl_obj;
class O5AADScr {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020();
    virtual void v_024();
    virtual void v_028();
    virtual void v_02c();
    virtual void v_030();
    virtual void v_034();
    virtual void v_038();
    virtual void v_03c();
    virtual void v_040();
    virtual void v_044();
    virtual void v_048();
    virtual void v_04c();
    virtual void v_050();
    virtual void v_054();
    virtual void v_058();
    virtual void v_05c();
    virtual void v_060();
    virtual void v_064();
    virtual void v_068();
    virtual void v_06c();
    virtual void v_070();
    virtual void v_074();
    virtual void v_078();
    virtual void v_07c();
    virtual void v_080();
    virtual void v_084();
    virtual void v_088();
    virtual void v_08c();
    virtual void v_090();
    virtual void v_094();
    virtual void v_098();
    virtual void v_09c();
    virtual void v_0a0();
    virtual void v_0a4();
    virtual void v_0a8();
    virtual void v_0ac();
    virtual void v_0b0();
    virtual void v_0b4();
    virtual void v_0b8();
    virtual void v_0bc();
    virtual void v_0c0();
    virtual void v_0c4(C_tpnl_obj* p, int a, int b, int c);
    char pad_4[0x12d4];
    int f12d8; // 0x12d8
    int f12dc; // 0x12dc
    void Redraw_4E00D0();
};
class S5ABD60Rec {
public:
    int f0;                  // +0x00
    int f4;                  // +0x04
    int f8;                  // +0x08
    int fc;                  // +0x0C
    int f10;                 // +0x10
    int f14;                 // +0x14
    int f18;                 // +0x18
    int f1c;                 // +0x1C
    int f20;                 // +0x20
    int f24;                 // +0x24
    unsigned char b28;       // +0x28
    char pad_29[0x3];        // to 0x2C
};
// engine: tpnl_obj ("tpnl_obj::draw*" asserts in 0x5A7950..0x5AA870)
class C_tpnl_obj : public C_vt621F6C {
public:
    // The panel base supplies the vptr, the 61 slots and fields through
    // +0xF7; derived bytes follow at +0xF8.
    int font_f8;                 // +0xF8 text font
    int field_fc;                 // +0xFC
    int field_100;                // +0x100
    class T51E7F0Entry* health_shp_104; // +0x104 "health.shp"
    class T51E7F0Entry* itemicon_shp_108; // +0x108 "itemicon.shp"
    int field_10c;                // +0x10C
    int field_110;                // +0x110
    int field_114;                // +0x114
    class T51E7F0Entry* sundial_shp_118; // +0x118 "sundial.shp"
    class T51E7F0Entry* unithalo_shp_11c; // +0x11C "unithalo.shp"
    S5ABD60Rec rec[0x29]; // 0x120, 0x29 records of 0x2C bytes
    int pressed_82c; // 0x82c
    int hover_found_830; // 0x830
    int row_count_834; // 0x834 row count
    int rows_838[5]; // 0x838 rows
    int f84c; // 0x84c
    O5AADPlr* player_850; // 0x850
    O5AADObj* obj_854; // 0x854
    int f858; // 0x858
    unsigned long f85c; // 0x85c
    unsigned long f860; // 0x860
    char mode_864; // 0x864
    char pad_865[0x3];
    C_vt62B0A8* f868; // 0x868
    char pad_86c[0x4];
    short w870; // 0x870
    char pad_872[0x2];
    float f874; // 0x874
    char b878; // 0x878
    char pad_879[0x3];
    float f87c; // 0x87c
    short w880; // 0x880
    char pad_882[0xa];
    float f88c; // 0x88c
    short w890; // 0x890
    short w892; // 0x892
    short w894; // 0x894
    char pad_896[0x2];
    float f898; // 0x898
    float f89c; // 0x89c
    short w8a0; // 0x8a0
    short w8a2; // 0x8a2
    short w8a4; // 0x8a4
    char f_8a6;  // +0x8A6 aka b8a6
    char pad_8A7[0x63];
    char b90a; // 0x90a
    char pad_90b[0x1];
    float f90c; // 0x90c
    float f910; // 0x910
    int f914; // 0x914
    int f918; // 0x918
    char b91c; // 0x91c
    char pad_91d[0x3];
    O5AADPlr* f920; // 0x920
    char pad_924[0x4];
    unsigned char b928; // 0x928
    char pad_929[0x3];
    int f92c[9]; // 0x92c
    int f950; // 0x950
    char b954; // 0x954
    char b955; // 0x955
    char b956; // 0x956
    char pad_957[0x1];
    short w958; // 0x958
    char pad_95a[0x2];
    int f95c; // 0x95c
    float f960; // 0x960
    short w964; // 0x964
    char pad_966[0x2];
    virtual int slot_61(int a1, int a2, int* a3, int* a4, int* a5, int* a6, int* a7, char* a8, int a9); // +0xF4 (0x5ABE20)
    virtual void AddRow_f8(int row, int icon, int mode, int a, int b, int c, int d, int str); // +0xF8 (0x5A92C0)
    void Draw_5A7950();           // slot +0x30
    void DrawScore_5A9040();
    void AddRow_5A92C0(int row, int icon, int mode, int a, int b, int c, int d, int str); // body of slot +0xF8
    void DrawGroup_5AA4C0();
    void DrawResearch_5A9C40(int y);
    void DrawProgress_5A9780(int act, int x, int y);
    int DrawGarrison_5AA870(int busy);
    void DrawStatRow_5A9580(int row, char* label, float v);
    void M_5A7870(O5AADPlr* p);
    int M_524300(int a1, int a2, int a3, int a4);  // 0x524300 call 4A1CD0, return 1
    void SetObj_5A78A0(O5AADObj* o);
    void SetMode_5A7920(int a);
    void Refresh_5AB490();
    int HandleIdle_5AAD10();
    int MouseDown_5AB7C0(int a1, int a2, int a3, int a4);
    void M_5ABD60();
    int HitRecord_5ABD90(int a1, int a2);
    int Hover_5AB860(int a1, int a2, int a3, int a4);
    int MouseUp_5AB8B0(int a1, int a2, int a3, int a4);    // slot +0x98 mouse up
    void AddCell_5ABB40(int idx, int x, int y, int w, int h, class T51E7F0Entry* shape, int frame,
                        O5AADPlr* player, int v20, int v24, int v18, int v1c);
    int M_5ABE20(int a1, int a2, int* a3, int* a4, int* a5, int* a6, int* a7, char* a8, int a9);
    void DrawCell_5AC070(class T51E7F0Entry* shape, short frame, int x, int y, int w, int h, char fill);
    int M_5ABEA0(int a1, int a2, int a3, int* a4);
    C_tpnl_obj* D_5A7780(int flags);   // 0x5A7780 scalar deleting dtor
};

// The unit-info panel (vtable 0x626E04, 0x970 bytes): C_tpnl_obj plus the
// shown unit type. Ctor 0x523A40 (the 0x5A7420 base with a 0 6th argument).
class C_vt626E04 : public C_tpnl_obj {
public:
    int type_968;                 // +0x968 shown unit's type (master) record
    int field_96c;                // +0x96C player +0xA1 byte
    C_vt626E04* Base_5A7420(int a1, int a2, int a3, int a4, int a5, int a6,
                            int a7, int a8, int a9);   // the C_tpnl_obj ctor
    C_vt626E04* Ctor_523A40(int a1, int a2, int a3, int a4, int a5, int a6,
                            int a7, int a8);
    C_vt626E04* D_523AA0(int flags);   // 0x523AA0 scalar deleting dtor
    void Dtor_523AC0();                   // 0x523AC0 dtor
    void Set_523AD0(int unit, int player);
    void DrawLine_524130(int row, int icon, int mode, int a, int b); // slot +0xFC
    int Lookup_524320();
};
#ifndef MATCHED_NATIVE
extern O5AADG* g_O5AAD_6645C4;   // 0x6645C4
extern int g_O5AAD_772210;       // 0x772210
#endif
