// RGE_Command — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours).
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt61E8A0.hpp"
#include "matched_mem.h"
#include <stdlib.h>
#include "sim/C_vt62C1E0.hpp"
#include "game/C_cluster_423AC0.hpp"

// Scalar deleting destructor wrappers.

// 0x43A380 — constructor (vtable 0x61E8A0): world (+0x04) and comm object
// (+0x25C0), no last command, cleared state (0x43A420) and order batch
// (0x43A440), no cached target (+0x14/+0x18 = -1).
extern char g_vt_61E8A0;

// 0x43A410 — set the comm object pointer (+0x25C0, RGE_Command::comm_25c0).
#include "game/T43A410.hpp"
#include "crt/win32_imports.hpp"

// 0x43A420 — clear +0x28/+0x2C and the 9 per-player bytes at +0xD0. The tail
// clear is an inlined memset intrinsic (own zero register, not CSE'd with
// the +0x28/+0x2C zero).
struct T43A420Tail {
    int field_0;
    int field_4;
    unsigned char field_8;
};

// The RGE command object (vtable 0x61E8A0): queues outgoing player commands,
// suppresses repeats within 500 ms and batches identical unit orders.
extern int g_665638;              // batch flush in progress

class TCmdComm {                  // the comm object at +0x25C0
public:
    void Send_426600(unsigned char* cmd, int size, int flag);
    int CheckSettings_426420();               // next received command (0 = none)
    int GetMe_42D470();             // own player id
    char pad_00[0x1610];
    TCommandLog* cmdLog_1610; // +0x1610 command log recorder
};

class TCmdPlayer;
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#include "app/C_vt61D890.hpp"   // unit AI (0x52BDA0): V_10 order, 0x412BD0.., flag_190
struct TCmdObj {
    virtual void V_000();
    virtual void V_004();
    virtual void V_008();
    virtual void V_00C();
    virtual void V_010();
    virtual void V_014();
    virtual void V_018();
    virtual void V_01C();
    virtual void V_020();
    virtual void V_024();
    virtual void V_028();
    virtual void V_02C();
    virtual void V_030();
    virtual void V_034();
    virtual void V_038();
    virtual void V_03C();
    virtual void V_040();
    virtual void V_044();
    virtual void V_048();
    virtual void V_04C();
    virtual void V_050();
    virtual void V_054();
    virtual void V_058();
    virtual void V_05C();
    virtual void V_060();
    virtual void V_064();
    virtual void V_068();
    virtual void V_06C();
    virtual void V_070();
    virtual void V_074();
    virtual void V_078();
    virtual void V_07C();
    virtual void V_080();
    virtual void V_084();
    virtual void V_088();
    virtual void V_08C();
    virtual void V_090();
    virtual void V_094();
    virtual void V_098();
    virtual void V_09C();
    virtual void Order_0A0(void* target, float x, float y, float a4);  // +0xA0
    virtual void V_0A4();
    virtual char Move_0A8(void* target, float x, float y, int a4);
    virtual void Move_0AC(void* target, int a2, int a3, int a4);
    virtual void V_0B0();
    virtual void V_0B4();
    virtual void V_0B8();
    virtual void V_0BC();
    virtual void V_0C0();
    virtual void V_0C4();
    virtual void V_0C8();
    virtual void V_0CC();
    virtual void V_0D0();
    virtual void V_0D4();
    virtual void V_0D8();
    virtual void V_0DC();
    virtual void V_0E0();
    virtual void V_0E4();
    virtual void V_0E8();
    virtual void V_0EC();
    virtual void V_0F0();
    virtual void V_0F4();
    virtual void V_0F8();
    virtual void V_0FC();
    virtual void V_100();
    virtual void V_104();
    virtual void V_108();
    virtual void V_10C();
    virtual void V_110();
    virtual void V_114();
    virtual void V_118();
    virtual void V_11C();
    virtual void V_120();
    virtual void V_124();
    virtual float GetF_128();
    virtual void V_12C(); virtual void V_130(); virtual void V_134(); virtual void V_138();
    virtual void V_13C(); virtual void V_140(); virtual void V_144();
    virtual void SetF_148(int v);
    virtual void V_14C(); virtual void V_150(); virtual void V_154(); virtual void V_158();
    virtual void V_15C(); virtual void V_160(); virtual void V_164(); virtual void V_168();
    virtual void V_16C(); virtual void V_170(); virtual void V_174(); virtual void V_178();
    virtual void MoveTo_17C(float x, float y, float z, int a4, int a5, int a6);
    virtual void V_180(); virtual void V_184(); virtual void V_188();
    virtual void V_18C(); virtual void V_190(); virtual void V_194(); virtual void V_198();
    virtual void V_19C(); virtual void V_1A0(); virtual void V_1A4(); virtual void V_1A8();
    virtual void V_1AC(); virtual void V_1B0(); virtual void V_1B4(); virtual void V_1B8();
    virtual void V_1BC(); virtual void V_1C0(); virtual void V_1C4(); virtual void V_1C8();
    virtual void V_1CC(); virtual void V_1D0(); virtual void V_1D4(); virtual void V_1D8();
    virtual void V_1DC(); virtual void V_1E0(); virtual void V_1E4(); virtual void V_1E8();
    virtual void AddWaypoint_1EC(float x, float y, float z);
    virtual void ClearWaypoints_1F0(); virtual void V_1F4(); virtual void V_1F8();
    virtual void V_1FC(); virtual void V_200(); virtual void V_204(); virtual void V_208();
    virtual void V_20C(); virtual void V_210(); virtual void V_214(); virtual void V_218();
    virtual void V_21C(); virtual void V_220(); virtual void V_224(); virtual void V_228();
    virtual void V_22C(); virtual void V_230(); virtual void V_234(); virtual void V_238();
    virtual void V_23C(); virtual void V_240(); virtual void V_244(); virtual void V_248();
    virtual void V_24C(); virtual void V_250(); virtual void V_254();
    virtual void Release_258();       // +0x258
    void M_52C120();
    void Link_52C080(int id);
    UnitAIModule* Act_52BDA0();
    int id_04;                    // +0x04
    RGE_Master_Action_Object* type_08;         // +0x08
    RGE_Player* owner_0c;       // +0x0C
    char pad_10[0x36 - 0x10];
    unsigned char b36;            // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x78 - 0x44];
    int group_78;                 // +0x78 unit group id (-1 = none)
};
class TCmdGroup {                 // unit group (world 0x5EB0F0)
public:
    virtual void V_00(); virtual float* Pos_04(); virtual void V_08(); virtual void V_0C();
    virtual void V_10(); virtual void V_14(); virtual void V_18(); virtual void V_1C();
    virtual void V_20(); virtual void V_24(); virtual void V_28(); virtual void V_2C();
    virtual void V_30(); virtual void V_34(); virtual void V_38(); virtual void V_3C();
    virtual void V_40(); virtual void V_44(); virtual void V_48(); virtual void V_4C();
    virtual void V_50(); virtual void V_54(); virtual void V_58(); virtual void V_5C();
    virtual void V_60(); virtual void V_64(); virtual void V_68(); virtual void V_6C();
    virtual void V_70(); virtual void V_74(); virtual void V_78(); virtual void V_7C();
    virtual void V_80(); virtual void V_84(); virtual void V_88(); virtual void V_8C();
    virtual void V_90();
    virtual int Reset_94(int a);
    void Add_46BCE0(int id, int a2);
    void Refresh_46CE10(int a);
    void GoNearest_46D390();
    void Order_46DCE0(void* target, int a2, int a3);
    void Order_46DEF0(void* target, float x, float y, int a4, int a5);
    void Link_46B1B0(int* ids, int n);
    void Remove_46BE70(int id);
    void Reset_46E290();
    char pad_04[0xc4 - 0x4];
    int id_c4;                    // +0xC4
    int field_c8;                 // +0xC8
    int count_d0_pad;             // +0xCC
    int count_d0;                 // +0xD0
    char pad_d4[0xe0 - 0xd4];
    int stamp_e0;                 // +0xE0
    char pad_e4[0xf4 - 0xe4];
    int field_f4;                 // +0xF4
    void SetStance_46AE50(int mode);
    void AdoptStance_46C910(int a);
    void AddWaypoint_46E1B0(float x, float y);
    void Regroup_46E470();
    void DropTarget_46E620(float a);
};
#include "game/C_cluster_43EB70.hpp"   // T43EB70 unit-grouping helper, T6670AC
extern T43EB70 g_665660;          // unit grouping helper
extern T6670AC g_6670ac;
extern int g_669554;              // group order stamp
class TCmdPlayer {                // player object (selection / view)
public:
    virtual void V_000();
    virtual void V_004();
    virtual void V_008();
    virtual void V_00C();
    virtual void V_010();
    virtual void V_014();
    virtual void V_018();
    virtual void V_01C();
    virtual void V_020();
    virtual void V_024();
    virtual void V_028();
    virtual void V_02C();
    virtual void V_030();
    virtual void Order_34(int a1, int unit, int order, int target, int a5,
                          float f14, float f18, float f1c, float f20,
                          int a10, int a11, int a12);
    virtual void V_038(); virtual void V_03C(); virtual void V_040(); virtual void V_044();
    virtual void V_048(); virtual void V_04C(); virtual void V_050(); virtual void V_054();
    virtual void V_058(); virtual void V_05C(); virtual void V_060(); virtual void V_064();
    virtual void V_068(); virtual void V_06C(); virtual void V_070(); virtual void V_074();
    virtual void Slot_078(short a1, int a2, int a3);  // +0x78
    char pad_04[0x24 - 0x4];
    int f24;                      // +0x24
    int f28;                      // +0x28
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    int f34;                      // +0x34
    float f38;                    // +0x38
    int f3c;                      // +0x3C
    char pad_40[0x168 - 0x40];
    // Inline setter (0x43D210): the argument loads happen before the stores.
    void Set_24(int a, int b, int c, int d, float f, int e)
    {
        f24 = a; f38 = f; f28 = b; f2c = c; f30 = d; f3c = e;
    }
    float view_x_168;             // +0x168
    float view_y_16c;             // +0x16C
    void ClearSel_4AD800();
    void AddSel_4AD5A0(TCmdObj* o, int flag);
    void Scroll_4AED80(float x, float y);
    void Jump_4ACA30(float x, float y, int a3);
};
#include "ui/C_vt6213C0.hpp"   // folded: TCmdMap
#include "engine-late/C_vt62D238.hpp"   // folded: TCmdWorld
class TCmdSnd {
public:
    void Play_5E2760(int id, float x, float y, int a4, int a5, int a6);
    void Ping_5D3AA0(int id, int a2, int a3, int a4);
};

struct TCmd02 {                   // kind 2 command: header + unit ids
    unsigned char kind_00;        // +0x00 = 2
    char pad_01[3];
    int a_04;                     // +0x04
    unsigned char count_08;       // +0x08
    char pad_09[3];
    int a_0c;                     // +0x0C
    int a_10;                     // +0x10
    int ids_14[1];                // +0x14
};

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
extern void __cdecl sub_4BE980(int fd, void* buf, int n);    // read
extern float g_6611fc;                                       // save-file version

// 0x43A580 — selection memory for unit commands: when the selection repeats
// the remembered one (+0x28 count, +0x30 ids, +0x2C sent) the ids are left
// out (*count = 0xFF, 0 bytes); else remember it. Returns the id bytes.
#include "app/S48F970Get.hpp"

#include "ui/C_scr_game.hpp"
#ifndef MATCHED_NATIVE
// 0x43A750 — slot +0x0C: execute one received command by its kind byte
// (0x00..0x1F); kind 0x1B is chat: a cheat/message line goes to the world
// (+0xF0); outside single player (or with the +0xA2 player type) a plain
// chat line only reseeds rand.
#include "game/C_global_66451C.hpp"
class TSelf43A750 {
public:
    virtual void Cmd_00(unsigned char* cmd);
    virtual void Cmd_04(unsigned char* cmd);
};
#endif

struct TCmdPlayerSet {            // player settings command (0x43D210)
    unsigned char kind_00;
    unsigned char player_01;      // +0x01
    char pad_02[2];
    int a_04;                     // +0x04 -> player +0x24
    int a_08;                     // +0x08 -> player +0x28
    int a_0c;                     // +0x0C -> player +0x2C
    int a_10;                     // +0x10 -> player +0x30
    float f_14;                   // +0x14 -> player +0x38
    unsigned char b_18;           // +0x18 -> player +0x3C
};

// Command layout compared by 0x43D310 (kinds 0/2/3: target, count, point, ids).
struct TCmdSame {
    unsigned char kind_00;
    char pad_01[3];
    int a_04;
    unsigned char count_08;
    char pad_09[3];
    float x_0c;
    float y_10;
    int ids_14[1];
};

// 0x43D500 — send a kind-0 (unit order on target) command; the ids are
// left out when 0x43A580 says the selection repeats.
struct TCmd00 {
    unsigned char kind_00;        // +0x00
    unsigned char own_01;         // +0x01
    char pad_02[2];
    int a_04;                     // +0x04 target
    unsigned char count_08;       // +0x08
    char pad_09[3];
    int a_0c;                     // +0x0C
    int a_10;                     // +0x10
    int ids_14[1];                // +0x14
};

struct TCmd03 {
    unsigned char kind_00;        // +0x00 = 3
    unsigned char own_01;         // +0x01 player
    char pad_02[2];
    int target_04;                // +0x04
    unsigned char count_08;       // +0x08
    char pad_09[3];
    float x_0c;                   // +0x0C
    float y_10;                   // +0x10
    int ids_14[1];                // +0x14
};

// 0x43B200 — execute a kind-2 group order: target the list, split it into
// groups (0x665660), reuse or create a world unit group per split, hand each
// the order (0x46DCE0), cross-link the touched groups, then link and order
// every grouped unit individually.

// 0x43BDF0 — execute a (possibly merged) kind-10 unit order: for every unit,
// refresh the +0x20 value for orders 0x2BC/0x2D9, re-target (orders
// 0x2C1/0x2C2 at most once a minute), then hand it to the issuing player's
// slot +0x34.
#ifndef MATCHED_NATIVE
#include "app/S48F970Get.hpp"   // 0x48F970 return +4

// 0x43BCA0 — player command: forwarded to the player's slot +0x78 when the
// player's 0x48F970 flag or the game's +0x9AE/+0x9B4 option is set.
// 0x43BC60 — player cmd[4] runs its slot +0xA4 with the command's fields.
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
class TPl43BC60 {
public:
    V4_43BC60(0) V4_43BC60(1) V4_43BC60(2) V4_43BC60(3) V4_43BC60(4) V4_43BC60(5) V4_43BC60(6)
    V4_43BC60(7) V4_43BC60(8) V4_43BC60(9)
    virtual void V_A0();
    virtual void Slot_A4(int a1, int a2, int a3, int a4, int a5);  // +0xA4
};
struct TCmd43BC60 {
    unsigned char kind_00;
    char pad_01;
    short w_02;
    unsigned char player_04;
    char pad_05[3];
    int a_08;
    int a_0c;
    int a_10;
};

// 0x43BD10 — tribute: when player cmd[1] has amount *(cmd+4) of resource
// cmd[3], move it to player cmd[2], notify the game (slot +0x40) and log it
// on the receiver (slot +0x11C).
class TPl43BD10 {
public:
    V4_43BC60(0) V4_43BC60(1) V4_43BC60(2) V4_43BC60(3) V4_43BC60(4) V4_43BC60(5) V4_43BC60(6)
    virtual void V_70();
    virtual void V_74();
    virtual void Add_78(short res, float amount, int a3);  // +0x78
    virtual void V_7C();
    V4_43BC60(8) V4_43BC60(9) V4_43BC60(10) V4_43BC60(11) V4_43BC60(12) V4_43BC60(13)
    V4_43BC60(14) V4_43BC60(15) V4_43BC60(16)
    virtual void V_110(); virtual void V_114(); virtual void V_118();
    virtual void Notify_11C(int from, int to, int id, int res, int amount, int a6);  // +0x11C
    char pad_04[0xa8 - 4];
    float* attr_a8;               // +0xA8 resources
};
struct TCmd43BD10 {
    unsigned char kind_00;
    unsigned char from_01;
    unsigned char to_02;
    unsigned char res_03;
    float amount_04;
};

struct TCmdOrder {                // unit order command (0x43BF40)
    unsigned char kind_00;        // +0x00
    unsigned char player_01;      // +0x01
    unsigned char b02;            // +0x02
    unsigned char count_03;       // +0x03
    short order_04;               // +0x04
    unsigned char b06;            // +0x06
    char pad_07;
    int target_08;                // +0x08
    unsigned char b0c;            // +0x0C
    char pad_0d[3];
    float x_10;                   // +0x10 (-1 = unit's own)
    float y_14;                   // +0x14
    float z_18;                   // +0x18
    float f1c;                    // +0x1C
    unsigned char b20;            // +0x20
    unsigned char b21;            // +0x21
    char pad_22[2];
    int ids_24[1];                // +0x24
};

// 0x43C050 — player cmd[2] is ready: on the host (0x4217C0) the own player
// re-enables (0x421C70/0x421C90) and refreshes the two views; when every
// player of team cmd[1] is ready, the team's player runs slot +0x08 with
// cmd[3], else the game is notified (9).
class TView43C050 { public: virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C(); virtual void Refresh_20(int a); };
class TPl43C050 { public: virtual void V00(); virtual void V04(); virtual void Slot_08(int a); };

// 0x43C160 — when unit *(cmd+4) exists, player cmd[1] runs slot +0x48 with
// it, the cmd[8]-byte payload at cmd+9.
class TPl43C160 { public: virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C(); virtual void V20();
    virtual void V24(); virtual void V28(); virtual void V2C(); virtual void V30(); virtual void V34();
    virtual void V38(); virtual void V3C(); virtual void V40(); virtual void V44();
    virtual void Slot_48(int id, unsigned char* data, int n); };

struct TCmdPatrol {               // patrol order command (0x43C9B0)
    unsigned char kind_00;        // +0x00
    unsigned char count_01;       // +0x01 units
    unsigned char points_02;      // +0x02 waypoints (max 10)
    char pad_03;
    float xs_04[10];              // +0x04
    float ys_2c[10];              // +0x2C
    int ids_54[1];                // +0x54
};

struct TCmdPoint {                // point order command (0x43CE30)
    unsigned char kind_00;        // +0x00
    unsigned char count_01;       // +0x01
    char pad_02[2];
    float x_04;                   // +0x04
    float y_08;                   // +0x08
    int ids_0c[1];                // +0x0C
};

#endif

struct TCmd04 {
    unsigned char kind_00;
    char pad_01;
    short w_02;
    unsigned char b_04;
    char pad_05[3];
    int a_08;
    int a_0c;
    int a_10;
};

struct TCmdPt3 { unsigned char x, y, z; };
struct TCmd0C {
    unsigned char kind_00;
    unsigned char b_01;
    char pad_02[2];
    int a_04;
    unsigned char n_08;
    TCmdPt3 pts_09[5];
};

// 0x43DCF0 — send a kind-0x10 command: 5-byte header, then the ids
// (left out when 0x43A580 says the selection repeats).
struct TCmd10 {
    unsigned char kind_00;
    unsigned char own_01;
    unsigned char count_02;
    unsigned char a_03;
    unsigned char a_04;
    int ids_05[1];
};

// 0x43E480 — target an object: (-1,-1) re-targets the cached one at most every
// 2.5 s; another target within 400 ms only counts for the settings' player.
// Selects it for the local player, plays the target cue (sound 0xB91 at x,y
// or a minimap ping on id2) and scrolls the view there when it is off-centre.
// WIP: register allocation only — the second +0x534 check loads comm before
// world (edx/ecx/eax), and the x/y copies + final pushes use eax/ecx/edx where
// ours shifts by one register. Tried operand order, settings/comm/world locals,
// reassigning ps, early-return scroll form, abs on locals, x/y copy order.

#undef V4_43BC60

MATCH_FUNC(0x43A380)
RGE_Command* RGE_Command::Init_43A380(RGE_Game_World* world, TCmdComm* comm)
{
    world_04 = world;
    comm_25c0 = comm;
    *(void**)this = &g_vt_61E8A0;   // vptr
    last_08 = 0;
    last_size_0c = 0;
    Init_43A420();
    ResetBatch_43A440();
    time_1c = 0;
    target_14 = -1;
    target_18 = -1;
    time_20 = 0;
    time_24 = 0;
    return this;
}

MATCH_FUNC(0x43A3D0)
RGE_Command* RGE_Command::D_43A3D0(int flags)
{
    Dtor_43A3F0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x43A3F0)
void RGE_Command::Dtor_43A3F0()
{
    *(void**)this = &g_vt_61E8A0;   // vptr
    world_04 = 0;
    comm_25c0 = 0;
    if (last_08)
        free_5F90B0(last_08);
}

MATCH_FUNC(0x43A410)
void T43A410::SetComm_43A410(int v)
{
    comm_25c0 = v;
}

#pragma intrinsic(memset)
MATCH_FUNC(0x43A420)
int RGE_Command::Init_43A420()
{
    w_28 = 0;
    i_2c = 0;
    T43A420Tail* t = (T43A420Tail*)b_d0;
    return (int)memset(t, 0, 9);
}
#pragma function(memset)
#pragma function(memset)

// 0x43A440 — empty the order batch (+0x25BC = 0).
MATCH_FUNC(0x43A440)
void RGE_Command::ResetBatch_43A440()
{
    batch_count_25bc = 0;
}

// 0x43A450 — write the +0x28..+0x67C block (short, int, 40 ints, then per
// player a byte and 40 ints).
MATCH_FUNC(0x43A450)
void RGE_Command::Save_43A450(int fd)
{
    sub_4BEBD0(fd, &w_28, 2);
    sub_4BEBD0(fd, &i_2c, 4);
    int i;
    for (i = 0; i < 40; i++)
        sub_4BEBD0(fd, &a_30[i], 4);
    for (int p = 0; p < 9; p++)
    {
        sub_4BEBD0(fd, &b_d0[p], 1);
        for (i = 0; i < 40; i++)
            sub_4BEBD0(fd, &a_dc[p][i], 4);
    }
}

// 0x43A4E0 — read the block written by 0x43A450 (+0x2C only from save
// version 11.39 on).
MATCH_FUNC(0x43A4E0)
void RGE_Command::Load_43A4E0(int fd)
{
    sub_4BE980(fd, &w_28, 2);
    if (g_6611fc >= 11.39f)
        sub_4BE980(fd, &i_2c, 4);
    int i;
    for (i = 0; i < 40; i++)
        sub_4BE980(fd, &a_30[i], 4);
    for (int p = 0; p < 9; p++)
    {
        sub_4BE980(fd, &b_d0[p], 1);
        for (i = 0; i < 40; i++)
            sub_4BE980(fd, &a_dc[p][i], 4);
    }
}

MATCH_FUNC(0x43A580)
int RGE_Command::Remember_43A580(TCmdObj** units, short n, unsigned char* count)
{
    int i;
    if (*count > 0 && units[0] && units[0]->owner_0c->Get_48F970()) {
        *count = (unsigned char)n;
        return n * 4;
    }
    if (w_28 > 0 && i_2c) {
        if (n == w_28) {
            for (i = 0; i < n; i++) {
                int id = -1;
                if (units[i])
                    id = units[i]->id_04;
                if (id != a_30[i])
                    goto store;
            }
            *count = 0xff;
            return 0;
        }
    }
store:
    w_28 = n;
    i_2c = 0;
    for (i = 0; i < n; i++) {
        int id = -1;
        if (units[i])
            id = units[i]->id_04;
        a_30[i] = id;
    }
    *count = (unsigned char)n;
    return n * 4;
}

// 0x43A660 — per-player unit list memory: count 0xFF recalls the list kept
// for player p (+0xD0 count, +0xDC ids); otherwise store the list at
// base+off and return it.
MATCH_FUNC(0x43A660)
int* RGE_Command::Ids_43A660(unsigned char p, unsigned char* count, unsigned char* base, int off)
{
    if (p == 0 || p >= 9)
        return (int*)(base + off);
    if (*count == 0xff) {
        *count = b_d0[p];
        return a_dc[p];
    }
    b_d0[p] = *count;
    int* src = (int*)(base + off);
    for (int i = 0; i < *count; i++)
        a_dc[p][i] = src[i];
    return src;
}

// 0x43A700 — world object by id (-1 = none).
MATCH_FUNC(0x43A700)
void* RGE_Command::Get_43A700(int id)
{
    if (id == -1)
        return 0;
    return world_04->GetObject_5EA420(id);
}

// 0x43A720 — hand every received command to slot +0x0C.
MATCH_FUNC(0x43A720)
void RGE_Command::Poll_43A720()
{
    if (comm_25c0 == 0)
        return;
    int cmd;
    while ((cmd = comm_25c0->CheckSettings_426420()) != 0)
        Handle_0C(cmd);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43A750)
void RGE_Command::DoCommand_43A750(unsigned char* cmd)
{
    switch (cmd[0]) {
    case 27:
        if (comm_25c0->cmdLog_1610->playing_4 > 0 || g_game_6645c4->CurrentPlayer_41F840()->field_a2) {
            if (!cmd[1])
                srand_5FCA3B(rand_5FCA45());
            break;
        }
        if (!cmd[1]) {
            if (((TCommunications_Handler*)comm_25c0)->IsHost_42D490() && !cmd[1])
                ((TCommunications_Handler*)comm_25c0)->M_4256A0(0);
            char text[0x104];
            strcpy(text, (char*)cmd + 3);
            int ok = world_04->Save_0f0(text, 2, 0);
            ((TCommunications_Handler*)comm_25c0)->SetSaveChecksums_4329C0(*(int*)(cmd + 0x108));
            if (ok) {
                ((TCommunications_Handler*)comm_25c0)->SaveMultiplayerGameHeader_4322F0(text, 1);
                break;
            }
            ((TCommunications_Handler*)comm_25c0)->SaveMultiplayerGameHeader_4322F0(0, 1);
            TRIBE_Screen_Game* scr = g_game_6645c4->screen_game_149c;
            if (scr)
                scr->Sound_4DCB10(g_game_6645c4->GetStringStatic_020(0x2331), 0);
        } else
            ((TCommunications_Handler*)comm_25c0)->CloseGameScreens_431DA0((int)(cmd + 3), *(int*)(cmd + 0x108), cmd[2]);
        break;
    case 0:
        DoOrder_43AB50(cmd);
        break;
    case 1:
        DoStop_43B150(cmd);
        break;
    case 2:
        Group_43B200((TCmd02*)cmd);
        break;
    case 3:
        DoMove_43B4A0((TCmd03*)cmd);
        break;
    case 4:
        ((TSelf43A750*)this)->Cmd_00(cmd);
        break;
    case 5:
        DoAddAttribute_43BCA0(cmd);
        break;
    case 7:
        ((TSelf43A750*)this)->Cmd_04(cmd);
        break;
    case 10:
        Exec_43BDF0((TCmdBatchEntry*)cmd);
        break;
    case 17:
        Cmd_43BF40((TCmdOrder*)cmd);
        break;
    case 11:
        DoResign_43C050(cmd);
        break;
    case 12:
        Cmd_43C160(cmd);
        break;
    case 16:
        DoWaypoint_43C1A0(cmd);
        break;
    case 31:
        Cmd_43C410(cmd);
        break;
    case 18:
        DoStance_43C6E0(cmd);
        break;
    case 19:
        DoGuard_43C7E0(cmd);
        break;
    case 20:
        DoFollow_43C8C0(cmd);
        break;
    case 21:
        DoPatrol_43C9B0(cmd);
        break;
    case 22:
        Cmd_43CE30((TCmdPoint*)cmd);
        break;
    case 23:
        DoFormation_43CEC0(cmd);
        break;
    case 24:
        Cmd_43D180(cmd);
        break;
    case 25:
        Cmd_43D1C0(cmd);
        break;
    case 26:
        Cmd_43D1F0(cmd);
        break;
    case 28:
        Cmd_43D210((TCmdPlayerSet*)cmd);
        break;
    case 29:
        Cmd_43D2A0(cmd);
        break;
    case 30:
        Cmd_43D2D0(cmd);
        break;
    }
}
#endif

// 0x43AB50 — execute a kind-0 order command (TCmd03 layout): recall the id
// list, target it (0x43E710), split it into groups (0x665660) and give each
// world group the order (0x46DCE0), cross-link the touched groups, then
// release every unit from its old group and order it (slot +0xA0). A compact
// set (at most 8 tiles either way) keeps each mobile unit's offset from the
// centre, clamped to the map; otherwise all units get the command point.
MATCH_FUNC(0x43AB50)
void RGE_Command::DoOrder_43AB50(unsigned char* p)
{
    TCmd03* cmd = (TCmd03*)p;
    int* ids = Ids_43A660(cmd->own_01, &cmd->count_08, (unsigned char*)cmd, 0x14);
    int n = cmd->count_08;
    TCmdObj* target = (TCmdObj*)Get_43A700(cmd->target_04);
    if (n < 1)
        return;
    if (!Get_43A700(ids[0]))
        return;
    Target_43E710(ids, n, cmd->target_04, -1.0f, -1.0f);
    g_6670ac.count = 0;
    g_665660.Build_43ECC0(ids, n, target, cmd->x_0c, cmd->y_10, 0);
    int i;
    for (i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid != -1) {
            g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid));
            if (g == 0)
                continue;
            if (g->count_d0 != gcnt)
                g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        } else
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
                g->Add_46BCE0(gids[k], -1);
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        g->stamp_e0 = g_669554;
        g->Order_46DCE0(target, *(int*)&cmd->x_0c, *(int*)&cmd->y_10);
    }
    for (i = 0; i < g_6670ac.count; i++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[i]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    if (g_665660.unitCount_04 > 1) {
        float minX = 10000.0f;
        float maxX = 0.0f;
        float minY = 10000.0f;
        float maxY = 0.0f;
        float cx = 0.0f;
        float cy = 0.0f;
        int cnt = 0;
        for (i = 0; i < g_665660.unitCount_04; i++)
        {
            TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
            if (u == 0)
                continue;
            if (u->group_78 != -1)
            {
                TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
                if (g)
                    g->Remove_46BE70(u->id_04);
            }
            if (u->type_08->type_04 < 0x1e || u->type_08->speed <= 0.0f)
                continue;
            cnt++;
            if (u->x_38 < minX)
                minX = u->x_38;
            else if (u->x_38 > maxX)
                maxX = u->x_38;
            if (u->y_3c < minY)
                minY = u->y_3c;
            else if (u->y_3c > maxY)
                maxY = u->y_3c;
            cx += u->x_38;
            cy += u->y_3c;
        }
        if (maxX - minX <= 8.0f && maxY - minY <= 8.0f) {
            if (cnt > 0) {
                cx /= cnt;
                cy /= cnt;
            }
            for (i = 0; i < g_665660.unitCount_04; i++)
            {
                TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
                if (u == 0)
                    continue;
                if (u->group_78 != -1)
                {
                    TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
                    if (g)
                        g->Remove_46BE70(u->id_04);
                }
                if (u->type_08->type_04 < 0x1e || u->type_08->speed <= 0.0f)
                {
                    u->Order_0A0(target, cmd->x_0c, cmd->y_10, 0);
                    continue;
                }
                u->M_52C120();
                u->SetF_148(1);
                for (int k = 0; k < g_665660.unitCount_04; k++)
                {
                    if (k != i)
                        u->Link_52C080(g_665660.Unit_43EBB0(k));
                }
                float x = u->x_38 - cx + cmd->x_0c;
                float y = u->y_3c - cy + cmd->y_10;
                if (x < 0.0)
                    x = 1.0f;
                else {
                    float w = (float)u->owner_0c->world_8c->map_34->width;
                    if (x >= w)
                        x = w - 1.0f;
                }
                if (y < 0.0)
                    y = 1.0f;
                else {
                    float h = (float)u->owner_0c->world_8c->map_34->height;
                    if (y >= h)
                        y = h - 1.0f;
                }
                u->Order_0A0(target, x, y, 0);
            }
            return;
        }
    }
    for (i = 0; i < g_665660.unitCount_04; i++)
    {
        TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
        if (u == 0)
            continue;
        if (u->group_78 != -1)
        {
            TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
            if (g)
                g->Remove_46BE70(u->id_04);
        }
        if (u->type_08->type_04 < 0x1e || u->type_08->speed <= 0.0f)
        {
            u->Order_0A0(target, cmd->x_0c, cmd->y_10, 0);
            continue;
        }
        u->M_52C120();
        u->SetF_148(1);
        for (int k = 0; k < g_665660.unitCount_04; k++)
        {
            if (k != i)
                u->Link_52C080(g_665660.Unit_43EBB0(k));
        }
        u->Order_0A0(target, cmd->x_0c, cmd->y_10, 0);
    }
}

// 0x43B150 — release command: cmd[1] unit ids from cmd+2. A list that is
// exactly one existing world group releases the group (0x46E290); otherwise
// each unit leaves its group and is released (slots +0xB0, +0x258).
MATCH_FUNC(0x43B150)
void RGE_Command::DoStop_43B150(unsigned char* cmd)
{
    int* ids = (int*)(cmd + 2);
    int n = cmd[1];
    if (n > 1)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(world_04->CommonGroup_5EB290(ids, n)));
        if (g && g->count_d0 == n)
        {
            g->Reset_46E290();
            return;
        }
    }
    for (int i = 0; i < n; i++)
    {
        TCmdObj* o = (TCmdObj*)Get_43A700(ids[i]);
        if (o)
        {
            if (o->group_78 != -1)
            {
                TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(o->group_78));
                if (g)
                    g->Remove_46BE70(o->id_04);
            }
            o->M_52C120();
            o->V_0B0();
            o->Release_258();
        }
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43B200)
void RGE_Command::Group_43B200(TCmd02* cmd)
{
    int n = cmd->count_08;
    int* ids = cmd->ids_14;
    void* target = Get_43A700(cmd->a_04);
    Target_43E710(ids, n, cmd->a_04, -1.0f, -1.0f);
    g_6670ac.count = 0;
    g_665660.Build_43ECC0(ids, n, target, cmd->a_0c, cmd->a_10, 0);
    int i;
    for (i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid == -1 || (g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid))) != 0 && g->count_d0 != gcnt)
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
                g->Add_46BCE0(gids[k], -1);
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        g->stamp_e0 = g_669554;
        g->Order_46DCE0(target, cmd->a_0c, cmd->a_10);
    }
    for (i = 0; i < g_6670ac.count; i++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[i]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    for (int j = 0; j < g_665660.unitCount_04; j++)
    {
        TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(j)));
        if (u == 0)
            continue;
        if (u->group_78 != -1)
        {
            TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
            if (g)
                g->Remove_46BE70(u->id_04);
        }
        u->M_52C120();
        u->SetF_148(1);
        for (int k = 0; k < g_665660.unitCount_04; k++)
        {
            if (k != j)
                u->Link_52C080(g_665660.Unit_43EBB0(k));
        }
        u->Move_0AC(target, cmd->a_0c, cmd->a_10, 0);
    }
}
#endif

// 0x43B4A0 — execute a kind-3 move command (TCmd03): recall the id list,
// re-target the first unit, split the list into groups (0x665660) and order
// each group to the point (0x46DEF0). Then the units are released from their
// old groups; a spread-out set (more than 8 tiles either way) or a single
// unit moves to the point, otherwise each unit keeps its offset from the
// centre, clamped to the map.
MATCH_FUNC(0x43B4A0)
void RGE_Command::DoMove_43B4A0(TCmd03* cmd)
{
    int* ids = Ids_43A660(cmd->own_01, &cmd->count_08, (unsigned char*)cmd, 0x14);
    int n = cmd->count_08;
    TCmdObj* target = (TCmdObj*)Get_43A700(cmd->target_04);
    if (n > 0 && comm_25c0->cmdLog_1610->playing_4 > 0) {
        TCmdObj* first = (TCmdObj*)Get_43A700(ids[0]);
        if (first) {
            float x, y;
            if (abs((int)(first->x_38 - cmd->x_0c)) < 9 && abs((int)(first->y_3c - cmd->y_10)) < 9) {
                x = cmd->x_0c;
                y = cmd->y_10;
            } else {
                x = -1.0f;
                y = -1.0f;
            }
            Target_43E480(first->id_04, -1, x, y);
        }
    }
    g_6670ac.count = 0;
    g_665660.Build_43ECC0(ids, n, target, cmd->x_0c, cmd->y_10, 1);
    int i;
    for (i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid != -1) {
            g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid));
            if (g == 0)
                continue;
            if (g->count_d0 != gcnt)
                g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        } else
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
                g->Add_46BCE0(gids[k], -1);
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        g->stamp_e0 = g_669554;
        g->Order_46DEF0(target, cmd->x_0c, cmd->y_10, 0, 0);
    }
    for (i = 0; i < g_6670ac.count; i++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[i]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    if (g_665660.unitCount_04 > 1) {
        float minX = 10000.0f;
        float maxX = 0.0f;
        float minY = 10000.0f;
        float maxY = 0.0f;
        float cx = 0.0f;
        float cy = 0.0f;
        int cnt = 0;
        for (i = 0; i < g_665660.unitCount_04; i++)
        {
            TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
            if (u == 0)
                continue;
            if (u->group_78 != -1)
            {
                TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
                if (g)
                    g->Remove_46BE70(u->id_04);
            }
            if (u->type_08->type_04 < 0x1e || u->type_08->speed <= 0.0f)
                continue;
            cnt++;
            if (u->x_38 < minX)
                minX = u->x_38;
            else if (u->x_38 > maxX)
                maxX = u->x_38;
            if (u->y_3c < minY)
                minY = u->y_3c;
            else if (u->y_3c > maxY)
                maxY = u->y_3c;
            cx += u->x_38;
            cy += u->y_3c;
        }
        if (maxX - minX <= 8.0f && maxY - minY <= 8.0f) {
            if (cnt > 0) {
                cx /= cnt;
                cy /= cnt;
            }
            for (i = 0; i < g_665660.unitCount_04; i++)
            {
                TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
                if (u == 0)
                    continue;
                if (u->group_78 != -1)
                {
                    TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
                    if (g)
                        g->Remove_46BE70(u->id_04);
                }
                if (u->type_08->type_04 < 0x1e || u->type_08->speed <= 0.0f)
                    continue;
                u->M_52C120();
                u->SetF_148(1);
                for (int k = 0; k < g_665660.unitCount_04; k++)
                {
                    if (k != i)
                        u->Link_52C080(g_665660.Unit_43EBB0(k));
                }
                float x = u->x_38 - cx + cmd->x_0c;
                float y = u->y_3c - cy + cmd->y_10;
                if (x < 0.0)
                    x = 1.0f;
                else {
                    float w = (float)u->owner_0c->world_8c->map_34->width;
                    if (x >= w)
                        x = w - 1.0f;
                }
                if (y < 0.0)
                    y = 1.0f;
                else {
                    float h = (float)u->owner_0c->world_8c->map_34->height;
                    if (y >= h)
                        y = h - 1.0f;
                }
                if (target && (target->type_08->radius_x_34 > 0.0 || target->type_08->radius_y_38 > 0.0))
                    u->Move_0A8(target, x, y, 0);
                else
                    u->Move_0A8(0, x, y, 0);
                if (u->Act_52BDA0()) {
                    u->Act_52BDA0()->SetOrder_412BE0(0x2c6);
                    u->Act_52BDA0()->SetAction_412BF0(0x262);
                    if (target && (target->type_08->radius_x_34 > 0.0 || target->type_08->radius_y_38 > 0.0))
                        u->Act_52BDA0()->SetTarget_416DA0(target->id_04, target->type_08->cls_16, x, y, 0.0f);
                    else
                        u->Act_52BDA0()->SetTarget_416DA0(-1, -1, x, y, 0.0f);
                }
            }
            return;
        }
    }
    for (i = 0; i < g_665660.unitCount_04; i++)
    {
        TCmdObj* u = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
        if (u == 0)
            continue;
        if (u->group_78 != -1)
        {
            TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(u->group_78));
            if (g)
                g->Remove_46BE70(u->id_04);
        }
        if (u->type_08->type_04 < 0x1e || u->type_08->speed <= 0.0f)
            continue;
        u->M_52C120();
        u->SetF_148(1);
        for (int k = 0; k < g_665660.unitCount_04; k++)
        {
            if (k != i)
                u->Link_52C080(g_665660.Unit_43EBB0(k));
        }
        char r = u->Move_0A8(target, cmd->x_0c, cmd->y_10, 0);
        if (u->Act_52BDA0()) {
            if (!r) {
                u->Act_52BDA0()->SetOrder_412BE0(0x2c6);
                u->Act_52BDA0()->SetAction_412BF0(0x262);
            }
            if (target && (target->type_08->radius_x_34 > 0.0 || target->type_08->radius_y_38 > 0.0))
                u->Act_52BDA0()->SetTarget_416DA0(target->id_04, target->type_08->cls_16, cmd->x_0c, cmd->y_10, 0.0f);
            else
                u->Act_52BDA0()->SetTarget_416DA0(-1, -1, cmd->x_0c, cmd->y_10, 0.0f);
        }
    }
}

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43BC60)
void RGE_Command::Cmd_43BC60(unsigned char* cmd)
{
    TCmd43BC60* c = (TCmd43BC60*)cmd;
    ((TPl43BC60*)((TCmdPlayer**)world_04->players_4c)[c->player_04])->Slot_A4(c->w_02, c->a_08, c->a_0c, c->a_10, 1);
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43BCA0)
void RGE_Command::DoAddAttribute_43BCA0(unsigned char* cmd)
{
    if (((S48F970Get*)((TCmdPlayer**)world_04->players_4c)[cmd[1]])->Get_48F970()
        || g_game_6645c4->Get9AE_421800() || g_game_6645c4->Get9B4_421850())
        ((TCmdPlayer**)world_04->players_4c)[cmd[1]]->Slot_078(cmd[2], *(int*)(cmd + 4), 0);
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43BD10)
void RGE_Command::Cmd_43BD10(unsigned char* cmd)
{
    TCmd43BD10* c = (TCmd43BD10*)cmd;
    TPl43BD10* from = (TPl43BD10*)((TCmdPlayer**)world_04->players_4c)[c->from_01];
    if (from->attr_a8[c->res_03] >= c->amount_04) {
        from->Add_78(c->res_03, -c->amount_04, 0);
        ((TPl43BD10*)((TCmdPlayer**)world_04->players_4c)[c->to_02])->Add_78(c->res_03, c->amount_04, 0);
        g_game_6645c4->Notify_40(7, c->from_01, c->to_02, c->res_03, (int)c->amount_04);
        ((TPl43BD10*)((TCmdPlayer**)world_04->players_4c)[c->to_02])->Notify_11C(c->from_01, c->to_02, 0x20a, c->res_03, (int)c->amount_04, 0);
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43BDF0)
void RGE_Command::Exec_43BDF0(TCmdBatchEntry* cmd)
{
    int n = cmd->count_01;
    int* ids = 0;
    if (n > 1)
        ids = (int*)(cmd + 1);
    for (int i = 0; i < n; i++)
    {
        int id;
        if (n == 1)
            id = cmd->unit_04;
        else
            id = ids[i];
        TCmdObj* o = ((TCmdObj*)world_04->GetObject_5EA420(id));
        if (o == 0)
            continue;
        if (cmd->w08 == 0x2bc || cmd->w08 == 0x2d9)
            cmd->f20 = o->GetF_128();
        if (cmd->w08 != 0x2c1 && cmd->w08 != 0x2c2)
            Target_43E480(cmd->unit_04, cmd->i0c, -1.0f, -1.0f);
        else
        {
            unsigned long now = timeGetTime();
            if (now - time_24 > 60000)
            {
                Target_43E480(cmd->unit_04, cmd->i0c, -1.0f, -1.0f);
                time_24 = now;
            }
        }
        o->M_52C120();
        ((TCmdPlayer**)world_04->players_4c)[cmd->b02]->Order_34(cmd->b03, cmd->unit_04, cmd->w08, cmd->i0c,
            cmd->b10, cmd->f14, cmd->f18, cmd->f1c, cmd->f20, cmd->b24, cmd->b25, cmd->b0a);
    }
}
#endif

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43BF40 — order every listed unit: retarget (0x43E710), then hand each
// unit the order with its own position for any coordinate given as -1.
MATCH_FUNC(0x43BF40)
void RGE_Command::Cmd_43BF40(TCmdOrder* cmd)
{
    int n = cmd->count_03;
    int* ids = cmd->ids_24;
    Target_43E710(ids, n, cmd->target_08, -1.0f, -1.0f);
    for (int i = 0; i < n; i++)
    {
        TCmdObj* o = (TCmdObj*)Get_43A700(ids[i]);
        if (o)
        {
            float x, y, z;
            if (cmd->x_10 != -1.0f)
                x = cmd->x_10;
            else
                x = o->x_38;
            if (cmd->y_14 != -1.0f)
                y = cmd->y_14;
            else
                y = o->y_3c;
            if (cmd->z_18 != -1.0f)
                z = cmd->z_18;
            else
                z = o->z_40;
            o->M_52C120();
            ((TCmdPlayer**)world_04->players_4c)[cmd->player_01]->Order_34(cmd->b02, o->id_04, cmd->order_04,
                cmd->target_08, cmd->b0c, x, y, z, cmd->f1c, cmd->b20, cmd->b21, cmd->b06);
        }
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43C050)
void RGE_Command::DoResign_43C050(unsigned char* cmd)
{
    g_game_6645c4->array_1095[cmd[2]] = 1;
    if (g_game_6645c4->Get9AA_4217C0() && cmd[2] == g_game_6645c4->M_422440()) {
        g_game_6645c4->M_421C70(1);
        g_game_6645c4->M_421C90(0);
        TView43C050* v = (TView43C050*)g_game_6645c4->slot_011();
        if (v)
            v->Refresh_20(2);
        v = (TView43C050*)g_game_6645c4->slot_012();
        if (v)
            v->Refresh_20(2);
    }
    int total = 0;
    int ready = 0;
    for (int i = 1; i < 9; i++) {
        if (g_game_6645c4->Get_422210(i) == cmd[1]) {
            total++;
            if (g_game_6645c4->array_1095[i])
                ready++;
        }
    }
    if (total == ready)
        ((TPl43C050*)((TCmdPlayer**)world_04->players_4c)[cmd[1]])->Slot_08(cmd[3]);
    else
        g_game_6645c4->Notify_40(9, cmd[1], cmd[3], cmd[2], 0);
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x43C160)
void RGE_Command::Cmd_43C160(unsigned char* cmd)
{
    if (world_04->GetObject_5EA420(*(int*)(cmd + 4)))
        ((TPl43C160*)((TCmdPlayer**)world_04->players_4c)[cmd[1]])->Slot_48(*(int*)(cmd + 4), cmd + 9, cmd[8]);
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43C1A0 — single-waypoint group order: regroup the player cmd[1] unit
// list (0x43A660, ids at cmd+5) through 0x665660, give each world group the
// tile point (cmd[3], cmd[4]) centred +0.5 (0x46E1B0), cross-link the touched
// groups, then hand every combat unit with a speed the point through its
// owner's slot +0x48.
// `int n = cmd[2];` before the count clear fixes the zero register (esi). pt is
// declared at the top of the unit loop body: its address escapes to slot +0x48 in
// an earlier iteration, so the pt stores may alias o->owner_0c and stay ahead of
// that load (inside the if they sink below it); it still reuses cmd's home slot.
MATCH_FUNC(0x43C1A0)
void RGE_Command::DoWaypoint_43C1A0(unsigned char* cmd)
{
    int* ids = Ids_43A660(cmd[1], cmd + 2, cmd, 5);
    int n = cmd[2];
    g_6670ac.count = 0;
    g_665660.Build_43ECC0(ids, n, 0, -1.0f, -1.0f, 0);
    int i;
    for (i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid != -1) {
            g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid));
            if (g == 0)
                continue;
            if (g->count_d0 != gcnt)
                g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        } else
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
                g->Add_46BCE0(gids[k], -1);
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        g->stamp_e0 = g_669554;
        g->AddWaypoint_46E1B0((float)cmd[3] + 0.5f, (float)cmd[4] + 0.5f);
    }
    for (i = 0; i < g_6670ac.count; i++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[i]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    for (i = 0; i < g_665660.unitCount_04; i++)
    {
        unsigned char pt[3];
        TCmdObj* o = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(i)));
        if (o == 0)
            continue;
        if (o->group_78 != -1)
        {
            TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(o->group_78));
            if (g)
                g->Remove_46BE70(o->id_04);
        }
        if (o->type_08->type_04 >= 0x1e && o->type_08->speed > 0.0f)
        {
            pt[0] = cmd[3];
            pt[1] = cmd[4];
            pt[2] = 0;
            o->owner_0c->M_4AB110(o->id_04, pt, 1);
        }
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43C410 — waypoint group order: regroup the cmd[1] units at cmd+3
// (0x665660) into world unit groups, give each group the cmd[2] tile points
// (x bytes then y bytes after the ids, centred +0.5) through 0x46E1B0,
// cross-link the touched groups, then hand every combat unit with a speed
// the points through its owner's slot +0x48.
// WIP (3): pt declared at the top of the unit loop body keeps the pt[2] = 0 store
// ahead of the pushes (as 0x43C1A0; 7 -> 3). Left: the original reloads m into ebx
// for the down-counter (mov ebx,[esp+0x10]) and forms ys - xs through eax (mov eax,esi;
// sub ebp,eax); ours reuses the guard's eax for m and subtracts esi directly. Tried:
// k + xs, px/py cursors, an mm copy, xs[k + m], ys stored first: no change.
// 2026-12-17 (prio hits, 3 -> 2): ys from cmd[2] instead of m lifts this (7 -> 9) over
// the unit counter u (8), which fixes the m reload into ebx. Left: one dead spill
// `mov [esp+0x2c],edx` of n*4 + m before the Build pushes (stored, never read). The
// l-loop `int id = ids[l]` flips the order too (this 11) but shifts the l-loop picks (13).
// 2026-12-21 (wave 4, 2): twelve spellings of ys (all canonicalised to the same IL), ys = xs + m (10),
// ys defined after Build / first / after m (21..37): the dead n*4+m spill stays.
// 2026-12-21 wave 6 (2): the listing names the dead store's slot `8+[esp+36]` (a compiler temp homed in the
// dead cmd slot), not a local; hoist/cmpflip/argloc/accgreedy sweeps: 2.
WIP_FUNC(0x43C410)
void RGE_Command::Cmd_43C410(unsigned char* cmd)
{
    int n = cmd[1];
    int m = cmd[2];
    unsigned char* xs = cmd + 3 + n * 4;
    unsigned char* ys = cmd + 3 + n * 4 + cmd[2];
    g_6670ac.count = 0;
    g_665660.Build_43ECC0((int*)(cmd + 3), n, 0, -1.0f, -1.0f, 0);
    for (int i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid == -1 || (g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid))) != 0 && g->count_d0 != gcnt)
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
                g->Add_46BCE0(gids[k], -1);
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        g->stamp_e0 = g_669554;
        for (int j = 0; j < m; j++)
            g->AddWaypoint_46E1B0((float)xs[j] + 0.5f, (float)ys[j] + 0.5f);
    }
    for (int l = 0; l < g_6670ac.count; l++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[l]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    for (int u = 0; u < g_665660.unitCount_04; u++)
    {
        unsigned char pt[3];
        TCmdObj* o = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(u)));
        if (o == 0)
            continue;
        if (o->group_78 != -1)
        {
            TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(o->group_78));
            if (g)
                g->Remove_46BE70(o->id_04);
        }
        if (o->type_08->type_04 >= 0x1e && o->type_08->speed > 0.0f)
        {
            for (int k = 0; k < m; k++)
            {
                pt[0] = xs[k];
                pt[1] = ys[k];
                pt[2] = 0;
                o->owner_0c->M_4AB110(o->id_04, pt, 1);
            }
        }
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43C6E0 — stance command: cmd[2] stance for the cmd[1] units at cmd+3;
// a whole world group (+0xF4 == 1) takes it through 0x46AE50, and every unit
// with an action object through 0x4174A0 (stances 1/2 skip type ids 0x33 and
// 0x36). Refreshes the game screen when a selected local unit changed.
MATCH_FUNC(0x43C6E0)
void RGE_Command::DoStance_43C6E0(unsigned char* cmd)
{
    int n = cmd[1];
    int* ids = (int*)(cmd + 3);
    if (n > 1)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(world_04->CommonGroup_5EB290(ids, n)));
        if (g && g->field_f4 == 1)
            g->SetStance_46AE50(cmd[2]);
    }
    int changed = 0;
    for (int i = 0; i < n; i++)
    {
        TCmdObj* o = (TCmdObj*)Get_43A700(ids[i]);
        if (o && o->Act_52BDA0())
        {
            if ((cmd[2] == 2 || cmd[2] == 1)
                && (o->type_08->cls_16 == 0x36 || o->type_08->cls_16 == 0x33))
                continue;
            o->Act_52BDA0()->SetStance_4174A0(cmd[2]);
            if (o->owner_0c->player_id == world_04->curr_player_94 && o->b36)
                changed = 1;
        }
    }
    if (changed && g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->TrackSelected_4DF6B0();
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43C7E0 — order the cmd[1] units at cmd+8 (order 0x2BD, range 2.5) on
// the object *(cmd+4), dropping their world groups first.
MATCH_FUNC(0x43C7E0)
void RGE_Command::DoGuard_43C7E0(unsigned char* cmd)
{
    TCmdObj* t = ((TCmdObj*)world_04->GetObject_5EA420(*(int*)(cmd + 4)));
    int n = cmd[1];
    int* ids = (int*)(cmd + 8);
    for (int i = 0; i < n; i++)
    {
        TCmdObj* o = (TCmdObj*)Get_43A700(ids[i]);
        if (o)
        {
            world_04->DeleteEffect_5EB210(o->group_78);
            if (o->Act_52BDA0())
                o->Act_52BDA0()->flag_190 = 2;
            if (o->Act_52BDA0())
                o->Act_52BDA0()->V_10(o->owner_0c->player_id, 0x2bd, *(int*)(cmd + 4),
                    t->owner_0c->player_id, t->x_38, t->y_3c, t->z_40, 2.5f, 1, 0, 100);
        }
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43C8C0 — as 0x43C7E0 with order 0x2C8 and half the unit type's +0x2C
// as the range.
MATCH_FUNC(0x43C8C0)
void RGE_Command::DoFollow_43C8C0(unsigned char* cmd)
{
    TCmdObj* t = ((TCmdObj*)world_04->GetObject_5EA420(*(int*)(cmd + 4)));
    int n = cmd[1];
    int* ids = (int*)(cmd + 8);
    for (int i = 0; i < n; i++)
    {
        TCmdObj* o = (TCmdObj*)Get_43A700(ids[i]);
        if (o)
        {
            world_04->DeleteEffect_5EB210(o->group_78);
            if (o->Act_52BDA0())
                o->Act_52BDA0()->flag_190 = 2;
            if (o->Act_52BDA0())
                o->Act_52BDA0()->V_10(o->owner_0c->player_id, 0x2c8, *(int*)(cmd + 4),
                    t->owner_0c->player_id, t->x_38, t->y_3c, t->z_40,
                    o->type_08->line_of_sight_2c * 0.5f, 1, 0, 100);
        }
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43C9B0 — patrol command: regroup the listed units (0x665660, singles
// in range of the last point allowed) into world unit groups and give each
// group the waypoints (points closer than 1 tile to the previous one are
// dropped; the last one starts the move, 0x46DEF0); cross-link the touched
// groups, then give every unit its own filtered waypoints (slots +0x1EC /
// +0x17C) and set its action to patrol (0x2C7 / 0x262) toward the last point.
MATCH_FUNC(0x43C9B0)
void RGE_Command::DoPatrol_43C9B0(unsigned char* cmd)
{
    TCmdPatrol* c = (TCmdPatrol*)cmd;
    int n = c->count_01;
    g_6670ac.count = 0;
    g_665660.Build_43ECC0(c->ids_54, n, 0, c->xs_04[c->points_02 - 1], c->ys_2c[c->points_02 - 1], 1);
    for (int i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid != -1) {
            g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid));
            if (g == 0)
                continue;
            if (g->count_d0 != gcnt)
                g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        } else
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
                g->Add_46BCE0(gids[k], -1);
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        int* st = &g->stamp_e0;
        *st = g_669554;
        float px[10];
        float py[10];
        int cnt = 0;
        float lx = g->Pos_04()[0];
        float ly = g->Pos_04()[2];
        for (int k = 0; k < c->points_02; k++)
        {
            float dx = c->xs_04[k] - lx;
            float dy = c->ys_2c[k] - ly;
            if (dx < 1.0f && dx > -1.0f && dy < 1.0f && dy > -1.0f)
                continue;
            px[cnt] = c->xs_04[k];
            py[cnt] = c->ys_2c[k];
            lx = c->xs_04[k];
            cnt++;
            ly = c->ys_2c[k];
        }
        if (cnt > 0)
        {
            for (int j = 0; j < cnt - 1; j++)
                g->AddWaypoint_46E1B0(px[j], py[j]);
            g->Order_46DEF0(0, px[cnt - 1], py[cnt - 1], 0, 1);
        }
    }
    for (int l = 0; l < g_6670ac.count; l++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[l]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    for (int u = 0; u < g_665660.unitCount_04; u++)
    {
        TCmdObj* o = ((TCmdObj*)world_04->GetObject_5EA420(g_665660.Unit_43EBB0(u)));
        if (o == 0)
            continue;
        if (o->group_78 != -1)
        {
            TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(o->group_78));
            if (g)
                g->Remove_46BE70(o->id_04);
        }
        o->ClearWaypoints_1F0();
        o->M_52C120();
        o->SetF_148(1);
        int k;
        for (k = 0; k < g_665660.unitCount_04; k++)
            if (k != u)
                o->Link_52C080(g_665660.Unit_43EBB0(k));
        float px[10];
        float py[10];
        int cnt = 0;
        float lx = o->x_38;
        float ly = o->y_3c;
        for (k = 0; k < c->points_02; k++)
        {
            float dx = c->xs_04[k] - lx;
            float dy = c->ys_2c[k] - ly;
            if (dx < 1.0f && dx > -1.0f && dy < 1.0f && dy > -1.0f)
                continue;
            px[cnt] = c->xs_04[k];
            py[cnt] = c->ys_2c[k];
            lx = c->xs_04[k];
            cnt++;
            ly = c->ys_2c[k];
        }
        if (cnt == 0)
            continue;
        for (int j = 0; j < cnt - 1; j++)
            o->AddWaypoint_1EC(px[j], py[j], o->z_40);
        o->MoveTo_17C(px[cnt - 1], py[cnt - 1], o->z_40, 0, 1, 0);
        if (o->Act_52BDA0())
        {
            o->Act_52BDA0()->SetOrder_412BE0(0x2c7);
            o->Act_52BDA0()->SetAction_412BF0(0x262);
            o->Act_52BDA0()->SetTarget_416DA0(-1, -1, c->xs_04[c->points_02],
                                              c->ys_2c[c->points_02], o->z_40);   // sic: one past the last point
        }
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43CE30 — order the listed units with an action object to the point
// (x, y) at their own z (order 0x2DA, range 7).
MATCH_FUNC(0x43CE30)
void RGE_Command::Cmd_43CE30(TCmdPoint* cmd)
{
    int n = cmd->count_01;
    int* ids = cmd->ids_0c;
    for (int i = 0; i < n; i++)
    {
        TCmdObj* o = (TCmdObj*)Get_43A700(ids[i]);
        if (o && o->Act_52BDA0())
            o->Act_52BDA0()->V_10(o->owner_0c->player_id, 0x2da, -1, -1,
                cmd->x_04, cmd->y_08, o->z_40, 7.0f, 1, 0, 100);
    }
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// 0x43CEC0 — stop command: release the listed units whose action object is
// on order 0x2BD/0x2C8, regroup the list (0x665660) into world unit groups,
// releasing those units again for a fresh group, hand each group *(cmd+4)
// (0x46C910), cross-link the touched groups and refresh the game screen for
// the local player (cmd[2]).
// logic-check 2026-12-17: +0x8 immediate flag is codegen (original add edi,8
// vs ours lea edi,[eax+8]); no logic difference.
// WIP: 11 instructions differ (was 13; manual source shape: `int id = *ids;`
// temp and `ids++` at the loop bottom keeps ids edi / o esi and the add in the
// loop tail). Left: entry still loads cmd into eax (`lea edi,[eax+8]`, byte
// temp ecx instead of eax) and the first-loop id load uses eax instead of ecx.
// Tried: ids before n, pointer walk vs index, function-scope locals, struct
// cast, pointer-declaration forms; no further gain.
// W12: the original loads cmd straight into ids' register (pref pick) and adds 8 in place;
// `ids = (int*)cmd; ids += 2`, a p cursor, char-offset forms: all copy-propagated to lea edi,[eax+8].
// 2026-12-21 wave 6 (11 -> 3): the guard as `if (!ids || n <= 0)` (was `ids == 0 || 0 >= n`) gives the
// original's entry (cmd straight into edi, add 8 in place). Left: the first loop's `push [ids]` split
// load is eax (orig ecx; pickdiff -s: first split of the block, scan reset). Function-scope id/o, nested
// ifs, `ids[i]`, `*ids++`, for-increment ids, assignment in the if: 3..79.
WIP_FUNC(0x43CEC0)
void RGE_Command::DoFormation_43CEC0(unsigned char* cmd)
{
    int n = cmd[1];
    int* ids = (int*)(cmd + 8);
    if (!ids || n <= 0)
        return;
    int i;
    for (i = 0; i < n; i++)
    {
        int id = *ids;
        TCmdObj* o = (TCmdObj*)Get_43A700(id);
        if (o && o->Act_52BDA0())
        {
            int ord = o->Act_52BDA0()->Order_412BD0();
            if (ord == 0x2bd || ord == 0x2c8)
            {
                o->M_52C120();
                o->V_0B0();
                o->Release_258();
            }
        }
        ids++;
    }
    g_6670ac.count = 0;
    g_665660.Build_43ECC0((int*)(cmd + 8), n, 0, -1.0f, -1.0f, 1);
    for (i = 0; i < g_665660.groupCount_A8; i++)
    {
        int* gids = g_665660.Ids_43EC20(i);
        int gcnt = g_665660.Count_43EC00(i);
        if (gids == 0 || gcnt <= 0)
            continue;
        TCmdGroup* g;
        int gid = world_04->CommonGroup_5EB290(gids, gcnt);
        if (gid == -1 || (g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(gid))) != 0 && g->count_d0 != gcnt)
            g = ((TCmdGroup*)world_04->NewEffect_5EB120(1));
        if (g == 0)
            continue;
        if (g->Reset_94(1) == 1)
        {
            g->field_c8 = g_665660.field_00;
            for (int k = 0; k < gcnt; k++)
            {
                g->Add_46BCE0(gids[k], -1);
                TCmdObj* o = ((TCmdObj*)world_04->GetObject_5EA420(gids[i]));   // sic: outer index
                if (o && o->Act_52BDA0())
                {
                    int ord = o->Act_52BDA0()->Order_412BD0();
                    if (ord == 0x2bd || ord == 0x2c8)
                    {
                        o->M_52C120();
                        o->V_0B0();
                        o->Release_258();
                    }
                }
            }
            g->Refresh_46CE10(0);
            g->GoNearest_46D390();
        }
        if (g_6670ac.count < 40)
        {
            g_6670ac.ids[g_6670ac.count] = g->id_c4;
            g_6670ac.count++;
        }
        g->stamp_e0 = g_669554;
        g->AdoptStance_46C910(*(int*)(cmd + 4));
    }
    for (i = 0; i < g_6670ac.count; i++)
    {
        TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(g_6670ac.ids[i]));
        if (g)
            g->Link_46B1B0(g_6670ac.ids, g_6670ac.count);
    }
    g_669554++;
    if ((short)cmd[2] == world_04->curr_player_94 && g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->TrackSelected_4DF6B0();
}
#endif
#undef V4_43BC60

// 0x43D180 — delete the world unit group *(cmd+4); refresh the game screen
// for the local player (cmd[1]).
MATCH_FUNC(0x43D180)
void RGE_Command::Cmd_43D180(unsigned char* cmd)
{
    world_04->DeleteEffect_5EB210(*(int*)(cmd + 4));
    if ((short)cmd[1] == world_04->curr_player_94 && g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->TrackSelected_4DF6B0();
}

// 0x43D1C0 — group *(cmd+4) takes the angle *(cmd+8) degrees (0x46E620).
MATCH_FUNC(0x43D1C0)
void RGE_Command::Cmd_43D1C0(unsigned char* cmd)
{
    TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(*(int*)(cmd + 4)));
    if (g)
        g->DropTarget_46E620((float)*(int*)(cmd + 8) * 0.017453292f);
}

// 0x43D1F0 — group *(cmd+4): 0x46E470.
MATCH_FUNC(0x43D1F0)
void RGE_Command::Cmd_43D1F0(unsigned char* cmd)
{
    TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(*(int*)(cmd + 4)));
    if (g)
        g->Regroup_46E470();
}

// 0x43D210 — copy the command's values into player cmd[1] (inline setter);
// refresh the game screen for the local player.
MATCH_FUNC(0x43D210)
void RGE_Command::Cmd_43D210(TCmdPlayerSet* cmd)
{
    if ((short)cmd->player_01 >= world_04->player_count_48)
        return;
    ((TCmdPlayer**)world_04->players_4c)[cmd->player_01]->Set_24(cmd->a_04, cmd->a_08, cmd->a_0c,
        cmd->a_10, cmd->f_14, cmd->b_18);
    if ((short)cmd->player_01 == world_04->curr_player_94 && g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->TrackSelected_4DF6B0();
}

// 0x43D2A0 — player cmd[1] +0x34 = *(cmd+4).
MATCH_FUNC(0x43D2A0)
void RGE_Command::Cmd_43D2A0(unsigned char* cmd)
{
    if ((short)cmd[1] < world_04->player_count_48)
        ((TCmdPlayer**)world_04->players_4c)[cmd[1]]->f34 = *(int*)(cmd + 4);
}

// 0x43D2D0 — group *(cmd+4) of player cmd[1]: 0x46C910(*(cmd+8)).
MATCH_FUNC(0x43D2D0)
void RGE_Command::Cmd_43D2D0(unsigned char* cmd)
{
    TCmdGroup* g = ((TCmdGroup*)world_04->FindEffect_5EB0F0(*(int*)(cmd + 4)));
    if (g && g->field_c8 == cmd[1])
        g->AdoptStance_46C910(*(int*)(cmd + 8));
}

// 0x43D310 — cmd equals the last command: same count, point (as shorts),
// target and id list.
MATCH_FUNC(0x43D310)
bool RGE_Command::Same_43D310(unsigned char* cmd)
{
    TCmdSame* last = (TCmdSame*)last_08;
    TCmdSame* c = (TCmdSame*)cmd;
    int n = c->count_08;
    int* a = c->ids_14;
    int* b = last->ids_14;
    if (n == last->count_08
        && (short)last->x_0c == (short)c->x_0c
        && (short)last->y_10 == (short)c->y_10
        && last->a_04 == c->a_04) {
        for (int i = 0; i < n; i++) {
            if (a[i] != b[i])
                return false;
        }
        return true;
    }
    return false;
}

// 0x43D3B0 — kind-1 cmd equals the last command: same count (+1) and ids
// (+2, unaligned).
MATCH_FUNC(0x43D3B0)
bool RGE_Command::Same_43D3B0(unsigned char* cmd)
{
    int n = cmd[1];
    int* a = (int*)(cmd + 2);
    int* b = (int*)(last_08 + 2);
    if (n != last_08[1])
        return false;
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i])
            return false;
    }
    return true;
}

// 0x43D400 — compare cmd with the last command by kind (each case written
// out separately; merged case labels swap eax/edx).
MATCH_FUNC(0x43D400)
bool RGE_Command::Same_43D400(unsigned char* cmd)
{
    switch (*cmd) {
    case 0:
        if (Same_43D310(cmd))
            return true;
        break;
    case 1:
        if (Same_43D3B0(cmd))
            return true;
        break;
    case 2:
        if (Same_43D310(cmd))
            return true;
        break;
    case 3:
        if (Same_43D310(cmd))
            return true;
        break;
    }
    return false;
}

// 0x43D450 — true when cmd repeats the last command (same kind and size,
// equal payload) within 500 ms.
MATCH_FUNC(0x43D450)
bool RGE_Command::IsRepeat_43D450(unsigned char* cmd, int size)
{
#ifndef MATCHED_NATIVE
    if (last_08 && last_size_0c == size && *last_08 == *cmd
        && (int)(timeGetTime() - last_time_10) < 500)
        return Same_43D400(cmd);
#endif
    return false;
}

// 0x43D4A0 — flush the order batch, send cmd unless it repeats the last one,
// and keep it as the new last command. Returns 1 when sent.
MATCH_FUNC(0x43D4A0)
int RGE_Command::Submit_43D4A0(unsigned char* cmd, int size, int flag)
{
#ifndef MATCHED_NATIVE
    Flush_43DAD0();
    int sent = !IsRepeat_43D450(cmd, size);
    if (sent)
        comm_25c0->Send_426600(cmd, size, flag);
    if (last_08)
        free_5F90B0(last_08);
    last_08 = cmd;
    last_size_0c = size;
    last_time_10 = timeGetTime();
    return sent;
#else
    return 0;
#endif
}

MATCH_FUNC(0x43D500)
void RGE_Command::SendOrder_43D500(TCmdObj** units, short n, TCmdObj* target, int a4, int a5)
{
    unsigned char count = (unsigned char)n;
    int bytes = Remember_43A580(units, n, &count);
    int size = bytes + 0x14;
    if (units == 0 || n < 1)
        return;
    TCmd00* c = (TCmd00*)calloc_5F8FF0(1, size);
    if (c == 0)
        return;
    if (bytes > 0) {
        int* dst = c->ids_14;
        for (int i = 0; i < n; i++) {
            if (units[i])
                dst[i] = units[i]->id_04;
            else
                dst[i] = -1;
        }
    }
    if (target)
        c->a_04 = target->id_04;
    else
        c->a_04 = -1;
    c->kind_00 = 0;
    c->own_01 = (unsigned char)comm_25c0->GetMe_42D470();
    if (count > 0 && units[0] && units[0]->owner_0c->Get_48F970())
        c->own_01 = 0;
    c->count_08 = count;
    c->a_0c = a4;
    c->a_10 = a5;
    if (Submit_43D4A0((unsigned char*)c, size, target ? target->owner_0c->player_id : 0))
        i_2c = 1;
}

// 0x43D620 — send a kind-1 (release) command for the n units.
MATCH_FUNC(0x43D620)
void RGE_Command::SendStop_43D620(TCmdObj** units, short n)
{
    int size = n * 4 + 2;
    if (units == 0 || n < 1)
        return;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 2);
    if (c == 0)
        return;
    for (int i = 0; i < n; i++) {
        if (units[i])
            dst[i] = units[i]->id_04;
        else
            dst[i] = -1;
    }
    c[0] = 1;
    c[1] = (unsigned char)n;
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}

// 0x43D6D0 — send a kind-2 command for the n units on target.
MATCH_FUNC(0x43D6D0)
void RGE_Command::Send02_43D6D0(TCmdObj** units, short n, TCmdObj* target, int a4, int a5)
{
    int size = n * 4 + 0x14;
    if (units == 0 || n < 1)
        return;
    TCmd02* c = (TCmd02*)calloc_5F8FF0(1, size);
    int* dst = c->ids_14;
    if (c == 0)
        return;
    for (int i = 0; i < n; i++) {
        if (units[i])
            dst[i] = units[i]->id_04;
        else
            dst[i] = -1;
    }
    if (target)
        c->a_04 = target->id_04;
    else
        c->a_04 = -1;
    c->kind_00 = 2;
    c->count_08 = (unsigned char)n;
    c->a_0c = a4;
    c->a_10 = a5;
    Submit_43D4A0((unsigned char*)c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43D7B0 — kind 2 command over a list of unit ids.
MATCH_FUNC(0x43D7B0)
void RGE_Command::Cmd02_43D7B0(int flag, int* ids, int count, int a4, int a5, int a6, int a7)
{
    if (ids == 0 || count < 1)
        return;
    int size = count * 4 + 0x14;
    TCmd02* c = (TCmd02*)calloc_5F8FF0(1, size);
    int* dst = c->ids_14;
    if (c == 0)
        return;
    for (int i = 0; i < count; i++)
        dst[i] = ids[i];
    c->kind_00 = 2;
    c->a_04 = a4;
    c->count_08 = (unsigned char)count;
    c->a_0c = a6;
    c->a_10 = a7;
    Submit_43D4A0((unsigned char*)c, size, flag);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43D830 — send a kind-3 command (as 0x43D500, flag from the first unit).
MATCH_FUNC(0x43D830)
void RGE_Command::SendMove_43D830(TCmdObj** units, short n, TCmdObj* target, int a4, int a5)
{
    if (units == 0 || n < 1)
        return;
    unsigned char count = (unsigned char)n;
    int bytes = Remember_43A580(units, n, &count);
    int size = bytes + 0x14;
    TCmd00* c = (TCmd00*)calloc_5F8FF0(1, size);
    if (c == 0)
        return;
    if (bytes > 0) {
        int* dst = c->ids_14;
        for (int i = 0; i < n; i++) {
            if (units[i])
                dst[i] = units[i]->id_04;
            else
                dst[i] = -1;
        }
    }
    if (target)
        c->a_04 = target->id_04;
    else
        c->a_04 = -1;
    c->kind_00 = 3;
    c->own_01 = (unsigned char)comm_25c0->GetMe_42D470();
    if (count > 0 && units[0] && units[0]->owner_0c->Get_48F970())
        c->own_01 = 0;
    c->count_08 = count;
    c->a_0c = a4;
    c->a_10 = a5;
    if (Submit_43D4A0((unsigned char*)c, size, units[0] ? units[0]->owner_0c->player_id : 0))
        i_2c = 1;
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43D950 — send a kind-4 command.
MATCH_FUNC(0x43D950)
void RGE_Command::Send04_43D950(short a1, short a2, int a3, int a4, int a5)
{
    TCmd04* c = (TCmd04*)calloc_5F8FF0(1, 0x14);
    c->kind_00 = 4;
    c->w_02 = a1;
    c->b_04 = (unsigned char)a2;
    c->a_08 = a3;
    c->a_0c = a4;
    c->a_10 = a5;
    Submit_43D4A0((unsigned char*)c, 0x14, a2);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43D9A0 — send a kind-5 command.
MATCH_FUNC(0x43D9A0)
void RGE_Command::SendAddAttribute_43D9A0(int a1, unsigned char a2, int a3)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 8);
    c[0] = 5;
    c[1] = (unsigned char)a1;
    c[2] = a2;
    *(int*)(c + 4) = a3;
    Submit_43D4A0(c, 8, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43D9E0 — send a kind-7 command.
MATCH_FUNC(0x43D9E0)
void RGE_Command::Send07_43D9E0(int a1, unsigned char a2, unsigned char a3, int a4)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 8);
    c[0] = 7;
    c[1] = (unsigned char)a1;
    c[2] = a2;
    c[3] = a3;
    *(int*)(c + 4) = a4;
    Submit_43D4A0(c, 8, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DA20 — queue a unit order (kind 10) in the batch (max 200); orders
// 0x2BC/0x2D9 drop the +0x20 value.
MATCH_FUNC(0x43DA20)
void RGE_Command::Queue_43DA20(unsigned char flag, unsigned char a2, int unit, int a4, int a5,
                                  unsigned char a6, float f14, float f18, float f1c, float f20,
                                  unsigned char a11, unsigned char a12, unsigned char a13)
{
    if (batch_count_25bc == 200)
        return;
    TCmdBatchEntry* e = &batch_67c[batch_count_25bc];
    e->kind_00 = 10;
    e->count_01 = 1;
    e->b02 = flag;
    e->b03 = a2;
    e->unit_04 = unit;
    e->w08 = (short)a4;
    e->b0a = a13;
    e->i0c = a5;
    e->b10 = a6;
    e->f14 = f14;
    e->f18 = f18;
    e->f1c = f1c;
    e->f20 = f20;
    e->b24 = a11;
    e->b25 = a12;
    if (a4 == 0x2bc || a4 == 0x2d9)
        e->f20 = 0;
    batch_count_25bc++;
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DAD0 — send the queued unit orders, merging runs of identical orders
// into one command carrying all their unit ids.
MATCH_FUNC(0x43DAD0)
void RGE_Command::Flush_43DAD0()
{
    int ids[200];
    if (batch_count_25bc == 0 || g_665638)
        return;
    g_665638 = 1;
    int n = 0;
    for (int i = 0; i < batch_count_25bc; i++) {
        TCmdBatchEntry* e = &batch_67c[i];
        ids[n++] = e->unit_04;
        if (i < batch_count_25bc - 1 && e->b03 == e[1].b03 && e->w08 == e[1].w08
            && e->b0a == e[1].b0a && e->i0c == e[1].i0c && e->b10 == e[1].b10
            && e->f14 == e[1].f14 && e->f18 == e[1].f18 && e->f1c == e[1].f1c
            && e->f20 == e[1].f20 && e->b24 == e[1].b24 && e->b25 == e[1].b25)
            continue;
        int size = 0x28;
        if (n > 1)
            size = n * 4 + 0x28;
        TCmdBatchEntry* c = (TCmdBatchEntry*)calloc_5F8FF0(1, size);
        *c = *e;
        c->count_01 = (unsigned char)n;
        if (n > 1) {
            int* dst = (int*)(c + 1);
            for (int j = 0; j < n; j++)
                dst[j] = ids[j];
        }
        Submit_43D4A0((unsigned char*)c, size, c->b02);
        n = 0;
    }
    batch_count_25bc = 0;
    g_665638 = 0;
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DC40 — send a kind-0xB command.
MATCH_FUNC(0x43DC40)
void RGE_Command::SendResign_43DC40(int a1, unsigned char a2, unsigned char a3)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 4);
    c[0] = 0xb;
    c[1] = (unsigned char)a1;
    c[2] = a2;
    c[3] = a3;
    Submit_43D4A0(c, 4, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DC80 — send a kind-0xC (waypoints) command with n 3-byte points.
MATCH_FUNC(0x43DC80)
void RGE_Command::Send0C_43DC80(int a1, int a2, unsigned char* pts, int n)
{
    TCmd0C* c = (TCmd0C*)calloc_5F8FF0(1, 0x18);
    c->kind_00 = 0xc;
    c->b_01 = (unsigned char)a1;
    c->a_04 = a2;
    c->n_08 = (unsigned char)n;
    for (int i = 0; i < n; i++) {
        c->pts_09[i].x = pts[i * 3];
        c->pts_09[i].y = pts[i * 3 + 1];
        c->pts_09[i].z = pts[i * 3 + 2];
    }
    Submit_43D4A0((unsigned char*)c, 0x18, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
MATCH_FUNC(0x43DCF0)
void RGE_Command::SendWaypoint_43DCF0(TCmdObj** units, short n, unsigned char a3, unsigned char a4)
{
    unsigned char count = (unsigned char)n;
    int bytes = Remember_43A580(units, n, &count);
    int size = bytes + 5;
    if (units == 0 || n < 1)
        return;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    if (c == 0)
        return;
    if (bytes > 0) {
        int* dst = (int*)(c + 5);
        for (int i = 0; i < n; i++) {
            if (units[i])
                dst[i] = units[i]->id_04;
            else
                dst[i] = -1;
        }
    }
    c[0] = 0x10;
    c[1] = (unsigned char)comm_25c0->GetMe_42D470();
    if (count > 0 && units[0] && units[0]->owner_0c->Get_48F970())
        c[1] = 0;
    c[2] = count;
    c[3] = a3;
    c[4] = a4;
    if (Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0))
        i_2c = 1;
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DDF0 — send a kind-0x1F command: n ids, then two m-byte arrays.
MATCH_FUNC(0x43DDF0)
void RGE_Command::Send1F_43DDF0(int* ids, short n, short m, unsigned char* a,
                                   unsigned char* b, int flag)
{
    int size = (m + n * 2) * 2 + 3;
    if (ids == 0 || n < 1)
        return;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 3);
    unsigned char* pa = c + n * 4 + 3;
    unsigned char* pb = c + m + n * 4 + 3;
    if (c == 0)
        return;
    int i;
    for (i = 0; i < n; i++)
        dst[i] = ids[i];
    for (i = 0; i < m; i++) {
        pa[i] = a[i];
        pb[i] = b[i];
    }
    c[0] = 0x1f;
    c[1] = (unsigned char)n;
    c[2] = (unsigned char)m;
    Submit_43D4A0(c, size, flag);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DEC0 — send a kind-0x12 command for the n units.
MATCH_FUNC(0x43DEC0)
void RGE_Command::SendStance_43DEC0(TCmdObj** units, short n, unsigned char a3)
{
    if (units == 0 || n < 1)
        return;
    int size = n * 4 + 3;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 3);
    if (c == 0)
        return;
    for (int i = 0; i < n; i++)
        dst[i] = units[i] ? units[i]->id_04 : -1;
    c[0] = 0x12;
    c[1] = (unsigned char)n;
    c[2] = a3;
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43DF60 — send a kind-0x13 command for the n units on target.
MATCH_FUNC(0x43DF60)
void RGE_Command::SendGuard_43DF60(TCmdObj** units, short n, TCmdObj* target)
{
    if (units == 0 || n < 1 || target == 0)
        return;
    int size = n * 4 + 8;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 8);
    if (c == 0)
        return;
    for (int i = 0; i < n; i++)
        dst[i] = units[i] ? units[i]->id_04 : -1;
    c[0] = 0x13;
    c[1] = (unsigned char)n;
    *(int*)(c + 4) = target->id_04;
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E010 — send a kind-0x14 command for the n units on target.
MATCH_FUNC(0x43E010)
void RGE_Command::SendFollow_43E010(TCmdObj** units, short n, TCmdObj* target)
{
    if (units == 0 || n < 1 || target == 0)
        return;
    int size = n * 4 + 8;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 8);
    if (c == 0)
        return;
    for (int i = 0; i < n; i++)
        dst[i] = units[i] ? units[i]->id_04 : -1;
    c[0] = 0x14;
    c[1] = (unsigned char)n;
    *(int*)(c + 4) = target->id_04;
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E0C0 — send a kind-0x15 command for the n units with k (a, b) pairs.
MATCH_FUNC(0x43E0C0)
void RGE_Command::SendPatrol_43E0C0(TCmdObj** units, short n, unsigned char k, int* a, int* b)
{
    if (units == 0 || n < 1 || k == 0)
        return;
    int size = n * 4 + 0x54;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 0x54);
    if (c == 0)
        return;
    int i;
    for (i = 0; i < n; i++)
        dst[i] = units[i] ? units[i]->id_04 : -1;
    c[0] = 0x15;
    c[1] = (unsigned char)n;
    c[2] = k;
    for (i = 0; i < k; i++) {
        ((int*)(c + 4))[i] = a[i];
        ((int*)(c + 0x2c))[i] = b[i];
    }
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E1A0 — send a kind-0x16 command for the n units.
MATCH_FUNC(0x43E1A0)
void RGE_Command::Send16_43E1A0(TCmdObj** units, short n, int a3, int a4)
{
    if (units == 0 || n < 1)
        return;
    int size = n * 4 + 0xc;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 0xc);
    if (c == 0)
        return;
    for (int i = 0; i < n; i++)
        dst[i] = units[i] ? units[i]->id_04 : -1;
    c[0] = 0x16;
    c[1] = (unsigned char)n;
    *(int*)(c + 4) = a3;
    *(int*)(c + 8) = a4;
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E240 — send a kind-0x17 command for the n units.
MATCH_FUNC(0x43E240)
void RGE_Command::SendFormation_43E240(TCmdObj** units, short n, unsigned char a3, int a4)
{
    if (units == 0 || n < 1)
        return;
    int size = n * 4 + 8;
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, size);
    int* dst = (int*)(c + 8);
    if (c == 0)
        return;
    for (int i = 0; i < n; i++)
        dst[i] = units[i] ? units[i]->id_04 : -1;
    c[0] = 0x17;
    c[1] = (unsigned char)n;
    c[2] = a3;
    *(int*)(c + 4) = a4;
    Submit_43D4A0(c, size, units[0] ? units[0]->owner_0c->player_id : 0);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E2E0 — send a kind-0x18 command.
MATCH_FUNC(0x43E2E0)
void RGE_Command::Send18_43E2E0(unsigned char a1, int a2)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 8);
    if (c == 0)
        return;
    c[0] = 0x18;
    c[1] = a1;
    *(int*)(c + 4) = a2;
    Submit_43D4A0(c, 8, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E320 / 0x43E360 / 0x43E3A0 / 0x43E400 / 0x43E440 — player commands
// 0x19, 0x1A, 0x1C, 0x1D and 0x1E (player byte at +1, dword arguments from
// +4; 0x1C carries a trailing byte at +0x18).
MATCH_FUNC(0x43E320)
void RGE_Command::Send19_43E320(unsigned char a1, int a2, int a3)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 0xc);
    if (c == 0)
        return;
    c[0] = 0x19;
    c[1] = a1;
    *(int*)(c + 4) = a2;
    *(int*)(c + 8) = a3;
    Submit_43D4A0(c, 0xc, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
MATCH_FUNC(0x43E360)
void RGE_Command::Send1A_43E360(unsigned char a1, int a2)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 8);
    if (c == 0)
        return;
    c[0] = 0x1a;
    c[1] = a1;
    *(int*)(c + 4) = a2;
    Submit_43D4A0(c, 8, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
MATCH_FUNC(0x43E3A0)
void RGE_Command::Send1C_43E3A0(unsigned char a1, int a2, int a3, int a4, int a5,
                                   int a6, unsigned char a7)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 0x1c);
    if (c == 0)
        return;
    c[0] = 0x1c;
    c[1] = a1;
    *(int*)(c + 4) = a2;
    *(int*)(c + 8) = a3;
    *(int*)(c + 0xc) = a4;
    *(int*)(c + 0x10) = a5;
    *(int*)(c + 0x14) = a6;
    c[0x18] = a7;
    Submit_43D4A0(c, 0x1c, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
MATCH_FUNC(0x43E400)
void RGE_Command::Send1D_43E400(unsigned char a1, int a2)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 8);
    if (c == 0)
        return;
    c[0] = 0x1d;
    c[1] = a1;
    *(int*)(c + 4) = a2;
    Submit_43D4A0(c, 8, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
MATCH_FUNC(0x43E440)
void RGE_Command::Send1E_43E440(unsigned char a1, int a2, int a3)
{
    unsigned char* c = (unsigned char*)calloc_5F8FF0(1, 0xc);
    if (c == 0)
        return;
    c[0] = 0x1e;
    c[1] = a1;
    *(int*)(c + 4) = a2;
    *(int*)(c + 8) = a3;
    Submit_43D4A0(c, 0xc, a1);
}
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
#ifndef MATCHED_NATIVE
// Sweep 2: permuter --loose --types no gain; flipped / cached-settings forms
// of the second +0x534 check: no change.
// w8: original evaluates comm->cmdLog first (rr edx) in the 2nd check but
// world first in the 1st; int/short locals, inline LocalId, unary +: no change.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 5 instructions differ (was 14; permute: parenthesised o->x_38). Left: comm->cmdLog vs world load order in the second +0x534 check and bucket register scheduling.
// W12: `x = o->x_38; y = o->y_3c;` without parens gives the original's mov/mov copies but shifts
// the push registers (14-15); `y = (o->y_3c); x = o->x_38;` 7. Kept the permuter form (5).
// 2026-12-21: with the binary's `x = o->x_38; y = o->y_3c;` (15) every later diff is one rr phase
// break at the second +0x534 check (pickdiff: the original makes one pick fewer there; it loads comm
// into edx before world); cl/v534/ps/flipped locals for that check 15-16; pickwhatif pairs: best 3,
// no MATCH, so a pick-count source change at L2621 plus another register difference.
// 2026-12-21 (wave 4, 5): slot pointer / inline accessor / named local for the cmdLog or curr_player
// side of the second +0x534 check, crossed with the x/y copy forms: 5 at best.
WIP_FUNC(0x43E480)
void RGE_Command::Target_43E480(int id, int id2, float x, float y)
{
    TCommandLog* ps = comm_25c0->cmdLog_1610;
    if (ps->playing_4 <= 0 || ps->field_528 == 0)
        return;
    int changed;
    if (id == -1 && id2 == -1)
    {
        id = target_14;
        if (id == -1)
            return;
        id2 = -1;
        if (target_18 != -1)
        {
            target_18 = -1;
            changed = 1;
        }
        else
            changed = 0;
        if (timeGetTime() - time_1c < 2500)
            return;
        time_1c = timeGetTime();
    }
    else
    {
        if (id != target_14 && timeGetTime() - time_20 < 400
            && comm_25c0->cmdLog_1610->field_534 != world_04->curr_player_94)
            return;
        time_20 = timeGetTime();
        if (id != -1)
        {
            changed = id != target_14;
            target_14 = id;
        }
        else
            changed = 0;
        target_18 = id2;
    }
    if (id < 0)
        return;
    TCmdObj* o = ((TCmdObj*)world_04->GetObject_5EA420(id));
    if (o == 0)
        return;
    if (o->owner_0c->player_id != world_04->curr_player_94)
        return;
    TCmdPlayer* p = ((TCmdPlayer**)world_04->players_4c)[world_04->curr_player_94];
    p->ClearSel_4AD800();
    p->AddSel_4AD5A0(o, changed);
    if (x >= 0.0f && y >= 0.0f)
    {
        TCmdSnd* snd = (TCmdSnd*)g_game_6645c4->slot_011();
        if (snd)
            snd->Play_5E2760(0xb91, x, y, 0, -1, 1);
    }
    else if (id2 > -1)
    {
        TCmdSnd* snd = (TCmdSnd*)g_game_6645c4->slot_011();
        if (snd)
            snd->Ping_5D3AA0(id2, 0x5dc, 2, 2);
    }
    if (comm_25c0->cmdLog_1610->field_534 == world_04->curr_player_94)
        return;
    if (x < 0.0f || y < 0.0f)
    {
        if (id2 > -1 && ((TCmdObj*)world_04->GetObject_5EA420(id2)) != 0)
            o = ((TCmdObj*)world_04->GetObject_5EA420(id2));
        y = o->y_3c;
        x = (o->x_38);
    }
    int dx = abs((int)(p->view_x_168 - x));
    int dy = abs((int)(p->view_y_16c - y));
    if (dx > 14 || dy > 14)
        p->Jump_4ACA30(x, y, 1);
    else if (dx > 2 || dy > 2)
        p->Scroll_4AED80(x, y);
}
#endif
#undef V4_43BC60

#ifndef MATCHED_NATIVE
#define V4_43BC60(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
#endif
// 0x43E710 — target callback: forward the first id of a non-empty list.
MATCH_FUNC(0x43E710)
void RGE_Command::Target_43E710(int* ids, int count, int a3, float x, float y)
{
    if (count > 0)
        Target_43E480(ids[0], a3, x, y);
}
#undef V4_43BC60
