// C_vt62B5A0 — vtable class 0x62B5A0 (skeleton: Source/skeleton/sim/
// C_vt62B5A0_62B5A0.h holds all slots and lifted methods).
// This TU carries the single byte-verified empty body (0x5A12C0).
#pragma once

#include "Function.hpp"
#include "sim/C_cluster_58F260.hpp"   // the +0x08 tech source record table

class C_vt62B5A0;
class TB5View;
class C_vt629C38;                 // AI unit group (sim/C_vt629C38.hpp)

// Views of the objects the player methods touch (batch 15).
struct TB5Proto {                 // master object (unit type)
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[3];
    int name_08;                  // +0x08
    char pad_0c[0x10 - 0x0c];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                  // +0x2A max hit points
    char pad_2c[0x30 - 0x2c];
    unsigned char cap_30;         // +0x30 garrison capacity (0x5A38C0)
    char pad_31[0x34 - 0x31];
    float size_34;                // +0x34 half width (0x5A4A70)
    float size_38;                // +0x38 half height
    float f3c;                    // +0x3C (0x5A52C0)
    char pad_40[0x5a - 0x40];
    unsigned char b_5a;           // +0x5A (0x59ED30)
    char pad_5b[0x97 - 0x5b];
    unsigned char b_97;           // +0x97 (0x59E1F0)
    char pad_98[0xb1 - 0x98];
    unsigned char b_b1;           // +0xB1
    char pad_b2;
    unsigned char b_b3;           // +0xB3
    char pad_b4[0x10c - 0xb4];
    unsigned char b_10c;          // +0x10C (0x59ED30)
    char pad_10d[0x16c - 0x10d];
    struct { short kind; short amount; short flag; } cost_16c[3];  // +0x16C
    char pad_17e[0x1f8 - 0x17e];
    short upgrade_1f8;            // +0x1F8 building that replaces it
    short field_1fa;              // +0x1FA
    short Class_16() { return class_16; }
};
class TB5Sub {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual void Notify_1C(int id, int code);   // +0x1C
};
class TB5Obj {                    // game object
public:
#define VB5(n) virtual void Vb5_##n();
    VB5(00) VB5(01) VB5(02) VB5(03) VB5(04) VB5(05) VB5(06) VB5(07) VB5(08) VB5(09) VB5(0a) VB5(0b) VB5(0c) VB5(0d) VB5(0e) VB5(0f)
    VB5(10) VB5(11) VB5(12)
    virtual void Give_4C(C_vt62B5A0* p);   // +0x4C (0x59E1F0)
    VB5(14) VB5(15) VB5(16)
    virtual void SetType_5C(TB5Proto* p);   // +0x5C
    VB5(18) VB5(19) VB5(1a) VB5(1b)
    virtual void Built_70();      // +0x70 (0x59CD30)
    VB5(1d) VB5(1e) VB5(1f)
    VB5(20) VB5(21) VB5(22) VB5(23) VB5(24) VB5(25) VB5(26) VB5(27)
    virtual void Task_A0(TB5Obj* target, float x, float y, float z);   // +0xA0 (0x5BE0A0)
    VB5(29) VB5(2a) VB5(2b) VB5(2c) VB5(2d) VB5(2e) VB5(2f)
    virtual void SetHp_C0(float hp);   // +0xC0 (0x59CD30)
    VB5(31)
    virtual void* Find_C8(int a, int b, int c, int d);   // +0xC8
    VB5(33) VB5(34) VB5(35) VB5(36) VB5(37) VB5(38) VB5(39) VB5(3a) VB5(3b) VB5(3c) VB5(3d) VB5(3e) VB5(3f)
    VB5(40) VB5(41) VB5(42) VB5(43) VB5(44) VB5(45) VB5(46) VB5(47) VB5(48) VB5(49) VB5(4a) VB5(4b) VB5(4c) VB5(4d) VB5(4e) VB5(4f)
    VB5(50) VB5(51) VB5(52) VB5(53) VB5(54) VB5(55) VB5(56) VB5(57) VB5(58) VB5(59) VB5(5a) VB5(5b) VB5(5c) VB5(5d) VB5(5e) VB5(5f)
    VB5(60) VB5(61) VB5(62) VB5(63) VB5(64) VB5(65) VB5(66) VB5(67) VB5(68) VB5(69) VB5(6a) VB5(6b) VB5(6c) VB5(6d) VB5(6e) VB5(6f)
    VB5(70) VB5(71) VB5(72) VB5(73) VB5(74) VB5(75) VB5(76) VB5(77) VB5(78) VB5(79) VB5(7a) VB5(7b) VB5(7c) VB5(7d) VB5(7e) VB5(7f)
    VB5(80) VB5(81) VB5(82) VB5(83) VB5(84) VB5(85) VB5(86) VB5(87) VB5(88) VB5(89) VB5(8a) VB5(8b) VB5(8c) VB5(8d) VB5(8e) VB5(8f)
    VB5(90) VB5(91) VB5(92) VB5(93) VB5(94) VB5(95) VB5(96) VB5(97) VB5(98) VB5(99) VB5(9a) VB5(9b) VB5(9c) VB5(9d) VB5(9e) VB5(9f)
    VB5(a0) VB5(a1) VB5(a2) VB5(a3) VB5(a4) VB5(a5) VB5(a6) VB5(a7) VB5(a8) VB5(a9) VB5(aa) VB5(ab) VB5(ac) VB5(ad) VB5(ae) VB5(af)
    VB5(b0) VB5(b1) VB5(b2) VB5(b3) VB5(b4) VB5(b5)
    virtual int Kind_2D8();       // +0x2D8
    virtual void Lock_2DC(int on);   // +0x2DC gate lock (0x5BE0A0)
#undef VB5
    virtual int Test_2E0(int a);  // +0x2E0
    virtual void V2E4(); virtual void V2E8(); virtual void V2EC(); virtual void V2F0();
    virtual void V2F4(); virtual void V2F8(); virtual void V2FC(); virtual void V300();
    virtual void V304();
    virtual void Garrison_308(TB5Obj* t, float x, float y, float a, int b, int c);   // +0x308
    virtual void V30C();
    virtual void Make_310(int id);   // +0x310 (0x5A5840)
    int id_04;                    // +0x04
    TB5Proto* proto_08;           // +0x08
    C_vt62B5A0* owner_0c;         // +0x0C owning player
    int f_10;                     // +0x10
    char pad_14[0x18 - 0x14];
    TB5Sub* sub_18;               // +0x18
    char pad_1c[0x20 - 0x1c];
    TB5Obj* parent_20;            // +0x20 (0x5A3F60)
    struct TB5Kids* kids_24;      // +0x24 contained objects (0x5A3E70)
    char pad_28[0x30 - 0x28];
    float hp_30;                  // +0x30 hit points
    char pad_34[1];
    unsigned char b_35;           // +0x35 (0x59CD30)
    char pad_36[0x38 - 0x36];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    unsigned char b_48;           // +0x48
    char pad_49[0x4c - 0x49];
    short civ_4c;                 // +0x4C
    char pad_4e[0x78 - 0x4e];
    int group_78;                 // +0x78 formation group id (0x5A0640)
    char pad_7c[0x114 - 0x7c];
    int time_114;                 // +0x114 (0x5A5340)
    char pad_118[0x130 - 0x118];
    class TB5Obj130* obj_130;     // +0x130 (0x5A5840)
    char pad_134[0x184 - 0x134];
    unsigned char b_184;          // +0x184 (0x5A3E70)
    char pad_185[0x18c - 0x185];
    int f_18c;                    // +0x18C
    int f_190;                    // +0x190
    char pad_194[0x1c4 - 0x194];
    int f_1c4;                    // +0x1C4 (0x5BE0A0)
    int M_530460(TB5Obj* o, int a, int b);
    void Set_52C120();            // 0x52C120
    void M_52C240(int* a, int* b);
    void Alert_538150(int a);
    void Resume_538200();
    void* Act_52BDA0();
    int Scan_531D80(int* buf, int* count, int max, int* other);
    void M_52F5D0(float v);
    void M_537610();
    void M_537690();
};
struct TB5Kids { TB5Obj** items_00; int count_04; };
class TB5Obj130Res { public: void SetInt_548110(int v); };
class TB5Obj130 { public: TB5Obj130Res* FindByType_406180(int a1); };
struct TB5Node { TB5Obj* obj_00; TB5Node* next_04; };
class TB5Set {                    // object list (add 0x499D90 / remove 0x499DD0)
public:
    char pad_00[4];
    TB5Node* head_04;             // +0x04
    void Remove_499DD0(TB5Obj* obj, int flag);
    void Add_499D90(TB5Obj* obj);
};
struct TB5ObjList {
    char pad_00[4];
    TB5Obj** items_04;            // +0x04
    int count_08;                 // +0x08
    TB5Obj* Find_49A920(int type, float x, float y, int a4, int a5, int a6);
    int Find_49AC80(int type, int cls, int a3, int x0, int y0, int x1, int y1, int a8,
                    TB5Obj** out);
};
struct TB5Map { char pad_00[8]; int w_08; int h_0c; };   // world +0x34
struct TB5Scen {                  // world +0x6C scenario
    char pad_00[0x1050];
    char* aiFile_1050;            // +0x1050 AI script name
    char pad_1054[0x1398 - 0x1054];
    char* aiNames_1398[1];        // +0x1398 per-player rule set
    char pad_139c[0x61f0 - 0x139c];
    int x_61f0;                   // +0x61F0 camera start
    int y_61f4;                   // +0x61F4
};
class TB5Visible { public: char Get_5DDB50(int x, int y); };
class C_objlists;                 // per-player visible-object lists (engine-late/C_objlists.hpp)
struct TB5Player {
    char pad_00[0x78];
    struct TB5ObjList* list_78;   // +0x78 (0x5A3F60)
    char pad_7c[0x88 - 0x7c];
    TB5Visible* vis_88;           // +0x88
    char pad_8c[0x98 - 0x8c];
    char* name_98;                // +0x98
    char pad_9c[0xa2 - 0x9c];
    char b_a2;                    // +0xA2
    char pad_a3[0xa8 - 0xa3];
    float* attr_a8;               // +0xA8
    char pad_ac[0x164 - 0xac];
    C_objlists* exp_164;          // +0x164
    char pad_168[0x1068 - 0x168];
    TB5View* view_1068;           // +0x1068 AI player (0x5A0640)
};
class TB5World68 {
public:
    void Send100_58D8D0(int id, int a2, int a1, int a3);
    void Send102_58DB40(int id, void* obj, int n, int a2, int a3, int a4, int a5);
    void Cmd02_43D7B0(int id, void* obj, int n, int a2, int a3, int a4, int a5);
    void Send103Sub10_58DFD0(short id);
    void SendAddAttribute_43D9A0(int id, int p, float v);
    void Send101_58D9D0(int id, int a2, int a1, int a3);
    void SendStance_58DE90(short id, short a1, short a2);
    void Send105_58DD40(int id, void* obj, int n, int a2, int a3, int a4, int a5, int a6, int a7);
    void Send101_58D950(TB5Obj* o, int a);
    void Send106_58E080(TB5Obj* o);
    void Send107_58E0E0(TB5Obj** objs, short n, int a, int b);
    void Send109_58E230(TB5Obj** objs, short n, int a);
    void Send109_58E2E0(int a, int player, int b);
    void Send110_58E330(TB5Obj** objs, short n, TB5Obj* o);
    void Send116_58E3E0(TB5Obj** objs, short n, TB5Obj* o, char c);
    void Send102_58DA50(TB5Obj** objs, short n, short id, float x, float y, int a);
    void Send105_58DBF0(TB5Obj** objs, short n, short id, int a2, int a3, int a4, int a5);
    void SendUnitOrder_58E4A0(TB5Obj** objs, short n, int a, int b, int c, float x, float y, int d);
    void Send111_58E5E0(TB5Obj** objs, short n, int a, int b, int c, int d);
    void Send122_58E910(char player, unsigned char a, int obj);
    void Send123_58E950(char player, unsigned char a, int obj);
    void Send127_58E9D0(TB5Obj* o, char c);
    void Send128_58EA20(TB5Obj* o);
};
class TB5World {
public:
    char pad_00[0x10];
    unsigned int time_10;         // +0x10 game time (ms)
    char pad_14[0x29 - 0x14];
    unsigned char b_29;           // +0x29
    char pad_2a[0x34 - 0x2a];
    TB5Map* map_34;               // +0x34
    char pad_38[4];
    int f_3c;                     // +0x3C
    char pad_40[4];
    int f_44;                     // +0x44
    short count_48;               // +0x48
    char pad_4a[2];
    TB5Player** players_4c;       // +0x4C
    char pad_50[0x68 - 0x50];
    TB5World68* f_68;             // +0x68
    TB5Scen* scen_6c;             // +0x6C
    char pad_70[0x94 - 0x70];
    short curPlayer_94;           // +0x94 local player index
    char pad_96[0xa8 - 0x96];
    float step_a8;                // +0xA8 seconds per tick
    char pad_ac[0x11c - 0xac];
    int player_11c;               // +0x11C current player index
    char pad_120[0x1f4 - 0x120];
    C_cluster_58F260* techs_1f4;  // +0x1F4 tech source records (0x59E740)
    char pad_1f8[0x216 - 0x1f8];
    unsigned char b_216;          // +0x216 controlled computer player (0x5A0640)
    void NextPlayer_5EA1F0(int id);
    void ClearFootprint_5C9E10(short player, int a1, int a2, int a3, int a4);
    void UpdateAllies_5EA9D0();
    TB5Obj* Get_5EA420(int id);
    class TB5FormGroup* Find_5EB0F0(int id);
    void GetRate_5CE1C0(unsigned char kind, float* out);
    void RateUp_5CE280(unsigned char kind);
    void RateDown_5CE3F0(unsigned char kind);
};
// The +0x44-byte tech-record write view used by the output-table setters is
// C_cluster_58F260_Rec (Source/sim/C_cluster_58F260.hpp); no duplicate view.
class TB5Tech {                   // tech tree (+0x102C)
public:
    void* table_00;               // +0x00 count*0x10 entries
    short count_04;               // +0x04
    char pad_06[2];
    C_cluster_58F260* src_08;     // +0x08 source record table
    C_vt62B5A0* field_0c;         // +0x0C owning player object
    void Free_590381();
    short M_5903AB(short idx);
    char ClearStatus_5903E6(short idx);
    char ClearStatusNoSweep_590445(short idx);
    TB5Tech* Load_5900E6(int fd, C_cluster_58F260* src, C_vt62B5A0* player, int flag);
    TB5Tech* Init_59030F(C_cluster_58F260* a1, C_vt62B5A0* player, int a3);
    void M_590D26(short a1, short a2, short a3, int a4);
    void M_590DF5(short a1, short a2, int a3);
    char M_590793(short idx, float v);
    char Clear_59049C();
    char Research_5904DD(short idx);
    char Sweep_591290();
    char* Name_591761(short idx);
    short M_59179E(short idx);
    short M_5917DC(short idx);
    char M_59181A(short idx);
    void M_591A3D(short a);
    void M_5919A5(short a);
    char Complete_5918FC(short a);
    char Start_590E73(short id, int pay, short* miss, int civ);
    char Refund_5910EE(short id, int refund);
    void Save_591594(int fd);
    short Pct_59167D(short idx);
    void Grant_591855(short idx);
    int M_591AD5(short idx);
    int M_591B0E(short idx);
    int M_591B47(short idx);
    int M_591B80(short idx);
    int CanAfford_590AFF(short id, short* miss, int sub40, int sub50);
    void Costs_59088F(short id, short* k0, short* a0, short* k1, short* a1, short* k2, short* a2);
};
// AI resource-site tracker created at 0x59BE33 and stored at player +0x1674.
#include "sim/S538660.hpp"

class TB5List104 { public: void BindUnit_550380(int a1, int a2); void M_550600(int a1, int a2, int a3, int a4, int a5, int a6, int a7); };
class TB5Obj1658 {
public:
    char pad_000[0x104];
    int doctrine_104;             // +0x104 (0x5A0640)
    int Get_562EE0(int index);    // goal value (0x5A0640)
    void Clear_55EB20(int a1, int a2);
    void M_5603C0(int a1);
    void Track_569DD0(int a1, int a2);
    void M_408650(int a1);
    // 0x55E710 — append a cmd; the two trailing pointers are out/param refs.
    int Spot_55E710(int a1, float a2, float a3, int* p4, int* p5);
};
// Result object from the view's +0x40E4 command sink (fields +0x40/+0x48).
struct S5A1D30Res { char pad_00[0x40]; int f40; char pad_44[4]; int f48; };
// 0x18-byte strategic-number record at +0x564 of the stat holder.
struct TB5Rec40E4 {
    int id_00;      // +0x00
    int key_04;     // +0x04
    int pad_08;
    int count_0c;   // +0x0c
    int pad_10[2];
};
class TB5View40E4 {
public:
#define V40(n) virtual void V40_##n();
    V40(0) V40(1) V40(2) V40(3) V40(4) V40(5) V40(6) V40(7)
    V40(8) V40(9) V40(a) V40(b) V40(c) V40(d) V40(e) V40(f)
#undef V40
    virtual void V_40(int a1, int a2, int a3, int a4, int a5, int a6); // +0x40
    void* FindGroup_5800B0(int a1);
    void Disband_57FCD0(int v);
    void Mark_57D3D0(int a1, int a2, int a3);
    void Detask_579600(int a1);
    void ScatterFrom_583E60(int a1);
    int Get_579640(int index);
    int Get_579580();             // total civilians (0x5A0640)
    int Get_579590(); int Get_5795A0(); int Get_5795B0(); int Get_5795C0(); int Get_5795D0();   // counts (0x5A1FC0)
    const char* StepName_573680();
    int Get_580E50(int i);        // gatherer count i (0x5A0640)
    int M_580180(int a1);
    void AddSN_580B30(int a1, int a2, int a3);
    char pad_04[0x564 - 4];
    TB5Rec40E4 rec_564[0x32];   // +0x564
    TB5Rec40E4* FindSN_580920(int id);
};
class TB5View1348 { public: void Add_40CD50(int a1, int a2, int a3); };
class TB5View1030 { public: char* Get_40C520(); };   // +0x1030 city plan name
class TB5View3818 { public: char* Get_56F2D0(); };   // +0x3818 VC file name
class TB5View {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void Add_40(TB5Obj* obj);   // +0x40
    virtual void Remove_44(int id);     // +0x44
    char pad_04[0x104 - 4];
    TB5List104 list_104;          // +0x104
    char pad_105[0x1030 - 0x105];
    TB5View1030 name_1030;        // +0x1030
    char pad_1031[0x1658 - 0x1031];
    TB5Obj1658 obj_1658;          // +0x1658
    char pad_1760[0x3818 - 0x1760];   // +0x3720 resource module (C_vt629AB0)
    TB5View3818 plan_3818;        // +0x3818
    char pad_3819[0x3f4c - 0x3819];
    short rulesEval_3f4c;         // +0x3F4C rules evaluated per loop
    short rulesFired_3f4e;        // +0x3F4E rules fired per loop
    int loopMs_3f50;              // +0x3F50 ms per loop
    char pad_3f54[0x41d4 - 0x3f54];   // +0x40E4 tactical module (TB5View40E4)
    C_vt629C38* group_41d4;       // +0x41D4 (module +0xF0) selected AI group
    char pad_41d8[0x5004 - 0x41d8];
    int lastMs_5004;              // +0x5004 last update ms
    int aveMs_5008;               // +0x5008 average update ms
    void M_56BC40(int arg);      // entry wrapper for the +0x40E4 sub-object
    int Add_56BDF0(int a1, int a2, int a3);
    int Notify_56BE30(int a1, int a2, int a3, int a4, int a5);
};
// Formation group returned by the world's 0x5EB0F0 (0x5A0640).
class TB5FormGroup {
public:
    virtual void V00();
    virtual float* Pos_04();
    char pad_04[0xc4 - 4];
    int id_c4;                    // +0xC4
};
class TB5Obj84 {
public:
    TB5Obj84(void* owner);        // 0x5C30C0
    TB5Obj84(void* owner, int a1, int a2, int a3);   // 0x5C3090
    int Sum_5D1ED0(int i); int Last_5D1F00(int i); int Best_5D1F20(int i); int M_4A2060();   // scores (0x5A1FC0)
    char pad[0x28];
};

// Player-object vtable view: slot +0x78 is the bulk command sink used by the
// tech tree progress body 0x5904DD.
class TB5PlayerVt {
public:
#define VP(n) virtual void VP_##n();
    VP(00) VP(01) VP(02) VP(03) VP(04) VP(05) VP(06) VP(07)
    VP(08) VP(09)
#undef VP
    virtual void Diplo_28(int player, int stance);   // +0x28 (0x5BE0A0)
    virtual void VP_0b(); virtual void VP_0c();
    virtual void Order_34(int player, int id, int task, int id2, int player2, float x, float y,
                          float z, float range, int a, int b, int c);   // +0x34 (0x5BE0A0)
#define VP(n) virtual void VP_##n();
    VP(0e) VP(0f)
    VP(10) VP(11) VP(12) VP(13) VP(14) VP(15) VP(16) VP(17)
    VP(18) VP(19) VP(1a) VP(1b) VP(1c) VP(1d)
#undef VP
    virtual void Notify_78(short id, float amount, int flag);  // +0x78
#define VP(n) virtual void VP_##n();
    VP(1f) VP(20) VP(21) VP(22) VP(23) VP(24) VP(25) VP(26) VP(27)
    VP(28)
#undef VP
    virtual void Make_A4(int type, float x, float y, int a, int b);   // +0xA4 (0x5BE0A0)
#define VP(n) virtual void VP_##n();
    VP(2a) VP(2b) VP(2c) VP(2d) VP(2e) VP(2f)
    VP(30) VP(31) VP(32) VP(33) VP(34) VP(35) VP(36) VP(37)
    VP(38) VP(39) VP(3a) VP(3b) VP(3c) VP(3d) VP(3e) VP(3f)
    VP(40) VP(41) VP(42) VP(43) VP(44) VP(45) VP(46)
#undef VP
    virtual void Event_11C(int player, int other, int code, int a4, int a5, int a6);  // +0x11C
#define VP(n) virtual void VP_##n();
    VP(48) VP(49) VP(4a) VP(4b) VP(4c) VP(4d) VP(4e) VP(4f) VP(50) VP(51) VP(52) VP(53) VP(54)
#undef VP
    virtual void Goal_154(int goal);   // +0x154 AI script goal (0x5BE0A0)
};

class TB5Obj88 { public: float Ratio_5DDCF0(); };
// 0x1C-byte alert node list at player +0x105C (0x59D370).
struct TB5Alert {
    int id_00;                    // +0x00 object id
    int count_04;                 // +0x04 ticks left
    int player_08;                // +0x08
    float x_0c;                   // +0x0C
    float y_10;                   // +0x10
    unsigned char flags_14;       // +0x14
    char pad_15[3];
    TB5Alert* next_18;            // +0x18
};
// 0x80-byte slot at player +0x16E4 (9 entries, 0x59D370).
struct TB5Slot {
    unsigned char b_00;           // +0x00 message sequence
    char b_01;                    // +0x01 sender (0x5A4840)
    char pad_02[2];
    unsigned long tick_04;        // +0x04 timeGetTime
    unsigned int time_08;         // +0x08
    char b_0c;                    // +0x0C
    char b_0d, b_0e;              // +0x0D old/new stance (+0x16C6)
    char b_0f, b_10;              // +0x0F old/new (+0x16CF)
    char b_11, b_12;              // +0x11 old/new (+0x16D8)
    char b_13;                    // +0x13
    int i_14;                     // +0x14
    char text_18[0x7c - 0x18];    // +0x18
    char flag_7c;                 // +0x7C
    char pad_7d[3];
};

class C_cluster_436E30;
// engine: TRIBE_Player
class C_vt62B5A0 {
public:
    char pad_0[0x4];
    int f_4;  // +0x4 aka f_04
    char pad_8[0x38];
    float f_40, f_44, f_48, f_4c; // +0x40
    float f_50[4];                // +0x50
    float f_60;  // +0x60
    char pad_64[0xC];
    int masterCount_70;           // +0x70
    TB5Proto** masters_74;        // +0x74
    TB5ObjList* list_78;          // +0x78
    TB5ObjList* list_7c;          // +0x7C
    TB5ObjList* list_80;          // +0x80
    TB5Obj84* obj_84;             // +0x84
    TB5Obj88* obj_88;             // +0x88
    TB5World* world_8c;           // +0x8C
    void *f_90;  // +0x90
    C_cluster_436E30 *f_94;  // +0x94
    char *name_98;  // +0x98
    int id_9c;                    // +0x9C
    unsigned char f_a0;  // +0xA0 aka b_a0
    char pad_A1[0x1];
    char b_a2;                    // +0xA2
    char b_a3;                    // +0xA3 (0x5A5890)
    char pad_a4[0xa8 - 0xa4];
    float* attr_a8;               // +0xA8
    char pad_ac[0xd4 - 0xac];
    unsigned char* rel_d4;        // +0xD4 diplomacy relation per player
    char pad_d8[0x150 - 0xd8];
    int f_150;                    // +0x150
    char pad_154;
    unsigned char civ_155;        // +0x155 civilization (0x5A1FC0)
    char pad_156_2[0x2];
    void *f_158;  // +0x158
    int f_15c;                    // +0x15C civ bonus id (0x59D890)
    char pad_160[4];
    void* obj_164;                // +0x164
    float f_168;  // +0x168
    float f_16c;  // +0x16C
    short f_170;  // +0x170
    short f_172;  // +0x172
    float f_174;  // +0x174
    float f_178;  // +0x178
    float f_17c;  // +0x17C
    float f_180;  // +0x180
    float f_184;  // +0x184
    float f_188;  // +0x188
    float f_18c;  // +0x18C
    float f_190;  // +0x190
    char pad_194[0x10];
    TB5Obj* obj_1a4;              // +0x1A4 (0x59EF10)
    TB5Obj* units_1a8[40];        // +0x1A8 selected units (0x5A2640)
    int flags_248;                // +0x248 selection class flags (0x5A2640)
    int count_24c;                // +0x24C selected count
    char pad_250[0x634 - 0x250];
    short w_634;                  // +0x634
    char pad_636[0x102c - 0x636];
    TB5Tech* tech_102c;           // +0x102C
    int f_1030;  // +0x1030
    int f_1034;  // +0x1034
    int f_1038;  // +0x1038
    int f_103c;  // +0x103C
    unsigned char f_1040;  // +0x1040 aka b_1040
    char pad_1041[0x3];
    int f_1044;  // +0x1044
    int f_1048;  // +0x1048
    int f_104c;  // +0x104C
    unsigned char f_1050;  // +0x1050 aka b_1050
    char pad_1051[0x3];
    int f_1054;  // +0x1054
    int f_1058;  // +0x1058
    TB5Alert* alerts_105c;        // +0x105C
    char pad_1060[4];
    float time_1064;              // +0x1064 accumulated tick time
    TB5View* view_1068;           // +0x1068
    char lines_106c[6][0x100];    // +0x106C status lines (0x5A0640)
    float f_166c;  // +0x166C
    float f_1670;  // +0x1670
    S538660* res_1674;            // +0x1674
    int f_1678;  // +0x1678
    int f_167c;  // +0x167C
    int f_1680;  // +0x1680
    int f_1684;  // +0x1684
    int f_1688;  // +0x1688
    int f_168c;  // +0x168C
    int f_1690;  // +0x1690
    int f_1694;  // +0x1694
    int f_1698;  // +0x1698
    int arr_169c[9];  // +0x169C
    class C_cluster_593D30* obj_16c0;   // +0x16C0 tech-tree link tables
    unsigned char f_16c4;  // +0x16C4 aka b_16c4
    unsigned char f_16c5;  // +0x16C5 aka b_16c5
    unsigned char stance_16c6[9]; // +0x16C6 per-player stance (0x59DAC0)
    unsigned char b_16cf[9];      // +0x16CF per-player (0x5A4840)
    unsigned char b_16d8[9];      // +0x16D8 per-player (0x5A4840)
    char pad_16e1[0x16e4 - 0x16e1];
    TB5Slot slots_16e4[9];        // +0x16E4
    int arr_1b64[9];  // +0x1B64
    int arr_1b88[9];  // +0x1B88
    short ally_1bac;              // +0x1BAC resign heir
    char pad_1bae[0x1bc2 - 0x1bae];
    char slots_1bc2[20];          // +0x1BC2 claimed slots (0x5A5400)
    char pad_1bd6[0x1bd8 - 0x1bd6];
    TB5Set* set_1bd8;             // +0x1BD8
    int f_1bdc;  // +0x1BDC
    int f_1be0;  // +0x1BE0
    int f_1be4;  // +0x1BE4
    int f_1be8;  // +0x1BE8
    int f_1bec;  // +0x1BEC
    int f_1bf0;  // +0x1BF0
    int f_1bf4;  // +0x1BF4
    int f_1bf8;  // +0x1BF8
    unsigned char f_1bfc;  // +0x1BFC aka b_1bfc
    char pad_1BFD[0x3];
    TB5Set* set_1c00;             // +0x1C00
    int count_1c04;               // +0x1C04
    int f_1c08;  // +0x1C08
    int f_1c0c;  // +0x1C0C
    int f_1c10;  // +0x1C10
    int f_1c14;  // +0x1C14
    int f_1c18;  // +0x1C18
    int f_1c1c;  // +0x1C1C
    int f_1c20;  // +0x1C20
    int count_1c24;               // +0x1C24 market trade amount
    float f_1c28;  // +0x1C28
    int f_1c2c;  // +0x1C2C
    int f_1c30;  // +0x1C30

    void Update_59D370();
    void Base_408650(int fd);     // folded empty base save
    void LoadGated_4AB660(int a1, int a2, int a3);
    void Save_59D800(int fd);
    void Save_59CE70(int fd);
    void M_59DAC0(int a1, int a2, int a3);
    int TotalCost_5A0270(short id);
    void New84_5A2340(int a1, int a2, int a3);
    int M_5A5270(int id);
    char M_5A52C0(TB5Obj* o);
    char M_5A5310(TB5Obj* o);
    int M_5A5230(int id);
    int Has_5A4D40(unsigned char res, int sub40, int sub50);
    void M_5A3E00();
    char Tribute_5A4E90(int to, int res, float amount, int a4, float rate);
    void AllClear_5A3C10(int id);
    void TownBell_5A38C0(int id);
    int Cost_5A4A70(TB5Obj* o);
    void Reveal_5A3F60();
    int Claim_5A5400(TB5Obj* o);
    int Roll_5A54A0(int k);
    void Apply_5A56C0(int k, TB5Obj* o);
    char Sell_5A4B70(unsigned char res);
    char Buy_5A4C50(unsigned char res);
    int GetRecord_4AC3E0(short attr, float* out);
    void Unload_5A3E70(TB5Obj* o);
    void M_5A3EE0();
    void M_5A5840(int a, TB5Obj* o);
    int M_5A4D90(int id, int* out, int a, int b);
    int Count_5A4E00(int id, unsigned char a);
    void Upgrade_5A5340(TB5Obj* o);
    char Build_59EC80(TB5Obj* o, int a2, int a3);
    char Cmd_59ED30(short id, float x, float y, int a4);
    char Cmd_59EE50(short id, int a2, int a3, int a4, int a5);
    char CmdOrder_4AE130(TB5Obj* o, int a2, int a3);
    char Cmd_59EF10(int a);
    char Cmd_59EF50(TB5Obj* o);
    char Cmd_59EF90(int a);
    char Cmd_59F000(int a, int b);
    char Cmd_59F030(int a, int b);
    char Cmd_59F0A0();
    char Cmd_59F250(int a1, int a2, float a3, int a4);
    char Repair_59F2A0(TB5Obj* t);
    char Cmd_59F400(int a);
    char Cmd_59F490(int a1, int a2);
    char Cmd_59F500(TB5Obj* t);
    char Cmd_59F6B0(unsigned char a);
    char Cmd_59F750(unsigned char a);
    void AddCost_59FA00(short id);
    int M_59FA90(int a1, int a2);
    void Age_59FB00(int a);
    char CanAfford_59F7F0(short id, short* why, float mult, int noPop, int a5, int a6);
    void Start_59FD70();
    void AddCost_5A01F0(short id, int a2, class T5A01F0Out* out, int a4);
    void InitAI_5A13A0(int a1, char* plan, char* rules, int a4, int a5);
    void Base_4ACA10(int x, int y);
    void SetPos_4ACA30(float x, float y, int force);
    void Notify_5A19C0(int a1, int a2, int code, int a4, int a5, int a6);
    void SetA_5A4800(short index, unsigned char v);   // b_16cf[index] = v
    void SetB_5A4820(short index, unsigned char v);   // b_16d8[index] = v
    int M_5A4A60(short idx, char b, char code, short a4, void* a5);   // stub: returns 1
    void Set_5A5490(int unused, int index);           // +0x1BAE[index] = 1
    double Sum_5A5AD0(int a2);    // negated type-4 costs of master a2
    int DiploMessage_5A4840(short player, unsigned char seq, char a, unsigned char b, unsigned char c,
                 unsigned char d, char e, short f, char* text);
    void Base_4AC440();
    int Get_48F970();             // +0x04 (generic folded getter)
    int Added_4AE810(void* obj, int a2, int a3);   // base-class method (0x4AE810)
    TB5Obj* Base_4AD4F0(int a1, int a2, int a3, int a4, int a5);
    void Removed_4AE880(TB5Obj* o, int a2, int a3, int a4);
    void SetAttr_4AC250(short attr, float v);
    void AddAttr_4AC310(short attr, float v, char flag);
    void Notify_4ACFC0(int a1, int a2, int a3, int a4);
    void Notify_4AD150(int a1, int a2, int a3, int a4);
    void Notify_4ACE30(int a1, int a2, int a3, int a4);
    void Base_4AD2E0(int a1, int a2);

    void GetCost_59E300(short id, int* name, short* k0, short* a0, short* k1, short* a1,
                        short* k2, short* a2, float mult);
    TB5Obj* NextOfType_59E570(short type, TB5Obj* after);
    TB5Obj* Make_59E600(int a1, int a2, int a3, int a4, int a5);
    void Tech_59FAD0(int a1, char flag);
    void Res_59FCF0();
    int GetSN_5A0EB0(int a);
    int M_5A0F30(int a1, int a2, int a3, int a4, int a5);
    int AddObject_5A0F60(void* obj, int a2, int a3);      // vtable +0x110
    void Remove_5A1020(TB5Obj* o, int a2, int a3, int a4);
    void M_5A10B0(int a1, int a2);
    void M_5A10F0(int a1, int a2, int a3, int a4, int a5);
    void M_5A1150(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_5A11B0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_5A1210(int a1, int a2);
    void M_5A1240(int a1, int a2, int a3);
    void M_5A1290(int a1, int a2, int a3);
    void M_5A1310(int a1, int a2, int a3, int a4, int a5);
    void M_5A1370(int a1, int a2);
    int M_5A1CD0(int a);
    void M_5A1CF0(int a1, int a2);
    void M_5A1D30(int a1, int a2, int a3, int a4, int a5, int a6);
    void M_5A1270(int a1, int a2, int a3, int a4);
    void M_5A12C0(int a, int b, int c, int d);
    void M_5A12D0(int a1, int a2, int a3);
    void M_5A12F0();
    void New84_5A23B0();
    void AddSN_5A2310(int a1, int a2, int a3);
    void SetAttr_5A2410(short attr, float v);
    void AddAttr_5A2480(short attr, float v, char flag);
    int GetHelp_5A2800(int a1, int a2, int a3, int a4, int a5, int* cursor, int* help);
    void M_5A3400(int a1, int a2, int a3, int a4);
    void M_5A3480(int a1, int a2, int a3, int a4);
    void M_5A3500(int a1, int a2, int a3, int a4);
    void M_5A3580(int a1, int a2);
    void Costs_5A3600(short id, int tech, short* c0, short* c1, short* c2, short* c3);
    void AddCosts_5A3780(short id, int tech);
    void SubCosts_5A3830(int id, int tech);
    int M_5A19A0();
    void Inc_5A5190(int a1);
    void Dec_5A51E0(int a1);
    void M_5A5C20(int a1, int a2);
    C_vt62B5A0* D_59C5E0(int flags);   // 0x59C5E0 scalar deleting dtor
    void M_5A10E0(int a1);
    void Add_5A3760(int index, float value);
    void Sub_5A3810(int index, float value);
    int Check_5A02C0(int index);
    char* Status_5A0640(int line); // AI debug status line 1..6
    int M_5A5B90();
    void SetState_4AACE0(char st);
    int Resign_5A5890();
    void List_59E740(struct T59E740Item** out, short* count, short kind);   // 0x59E740 tech list
    void List_59E910(struct T59E740Item** out, short* count, short kind);   // 0x59E910 unit list
    void Dump_5A1FC0(void* f, int detail);   // 0x5A1FC0 debug dump
    void Flags_5A2640();          // 0x5A2640 selection class flags
    void SetState_59E1F0(char st);
    void Load_4AB2C0(int fd, int a2, float ver);
    void Load_59D890(int fd, int a2, float ver);
    void LoadObjs_59DB40(int fd);
    void LoadMaster_59DF30(int fd, short i, char kind, int a, int b);
    void LoadRec_4ABBD0(int fd, short i, char kind, int a, int b);
    TB5Obj* Create_59CD30(float x, float y, float z, short id, unsigned char state, float hp);
};
