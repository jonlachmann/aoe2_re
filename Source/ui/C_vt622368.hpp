// C_vt622368 — vtable class 0x622368 (skeleton: Source/skeleton/ui/
// C_vt622368_622368.h holds all slots and lifted methods).
// This TU carries the 5 byte-verified methods. The 0x4ADF90 entry point is an
// original __stdcall out-parameter helper, so it stays a static member.
#pragma once

#include "Function.hpp"
#include "matched_mem.h"
#include "guest_ptr.hpp"

class T5DDB90;
class C_vt622368;
class T4AACE0Group;
class S4AC9Sub {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3(int v);
    char Refresh_5D0700();
};

// Object list at +0x78/+0x7C/+0x80: items[count], each item's +8 is its type
// record; item vtable +0x0C/+0x10/+0x54/+0x58 are the per-type notifiers.
struct S622368Obj;
class S622368Owner;
struct S622368Rec {
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short f16;                    // +0x16
    char pad_18[0x2c - 0x18];
    float r_2C;                   // +0x2C
    char pad_30[0x95 - 0x30];
    unsigned char b95;            // +0x95
    char pad_96;
    unsigned char b97;            // +0x97 class
};
struct S622368Ent {
    char pad_00[4];
    int id_4;                     // +0x04
    S622368Rec* rec_8;            // +0x08 type record (0x4AE030 reads +0x2C)
    S622368Owner* owner_c;        // +0x0C
    char pad_10[0x38 - 0x10];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
};
class S622368ObjVT {
public:
    virtual void V00(); virtual void V04(void* p); virtual void V08(int a, short b);
    virtual void V0C(int a, short b);
    virtual void V10(int a, short b);
    virtual void V14(int stream);
    virtual void V18();
    virtual int V1C(void* owner, int a, int b, int c);
};
class S622368ObjVT2 {
public:
#define V4O(n) virtual void o##n##_0(); virtual void o##n##_1(); virtual void o##n##_2(); virtual void o##n##_3();
    V4O(0) V4O(1) V4O(2) V4O(3) V4O(4) V4O(5) V4O(6)
#undef V4O
    virtual void V70();            // +0x70
    virtual void V74();            // +0x74
#define V4O2(n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3();
    V4O2(30) V4O2(34) V4O2(38) V4O2(42)
#undef V4O2
    virtual void s460(); virtual void s470();
    virtual void VC0(int a6);      // +0xC0
};
class S622368Item {
public:
    virtual void V00(); virtual void V04(); virtual void V08();
    virtual void V0C(int a, short b);
    virtual void V10(int a, short b);
    virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(int a, short b);
    virtual void V54(int a, short b);
    virtual void V58(int a, short b);
    virtual void V5C(); virtual void V60(void* p); virtual void V64(); virtual void V68();
    virtual void V6C(); virtual void V70(); virtual void V74(); virtual void V78();
    virtual void V7C(); virtual void V80(); virtual void V84(); virtual void V88();
    virtual void V8C(); virtual void V90(); virtual void V94(); virtual void V98();
    virtual void V9C(int p, char v);   // +0x9C stance change of one list item
    int id_4;                     // +0x04 object id
    S622368Obj* type_8;           // +0x08
    S622368Owner* owner_c;        // +0x0C (58BA90 cmd 9 notification target)
    char pad_10[0x36 - 0x10];
    unsigned char b36;            // +0x36 update flags of 0x4AE6C0
    unsigned char b37;            // +0x37 clamped stance byte
    char pad_38[0x48 - 0x38];
    unsigned char b48;            // +0x48 entry kind (4ADD70 scans kind 2)
    char pad_49[0x78 - 0x49];
    int linked_78;                // +0x78 linked owner id compared by 4AE6C0
    char pad_7c[0x1ee - 0x7c];
    short notify_1ee;             // +0x1EE pending notify id (58BA90 cmd 9)
};
struct S622368Unit {
    char pad_00[0x38];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
};
class S622368List {
public:
    char pad_00[4];
    S622368Item** items;          // +0x04
    int count;                    // +0x08
    int Add_49A260(void* obj);
    int Remove_49A310(void* obj, int a);
    void SweepDead_49A6A0();
    void M_49A670();
    void Save_49A610(int stream);
    S622368Unit* Find_49A920(int type, float a, float b, int c, int d, int e);
};
// Selection entry at +0x1A8 (4ADEF0): the unit-selection list (max 40).
struct S622368Slot {
    char pad_00[0x20];
    int f20;                      // +0x20
    char pad_24[0x48 - 0x24];
    unsigned char b48;            // +0x48
};
// The +0x8C world.
class S622368WorldSub {
public:
    int Queue_43DA20(int, int, int, int, int, int, int, int, int, int, int, int, int);
    void SendOrder_43D500(int* a0, int a1, int a2, int a3, int a4);
    void SendAddAttribute_43D9A0(int p, int id, float v);
    void SendResign_43DC40(int p, int a, int b);
    void Send0C_43DC80(int p, int a1, int a2, int a3);
    void Send04_43D950(int a0, short a1, int a2, int a3, int a4);
    void Send19_43E320(char p, int a, int b);
    void Send1A_43E360(char p, int a);
    void Send1D_43E400(char p, int a);
    void Send1E_43E440(char p, int a, int b);
    void Send18_43E2E0(char p, int a);
    void SendStance_43DEC0(void* a0, int a1, int a2);
    void SendMove_43D830(void* a0, int a1, int a2, int a3, int a4);
    void SendPatrol_43E0C0(void* a0, int a1, int a2, int a3, int a4);
    void Send16_43E1A0(void* a0, int a1, int a2, int a3);
    void SendFormation_43E240(void* a0, int a1, char a2, int a3);
    void Send1C_43E3A0(char p, int a1, int a2, int a3, int a4, int a5, int a6);
    void SendGuard_43DF60(void* a0, int a1, int a2);
    void SendFollow_43E010(void* a0, int a1, int a2);
    void SendWaypoint_43DCF0(void* a0, int a1, int a2, int a3);
    void SendStop_43D620(void* a0, short a1);
    void Send02_43D6D0(void* a0, int a1, void* a2, int a3, int a4);
};
class S45DB50 { public: void Update_45DB50(); };
struct S622368Map34 { char pad_00[8]; int w_08; int h_0c; };
class S622368Owner { public: char pad_00[0x9c]; int player_id; };
class S622368Act {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(int, int, int, int, int, int, int, int, int, int, int);
};
class S622368Obj2 {
public:
    char pad_00[0xc];
    S622368Owner* owner_c;        // +0x0C
    S622368Act* Act_52BDA0();
};
class S622368World {
public:
    char pad_00[0x10];
    unsigned int time_10;         // +0x10 elapsed time compared to 60000 by 4AACE0
    char pad_14[0x29 - 0x14];
    char b_29;                    // +0x29 (paused settings gate)
    char b_2a;                    // +0x2A (4ACD30 sets 2 on a lost game)
    char pad_2b[0x34 - 0x2b];
    S622368Map34* map_34;         // +0x34
    char pad_38[0x48 - 0x38];
    short player_count;           // +0x48
    char pad_4a[2];
    C_vt622368** players_4c;      // +0x4C, per-player array (5E68E0 / 4ACD30)
    short entry_count_50;         // +0x50
    char pad_52[0x68 - 0x52];
    S622368WorldSub* sub_68;      // +0x68
    char pad_6c[0x7c - 0x6c];
    int* tab_7c;                  // +0x7C
    char pad_80[0xa8 - 0x80];
    float rate_a8;                // +0xA8
    S622368Obj2* Get_5EA420(int id);
    T4AACE0Group* M_5EB0F0(int id);   // 0x5EB0F0 group record by player id
};
class S622368WorldVT {
public:
#define V4_622368(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4_622368(0) V4_622368(1) V4_622368(2) V4_622368(3) V4_622368(4) V4_622368(5)
    V4_622368(6) V4_622368(7) V4_622368(8) V4_622368(9) V4_622368(10) V4_622368(11)
    V4_622368(12) V4_622368(13) V4_622368(14) V4_622368(15) V4_622368(16)
#undef V4_622368
    virtual void v_110();
    virtual void Added_114(void* obj);
    virtual void Removed_118(int id);
};
class S622368Map { public: void Scan_5DD520(void* p); void Save_5DD490(int stream); };
// Fake vtable view for the pointer returned by the +0xC8 slot query.
class S622368Act2 {
public:
    virtual void a000(); virtual void a004(); virtual void a008(); virtual void a00c();
    virtual void a010(); virtual void a014(); virtual void a018(); virtual void a01c();
    virtual void a020(); virtual void a024(); virtual void a028(); virtual void a02c();
    virtual void V30(void* owner);   // +0x30
};
// Fake vtable view for the world sub-object's polymorphic slot calls.
class S622368SubVT {
public:
    virtual void s000(); virtual void s004(); virtual void s008(); virtual void s00c();
    virtual void V10(int player, int a1, int a2, float a3);  // +0x10
};
class S622368View { public: void Poll_48B5B0(); };
// Fake vtable view for the object returned by the world's Get_5EA420.
class S5EA420ObjVT {
public:
#define V4E(n) virtual void e##n##_0(); virtual void e##n##_1(); virtual void e##n##_2(); virtual void e##n##_3();
    V4E(0) V4E(4) V4E(8) V4E(12) V4E(16) V4E(20) V4E(24) V4E(28)
    V4E(32) V4E(36) V4E(40) V4E(44) V4E(48) V4E(52) V4E(56) V4E(60)
    V4E(64) V4E(68) V4E(72) V4E(76) V4E(80) V4E(84) V4E(88) V4E(92)
    V4E(96) V4E(100) V4E(104) V4E(108) V4E(112) V4E(116)
#undef V4E
    virtual void s120(); virtual void s121(); virtual void s122();
    virtual void V1EC(float a0, float a1, float a2);  // +0x1EC
};

// Master-object (unit type) record reached through the +0x74 table.
struct S622368Obj {
    char pad_00[4];
    unsigned char type;           // +0x04
    char pad_05[0x10 - 0x05];
    short s10;                    // +0x10 (4ADD70 class filter)
    short s12;                    // +0x12, base type id
    short s14;                    // +0x14
    short s16;                    // +0x16, class (0..99)
    char pad_18[0x2c - 0x18];
    float r_2C;                   // +0x2C radius scaled by g_61c588 in 4AE030
    char pad_30[0x5a - 0x30];
    unsigned char b5a;            // +0x5A
    char pad_5b[0x95 - 0x5b];
    unsigned char b95;            // +0x95 (4ADD70 tier filter)
    char pad_96;
    char b97;                     // +0x97
    char pad_98[0x180 - 0x98];
    short s180;                   // +0x180
    char pad_182[0x1c6 - 0x182];
    short s1c6;                   // +0x1C6
    char pad_1c8[0x1d0 - 0x1c8];
    short s1d0;                   // +0x1D0
    char pad_1d2[0x1f8 - 0x1d2];
    short s1f8;                   // +0x1F8
};

// engine: RGE_Player (per-player object: attributes, master-object table, object lists, diplomacy, selection, commands)
class C_vt622368 {
public:
    int vt_00;                    // +0x00, vptr (0x622368)
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int total_14;                 // +0x14 cached unit total (0x4AC1B0)
    int total_18;                 // +0x18 cached x1000 position sum (0x4AC1B0)
    int total_1c;                 // +0x1C
    char b20;                     // +0x20 totals valid
    char pad_21_2[0x3];
    int f_24;  // +0x24 aka field_24
    int f_28;  // +0x28 aka field_28
    int field_2c;                 // +0x2C group range (0x43ECC0, vs master r_2C)
    char pad_30[0x34 - 0x30];
    int field_34;                 // +0x34 grouping by distance on (0x43ECC0)
    float field_38;               // +0x38 group distance (0x43ECC0)
    int field_3c;                 // +0x3C height check on (0x43ECC0)
    float field_40[4];            // +0x40
    float field_50[4];            // +0x50
    float field_60[4];            // +0x60
    int obj_count;                // +0x70
    S622368Obj** objs;            // +0x74, 750 type records
    S622368List* list_78;         // +0x78
    S622368List* list_7c;         // +0x7C
    S622368List* list_80;         // +0x80
    void* score_84;               // +0x84, subobject pointer
    T5DDB90* visible_88;            // +0x88 owned 0x38 object (4AE910/4AE920)
    S622368World* world_8c;       // +0x8C
    S45DB50* field_90;            // +0x90 owner object (0x45DB50 Update_45DB50)
    char pad_94[0x98 - 0x94];
    GPTR(char) str_98;            // +0x98 name string read by 4AB560
    int player_id;                // +0x9C
    char f_a0;  // +0xA0 aka b_a0
    char f_a1;  // +0xA1 aka b_a1
    char b_a2;                    // +0xA2 (paused gate of 0x4AE350)
    char b_a3;                    // +0xA3 reset guard of 0x4AAE60
    int attr_count;               // +0xA4
    float* attrs;                 // +0xA8
    char member_ac[0xd4 - 0xac];  // +0xAC
    char* diplomacy;              // +0xD4 per-player stance byte written by 4AD450
    int stance_d8[9];             // +0xD8 per-player stance class 0..4 (4AD450)
    int shared_fc[9];             // +0xFC per player: mutual-ally flag (0x5EA9D0)
    int mask_120;                 // +0x120 1 << (p + 16) per allied player (0x5EA9D0)
    int mask_124;                 // +0x124 1 << p per allied player
    int mask_128;                 // +0x128 1 << p per player reached through an ally
    int via_12c[9];               // +0x12C per player: mask of the allies linking it
    int ally_all_150;             // +0x150 1 = ally with every neutral-to-neutral player
    unsigned char b154;           // +0x154 (per-player valid flag of 4ACD30/4ACC80)
    unsigned char b155;           // +0x155 civ id (string 0x69 in 0x5B0C30)
    char pad_156[0x158 - 0x156];
    int field_158;                // +0x158 (owner table entry)
    int f_15c;  // +0x15C aka field_15c
    int f_160;  // +0x160 aka field_160
    S622368Map* map_164;          // +0x164
    float view_x_168;              // +0x168, current x
    float view_y_16c;              // +0x16C, current y
    short view_170;               // +0x170, start view x (0x4ACA10)
    short view_172;               // +0x172, start view y
    float scroll_dx_174;              // +0x174, delta x
    float scroll_dy_178;              // +0x178, delta y
    float scroll_end_x_17c;              // +0x17C, end x
    float scroll_end_y_180;              // +0x180, end y
    float scroll_start_x_184;              // +0x184, start x
    float scroll_start_y_188;              // +0x188, start y
    float scroll_time_18c;              // +0x18C, duration
    float scroll_elapsed_190;              // +0x190, elapsed
    short field_194[7];           // +0x194, seven -1 sentinels
    int selected_1a4;             // +0x1A4 current selected object (0x4AD680)
    int sel_list_1a8[40];         // +0x1A8 selected objects (max 40)
    int field_248;                // +0x248
    int sel_count_24c;            // +0x24C selection count
    char field_250[0x7f];         // +0x250
    char pad_2cf;
    short type_count_2d0[750];         // +0x2D0, per-type counts (4AEA70)
    short class_count_8ac[100];         // +0x8AC, per-class counts (4AEA70)
    short type_count2_974[750];         // +0x974, per-type counts (4AEB80)
    short class_count2_f50[100];         // +0xF50, per-class counts (4AEB80)
    short field_1018;             // +0x1018
    short field_101a;             // +0x101A
    short field_101c;             // +0x101C
    short field_101e;             // +0x101E
    int f1020;                    // +0x1020
    int f1024;                    // +0x1024
    char f1028;                   // +0x1028
    char pad_1029[0x102c - 0x1029];
    struct EJ_List552* list_102c; // +0x102C build list (0x59FA60 -> 0x590AFF; sim/C_cluster_456360.cpp)
    char pad_1030[0x16c4 - 0x1030];
    char stance_16c4;             // +0x16C4
    char stance_16c5;             // +0x16C5
    char stance_16c6[9];          // +0x16C6 per-player stance byte (5A47A0)
    char pad_16cf[0x1bfc - 0x16cf];
    char f1bfc;                   // +0x1BFC

    void M_4AA5D0(int a, int b, int c);
    void SetState_4AACE0(char a1);        // +0x04 status-change slot
    void M_4AAE60(int a1);
    void M_4AAFC0(int a, int b, int c, int d, int e);
    void Call_4AC9F0(int v);
    unsigned char State_4ACD30();  // 0x4ACD30 state 0 playing / 1 won / 2 lost
    static int __stdcall M_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                  int* p6, int* p7);
    void M_4AE900(int a, int b, int c, int d, int e, int f);
    void NewScore_4AE9A0(int a1, int a2, int a3);
    void NewScore_4AEA10();
    bool Cmd18_4AE6C0(int a1);
    void FreeVisible_4AE920();
    void ResetSelection_4AD530();
    void ResetStance_4AD420(char v);         // player stance reset (58BA90 cmd 5)
    void SetTwo_4ACBA0();               // 58BA90 cmd 8 sync-error path
    void Sub_5A3810(int a, int b);   // 58BA90 cmd 10
    void Reveal_5A3F60();               // 58BA90 cmd 10
    void Count_4AEA70(int id, int delta);
    void Count_4AEB80(int id, int delta);

    int IsEnemy_4AAEA0(int p);
    int IsSelf_4AAEE0(int p);
    int IsAlly_4AAF30(int p);
    int AllAllied_4AAF70();
    int Forward_4AAFD0(int a1, int a2, int a3, int a4, int a5, int a6,
                       int a7, int a8, int a9, int a10, int a11, int a12);
    void Forward_4AB020(int a1, int a2, int a3, int a4, int a5, int a6,
                        int a7, int a8, int a9, int a10, int a11, int a12);
    int M_4AB180(int id);
    int M_4AB200(int v);
    void M_4AB110(int id, unsigned char* p, int n);
    S622368ObjVT2* M_4AB250(int a1, int a2, int a3, short a4, unsigned char a5, int a6);
    void Load_4AB2C0(int fd, int* players, float a3);  // +0x64 load of one player record
    void LoadState_4AB560(int stream);
    void LoadGated_4AB660(int fd, short* players, float a3);  // +0x64 gated load sibling
    unsigned char Totals_4AC180(int* a1, int* a2, int* a3);
    int Recalc_4AC1B0();
    void SetAttr_4AC250(short i, float v);
    void AddAttr_4AC310(short i, float v, int unused);
    void M_4AC420(short i, int v);
    void M_4AC440();
    void M_4AC4B0();
    void Save_4AC4E0(int stream);
    void LoadObjTable_4AC890(int stream);
    void CmdOrder_4AB0B0(int a1, int a2, int a3, int a4);
    void Cmd0C_4AB0E0(int a1, int a2, int a3);
    void Notify_4ACE30(short id, short cls, int a, short b);
    void Notify_4ACFC0(short id, short cls, int a, short b);
    void Notify_4AD150(short id, short cls, int a, short b);
    int M_4AD4F0(int id, int a, int b, int c, int d);
    void M_4AD2E0(short a1, short a2);   // +0xA0 table/list notify
    void SetDiplomacy_4AD450(int p, char v);
    void SelectDrop_4AD8B0(short i);
    void SelectRemove_4AD860(S622368Item* o);
    bool GetSelected_4ADD70(int* outArr, short* outCount, short a3, short a4, short a5,
                  short a6, char a7, char a8);
    void M_4ADEF0();
    int Added_4AE810(void* obj, int a, int b);
    void Removed_4AE880(void* obj, int a, int b, int c);
    bool CmdOrder_4AE1C0(int a1, int a2, int a3, int a4);
    bool CmdStance_4AE410(int a1);
    bool CmdOrder_4AE130(int a1, int a2, int a3);
    bool CmdMove_4ADFB0(int a1, int a2, int a3);
    bool CmdWork_4AE030(int a1, int a2, int a3);
    bool CmdGuard_4AE480(int a1);
    bool CmdFollow_4AE4F0(int a1);
    bool CmdPatrol_4AE560(int a1, int a2, int a3);
    bool Cmd16_4AE5E0(int a1, int a2);
    bool CmdFormation_4AE650(int a1);
    bool Cmd10_4AE390(float a1, float a2, int a3);
    bool CmdStop_4AE200();
    bool CmdCreate_4AE260(int a1, int a2, int a3, int a4);
    bool CmdAddAttr_4AE2B0(int id, float v);
    bool CmdResign_4AE350(int a, int b);
    bool Cmd19_4AE730(int a, int b);
    bool Cmd1E_4AE760(int a, int b);
    bool Cmd1A_4AE790(int a);
    bool Cmd1D_4AE7F0(int a);
    bool Cmd1C_4AE7B0(int a1, int a2, int a3, int a4, int a5, int a6);
    bool M_4AE2F0(int a1, int a2, float a3);
    unsigned Clear_4AED50(unsigned a2);   // 0x4AED50 field_50[a2] = 0 (C_cluster_4ACA10.cpp)
    void Step_4AEE80();           // body in C_cluster_4ACA10.cpp (same object)
    void Set_4ACA10(unsigned short a, unsigned short b);
    void SetPos_4ACA30(float x, float y, int force);
    void SetTab_4ACB40(unsigned char i);
    void SetStance_5A47A0(short p, char v);
    char Can_59F7F0(int id, int a, float f, int b, int c, int d); // 0x59F7F0 can afford `f` of type id
    char Can_59F980(int id, float f, int b);      // 0x59F980 afford, then pay (sim/C_cluster_456360.cpp)
    char Can_59FA60(int id, int a, int b, int c); // 0x59FA60 build-list check (sim/C_cluster_456360.cpp)
    void M_4AC140(int a1);
    void SelectClear_4AD800();
    int SelectGroup_4AD5A0(S622368Item* o, int restart);
    int SelectAdd_4AD680(S622368Item* o, int restart); // 0x4AD680 add one object to the selection
    int SelectGroupId_4ADAD0(char c);
    void SetPct_4AECF0(int i, int v);
    void ScrollTo_4AED80(float x, float y);
    int HasId_4ADB70(short id);
    int HasId16_4ADBC0(short id);
    int HasClass_4ADC10(unsigned char c);
    int Has_4ADC60(S622368Item* o);
    unsigned char CommonClass_4ADCB0();
    unsigned char MinB95_4ADD10();
    void M_4ACB10();
    void ClearSelGroup_4ADF60();
    float Get40_4AEC90(int i);
    float Get50_4AECC0(int i);
    int ViewX_5A5B10();           // body in sim/free_sim.cpp
    int ViewY_5A5B50();
    C_vt622368* D_4AA5E0(int flags);   // 0x4AA5E0 scalar deleting dtor
    int M_4AE910();
    void Inc_4AB240();
    int Reset_4ADF40();           // 0x4ADF40 field_194[0..3] = -1
    int Select_4AD970(int id);    // 0x4AD970 assign a control group
    void LoadObjs_4AB9A0(int fd);
    void LoadRec_4ABBD0(int fd, short i, unsigned char kind, int a, int b);
};

// Own-vtable view for the slot calls (no real vptr in the layout).
class C_vt622368_VT {
public:
    virtual void V00();
    virtual void Del_04(int flags);
    virtual void V08(); virtual void V0C(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1C();
    virtual int IsAlly_20(int p);
#define VS4VT(n) virtual void s##n##0(); virtual void s##n##1(); virtual void s##n##2(); virtual void s##n##3(  \
    int p, int id, int a, int b, int c, float d, float e, float f, float g, int h, int i, int j);
    VS4VT(9) VS4VT(13) VS4VT(17) VS4VT(21) VS4VT(25)
    virtual void s290();
    virtual void V78(short a, int b, int c);      // +0x78 slot 30
    virtual void s292(); virtual void s293();
    VS4VT(33) VS4VT(37)
#undef VS4VT
    virtual void Build_A4(int id, float x, float y, int a, int b);  // +0xA4 (0x5C7740)
    virtual bool GetSelected_A8(void** out0, int* out1, int a2, int a3, int a4, int a5, char a6, int a7);  // +0xA8 (a6 pushed as a byte, 0x5C4C00)
    virtual void s430(); virtual void s440(); virtual void s450();
    virtual void V46();           // +0xB8
    virtual void V47();           // +0xBC
    virtual void s480(); virtual void s490();
    virtual S622368Act2* V50(int a1, int a2, int a3, int a4);  // +0xC8
#define FILLVT(n) virtual void f##n##_();
    FILLVT(51) FILLVT(52) FILLVT(53)
    virtual bool Order_D8(int a, int b);  // +0xD8 -> 0x4AE350
    FILLVT(55) FILLVT(56)
    FILLVT(57) FILLVT(58) FILLVT(59) FILLVT(60) FILLVT(61) FILLVT(62)
    FILLVT(63) FILLVT(64) FILLVT(65) FILLVT(66) FILLVT(67) FILLVT(68)
    FILLVT(69) FILLVT(70) FILLVT(71) FILLVT(72) FILLVT(73) FILLVT(74)
#undef FILLVT
    virtual void slot_075(int a1, int a2, int a3);  // +0x12C -> 0x4AE9A0
};
