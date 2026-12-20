// C_vt622368 — vtable class 0x622368 (skeleton: Source/skeleton/ui/
// C_vt622368_622368.h holds all slots and lifted methods).
// This TU carries the 5 byte-verified methods. The 0x4ADF90 entry point is an
// original __stdcall out-parameter helper, so it stays a static member.
#pragma once

#include "Function.hpp"
#include "matched_mem.h"
#include "guest_ptr.hpp"

class T5DDB90;
class C_vt627094;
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
#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
struct S622368Ent {
    char pad_00[4];
    int id_4;                     // +0x04
    C_vt621200* rec_8;            // +0x08 type record (0x4AE030 reads +0x2C)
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
    virtual C_vt627094* V1C(void* owner, float x, float y, float z);   // master +0x1C: make a unit (0x479210)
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
    virtual void V10(int, int, int, int, float, float, float, float, int, int, int);   // unit AI 0x413350 (a5..a8 float)
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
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
    // Virtual slots, vtable 0x622368 (83; docs/player_vtable.md, Scripts/types/vslots.py --family player).
    // A slot whose base entry is this class's own body is declared under the body's name; shared stubs
    // and other classes' bodies are Slot_<OFF>. TRIBE_Player (C_vt62B5A0) overrides keep their _ADDR names.
    virtual C_vt622368* D_4AA5E0(int flags);                                         // +0x000 (TRIBE 59C5E0 D_59C5E0) 0x4AA5E0 scalar deleting dtor
    virtual void SetState_4AACE0(char a1);                                           // +0x004 (TRIBE 59E1F0 SetState_59E1F0) status change
    virtual void M_4AAE60(int a1);                                                   // +0x008
    virtual void Slot_00C();                                                         // +0x00C 4237A0 Nop_4237A0 (shared stub)
    virtual void Slot_010();                                                         // +0x010 4237A0 Nop_4237A0 (shared stub); TRIBE 5A02F0 MakeAi_5A02F0
    virtual char* Slot_014(int line);                                                // +0x014 5EA410 M_5EA410 (C_vt62D238::M_5EA410); TRIBE 5A0640 Status_5A0640
    virtual int IsEnemy_4AAEA0(int p);                                              // +0x018
    virtual int IsSelf_4AAEE0(int p);                                                // +0x01C
    virtual int IsAlly_4AAF30(int p);                                                // +0x020
    virtual int AllAllied_4AAF70();                                                  // +0x024
    virtual void Slot_028(int a1, int a2);                                           // +0x028 408050 M_408050 (C_pnl_inp::M_408050); TRIBE 5A1370 M_5A1370
    virtual void M_4AAFC0(int a, int b, int c, int d, int e);                        // +0x02C (TRIBE 5A13A0 InitAI_5A13A0)
    virtual int Forward_4AAFD0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12); // +0x030
    virtual void Forward_4AB020(int a1, int a2, int a3, int a4, int a5, float a6, float a7, float a8, float a9, int a10, int a11, int a12); // +0x034
    virtual void Slot_038(int unused);                                               // +0x038 407C50 M_407C50 (shared stub)
    virtual int Slot_03C(int a);                                                     // +0x03C 407C60 M_407C60 (shared stub); TRIBE 5A0EB0 GetSN_5A0EB0
    virtual void CmdOrder_4AB0B0(int a1, int a2, int a3, int a4);                    // +0x040
    virtual void Cmd0C_4AB0E0(int a1, int a2, int a3);                               // +0x044
    virtual void M_4AB110(int id, unsigned char* p, int n);                          // +0x048
    virtual int Slot_04C(int a1, int a2, int a3, int a4, int a5);                    // +0x04C 407C40 Nop_407C40 (C_TribePopUpHelp::Nop_407C40); TRIBE 5A0F30 M_5A0F30
    virtual void Slot_050(int a1, int a2);                                           // +0x050 5E2CC0 M_5E2CC0 (shared stub); TRIBE 5A5C20 M_5A5C20
    virtual int Slot_054(short id);                                                  // +0x054 407C60 M_407C60 (shared stub); TRIBE 5A0270 TotalCost_5A0270
    virtual void M_4AA5D0(int a, int b, int c);                                      // +0x058 (TRIBE 5A2310 AddSN_5A2310)
    virtual S622368ObjVT2* M_4AB250(float a1, float a2, float a3, short a4, unsigned char a5, int a6); // +0x05C (TRIBE 59CD30 Create_59CD30)
    virtual void Slot_060(int fd);                                                   // +0x060 408650 M_408650 (C_vt61CE24::M_408650); TRIBE 59D800 Save_59D800
    virtual void Load_4AB2C0(int fd, int* players, float a3);                        // +0x064 (TRIBE 59D890 Load_59D890) load of one player record
    virtual void LoadState_4AB560(int stream);                                       // +0x068
    virtual void LoadGated_4AB660(int fd, short* players, float a3);                 // +0x06C (TRIBE 59DAC0 M_59DAC0) gated load sibling
    virtual void LoadObjs_4AB9A0(int fd);                                            // +0x070 (TRIBE 59DB40 LoadObjs_59DB40)
    virtual void SetAttr_4AC250(short i, float v);                                   // +0x074 (TRIBE 5A2410 SetAttr_5A2410)
    virtual void AddAttr_4AC310(short i, float v, char unused);                      // +0x078 (TRIBE 5A2480 AddAttr_5A2480)
    virtual void M_4AC440();                                                         // +0x07C (TRIBE 59D370 Update_59D370)
    virtual void M_4AC4B0();                                                         // +0x080 (TRIBE 59D7F0 sub_59D7F0)
    virtual void Save_4AC4E0(int stream);                                            // +0x084 (TRIBE 59CE70 Save_59CE70)
    virtual void LoadObjTable_4AC890(int stream);                                    // +0x088
    virtual void Call_4AC9F0(int v);                                                 // +0x08C
    virtual void Slot_090();                                                         // +0x090 4378C0 M_4378C0 (shared stub); TRIBE 59FD70 Start_59FD70
    virtual void Notify_4ACE30(short id, short cls, int a, short b);                 // +0x094 (TRIBE 5A3400 M_5A3400)
    virtual void Notify_4ACFC0(short id, short cls, int a, short b);                 // +0x098 (TRIBE 5A3480 M_5A3480)
    virtual void Notify_4AD150(short id, short cls, int a, short b);                 // +0x09C (TRIBE 5A3500 M_5A3500)
    virtual void M_4AD2E0(short a1, short a2);                                       // +0x0A0 (TRIBE 5A3580 M_5A3580) table/list notify
    virtual C_vt627094* M_4AD4F0(int id, float x, float y, float z, int d);                     // +0x0A4 (TRIBE 59E600 Make_59E600)
    virtual bool GetSelected_4ADD70(int* outArr, short* outCount, short a3, short a4, short a5, short a6, char a7, char a8); // +0x0A8
    virtual void Slot_0AC();                                                         // +0x0AC 4378C0 M_4378C0 (shared stub); TRIBE 5A2640 Flags_5A2640
    virtual int Slot_0B0(int a1, int a2, int a3, int a4, int a5, int* cursor, int* help); // +0x0B0 4ADF90 M_4ADF90 (static __stdcall M_4ADF90 below: same stack frame, ignores ecx); TRIBE 5A2800 GetHelp_5A2800
    virtual bool CmdMove_4ADFB0(int a1, int a2, int a3);                             // +0x0B4
    virtual bool CmdWork_4AE030(int a1, int a2, int a3);                             // +0x0B8
    virtual bool CmdOrder_4AE130(int a1, int a2, int a3);                            // +0x0BC (TRIBE 59EC80 Build_59EC80)
    virtual bool CmdOrder_4AE1C0(int a1, int a2, int a3, int a4);                    // +0x0C0
    virtual bool CmdStop_4AE200();                                                   // +0x0C4
    virtual bool CmdCreate_4AE260(int a1, int a2, int a3, int a4);                   // +0x0C8
    virtual bool CmdAddAttr_4AE2B0(int id, float v);                                 // +0x0CC
    virtual bool M_4AE2F0(int a1, int a2, float a3);                                 // +0x0D0
    virtual bool Slot_0D4();                                                         // +0x0D4 547EE0 M_547EE0 (C_vt61DA40::M_547EE0)
    virtual bool CmdResign_4AE350(int a, int b);                                     // +0x0D8
    virtual bool Cmd10_4AE390(float a1, float a2, int a3);                           // +0x0DC
    virtual bool CmdStance_4AE410(int a1);                                           // +0x0E0
    virtual bool CmdGuard_4AE480(int a1);                                            // +0x0E4
    virtual bool CmdFollow_4AE4F0(int a1);                                           // +0x0E8
    virtual bool CmdPatrol_4AE560(int a1, int a2, int a3);                           // +0x0EC
    virtual bool Cmd16_4AE5E0(int a1, int a2);                                       // +0x0F0
    virtual bool CmdFormation_4AE650(int a1);                                        // +0x0F4
    virtual bool Cmd18_4AE6C0(int a1);                                               // +0x0F8
    virtual bool Cmd19_4AE730(int a, int b);                                         // +0x0FC
    virtual bool Cmd1A_4AE790(int a);                                                // +0x100
    virtual bool Cmd1E_4AE760(int a, int b);                                         // +0x104
    virtual bool Cmd1C_4AE7B0(int a1, int a2, int a3, int a4, int a5, int a6);       // +0x108
    virtual bool Cmd1D_4AE7F0(int a);                                                // +0x10C
    virtual int Added_4AE810(void* obj, int a, int b);                               // +0x110 (TRIBE 5A0F60 AddObject_5A0F60)
    virtual void Removed_4AE880(void* obj, int a, int b, int c);                     // +0x114 (TRIBE 5A1020 Remove_5A1020)
    virtual void Slot_118();                                                         // +0x118 4378C0 M_4378C0 (shared stub); TRIBE 5A0EE0 Log_5A0EE0
    virtual void M_4AE900(int a, int b, int c, int d, int e, int f);                 // +0x11C (TRIBE 5A19C0 Notify_5A19C0)
    virtual void Slot_120(int a1, int a2);                                           // +0x120 5E2CC0 M_5E2CC0 (shared stub); TRIBE 5A1CF0 M_5A1CF0
    virtual int Slot_124(int a);                                                     // +0x124 407B80 M_407B80 (shared stub); TRIBE 5A1CD0 M_5A1CD0
    virtual void Slot_128(void* f, int detail);                                      // +0x128 5E2CC0 M_5E2CC0 (shared stub); TRIBE 5A1FC0 Dump_5A1FC0
    virtual void NewScore_4AE9A0(int a1, int a2, int a3);                            // +0x12C (TRIBE 5A2340 New84_5A2340)
    virtual void NewScore_4AEA10();                                                  // +0x130 (TRIBE 5A23B0 New84_5A23B0)
    virtual void Slot_134(int a1);                                                   // +0x134 407C50 M_407C50 (shared stub); TRIBE 5A5190 Inc_5A5190
    virtual void Slot_138(int a1);                                                   // +0x138 407C50 M_407C50 (shared stub); TRIBE 5A51E0 Dec_5A51E0
    virtual int Slot_13C(int a);                                                     // +0x13C 407B80 M_407B80 (shared stub)
    virtual void Slot_140(int a1, int a2);                                           // +0x140 5E2CC0 M_5E2CC0 (shared stub)
    virtual int Slot_144(int id);                                                    // +0x144 407B80 M_407B80 (shared stub); TRIBE 5A5230 M_5A5230
    virtual int Slot_148(int id);                                                    // +0x148 407B80 M_407B80 (shared stub); TRIBE 5A5270 M_5A5270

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
    S622368Obj** masters_74;            // +0x74, 750 type records
    S622368List* list_78;         // +0x78
    S622368List* list_7c;         // +0x7C
    S622368List* list_80;         // +0x80
    void* score_84;               // +0x84, subobject pointer
    T5DDB90* visible_88;            // +0x88 owned 0x38 object (4AE910/4AE920)
    C_vt62D238* world_8c;       // +0x8C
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
    class C_vt61E15C* field_158; // +0x158 player colour record (world tab_7c[i], 0x4ACB40; 0x5276E0 reads its +0x10)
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
    // sizeof 0x102C (RGE_Player); TRIBE_Player (C_vt62B5A0) adds +0x102C.. (build list, stances, ...)

    int Get_48F970();                     // 0x48F970 (linker-folded `return field_4`, shared with other classes)
    unsigned char State_4ACD30();  // 0x4ACD30 state 0 playing / 1 won / 2 lost
    static int __stdcall M_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                  int* p6, int* p7);
    void FreeVisible_4AE920();
    void ResetSelection_4AD530();
    void ResetStance_4AD420(char v);         // player stance reset (58BA90 cmd 5)
    void SetTwo_4ACBA0();               // 58BA90 cmd 8 sync-error path
    void Count_4AEA70(int id, int delta);
    void Count_4AEB80(int id, int delta);
    int M_4AB180(int id);
    int M_4AB200(int v);
    unsigned char Totals_4AC180(int* a1, int* a2, int* a3);
    int Recalc_4AC1B0();
    void M_4AC420(short i, int v);
    void SetDiplomacy_4AD450(int p, char v);
    void SelectDrop_4AD8B0(short i);
    void SelectRemove_4AD860(S622368Item* o);
    void M_4ADEF0();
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
    int M_4AE910();
    void Inc_4AB240();
    int Reset_4ADF40();           // 0x4ADF40 field_194[0..3] = -1
    int Select_4AD970(int id);    // 0x4AD970 assign a control group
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
