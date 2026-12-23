// TRIBE_Command — vtable class 0x62AAE0 (skeleton: Source/skeleton/sim/
// C_vt62AAE0_62AAE0.h): the TRIBE command object (base command 0x43Dxxx:
// submit(buf, size, player) 0x43D4A0; +0x04 the game world). 0x58AAA0
// dispatches received packets (0x58AD40 executes kind 0x64); the
// 0x58Dxxx-0x58Exxx methods build packets (kind byte at +0, calloc 0x5F8FF0).
// Guest-layout view.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "guest_ptr.hpp"

// The tribe player as seen from the commands (TRIBE_Player).
class T62AAE0Player { public: void AddCosts_5A3780(PTRINT id, int tech); };
#include "sim/C_vt627428.hpp"   // folded: Unit584F20, T62AAE0Obj, Vt533FF0, T62AAE0XGObj
// +0x220 order pending
class T62AAE0World {
public:
    TRIBE_Building_Object* Get_5EA420(PTRINT id);
    char pad_00[0x4c];
    GPTR(GPTR(T62AAE0Player)) players_4c;  // +0x4C
};

// Command packets.
struct T62AAE0Cmd64 {             // 0x64, 0x10 bytes
    char kind;                    // +0x00
    char pad1[3];
    int id;                       // +0x04
    unsigned char player;         // +0x08
    char pad9;
    short a;                      // +0x0A
    int b;                        // +0x0C
};
struct T62AAE0Cmd66 {             // 0x66, 0x18 + 4*count bytes
    char kind;                    // +0x00
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    char pad3;
    float a5;                     // +0x04
    float a6;                     // +0x08
    short a4;                     // +0x0C
    short pade;
    int a7;                       // +0x10
    char b14;                     // +0x14
    char pad15[3];
    int ids[1];                   // +0x18
};
struct T62AAE0Cmd67 {             // 0x67, 0x10 bytes (sub-kind at +1)
    char kind;                    // +0x00
    char sub;                     // +0x01
    short a;                      // +0x02
    short b;                      // +0x04
    char pad6[2];
    union {
        int i8;                   // +0x08
        float f8;
    };
    short c;                      // +0x0C
    short pade;
};

class T62AAE0XBPlayer;   // view in sim/C_vt62AAE0.cpp
class T62AAE0XBTech;   // view in sim/C_vt62AAE0.cpp
struct T62AAE0XIds;   // packet view in sim/C_vt62AAE0.cpp
class T62AAE0XObj;   // view in sim/C_vt62AAE0.cpp
struct T58B360Cmd;   // command 105 record, view in sim/C_vt62AAE0.cpp
class T58B5F0Player;   // view in sim/C_vt62AAE0.cpp
// engine: TRIBE_Command (packet kinds 100..128)
// vtable 0x62AAE0 (was C_vt62AAE0)
class TRIBE_Command {
public:
    PTRINT vtable_00;   // +0x0
    GPTR(T62AAE0World) world_4;   // +0x04
    GPTR(void) f_8;               // +0x08 (deref)
    char pad_C[0x10];
    int f_1c;  // +0x1C
    int f_20;  // +0x20
    char pad_24[0x259C];
    GPTR(void) f_25c0;            // +0x25C0 (a C_cluster_42A9F0 object); sizeof 0x25C4: new(0x25C4) before the ctor 0x58AA50 in 0x5C8E70

    void Dtor_58AA90();
    void Dispatch_58AAA0(void* c);
    void Target_43E480(int id, int a, float x, float y);
    void DoCreate_58ACE0(struct T62AAE0Cmd04* c);
    void DoTrain_58AD40(T62AAE0Cmd64* c);
    void DoResearch_58AEC0(T62AAE0Cmd64* c);
    void DoBuild_58B050(T62AAE0Cmd66* c);
    void DoGame_58BA90(T62AAE0Cmd67* c);
    class RGE_Action_Object* Find_43A700(int id);
    void Target_43E710(int* ids, int count, int id, float x, float y);
    int Submit_43D4A0(void* p, int size, int player);
    void SendTrain_58D8D0(int player, int id, int a, int b);
    void SendBuild_58DB40(int player, int* ids, int count, int a4, float a5, float a6, int a7);
    void SendAISettings_58E030(short a, unsigned char b, short c);
    TRIBE_Command* D_58AA70(int flags);   // 0x58AA70 scalar deleting dtor
    // packet executors 0x58B870-0x58D8B0 and senders 0x58D950-0x58EA20
    int Place_58B870(class T62AAE0XBPlayer* p, class T62AAE0XBTech* t, int a2, int x, int y, int dx, int dy, int a7, T62AAE0XObj** out);
    void DoExplore_58BA00(T62AAE0XIds* c);
    void DoDelete_58BE60(unsigned char* c);
    void DoAttackGround_58BEA0(unsigned char* c);
    void Do109_58C2F0(unsigned char* c);
    void DoRepair_58C330(unsigned char* c);
    void DoWork_58C3C0(unsigned char* c);
    void Do118_58CB30(unsigned char* c);
    void DoQueue_58CBB0(unsigned char* c);
    void DoUnload_58CC30(unsigned char* c);
    void DoToggleGate_58CF80(unsigned char* c);
    void DoFlare_58D040(unsigned char* c);
    void DoGatherPoint_58D160(unsigned char* c);
    void Do121_58D270(unsigned char* c);
    void DoSell_58D3C0(unsigned char* c);
    void DoDropRelic_58D4E0(unsigned char* c);
    void DoBuy_58D400(unsigned char* c);
    void DoOffMapTrade_58D440(unsigned char* c);
    void DoTransform_58D470(unsigned char* c);
    void Do117_58C420(unsigned char* c);
    void DoTownBell_58D850(unsigned char* c);
    void DoBackToWork_58D8B0(unsigned char* c);
    void SendResearch_58D950(T62AAE0XObj* o, PTRINT a);
    void SendResearch_58D9D0(int player, int id, int a, int b);
    void SendBuild_58DA50(T62AAE0XObj** objs, short n, int a, int b, int c, char d);
    void SendWall_58DBF0(T62AAE0XObj** objs, short n, short a, int b, int c, int d, int e);
    void SendWall_58DD40(int player, int* ids, int n, short a, int b, int c, int d, int e, int f);
    void Send103Sub5_58DE30(short a, unsigned char b);
    void SendStance_58DE90(short a, short b, short c);
    void Send103Sub9_58DF00(short a, unsigned char b);
    void SendSpeed_58DF50(int a);
    void Send103Sub4_58DF90(short a);
    void SendSpies_58DFD0(short a);
    void SendTribute_58E1E0(int a, unsigned char b, unsigned char c, float d, float e);
    void SendDelete_58E080(T62AAE0XObj* o);
    void SendAttackGround_58E0E0(T62AAE0XObj** objs, short n, int a, int b);
    void Send103Sub6_58E1A0(short a, short b);
    void Send109_58E230(T62AAE0XObj** objs, short n, int a);
    void Send109_58E2E0(int a, int player, int b);
    void SendRepair_58E330(T62AAE0XObj** objs, short n, T62AAE0XObj* o);
    void SendWork_58E3E0(T62AAE0XObj** objs, short n, T62AAE0XObj* o, char c);
    void SendUnitOrder_58E4A0(T62AAE0XObj** objs, short n, char a, char b, T62AAE0XObj* o, int c, int d, int e);
    void M_58E590(T62AAE0XObj* o, short a, short b);
    void SendUnload_58E5E0(T62AAE0XObj** objs, short n, int a, int b, char c, PTRINT d);
    void SendToggleGate_58E6A0(int id);
    void SendFlare_58E700(unsigned char player, unsigned char snd, int id, float x, float y);
    void SendGatherPoint_58E7D0(T62AAE0XObj** objs, short n, int id, int a, int b);
    void SendGatherPoint_58E7D0_alias(T62AAE0XObj** objs, short n, int id, float x, float y);  // 0x58E7D0, floats passed
    void SendUnload_58E5E0_alias(T62AAE0XObj** objs, short n, float x, float y, char c, int d);  // 0x58E5E0, floats passed
    void SendFlare_58E700_alias(short player, unsigned char snd, int id, float x, float y);  // 0x58E700, player passed as a word
    void Send121_58E8B0(int id);
    void SendSell_58E910(unsigned char a, unsigned char b, int c);
    void SendBuy_58E950(unsigned char a, unsigned char b, int c);
    void M_58E990(T62AAE0XObj* o);
    void SendTownBell_58E9D0(T62AAE0XObj* o, char c);
    void SendBackToWork_58EA20(T62AAE0XObj* o);
    TRIBE_Command* Init_58AA50(PTRINT a1, PTRINT a2);
    void DoWall_58B360(T58B360Cmd* c);   // 0x58B360 command 105: build a line of walls
    void Line_58B5F0(T58B5F0Player* p, T62AAE0XBTech* t, int a2, int x0, int y0, int x1, int y1,
                     T62AAE0XObj** out);   // 0x58B5F0
};
