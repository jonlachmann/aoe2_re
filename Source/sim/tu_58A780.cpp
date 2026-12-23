// tu_58A780.cpp: TU254 of the original link order (0x58A780-0x58AA50), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62AAE0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62AAE0.cpp
#include "ptrint.h"
#include "C_vt62AAE0.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "sim/C_vt62B5A0.hpp"   // TRIBE_Player fields past the RGE_Player's 0x102C

// ---- 0x58A780-0x58A9D0: the taunt/chat sound helper (S58A780, at the game
// object +0x?) and the 0x58AA50 constructor (formerly in sim/free_sim.cpp).
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "C_cluster_520720.hpp"
#include "sim/C_cluster_520CE0.hpp"
// 0x58A780 — copy the 0x6645C4-derived name at +0x1776 into +0x113, then run
// the two +0x58Axxx helpers and return this.
#pragma intrinsic(strcpy)
#include "sim/S58A780.hpp"   // S58A780 / S58SetBulk

void sub_58A9A0();

#include "ui/C_cluster_4ED280.hpp"

// 0x58A810 — chat line hook: "!MUTE" / "!NOMUTE" (case-insensitive prefix,
// only when `cmd`) set +0x194; unless muted, a leading number plays taunt n.
extern "C" int __cdecl sub_5FD067_atoi(const char* s);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
struct T58A8B0Find { unsigned int attrib, t_create, t_access, t_write, size; char name[260]; };

// 0x58A9A0 — delete the four sound objects (dtor 0x520740).
class T58A9A0Snd { public: ~T58A9A0Snd(); };

#include "sim/S58AObj.hpp"   // S58AObj

// 0x58AA50 — two-argument constructor wrapper installing vtable 0x62AAE0.
extern char g_vt_62AAE0;
#include "game/C_vt61E8A0.hpp"   // base command object (ctor 0x43A380, dtor 0x43A3F0)

// 0x58AD40 — execute command 0x64 (research/train at a building): charge the
// player, clear the object's pending flag, start the order through slot
// +0x36C unless busy; otherwise tell the player (slot +0x16C) it failed.
#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define VD100(p) VD10(p##0) VD10(p##1) VD10(p##2) VD10(p##3) VD10(p##4) VD10(p##5) VD10(p##6) VD10(p##7) VD10(p##8) VD10(p##9)

#include "ui/C_vt622368.hpp"   // folded: T58ACE0Player

#include "sim/T58AD40Action.hpp"   // T58AD40Action
class T58AD40Ai;
class T58AD40Unit;
#include "sim/T58AD40Tech.hpp"   // T58AD40Tech
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "sim/T58AD40Ai.hpp"   // T58AD40Ai
#include "sim/T58AD40Owner.hpp"   // T58AD40Owner
#include "sim/T58AD40Unit.hpp"   // T58AD40Unit

// 0x58B050 — execute command 0x66 (build/order with a unit list): charge the
// player, check a usable unit, then queue (slot +0x160) or place the
// building (tech slots +0x24/+0x68) and send the units to it (slot +0xA0).
// Remaining diff: scheduling of the b->b21c store vs the 0x43E710 pushes and
// the final loop's count copy register (ecx vs edx). Tried bid/flag locals,
// &ids[0], pointer-walk loop; an `id` local in the last loop fixed its body.
// w11: comma store inside the ids argument: no change (C1 hoists it).
// w8: the original makes one round-robin pick fewer here (the c->ids lea gets
// eax with cl still live); bid/comma/ids-local/char* store forms: no change.
#include "app/C_vt61CE24.hpp"   // folded: T58B050Obj
class T58B050Player;
#include "sim/T58B050Tech.hpp"   // T58B050Tech
#include "sim/T58B050Player.hpp"   // T58B050Player

// ---- packet executors 0x58B870-0x58D8B0 and senders 0x58D950-0x58E3E0 (formerly
// C_vt62AAE0_exec.cpp); the view class T62AAE0X mirrors TRIBE_Command (+0x04 world).
#include "sim/C_vt62C1E0.hpp"   // g_game_6645c4

#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define VD100(p) VD10(p##0) VD10(p##1) VD10(p##2) VD10(p##3) VD10(p##4) VD10(p##5) VD10(p##6) VD10(p##7) VD10(p##8) VD10(p##9)

#include "sim/T62AAE0XTech.hpp"   // T62AAE0XTech
#include "sim/T62AAE0XType.hpp"   // T62AAE0XType
class T62AAE0XObj;
#include "sim/T62AAE0XPlayer.hpp"   // T62AAE0XPlayer
#include "sim/T62AAE0XObj.hpp"   // T62AAE0XObj
#include "ui/C_vt6213C0.hpp"   // folded: T62AAE0XMap2
class T62AAE0XGroup;
#include "sim/T62AAE0XObst.hpp"   // T62AAE0XObst
#include "sim/T62AAE0XWorld.hpp"   // T62AAE0XWorld

// The game object (TRIBE_Game) as these executors use it.
#include "ui/C_scr_game.hpp"   // folded: T62AAE0XMap
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg

// T62AAE0X (the former view of this class) is folded into TRIBE_Command; the
// executors below see the world and the objects through these views:
#define world_4x ((T62AAE0XWorld*)(T62AAE0World*)world_4)
#define FindX(id) ((T62AAE0XObj*)Find_43A700(id))

#define PB(o) (*(unsigned char*)(c + (o)))
#define PC(o) (*(char*)(c + (o)))
#define PS(o) (*(short*)(c + (o)))
#define PI(o) (*(int*)(c + (o)))
#define PF(o) (*(float*)(c + (o)))

#include "sim/C_vt627094.hpp"   // folded: T58B360Obj

// 0x58BA90 — execute command 0x67 (misc, sub-kind at +1): 0 diplomacy
// stance (float +8 -> 4/3/2) with notify 8, 1 game speed, 2 player slot
// +0x78, 4 set the game's +0x9DC, 5 player 0x4AD420 (+0x16C6 table), 6
// world 0x5CD1C0, 8 sync error (temp screen + save "syncerr%d.gam"), 9
// player +0x1BFC and cancel its type-0x50 units' +0x1EE (notify 0x7D), 10
// player 0x5A3810(3, g_flt_400_62aadc), 11 player AI settings (+0x16C4.. by +4).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_vt622368.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // C_TribeWorld
extern int g_flt_400_62aadc;
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
#include "engine-late/C_vt62D238.hpp"   // folded: T58BA90World
#endif

#ifndef MATCHED_NATIVE   // view keeps a raw world pointer at +0x04
// 0x58BF30 — command 108 (vtable 0x62AAE0 slot +0x14): tribute amount of
// resource res from player from to player to; the fee (rate * amount when the
// amount is positive) is charged on top and both are capped by the sender's
// stock. Updates the tribute statistics (0x35/0xAF/0xAB, per-player 0x66../
// 0x9C..), notifies the game (msg 7) and the receiver (slot +0x11C).
// The two fee products take their operand order from inline accessors:
// amt * Rate() loads rate first, Val(have) * rate loads *have first.
extern double g_dbl_0_61c690;

#endif

#include "sim/T62AAE0XGroup.hpp"   // T62AAE0XGroup
#include "game/C_cluster_43EB70.hpp"   // T43EB70 unit-grouping helper, T6670AC
extern T43EB70 g_unit_grouper_665660;          // unit grouping helper
extern T6670AC g_order_group_ids_6670ac;
extern int g_group_order_stamp_669554;              // group order stamp
// Remaining diff: register allocation from the top: the original keeps n in
// ebx up to the 0x43ECC0 call and starts the group loop counter there; ours
// spills n after the kind-6 check and hoists `i = 0` into ebx as a zero
// register (target = 0, count = 0, push 0), which reshuffles the rest; the
// per-kind switch below is shape-identical. Tried goto/flag/index forms of
// the kind-6 check, separate or shared loop vars, ids vs c+0x18 for the
// call, permute.py (no gain). W11: no `ids` local at all (c+0x18 in every
// loop) 297 -> 329. ralog: n splits into two webs (prio 22/14) below the
// kind-6 loop; the original keeps n in ebx through the Build call and only
// then zeroes ebx for i (ours: i/zero coalesced into ebx at `target = 0`).

extern char g_str_silence_659E78[];
MATCH_FUNC(0x58A780)
S58A780* S58A780::Init_58A780(int a1)
{
    strcpy(name_113, g_game_6645c4->progInfo_24->dir_1776);
    M_58A9D0(a1);
    M_58A7F0(0);
    return this;
}

#pragma function(strcpy)
MATCH_FUNC(0x58A7E0)
void sub_58A7E0()
{
    sub_58A9A0();
}

MATCH_FUNC(0x58A7F0)
void S58SetBulk::SetInt_58A7F0(int v)
{
    *(int*)((char*)this + 0x194) = v;
}

MATCH_FUNC(0x58A800)
int T4ED280Bulk::M_58A800()
{
    return *(int*)((char*)this + 0x194);
}

MATCH_FUNC(0x58A810)
int S58A780::Chat_58A810(char* text, char cmd)
{
    if (strnicmp_6000C0(text, "!MUTE", strlen("!MUTE")) == 0 && cmd)
        M_58A7F0(1);
    if (strnicmp_6000C0(text, "!NOMUTE", strlen("!NOMUTE")) == 0 && cmd)
        M_58A7F0(0);
    if (mute_194)
        return 0;
    int n = Num_58A970(text);
    if (n)
        Play_58A8B0(n);
    return n;
}

#pragma function(strlen)
// 0x58A8B0 — play taunt n: find "<name>NN*.mp3" and hand "<name><file>" to the
// sound manager (g_game_6645c4+0x90: 0x521090 then 0x5215F0).
MATCH_FUNC(0x58A8B0)
int S58A780::Play_58A8B0(int n)
{
    char buf[0x80];
    char spec[0x80];
    T58A8B0Find fd;
    if (mute_194 == 0 && name_113 && n) {
        sub_5FCE14(spec, "%s%.2d*.mp3", name_113, n);
        if (findfirst_5FEB15(spec, &fd) != -1) {
            sub_5FCE14(buf, "%s%s", name_113, fd.name);
            TSound_Driver* s = g_game_6645c4->soundManager_90;
            if (s)
                return s->Play_5215F0(s->LoadEx_521090((PTRINT)buf, 1, 1, 2));
        }
    }
    return 0;
}

// 0x58A970 — taunt number of a chat line (optional leading '!'); 0 above 999.
MATCH_FUNC(0x58A970)
int S58A780::Num_58A970(char* text)
{
    if (*text == '!')
        text++;
    int n = sub_5FD067_atoi(text);
    if (n == 0)
        return n;
    return n > 999 ? 0 : n;
}

MATCH_FUNC(0x58A9A0)
void S58A780::Free_58A9A0()
{
    for (int i = 0; i < 4; i++) {
        if (snd_00[i]) {
            delete (T58A9A0Snd*)snd_00[i];
            snd_00[i] = 0;
        }
    }
}

MATCH_FUNC(0x58A9D0)
int S58A780::M_58A9D0(PTRINT a1)
{
    for (int i = 0; i < 4; i++)
    {
        S58AObj* p = new S58AObj(a1, (PTRINT)g_str_silence_659E78, -1);
        *(PTRINT*)((char*)this + i * sizeof(void*)) = (PTRINT)p;
    }
    return 1;
}
