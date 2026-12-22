// Com_hand.cpp: TU046 of the original link order (0x425490-0x433550), low confidence; name: FILE.
// Classes: nv:0x426110 nv:0x424BE0 nv:0x42A9F0 nv:0x42AEE0 nv:0x426600 nv:0x428C20
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_42A9F0.cpp, Source/game/C_cluster_42AEE0.cpp, Source/game/C_cluster_4328E0.cpp, Source/game/C_global_66451C.cpp, Source/game/C_global_669558.cpp, Source/game/free_game.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/C_global_66451C.cpp
#include "globals.hpp"   // structure pass 2: named guest data
#include "ui/C_cluster_4BDE90.hpp"
#include "crt/crt_callees.hpp"
#include "C_global_66451C.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "game/C_cluster_437740.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt622060.hpp"
#include "game/S438120.hpp"
#include "game/Sc439CB0.hpp"
#include "crt/win32_imports.hpp"

#ifndef MATCHED_NATIVE

// 0x425530 — "[%d] %s - %s" player label (0x42DB70 name, 0x425570 state)
// into the +0xFC5 buffer.
typedef int (__cdecl *Sprintf3_425530)(char* buf, const char* fmt, int a, char* b, char* c);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);  // sprintf

// 0x425570 — player state string (ids 0x4B0..0x4B4) into the 0x665320 buffer.
extern char g_665320[0x20];

// 0x425650 — two one-argument stores through the +0x15fc subobject.
extern "C" void* cv_s47_15fc;
extern "C" int cv_ui_425650;

// Comm-object members that forward an int arg to a field-owned object.
extern "C" int cv_ui_425680;

extern "C" void* cv_s47_15f8;
extern "C" int cv_ui_4256a0;

// 0x4260C0 — clear constructor of the 0x18-byte +0x1DDC rows (0x425750's vector).

// 0x426110 — teardown of the comm object: shut DirectPlay down, delete the
// dialogs, the recorder, log every still-pending message slot, free the
// name tables and the two row vectors, CoUninitialize, delete the owned
// objects and close the +0x1650 dialog (0x4254F0).
// Row-loop SIB order ([iv+rows]): a named field pointer `rp` whose C2 id is
// pushed to 8 by the dead `pad0` (SIB rule, docs/matching.md).
struct V426110 { virtual ~V426110(); };
struct R426110 { int f[14]; ~R426110(); };
struct R426110b { int f[6]; ~R426110b(); };
struct D4371A0 { ~D4371A0(); };
struct D433750 { ~D433750(); };
struct D4382B0 { ~D4382B0(); };
struct D439D40 { ~D439D40(); };
struct D4378C0 { ~D4378C0(); };
extern void __cdecl sub_4378C0(int a1, ...);
extern int g_669558;
typedef void (__cdecl *Log13Fn_426110)(int h, const char* s, int i, int ser, int len,
    int a, int b, int c, int d, int e, int f, int g, int h2);

// 0x4262E0 — for every live slot whose DirectPlay name still resolves,
// broadcast message 0x4B {slot, id, ?, turn}; slots without the +0x13BC flag
// are dropped (0x429770) and logged.
struct IDP4262E0 {
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08();
    virtual void __stdcall V0C(); virtual void __stdcall V10(); virtual void __stdcall V14();
    virtual void __stdcall V18(); virtual void __stdcall V1C(); virtual void __stdcall V20();
    virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38();
    virtual void __stdcall V3C(); virtual void __stdcall V40(); virtual void __stdcall V44();
    virtual void __stdcall V48(); virtual void __stdcall V4C(); virtual void __stdcall V50();
    virtual long __stdcall GetPlayerName(int id, void* buf, unsigned long* size);
};
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
extern int g_665340;
typedef void (__cdecl *Log3Fn_4262E0)(int h, int lvl, const char* s);
struct Msg4262E0 {
    int slot;
    int id;
    int unk;
    unsigned int turn;
};
#endif

// 0x427120 — receive pump: with a session (+0x10E4), drain pending messages
// when DirectPlay reports some (GetMessageCount, slot +0x44 of 0x665340 for
// player 0x665348; an error goes to the +0x1604 reporter as "MsgWait"), then
// flush (0x42B3F0, +0x1DCC) and run 0x427410(0).
extern int g_665348;              // DirectPlay local player id
extern int g_665340;              // IDirectPlay interface
#ifndef MATCHED_NATIVE
#include "game/C_cluster_424BC0.hpp"
struct IDP427120 {
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08();
    virtual void __stdcall V0C(); virtual void __stdcall V10(); virtual void __stdcall V14();
    virtual void __stdcall V18(); virtual void __stdcall V1C(); virtual void __stdcall V20();
    virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38();
    virtual void __stdcall V3C(); virtual void __stdcall V40();
    virtual long __stdcall GetMessageCount(int id, unsigned long* count);
};

// 0x4266D0 — set the save checksum to 42 (logged), refresh the +0x26B0
// header from the 0x66450C store (0x439410), refill it (0x432470), mark it
// in use and not yet valid, and store it back (0x439BD0).
class T4266D0 {
public:
    void Default_439410(void* rec);     // 0x439410
    void SaveAuto_439BD0(void* rec);     // 0x439BD0
};
extern int g_saved_game_list_66450c;
typedef void (__cdecl *Log4Fn_4266D0)(int h, int lvl, const char* fmt, int v);

#include "globals.hpp"
typedef void (__cdecl *Log2Fn_426740)(int, int);
typedef void (__cdecl *Log4Fn_426740)(int, int, int, int);
typedef void (__cdecl *Log6Fn_426740)(int, int, int, int, int, int);

class T426740Panel;
class T426740Com {
public:
    T426740Com(T426740Panel* w, int a, int b, int c);
    char pad_00[0xa50];
    void Tick_45C100();
    int DropRecommended_45BEE0(unsigned int i);
    int IsHostOrCandidate_45C790();
    int M_45C4E0();
    void Close_45C880();
    int CanSave_45C6E0(char* buf, int* n);
};
class T426740Q {
public:
    unsigned char M_438880();
    unsigned char M_438C00();
    void SetPlayerSpeed_438550(unsigned int id, unsigned char a, unsigned char b);
    int GetBufLeft_438680();
    int M_438730(unsigned int t);
    void M_438690();
    void M_438820();
    void StartTurn_438700();
    void AdjustSpeed_438C50(int* a, int* b, int c);
    int M_438640();
};
class T426740Q2 { public: void Tick_439F40(unsigned int t); };
class T426740Panel { public: void ShowPause_4DB790(int a, int b); };
extern unsigned long g_665354;
extern unsigned long g_772a80;
extern int g_75ff38;

struct T426740Pkt { char type; int v; unsigned char a; unsigned char b; short pad; };

class S426740 {
public:
    char pad_00[0x1c];
    int field_1c;
    char pad_20[0x10c8 - 0x20];
    unsigned int field_10c8;      // turn
    char pad_10cc[0x10e0 - 0x10cc];
    unsigned int field_10e0;
    int field_10e4;
    int field_10e8;
    unsigned int field_10ec;
    char pad_10f0[0x12d0 - 0x10f0];
    unsigned long field_12d0;
    char pad_12d4[0x12d8 - 0x12d4];
    unsigned short field_12d8;
    char pad_12da[0x1344 - 0x12da];
    unsigned long field_1344[1];
    char pad_1348[0x15f8 - 0x1348];
    T426740Q* field_15f8;
    T426740Q2* field_15fc;
    char pad_1600[0x160c - 0x1600];
    int field_160c;
    char pad_1610[0x1e38 - 0x1610];
    int field_1e38;
    char pad_1e3c[0x1e70 - 0x1e3c];
    unsigned char field_1e70;
    char pad_1e71[0x203c - 0x1e71];
    unsigned int field_203c[1];
    char pad_2040[0x206c - 0x2040];
    T426740Com* field_206c;
    unsigned long field_2070;
    char pad_2074[0x20bc - 0x2074];
    int field_20bc;
    char pad_20c0[0x20f0 - 0x20c0];
    unsigned long field_20f0;
    unsigned int field_20f4;
    int field_20f8;
    char pad_20fc[0x26c8 - 0x20fc];
    int field_26c8;
    char field_26cc[0x46b8 - 0x26cc];
    int field_46b8;
    char pad_46bc[0x4700 - 0x46bc];
    T426740Panel* field_4700;
    char pad_4704[0x4760 - 0x4704];
    int field_4760;
    int field_4764;
    unsigned int field_4768[20];
    unsigned int field_47b8;
    unsigned long field_47bc;
    unsigned int field_47c0;

    int DebugLine_42D6C0(int k);
    void ReceivePump_427120();
    void M_433350();
    void TimeoutNoRoute_431CE0();
    void TxMessage_42BAF0(int a, int b, void* p, int n, int c);
    int AllReachedTurn_42AAF0();
    int IsHumanPlayer_42D610(unsigned int i);
    void Kick_42F940(unsigned int i);
    void PingIdlePlayers_427410(int a);
    int GetMe_42D470();
    void KillAnyMissingPlayers_4262E0();
    void M_431F50(char* buf, int n);
    void MakeSaveName_426F50(char* buf, int a, int b);
    void IssueSave_432A60(char* buf, int a);
    void M_4256A0(int a);
    void CheckPlayerStopTurn_428AF0(unsigned int t);
    int StartTurn_426740(unsigned int arg);
};

// 0x426740 — per-turn multiplayer sync tick (catalog size 704 is wrong: the body
// runs to 0x426F08, 1992 bytes; 0x426A00/0x426A22 are interior labels).
// 2026-12-21 (blk 94 -> MATCH): the +0x149C panel read through an inline accessor
// (both sites), `dt = now2 - t` named (t then loses ecx to the last piece like the
// original), `int me = GetMe()` (SIB order), the CanSave fail as an else-arm return
// (shares the original's `return 0` block) and its out value in its own local `n`
// (the new() temp then packs into flag's slot).
static inline TRIBE_Screen_Game* Scr426740() { return g_game_6645c4->screen_game_149c; }

// 0x426F50 — build a saved-game title "<name> - <date> <time><ext>": name
// defaults to string 0x26E1, ext is ".mgs" when a3 is set.
typedef int (__cdecl *Sprintf0_426F50)(char* buf, const char* fmt);
typedef int (__cdecl *Sprintf1_426F50)(char* buf, const char* fmt, char* a);
typedef int (__cdecl *Sprintf2_426F50)(char* buf, const char* fmt, char* a, char* b);
typedef int (__cdecl *Sprintf4_426F50)(char* buf, const char* fmt, char* a, char* b, char* c, char* d);

#ifndef MATCHED_NATIVE
// 0x427080 — GTD receive trace (only while GTD is on).
typedef void (__cdecl *Log9Fn_427080)(int h, const char* fmt, int a, int b, int c,
                                      int d, int e, int f, int g);

// 0x4270D0 — format the five timing/stat values into the static 0x664F20
// buffer and return it.
extern char g_664F20[];
extern int g_665344;
typedef int (__cdecl *Sprintf7Fn_4270D0)(char* buf, const char* fmt, int a, int b,
                                         int c, int d, int e);
#endif

// 0x427200 — drain DirectPlay: peek (Receive flag 8) for the size, receive
// into the +0x24 buffer, count bytes/messages, hand system messages (from 0)
// to 0x429A50 and the rest to 0x427600 until DPERR_NOMESSAGES; slow calls are
// logged.
// 2026-12-21 MATCH (blk 18 -> 0): `char* p = buf_24;` is a function-scope local set before the
// GetMessageCount call, not a loop-body local. Live across the loop, C2 rematerialises it per use
// (`lea ebx,[ebp+0x24]` in the body, a fresh `lea eax` at the 0x427600 call) instead of keeping one
// CSE temp of this+0x24 in edi, which also gave t/hr their original registers.
struct IDP427200 {
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08();
    virtual void __stdcall V0C(); virtual void __stdcall V10(); virtual void __stdcall V14();
    virtual void __stdcall V18(); virtual void __stdcall V1C(); virtual void __stdcall V20();
    virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38();
    virtual void __stdcall V3C(); virtual void __stdcall V40();
    virtual long __stdcall GetMessageCount(int id, unsigned long* count);
    virtual void __stdcall V48(); virtual void __stdcall V4C(); virtual void __stdcall V50();
    virtual void __stdcall V54(); virtual void __stdcall V58(); virtual void __stdcall V5C();
    virtual void __stdcall V60();
    virtual long __stdcall Receive(int* from, int* to, unsigned long flags, void* data, unsigned long* size);
};
#define DP_427200 (*(IDP427200**)&g_665340)
typedef void (__cdecl *Log3Fn_427200)(int h, const char* fmt, unsigned long v);
typedef void (__cdecl *Log4Fn_427200)(int h, const char* fmt, unsigned long a, int b);

// 0x427490 — send ping message '1' {now} to one slot (or everyone when 0),
// stamping +0x1394; returns 1 when 0x427550 succeeded.
struct Msg664F18 {
    char type;
    unsigned long time;
};
extern Msg664F18 g_664f18;
#include <string.h>
#include "game/S422D50.hpp"

// IDirectPlay4 view: Send is slot 0x68.
struct IDP427510 {
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08();
    virtual void __stdcall V0C(); virtual void __stdcall V10(); virtual void __stdcall V14();
    virtual void __stdcall V18(); virtual void __stdcall V1C(); virtual void __stdcall V20();
    virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38();
    virtual void __stdcall V3C(); virtual void __stdcall V40(); virtual void __stdcall V44();
    virtual void __stdcall V48(); virtual void __stdcall V4C(); virtual void __stdcall V50();
    virtual void __stdcall V54(); virtual void __stdcall V58(); virtual void __stdcall V5C();
    virtual void __stdcall V60(); virtual void __stdcall V64();
    virtual long __stdcall Send(int from, int to, unsigned long flags, void* data, unsigned long size);
};
#define DP_427510 (*(IDP427510**)&g_665340)
typedef void (__cdecl *Log2Fn_427550)(int h, const char* s);
typedef void (__cdecl *Log3Fn_427550)(int h, int lvl, const char* s);

// 0x427600 — evaluate one received player message: file transfer (0x42FDB0)
// and '5' game messages (0x432D70) first, then by type byte: 'I' host quit,
// 'Z' shared settings from the host, '@' ignore, '{' chat, unknown sender ->
// 'A' nack, 'K' kill, 'C' chat filter, 'A' GTD ack, 'R' ready, '1'/'2' ping/
// pong, '3'/'4' debug ping, '?' missing player, 'Y' resync; the rest goes
// through the GTD serial check (+0x1DE0) to 0x4284B0. Returns 1 handled, 0 not.
// WIP (6 lines, register naming only): in the 'Z' host-options copy the original
// caches h.size in ebx and h.data in edx (`mov ebx,[esp+0x2c]; cmp ebx,0x20c` ...
// `mov edx,[esp+0x28]; mov esi,edx` ... `lea eax,[edx+0x20c]`); ours swaps them.
// Tried: size/data locals, struct assign of the 0x20C block, compare operand
// order, header id as char, malloc-before-size order, permute.py (4x60).
// Batch 44: swapped compare operands, `0x20c + field`, `&data[0x20c]`, a src
// local, `size - 0x20c >= field`: no change.
#ifndef MATCHED_NATIVE
struct R427600 { char t; int v; };                   // 8-byte ping / nack reply
struct H427600 { int id; unsigned int size; char* data; }; // 'Z' header (+0x0C settings)
struct P427600 { char pad_00[0x6c]; unsigned short w6c; char pad_6e[6]; }; // = P429280
typedef void (__cdecl *L2_427600)(int h, const char* s);
typedef void (__cdecl *L3_427600)(int h, const char* f, int a);
typedef void (__cdecl *L4_427600)(int h, const char* f, int a, int b);
typedef void (__cdecl *L5_427600)(int h, const char* f, int a, int b, int c);
typedef void (__cdecl *L5s_427600)(int h, const char* f, int a, int b, char* c);
typedef void (__cdecl *LL3_427600)(int h, int l, const char* s);
typedef void (__cdecl *LL4_427600)(int h, int l, const char* f, int a);
typedef void (__cdecl *LL5_427600)(int h, int l, const char* f, int a, int b);
typedef int (__cdecl *S3_427600)(char* b, const char* f, int a, int c, int d);
typedef int (__cdecl *S7_427600)(char* b, const char* f, int a1, int a2, int a3, int a4, int a5,
                                 int a6, int a7);
typedef int (__cdecl *S8_427600)(char* b, const char* f, int a1, int a2, int a3, int a4, int a5,
                                 int a6, int a7, int a8);
typedef int (__cdecl *Ss2_427600)(char* b, const char* f, char* a, int c);
typedef int (__cdecl *Ss3_427600)(char* b, const char* f, char* a, int c, int d);
extern char* g_665358;                 // current message data
extern int g_66535c;                   // current message length
#define MI427600(o) (*(int*)(buf + (o)))
#endif

// 0x45B600 — the 0xA50-byte close-game-screens dialog.
class T45B600Dlg {
public:
    T45B600Dlg(void* parent, int a2, int a3, int a4); // 0x45B600
    void SetVote_45C2F0(int player, int state);             // 0x45C2F0
    char pad_0[0xa50];
};

#ifndef MATCHED_NATIVE
// 0x4284B0 — EvaluatePlayerMessage: act on one game message from `player`
// by type ('}' 0x432B70, '8' close-game vote, 'D' speed/turn, 'Q' stop
// turn, 'M' sync record, '>' command, 'S' speed schedule, 'C' chat/taunt,
// 'P'/'U'/'+'/'W' pause and resume, 'K' kill player). 0 outside a session or
// on a turn regression, else 1.
// WIP (W10): case '8' fixed by testing data[0xc] in both arms without a
// cached `vote` local (no jump threading; 7 lands in ecx) and the
// array_1095[me] SIB order by an early-numbered `me` (`int me = 0;` first,
// assigned in the && chain). Left: 'D' loads the +0x1E70 byte into eax and
// copies to ecx (original: [data+4] into eax first, byte straight into ecx);
// round-robin is one pick short at that line. Tried `t -= off`, unary plus.
// Note: the inlined FindPlayer_430F40 in 'K'
// stops VC6 holding 0 in ebp for the whole function; the open-coded search
// with `goto found` keeps the zero register.
// logic-check 2026-12-16: imms 0xe/0xe07060e = codegen: the switch byte index table past the body (original has the same 0e.. table), disassembled as code because our body is 2 bytes longer
// 2026-12-17 big-WIP wave: MATCH. 'D' written as max() (ternary) instead of
// a local clamped by if: the reported 105 was the 2-byte shift misaligning the
// byte index table; the only real diff was that load order.
extern int g_75ff38;
extern void __cdecl sub_55A0E0(int from, int to, int taunt);
typedef void (__cdecl *Log2Fn_4284B0)(int h, const char* s);
typedef void (__cdecl *Log4Fn_4284B0)(int h, const char* s, int a, int b);
typedef void (__cdecl *Log5Fn_4284B0)(int h, int lvl, const char* s, int a, int b);
typedef void (__cdecl *Log3sFn_4284B0)(int a, int b, char* s);
#endif

// 0x428AA0 — record player's stop turn (+0x13BC), telling the open
// close-game dialog (state 4) first.
#include "gfx/C_vt6203EC.hpp"

// 0x428AF0 — drop every player whose stop turn (+0x13BC) is `turn`; past
// turn 6 with no stop turns pending and no other live player, post 0x17C5.
typedef void (__cdecl *Log4Fn_428AF0)(int h, const char* fmt, int a, int b);

#ifndef MATCHED_NATIVE
#include <string.h>
// Message 'Z' header (12 bytes) in front of the shared data.
struct Hdr428C20 {
    char id;
    char pad_1[3];
    int size;
    int zero;
};
typedef void (__cdecl *Log4Fn_428C20)(int h, int lvl, const char* s, unsigned long v);
typedef void (__cdecl *Log7Fn_428C20)(int h, int lvl, const char* s, int a, int b, int c, int d);

#endif

// 0x429280 — unpack the 0x74-byte packed game-settings message into the
// 0x20C-byte settings block (bit-packed bytes widened to ints).
// The trailing per-player byte clear is a plain 10-iteration loop (memset
// and field stores pick other registers).
struct G16 { int a, b, c, d; };
struct D429280 {
    unsigned char b0; // +0x0
    unsigned char b1; // +0x1
    char pad_2[0x2];
    int f4; // +0x4
    int f8; // +0x8
    int fc; // +0xC
    unsigned char b10; // +0x10
    char pad_11[0x3];
    int f14; // +0x14
    int a18[8]; // +0x18
    int f38; // +0x38
    int f3c; // +0x3C
    unsigned char b40; // +0x40
    char pad_41[0x3];
    int f44; // +0x44
    int a48[8]; // +0x48
    int f68; // +0x68
    int f6c; // +0x6C
    int a70[8]; // +0x70
    int f90; // +0x90
    int f94; // +0x94
    int a98[8]; // +0x98
    int fb8; // +0xB8
    int fbc; // +0xBC
    int ac0[8]; // +0xC0
    int fe0; // +0xE0
    int fe4; // +0xE4
    int ae8[8]; // +0xE8
    int f108; // +0x108
    int f10c; // +0x10C
    int a110[8]; // +0x110
    int f130; // +0x130
    int a134[10]; // +0x134
    int f15c; // +0x15C
    int a160[8]; // +0x160
    int f180; // +0x180
    int f184; // +0x184
    int a188[8]; // +0x188
    int f1a8; // +0x1A8
    unsigned char b1ac[10]; // +0x1AC per-player bytes (comm +0x1FDC)
    char pad_1b6[0x6];
    int f1bc; // +0x1BC
    G16 g1c0; // +0x1C0
    int f1d0; // +0x1D0
    short w1d4; // +0x1D4
    short w1d6; // +0x1D6
    int f1d8; // +0x1D8
    int f1dc; // +0x1DC
    int f1e0; // +0x1E0
    int f1e4; // +0x1E4
    int a1e8[8]; // +0x1E8
    int f208; // +0x208
};
// Bit-packed settings bytes.
struct B1x8 { unsigned char v0 : 1, v1 : 1, v2 : 1, v3 : 1, v4 : 1, v5 : 1, v6 : 1, v7 : 1; };
struct B2x4 { unsigned char v0 : 2, v1 : 2, v2 : 2, v3 : 2; };
struct B4x2 { unsigned char lo : 4, hi : 4; };
struct B3x2 { unsigned char lo : 3, hi : 3; };
// 0x74-byte packed form of D429280 (game-settings message).
struct P429280 {
    unsigned char b0;             // +0x00 (= D +0x01)
    unsigned char b1;             // +0x01 (= D +0x08)
    char pad_2[0x2];
    int a4[8];                    // +0x04
    B1x8 f24;                     // +0x24
    unsigned char b25[8];         // +0x25
    unsigned char b2d[8];         // +0x2D
    B2x4 f35[2];                  // +0x35
    unsigned char b37[8];         // +0x37
    unsigned char b3f[8];         // +0x3F
    B4x2 f47[4];                  // +0x47
    B3x2 f4b[4];                  // +0x4B
    char pad_4f[0x1];
    int f50;                      // +0x50
    G16 g54;                      // +0x54
    int f64;                      // +0x64
    B4x2 f68;                     // +0x68
    unsigned char b69;            // +0x69
    unsigned char b6a;            // +0x6A
    char pad_6b[0x1];
    unsigned short w6c;           // +0x6C
    B4x2 f6e[4];                  // +0x6E
    char pad_72[0x2];
};

// 0x429650 — find our slot: the +0x1E44 id equal to the DirectPlay id
// becomes +0x10E0 (post 0x17C1, lobby criterion 1).
class T429650Lobby { public: void SatisfyLaunchCriteria_434460(int what); };
typedef void (__cdecl *Log4Fn_429650)(int h, const char* fmt, int a, int b);
typedef void (__cdecl *Log3Fn_429650)(int h, const char* fmt, int a);

// 0x429770 — DropDeadPlayer: flag the slot (+0x3630, clear +0x1FDC), then
// slot 0 = invalid, our own slot = 0x429700, not live = defeated (0x17BE),
// after the game started = "quit" (text 0x4BD into +0xFC5), else dropped
// before the start; post 0x17BC unless the slot has a stop turn pending.
typedef int (__cdecl *Sprintf3_429770)(char* buf, const char* fmt, int a, char* b);

// 0x429930 — send a chat line as message '{' (text at +0x11, length +0x0C,
// at most 0xFF) to the host; in a lobby-less game (+0x1C) just print it
// through the app's +0x1CC log.
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
struct Msg429930 {
    char type;                    // +0x00 '{'
    char pad_1[0xb];
    unsigned int len;             // +0x0C
    char pad_10;
    char text[0x100];             // +0x11
};
typedef void (__cdecl *Log4Fn_429930)(int h, const char* fmt, char* a, char* b);

// DirectPlay system message (DPMSG_CREATEPLAYERORGROUP / DESTROY... prefix).
struct T429A50Msg {
    unsigned int type;            // +0x00 DPSYS_*
    int playerType;               // +0x04
    int id;                       // +0x08 DPID
    int current;                  // +0x0C
    void* data;                   // +0x10
    int dataSize;                 // +0x14
    int nameSize;                 // +0x18 DPNAME
    int nameFlags;                // +0x1C
    char* shortName;              // +0x20
    char* longName;               // +0x24 "<slot digit><Y/N>..."
};
struct T429A50Drop { unsigned int slot; int id; int pad; unsigned int turn; };   // message 0x4B
typedef void (__cdecl *Log2Fn_429A50)(int h, const char* s);
typedef void (__cdecl *Log3Fn_429A50)(int h, const char* fmt, int a);
typedef void (__cdecl *Log4Fn_429A50)(int h, const char* fmt, int a, int b);
typedef void (__cdecl *Log3LFn_429A50)(int h, int lvl, const char* fmt);
typedef void (__cdecl *Log5Fn_429A50)(int h, int lvl, const char* fmt, int a, int b);
typedef void (__cdecl *Log5SFn_429A50)(int h, int lvl, const char* fmt, char* a, int b);

// 0x429A50 — DirectPlay system message: create player (pick/validate the
// slot from the long name, register it, send the shared data), destroy
// player (open the close-game dialog, drop him; the host tells everyone),
// host migration, session lost, and log lines for the rest.
static inline unsigned char Lost_429A50(TCommunications_Handler* c)
{
    int me = c->GetMe_42D470();
    return g_game_6645c4->array_1095[me];
}
// 2026-12-17 big-WIP wave (413, unchanged; the count is mostly the 2-byte
// shift misaligning our switch tables): pickwhatif --scan gives MATCH at @4+1,
// i.e. the original makes exactly one more rr pick just before `a3 = msg->id`
// (its +0x1E38 load is an rr pick in eax, ours a split after the a3 store).
// Tried without change: tag/to/function-scope `st` copies of +0x1E38 before
// or after the a3 store, `5 == x`, `!(x != 5 && ...)`, `*&x`, `*(int*)(buf+8)`.
// 2026-12-21 wave 6 (92 -> 50): the "Rejecting player" log handle read through an inline accessor
// (accgreedy, one site).
static inline int Log429A50(TCommunications_Handler* p) { return p->log_160c; }

// 0x42A6E0 — chat: flag each live addressee, run taunts locally (a numeric
// text plays taunt n), echo into the local chat log, then send message 0x43
// {from, flags, len, team, text} and report the result.
// logic-check 2026-12-16: calls 14/13, fields 0x11/0x15, imms 0x114/0x118 = bug fixed: the text copy is
// strncpy (0x5FCB40), not memcpy; the inlined memcpy had cost the register roles and frame (now MATCH).
struct Msg42A6E0 {
    unsigned char from;           // +0x00
    char flags[11];               // +0x01 per player 'Y'/'N'
    unsigned int len;             // +0x0C
    unsigned char team;           // +0x10 (+0x1E38 == 3)
    char text[0x100];             // +0x11
};
#include "ui/C_vt622368.hpp"   // folded: P42A6E0
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg
extern void __cdecl sub_55A0E0(int from, int to, int taunt);
typedef void (__cdecl *Log3Fn_42A6E0)(int a, int b, char* s);
typedef void (__cdecl *Log3sFn_42A6E0)(int h, const char* s, char* t);

// 0x42A930 — send message 0x53 {a, b, turn} (turn 0 = now + command offset).
struct Msg42A930 {
    short a;
    short b;
    short turn;
};

// Message 0x44 (12 bytes): turn plus the two 0x15F8 values.
struct Msg42A9F0 {
    char id;
    char pad_1[3];
    unsigned int turn;
    char a;
    char b;
    char pad_a[2];
};
#include "game/S438C00.hpp"   // 0x438C00 (game/C_cluster_438A00.cpp)

// 0x42AB80 — send message 0x4D: checksum record {a1, turn, a2..a7, time}.
struct Msg42AB80 {
    int a1;
    unsigned int turn;
    int a2, a3, a4, a5, a6, a7;
    unsigned long time;
};
#endif

extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);
#ifndef MATCHED_NATIVE
typedef void (__cdecl *Log4Fn_42AC10)(int h, int lvl, const char* s, int v);
static inline void ClearRow_42AC10(R42AE50Row18* e)
{
    if (e->field_0 != 0)
        free_5F90B0(e->field_0);
    e->field_0 = 0;
    e->field_4 = 0;
    e->field_8 = 0;
    e->field_c = 0;
    e->field_10 = 0;
}

#endif

#ifndef MATCHED_NATIVE
// 0x42B280 — GTD ack: clear player's slot in every stored row of message id
// (rows 0..500 at +0x1DD8); logs and fails while GTD is off (+0x1DCC).
typedef void (__cdecl *Log2Fn_42B280)(int h, const char* s);

// 0x42B3F0 — GTD resend timer: at most every tick while the measured rate
// (+0x46EC bytes per ms) stays under 0.4, find the oldest pending +0x1DD8 row
// and, once it is older than the state's timeout, resend it to every live
// player still owing an ack; a player whose count runs out gets a '?' report.
// Returns the resend counter +0x132C.
struct Msg42B3F0 {
    char id;
    char pad_1[3];
    int player;
};
extern int g_665348;
extern unsigned int g_665350;
extern unsigned int g_66534c;
typedef void (__cdecl *Log2Fn_42B3F0)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42B3F0)(int h, const char* s, int v);
typedef void (__cdecl *Log4Fn_42B3F0)(int h, int lvl, const char* s, int v);
#define Rate42B3F0 (*(unsigned int*)((char*)this + 0x46ec))
#undef Rate42B3F0

// Message 'Y' (8 bytes): our last serial.
struct Msg42B7B0 {
    char id;
    char pad_1[3];
    int ser;
};
typedef void (__cdecl *Log2Fn_42B7B0)(int h, const char* s);
typedef void (__cdecl *Log4Fn_42B7B0)(int h, const char* s, unsigned int a, unsigned int b);

// 0x42BA80 — count commands sent in one comm turn (sequence `seq`): a new
// sequence restarts at 1; 255 fails with a log line; state 4 caps it at 100.
// Restart branch: the byte store is written before the seq store, so eax
// (seq) is still live and the 1 is stored as an immediate.
extern int g_665364;
extern int g_665360;
#define N42BA80 (*(unsigned char*)&g_665360)
typedef void (__cdecl *Log3Fn_42BA80)(int h, const char* s, int v);
#undef N42BA80

// 0x42BAF0 — send game message `cmd` (payload data/len) to `to` (0 = all):
// header {cmd, count, turn, serial (GTD only)} + payload into one block, mark
// every live remote player as owing an ack (+0x1DA4), send it (0x427510) and,
// under GTD, keep it for resends (0x42B0B0). Command messages ('>') are also
// queued locally (0x4263E0). Returns the DirectPlay result.
// WIP: registers and frame match up to +0x2E4; only block layout differs:
// the original falls from the 0x42B0B0 call straight into the shared strcpy/
// "TX" join and puts the send-failure arm and the non-GTD arm after it (both
// jmp back). Tried: swapped if/else arms, non-GTD arm first, gotos in layout
// order, the join tail duplicated per arm (no cross-jump), permute.py (no gain).
struct Hdr42BAF0 {
    char cmd;
    unsigned char count;
    char pad_2[2];
    int turn;
    int ser;
};
typedef void (__cdecl *Log5Fn_42BAF0)(int h, const char* s, int a, int b, int c);
typedef void (__cdecl *Log3Fn_42BAF0)(int h, int lvl, const char* s);
#define Flags42BAF0 ((int*)((char*)this + 0x1da4))
#define TxBytes42BAF0 (this->f_4710)
#undef Flags42BAF0
#undef TxBytes42BAF0
#endif

#ifndef MATCHED_NATIVE
// 0x42BF00 — reset the session: drop our player (0x42FA40), clear the turn,
// message and file-transfer state, blank the three name buffers, re-init the
// player list (0x42DEC0 per slot), the per-player tables (10 slots) and the
// receive windows, and make a fresh session GUID (+0x1FF0).
#include "gfx/C_vt61E948.hpp"
typedef void (__cdecl *Log2Fn_42BF00)(int h, const char* s);
#define F42BF00(T, o) (*(T*)((char*)this + (o)))
#undef F42BF00
#endif

// 0x42C2A0 — unlink one session level: log the status (+0x12D4), undo what
// that level set up (2/3: full comm reset; 4: release; 5: service; 6/7: session
// with fresh 0x438120/0x439CB0 objects; 9..15: player, settings, game), log
// the new level and return the re-read status (0x42D0D0). Cases 2, 5, 6 and 7
// carry 0x42DE50's body written out (it is compiled after this function).
// The case 6 GUID copy goes through a pointer local: written through `this`
// it adds a location to this's alias list and pushes +0x20BC out of the
// last 31 tracked locations (chained store, case 3 scheduled `mov ecx,ebp`
// after it).
#ifndef MATCHED_NATIVE
#include "gfx/C_vt61E948.hpp"
class C438120_42C2A0 { public: char pad[0x1168]; C438120_42C2A0(TCommunications_Handler* owner); };  // 0x438120
class C439CB0_42C2A0 { public: char pad[0x7f4]; C439CB0_42C2A0(TCommunications_Handler* owner); };  // 0x439CB0
typedef void (__cdecl *Log2Fn_42C2A0)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42C2A0)(int h, const char* s, int a);
#define INIT_PLAYERS_42C2A0() \
    ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "Initialize Player List"); \
    for (i = 1; i <= count_12d8; i++) \
        InitPlayer_42DEC0(i, 0, (int)g_str_x_64DB20, (int)g_str_x_64DB20); \
    sharedDirty_1e30 = 0; \
    sharedSentTime_1e34 = 0; \
    for (i = 1; i < 9; i++) \
        array_46bc[i] = 5;
#undef INIT_PLAYERS_42C2A0
#endif

// 0x42D020 — unlink the session down to level `level` (at least 1): step
// 0x42C2A0 until the status reaches it; a step that does not change the
// status is logged as a failure.
typedef void (__cdecl *Log4Fn_42D020)(int h, const char* s, int a, int b);
typedef void (__cdecl *Log2Fn_42D020)(int h, const char* s);
typedef int (__cdecl *Sprintf1_42D020)(char* buf, const char* fmt, int a);

// 0x42D1D0 — broadcast one clock value into two 0x50-byte parallel arrays at
// +0x1348/+0x1398 for indices 1..the word count at +0x12D8.
extern int (__cdecl *g_61C3C8)();

#ifndef MATCHED_NATIVE

// 0x42D380 — resume: offline logs and enters state 5; the host broadcasts
// 0x55 first; a client asks the host (message 0x2B).
typedef void (__cdecl *Log2Fn_42D380)(int h, const char* s);

#endif

// 0x42D490 — field_1c (+0x1C) when +0x10E4 is set, else 1 (raw-offset S42D490
// view, shared with sim/C_vt62C1E0.cpp).
#include "game/S42D490.hpp"

// 0x42D580 — player state of slot p (+0x1FB4), 0 outside 1..count_12d8.
// 0x42D4B0 — "Ready=" line: per player 'A' when its +0x203C turn is
// current, else a letter for its +0x1FB4 state.
extern char g_664EE0[];

#ifndef MATCHED_NATIVE
// 0x42D6C0 — debug overlay: rebuild the seven 0x100-byte lines at 0x6646E0
// (single player: turn and per-player command rates; session: comm summary,
// turn timing, speed adjusts, DirectPlay queue and each remote player's time
// since its last message) and return line `line` (1-based).
// Matched 2026-12-17 (Scripts/guided_search.py, blk 25 -> 2 -> 0): both tag
// strcpys are two whole calls in an if/else (VC6 cross-jumps the inline copies and
// hoists the `lea &tag` above the branch); the ternary argument had moved `now`
// to esi and the lea after the test.
extern char g_6646e0[7][0x100];
extern char g_662be0[];
typedef int (__cdecl *Sprintf1_42D6C0)(char* buf, const char* fmt, int a);
typedef int (__cdecl *Sprintf2_42D6C0)(char* buf, const char* fmt, int a, int b);
typedef int (__cdecl *Sprintf2s_42D6C0)(char* buf, const char* fmt, char* a, int b);
typedef int (__cdecl *Sprintf2d_42D6C0)(char* buf, const char* fmt, int a, char* b);
typedef int (__cdecl *Sprintf1s_42D6C0)(char* buf, const char* fmt, char* a);
typedef int (__cdecl *Sprintf8_42D6C0)(char* buf, const char* fmt, int a, int b, char* c, char* d,
                                       double e, double f, int g, int h);
typedef int (__cdecl *Sprintf8i_42D6C0)(char* buf, const char* fmt, int a, int b, int c, int d,
                                        int e, int f, int g, int h);
#endif

// 0x42DBB0 — tail call into the +0x15F0 lobby object (0x4337C0).
class T4337C0 {
public:
    int Status_4337C0();
};

#ifndef MATCHED_NATIVE
#include "game/C_lobby_433550.hpp"
struct IUnk42DBC0 {
    virtual long __stdcall QueryInterface(void* iid, void* out);
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
};
typedef void (__cdecl *Log3Fn_42DBC0)(int h, const char* s, int v);
typedef void (__cdecl *Log4Fn_42DBC0)(int h, int lvl, const char* s, int v);
typedef void (__cdecl *Log3LFn_42DBC0)(int h, int lvl, const char* s);
static inline void Release_42DBC0(TCommunications_Handler* self, IUnk42DBC0* p)
{
    if (p) {
        int n = p->Release();
        ((Log3Fn_42DBC0)sub_4378C0)(g_669558, "Release count = %d", n);
        ((Log4Fn_42DBC0)sub_4378C0)(self->log_160c, 8, "Release count = %d", n);
    }
}

#endif

#ifndef MATCHED_NATIVE
// 0x42DE50 — initialize the player list: reset every slot (0x42DEC0 with
// blank names), clear the options-pending flags and set the eight +0x46C0
// entries to 5.
typedef void (__cdecl *Log2Fn_42DE50)(int h, const char* s);
#endif

// 0x42DFB0 — build the "\3\2,<guid>,<n>,<name>" session name at +0x11FA.
class T42DFB0Fmt { public: void M_438FD0(char* out, void* guid); };

// 0x42E120 — split "x,name,num,rest": name (after the first comma) via
// "%s", num via atoi, rest copied when wanted.
typedef int (__cdecl *Sprintf1_42E120)(char* buf, const char* fmt, char* a);

// 0x42E1E0 — session name: the given one, else "<name> [<own player>]"
// after keeping `name` at +0x27D0 and the time stamp at +0x29C4.
// The second parameter is a flag (callers in TRIBE_Screen_Main_Menu pass 0/1; the header
// still types it char*): when set, the session name is just `name`.
// Wave 10: fixed a logic bug (the else arm printed the flag, not `name`).
typedef int (__cdecl *Sprintf2_42E1E0)(char* buf, const char* fmt, char* a, char* b);

#ifndef MATCHED_NATIVE
struct IUnk42E3E0 {
    virtual long __stdcall QueryInterface(void* iid, void* out);
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
};
struct ILobby42E3E0 : IUnk42E3E0 {
    virtual long __stdcall Connect(unsigned long flags, void* out, void* outer);   // +0x0C
    virtual long __stdcall CreateAddress(void* sp, void* type, void* data, unsigned long size,
                                         void* addr, unsigned long* addr_size);   // +0x10
};
struct IDP42E3E0 : IUnk42E3E0 {
    virtual void __stdcall s0c(); virtual void __stdcall s10(); virtual void __stdcall s14();
    virtual void __stdcall s18(); virtual void __stdcall s1c(); virtual void __stdcall s20();
    virtual void __stdcall s24(); virtual void __stdcall s28(); virtual void __stdcall s2c();
    virtual void __stdcall s30(); virtual void __stdcall s34(); virtual void __stdcall s38();
    virtual void __stdcall s3c(); virtual void __stdcall s40(); virtual void __stdcall s44();
    virtual void __stdcall s48(); virtual void __stdcall s4c(); virtual void __stdcall s50();
    virtual void __stdcall s54(); virtual void __stdcall s58(); virtual void __stdcall s5c();
    virtual void __stdcall s60(); virtual void __stdcall s64(); virtual void __stdcall s68();
    virtual void __stdcall s6c(); virtual void __stdcall s70(); virtual void __stdcall s74();
    virtual void __stdcall s78(); virtual void __stdcall s7c(); virtual void __stdcall s80();
    virtual void __stdcall s84(); virtual void __stdcall s88(); virtual void __stdcall s8c();
    virtual void __stdcall s90(); virtual void __stdcall s94();
    virtual long __stdcall InitializeConnection(void* addr, unsigned long flags);   // +0x98
};
extern "C" long __stdcall sub_5ECE44(void* guid, IUnk42E3E0** out, void* outer, void* data, unsigned long size);
extern char g_62E428[];           // IID_IDirectPlayLobby2A
extern char g_62E518[];           // address data type
extern TCommGuid g_62E3B8;        // service provider GUID
extern char g_62E398[];           // CLSID_DirectPlay
extern char g_62E378[];
typedef void (__cdecl *Log3Fn_42E3E0)(int h, const char* s, int v);
typedef void (__cdecl *Log4Fn_42E3E0)(int h, int lvl, const char* s, int v);

#endif

#ifndef MATCHED_NATIVE
// 0x42E650 — create the DirectPlay object for the +0x12DC service GUID
// (DirectPlayCreate thunk 0x5ECE4A) and query the lobby-era interface
// (IID 0x62E378) into g_665340.
struct IUnk42E650 {
    virtual long __stdcall QueryInterface(void* iid, void* out);
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
};
extern "C" long __stdcall sub_5ECE4A(void* guid, IUnk42E650** out, void* outer);
typedef void (__cdecl *Log2Fn_42E650)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42E650)(int h, const char* s, long v);

// 0x42E730 — host a session: reset the options, create DirectPlay, open a
// new session (DPOPEN_CREATE) for count_12d8 players named after +0x11FA,
// add ourselves and become player 1 (state 3).
struct Desc42E730 {
    unsigned long size;           // +0x00
    unsigned long flags;          // +0x04
    TCommGuid inst;               // +0x08
    TCommGuid app;                // +0x18
    unsigned long maxPlayers;     // +0x28
    unsigned long curPlayers;     // +0x2C
    char* name;                   // +0x30
    unsigned long rest[7];        // +0x34
};
class IDP42E730 {
public:
    virtual void __stdcall s00(); virtual void __stdcall s04(); virtual void __stdcall s08();
    virtual void __stdcall s0c(); virtual void __stdcall s10(); virtual void __stdcall s14();
    virtual void __stdcall s18(); virtual void __stdcall s1c(); virtual void __stdcall s20();
    virtual void __stdcall s24(); virtual void __stdcall s28(); virtual void __stdcall s2c();
    virtual void __stdcall s30(); virtual void __stdcall s34(); virtual void __stdcall s38();
    virtual void __stdcall s3c(); virtual void __stdcall s40(); virtual void __stdcall s44();
    virtual void __stdcall s48(); virtual void __stdcall s4c(); virtual void __stdcall s50();
    virtual void __stdcall s54(); virtual void __stdcall s58(); virtual void __stdcall s5c();
    virtual long __stdcall Open(Desc42E730* desc, unsigned long flags);   // +0x60
};
class T42E730Fmt { public: void M_438FA0(int* dst, int src); };

typedef void (__cdecl *Log4Fn_42E920)(int h, const char* s, int a, int b);

// 0x42EB70 — create our DirectPlay player (id into g_665348) named after
// +0x10F8 / +0x1179; on failure close and release DirectPlay (state 1).
struct Name42EB70 { unsigned long size; unsigned long flags; char* shortname; char* longname; };
class IDP42EB70 {
public:
    virtual void __stdcall s00(); virtual void __stdcall s04(); virtual void __stdcall s08();
    virtual void __stdcall s0c(); virtual void __stdcall s10(); virtual void __stdcall s14();
    virtual long __stdcall CreatePlayer(int* id, Name42EB70* name, void* ev, void* data, unsigned long size, unsigned long flags); // +0x18
};
typedef void (__cdecl *Log4Fn_42EB70)(int h, int lvl, const char* s, char* a);
typedef void (__cdecl *Log3Fn_42EB70)(int h, const char* s, int v);
#endif

#ifndef MATCHED_NATIVE
typedef void (__cdecl *Log2Fn_42ECB0)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42ECB0)(int h, const char* s, int v);

#endif

typedef void (__cdecl *Log4Fn_42EE70)(int h, const char* fmt, int a, int b);
typedef void (__cdecl *Log3Fn_42EE70)(int h, const char* fmt, int a);
typedef void (__cdecl *Log2Fn_42EE70)(int h, const char* fmt);

// 0x42EFD0 — read our player's DirectPlay caps into +0x15D0..+0x15E4 and
// enable GTD (+0x1DCC).
class IDP42EFD0 {
public:
    virtual void __stdcall s00(); virtual void __stdcall s04(); virtual void __stdcall s08();
    virtual void __stdcall s0c(); virtual void __stdcall s10(); virtual void __stdcall s14();
    virtual void __stdcall s18(); virtual void __stdcall s1c(); virtual void __stdcall s20();
    virtual void __stdcall s24(); virtual void __stdcall s28(); virtual void __stdcall s2c();
    virtual void __stdcall s30(); virtual void __stdcall s34(); virtual void __stdcall s38();
    virtual void __stdcall s3c(); virtual void __stdcall s40(); virtual void __stdcall s44();
    virtual void __stdcall s48();
    virtual long __stdcall GetPlayerCaps(int id, void* caps, int flags);   // +0x4C
};
struct Caps42EFD0 { unsigned long size; unsigned long a[9]; };
struct Caps6_42EFD0 { unsigned long a[6]; };
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)

// 0x42F130 — refresh player slot a1 from its DirectPlay id (+0x1E44) by the
// +0x1FB4 state: 0/3 and 1/4 drop the id (+0x1E74 = 0/1); 6 flags +0x1E74 and
// joins 2/5, which query IDirectPlay::GetPlayerName (slot 0x54) twice (size,
// then a calloc'd DPNAME). Copy the short/long names into the +0x12C8/+0x12CC
// 0x80-byte rows on success; "Error!" on DPERR_INVALIDPARAMS/BUFFERTOOSMALL/
// INVALIDPLAYER; DPERR 0x88770096 in state 3 reports a missing player ('?'
// message through 0x427550). Unknown states write "Error". With a2, notify
// 0x428460(0x17AC).
#ifndef MATCHED_NATIVE
struct DPName42F130 {
    int dwSize;
    int dwFlags;
    char* shortName;              // +0x08
    char* longName;               // +0x0C
};
typedef long (__stdcall *GetPlayerName42F130)(void* self, int id, void* data, unsigned long* size);
struct IDPVtbl42F130 {
    void* slots[21];
    GetPlayerName42F130 GetPlayerName; // +0x54
};
struct IDP42F130 {
    IDPVtbl42F130* vtbl;
};
#include "globals.hpp"
typedef void (__cdecl *Log4Fn_42F130)(int h, int lvl, const char* fmt, char* s);
typedef void (__cdecl *Log2Fn_42F130)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42F130)(int h, const char* fmt, int v);
#define DP_42F130 ((IDP42F130*)g_665340)
struct Msg42F130 {
    char type;                    // +0 '?' = missing-player report
    int player;                   // +4 DirectPlay id
};
#endif

// Message 0x52 (16 bytes): our readiness settings.
struct Msg42F3E0 {
    char id;
    char a1, a2, a3, a4, a5, a6;
    char pad_7;
    int a7;
    char a8;
    char pad_d[3];
};
typedef void (__cdecl *Log12Fn_42F3E0)(int h, int lvl, const char* fmt, int p, int a1, int a2,
                                       int a3, int a4, int a5, int a6, int a7, int a8);

// 0x42F540 — read player p's eight settings (+0x1E74.. parallel arrays).
#define A42F540(o) (*(int*)((char*)this + (o) + player * 4))
#undef A42F540

#ifndef MATCHED_NATIVE
// DirectPlay interface at 0x665340 (COM, __stdcall slots as used here).
class IDP42F7A0 {
public:
    virtual long __stdcall QueryInterface(void* iid, void** out);   // +0x00
    virtual long __stdcall AddRef();                                // +0x04
    virtual long __stdcall Release();                               // +0x08
    virtual void __stdcall s0c(); virtual long __stdcall Close(); virtual void __stdcall s14();
    virtual void __stdcall s18(); virtual void __stdcall s1c(); virtual void __stdcall s20();
    virtual long __stdcall DestroyPlayer(int id);                   // +0x24
    virtual long __stdcall s28(int a);                              // +0x28
    virtual void __stdcall s2c(); virtual void __stdcall s30(); virtual void __stdcall s34();
    virtual long __stdcall GetCaps(void* caps, int flags);          // +0x38
    virtual void __stdcall s3c(); virtual void __stdcall s40(); virtual void __stdcall s44();
    virtual void __stdcall s48(); virtual void __stdcall s4c(); virtual void __stdcall s50();
    virtual void __stdcall s54(); virtual long __stdcall GetSessionDesc(void* buf, unsigned long* size); // +0x58
    virtual void __stdcall s5c();
    virtual void __stdcall s60(); virtual void __stdcall s64(); virtual void __stdcall s68();
    virtual void __stdcall s6c(); virtual void __stdcall s70(); virtual void __stdcall s74();
    virtual void __stdcall s78(); virtual void __stdcall s7c(); virtual void __stdcall s80();
    virtual void __stdcall s84(); virtual void __stdcall s88(); virtual void __stdcall s8c();
    virtual void __stdcall s90(); virtual void __stdcall s94(); virtual void __stdcall s98();
    virtual void __stdcall s9c(); virtual void __stdcall sa0(); virtual void __stdcall sa4();
    virtual void __stdcall sa8(); virtual void __stdcall sac(); virtual void __stdcall sb0();
    virtual void __stdcall sb4(); virtual void __stdcall sb8(); virtual void __stdcall sbc();
    virtual void __stdcall sc0(); virtual void __stdcall sc4(); virtual void __stdcall sc8();
    virtual long __stdcall scc(int a, int b);                       // +0xCC
};
struct Caps42F7A0 { unsigned long size; unsigned long flags; char rest[0x28 - 8]; };
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)

// 0x42F6E0 — fetch the session description: keep its instance GUID at
// +0x12FC and the current player count at +0x127C.
struct Desc42F6E0 { unsigned long size; unsigned long flags; TCommGuid inst; char pad_18[0x2c - 0x18]; int players_2c; };
typedef void (__cdecl *Log3Fn_42F6E0)(int h, const char* s, int v);

// 0x42F820 — close the session (timed), restore the +0x12FC GUID from
// +0x1318, report it and clear every player's +0x203C state.
typedef void (__cdecl *Log4Fn_42F820)(int h, int lvl, const char* s, unsigned long v);

// 0x42F8E0 — release DirectPlay: log the remaining links, restore the +0x12DC
// GUID from +0x1318 and clear the interface.
typedef void (__cdecl *Log3Fn_42F8E0)(int h, const char* s, long v);

// 0x42F940 — kick player p: broadcast the drop message 0x4B {p, id, ?, turn},
// drop it unless +0x13BC says it left on its own, notify 0x17AC and refresh
// the host's settings early in the game.
typedef void (__cdecl *Log4Fn_42F940)(int h, const char* s, unsigned int a, int b);

// 0x42FA40 — destroy our DirectPlay player (timed), report it and forget the
// player id on success.
typedef void (__cdecl *Log4Fn_42FA40)(int h, int lvl, const char* s, unsigned long v);
#endif

// 0x42FAE0 — host sets the options block: reject len > 2000, reset (0x42FB90),
// copy buf into a new len+1 block at +0x4 (+0x2010 = len), flag +0x1E30 when
// +0x1C is set, and log the size.
#ifndef MATCHED_NATIVE
typedef void (__cdecl *Log3Fn_42FAE0)(int h, const char* fmt, unsigned int v);
#endif

// 0x42FB90 — free the host options block (+0x04) and clear its size.

#ifndef MATCHED_NATIVE
// 0x42FBD0 — query the lobby interface (IID at 0x62E3E8) from dp, call its
// slot +0x28 with a2, release it and log the remaining links.
extern char g_62E3E8[16];
typedef void (__cdecl *Log3Fn_42FBD0)(int h, const char* s, long v);
#endif

// 0x42FC30 — lobby-launched only: send the game options to the Zone through
// the lobby object (0x434640) with the config's GUID; 1 when sent.
class T42FC30Lobby { public: long Send_434640(void* data, unsigned int len, TCommGuid guid); };
typedef void (__cdecl *Log2Fn_42FC30)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42FC30)(int h, int lvl, const char* s);

// 0x42FD00 — forward a1 to the +0x15F8 object (0x438EB0).
#include "types/game/C_global_669558.h"

// ---- file transfer (receive side): window of 8 R3658Row blocks ----
#ifndef MATCHED_NATIVE
#include <string.h>
#include "matched_mem.h"
typedef void (__cdecl *Log3Fn_430060)(int h, int lvl, const char* fmt);
typedef void (__cdecl *Log4Fn_430060)(int h, int lvl, const char* fmt, unsigned int v);

typedef void (__cdecl *Log6Fn_430170)(int h, int lvl, const char* fmt, int a, int b, int c);

#endif

#ifndef MATCHED_NATIVE
// 0x4302F0 — write one in-order file block (msg: +4 length, +8 position,
// +0xC bytes) at its position. A write error deletes the file and fails the
// transfer ('^' '2'). Once the whole file is in, close it, ack '^' '3' and,
// for a saved game (kind 2), rebuild the save: copy the 0xE48-byte header
// (refreshed through 0x439410) and the rest from the temp file into the
// announced name, then load the header (0x4322F0) or report the failure.
// Other kinds just drop the "ReceivingFile" registry value.
struct Blk4302F0 {
    int pad_0;
    int len_4;
    int pos_8;
    char data_c[1];
};
struct Ack4302F0 {
    char type_0;
    char kind_1;
    char pad_2[10];
};
class T4302F0Store {
public:
    void Default_439410(void* hdr);     // 0x439410
    void Delete_439A70(char* name);    // 0x439A70
};
extern int g_chat_log_664524;
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, ...); // _open
typedef int (__cdecl *Open3Fn_4302F0)(const char* path, int flags, int mode);
typedef int (__cdecl *Sprintf2Fn_4302F0)(char* buf, const char* fmt, const char* a, const char* b);
typedef int (__cdecl *Sprintf0Fn_4302F0)(char* buf, const char* fmt);
typedef void (__cdecl *Log3Fn_4302F0)(int h, int lvl, const char* fmt);
typedef void (__cdecl *Log4Fn_4302F0)(int h, int lvl, const char* fmt, int a);
typedef void (__cdecl *Log4sFn_4302F0)(int h, int lvl, const char* fmt, const char* a);
#endif

#ifndef MATCHED_NATIVE
// Block handed to 0x4302F0 (same 0x20C shape as the received packet).
struct Msg4309C0 {
    int field_0;
    unsigned int size_4;
    unsigned int key_8;
    char data_c[0x200];
};

// 0x430A70 — guarded registry setup through the 0x66451C request object: the
// first 0x4BE010(0, 0x64FD8C) request must succeed, the second is returned to
// 0x5FCC80 as the string to compare against 0x64FD9C, then a third request is
// closed through 0x5FCC68 and the four-argument 0x4BDFB0 update runs.

#ifndef MATCHED_NATIVE
// 0x430B20 — FILESEND_ANNOUNCE ('#') from `from`: unless a transfer is
// already running, open the announced file for writing (kind 1 scenario dir,
// checksum-checked; kind 2 the temp save in c:\ or the save dir; else as
// named), reset the receive state, remember the name as "ReceivingFile" and
// answer '^' '4' (ready); '1' busy, '2' failure.
struct Ann430B20 {
    char type_0;                  // '#'
    char sub_1;
    char name_2[0x192];
    int kind_194;
    int checksum_198;
    unsigned int size_19c;
};
struct Ack430B20 {
    char type_0;                  // '^'
    char kind_1;                  // '1' busy, '2' failed, '4' ready
    char pad_2[2];
    int pos_4;
    int pad_8;
};
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, ...); // _open
typedef int (__cdecl *Open3Fn_430B20)(const char* path, int flags, int mode);
typedef int (__cdecl *Sprintf2Fn_430B20)(char* buf, const char* fmt, const char* a, const char* b);
typedef int (__cdecl *Sprintf1Fn_430B20)(char* buf, const char* fmt, const char* a);
typedef void (__cdecl *Log3Fn_430B20)(int h, int lvl, const char* fmt);
typedef void (__cdecl *Log4Fn_430B20)(int h, int lvl, const char* fmt, const char* a);
#define F430B20(T, o) (*(T*)((char*)this + (o)))
#undef F430B20
#endif

// ---- file transfer (send side) ----
struct Ack430F40 {
    char type_0;
    unsigned char kind_1;         // '0'..'6' FILEACK_*
    char pad_2[2];
    int pos_4;
};
typedef void (__cdecl *Log4Fn_430F40)(int h, int lvl, const char* fmt, int v);
typedef void (__cdecl *Log5Fn_430F40)(int h, int lvl, const char* fmt, int a, int b);
typedef void (__cdecl *Log5sFn_430F40)(int h, int lvl, const char* fmt, int a, char* b);

typedef int (__cdecl* Sprintf2_4312B0)(char* buf, const char* fmt, const char* a, const char* b);
typedef int (__cdecl* Sprintf1_4312B0)(char* buf, const char* fmt, const char* a);
typedef int (__cdecl* Open2_4312B0)(const char* path, int flags);
typedef void (__cdecl *Log2Fn_4312B0)(int h, const char* fmt);
typedef void (__cdecl *Log5sFn_4312B0)(int h, int lvl, const char* fmt, int a, char* b);

// 0x1A0-byte FILESEND_ANNOUNCE packet.
struct Pkt4312B0 {
    char type_0;                  // '#'
    char sub_1;                   // 1
    char name_2[0x192];
    int kind_194;
    int checksum_198;
    unsigned int size_19c;
};

#endif

#ifndef MATCHED_NATIVE
#include "game/Sc439CB0.hpp"

typedef void (__cdecl *Log4Fn_4317A0)(int h, int lvl, const char* fmt, int v);
typedef void (__cdecl *Log5Fn_4317A0)(int h, int lvl, const char* fmt, int a, int b);
typedef void (__cdecl *Log5sFn_4317A0)(int h, int lvl, const char* fmt, int a, char* b);

// 0x20C-byte file data packet ('$').
struct Pkt4317A0 {
    char type_0;
    char pad_1[3];
    unsigned int len_4;
    unsigned int pos_8;
    char data_c[0x200];
};

typedef void (__cdecl *Log3Fn_431960)(int h, int lvl, const char* fmt);
typedef void (__cdecl *Log4Fn_431960)(int h, int lvl, const char* fmt, int a);
typedef void (__cdecl *Log5Fn_431960)(int h, int lvl, const char* fmt, int a, int b);
typedef void (__cdecl *Log5sFn_431960)(int h, int lvl, const char* fmt, int a, char* b);
class C66451C_431960 : public TCommunications_Handler {
public:
    int FileTransferTick_431960();
};

typedef void (__cdecl *Log5Fn_431CE0)(int h, int lvl, const char* fmt, unsigned int a, int b);
class T4378C0_431CE0 { public: void Nop_4378C0(); }; // empty folded body

typedef void (__cdecl *Log3Fn_431DA0)(int h, int lvl, const char* fmt);

#include "ui/C_scr_game.hpp"

// 0x4320E0 — store the arg byte at +0x1E31 when field_1c is set (raw-offset
// S4320E0 view, shared with sim/C_vt62C1E0.cpp).
#include "game/S4320E0.hpp"

// The 0x66450C object (save-header store).
class T66450C {
public:
    void DeleteTemp_439AE0(void* rec);     // 0x439AE0
    void SaveAuto_439BD0(void* rec);     // 0x439BD0
    int M_439C90(void* dst, char* str); // 0x439C90
};

class T43A0C0 { public: int Compare_43A0C0(int player, int t); };
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg
typedef void (__cdecl *Log8Fn_4321B0)(int h, int lvl, const char* fmt, int a, int b, int c, int d, unsigned int e);

typedef void (__cdecl *Log5Fn_4322F0)(int h, int lvl, const char* fmt, char* s, int v);
typedef void (__cdecl *Log4Fn_4322F0)(int h, int lvl, const char* fmt, int v);

#ifndef MATCHED_NATIVE
// 0x432430 — reset the 0x664524 player table and refill its nine slots from
// the saved +0x2C4C values through the 0x4323F0 slot map.
extern int g_chat_log_664524;
#endif

class T438FA0 { public: void M_438FA0(S26B0SaveHdr* hdr, int* src); };
// Player object as seen through world->players_4c (0x48F970 is a folded getter).
#include "ui/C_vt622368.hpp"   // folded: T432470Player

static inline RGE_Player* Player_432470(int i)
{
    RGE_Game_World* w = g_game_6645c4->world_41C;
    return w->players_4c[g_game_6645c4->Get_422210(i)];
}

#ifndef MATCHED_NATIVE
// 0x4328E0 — with a valid save (+0x26C4) name the session "<+0x2C40>Y"/"N"
// (0x42E2C0) before storing the flag (0x432B60).
typedef int (__cdecl *Sprintf3Fn_4328E0)(char* buf, const char* fmt, int v);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);

// 0x432970 — fill the +0x1FF0 block from the 0x66450C object (0x438FA0) and
// return its last dword.
class T438FA0_432970 { public: void M_438FA0(int a1, int* block); };
#endif

typedef void (__cdecl *Log4Fn_4329C0)(int h, int lvl, const char* fmt, int v);

class T4DB790Scr { public: void ShowPause_4DB790(int a1, int a2); };

// 0x10C-byte command 0x1B (save request) queued through 0x426620.
struct Msg432A60 {
    char type_0;
    char a1_1;
    char player_2;
    char name_3[0x105];
    int seq_108;
};

// 0x10-byte progress message "50"/"52".
struct Msg432BD0 {
    char type_0;
    char sub_1;
    char pad_2[0xc - 2];
    int pct_c;
};

#endif

#pragma intrinsic(strcpy)

#pragma function(strcpy)

// '5' game message: subtype digit at +1, arguments at +8/+0xC.
struct Msg432D70 {
    char type_0;                  // +0x00 '5'
    unsigned char sub_1;          // +0x01 '0'..'8'
    char pad_2[8 - 2];
    int arg_8;                    // +0x08
    int arg_c;                    // +0x0C
};

// Screen reached through the panel system by name (0x6504E8).
#include "ui/T4F9890.hpp"

typedef void (__cdecl *Log3Fn_432D70)(int h, int lvl, const char* s);

typedef void (__cdecl *Log5Fn_433520)(int h, int lvl, const char* fmt, int a, int b);

#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef Rate42B3F0
#undef N42BA80
#undef Flags42BAF0
#undef TxBytes42BAF0
#undef F42BF00
#undef INIT_PLAYERS_42C2A0
#undef DP42EFD0
#undef DP_42F130
#undef A42F540
#undef DP42F7A0
#undef F430B20
#pragma intrinsic(strcpy)

// ---- from Source/game/free_game.cpp
// free_game — game-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (base RGE_Base_Game)
extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern "C" int cv_ui_425650;
extern "C" int cv_ui_425680;
extern "C" int cv_ui_4256a0;

// 0x43E7D0 — clear 0x200 records of three dwords (stride 12) at 0x667958.
struct S43E7D0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S43E7D0 g_667958[0x200];

void sub_43E7D0();

#ifndef MATCHED_NATIVE
#include <math.h>
#include "sim/C_cluster_5CFC50.hpp"
extern int g_667150;              // points in g_667958 (0x43E7F0 fills them)

// 0x43E7F0 — ring of points around the box a1..a2 (expanded by margin, one
// point per `step`), walked bottom/right/top/left into g_667958 (count
// g_667150); mode 1 rotates them by `rot` and offsets them; with `obj` the
// points its +0x130 test rejects are removed.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
class R43E7F0 { public: float m[12]; int Reset_487580(); void Rotation_4875B0(float angle, Vector3* axis); Vector3 Mul_487670(const Vector3& v) const; };
extern Vector3 g_667958_43E7F0[0x200];
#ifndef MATCHED_NATIVE
void __cdecl sub_43E7F0(Vector3* lo, Vector3* hi, float step, float margin, RGE_Action_Object* obj, int a6, int a7, R43E7F0* rot, Vector3 d, int mode);   // moved to Source/game/tu_43E7C0.cpp
#endif

#ifndef MATCHED_NATIVE
int __cdecl sub_43EA90(C_cluster_5CFC50* p);   // moved to Source/game/tu_43E7C0.cpp
#endif
#endif

#include "game/S43F8C0.hpp"

// 0x423A70 (C_cluster_423AC0.cpp) — 0x54C log/timer object ctor, called by 0x425750.
#include "game/C_cluster_423AC0.hpp"

#include "game/S43FAB0.hpp"

#ifndef MATCHED_NATIVE
// 0x43FAC0 / 0x4400F0 — the world +0x1E4 formation planner T5E2CF0Obj1E4
// (game/T5E2CF0Obj1E4.hpp; ctor 0x43FAB0 above, a 1-byte object). Both build
// slot records (S43F8C0) on the ring of points 0x43E7F0 lays around a box.
#include "app/C_vt61CE24.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "gfx/C_vt620A64.hpp"
#include "gfx/C_cluster_465B10.hpp"
#include "ui/C_cluster_489C60.hpp"
#include "game/T5E2CF0Obj1E4.hpp"
extern float g_61c584;            // 0.0f (rdata)
extern int g_669158[];            // id scratch list for 0x43E7F0
extern int g_66d9c8;              // ids sorted by distance (0x46FCC0): count
extern int g_66d9cc[];            //   ids
#include "ui/C_vt621200.hpp"   // folded: T43FAC0Master
static inline RGE_Game_World* W43FAC0() { return g_game_6645c4->world_41C; }
static inline float Spacing43FAC0(RGE_Unit_Group* g) { return g->spacing_118; }
// Through a local: the copy goes fld/fstp (0x4400F0's step), not mov.
static inline float SpacingCopy43FAC0(RGE_Unit_Group* g) { float s = g->spacing_118; return s; }
static inline float Z43FAC0(const Vector3& v) { return v.z; }

#endif

#include "game/S438120.hpp"
#include "game/Sc439CB0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "app/C_vt61DF78.hpp"   // basegame object (base of TRIBE_Game)

#include "game/S422D50.hpp"

#include "game/C_cluster_424BC0.hpp"   // 0x424BC0 error reporter ctor, called by 0x425750

#include "game/T4ED280Global.hpp"

#include "game/C_global_66451C.hpp"   // comm object (was S432Accessors)

#pragma intrinsic(strcpy)

// ---------------------------------------------------------------------------
// Main-menu screen construction (0x425750/0x438120) — reconstructed owner
// bodies. They stay WIP (byte layout is many hundreds of bytes and several
// sub-allocations are still lifted), but they are hand-written C++ and feed
// the byte-exact 0x425650/425680/426A0 setters fresh, populated subobjects.

extern int __cdecl sub_437410();

#include "game/C_cluster_437740.hpp"
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)   // Name80's inline ctor (0x425750); reset after it
extern void (__stdcall *g_61c404)(void* cs);
struct R16 { int a, b, c, d; void Set(int x, int y, int w, int h) { a = x; b = y; c = w; d = h; } };
class C43E740 { public: char pad[0x10fc]; C43E740(); };
class C437100 { public: char pad[0x990]; C437100(int n); void M_437410(); };
class C426070 { public: char pad[0x38]; C426070(); ~C426070(); };
class C4260C0 { public: char pad[0x18]; C4260C0(); ~C4260C0(); };
class C424BC0 { public: char pad[8]; C424BC0(int hwnd); };
class C433550 { public: char pad[0x190]; C433550(int hwnd, C43E740* p); };
class C438120 { public: char pad[0x1168]; C438120(void* owner); };
class C439CB0 { public: char pad[0x7f4]; C439CB0(void* owner); };
class C423A70 { public: char pad[0x54c]; C423A70(); };
#include "gfx/C_vt61E948.hpp"   // folded: C440C40
extern TDebugLog* g_669558o;
struct Name80 { char s[0x80]; Name80() { strcpy(s, ""); } };
#endif
#include "game/S47C4Screen.hpp"

// 0x425750 — main-menu screen constructor (2322 bytes). Faithful body (non-
// MATCHED_NATIVE): clears the record arrays, copies the rect arg to +0x12EC and
// the zeroed +0x1318 rect to +0x12FC/+0x12DC, builds the version number from
// the 0x64E258 string (':' -> '0', atoi 0x5FCFDC -> +0x12A4), per-player seeds
// (note the original indexes +0x1C40 with the stale string index), then `new`s
// 0x43E740/+0x160C, two Name80[n+1] tables (+0x12C8/+0x12CC), 0x437100(0x7D0)/
// +0x15E8, two 0x1F6-element vectors (+0x1DD8 elt 0x38 ctor 0x426070 dtor
// 0x426090; +0x1DDC elt 0x18 ctor 0x4260C0 dtor 0x4260E0), 0x424BC0/+0x1604,
// 0x433550/+0x15F0, 0x438120/+0x15F8, 0x439CB0/+0x15FC, 0x423A70/+0x1610
// (EH states 0..8 => all callees are out-of-line constructors).
// Matching needed: the two 0x4378C0 log calls through fixed-arity function
// pointer typedefs (merged `add esp,0x1c`), and the +0x14AC=0 store written
// after the +0x2004 copy (VC6 then hoists the +0x12D8 load above it).
// The +0x1318 zeroing must be an intrinsic memset (xor ecx + 4 stores).
// MATCHED_NATIVE keeps the previous boot-proof body (7-int signature, cv_s47_*
// bookkeeping) because the faithful one needs ctor symbols the boot lacks.
#ifdef MATCHED_NATIVE
int S47C4Screen::Init_425750(int hwnd, int cfg, int obj664524,
                          int b0, int b1, int b2, int b3)
{
    char* self = (char*)this;
    int i;
    for (i = 0; i < 0x83; i++)
        *(int*)(self + 0x1e30 + i * 4) = 0;
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x473c + i * 4) = 1;
    for (i = 0; i < 0x14; i++)
        *(int*)(self + 0x4768 + i * 4) = 0;
    for (i = 0; i < 0x10; i++)
        *(int*)(self + 0x1318 + i * 4) = 0;
    *(int*)(self + 0x1528) = 0;
    *(int*)(self + 0x15e8) = 0;
    *(int*)(self + 0x15ec) = 0;
    *(int*)(self + 0x47b8) = 0;
    *(int*)(self + 0x47bc) = 0;
    *(int*)(self + 0x47c0) = 0;
    *(int*)(self + 0x470c) = 0;
    *(int*)(self + 0x1608) = 0;
    *(int*)(self + 0x26c4) = 0;
    *(int*)(self + 0x1bec) = 0;
    *(int*)(self + 0x20ec) = 0;
    *(int*)(self + 0x1be8) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x12d4) = 1;
    *(int*)(self + 0x12ec) = b0;
    *(int*)(self + 0x12f0) = b1;
    *(int*)(self + 0x12f4) = b2;
    *(int*)(self + 0x12f8) = b3;
    *(int*)(self + 0x12fc) = 0;
    *(int*)(self + 0x1300) = 0;
    *(int*)(self + 0x1304) = 0;
    *(int*)(self + 0x1308) = 0;
    *(int*)(self + 0x12dc) = 0;
    *(int*)(self + 0x12e0) = 0;
    *(int*)(self + 0x12e4) = 0;
    *(int*)(self + 0x12e8) = 0;
    unsigned char opt = 0;
#ifdef MATCHED_NATIVE
    if (cv_config_ptr != 0)
        opt = ((unsigned char*)cv_config_ptr)[0x878];
#else
    opt = (unsigned char)(cfg & 0xff);
#endif
    *(unsigned short*)(self + 0x12d8) = opt;
    *(int*)(self + 0x130c) = hwnd;
    *(int*)(self + 0x18) = obj664524;
    *(int*)(self + 0x2068) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x475c) = 0;
    *(int*)(self + 0x46ec) = 0;

    void* a = new_5F8F60(0x7d0);
    void* o7d0 = 0;
    if (a != 0)
        o7d0 = ((TCommandQueue*)a)->Init_437100(0x7d0);
    *(int*)(self + 0x15e8) = (int)(size_t)o7d0;
#ifdef MATCHED_NATIVE
    cv_s47_15e8 = o7d0;
#endif
    void* b = new_5F8F60(8);
    void* o8 = 0;
    if (b != 0)
        o8 = ((TDPlayErrorReporter*)b)->Init_424BC0(hwnd);
    *(int*)(self + 0x1604) = (int)(size_t)o8;
#ifdef MATCHED_NATIVE
    cv_s47_1604 = o8;
#endif
    void* c = new_5F8F60(0x1168);
    void* o1168 = 0;
    if (c != 0)
        o1168 = ((TCommSpeedControl*)c)->Init_438120((TCommunications_Handler*)self);
    *(int*)(self + 0x15f8) = (int)(size_t)o1168;
#ifdef MATCHED_NATIVE
    cv_s47_15f8 = o1168;
#endif
    void* d = new_5F8F60(0x7f4);
    void* o7f4 = 0;
    if (d != 0)
        o7f4 = ((TSyncChecker*)d)->Init_439CB0((int)(size_t)self);
    *(int*)(self + 0x15fc) = (int)(size_t)o7f4;
#ifdef MATCHED_NATIVE
    cv_s47_15fc = o7f4;
#endif
    void* e = new_5F8F60(0x54c);
    void* o54c = 0;
    if (e != 0)
        o54c = ((S423A70*)e)->Init_423A70();
    *(int*)(self + 0x1610) = (int)(size_t)o54c;
#ifdef MATCHED_NATIVE
    cv_s47_1610 = o54c;
#endif

    *(unsigned char*)(self + 0x1618) = 0;
    *(int*)(self + 0x2100) = 0;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x1340) = 0;
    *(int*)(self + 0x1338) = 0;
    *(int*)(self + 0x1334) = 0;
    *(unsigned char*)(self + 0x1dcc) = 0;
    *(int*)(self + 0x1328) = 0;
    *(int*)(self + 0x132c) = 0;
    *(int*)(self + 0x1330) = 0;
    *(int*)(self + 0x1310) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x10ec) = 0;
    *(int*)(self + 0x10e8) = 0;
    *(int*)(self + 0x1298) = 0;
    *(int*)(self + 0x12a0) = 0;
    *(int*)(self + 0x1288) = 0;
    *(int*)(self + 0x1dd0) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x0c) = 0;
    *(int*)(self + 0x10) = 0;
    *(int*)(self + 0x12d0) = 0;
    *(unsigned short*)(self + 0x2006) = 1;
    *(unsigned short*)(self + 0x2004) = (unsigned short)opt;
    *(int*)(self + 0x200c) = 0;
    *(int*)(self + 0x1e38) = 3;
    *(unsigned char*)(self + 0x1e31) = 0;
    *(int*)(self + 0x1c) = 0;
    *(int*)(self + 0x20) = 0;
    *(unsigned char*)(self + 0x1e70) = 2;
    *(int*)(self + 0x10c8) = 4;
    *(int*)(self + 0x1e3c) = 4;
    *(unsigned char*)(self + 0x1e30) = 0;
    *(int*)(self + 0x20bc) = 0;
    *(int*)(self + 0x20f4) = 0;
    *(int*)(self + 0x10dc) = 0x32;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x10e4) = 0;
    *(int*)(self + 0x128c) = 0;
    *(int*)(self + 0x1294) = 0;

    ((TCommunications_Handler*)self)->ClearSerials_42AE00();
    // The original 0x42AE50 walks the two row arrays owned by pointers at
    // +0x1DDC/+0x1DD8; those allocations are lifted 0x5FCE66 bodies, so the
    // reconstructed constructor leaves them null and skips the walk rather than
    // dereferencing null in the native host.
    if (*(int*)(self + 0x1ddc) != 0 && *(int*)(self + 0x1dd8) != 0)
        ((TCommunications_Handler*)self)->M_42AE50();
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x46c0 + i * 4) = 5;
    for (i = 0; i < 9; i++)
        *(int*)(self + 0x13c0 + i * 4) = 0;
    *(int*)(self + 0x34f8) = 0;
    ((TCommunications_Handler*)self)->ResetSend_42FD60();
    ((TCommunications_Handler*)self)->ResetRecv_42FD20();
    *(int*)(self + 0x8) = 1;
    ((TCommunications_Handler*)self)->ResetPingTimes_42D1D0();
    *(int*)(self + 0x1dd4) = 0;
    *(int*)(self + 0x12a8) = 0;
    *(int*)(self + 0x1ba8) = 0;
    *(int*)(self + 0x1bac) = 0;
    *(int*)(self + 0x26a4) = 0;
    *(int*)(self + 0x1c68) = 0;
    if (*(int*)(self + 0x15e8) != 0)
        sub_437410();
    if (*(int*)(self + 0x15ec) != 0)
        sub_437410();
    *(int*)(self + 0x3524) = 1;
    ((TCommunications_Handler*)self)->ClearRecvWindow_4308C0();
    *(int*)(self + 0x12b0) = *(int*)(self + 0x12b8);
    *(int*)(self + 0x12bc) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12b8) = 0;
    *(int*)(self + 0x12b4) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12c0) = 0;
    *(int*)(self + 0x2010) = 0;
    *(int*)(self + 0x4) = 0;
    *(int*)(self + 0x1650) = 0;
    *(int*)(self + 0x472c) = 0;
    *(int*)(self + 0x4728) = 0;
    return 1;
}
#else
#pragma intrinsic(strcpy, memset)
#define I32(o) (*(int*)((char*)this + (o)))
#define U16(o) (*(unsigned short*)((char*)this + (o)))
#define U8(o) (*(unsigned char*)((char*)this + (o)))
#define A32(o) ((int*)((char*)this + (o)))
#undef I32
#undef U16
#undef U8
#undef A32
#pragma function(strcpy, memset)
#endif

#undef I32
#undef U16
#undef U8
#undef A32
#pragma function(memset)
#pragma intrinsic(strcpy)

// ---- from Source/game/C_global_669558.cpp
// C_global_669558 — bodies moved out of free_game.cpp by the class map's
// "0x669558" cluster. That attribution is wrong for 0x428460/0x428470: they are
// TCommunications_Handler (comm object) methods (0x4316A0 calls 0x428470 with
// ecx = this; the app calls 0x428460 on its +0x1B0 comm object). 0x669558 is the
// logger handle passed to 0x4378C0.
#include "Function.hpp"
#include "matched_mem.h"
#include "globals.hpp"
#include "game/C_global_66451C.hpp"
#include "game/Sc439CB0.hpp"

// The +0x130C window handle is reported through PostMessageA and the 0x4378C0
// logger by the two wrappers below.
extern int (__stdcall *g_61C32C)(int a1, int a2, int a3, int a4);

// 0x439CB0 — constructor seeding the 0x37 0x24-stride records.
extern void __cdecl Hook_439CB0_log(int a1, int a2, int a3);

// ---- from Source/game/C_cluster_42AEE0.cpp
// Comm-object (TCommunications_Handler) row-table bodies; the class-map cluster
// "C_cluster_42AEE0" is the same object (0x425750 calls 0x42AE50 on itself).
#include "C_global_66451C.hpp"
#include "crt/crt_callees.hpp"
#include "crt/win32_imports.hpp"

#ifndef MATCHED_NATIVE
#include <string.h>
typedef void (__cdecl *Log2Fn_42AFB0)(int h, const char* s);

// 0x42B1C0 — send the guaranteed-delivery ACK 'A' {v} to `player`.
#include "game/C_cluster_424BC0.hpp"
#endif

// ---- from Source/game/C_cluster_42A9F0.cpp
#include "C_cluster_42A9F0.hpp"

// ---- from Source/game/C_cluster_4328E0.cpp
#include "C_cluster_4328E0.hpp"


#ifndef MATCHED_NATIVE
// 0x425490 — reset both record tables (0x437410), clear the turn, close the
// +0x1650 dialog (0x4254F0).
MATCH_FUNC(0x425490)
void TCommunications_Handler::M_425490()
{
    if (cmdQueue_15e8)
        cmdQueue_15e8->M_437410();
    if (command_queue_15ec)
        command_queue_15ec->M_437410();
    turn_10c8 = 0;
    M_4254F0();
}
#endif

#ifndef MATCHED_NATIVE
// 0x4254D0 — +0x1528 defaults to 1.
MATCH_FUNC(0x4254D0)
void TCommunications_Handler::M_4254D0()
{
    if (this->field_1528 == 0)
        this->field_1528 = 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4254F0 — close the +0x1650 dialog when +0x1528 is set, then 0x430A70.
MATCH_FUNC(0x4254F0)
void TCommunications_Handler::M_4254F0()
{
    if (field_1528) {
        field_1528 = 0;
        if (voteDlg_1650) {
            voteDlg_1650->Close_45C880();
            voteDlg_1650 = 0;
        }
    }
    ClearReceivingFile_430A70();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x425530)
char* TCommunications_Handler::PlayerLabel_425530(int player)
{
    char* s = text_fc5;
    ((Sprintf3_425530)sub_5FCE14)(s, "[%d] %s - %s", player, (char*)PlayerName_42DB70(player), PlayerStateText_425570(player));
    return s;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x425570)
char* TCommunications_Handler::PlayerStateText_425570(int player)
{
    if (IsComputerPlayer_42D650(player)) {
        g_game_6645c4->GetString_41C920(0x4b1, g_665320, 0x20);
        return g_665320;
    }
    if (!IsHumanPlayer_42D610(player)) {
        g_game_6645c4->GetString_41C920(0x4b2, g_665320, 0x20);
        return g_665320;
    }
    unsigned int v = playerTurn_203c[player];
    if (v < 4) {
        g_game_6645c4->GetString_41C920(0x4b3, g_665320, 0x20);
        return g_665320;
    }
    if (v < turn_10c8) {
        g_game_6645c4->GetString_41C920(0x4b4, g_665320, 0x20);
        return g_665320;
    }
    g_game_6645c4->GetString_41C920(0x4b0, g_665320, 0x20);
    return g_665320;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x425650)
void TCommunications_Handler::M_425650(int a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_425650;
    ((TSyncChecker*)cv_s47_15fc)->SetInt_43A0A0(a1);
    ((TSyncChecker*)cv_s47_15fc)->SetInt_43A090(a1);
#else
    this->syncCheck_15fc->SetInt_43A0A0(a1);
    this->syncCheck_15fc->SetInt_43A090(a1);
#endif
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x425680)
void TCommunications_Handler::M_425680(int a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_425680;
    ((TSyncChecker*)cv_s47_15fc)->SetInt_43A0B0(a1);
#else
    syncCheck_15fc->SetInt_43A0B0(a1);
#endif
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4256A0)
void TCommunications_Handler::M_4256A0(int a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_4256a0;
    ((TCommSpeedControl*)cv_s47_15f8)->SetInt_438620(a1);
#else
    turnTiming_15f8->SetInt_438620(a1);
#endif
}
#endif

#ifndef MATCHED_NATIVE
// 0x4256C0 — first (+0x2006) and last (+0x2004) used player slots.
MATCH_FUNC(0x4256C0)
int TCommunications_Handler::UpdatePlayerRange_4256C0()
{
    word_2004 = 0;
    word_2006 = count_12d8 + 1;
    for (int i = 1; i <= count_12d8; i++) {
        if (IsHumanPlayer_42D610(i) || IsComputerPlayer_42D650(i)) {
            word_2004 = (word_2004 > i) ? word_2004 : i;
            word_2006 = (word_2006 < i) ? word_2006 : i;
        }
    }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
#define I32(o) (*(int*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
#define U16(o) (*(unsigned short*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
#define U8(o) (*(unsigned char*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
#define A32(o) ((int*)((char*)this + (o)))
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x425750)
S47C4Screen* S47C4Screen::Init_425750(int hwnd, unsigned char nplayers, int obj664524, R16 rect)
{
    char buf[0x20];
    int i;
    I32(0x1528) = 0;
    for (i = 0; i < 0x83; i++)
        A32(0x1e30)[i] = 0;
    I32(0x4764) = 0;
    for (i = 0; i < 8; i++)
        A32(0x473c)[i] = 1;
    I32(0x15e8) = 0;
    I32(0x15ec) = 0;
    for (i = 0; i < 0x14; i++)
        A32(0x4768)[i] = 0;
    I32(0x47b8) = 0;
    I32(0x47bc) = 0;
    I32(0x47c0) = 0;
    I32(0x470c) = 0;
    I32(0x1608) = 0;
    I32(0x26c4) = 0;
    I32(0x1bec) = 0;
    I32(0x20ec) = 0;
    I32(0x1be8) = 0;
    I32(0x1d9c) = 0;
    R16* z = (R16*)((char*)this + 0x1318);
    memset((char*)this + 0x1318, 0, 0x10);
    I32(0x12d4) = 1;
    *(R16*)((char*)this + 0x12ec) = rect;
    *(R16*)((char*)this + 0x12fc) = *z;
    *(R16*)((char*)this + 0x12dc) = *z;
    I32(0x130c) = hwnd;
    I32(0x18) = obj664524;
    U16(0x12d8) = nplayers;
    I32(0x2068) = 0;
    I32(0x14ac) = 0;
    I32(0x475c) = 0;
    I32(0x46ec) = 0;
    // fixed-arity typedefs: the variadic prototype flushes the first call's pop
    typedef void (__cdecl *L3)(int, int, int);
    typedef void (__cdecl *L4)(int, int, int, int);
    ((L3)sub_4378C0)(g_669558, 0x64e29c, 0x64e2d0);
    ((L4)sub_4378C0)(g_669558, 0x64e264, 0x64e2d0, 0x64e280);
    strcpy(buf, g_str_23_13_05_64E258);
    for (i = 0; buf[i] != 0; i++)
        if (buf[i] == ':')
            buf[i] = '0';
    for (unsigned int j = 1; j <= U16(0x12d8); j++)
    {
        A32(0x157c)[j] = 0x44;
        A32(0x1c18)[j] = 0;
        A32(0x1c40)[i] = 0;
        A32(0x1d70)[j] = 0;
        A32(0x152c)[j] = 0;
        A32(0x1554)[j] = 0;
        A32(0x15a4)[j] = 0;
    }
    I32(0x12a4) = atol_5FCFDC(buf);
    *(C43E740**)((char*)this + 0x160c) = new C43E740;
    *(Name80**)((char*)this + 0x12c8) = new Name80[nplayers + 1];
    *(Name80**)((char*)this + 0x12cc) = new Name80[nplayers + 1];
    *(C437100**)((char*)this + 0x15e8) = new C437100(0x7d0);
    *(C426070**)((char*)this + 0x1dd8) = new C426070[0x1f6];
    *(C4260C0**)((char*)this + 0x1ddc) = new C4260C0[0x1f6];
    ClearReceivingFile_430A70();
    *(C424BC0**)((char*)this + 0x1604) = new C424BC0(hwnd);
    *(C433550**)((char*)this + 0x15f0) = new C433550(hwnd, *(C43E740**)((char*)this + 0x160c));
    *(C438120**)((char*)this + 0x15f8) = new C438120(this);
    *(C439CB0**)((char*)this + 0x15fc) = new C439CB0(this);
    unsigned long t = g_61c3c8();
    I32(0x34fc) = 0;
    I32(0x4704) = 0;
    I32(0x4708) = 0;
    I32(0x1614) = 0;
    I32(0x3528) = 0;
    I32(0x352c) = 0;
    I32(0x20f0) = 0;
    U16(0x46fc) = 0;
    I32(0x26c4) = 0;
    I32(0x2070) = 0;
    I32(0x206c) = 0;
    I32(0x12b8) = 0;
    I32(0x12bc) = 0;
    I32(0x12c0) = 0;
    I32(0x12c4) = 0;
    I32(0x10f0) = 0;
    I32(0x10f4) = 0;
    I32(0x2064) = 0;
    I32(0x15cc) = 0;
    U8(0x1618) = 0;
    I32(0x2100) = 0;
    I32(0x10e0) = 0;
    I32(0x1340) = 0;
    I32(0x1338) = 0;
    I32(0x1334) = 0;
    U8(0x1dcc) = 0;
    I32(0x1328) = 0;
    I32(0x132c) = 0;
    I32(0x1330) = 0;
    I32(0x1310) = 0;
    I32(0x1d9c) = 0;
    I32(0x10ec) = 0;
    I32(0x10e8) = 0;
    g_669558o->LogTime_440C40();
    I32(0x1e34) = t;
    I32(0x1298) = 0;
    I32(0x12a0) = 0;
    I32(0x1288) = 0;
    I32(0x1dd0) = 0;
    strcpy((char*)this + 0x11fa, g_str_x_64DB20);
    strcpy((char*)this + 0x10f8, g_str_x_64DB20);
    strcpy((char*)this + 0x1179, g_str_x_64DB20);
    I32(0x0c) = 0;
    I32(0x10) = 0;
    I32(0x12d0) = 0;
    U16(0x2006) = 1;
    U16(0x2004) = U16(0x12d8);
    I32(0x14ac) = 0;   // after 2004: lets VC6 hoist the +0x12D8 load above it
    I32(0x200c) = 0;
    I32(0x1e38) = 3;
    U8(0x1e31) = 0;
    I32(0x1c) = 0;
    I32(0x20) = 0;
    U8(0x1e70) = 2;
    I32(0x10c8) = 4;
    I32(0x1e3c) = 4;
    U8(0x1e30) = 0;
    I32(0x20bc) = 0;
    I32(0x20f4) = 0;
    I32(0x10dc) = 0x32;
    I32(0x10e0) = 0;
    I32(0x10e4) = 0;
    I32(0x128c) = 0;
    I32(0x1294) = 0;
    sub_4378C0(g_669558, 0x64e240);
    for (int k = 1; k <= U16(0x12d8); k++)
        InitPlayer_42DEC0(k, 0, g_str_x_64DB20, g_str_x_64DB20);
    U8(0x1e30) = 0;
    I32(0x1e34) = 0;
    for (i = 0; i < 8; i++)
        A32(0x46c0)[i] = 5;
    ClearSerials_42AE00();
    M_42AE50();
    for (i = 0; i < 9; i++)
        A32(0x13c0)[i] = 0;
    I32(0x34f8) = 0;
    ResetSend_42FD60();
    ResetRecv_42FD20();
    I32(0x8) = 1;
    ResetPingTimes_42D1D0();
    I32(0x1dd4) = 0;
    I32(0x12a8) = 0;
    for (i = 0; i < 10; i++)
    {
        A32(0x136c)[i] = 0;
        A32(0x2014)[i] = 0xe;
        *(int*)((char*)this + 0x2184 + i * 0x8c) = -1;
        A32(0x34fc)[i] = 0;
        A32(0x1bf0)[i] = -1;
        A32(0x1c40)[i] = 0;
        A32(0x1ab4)[i] = 4;
        A32(0x267c)[i] = 0;
        A32(0x1adc)[i] = 0xc800;
        A32(0x1870)[i] = 0xc800;
    }
    I32(0x1ba8) = 0;
    I32(0x1bac) = 0;
    I32(0x26a4) = 0;
    I32(0x1c68) = 0;
    if (*(C437100**)((char*)this + 0x15e8) != 0)
        (*(C437100**)((char*)this + 0x15e8))->M_437410();
    if (*(C437100**)((char*)this + 0x15ec) != 0)
        (*(C437100**)((char*)this + 0x15ec))->M_437410();
    I32(0x3524) = 1;
    g_61c404((char*)this + 0x1ff0);
    ClearRecvWindow_4308C0();
    I32(0x12b0) = I32(0x12b8);
    I32(0x12bc) = (unsigned)I32(0x12b8) > (unsigned)I32(0x12bc) ? I32(0x12b8) : I32(0x12bc);
    I32(0x12b8) = 0;
    I32(0x12b4) = I32(0x12c0);
    I32(0x12c4) = (unsigned)I32(0x12c0) > (unsigned)I32(0x12c4) ? I32(0x12c0) : I32(0x12c4);
    I32(0x12c0) = 0;
    I32(0x2010) = 0;
    I32(0x4) = 0;
    I32(0x1650) = 0;
    *(C423A70**)((char*)this + 0x1610) = new C423A70;
    I32(0x472c) = 0;
    I32(0x4728) = 0;
    return this;
}
#endif
#undef I32
#undef U16
#undef U8
#undef A32
#pragma function(memset)

#ifndef MATCHED_NATIVE
// 0x426070 — ten-dword clear constructor, returns this.
MATCH_FUNC(0x426070)
S42AF60Row* S42AF60Row::Init_426070()
{
    field_0 = 0;
    field_8 = 0;
    field_4 = 0;
    field_c = 0;
    for (int i = 0; i < 10; ++i)
        slot_10[i] = 0;
    return this;
}
#endif

#ifndef MATCHED_NATIVE
// 0x426090 — row destructor (vector dtor of the +0x1DD8 rows): free the
// +0x08 block and clear the row.
MATCH_FUNC(0x426090)
void S42AF60Row::Free_426090()
{
#ifndef MATCHED_NATIVE
    field_0 = 0;
    if (field_8)
        free_5F90B0(field_8);
    field_8 = 0;
    field_4 = 0;
    field_c = 0;
    for (int i = 0; i < 10; ++i)
        slot_10[i] = 0;
#endif
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4260C0)
R42AE50Row18* R42AE50Row18::Clear_4260C0()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    return this;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4260E0 — row destructor (vector dtor of the +0x1DDC rows): free the
// +0x00 block and clear the row.
MATCH_FUNC(0x4260E0)
void R42AE50Row18::Free_4260E0()
{
#ifndef MATCHED_NATIVE
    if (field_0)
        free_5F90B0(field_0);
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
#endif
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x426110)
void TCommunications_Handler::M_426110()
{
    AbortTransfers_431680();
    M_42BF00();
    CloseSession_42F820();
    ReleaseComm_42F8E0();
    FreeHostOptions_42FB90();
    delete (V426110*)closeDlg_206c;
    ClearReceivingFile_430A70();
    delete (V426110*)log_160c;
    if (cmdLog_1610) {
        TCommandLog* r = cmdLog_1610;
        r->Close_4240E0();
        free_5F90B0(r);
    }
    free_5F90B0(names_12c8);
    free_5F90B0(field_12cc);
    int pad0 = 0;
    GPTR(S42AF60Row)* rp = &rows_1DD8;
    for (unsigned int i = 0; i <= 501; i++) {
        
        if ((*rp)[i].field_4)
            ((Log13Fn_426110)sub_4378C0)(g_669558, "NO MSG Slot#%d  Ser#%d  Len=%d  DEST=%d,%d,%d,%d,%d,%d,%d,%d ",
                i, (*rp)[i].field_4, (*rp)[i].field_c, (*rp)[i].slot_10[1], (*rp)[i].slot_10[2], (*rp)[i].slot_10[3],
                (*rp)[i].slot_10[4], (*rp)[i].slot_10[5], (*rp)[i].slot_10[6], (*rp)[i].slot_10[7], (*rp)[i].slot_10[8]);
    }
    delete[] (R426110*)rows_1DD8;
    delete[] (R426110b*)rows_1DDC;
    if (field_2068)
        CoUninitialize();
    delete (D4371A0*)cmdQueue_15e8;
    delete (D433750*)lobby_15f0;
    delete (D4382B0*)turnTiming_15f8;
    delete (D439D40*)syncCheck_15fc;
    delete (D4378C0*)errors_1604;
    M_4254F0();
}
#endif

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4262E0)
void TCommunications_Handler::KillAnyMissingPlayers_4262E0()
{
    for (unsigned int i = 1; i <= count_12d8; i++) {
        if (IsHumanPlayer_42D610(i)) {
            unsigned long size = 0;
            DP_4262E0->GetPlayerName(dpId_1e44[i], 0, &size);
            void* buf = new_5F8F60(size);
            long hr = DP_4262E0->GetPlayerName(dpId_1e44[i], buf, &size);
            free_5F90B0(buf);
            if (hr) {
                Msg4262E0 msg;
                msg.slot = i;
                msg.id = dpId_1e44[i];
                msg.turn = turn_10c8;
                TxMessage_42BAF0(0, 0x4b, (int)&msg, 0x10, 0);
                if (!stopTurn_13bc[i]) {
                    DropPlayer_429770(i, dpId_1e44[i]);
                    ((Log3Fn_4262E0)sub_4378C0)(log_160c, 1, "DropDeadPlayer() called from KillAnyMissingPlayers()");
                }
            }
        }
    }
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
// 0x4263E0 — forward to the +0x15E8 record table (0x437520).
MATCH_FUNC(0x4263E0)
int TCommunications_Handler::QueueCommand_4263E0(int a1, int a2, int a3, int a4, unsigned char a5, int a6, int a7)
{
    return cmdQueue_15e8->Add_437520(a1, a2, a3, a4, a5, a6, a7);
}
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
// 0x426420 — check the +0x1610 player settings: with pending entries
// (+0x4) poll 0x424430(&result, &b, &d); on 2/0/other-than-1,4 show
// string 0x2336 (2 only), reset (0x4242F0) and flag the app's +0x149C screen
// (+0x17A8 = 1, kept at +0x4700). Otherwise take the result from the +0x15E8
// table (0x437760, or 0x4377C0 by turn when networked). A result that
// 0x4243A0 rejects resets the settings (0x4241B0) and shows string 0x2333.
// Stores the world time at +0x1614 and returns the result.
MATCH_FUNC(0x426420)
int TCommunications_Handler::CheckSettings_426420()
{
#ifndef MATCHED_NATIVE
    int result = 0;
    int b = 1;
    unsigned int t = g_game_6645c4->world_41C->world_time_10;
    char buf[260];
    if (cmdLog_1610->playing_4 > 0) {
        int d;
        int r = cmdLog_1610->ReadCommand_424430(&result, &b, &d);
        if (r != 1) {
            TCommandLog* s = cmdLog_1610;
            strcpy(buf, s->text_420);
            if (r == 2) {
                TEasy_Panel* p = (TEasy_Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
                if (p)
                    p->MessageBoxId_4A5CE0(0x2336, 0, 0x1c2, 0x64, 1);
                cmdLog_1610->ClosePlayback_4242F0();
                gameScreen_4700 = (char*)(int)g_game_6645c4->screen_game_149c;
                if (gameScreen_4700)
                    *(int*)(gameScreen_4700 + 0x17a8) = 1;
            } else if (r == 0) {
                gameScreen_4700 = (char*)(int)g_game_6645c4->screen_game_149c;
                if (gameScreen_4700)
                    *(int*)(gameScreen_4700 + 0x17a8) = 1;
            } else if (r != 4) {
                s->ClosePlayback_4242F0();
                gameScreen_4700 = (char*)(int)g_game_6645c4->screen_game_149c;
                if (gameScreen_4700)
                    *(int*)(gameScreen_4700 + 0x17a8) = 1;
            }
        }
    } else if (programState_1e38 == 3) {
        result = cmdQueue_15e8->NextPending_437760(&b);
    } else if (multiplayer_10e4 == 0) {
        result = cmdQueue_15e8->NextPending_437760(&b);
    } else {
        result = cmdQueue_15e8->NextForTurn_4377C0(turn_10c8, &b);
    }
    if (result && cmdLog_1610->recording_0 > 0) {
        if (!cmdLog_1610->WriteCommand_4243A0(result, b, t)) {
            cmdLog_1610->CloseRecord_4241B0();
            TEasy_Panel* p = (TEasy_Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p)
                p->MessageBoxId_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
        }
    }
    field_1614 = t;
    return result;
#else
    return 0;
#endif
}
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x426600 — 0x426620 with a zero third argument.
MATCH_FUNC(0x426600)
int TCommunications_Handler::NewCommand_426600(int a1, int a2, int a3)
{
    return NewCommand_426620(a1, a2, 0, a3);
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x426620 — queue a command: in a session (+0x10E4) send it as message 0x3E
// (an error goes to the +0x1604 reporter as "NewCmnd"); otherwise store it in
// the +0x15E8 table for turn +0x10C8 + the +0x1E70 offset (0x4263E0). The
// turn local keeps its sum ahead of the 0x437880 call, as in the original.
MATCH_FUNC(0x426620)
int TCommunications_Handler::NewCommand_426620(int a1, int a2, int a3, int a4)
{
    if (multiplayer_10e4) {
        long hr = TxMessage_42BAF0(0, 0x3e, a1, a2, 0);
        errors_1604->ReportError_424C20(hr, "NewCmnd");
        return 1;
    }
    int turn = cmdTurnOffset_1e70 + turn_10c8;
    QueueCommand_4263E0(turn, a1, a2, me_10e0, cmdQueue_15e8->NextSeq_437880(turn_10c8), a3, a4);
    return 1;
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4266B0)
void TCommunications_Handler::M_4266B0(int a1)
{
    syncCheck_15fc->SetInt_43A070(a1);
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4266D0)
void TCommunications_Handler::ResetSaveChecksum_4266D0()
{
    saveChecksum_20f8 = 0x2a;
    ((Log4Fn_4266D0)sub_4378C0)(log_160c, 6, "SaveGameChecksum set to %d", 0x2a);
    ((T4266D0*)g_saved_game_list_66450c)->Default_439410(block_26b0);
    FillSaveHeader_432470((S26B0SaveHdr*)block_26b0);
    field_26c4 = 1;
    validSave_26c8 = 0;
    ((T4266D0*)g_saved_game_list_66450c)->SaveAuto_439BD0(block_26b0);
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x426740)
int S426740::StartTurn_426740(unsigned int arg)
{
#ifndef MATCHED_NATIVE
    unsigned long now;
    int flag = 0;
    if (field_206c)
        field_206c->Tick_45C100();
    field_4700 = (T426740Panel*)Scr426740();
    if (field_10e4 == 0)
        return field_1e38 == 4 ? 0 : -1;
    if (field_10e0 > field_12d8)
        return 0;
    now = timeGetTime();
    if (now - g_665354 >= 5000) {
        ((Log2Fn_426740)sub_4378C0)(g_669558, DebugLine_42D6C0(6));
        ((Log2Fn_426740)sub_4378C0)(g_669558, DebugLine_42D6C0(5));
        ((Log2Fn_426740)sub_4378C0)(g_669558, DebugLine_42D6C0(4));
        ((Log2Fn_426740)sub_4378C0)(g_669558, DebugLine_42D6C0(3));
        ((Log2Fn_426740)sub_4378C0)(g_669558, DebugLine_42D6C0(2));
        ((Log2Fn_426740)sub_4378C0)(g_669558, DebugLine_42D6C0(1));
        g_665354 = now;
    }
    ReceivePump_427120();
    field_1344[field_10e0] = now;
    if (field_10c8 < 6) {
        field_2070 = 0;
        field_46b8 = 0;
        field_4760 = 0;
    }
    if (field_10c8 == 7 && field_4760 == 0) {
        field_4760 = 1;
        ((Log4Fn_426740)sub_4378C0)(field_160c, 6, 0x64e368, ++field_20f8);
    }
    M_433350();
    TimeoutNoRoute_431CE0();
    int v = field_1e70 + field_10c8;
    if (field_10e4 != 0 && field_1e38 != 3 && field_203c[field_10e0] != field_10c8) {
        field_203c[field_10e0] = field_10c8;
        T426740Pkt pkt;
        if (field_10c8 > 6) {
            pkt.a = field_15f8->M_438880();
            pkt.b = field_15f8->M_438C00();
            field_47c0 = 0;
            for (int i = 0; i < 20; i++)
                field_47c0 = field_47c0 > field_4768[i] ? field_47c0 : field_4768[i];
            field_47c0 = field_47c0 > 0 ? field_47c0 : 0;
            field_47c0 = field_47c0 < 200 ? field_47c0 : 200;
            field_47c0 = (field_47c0 + 5) / 10;
            pkt.a += (unsigned char)field_47c0;
            if (field_20f4 == 0)
                field_15f8->SetPlayerSpeed_438550(field_10e0, pkt.b, pkt.a);
        }
        g_772a80 = timeGetTime();
        pkt.type = 0x44;
        pkt.v = v;
        TxMessage_42BAF0(0, 0x44, &pkt, 12, 0);
    }
    field_15fc->Tick_439F40(field_10c8);
    if (field_10e8 == 1 && arg >= field_10ec)
        return 0;
    if (field_15f8->GetBufLeft_438680() && field_10c8 > 6)
        return field_15f8->M_438730(field_10c8);
    if (field_47bc == 0)
        field_47bc = timeGetTime();
    unsigned long last = 0;
    if (!AllReachedTurn_42AAF0()) {
        if (field_1e38 < 5)
            return 0;
        field_15f8->M_438690();
        unsigned long now2 = timeGetTime();
        for (unsigned int i = 1; i <= field_12d8; i++) {
            if (IsHumanPlayer_42D610(i) && i != field_10e0) {
                if (last <= field_1344[i])
                    last = field_1344[i];
                unsigned long d = now2 - field_1344[i];
                if (d > 40000 && field_10c8 > 7)
                    flag = 1;
                if (field_10c8 <= 7 && d > 120000) {
                    ((Log4Fn_426740)sub_4378C0)(g_669558, 0x64e3c8, field_10c8, d);
                    if (field_1c)
                        Kick_42F940(i);
                }
                if (field_206c && field_206c->DropRecommended_45BEE0(i) && field_206c->IsHostOrCandidate_45C790())
                    Kick_42F940(i);
            }
        }
        unsigned long t = field_12d0;
        if (last > t)
            t = last;
        unsigned long dt = now2 - t;
        if (dt > 40000) {
            PingIdlePlayers_427410(1);
            field_12d0 = timeGetTime();
        }
        field_15f8->M_438820();
        if (field_2070 && !field_206c && field_10c8 > 7
            && (now2 - field_2070 > 60000 || flag) && !g_75ff38) {
            int me = GetMe_42D470();
            if (!g_game_6645c4->array_1095[me] && g_game_6645c4->world_41C && !g_game_6645c4->world_41C->game_state_29) {
                T426740Panel* w = (T426740Panel*)Scr426740();
                if (w && !field_4764) {
                    field_4764 = 1;
                    g_game_6645c4->UnregisterPanels_5B1560(0);
                    g_panel_system_66ea48.SetCurrentPanel_49F770((const char*)0x64e3bc, 0);
                    field_206c = new T426740Com(w, 1, 0, 0);
                    field_4764 = 0;
                }
            }
        }
        return 0;
    }
    field_2070 = now;
    if (field_206c) {
        if (field_206c->M_45C4E0()) {
            field_206c->Close_45C880();
            KillAnyMissingPlayers_4262E0();
        } else {
            char buf[260];
            int n;
            if (field_206c->CanSave_45C6E0(buf, &n)) {
                if (n == 0)
                    n = field_20f8 + field_10c8;
                M_431F50(buf, n);
            } else
                return 0;
        }
    }
    if (field_1e38 != 5)
        return 0;
    field_15f8->StartTurn_438700();
    int a = 0, b = 0;
    if (field_1c)
        field_15f8->AdjustSpeed_438C50(&a, &b, 1);
    field_20bc = 0;
    field_10c8++;
    field_4768[field_47b8] = timeGetTime() - field_47bc;
    if (++field_47b8 > 19)
        field_47b8 = 0;
    field_47bc = 0;
    if ((field_20f0 == 0 || now >= field_20f0) && field_10c8 > 7) {
        if (field_20f0 && field_1c && !field_10e8 && g_game_6645c4->M_422180("AUTOMPSAVE")
            && !g_game_6645c4->CurrentPlayer_41F840()->field_a2) {
            if (field_26c8) {
                IssueSave_432A60(field_26cc, 0);
            } else {
                char name[260];
                MakeSaveName_426F50(name, 0, 1);
                IssueSave_432A60(name, 0);
            }
        }
        field_20f0 = now + 300000;
    }
    if (field_10c8 >= field_20f4 + 2 && field_20f4 > 0) {
        if (field_4700)
            field_4700->ShowPause_4DB790(0, 0);
        field_20f4 = 0;
        if (field_1c)
            M_4256A0(1);
    }
    ((Log6Fn_426740)sub_4378C0)(g_669558, 0x64e384, field_10c8, arg, a, b);
    CheckPlayerStopTurn_428AF0(field_10c8);
    return field_15f8->M_438640();
#else
    (void)arg;
    return 0;
#endif
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x426F10 — count a vote (+0x46B8, logged) and mark slots 1..8 of the
// +0x4738 dialog state.
MATCH_FUNC(0x426F10)
void TCommunications_Handler::IncrementVoteCount_426F10()
{
    ((Log4Fn_4266D0)sub_4378C0)(log_160c, 1, "Incrementing vote count to %d", ++voteCount_46b8);
    for (int i = 1; i <= 8; i++)
        array_4738[i] = 1;
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x426F50)
void TCommunications_Handler::MakeSaveName_426F50(char* buf, char* name, int a3)
{
    int t;
    char ext[0x104];
    char title[0x104];
    char date[0x100];
    char empty[0x104];
    char tm[0x100];
    char when[0x400];
    time_5FD3A5(&t);
    localtime_5FD245(&t);
    ((Sprintf0_426F50)sub_5FCE14)(empty, "");
    if (name)
        ((Sprintf1_426F50)sub_5FCE14)(title, "%s", name);
    else
        ((Sprintf1_426F50)sub_5FCE14)(title, "%s", g_game_6645c4->GetStringStatic_020(0x26e1));
    if (a3)
        ((Sprintf0_426F50)sub_5FCE14)(ext, ".mgs");
    else
        ((Sprintf0_426F50)sub_5FCE14)(ext, "");
    GetDateFormatA(0x400, 0, 0, "dd'-'MMM'-'yyyy", date, 0x100);
    GetTimeFormatA(0x400, 0, 0, "HH'`'mm'`'ss", tm, 0x100);
    ((Sprintf2_426F50)sub_5FCE14)(when, "%s %s", date, tm);
    ((Sprintf4_426F50)sub_5FCE14)(buf, "%s - %s %s%s", title, empty, when, ext);
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x427080)
void TCommunications_Handler::Trace_427080(int ser, int from, int exec_turn,
                                   unsigned char cmd, unsigned char seq)
{
    if (gtdEnabled_1dcc)
        ((Log9Fn_427080)sub_4378C0)(g_669558,
            "GTD: RX Ser#%d From P#%d T#%ld ToExecT#%d Cmd=%d '%c' Seq=%d",
            ser, from, turn_10c8, exec_turn, cmd, cmd, seq);
}
#endif
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4270D0)
char* TCommunications_Handler::Stats_4270D0()
{
    g_664F20[0] = 0;
    ((Sprintf7Fn_4270D0)sub_5FCE14)(g_664F20, "%ld,%ld,%ld,%ld,%ld",
        (int)this->field_10f4, (int)this->field_10f0,
        this->f_4728, g_665344, ((int)this->field_47c0));
    return g_664F20;
}
#endif
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x427120)
void TCommunications_Handler::ReceivePump_427120()
{
    if (multiplayer_10e4 == 0)
        return;
    if (gtdEnabled_1dcc)
        DeliverStoredGtd_42AC10();
    int go = 1;
    if (g_665348 != 0)
    {
        unsigned long n = 0;
        long hr = ((IDP427120*)g_665340)->GetMessageCount(g_665348, &n);
        if (hr != 0)
        {
            errors_1604->ReportError_424C20(hr, "MsgWait");
            go = 0;
        }
        else if (n == 0)
            go = 0;
    }
    if (go)
    {
        ReceiveMessages_427200();
        if (gtdEnabled_1dcc)
            DeliverStoredGtd_42AC10();
    }
    if (gtdEnabled_1dcc)
        ResendOldest_42B3F0();
    PingIdlePlayers_427410(0);
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4271C0 — flag +0x12A8, run the world's 0x5CD6B0 after turn 7, then pump.
MATCH_FUNC(0x4271C0)
void TCommunications_Handler::M_4271C0()
{
    shuttingDown_12a8 = 1;
    if (g_game_6645c4->world_41C && turn_10c8 > 7)
        g_game_6645c4->world_41C->SendZoneScore_5CD6B0();
    ReceivePump_427120();
}
#endif
#undef DP_4262E0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x427200)
void TCommunications_Handler::ReceiveMessages_427200()
{
    int from = 0;
    int to = 0;
    if (!g_665340)
        return;
    unsigned long peek = 0xfa0;
    unsigned long size = 0xfa0;
    unsigned long start = timeGetTime();
    unsigned long count = 0;
    char* p = buf_24;
    if (DP_427200->GetMessageCount(g_665348, &count) == 0 && count > 10)
        ((Log3Fn_427200)sub_4378C0)(g_669558, "!!! DPMsgCount = %u", count);
    for (;;) {
        unsigned long t = timeGetTime();
        long hr = DP_427200->Receive(&from, &to, 8, 0, &peek);
        unsigned long d = timeGetTime() - t;
        if (d > 50)
            ((Log3Fn_427200)sub_4378C0)(g_669558, "!!! Receive Peek slow - %u msec", d);
        if (hr == 0) {
            if (peek >= 0xfa0) {
                ((Log4Fn_427200)sub_4378C0)(g_669558, "True overflow %d requested.  Max = %d", size, 0xfa0);
                return;
            }
            size = peek;
        } else
            size = 0xfa0;
        t = timeGetTime();
        long hr2 = DP_427200->Receive(&from, &to, 1, p, &size);
        d = timeGetTime() - t;
        if (d > 50)
            ((Log3Fn_427200)sub_4378C0)(g_669558, "!!! Receive slow - %u msec", d);
        if (timeGetTime() - start > 500)
            ((Log3Fn_427200)sub_4378C0)(g_669558, "!!! In Receive Loop for %u ms", timeGetTime() - start);
        if (hr2 == (long)0x887700be)
            return;
        if (size == 0)
            return;
        if (hr2 != 0) {
            errors_1604->ReportError_424C20(hr2, "Rcv MSG");
            return;
        }
        bytesRx_12b8 += size;
        msgsRx_1334++;
        p[size] = 0;
        if (from == 0) {
            HandleSystemMessage_429A50(size, p, 0, to);
            return;
        }
        if (dropRx_470c)
            continue;
        HandleMessage_427600(size, p, from, to, 0);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x427410 — in a session, ping (0x427490) every live remote slot not heard
// from for 8 s, or all of them when a1 is set.
MATCH_FUNC(0x427410)
void TCommunications_Handler::PingIdlePlayers_427410(int a1)
{
    if (multiplayer_10e4) {
        unsigned long now = timeGetTime();
        for (unsigned int i = 1; i <= count_12d8; i++) {
            if (IsHumanPlayer_42D610(i) && i != me_10e0) {
                if (now - pingTime_1394[i] > 8000 || a1)
                    SendPing_427490(i);
            }
        }
    }
}
#endif
#undef DP_4262E0
#undef DP_427200

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x427490)
int TCommunications_Handler::SendPing_427490(int player)
{
    unsigned long now = timeGetTime();
    g_664f18.type = '1';
    g_664f18.time = now;
    int to;
    if (player == 0) {
        for (unsigned int i = 1; i <= count_12d8; i++)
            pingTime_1394[i] = now;
        to = 0;
    } else {
        pingTime_1394[player] = now;
        to = dpId_1e44[player];
    }
    return FastSend_427550(to, (char*)&g_664f18, 8, 0, 0, 1) == 0;
}
#endif
#undef DP_4262E0
#undef DP_427200

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x427510 — raw DirectPlay Send unless +0x470C (drop) is set (then 0).
MATCH_FUNC(0x427510)
long TCommunications_Handler::Send_427510(int from, int to, unsigned long flags, void* data, unsigned long size)
{
    long hr = 0;
    if (!dropRx_470c)
        hr = DP_427510->Send(from, to, flags, data, size);
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x427550 — FastTX: Send `size` bytes from the local id to `to`, counting
// +0x4718; refuses self-sends and a missing local id (E_FAIL).
MATCH_FUNC(0x427550)
int TCommunications_Handler::FastSend_427550(int to, char* buf, int size, int a4, int a5, int a6)
{
    if (to == g_665348) {
        ((Log2Fn_427550)sub_4378C0)(g_669558, "No send-to-self FastTX");
        return 0x80004005;
    }
    if (!g_665348)
        return 0x80004005;
    fastTxBytes_4718 += size;
    long hr = DP_427510->Send(g_665348, to, 0, buf, size);
    if (hr < 0)
        ((Log3Fn_427550)sub_4378C0)(log_160c, 3, "FastSend FAILED!!!!!!!!!!!!!!!!!!!!!!!!");
    if (hr == 0x80070057) {
        ((Log2Fn_427550)sub_4378C0)(g_669558, "FastTX to invalidparams ignored");
        return hr;
    }
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
// 2026-12-21 (wave 4, 6): need/rest/sz locals, slot pointers to h.size/h.data, size - 0x20c compare: 6..7.
WIP_FUNC(0x427600)
int TCommunications_Handler::HandleMessage_427600(unsigned long size, char* buf, int from, int to, int a5)
{
#ifndef MATCHED_NATIVE
    int p;
    if (FileXferMessage_42FDB0(size, buf, from, to))
        return 1;
    if (HandleGameMessage_432D70(&size, buf, &from, to))
        return 1;
    p = FindPlayer_430F40(from);
    if (buf[0] == 'I') {
        UnlinkToLevel_42D020(5);
        PostNotify_428460(0x17ac);
        PostNotify_428460(0x17b3);
        return 1;
    }
    if (buf[0] == 'Z') {
        H427600 h = *(H427600*)buf;
        P427600 s = *(P427600*)(buf + 0xc);
        char d[0x20c];
        h.size += 0x198;
        h.data = (char*)new_5F8F60(h.size);
        UnpackSettings_429280((D429280*)d, (P429280*)&s);
        memcpy(h.data, d, 0x20c);
        memcpy(h.data + 0x20c, buf + 0x80, s.w6c);
        ((S8_427600)sub_5FCE14)(text_fc5,
            " Player Data (with our new sendshareddata)> P1=%d P2=%d P3=%d P4=%d P5=%d P6=%d P7=%d P8=%d ",
            dpId_1e44[1], dpId_1e44[2], dpId_1e44[3], dpId_1e44[4], dpId_1e44[5],
            dpId_1e44[6], dpId_1e44[7], dpId_1e44[8]);
        ((L2_427600)sub_4378C0)(g_669558, text_fc5);
        if (!isHost_1c) {
            ((L2_427600)sub_4378C0)(g_669558, "Checking state for options rcvd from host.");
            if (programState_1e38 == 3) {
                ((L2_427600)sub_4378C0)(g_669558, "Group options rcvd from host.");
                if (h.size >= 0x20c) {
                    memcpy(&sharedDirty_1e30, h.data, 0x20c);
                    if (h.size >= hostOptionsSize_2010 + 0x20c)
                        SetHostOptions_42FAE0(h.data + 0x20c, hostOptionsSize_2010);
                    PostNotify_428460(0x17ae);
                }
                turn_10c8 = field_1e3c;
                field_10dc = field_1e6c;
                SetSelfId_429650();
                if (field_200c) {
                    int i;
                    M_4254D0();
                    ((L2_427600)sub_4378C0)(g_669558, "Host Launched game");
                    UpdatePlayerRange_4256C0();
                    ((L3_427600)sub_4378C0)(g_669558, "OPTIONS SET - program state = %d", programState_1e38);
                    programState_1e38 = 5;
                    ResetPingTimes_42D1D0();
                    M_42AE50();
                    for (i = 1; i < 10; i++)
                        stopTurn_13bc[i] = 0;
                    for (i = 1; i <= count_12d8; i++) {
                        if (dpId_1e44[i]) {
                            expectedSerial_1de0[i] = i * 2000;
                            ((L4_427600)sub_4378C0)(g_669558, "Set expected ser# for player %d to %d", i,
                                                    i * 2000 + 1);
                        }
                    }
                    this->mySerial_1d9c = me_10e0 * 2000 + 1;
                    ((L3_427600)sub_4378C0)(g_669558, "Set my serial number to %d",
                                            this->mySerial_1d9c);
                    PostNotify_428460(0x17ae);
                    PostNotify_428460(0x17af);
                }
                if (!field_200c && !this->mySerial_1d9c && me_10e0) {
                    this->mySerial_1d9c = me_10e0 * 2000 + 1;
                    ((L3_427600)sub_4378C0)(g_669558, "Serial # was 0, setting my serial number to %d",
                                            this->mySerial_1d9c);
                }
                UpdateAllPlayers_42F0E0();
            }
        }
        hostPlayer_2008 = *(int*)(h.data + 0x1d8);
        free_5F90B0(h.data);
        return 1;
    }
    if (buf[0] == '@')
        return 1;
    if (buf[0] == '{') {
        LogChat_429A10(p, buf);
        return 1;
    }
    if (!p) {
        R427600 r;
        r.t = 'A';
        r.v = MI427600(8);
        if (!g_665348)
            return 0;
        Send_427510(g_665348, from, 0, &r, 8);
        fastTxBytes_4718 += 8;
        bytesTx_12c0 += 8;
        return 0;
    }
    time_1344[p] = timeGetTime();
    if (buf[0] == 'K' && programState_1e38 == 3) {
        ((L4_427600)sub_4378C0)(g_669558, "KILL Message recieved from %d to kill dcoID #%d ", from,
                                MI427600(0x10));
        if (MI427600(8) == expectedSerial_1de0[p] + 1)
            expectedSerial_1de0[p] = MI427600(8);
        SendGtdAck_42B1C0(MI427600(8), p);
        expectedSerial_1de0[MI427600(0xc)] = 0;
        if (MI427600(0x10) != g_665348)
            return 1;
        PostNotify_428460(0x17b3);
        return 1;
    }
    if (buf[0] == 'C') {
        char* q = gtdEnabled_1dcc ? buf + 0xc : buf + 8;
        if (q[0x10] && programState_1e38 != 3) {
            ((L5s_427600)sub_4378C0)(g_669558, "DISCARD: ChtPregame=%d PgmState=%d  Msg=%s",
                                     (unsigned char)q[0x10], programState_1e38, q + 0x11);
            return 0;
        }
        ((L5s_427600)sub_4378C0)(g_669558, "CHAT: ChtPregame=%d PgmState=%d  Msg=%s",
                                 (unsigned char)q[0x10], programState_1e38, q + 0x11);
    }
    if (buf[0] == 'A') {
        RxGtdAck_42B280(MI427600(4), p);
        M_42B300();
        return 1;
    }
    if (buf[0] == 'R') {
        ((L2_427600)sub_4378C0)(g_669558, "PLAYER READY MSG");
        if (!isHost_1c)
            return 1;
        if (field_200c)
            return 1;
        ready_1e74[p] = (unsigned char)buf[1];
        ((L4_427600)sub_4378C0)(g_669558, "Rcvd Ready=%d from player %d", (unsigned char)buf[1], p);
        flags_1fdc[me_10e0] = 0;
        civ_1e9c[p] = (unsigned char)buf[2];
        slot_1ec4[p] = (unsigned char)buf[3];
        opt3_1eec[p] = (unsigned char)buf[4];
        color_1f14[p] = (unsigned char)buf[5];
        team_1f3c[p] = (unsigned char)buf[6];
        array_1f64[p] = MI427600(8);
        array_1f8c[p] = (unsigned char)buf[0xc];
        ((S7_427600)sub_5FCE14)(text_fc5, " Plr Rdy: P1=%d P2=%d P3=%d P4=%d P5=%d P6=%d P7=%d",
                                civ_1e9c[p], slot_1ec4[p], opt3_1eec[p], color_1f14[p],
                                team_1f3c[p], array_1f64[p], array_1f8c[p]);
        ((LL5_427600)sub_4378C0)(log_160c, 6, "Rcvd Ready=%d from player %d", (unsigned char)buf[1], p);
        ((LL3_427600)sub_4378C0)(log_160c, 6, text_fc5);
        if (!IsHumanPlayer_42D610(p))
            SetPlayerState_42D5B0(p, 2);
        sharedDirty_1e30 = 1;
        UpdatePlayer_42F130(p, 0);
        PostNotify_428460(0x17ac);
        return 1;
    }
    if (buf[0] == '1') {
        int t = MI427600(4);
        int v = cmdTurnOffset_1e70 + turn_10c8;
        if (multiplayer_10e4 != 0 && programState_1e38 != 3 && playerTurn_203c[me_10e0] != turn_10c8) {
            playerTurn_203c[me_10e0] = turn_10c8;
            T426740Pkt pkt;
            if (turn_10c8 > 6) {
                pkt.a = ((T426740Q*)turnTiming_15f8)->M_438880();
                pkt.b = ((T426740Q*)turnTiming_15f8)->M_438C00();
                field_47c0 = 0;
                for (int i = 0; i < 20; i++)
                    field_47c0 = field_47c0 > field_4768[i] ? field_47c0 : field_4768[i];
                field_47c0 = field_47c0 > 0 ? field_47c0 : 0;
                field_47c0 = field_47c0 < 200 ? field_47c0 : 200;
                field_47c0 = (field_47c0 + 5) / 10;
                pkt.a += (unsigned char)field_47c0;
                if (field_20f4 == 0)
                    turnTiming_15f8->SetPlayerSpeed_438550(me_10e0, pkt.b, pkt.a);
            }
            g_772a80 = timeGetTime();
            pkt.type = 0x44;
            pkt.v = v;
            TxMessage_42BAF0(0, 0x44, (int)&pkt, 12, 0);
        }
        R427600 r;
        r.t = 0x32;
        r.v = t;
        long hr = FastSend_427550(dpId_1e44[p], (char*)&r, 8, 0, 0, 1);
        errors_1604->ReportError_424C20(hr, "TX Ping");
        return 1;
    }
    if (buf[0] == '3') {
        R427600 r;
        char line[0x100];
        r.t = 0x34;
        r.v = MI427600(4);
        long hr = FastSend_427550(dpId_1e44[p], (char*)&r, 8, 0, 0, 1);
        errors_1604->ReportError_424C20(hr, "TX Debug Ping");
        ((Ss2_427600)sub_5FCE14)(line, "Received debug ping from %s (#%d)", (char*)PlayerName_42DB70(p), p);
        ((L2_427600)sub_4378C0)(g_669558, line);
        chatLog_18->AddLine_422A80("DEBUG", line, -1, 0);
        return 1;
    }
    if (buf[0] == '?') {
        if (!isHost_1c)
            return 1;
        int q = FindPlayer_430F40(MI427600(4));
        if (programState_1e38 == 3) {
            ((S3_427600)sub_5FCE14)(text_fc5, " P#%d reported P#%d (dco=%d) was invalid ", p, q,
                                    MI427600(4));
            ((L2_427600)sub_4378C0)(g_669558, text_fc5);
            ((L5_427600)sub_4378C0)(g_669558,
                "Rcvd Missing Player report for player #%d, ID=%d from player %d", q, MI427600(4), p);
            ready_1e74[q] = 0;
            flags_1fdc[q] = 1;
            sharedDirty_1e30 = 1;
            return 1;
        }
        ((L5_427600)sub_4378C0)(g_669558, "Rcvd MAX TX report for player #%d, ID=%d from player %d",
                                q, MI427600(4), p);
        ((LL4_427600)sub_4378C0)(log_160c, 1,
                                 "Got MSGTYPE_MISSING_PLAYER. Kicking player #%d, and saving.", q);
        Kick_42F940(q);
        return 1;
    }
    if (buf[0] == '2') {
        int el = timeGetTime() - MI427600(4);
        int v = cmdTurnOffset_1e70 + turn_10c8;
        if (multiplayer_10e4 != 0 && programState_1e38 != 3 && playerTurn_203c[me_10e0] != turn_10c8) {
            playerTurn_203c[me_10e0] = turn_10c8;
            T426740Pkt pkt;
            if (turn_10c8 > 6) {
                pkt.a = ((T426740Q*)turnTiming_15f8)->M_438880();
                pkt.b = ((T426740Q*)turnTiming_15f8)->M_438C00();
                field_47c0 = 0;
                for (int i = 0; i < 20; i++)
                    field_47c0 = field_47c0 > field_4768[i] ? field_47c0 : field_4768[i];
                field_47c0 = field_47c0 > 0 ? field_47c0 : 0;
                field_47c0 = field_47c0 < 200 ? field_47c0 : 200;
                field_47c0 = (field_47c0 + 5) / 10;
                pkt.a += (unsigned char)field_47c0;
                if (field_20f4 == 0)
                    turnTiming_15f8->SetPlayerSpeed_438550(me_10e0, pkt.b, pkt.a);
            }
            g_772a80 = timeGetTime();
            pkt.type = 0x44;
            pkt.v = v;
            TxMessage_42BAF0(0, 0x44, (int)&pkt, 12, 0);
        }
        ((LL5_427600)sub_4378C0)(log_160c, 7, "RX PONG P#%d (Elapsed=%d msec)", p, el);
        if (field_20f4)
            return 1;
        turnTiming_15f8->SetLatency_438590(p, el);
        return 1;
    }
    if (buf[0] == '4') {
        char line[0x100];
        int el = timeGetTime() - MI427600(4);
        ((Ss3_427600)sub_5FCE14)(line, "%s #%d Debug ping - elapsed=%d", (char*)PlayerName_42DB70(p), p, el);
        ((L2_427600)sub_4378C0)(g_669558, line);
        chatLog_18->AddLine_422A80("DEBUG", line, -1, 0);
        return 1;
    }
    if (buf[0] == 'Y') {
        if (programState_1e38 != 3)
            return 1;
        expectedSerial_1de0[p] = MI427600(4);
        FreeGtdFrom_42AEE0(p);
        return 1;
    }
    if (programState_1e38 < 4 && (buf[0] != 'C' || !(gtdEnabled_1dcc ? buf + 0xc : buf + 8)[0x10]))
        return 0;
    if (gtdEnabled_1dcc) {
        if (buf[0] == 'X') {
            ResendSerial_42B7B0(MI427600(4), p);
            return 1;
        }
        if (!expectedSerial_1de0[p]) {
            ((L4_427600)sub_4378C0)(g_669558, "+++First contact with P#%d Next Serial Init to %d", p,
                                    MI427600(8));
            expectedSerial_1de0[p] = MI427600(8) - 1;
        }
        unsigned int nx = expectedSerial_1de0[p] + 1;
        if ((unsigned int)MI427600(8) < nx) {
            SendGtdAck_42B1C0(MI427600(8), p);
            return 1;
        }
        if ((unsigned int)MI427600(8) > nx) {
            storedOutOfOrder_1330++;
            StoreGtd_42AFB0(MI427600(8), buf, size, from, to);
            SendGtdAck_42B1C0(MI427600(8), p);
            M_42B9C0(nx, p);
            return 1;
        }
        if (!a5)
            SendGtdAck_42B1C0(MI427600(8), p);
        expectedSerial_1de0[p] = MI427600(8);
        g_665358 = buf + 0xc;
        g_66535c = size - 0xc;
    } else {
        Trace_427080(MI427600(8), p, MI427600(4), buf[0], buf[1]);
        g_665358 = buf + 8;
        g_66535c = size - 8;
    }
    if (shuttingDown_12a8) {
        ((LL3_427600)sub_4378C0)(log_160c, 7,
                                 "ShuttingDown == TRUE!! EvaluatePlayerMessage NOT getting called!");
        if (shuttingDown_12a8)
            return 1;
    }
    EvaluatePlayerMessage_4284B0(size, p, MI427600(4), buf[0], buf[1], g_665358, g_66535c, from, to);
#endif
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

MATCH_FUNC(0x428460)
void TCommunications_Handler::PostNotify_428460(int a1)
{
    PostToWindow_428470(a1, 0);
}

// 0x428470 — post a 0x400 (WM_USER) message to the +0x130C window with the
// two arguments, then log the same pair through 0x4378C0.
MATCH_FUNC(0x428470)
void TCommunications_Handler::PostToWindow_428470(int a1, int a2)
{
    int hwnd = hwnd_130c;
    g_61C32C(hwnd, 0x400, a1, a2);
    sub_4378C0(g_669558, 0x64db80, a1, a2);
}

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4284B0)
int TCommunications_Handler::EvaluatePlayerMessage_4284B0(unsigned long size, int player, int a3, unsigned char type,
                                                  unsigned char sub, char* data, int len, int from, int to)
{
    int me = 0;
    if (!multiplayer_10e4)
        return 0;
    switch (type) {
    case '}':
        M_432B70(*data, player);
        break;
    case '8': {
        if (*(int*)(data + 4) < voteCount_46b8)
            break;
        if (data[0xc] && !closeDlg_206c && turn_10c8 > 7) {
            void* scr;
            if (!g_75ff38 && (me = GetMe_42D470(), !g_game_6645c4->array_1095[me]) && g_game_6645c4->world_41C
                && !g_game_6645c4->world_41C->game_state_29 && (scr = g_game_6645c4->screen_game_149c) != 0
                && !field_4764) {
                field_4764 = 1;
                g_game_6645c4->UnregisterPanels_5B1560(0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                closeDlg_206c = (char*)new T45B600Dlg(scr, 1, 0, 0);
                field_4764 = 0;
            }
        } else if (!data[0xc] && !closeDlg_206c && turn_10c8 > 7)
            array_4738[player] = *(int*)(data + 8);
        if (closeDlg_206c)
            ((T45B600Dlg*)closeDlg_206c)->SetVote_45C2F0(player, *(int*)(data + 8));
        break;
    }
    case 'D':
        if (!field_20f4)
            turnTiming_15f8->SetPlayerSpeed_438550(player, data[9], data[8]);
        if ((programState_1e38 < 5 || turn_10c8 < 6) && *(unsigned int*)(data + 4) < turn_10c8) {
            ((Log4Fn_4284B0)sub_4378C0)(g_669558, "+++REGRESSION WARNING, Current=%d  ExecuteOnTurn=%d",
                                        turn_10c8, *(int*)(data + 4));
            return 0;
        }
        // max(data turn - offset, current): the ternary keeps the original's
        // load order ([data+4] first, the +0x1E70 byte straight into ecx).
        playerTurn_203c[player] = *(unsigned int*)(data + 4) - cmdTurnOffset_1e70 > playerTurn_203c[player]
            ? *(unsigned int*)(data + 4) - cmdTurnOffset_1e70 : playerTurn_203c[player];
        break;
    case 'Q':
        SetStopTurn_428AA0(player, *(int*)data);
        break;
    case 'M': {
        int* d = (int*)data;
        syncCheck_15fc->AddRecord_439D70(player, d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]);
        break;
    }
    case '>':
        QueueCommand_4263E0(a3, (int)data, size, player, sub, 0, -1);
        break;
    case 'S':
        turnTiming_15f8->ScheduleSpeed_4385F0(*(unsigned short*)data, *(unsigned short*)(data + 2),
                                              *(unsigned short*)(data + 4));
        break;
    case 'C': {
        if (data[me_10e0 + 1] == 'Y')
            chatLog_18->AddLine_422A80(names_12c8 + (unsigned char)data[0] * 0x80, data + 0x11, -1, 0);
        int taunt = atoi_5FD067(data + 0x11);
        for (unsigned int i = 1; i <= count_12d8; i++) {
            if ((IsComputerPlayer_42D650(i) || IsHumanPlayer_42D610(i)) && data[i + 1] == 'Y') {
                TRIBE_World* w = (TRIBE_World*)g_game_6645c4->world_41C;
                if (w && w->script_1f8 && i) {
                    if (taunt)
                        sub_55A0E0(player, i, taunt);
                    else
                        ((Log3sFn_4284B0)sub_4378C0)(player, i, data + 0x11);
                }
            }
        }
        break;
    }
    case 'N':
        break;
    case 'P':
        ((Log2Fn_4284B0)sub_4378C0)(g_669558, "P#%d Requested pause");
        SetPaused_42D280(player);
        syncCheck_15fc->Nop_43A080(0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 'U':
        ((Log2Fn_4284B0)sub_4378C0)(g_669558, "Resume msg rcvd");
        SetResumed_42D260(player);
        break;
    case '+':
        if (isHost_1c) {
            SendPause_42D2A0(0);
            ((Log2Fn_4284B0)sub_4378C0)(g_669558, "Non-host requested resume");
            SetResumed_42D260(player);
        }
        break;
    case 'W':
        if (isHost_1c) {
            SendPause_42D2A0(1);
            SetPaused_42D280(player);
        }
        break;
    case 'K': {
        ((Log4Fn_4284B0)sub_4378C0)(g_669558, "KILL Message recieved from %d to kill P#%d ", player, *(int*)data);
        if (!*(int*)(data + 4))
            break;
        int id = *(int*)(data + 4);
        unsigned int slot;
        for (slot = word_2006; (int)slot <= word_2004; ++slot)
            if (dpId_1e44[slot] == id)
                goto found;
        break;
    found:
        if (slot > 0) {
            array_3630[slot] = 1;
            if (!stopTurn_13bc[slot]) {
                DropPlayer_429770(slot, *(int*)(data + 4));
                ((Log5Fn_4284B0)sub_4378C0)(log_160c, 1,
                    "DropDeadPlayer() called from MSGTYPE_KILL_PLAYER, player %d, on turn %d", slot, turn_10c8);
            }
            if (slot == me_10e0)
                PostNotify_428460(0x17b3);
            else if (!stopTurn_13bc[slot])
                PostToWindow_428470(0x17bc, slot);
        }
        break;
    }
    default:
        ((Log4Fn_4284B0)sub_4378C0)(g_669558, "Unknown message : %d '%c'", type, type);
        break;
    }
    return 1;
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x428AA0)
void TCommunications_Handler::SetStopTurn_428AA0(int player, int turn)
{
    if (closeDlg_206c)
        ((TRIBE_Dialog_Vote*)closeDlg_206c)->SetVote_45C2F0(player, 4);
    stopTurn_13bc[player] = turn;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x428AE0)
int TCommunications_Handler::Get_428AE0(int index)
{
    return *(int*)((char*)this + 0x13bc + index * 4);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x428AF0)
void TCommunications_Handler::CheckPlayerStopTurn_428AF0(int turn)
{
    int pending = 0;
    unsigned int i;
    for (i = 1; i <= count_12d8; i++) {
        if (stopTurn_13bc[i])
            pending = 1;
        if (stopTurn_13bc[i] == turn) {
            ((Log4Fn_428AF0)sub_4378C0)(g_669558, "CheckPlayerStopTurn: Drop player %d on turn %d", i, turn);
            InitPlayer_42DEC0(i, 0, (int)"Resigned", (int)" ");
            SetPlayerState_42D5B0(i, 3);
            M_433500(i, 2);
            PostToWindow_428470(0x17bd, i);
            stopTurn_13bc[i] = 0;
            Nop_408650(i);
        }
    }
    if (turn_10c8 > 6 && !pending) {
        int other = 0;
        for (i = 1; i <= count_12d8; i++) {
            if ((IsHumanPlayer_42D610(i) || IsComputerPlayer_42D650(i)) && i != me_10e0)
                other = 1;
        }
        if (!other)
            PostNotify_428460(0x17c5);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
// 0x428C10 — clear the +0x1E30 flag.
MATCH_FUNC(0x428C10)
void TCommunications_Handler::Clear1E30_428C10()
{
    this->sharedDirty_1e30 = 0x0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
// 0x428C20 — host: send the shared data (the 0x74-byte packed settings,
// 0x428E80, then the host options block +0x04) as message 'Z' to everybody,
// at most every 4 s unless forced; stamps every other live player's send
// time and clears the per-player option flags. Returns the send result.
MATCH_FUNC(0x428C20)
long TCommunications_Handler::SendSharedData_428C20(int force, unsigned char flag)
{
    char* msg;
    char* blk;
    int msg_size;
    unsigned long now;
    Hdr428C20 h;
    char buf[0x74];
    if (!g_665340)
        return 0;
    if (!isHost_1c)
        return 0;
    now = timeGetTime();
    sharedDirty_1e30 = flag;
    if (force)
        sharedDirty_1e30 = 1;
    else if (now - sharedSentTime_1e34 < 4000)
        return 0;
    if (!sharedDirty_1e30)
        return 0;
    if (!g_665348)
        return 0x80004005;
    sharedSentTime_1e34 = now;
    PackSettings_428E80((P429280*)buf);
    int total = hostOptionsSize_2010 + 0x74;
    blk = (char*)new_5F8F60(total);
    memcpy(blk, buf, 0x74);
    memcpy(blk + 0x74, hostOptions_4, hostOptionsSize_2010);
    h.id = 0x5a;
    h.size = total;
    h.zero = 0;
    msg_size = total + 0xc;
    msg = (char*)new_5F8F60(msg_size);
    *(Hdr428C20*)msg = h;
    memcpy(msg + 0xc, blk, total);
    ((Log4Fn_428C20)sub_4378C0)(log_160c, 6, "Sending Shared Data, LastSentTime = %ld", sharedSentTime_1e34);
    ((Log7Fn_428C20)sub_4378C0)(log_160c, 6,
        "sizeof(MSGFORMAT_SENDSHAREDDATA)=%ld, sizeof(MINICOMMPLAYEROPTIONS)=%ld, PlayerOptions.DataSizeToFollow=%ld, m.Size=%ld",
        0xc, 0x74, hostOptionsSize_2010, total);
    long r = FastSend_427550(0, msg, msg_size, 0, 0, 1);
    for (int i = 1; i <= count_12d8; i++) {
        if (IsHumanPlayer_42D610(i) && i != me_10e0) {
            if (r)
                errors_1604->ReportError_424C20(r, "SendSharedData - FastSend");
            time_1484[i] = now;
        }
    }
    if (r)
        errors_1604->ReportError_424C20(r, "Set Player Data");
    free_5F90B0(msg);
    free_5F90B0(blk);
    sharedDirty_1e30 = 0;
    PostNotify_428460(0x17c4);
    for (int k = 1; k <= count_12d8; k++)
        flags_1fdc[k] = 0;
    return r;
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
// 0x428E80 — pack the +0x1E30 settings block (D429280) into the 0x74-byte
// message form (P429280).
MATCH_FUNC(0x428E80)
void TCommunications_Handler::PackSettings_428E80(P429280* p)
{
    D429280* d = (D429280*)&sharedDirty_1e30;
    int i;
    for (i = 0; i < 8; i++)
        p->a4[i] = d->a18[i];
    p->f24.v0 = d->a48[0];
    p->f24.v1 = d->a48[1];
    p->f24.v2 = d->a48[2];
    p->f24.v3 = d->a48[3];
    p->f24.v4 = d->a48[4];
    p->f24.v5 = d->a48[5];
    p->f24.v6 = d->a48[6];
    p->f24.v7 = d->a48[7];
    for (i = 0; i < 8; i++)
        p->b25[i] = d->a70[i];
    for (i = 0; i < 8; i++)
        p->b2d[i] = d->a98[i];
    p->f35[0].v0 = d->ac0[0];
    p->f35[0].v1 = d->ac0[1];
    p->f35[0].v2 = d->ac0[2];
    p->f35[0].v3 = d->ac0[3];
    p->f35[1].v0 = d->ac0[4];
    p->f35[1].v1 = d->ac0[5];
    p->f35[1].v2 = d->ac0[6];
    p->f35[1].v3 = d->ac0[7];
    for (i = 0; i < 8; i++)
        p->b37[i] = d->ae8[i];
    for (i = 0; i < 8; i++)
        p->b3f[i] = d->a110[i];
    p->f47[0].lo = d->a160[0];
    p->f47[0].hi = d->a160[1];
    p->f47[1].lo = d->a160[2];
    p->f47[1].hi = d->a160[3];
    p->f47[2].lo = d->a160[4];
    p->f47[2].hi = d->a160[5];
    p->f47[3].lo = d->a160[6];
    p->f47[3].hi = d->a160[7];
    p->f4b[0].lo = d->a188[0];
    p->f4b[0].hi = d->a188[1];
    p->f4b[1].lo = d->a188[2];
    p->f4b[1].hi = d->a188[3];
    p->f4b[2].lo = d->a188[4];
    p->f4b[2].hi = d->a188[5];
    p->f4b[3].lo = d->a188[6];
    p->f4b[3].hi = d->a188[7];
    p->f50 = d->f1bc;
    p->g54 = d->g1c0;
    p->f64 = d->f1d0;
    p->f68.lo = d->w1d4;
    p->f68.hi = d->w1d6;
    p->b69 = d->f1d8;
    p->b6a = d->f1dc;
    p->w6c = d->f1e0;
    p->f6e[0].lo = d->a1e8[0];
    p->f6e[0].hi = d->a1e8[1];
    p->f6e[1].lo = d->a1e8[2];
    p->f6e[1].hi = d->a1e8[3];
    p->f6e[2].lo = d->a1e8[4];
    p->f6e[2].hi = d->a1e8[5];
    p->f6e[3].lo = d->a1e8[6];
    p->f6e[3].hi = d->a1e8[7];
    p->b0 = d->b1;
    p->b1 = d->f8;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x429280)
void TCommunications_Handler::UnpackSettings_429280(D429280* d, P429280* s)
{
    if (isHost_1c == 0) {
        int i;
        for (i = 0; i < 8; i++)
            d->a18[i] = s->a4[i];
        d->f14 = 0;
        d->f38 = 0;
        d->f44 = 0;
        d->a48[0] = s->f24.v0;
        d->a48[1] = s->f24.v1;
        d->a48[2] = s->f24.v2;
        d->a48[3] = s->f24.v3;
        d->a48[4] = s->f24.v4;
        d->a48[5] = s->f24.v5;
        d->a48[6] = s->f24.v6;
        d->a48[7] = s->f24.v7;
        d->f68 = 0;
        for (i = 0; i < 8; i++)
            d->a70[i] = s->b25[i];
        d->f6c = 0;
        d->f90 = 0;
        for (i = 0; i < 8; i++)
            d->a98[i] = s->b2d[i];
        d->f94 = 0;
        d->fb8 = 0;
        d->fbc = 0;
        d->ac0[0] = s->f35[0].v0;
        d->ac0[1] = s->f35[0].v1;
        d->ac0[2] = s->f35[0].v2;
        d->ac0[3] = s->f35[0].v3;
        d->ac0[4] = s->f35[1].v0;
        d->ac0[5] = s->f35[1].v1;
        d->ac0[6] = s->f35[1].v2;
        d->ac0[7] = s->f35[1].v3;
        d->fe0 = 0;
        for (i = 0; i < 8; i++)
            d->ae8[i] = s->b37[i];
        d->fe4 = 0;
        d->f108 = 0;
        for (i = 0; i < 8; i++)
            d->a110[i] = s->b3f[i];
        d->f10c = 0;
        d->f130 = 0;
        for (i = 0; i < 10; i++)
            d->a134[i] = 0;
        d->f15c = 0;
        d->a160[0] = s->f47[0].lo;
        d->a160[1] = s->f47[0].hi;
        d->a160[2] = s->f47[1].lo;
        d->a160[3] = s->f47[1].hi;
        d->a160[4] = s->f47[2].lo;
        d->a160[5] = s->f47[2].hi;
        d->a160[6] = s->f47[3].lo;
        d->a160[7] = s->f47[3].hi;
        d->f180 = 0;
        d->f184 = 0;
        d->a188[0] = s->f4b[0].lo;
        d->a188[1] = s->f4b[0].hi;
        d->a188[2] = s->f4b[1].lo;
        d->a188[3] = s->f4b[1].hi;
        d->a188[4] = s->f4b[2].lo;
        d->a188[5] = s->f4b[2].hi;
        d->a188[6] = s->f4b[3].lo;
        d->a188[7] = s->f4b[3].hi;
        d->f1a8 = 0;
        d->f1bc = s->f50;
        d->g1c0 = s->g54;
        d->f1d0 = s->f64;
        d->w1d4 = s->f68.lo;
        d->w1d6 = s->f68.hi;
        d->f1d8 = s->b69;
        d->f1dc = s->b6a;
        d->f1e0 = s->w6c;
        d->f1e4 = 0xe;
        d->a1e8[0] = s->f6e[0].lo;
        d->a1e8[1] = s->f6e[0].hi;
        d->a1e8[2] = s->f6e[1].lo;
        d->a1e8[3] = s->f6e[1].hi;
        d->a1e8[4] = s->f6e[2].lo;
        d->a1e8[5] = s->f6e[2].hi;
        d->a1e8[6] = s->f6e[3].lo;
        d->a1e8[7] = s->f6e[3].hi;
        d->f208 = 0xe;
        d->b0 = 0;
        d->b1 = s->b0;
        d->f4 = 0;
        d->f8 = s->b1;
        d->fc = 4;
        d->b40 = 2;
        d->b10 = 0;
        d->f3c = 0;
        for (i = 0; i < 10; i++)
            d->b1ac[i] = 0;
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x429650)
void TCommunications_Handler::SetSelfId_429650()
{
    for (unsigned int i = 1; i <= count_12d8; i++) {
        ((Log4Fn_429650)sub_4378C0)(g_669558, "Check dcoID %d to Me %d ?", dpId_1e44[i], g_665348);
        if (dpId_1e44[i] == g_665348) {
            ((Log2Fn_427550)sub_4378C0)(g_669558, "Match! - ID set.");
            me_10e0 = i;
            PostToWindow_428470(0x17c1, i);
            ((T429650Lobby*)lobby_15f0)->SatisfyLaunchCriteria_434460(1);
            return;
        }
    }
    ((Log3Fn_429650)sub_4378C0)(g_669558, "SET SELF failed.  We are DCOID=%d", g_665348);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
// 0x429700 — we dropped: post 0x17BB, flag every slot (+0x3630), 0x5B5360.
MATCH_FUNC(0x429700)
void TCommunications_Handler::SelfDropped_429700()
{
    ((Log2Fn_427550)sub_4378C0)(g_669558, "I Dropped.");
    PostToWindow_428470(0x17bb, me_10e0);
    for (unsigned int i = 1; i <= count_12d8; i++)
        array_3630[i] = 1;
    g_game_6645c4->GameOver_5B5360();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x429770)
void TCommunications_Handler::DropPlayer_429770(int slot, int id)
{
    array_3630[slot] = 1;
    flags_1fdc[slot] = 0;
    if (slot == 0) {
        ((Log2Fn_427550)sub_4378C0)(g_669558, "Player number invalid.  Returning.");
        UpdateAllPlayers_42F0E0();
        return;
    }
    if (slot == me_10e0) {
        SelfDropped_429700();
        return;
    }
    if (!IsHumanPlayer_42D610(slot)) {
        PostToWindow_428470(0x17be, slot);
        ((Log2Fn_427550)sub_4378C0)(g_669558, "Player was defeated, was computer, or is invalid.");
        InitPlayer_42DEC0(slot, 0, (int)"Defeated", (int)"No Other Information");
        UpdateAllPlayers_42F0E0();
        UpdatePlayerRange_4256C0();
        return;
    }
    if (programState_1e38 >= 5 && turn_10c8 >= 6) {
        char fmt[0x32];
        ((Log2Fn_427550)sub_4378C0)(g_669558, "Player quit the game.");
        g_game_6645c4->GetString_41C920(0x4bd, fmt, 0x32);
        ((Sprintf3_429770)sub_5FCE14)(text_fc5, fmt, slot, names_12c8 + slot * 0x80);
        ((Log2Fn_427550)sub_4378C0)(g_669558, text_fc5);
        InitPlayer_42DEC0(slot, 0, (int)"Dropped", (int)" ");
        SetPlayerState_42D5B0(slot, 0);
        UpdateAllPlayers_42F0E0();
        UpdatePlayerRange_4256C0();
        if (!stopTurn_13bc[slot])
            PostToWindow_428470(0x17bc, slot);
    } else {
        ((Log2Fn_427550)sub_4378C0)(g_669558, "Player dropped before game start");
        InitPlayer_42DEC0(slot, 0, (int)"Dropped", (int)"No Other Information");
        SetPlayerState_42D5B0(slot, 0);
        UpdateAllPlayers_42F0E0();
        UpdatePlayerRange_4256C0();
        PostToWindow_428470(0x17bc, slot);
    }
    Nop_408650(slot);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x429930)
void TCommunications_Handler::SendChat_429930(char* text)
{
    Msg429930 m;
    if (isHost_1c) {
        int log = APP_LOG_429930;
        if (log)
            ((Log4Fn_429930)sub_4378C0)(log, "%s: %s", (char*)PlayerName_42DB70(me_10e0), text);
        return;
    }
    m.len = strlen(text) > 0xff ? 0xff : strlen(text);
    m.type = '{';
    strncpy_5FCB40(m.text, text, m.len + 1);
    m.text[0xff] = 0;
    FastSend_427550(dpId_1e44[GetHostPlayer_42FBC0()], (char*)&m, m.len + 0x16, 0, 0, 1);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x429A10 — print a received chat message (text at +0x11) via the app log.
MATCH_FUNC(0x429A10)
void TCommunications_Handler::LogChat_429A10(int player, char* msg)
{
    int log = APP_LOG_429930;
    if (log && isHost_1c)
        ((Log4Fn_429930)sub_4378C0)(log, "%s: %s", (char*)PlayerName_42DB70(player), msg + 0x11);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
WIP_FUNC(0x429A50) // 2724 B, size/layout/frame match; 120 B of scratch-register rotation, all in case 3 (CREATEPLAYERORGROUP): ours stores a3 = msg->id (eax) before loading +0x1E38, the orig loads +0x1E38 into eax, id into ecx and stores after the cmp, so eax/ecx/edx rotate one step through case 3. Tried a local/block-scoped id (lands in a new slot), the store after the reject test, comma/inline forms, a +0x1E38 local
void TCommunications_Handler::HandleSystemMessage_429A50(unsigned long size, char* buf, int a3, int to)
{
    T429A50Msg* msg = (T429A50Msg*)buf;
    void* scr;
    unsigned int slot;
    int tag;
    char num[2];
    T429A50Drop m;
    char name[260];

    if (!multiplayer_10e4) {
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "!MP in DPANALYSIS");
        return;
    }
    ((Log3Fn_429A50)sub_4378C0)(g_669558, "DP Sys Msg %d", msg->type);
    switch (msg->type) {
    case 3:
        a3 = msg->id;
        if (programState_1e38 == 5 || turn_10c8 > 6) {
            text_fc5[0] = 'I';
            FastSend_427550(msg->id, text_fc5, 1, 0, 0, 1);
            break;
        }
        if (!isHost_1c)
            break;
        tag = 0xe;
        if (field_1e31) {
            num[0] = msg->longName[0];
            num[1] = 0;
            if (atoi_5FD067(num) == 1) {
                if (IsLobbyLaunched_42DBB0()) {
                    char host[2];
                    host[0] = field_1179;
                    host[1] = 0;
                    slot = atoi_5FD067(host);
                } else
                    slot = mySlot_2c40;
            } else
                slot = atoi_5FD067(num);
            ((Log5SFn_429A50)sub_4378C0)(log_160c, 8, "CREATEPLAYERORGROUP: player name %s, NewPlayer %d",
                                          msg->longName, slot);
            if (!IsLobbyLaunched_42DBB0()) {
                if (!recs_2c74[atoi_5FD067(num)].field_0 || recs_2c74[atoi_5FD067(num)].field_4 != 1) {
                    if (recs_2c74[atoi_5FD067(num)].field_4 != 1)
                        ((Log5Fn_429A50)sub_4378C0)(Log429A50(this), 8,
                            "Rejecting player - mHeaderInfo.playerSave[%d].type = %d", atoi_5FD067(num),
                            recs_2c74[atoi_5FD067(num)].field_4);
                    if (!recs_2c74[atoi_5FD067(num)].field_0)
                        ((Log3LFn_429A50)sub_4378C0)(log_160c, 8,
                            "Rejecting player because he is not valid in the header");
                reject:
                    PostNotify_428460(0x17d3);
                    text_fc5[0] = 'I';
                    FastSend_427550(msg->id, text_fc5, 1, 0, 0, 1);
                    UpdateAllPlayers_42F0E0();
                    break;
                }
            }
            if (playerState_1fb4[slot] == 1) {
                ((Log3LFn_429A50)sub_4378C0)(log_160c, 8, "Rejecting player because his slot is closed");
                goto reject;
            }
            savedPos_2014[me_10e0] = mySlot_2c40;
            ((Log5Fn_429A50)sub_4378C0)(log_160c, 8, "1: PlayerOptions.SavedPos[%d] = %d", me_10e0,
                                         savedPos_2014[me_10e0]);
            tag = atoi_5FD067(num);
            if (msg->longName[1] == 'N')
                array_267C[slot] = 0;
            else if (msg->longName[1] == 'Y')
                array_267C[slot] = 1;
        } else {
            for (slot = 1; slot <= count_12d8; slot++)
                if (playerState_1fb4[slot] == 0)
                    goto found;
            goto reject;
        }
    found:
        if (slot == 0 || programState_1e38 != 3)
            goto reject;
        InitPlayer_42DEC0(slot, msg->id, (int)msg->shortName, (int)msg->longName);
        dpId_1e44[slot] = a3;
        playerState_1fb4[slot] = 2;
        sharedDirty_1e30 = 1;
        flags_1fdc[slot] = 0;
        savedPos_2014[me_10e0] = mySlot_2c40;
        ((Log5Fn_429A50)sub_4378C0)(log_160c, 8, "2: PlayerOptions.SavedPos[%d] = %d", me_10e0,
                                     savedPos_2014[me_10e0]);
        savedPos_2014[slot] = tag;
        ((Log5Fn_429A50)sub_4378C0)(log_160c, 8, "3: PlayerOptions.SavedPos[%d] = %d", slot, tag);
        UpdatePlayerRange_4256C0();
        UpdatePlayer_42F130(slot, 1);
        sharedDirty_1e30 = 1;
        expectedSerial_1de0[slot] = 0;
        ClearPlayerGtd_42AF90(slot);
        SendSharedData_428C20(0, 1);
        if (!IsLobbyLaunched_42DBB0() && array_267C[slot] && field_1e31) {
            strcpy(name, text_26cc);
            SendFileAnnounce_4312B0(slot, name, 2);
        }
        time_34fc[slot] = timeGetTime();
        break;
    case 0x21:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "delete player of group.");
        break;
    case 5:
        a3 = msg->id;
        slot = FindPlayer_430F40(a3);
        if (PlayerState_42D580(slot) == 2 && !stopTurn_13bc[slot] && !closeDlg_206c && turn_10c8 > 7 && !g_75ff38
            && !Lost_429A50(this) && g_game_6645c4->world_41C
            && !g_game_6645c4->world_41C->game_state_29 && (scr = g_game_6645c4->screen_game_149c) != 0 && !field_4764) {
            field_4764 = 1;
            field_4734 = turn_10c8;
            g_game_6645c4->UnregisterPanels_5B1560(0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            closeDlg_206c = (char*)new T45B600Dlg(scr, 1, 0, 0);
            field_4764 = 0;
        }
        if (closeDlg_206c)
            ((T45B600Dlg*)closeDlg_206c)->SetVote_45C2F0(slot, 4);
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "DPMSG_DESTRPYPLAYERORGROUP  (to debug dropping players)");
        ((Log3Fn_429A50)sub_4378C0)(g_669558, "FROM Player ID =\t\t%d ", msg->id);
        ((Log3Fn_429A50)sub_4378C0)(g_669558, "Equates to our player # %d ", slot);
        ((Log3Fn_429A50)sub_4378C0)(g_669558, "Program state is        %d ", programState_1e38);
        if (IsHumanPlayer_42D610(slot) && !stopTurn_13bc[slot]) {
            array_3630[slot] = 1;
            if (slot == me_10e0) {
                PostNotify_428460(0x17bb);
                for (unsigned int i = 1; i <= count_12d8; i++)
                    array_3630[i] = 1;
                if (programState_1e38 != 3 || turn_10c8 > 7)
                    g_game_6645c4->world_41C->SendZoneScore_5CD6B0();
            } else
                PostToWindow_428470(0x17bc, slot);
        }
        if (!isHost_1c)
            break;
        m.slot = slot;
        m.id = msg->id;
        m.turn = turn_10c8;
        ((Log4Fn_429A50)sub_4378C0)(g_669558, "HOST Send to all - drop player %d ID=%d ", slot, msg->id);
        TxMessage_42BAF0(0, 0x4b, (int)&m, 0x10, 0);
        if (slot > 0 && !stopTurn_13bc[m.slot]) {
            DropPlayer_429770(slot, a3);
            ((Log5Fn_429A50)sub_4378C0)(log_160c, 1,
                "DropDeadPlayer() called from DPSYS_DESTROYPLAYERORGROUP, player %d, on turn %d", m.slot,
                turn_10c8);
        }
        break;
    case 0x101:
        if (programState_1e38 != 3 && turn_10c8 >= 6) {
            ((Log2Fn_429A50)sub_4378C0)(g_669558, "Assumed host");
            if (PlayerState_42D580(hostPlayer_2008) == 2 && !stopTurn_13bc[hostPlayer_2008] && !closeDlg_206c && turn_10c8 > 7
                && !g_75ff38 && !g_game_6645c4->array_1095[GetMe_42D470()] && g_game_6645c4->world_41C
                && !g_game_6645c4->world_41C->game_state_29 && (scr = g_game_6645c4->screen_game_149c) != 0
                && !field_4764) {
                field_4764 = 1;
                field_4734 = turn_10c8;
                g_game_6645c4->UnregisterPanels_5B1560(0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                closeDlg_206c = (char*)new T45B600Dlg(scr, 1, 0, 0);
                field_4764 = 0;
            }
            if (closeDlg_206c)
                ((T45B600Dlg*)closeDlg_206c)->SetVote_45C2F0(hostPlayer_2008, 4);
            isHost_1c = 1;
            hostPlayer_2008 = me_10e0;
            PingIdlePlayers_427410(1);
            UpdateAllPlayers_42F0E0();
            M_42FBD0(g_665340, 0);
            UpdatePlayerRange_4256C0();
            PostToWindow_428470(0x17ba, me_10e0);
            KillAnyMissingPlayers_4262E0();
            SendSharedData_428C20(0, 0);
        } else {
            ((Log2Fn_429A50)sub_4378C0)(g_669558, "Host (other) Exit before game start");
            PostNotify_428460(0x17b2);
            M_42FBD0(g_665340, 1);
        }
        break;
    case 0x31:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "COMM:Host session lost.");
        sharedDirty_1e30 = 1;
        UpdateAllPlayers_42F0E0();
        PostNotify_428460(0x17b2);
        break;
    case 7:
    case 0x105:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "Add/delete player of group.");
        break;
    case 0x109:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "DP Chat Msg");
        break;
    case 0x103:
        UpdateAllPlayers_42F0E0();
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "Set player or group name");
        PostNotify_428460(0x17ae);
        break;
    case 0x107:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "Secure message dp");
        break;
    case 0x104:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "Set Sessino Description");
        break;
    case 0x108:
        ((Log2Fn_429A50)sub_4378C0)(g_669558, "START SESSION MESSAGE RCVD. ");
        ((Log2Fn_429A50)sub_4378C0)(g_669558, " *** NOTICE ***");
        break;
    case 0x102:
        break;
    default:
        ((Log3Fn_429A50)sub_4378C0)(g_669558, "COMM:Unknown system message. %d", msg->type);
        break;
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42A630 — 'Y'/'N' per slot from the +0x18 table (0x422D70), to 0x42A6E0.
#pragma intrinsic(memset)
MATCH_FUNC(0x42A630)
void TCommunications_Handler::ChatToSelected_42A630(int a1)
{
    char flags[10];
    memset(flags, 'N', 10);
    for (unsigned int i = 1; i <= count_12d8; i++) {
        if (chatLog_18->GetChatTo_422D70(i))
            flags[i] = 'Y';
    }
    TXChat_42A6E0(me_10e0, flags, (char*)a1);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
// 0x42A6A0 — send `text` to every player (all flags 'Y') via 0x42A6E0.
MATCH_FUNC(0x42A6A0)
void TCommunications_Handler::ChatToAll_42A6A0(char* text)
{
    char flags[10];
    memset(flags, 'Y', 10);
    TXChat_42A6E0(me_10e0, flags, text);
}
#pragma function(memset)
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42A6E0)
long TCommunications_Handler::TXChat_42A6E0(unsigned int from, char* flags, char* text)
{
    Msg42A6E0 msg;
    if (from > count_12d8)
        return 0x80004005;
    int taunt = atoi_5FD067(text);
    for (unsigned int i = 1; i <= count_12d8; i++) {
        if ((IsHumanPlayer_42D610(i) || IsComputerPlayer_42D650(i)) && flags[i] == 'Y') {
            msg.flags[i] = 'Y';
            TRIBE_World* w = (TRIBE_World*)g_game_6645c4->world_41C;
            if (w && w->script_1f8 && i) {
                int f = from;
                if (!f)
                    f = 1;
                if (taunt)
                    sub_55A0E0(f, i, taunt);
                else
                    ((Log3Fn_42A6E0)sub_4378C0)(f, i, text);
            }
        } else
            msg.flags[i] = 'N';
    }
    if (!multiplayer_10e4) {
        if (g_game_6645c4->CurrentPlayer_41F840()
            && msg.flags[((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->player_id] == 'Y') {
            chatLog_18->AddLine_422A80(names_12c8 + from * 0x80, text, from, 0);
            ((Log3sFn_42A6E0)sub_4378C0)(g_669558, "Local chat single player add: %s", text);
            return 0;
        }
        if (!multiplayer_10e4)
            return 0;
    }
    if (msg.flags[me_10e0] == 'Y') {
        chatLog_18->AddLine_422A80(names_12c8 + from * 0x80, text, from, 0);
        ((Log3sFn_42A6E0)sub_4378C0)(g_669558, "Local chat add: %s", text);
    }
    msg.len = strlen(text) > 0xff ? 0xff : strlen(text);
    msg.from = (unsigned char)from;
    strncpy_5FCB40(msg.text, text, msg.len + 1);
    msg.team = programState_1e38 == 3;
    msg.text[0xff] = 0;
    long hr = TxMessage_42BAF0(0, 0x43, (int)&msg, msg.len + 0x16, 0);
    errors_1604->ReportError_424C20(hr, "TXChat()");
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42A930)
void TCommunications_Handler::M_42A930(short a, short b, int turn)
{
    if (isHost_1c && multiplayer_10e4) {
        Msg42A930 m;
        m.a = a;
        m.b = b;
        if (!turn)
            turn = cmdTurnOffset_1e70 + turn_10c8;
        m.turn = turn;
        TxMessage_42BAF0(0, 0x53, (int)&m, 6, 0);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42A990 — broadcast message '5''8' three times.
MATCH_FUNC(0x42A990)
void TCommunications_Handler::SendHostExit_42A990()
{
    if (isHost_1c) {
        char m[0x10];
        m[0] = 0x35;
        m[1] = 0x38;
        FastSend_427550(0, m, 0x10, 0, 0, 1);
        FastSend_427550(0, m, 0x10, 0, 0, 1);
        FastSend_427550(0, m, 0x10, 0, 0, 1);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42A9F0 — networked: mark this player 2 (0x433500), send message 0x51
// with the command turn, then message 0x44 for the next three turns.
MATCH_FUNC(0x42A9F0)
void TCommunications_Handler::M_42A9F0()
{
    unsigned int t;
    Msg42A9F0 m;
    if (!multiplayer_10e4)
        return;
    M_433500(GetMe_42D470(), 2);
    t = cmdTurnOffset_1e70 + turn_10c8;
    TxMessage_42BAF0(0, 0x51, (int)&t, 4, 0);
    m.a = (char)turnTiming_15f8->M_438880();
    m.b = (char)((S438C00*)turnTiming_15f8)->M_438C00();
    m.turn = cmdTurnOffset_1e70 + turn_10c8 + 1;
    m.id = 0x44;
    TxMessage_42BAF0(0, 0x44, (int)&m, 0xc, 0);
    m.turn = cmdTurnOffset_1e70 + turn_10c8 + 2;
    TxMessage_42BAF0(0, 0x44, (int)&m, 0xc, 0);
    m.turn = cmdTurnOffset_1e70 + turn_10c8 + 3;
    TxMessage_42BAF0(0, 0x44, (int)&m, 0xc, 0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42AAF0 — 1 when every live player (0x42D610) has reached the current
// turn (+0x203C), 0 when not networked, +0x12A8 is set or state 4.
MATCH_FUNC(0x42AAF0)
int TCommunications_Handler::AllReachedTurn_42AAF0()
{
    if (!multiplayer_10e4)
        return 0;
    if (shuttingDown_12a8)
        return 0;
    if (programState_1e38 == 4)
        return 0;
    for (unsigned int i = word_2006; i <= word_2004; i++) {
        if (IsHumanPlayer_42D610(i) && playerTurn_203c[i] < turn_10c8)
            return 0;
    }
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42AB80)
long TCommunications_Handler::SendChecksum_42AB80(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    Msg42AB80 m;
    m.a1 = a1;
    m.turn = turn_10c8;
    m.a3 = a3;
    m.a4 = a4;
    m.a5 = a5;
    m.a6 = a6;
    m.a7 = a7;
    m.a2 = a2;
    m.time = timeGetTime();
    long hr = TxMessage_42BAF0(0, 0x4d, (int)&m, 0x24, 0);
    errors_1604->ReportError_424C20(hr, "SendChecksum");
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42AC10 — deliver stored guaranteed blocks in order: for every stored
// +0x1DDC row and every other live player whose id is the row's key, a row
// older than the player's next expected serial (+0x1DE0 + 1) is dropped, the
// row at exactly that serial is dispatched (0x427600) and dropped.
MATCH_FUNC(0x42AC10)
int TCommunications_Handler::DeliverStoredGtd_42AC10()
{
    if (!multiplayer_10e4)
        return 0;
    for (unsigned int r = 0; r <= 501; r++) {
        if (!rows_1DDC[r].field_8)
            continue;
        for (unsigned int i = 1; i <= count_12d8; i++) {
            if (!IsHumanPlayer_42D610(i))
                continue;
            if (i == (unsigned int)me_10e0)
                continue;
            unsigned int next = expectedSerial_1de0[i] + 1;
            if ((unsigned int)rows_1DDC[r].field_4 < next && rows_1DDC[r].field_c == dpId_1e44[i]) {
                ClearRow_42AC10(&rows_1DDC[r]);
                ((Log4Fn_42AC10)sub_4378C0)(log_160c, 2, "Clearing out old message to player %d",
                                            FindPlayer_430F40(rows_1DDC[r].field_10));
            }
            if ((unsigned int)rows_1DDC[r].field_4 == next && rows_1DDC[r].field_c == dpId_1e44[i]) {
                HandleMessage_427600(rows_1DDC[r].field_8, (char*)rows_1DDC[r].field_0, rows_1DDC[r].field_c,
                         rows_1DDC[r].field_10, 1);
                ClearRow_42AC10(&rows_1DDC[r]);
                ((Log4Fn_42AC10)sub_4378C0)(log_160c, 2, "Clearing out old message to player %d",
                                            FindPlayer_430F40(rows_1DDC[r].field_10));
            }
        }
    }
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42AE00 — reset the five +0x13E4 record fields for every count slot, after
// the two-argument 0x4378C0 screen helper.
// Real int-array fields indexed by an unsigned counter; the manual pointer walk
// scheduled the `xor edi,edi` zero-extend too early.
MATCH_FUNC(0x42AE00)
void TCommunications_Handler::ClearSerials_42AE00()
{
    sub_4378C0(g_669558, 0x64f114);
    for (unsigned int i = 0; i <= count_12d8; i++)
    {
        expectedSerial_1de0[i] = 0;
        a_13e4[i] = 0;
        a_140c[i] = 0;
        a_1434[i] = 0;
        a_14b0[i] = 0;
    }
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

// 0x42AE50 — release the 0x1F5 records in the +0x1DDC 0x18-stride array and
// the 0x1F5 rows in the +0x1DD8 0x38-stride array: free each head pointer and
// zero the head fields; the wide rows also clear their +0x10 0x28-byte tail.
// One shared unsigned counter for both loops: separate per-loop counters make
// VC6 compute the second row pointer as `mov esi,ebx; add esi,edx`.
MATCH_FUNC(0x42AE50)
void TCommunications_Handler::M_42AE50()
{
    unsigned int i;
    for (i = 0; i < 0x1F5; i++)
    {
        R42AE50Row18* e = rows_1DDC + i;
        if (e->field_0 != 0)
            free_5F90B0(e->field_0);
        e->field_0 = 0;
        e->field_4 = 0;
        e->field_8 = 0;
        e->field_c = 0;
        e->field_10 = 0;
    }
    for (i = 0; i < 0x1F5; i++)
    {
        S42AF60Row* e = rows_1DD8 + i;
        e->field_0 = 0;
        if (e->field_8 != 0)
            free_5F90B0(e->field_8);
        e->field_8 = 0;
        e->field_4 = 0;
        e->field_c = 0;
        for (int k = 0; k < 10; k++)
            e->slot_10[k] = 0;
    }
}

// 0x42AEE0 — drop every stored +0x1DDC block whose key matches the player's
// +0x1E44 entry: free the head pointer and clear the row.
MATCH_FUNC(0x42AEE0)
void TCommunications_Handler::FreeGtdFrom_42AEE0(int player)
{
    for (unsigned int i = 0; i <= 501; i++)
    {
        if (rows_1DDC[i].field_c == dpId_1e44[player])
        {
            R42AE50Row18* e = rows_1DDC + i;
            if (e->field_0 != 0)
                free_5F90B0(e->field_0);
            e->field_0 = 0;
            e->field_4 = 0;
            e->field_8 = 0;
            e->field_c = 0;
            e->field_10 = 0;
        }
    }
}

// 0x42AF40 — count occupied 56-byte records under the +0x1DD8 base pointer.
MATCH_FUNC(0x42AF40)
int TCommunications_Handler::Count_42AF40()
{
    int result = 0;
    int* v2 = &rows_1DD8->field_4;
    int v3 = 502;
    do {
        if (*v2)
            ++result;
        v2 += 14;
        --v3;
    } while (v3);
    return result;
}

MATCH_FUNC(0x42AF60)
void TCommunications_Handler::ClearGtdAcks_42AF60(int arg)
{
    for (int k = 0; k < 0x1f6; k++)
        rows_1DD8[k].slot_10[arg] = 0;
}

// 0x42AF90 — forget player `player`: clear its row slots (0x42AF60) and its
// stored blocks (0x42AEE0).
MATCH_FUNC(0x42AF90)
void TCommunications_Handler::ClearPlayerGtd_42AF90(int player)
{
    ClearGtdAcks_42AF60(player);
    FreeGtdFrom_42AEE0(player);
}

#ifndef MATCHED_NATIVE
// 0x42AFB0 — store a copy of a guaranteed-delivery block in the first free
// +0x1DDC row (unless (id, key) is already stored); 1 always.
// SIB order: a named `rows` local for the free-slot scan (hash id*32, below
// the row-offset temp's) puts the offset first in [ebx+edx+8]; the row
// pointer is then re-read from the field for the copy (wave 10).
MATCH_FUNC(0x42AFB0)
int TCommunications_Handler::StoreGtd_42AFB0(int id, void* data, unsigned int size, int key, int a5)
{
    unsigned int i;
    for (i = 0; i <= 0x1f5; i++) {
        if (rows_1DDC[i].field_4 == id && rows_1DDC[i].field_c == key)
            return 1;
    }
    R42AE50Row18* rows = rows_1DDC;
    for (i = 0; i < 0x1f5; i++) {
        if (rows[i].field_8 == 0 && size) {
            rows[i].field_8 = size;
            R42AE50Row18* e = &rows_1DDC[i];
            e->field_0 = (void*)(int)new_5F8F60(e->field_8);
            if (e->field_0) {
                memcpy(e->field_0, data, e->field_8);
                e->field_8 = size;
            }
            rows_1DDC[i].field_4 = id;
            rows_1DDC[i].field_c = key;
            rows_1DDC[i].field_10 = a5;
            return 1;
        }
    }
    ((Log2Fn_42AFB0)sub_4378C0)(g_669558, "+++ DID NOT STORE:  ");
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// 0x42B0B0 — queue a guaranteed-delivery message in the first free +0x1DD8
// row: copy of the data, the per-player flags (count+1 ints), the time.
MATCH_FUNC(0x42B0B0)
int TCommunications_Handler::QueueGtd_42B0B0(int id, void* data, unsigned int size, int* flags)
{
    if (multiplayer_10e4) {
        if (!gtdEnabled_1dcc)
            ((Log2Fn_42AFB0)sub_4378C0)(g_669558, "+++!RGEGTD Store");
        else {
            for (unsigned int i = 0; i < 0x1f5; i++) {
                if (rows_1DD8[i].field_4 == 0) {
                    rows_1DD8[i].field_c = size;
                    if (size) {
                        S42AF60Row* e = &rows_1DD8[i];
                        e->field_8 = (void*)(int)new_5F8F60(e->field_c);
                        if (e->field_8) {
                            memcpy(e->field_8, data, e->field_c);
                            e->field_c = size;
                        }
                    }
                    rows_1DD8[i].field_4 = id;
                    memcpy(rows_1DD8[i].slot_10, flags, count_12d8 * 4 + 4);
                    rows_1DD8[i].field_0 = timeGetTime();
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42B1C0)
int TCommunications_Handler::SendGtdAck_42B1C0(int v, int player)
{
    if (!gtdEnabled_1dcc) {
        ((Log2Fn_42AFB0)sub_4378C0)(g_669558, "!RGEGTD Ack");
        return 0;
    }
    char* m = (char*)new_5F8F60(8);
    m[0] = 0x41;
    *(int*)(m + 4) = v;
    if (g_665348) {
        long hr = Send_427510(g_665348, dpId_1e44[player], 0, m, 8);
        bytesTx_12c0 += 8;
        fastTxBytes_4718 += 8;
        free_5F90B0(m);
        if (!hr)
            return 1;
        errors_1604->ReportError_424C20(hr, "GTD ACK");
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42B280)
int TCommunications_Handler::RxGtdAck_42B280(int id, int player)
{
    if (!gtdEnabled_1dcc)
    {
        ((Log2Fn_42B280)sub_4378C0)(g_669558, "!RGEGTD RxAck");
        return 0;
    }
    this->field_1dd4 = 0;
    for (unsigned int i = 0; i <= 501; i++)
    {
        if ((i + rows_1DD8)->field_4 == id && (i + rows_1DD8)->field_4 != 0)
            (i + rows_1DD8)->slot_10[player] = 0;
    }
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42B300 — drop every pending +0x1DD8 row that no live player still owes
// an acknowledgement for, then add the rows still pending to +0x1DD4.
// `owed = 0` before the row test keeps the counter in memory (frame 8).
MATCH_FUNC(0x42B300)
int TCommunications_Handler::M_42B300()
{
    int owed;
    for (unsigned int i = 0; i <= 501; i++) {
        owed = 0;
        if (rows_1DD8[i].field_4) {
            for (unsigned int j = 1; j <= count_12d8; j++) {
                if (IsHumanPlayer_42D610(j) && (unsigned int)rows_1DD8[i].slot_10[j] > 0)
                    ++owed;
            }
            if (!owed) {
                S42AF60Row* e = rows_1DD8 + i;
                e->field_0 = 0;
                if (e->field_8 != 0)
                    free_5F90B0(e->field_8);
                e->field_8 = 0;
                e->field_4 = 0;
                e->field_c = 0;
                for (int k = 0; k < 10; k++)
                    e->slot_10[k] = 0;
            }
        }
    }
    int* v2 = &rows_1DD8->field_4;
    int v3 = 502;
    do {
        if (*v2)
            ++field_1dd4;
        v2 += 14;
        --v3;
    } while (v3);
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
#define Rate42B3F0 (*(unsigned int*)((char*)this + 0x46ec))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42B3F0)
int TCommunications_Handler::ResendOldest_42B3F0()
{
    if (!gtdEnabled_1dcc) {
        ((Log2Fn_42B3F0)sub_4378C0)(g_669558, "!RGEGTD SendStore");
        return 0;
    }
    static unsigned long last = timeGetTime();
    unsigned long now = timeGetTime();
    unsigned long dt = now - last;
    if (!dt)
        return 0;
    if ((float)Rate42B3F0 / dt > 0.4f)
        return 0;
    Rate42B3F0 = 0;
    last = now;
    unsigned int maxAge = 0;
    unsigned int oldest = 0;
    int pending = 0;
    M_42B300();
    unsigned int maxOwed = 0;
    unsigned int i;
    for (i = 0; i <= 501; i++) {
        if (rows_1DD8[i].field_4) {
            pending++;
            if (now - rows_1DD8[i].field_0 > maxAge) {
                maxAge = now - rows_1DD8[i].field_0;
                oldest = i;
            }
            for (unsigned int j = 1; j <= count_12d8; j++) {
                if (240 - rows_1DD8[i].slot_10[j] > maxOwed)
                    maxOwed = 240 - rows_1DD8[i].slot_10[j];
            }
        }
    }
    if (!pending)
        return 0;
    if (turn_10c8 <= 6) {
        if (maxAge < 2000)
            return 0;
    } else if (shuttingDown_12a8) {
        if (maxAge < 250)
            return 0;
    } else {
        unsigned int lim = g_665350 + turnTiming_15f8->maxLatency_20c * 2;
        if (g_66534c + 500 > lim)
            lim = g_66534c + 500;
        if (maxAge < lim)
            return 0;
    }
    rows_1DD8[oldest].field_0 = timeGetTime();
    for (unsigned int p = 1; p <= count_12d8; p++) {
        if ((unsigned int)rows_1DD8[oldest].slot_10[p] > 0 && IsHumanPlayer_42D610(p) && dpId_1e44[p] && p != me_10e0) {
            if (rows_1DD8[oldest].slot_10[p])
                rows_1DD8[oldest].slot_10[p]--;
            if (!g_665348)
                return 0;
            ((Log4Fn_42B3F0)sub_4378C0)(log_160c, 2, "Resending message to player %d", p);
            long hr = Send_427510(g_665348, dpId_1e44[p], 0, rows_1DD8[oldest].field_8,
                                  rows_1DD8[oldest].field_c);
            fastTxBytes_4718 += rows_1DD8[oldest].field_c;
            if (!hr) {
                field_132c++;
                bytesTx_12c0 += rows_1DD8[oldest].field_c;
                Rate42B3F0 += rows_1DD8[oldest].field_c;
            } else {
                errors_1604->ReportError_424C20(hr, "RESEND Transmit");
            }
            if (!rows_1DD8[oldest].slot_10[p] && IsHumanPlayer_42D610(p) && dpId_1e44[p] && p != me_10e0) {
                if (isHost_1c) {
                    ((Log3Fn_42B3F0)sub_4378C0)(g_669558, "HOST Rcvd MAX TX for player #%d", p);
                    ((Log4Fn_42B3F0)sub_4378C0)(log_160c, 1, "HOST Rcvd MAX TX for player #%d", p);
                } else {
                    Msg42B3F0 m;
                    m.player = dpId_1e44[p];
                    ((Log3Fn_42B3F0)sub_4378C0)(g_669558, "TX Missing Player report for player=%d ", m.player);
                    m.id = '?';
                    ((Log4Fn_42B3F0)sub_4378C0)(log_160c, 1, "TX Missing Player Report for player #%d", m.player);
                    FastSend_427550(0, (char*)&m, 8, 0, 0, 1);
                }
            }
        }
    }
    return field_132c;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef Rate42B3F0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42B7B0 — player asked for a resend of serial ser (GTD only, at most once
// per 500 ms per serial): resend every queued +0x1DD8 row of that serial;
// when none was found while in state 3 send 'Y' {last serial} and forget
// the player's row slots. Then 0x42B300; 1 when handled.
MATCH_FUNC(0x42B7B0)
int TCommunications_Handler::ResendSerial_42B7B0(unsigned int ser, int player)
{
    if (!gtdEnabled_1dcc)
        return 0;
    if (!dpId_1e44[player]) {
        ((Log2Fn_42B7B0)sub_4378C0)(g_669558, "Invalid player req.");
        return 0;
    }
    if (!g_665348)
        return 0;
    unsigned long now = timeGetTime();
    if (ser == (unsigned int)a_1434[player] && now - a_14b0[player] < 500) {
        ((Log4Fn_42B7B0)sub_4378C0)(g_669558, "Res reply too soon #%u %u", ser, now - a_14b0[player]);
        return 0;
    }
    a_1434[player] = ser;
    a_14b0[player] = now;
    int sent = 0;
    int failed = 0;
    for (unsigned int r = 0; r <= 501; r++) {
        if ((unsigned int)rows_1DD8[r].field_4 != ser)
            continue;
        void* buf = new_5F8F60(rows_1DD8[r].field_c);
        rows_1DD8[r].slot_10[player]--;
        if (!g_665348)
            return 0;
        long hr = Send_427510(g_665348, dpId_1e44[player], 0, rows_1DD8[r].field_8,
                           rows_1DD8[r].field_c);
        fastTxBytes_4718 += rows_1DD8[r].field_c;
        if (!hr) {
            sent++;
            bytesTx_12c0 += rows_1DD8[r].field_c;
        } else {
            errors_1604->ReportError_424C20(hr, "Resend TX");
            failed++;
        }
        free_5F90B0(buf);
    }
    if (!sent && !failed && programState_1e38 == 3) {
        ((Log4Fn_42B7B0)sub_4378C0)(g_669558, "+++ Did not have requested Ser#%d for P#%d ", ser, player);
        Msg42B7B0 m;
        m.id = 0x59;
        m.ser = this->mySerial_1d9c - 1;
        FastSend_427550(dpId_1e44[player], (char*)&m, 8, 0, 0, 1);
        ClearGtdAcks_42AF60(player);
    }
    M_42B300();
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42B9C0 — send an 'X' {id} message to player p, at most once per 500 ms
// per id (GTD only); 1 when sent.
MATCH_FUNC(0x42B9C0)
int TCommunications_Handler::M_42B9C0(int id, int p)
{
    if (gtdEnabled_1dcc) {
        unsigned long now = timeGetTime();
        if (id != a_13e4[p] || now - a_140c[p] >= 500) {
            a_13e4[p] = id;
            a_140c[p] = now;
            unsigned char* msg = (unsigned char*)new_5F8F60(8);
            msg[0] = 'X';
            *(int*)(msg + 4) = id;
            if (g_665348) {
                long r = Send_427510(g_665348, dpId_1e44[p], 0, msg, 8);
                fastTxBytes_4718 += 8;
                free_5F90B0(msg);
                if (!r) {
                    bytesTx_12c0 += 8;
                    return 1;
                }
            }
        }
    }
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
#define N42BA80 (*(unsigned char*)&g_665360)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42BA80)
unsigned char TCommunications_Handler::CommandsPerTurn_42BA80(int seq)
{
    if (seq != g_665364)
    {
        N42BA80 = 1;
        g_665364 = seq;
        return 1;
    }
    N42BA80++;
    if (N42BA80 >= 0xff)
    {
        ((Log3Fn_42BA80)sub_4378C0)(g_669558,
            "+++Too many commands in one comm turn.  Seq#=%d", g_665360 & 0xff);
        return 0;
    }
    if (programState_1e38 == 4 && N42BA80 > 100)
    {
        N42BA80 = 100;
        return 100;
    }
    return N42BA80;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef N42BA80

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
#define Flags42BAF0 ((int*)((char*)this + 0x1da4))
#endif
#ifndef MATCHED_NATIVE
#define TxBytes42BAF0 (this->f_4710)
#endif
#ifndef MATCHED_NATIVE
// guided search 2026-12-17: blk 17 -> 12 via L2970: ternary `gtdEnabled_1dcc ? "GTD" : "!GTD"` -> if/else of two statements
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 12 (baseline), no drop.
// Tried goto fail placed after tag body with QueueGtd fallthrough (39), explicit goto tag from failure/non-GTD arms (12),
// moving gtd failure out to separate if (hr && gtdEnabled) before tag strcpy (28).
// 2026-12-20: blk 12 -> 7: non-GTD arm as `if (live) {..send..} else goto none;` (and the ok/done
// gotos as an `if (!hr)` re-test, same bytes). Left: the join (strcpy/"TX") is laid out after the
// non-GTD send (its textual predecessor) instead of after QueueGtd; A-POST-B (join label inside the
// !hr arm), all-goto layout order (26), non-GTD first (17), join copied per arm (no cross-jump, 37-64).
WIP_FUNC(0x42BAF0)
long TCommunications_Handler::TxMessage_42BAF0(int to, int cmd, int data, int len, int unused)
{
    char tag[12];
    if (!multiplayer_10e4)
        return 0;
    if (!g_665340)
        return 0;
    if (!mySerial_1d9c) {
        ((Log2Fn_42B3F0)sub_4378C0)(g_669558, "SER Not set - no transmit done.");
        return 0;
    }
    Hdr42BAF0* hdr = (Hdr42BAF0*)new_5F8F60(12);
    TxBytes42BAF0 += len;
    unsigned int hlen;
    if (gtdEnabled_1dcc) {
        hdr->ser = mySerial_1d9c;
        expectedSerial_1de0[me_10e0] = mySerial_1d9c;
        mySerial_1d9c++;
        hlen = 12;
    } else {
        hlen = 8;
        hdr->ser = 0;
    }
    unsigned int total = hlen + len;
    if (total > 4000)
        ((Log5Fn_42BAF0)sub_4378C0)(g_669558, "ERROR: Full length > %d, Header=%d  Length=%d", 4000, hlen, len);
    hdr->count = 0;
    hdr->cmd = 0;
    int turn = cmdTurnOffset_1e70 + turn_10c8;
    hdr->turn = turn;
    unsigned int i;
    for (i = 0; i <= count_12d8; i++) {
        if (IsHumanPlayer_42D610(i) && i != me_10e0)
            Flags42BAF0[i] = 0xf0;
        else
            Flags42BAF0[i] = 0;
    }
    char c = (char)cmd;
    if (c == '1' || c == '2' || c == '?' || c == 'A') {
        ((Log2Fn_42B3F0)sub_4378C0)(g_669558, "ASSERT - BAD MSG TYPE");
    } else {
        hdr->count = CommandsPerTurn_42BA80(turn);
        if (programState_1e38 != 5 && !hdr->count) {
            free_5F90B0(hdr);
            return 0x8877010e;
        }
    }
    hdr->cmd = c;
    char* buf = (char*)new_5F8F60(total + 1);
    memcpy(buf, hdr, hlen);
    if (len)
        memcpy(buf + hlen, (void*)data, len);
    int live = 0;
    for (i = 0; i <= count_12d8; i++) {
        if (IsHumanPlayer_42D610(i) && i != me_10e0) {
            Flags42BAF0[i] = 0xf0;
            live++;
        } else
            Flags42BAF0[i] = 0;
    }
    long hr;
    if (gtdEnabled_1dcc) {
        if (!total) {
            ((Log2Fn_42B3F0)sub_4378C0)(g_669558, "+++Damaged Msg 0b");
            return 0x80004005;
        }
        if (!live)
            goto none;
        if (!g_665348) {
            mySerial_1d9c--;
            return 0x80004005;
        }
        hr = Send_427510(g_665348, to, 0, buf, total);
        if (!hr) {
            QueueGtd_42B0B0(hdr->ser, buf, total, Flags42BAF0);
        } else {
            mySerial_1d9c--;
            ((Log3Fn_42BAF0)sub_4378C0)(log_160c, 1, "FAILURE SENDING");
            errors_1604->ReportError_424C20(hr, "TX RGTGTD");
        }
    } else {
        if (live) {
            if (!g_665348)
                return 0x80004005;
            hr = Send_427510(g_665348, to, 0, buf, total);
        } else
            goto none;
    }
    if (gtdEnabled_1dcc)
        strcpy(tag, "GTD");
    else
        strcpy(tag, "!GTD");
    if (hr)
        errors_1604->ReportError_424C20(hr, "TX");
    goto tail;
none:
    hr = 0;
tail:
    if (!hr) {
        field_1338++;
        if (c == '>')
            QueueCommand_4263E0(turn, data, len, me_10e0, hdr->count, 0, -1);
    }
    free_5F90B0(hdr);
    free_5F90B0(buf);
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef Flags42BAF0
#undef TxBytes42BAF0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
#define F42BF00(T, o) (*(T*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42BF00)
void TCommunications_Handler::M_42BF00()
{
    ReleasePlayer_42FA40();
    unsigned long now = timeGetTime();
    F42BF00(int, 0x34fc) = 0;
    F42BF00(int, 0x4704) = 0;
    F42BF00(int, 0x4708) = 0;
    F42BF00(int, 0x1614) = 0;
    F42BF00(int, 0x3528) = 0;
    F42BF00(int, 0x352c) = 0;
    F42BF00(int, 0x20f0) = 0;
    F42BF00(short, 0x46fc) = 0;
    F42BF00(int, 0x26c4) = 0;
    F42BF00(int, 0x2070) = 0;
    F42BF00(int, 0x206c) = 0;
    F42BF00(int, 0x12b8) = 0;
    F42BF00(int, 0x12bc) = 0;
    F42BF00(int, 0x12c0) = 0;
    F42BF00(int, 0x12c4) = 0;
    F42BF00(float, 0x10f0) = 0;
    F42BF00(float, 0x10f4) = 0;
    F42BF00(int, 0x2064) = 0;
    F42BF00(int, 0x15cc) = 0;
    F42BF00(char, 0x1618) = 0;
    F42BF00(int, 0x2100) = 0;
    F42BF00(int, 0x10e0) = 0;
    F42BF00(int, 0x1340) = 0;
    F42BF00(int, 0x1338) = 0;
    F42BF00(int, 0x1334) = 0;
    F42BF00(char, 0x1dcc) = 0;
    F42BF00(int, 0x1328) = 0;
    F42BF00(int, 0x132c) = 0;
    F42BF00(int, 0x1330) = 0;
    F42BF00(int, 0x1310) = 0;
    F42BF00(int, 0x1d9c) = 0;
    F42BF00(int, 0x10ec) = 0;
    F42BF00(int, 0x10e8) = 0;
    ((TDebugLog*)g_669558)->LogTime_440C40();
    F42BF00(int, 0x1298) = 0;
    F42BF00(int, 0x12a0) = 0;
    F42BF00(int, 0x1288) = 0;
    F42BF00(int, 0x1dd0) = 0;
    F42BF00(unsigned long, 0x1e34) = now;
    strcpy(this->text_11fa, " ");
    strcpy(this->text_10f8, " ");
    strcpy((char*)this + 0x1179, " ");
    F42BF00(int, 0xc) = 0;
    F42BF00(int, 0x10) = 0;
    F42BF00(int, 0x12d0) = 0;
    F42BF00(short, 0x2006) = 1;
    F42BF00(short, 0x2004) = count_12d8;
    F42BF00(int, 0x200c) = 0;
    F42BF00(int, 0x1e38) = 3;
    F42BF00(char, 0x1e31) = 0;
    F42BF00(int, 0x1c) = 0;
    F42BF00(int, 0x20) = 0;
    F42BF00(char, 0x1e70) = 2;
    F42BF00(int, 0x10c8) = 4;
    F42BF00(int, 0x1e3c) = 4;
    F42BF00(char, 0x1e30) = 0;
    F42BF00(int, 0x14ac) = 0;
    F42BF00(int, 0x20bc) = 0;
    F42BF00(int, 0x20f4) = 0;
    F42BF00(int, 0x10dc) = 0x32;
    F42BF00(int, 0x10e0) = 0;
    F42BF00(int, 0x10e4) = 0;
    F42BF00(int, 0x128c) = 0;
    F42BF00(int, 0x1294) = 0;
    ((Log2Fn_42BF00)sub_4378C0)(g_669558, "Initialize Player List");
    for (int p = 1; p <= count_12d8; p++)
        InitPlayer_42DEC0(p, 0, (int)" ", (int)" ");
    F42BF00(char, 0x1e30) = 0;
    F42BF00(int, 0x1e34) = 0;
    int k;
    for (k = 0; k < 8; k++)
        F42BF00(int, 0x46c0 + k * 4) = 5;
    ClearSerials_42AE00();
    M_42AE50();
    Clear_42C270();
    F42BF00(int, 0x34f8) = 0;
    ResetSend_42FD60();
    ResetRecv_42FD20();
    F42BF00(int, 0x8) = 1;
    ResetPingTimes_42D1D0();
    F42BF00(int, 0x1dd4) = 0;
    F42BF00(int, 0x12a8) = 0;
    for (k = 0; k < 10; k++) {
        F42BF00(int, 0x136c + k * 4) = 0;
        F42BF00(int, 0x2014 + k * 4) = 0xe;
        F42BF00(int, 0x2184 + k * 0x8c) = -1;
        F42BF00(int, 0x34fc + k * 4) = 0;
        F42BF00(int, 0x1bf0 + k * 4) = -1;
        F42BF00(int, 0x1c40 + k * 4) = 0;
        F42BF00(int, 0x1ab4 + k * 4) = 4;
        F42BF00(int, 0x267c + k * 4) = 0;
        F42BF00(int, 0x1adc + k * 4) = 0xc800;
        F42BF00(int, 0x1870 + k * 4) = 0xc800;
    }
    F42BF00(int, 0x1ba8) = 0;
    F42BF00(int, 0x1bac) = 0;
    F42BF00(int, 0x26a4) = 0;
    F42BF00(int, 0x1c68) = 0;
    if (cmdQueue_15e8)
        cmdQueue_15e8->M_437410();
    if (command_queue_15ec)
        command_queue_15ec->M_437410();
    F42BF00(int, 0x3524) = 1;
    CoCreateGuid((char*)this + 0x1ff0);
    ClearRecvWindow_4308C0();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef F42BF00

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42C270 — clear the nine dwords at +0x13C0.
MATCH_FUNC(0x42C270)
void TCommunications_Handler::Clear_42C270()
{
    for (int i = 0; i < 9; ++i)
        ((int*)this)[(0x13c0 / 4) + i] = 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42C290 — cache the session status (0x42D0D0) at +0x12D4.
MATCH_FUNC(0x42C290)
int TCommunications_Handler::UpdateSessionStatus_42C290()
{
    return this->sessionStatus_12d4 = SessionStatus_42D0D0();
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
#define INIT_PLAYERS_42C2A0() \
    ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "Initialize Player List"); \
    for (i = 1; i <= count_12d8; i++) \
        InitPlayer_42DEC0(i, 0, (int)g_str_x_64DB20, (int)g_str_x_64DB20); \
    sharedDirty_1e30 = 0; \
    sharedSentTime_1e34 = 0; \
    for (i = 1; i < 9; i++) \
        array_46bc[i] = 5;
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42C2A0)
int TCommunications_Handler::UnlinkLevel_42C2A0()
{
    int i;
    unsigned long now;
    ((Log3Fn_42C2A0)sub_4378C0)(g_669558, "Unlinking current level (%d)", sessionStatus_12d4);
    switch (sessionStatus_12d4) {
    case 0:
    case 1:
        break;
    case 2:
        multiplayer_10e4 = 0;
        AbortTransfers_431680();
        ClearReceivingFile_430A70();
        now = timeGetTime();
        time_34fc[0] = 0;
        field_4704 = 0;
        field_4708 = 0;
        field_1614 = 0;
        field_3528 = 0;
        field_352c = 0;
        field_20f0 = 0;
        word_46fc = 0;
        field_26c4 = 0;
        field_2070 = 0;
        closeDlg_206c = 0;
        bytesRx_12b8 = 0;
        field_12bc = 0;
        bytesTx_12c0 = 0;
        field_12c4 = 0;
        field_10f0 = 0;
        field_10f4 = 0;
        field_2064 = 0;
        field_15cc = 0;
        field_1618 = 0;
        field_2100 = 0;
        me_10e0 = 0;
        field_1340 = 0;
        field_1338 = 0;
        msgsRx_1334 = 0;
        gtdEnabled_1dcc = 0;
        field_1328 = 0;
        field_132c = 0;
        storedOutOfOrder_1330 = 0;
        field_1310 = 0;
        mySerial_1d9c = 0;
        field_10ec = 0;
        field_10e8 = 0;
        ((TDebugLog*)g_669558)->LogTime_440C40();
        field_1298 = 0;
        field_12a0 = 0;
        field_1288 = 0;
        field_1dd0 = 0;
        sharedSentTime_1e34 = now;
        strcpy(text_11fa, " ");
        strcpy(text_10f8, " ");
        strcpy((char*)&field_1179, " ");
        field_c = 0;
        field_10 = 0;
        field_12d0 = 0;
        word_2006 = 1;
        word_2004 = count_12d8;
        field_200c = 0;
        programState_1e38 = 3;
        field_1e31 = 0;
        isHost_1c = 0;
        field_20 = 0;
        cmdTurnOffset_1e70 = 2;
        turn_10c8 = 4;
        field_1e3c = 4;
        sharedDirty_1e30 = 0;
        field_14ac = 0;
        me_10e0 = 0;
        field_20bc = 0;
        field_20f4 = 0;
        field_10dc = 0x32;
        multiplayer_10e4 = 0;
        field_128c = 0;
        field_1294 = 0;
        INIT_PLAYERS_42C2A0();
        ClearSerials_42AE00();
        M_42AE50();
        for (i = 1; i < 10; i++)
            stopTurn_13bc[i] = 0;
        field_34f8 = 0;
        ResetSend_42FD60();
        ResetRecv_42FD20();
        field_8 = 1;
        ResetPingTimes_42D1D0();
        field_1dd4 = 0;
        shuttingDown_12a8 = 0;
        for (i = 0; i < 10; i++) {
            arr_1348[i + 9] = 0;
            savedPos_2014[i] = 0xe;
            rows_2104[i].field_80 = -1;
            time_34fc[i] = 0;
            array_1bf0[i] = -1;
            array_1c40[i] = 0;
            array_1ab4[i] = 4;
            array_267C[i] = 0;
            array_1adc[i] = 0xc800;
            array_1870[i] = 0xc800;
        }
        field_1ba8 = 0;
        field_1bac = 0;
        field_26a4 = 0;
        field_1c68 = 0;
        if (cmdQueue_15e8)
            cmdQueue_15e8->M_437410();
        if (command_queue_15ec)
            command_queue_15ec->M_437410();
        field_3524 = 1;
        CoCreateGuid(block_1ff0);
        ClearRecvWindow_4308C0();
        me_10e0 = 1;
        text_10f8[0] = 0;
        field_1179 = 0;
        break;
    case 3:
        multiplayer_10e4 = 0;
        AbortTransfers_431680();
        ClearReceivingFile_430A70();
        field_4730 = 0;
        now = timeGetTime();
        time_34fc[0] = 0;
        field_4704 = 0;
        field_4708 = 0;
        field_1614 = 0;
        field_3528 = 0;
        field_352c = 0;
        field_20f0 = 0;
        word_46fc = 0;
        field_26c4 = 0;
        field_2070 = 0;
        closeDlg_206c = 0;
        bytesRx_12b8 = 0;
        field_12bc = 0;
        bytesTx_12c0 = 0;
        field_12c4 = 0;
        field_10f0 = 0;
        field_10f4 = 0;
        field_2064 = 0;
        field_15cc = 0;
        field_1618 = 0;
        field_2100 = 0;
        me_10e0 = 0;
        field_1340 = 0;
        field_1338 = 0;
        msgsRx_1334 = 0;
        gtdEnabled_1dcc = 0;
        field_1328 = 0;
        field_132c = 0;
        storedOutOfOrder_1330 = 0;
        field_1310 = 0;
        mySerial_1d9c = 0;
        field_10ec = 0;
        field_10e8 = 0;
        ((TDebugLog*)g_669558)->LogTime_440C40();
        field_1298 = 0;
        field_12a0 = 0;
        field_1288 = 0;
        field_1dd0 = 0;
        sharedSentTime_1e34 = now;
        strcpy(text_11fa, " ");
        strcpy(text_10f8, " ");
        strcpy((char*)&field_1179, " ");
        field_c = 0;
        field_10 = 0;
        field_12d0 = 0;
        word_2006 = 1;
        word_2004 = count_12d8;
        field_200c = 0;
        programState_1e38 = 3;
        field_1e31 = 0;
        isHost_1c = 0;
        field_20 = 0;
        cmdTurnOffset_1e70 = 2;
        turn_10c8 = 4;
        field_1e3c = 4;
        sharedDirty_1e30 = 0;
        field_14ac = 0;
        me_10e0 = 0;
        field_20bc = 0;
        field_20f4 = 0;
        field_10dc = 0x32;
        multiplayer_10e4 = 0;
        field_128c = 0;
        field_1294 = 0;
        InitPlayerList_42DE50();
        ClearSerials_42AE00();
        M_42AE50();
        for (i = 1; i < 10; i++)
            stopTurn_13bc[i] = 0;
        field_34f8 = 0;
        ResetSend_42FD60();
        ResetRecv_42FD20();
        field_8 = 1;
        ResetPingTimes_42D1D0();
        field_1dd4 = 0;
        shuttingDown_12a8 = 0;
        for (i = 0; i < 10; i++) {
            arr_1348[i + 9] = 0;
            savedPos_2014[i] = 0xe;
            rows_2104[i].field_80 = -1;
            time_34fc[i] = 0;
            array_1bf0[i] = -1;
            array_1c40[i] = 0;
            array_1ab4[i] = 4;
            array_267C[i] = 0;
            array_1adc[i] = 0xc800;
            array_1870[i] = 0xc800;
        }
        field_1ba8 = 0;
        field_1bac = 0;
        field_26a4 = 0;
        field_1c68 = 0;
        if (cmdQueue_15e8)
            cmdQueue_15e8->M_437410();
        if (command_queue_15ec)
            command_queue_15ec->M_437410();
        field_3524 = 1;
        CoCreateGuid(block_1ff0);
        ClearRecvWindow_4308C0();
        me_10e0 = 1;
        field_4734 = 0;
        playerState_1fb4[1] = 2;
        break;
    case 4:
        field_1338 = 0;
        msgsRx_1334 = 0;
        gtdEnabled_1dcc = 1;
        field_1328 = 0;
        field_132c = 0;
        storedOutOfOrder_1330 = 0;
        field_1310 = 0;
        shuttingDown_12a8 = 0;
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK ReleaseComm");
        AbortTransfers_431680();
        ClearReceivingFile_430A70();
        ReleaseComm_42F8E0();
        break;
    case 5:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK ServiceAvailable");
        ReleaseComm_42F8E0();
        INIT_PLAYERS_42C2A0();
        chatLog_18->ClearLines_422D00();
        text_11fa[0] = 0;
        me_10e0 = 0;
        g_665348 = 0;
        shuttingDown_12a8 = 0;
        break;
    case 6:
        M_42AE50();
        KickAll_42D220();
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK SessionAvailable");
        chatLog_18->ClearLines_422D00();
        CloseSession_42F820();
        mySerial_1d9c = 0;
        INIT_PLAYERS_42C2A0();
        word_2004 = count_12d8;
        programState_1e38 = 3;
        cmdTurnOffset_1e70 = 2;
        turn_10c8 = 4;
        field_1e3c = 4;
        me_10e0 = 0;
        g_665348 = 0;
        field_20f4 = 0;
        ClearSerials_42AE00();
        field_200c = 0;
        shuttingDown_12a8 = 0;
        delete (D4382B0*)turnTiming_15f8;
        delete (D439D40*)syncCheck_15fc;
        for (i = 1; i < 9; i++)
            array_4738[i] = 1;
        field_475c = 0;
        turnTiming_15f8 = (TCommSpeedControl*)new C438120_42C2A0(this);
        syncCheck_15fc = (TSyncChecker*)new C439CB0_42C2A0(this);
        {
            TCommGuid* g = (TCommGuid*)guid_12fc;
            *g = *(TCommGuid*)guid_1318;
        }
        break;
    case 7:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK SerssionHosted");
        isHost_1c = 0;
        word_2004 = count_12d8;
        programState_1e38 = 3;
        cmdTurnOffset_1e70 = 2;
        turn_10c8 = 4;
        field_1e3c = 4;
        hostPlayer_2008 = 0;
        field_20 = 0;
        CloseSession_42F820();
        INIT_PLAYERS_42C2A0();
        chatLog_18->ClearLines_422D00();
        g_665348 = 0;
        me_10e0 = 0;
        shuttingDown_12a8 = 0;
        turn_10c8 = cmdTurnOffset_1e70 + 2;
        field_200c = 0;
        delete (D4382B0*)turnTiming_15f8;
        delete (D439D40*)syncCheck_15fc;
        turnTiming_15f8 = (TCommSpeedControl*)new C438120_42C2A0(this);
        syncCheck_15fc = (TSyncChecker*)new C439CB0_42C2A0(this);
        break;
    case 9:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK PlayerCreated");
        ReleasePlayer_42FA40();
        me_10e0 = 0;
        g_665348 = 0;
        cmdQueue_15e8->M_437410();
        shuttingDown_12a8 = 0;
        break;
    case 11:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK PlayerSet");
        me_10e0 = 0;
        g_665348 = 0;
        shuttingDown_12a8 = 0;
        break;
    case 12:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK GameOptionsExchanged");
        FreeHostOptions_42FB90();
        sharedDirty_1e30 = 0;
        shuttingDown_12a8 = 0;
        break;
    case 10:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK CommSettingsExcahanged");
        Clear1E30_428C10();
        ResetPingTimes_42D1D0();
        shuttingDown_12a8 = 0;
        break;
    case 13:
        programState_1e38 = 3;
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK GameIsLoading");
        shuttingDown_12a8 = 0;
        break;
    case 14:
        if (g_game_6645c4->world_41C && turn_10c8 > 7)
            g_game_6645c4->world_41C->SendZoneScore_5CD6B0();
        for (i = 0; i < 20; i++)
            field_4768[i] = 0;
        field_47b8 = 0;
        field_47bc = 0;
        field_47c0 = 0;
        chatLog_18->ClearLines_422D00();
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK GameIsRunning");
        field_12d0 = 0;
        cmdQueue_15e8->M_437410();
        field_200c = 0;
        shuttingDown_12a8 = 0;
        break;
    case 15:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK GameIsPaused");
        break;
    case 8:
    default:
        ((Log2Fn_42C2A0)sub_4378C0)(g_669558, "UNLINK Unknown");
        break;
    }
    ((Log3Fn_42C2A0)sub_4378C0)(g_669558, "Level is now...(%d)", sessionStatus_12d4 - 1);
    return SessionStatus_42D0D0();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef INIT_PLAYERS_42C2A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D020)
void TCommunications_Handler::UnlinkToLevel_42D020(int level)
{
#ifndef MATCHED_NATIVE
    sessionStatus_12d4 = SessionStatus_42D0D0();
    ((Log4Fn_42D020)sub_4378C0)(g_669558, "Unlink to level %d desired, currently at level=%d", level, sessionStatus_12d4);
    if (level < 1)
        level = 1;
    int n = sessionStatus_12d4;
    int cur = n;
    while (cur > level) {
        cur = UnlinkLevel_42C2A0();
        sessionStatus_12d4 = cur;
        if (cur == n) {
            ((Sprintf1_42D020)sub_5FCE14)(text_fc5, "Unlink from level [ %d ] Failed.\n Stopping ", n);
            ((Log2Fn_42D020)sub_4378C0)(g_669558, text_fc5);
            SessionStatus_42D0D0();
            return;
        }
    }
    ((Log4Fn_42D020)sub_4378C0)(g_669558, "AFTER UNLINKING...Status=%d   Reported=%d", UpdateSessionStatus_42C290(), sessionStatus_12d4);
    SessionStatus_42D0D0();
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D0D0)
int TCommunications_Handler::SessionStatus_42D0D0()
{
    if (IsPaused_42D210() && turn_10c8 >= 6)
        return 15;
    if (programState_1e38 == 5 && turn_10c8 >= 6)
        return 14;
    if (programState_1e38 == 5 && turn_10c8 < 6)
        return 13;
    if (sharedDirty_1e30)
        return 12;
    if (g_665348)
        return 9;
    if (isHost_1c)
        return 7;
    if (memcmp(guid_12fc, guid_1318, 16))
        return 6;
    if (memcmp(guid_12dc, guid_1318, 16))
        return 5;
    if (g_665340)
        return 4;
    if (multiplayer_10e4)
        return 3;
    return me_10e0 == 1 ? 2 : 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D1D0)
void TCommunications_Handler::ResetPingTimes_42D1D0()
{
    int v = g_61C3C8();
    for (int i = 1; i <= count_12d8; i++)
    {
        arr_1348[i - 1] = v;
        pingTime_1394[i] = v;
    }
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42D210 — +0x1E38 == 4.
MATCH_FUNC(0x42D210)
int TCommunications_Handler::IsPaused_42D210()
{
    return this->programState_1e38 == 4;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D220 — host with turn <= 6: run 0x42F940 for every player slot.
MATCH_FUNC(0x42D220)
void TCommunications_Handler::KickAll_42D220()
{
    if (isHost_1c && turn_10c8 <= 6)
    {
        for (int i = 1; i <= count_12d8; i++)
            Kick_42F940(i);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D260 / 0x42D280 — enter state 5 / 4 and post 0x17A3 / 0x17A2.
MATCH_FUNC(0x42D260)
void TCommunications_Handler::SetResumed_42D260(int a1)
{
    programState_1e38 = 5;
    PostToWindow_428470(0x17a3, a1);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42D280)
void TCommunications_Handler::SetPaused_42D280(int a1)
{
    programState_1e38 = 4;
    PostToWindow_428470(0x17a2, a1);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D2A0 — networked host: send message 0x50 (a1) or 0x55.
MATCH_FUNC(0x42D2A0)
void TCommunications_Handler::SendPause_42D2A0(int a1)
{
    if (multiplayer_10e4 && isHost_1c)
    {
        if (a1)
            TxMessage_42BAF0(0, 0x50, 0, 0, 0);
        else
            TxMessage_42BAF0(0, 0x55, 0, 0, 0);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D2E0 — pause toggle: refused while +0x12A0 is set; state 4 resumes
// (0x42D380), else pauses (0x42D320).
MATCH_FUNC(0x42D2E0)
int TCommunications_Handler::TogglePause_42D2E0()
{
    if (this->field_12a0)
        return 0;
    if (IsPaused_42D210())
    {
        RequestResume_42D380(0);
        return 1;
    }
    RequestPause_42D320(0);
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D320 — pause: offline goes straight to state 4; the host broadcasts
// 0x50 first; a client asks the host (message 0x57).
MATCH_FUNC(0x42D320)
void TCommunications_Handler::RequestPause_42D320(int a1)
{
    if (multiplayer_10e4 == 0)
    {
        SetPaused_42D280(me_10e0);
        return;
    }
    if (isHost_1c)
    {
        SendPause_42D2A0(1);
        SetPaused_42D280(me_10e0);
        return;
    }
    TxMessage_42BAF0(0, 0x57, 0, 0, 0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42D380)
void TCommunications_Handler::RequestResume_42D380(int a1)
{
    if (multiplayer_10e4 == 0)
    {
        ((Log2Fn_42D380)sub_4378C0)(g_669558, "Resume requested");
        SetResumed_42D260(me_10e0);
        return;
    }
    if (isHost_1c)
    {
        SendPause_42D2A0(0);
        SetResumed_42D260(me_10e0);
        return;
    }
    TxMessage_42BAF0(0, 0x2b, 0, 0, 0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D3F0 / 0x42D440 — host random seed: -1 draws one (srand(time), rand);
// stored at +0x1FEC and the options pushed (0x428C20); the getter draws one
// offline.
MATCH_FUNC(0x42D3F0)
void TCommunications_Handler::SetRandomSeed_42D3F0(int seed)
{
    if (isHost_1c)
    {
        if (seed == -1)
        {
            srand_5FCA3B(g_61C3C8());
            seed = rand_5FCA45();
        }
        randomSeed_1fec = seed;
        sharedDirty_1e30 = 1;
        SendSharedData_428C20(0, 1);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42D440)
int TCommunications_Handler::GetRandomSeed_42D440()
{
    if (multiplayer_10e4 == 0)
    {
        srand_5FCA3B(g_61C3C8());
        randomSeed_1fec = rand_5FCA45();
    }
    return randomSeed_1fec;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

MATCH_FUNC(0x42D470)
int C_cluster_42A9F0::GetMe_42D470()
{
    if (multiplayer_10E4 != 0)
        return me_10E0;
    return 1;
}

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D490)
int S42D490::IsHost_42D490()
{
    if (*(int*)((char*)this + 0x10e4) != 0)
        return *(int*)((char*)this + 0x1c);
    return 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D4B0)
char* TCommunications_Handler::ReadyString_42D4B0()
{
    strcpy(g_664EE0, "Ready=                        ");
    for (unsigned int i = 1; i <= count_12d8; i++) {
        if (playerTurn_203c[i] >= turn_10c8)
            g_664EE0[i + 6] = 'A';
        else {
            switch (playerState_1fb4[i]) {
            case 2: g_664EE0[i + 6] = 'W'; break;
            case 4: g_664EE0[i + 6] = 'C'; break;
            case 0: g_664EE0[i + 6] = '-'; break;
            case 6: g_664EE0[i + 6] = 'V'; break;
            case 5: g_664EE0[i + 6] = 'X'; break;
            default: g_664EE0[i + 6] = '?'; break;
            }
        }
    }
    return g_664EE0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D580)
int TCommunications_Handler::PlayerState_42D580(unsigned int player)
{
    if (player >= 1 && player <= count_12d8)
        return playerState_1fb4[player];
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42D5B0 — set entry a1 of the +0x1FB4 table to a2 when a1 is 1..+0x12D8,
// then reconfigure through 0x42F130(a1, 1), post 0x17AE through 0x428460, and,
// when +0x1C is non-zero and +0x1E38 is 3, mark +0x1E30 and run 0x428C20(0, 1).
MATCH_FUNC(0x42D5B0)
void TCommunications_Handler::SetPlayerState_42D5B0(unsigned int a1, int a2)
{
    if (a1 < 1)
        return;
    if (a1 > count_12d8)
        return;
    *(int*)((char*)this + a1 * 4 + 0x1fb4) = a2;
    UpdatePlayer_42F130(a1, 1);
    this->PostNotify_428460(0x17ae);
    if (isHost_1c == 0)
        return;
    if (programState_1e38 != 3)
        return;
    sharedDirty_1e30 = 1;
    this->SendSharedData_428C20(0, 1);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42D610 / 0x42D650 — player slot i (1..+0x12D8) is in state 2 or 5 /
// state 4.
MATCH_FUNC(0x42D610)
int TCommunications_Handler::IsHumanPlayer_42D610(unsigned int i)
{
    if (i >= 1 && i <= count_12d8)
    {
        if (playerState_1fb4[i] == 2 || playerState_1fb4[i] == 5)
            return 1;
    }
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42D650)
int TCommunications_Handler::IsComputerPlayer_42D650(unsigned int i)
{
    if (i >= 1 && i <= count_12d8)
        return playerState_1fb4[i] == 4;
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42D690 — the +0x15F8 per-player value (0x4388F0) of an active slot.
MATCH_FUNC(0x42D690)
int TCommunications_Handler::M_42D690(unsigned int i)
{
    if (IsHumanPlayer_42D610(i))
        return turnTiming_15f8->GetLatency_4388F0(i);
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42D6C0)
char* TCommunications_Handler::DebugLine_42D6C0(unsigned char line)
{
    int t1, t2, t3, t4, t5, t6, t7, t8;
    unsigned long dpMsgs;
    char tag[0x100];
    line--;
    if (!multiplayer_10e4) {
        ((Sprintf1_42D6C0)sub_5FCE14)(g_6646e0[0], "SinglePlayer> T#%d ", turn_10c8);
        ((Sprintf2_42D6C0)sub_5FCE14)(g_6646e0[1], "P1 - Commands/sec avg> %5d | P2 - Commands/sec avg> %5d",
                                      cmdQueue_15e8->Tally_4376D0(0), cmdQueue_15e8->Tally_4376D0(1));
        ((Sprintf2_42D6C0)sub_5FCE14)(g_6646e0[2], "P3 - Commands/sec avg> %5d | P4 - Commands/sec avg> %5d",
                                      cmdQueue_15e8->Tally_4376D0(2), cmdQueue_15e8->Tally_4376D0(3));
        ((Sprintf2_42D6C0)sub_5FCE14)(g_6646e0[3], "P5 - Commands/sec avg> %5d | P6 - Commands/sec avg> %5d",
                                      cmdQueue_15e8->Tally_4376D0(4), cmdQueue_15e8->Tally_4376D0(5));
        ((Sprintf2_42D6C0)sub_5FCE14)(g_6646e0[4], "P7 - Commands/sec avg> %5d | P8 - Commands/sec avg> %5d",
                                      cmdQueue_15e8->Tally_4376D0(6), cmdQueue_15e8->Tally_4376D0(7));
        int who, high, unused;
        cmdQueue_15e8->GetHighest_437710(&high, &who, &unused);
        ((Sprintf2_42D6C0)sub_5FCE14)(g_6646e0[5], "Highest commands per sec> %3d | Executed by player> %2d", high, who);
        return g_6646e0[line];
    }
    for (int i = 0; i < 7; i++)
        strcpy(g_6646e0[i], " ");
    strcpy(tag, g_662be0);
    if (isHost_1c)
        strcpy(tag, "Host");
    else
        strcpy(tag, "Client");
    ((Sprintf8_42D6C0)sub_5FCE14)(g_6646e0[0], "P%d T#%6ld [%.7s] %s, TX: %0.1f, RX: %0.1f, RESTX: %ld, ResentToOther %d",
                                  me_10e0, turn_10c8, tag, ReadyString_42D4B0(),
                                  field_10f4, field_10f0,
                                  this->f_46ec, field_132c);
    ((Sprintf2s_42D6C0)sub_5FCE14)(g_6646e0[1], "%s - highMissed=%ld",
                                   (char*)turnTiming_15f8->LatencyText_438950(), field_47c0 * 10);
    ((Sprintf2d_42D6C0)sub_5FCE14)(g_6646e0[4], "Speed Adjusts=%d %s",
                                   turnTiming_15f8->GetSpeedAdjusts_438630(), turnTiming_15f8->BufText_438A40(0));
    ((Sprintf1s_42D6C0)sub_5FCE14)(g_6646e0[2], "%s", turnTiming_15f8->PlrSpeedText_438AA0());
    dpMsgs = 0;
    ((IDP427120*)g_665340)->GetMessageCount(g_665348, &dpMsgs);
    ((Sprintf2s_42D6C0)sub_5FCE14)(g_6646e0[3], "%s  DPMsgs%d ", turnTiming_15f8->MeOptimalText_438A00(), dpMsgs);
    unsigned long now = timeGetTime();
    t8 = IsHumanPlayer_42D610(8) && me_10e0 != 8 ? now - time_1344[8] : 0;
    t7 = IsHumanPlayer_42D610(7) && me_10e0 != 7 ? now - time_1344[7] : 0;
    t6 = IsHumanPlayer_42D610(6) && me_10e0 != 6 ? now - time_1344[6] : 0;
    t5 = IsHumanPlayer_42D610(5) && me_10e0 != 5 ? now - time_1344[5] : 0;
    t4 = IsHumanPlayer_42D610(4) && me_10e0 != 4 ? now - time_1344[4] : 0;
    t3 = IsHumanPlayer_42D610(3) && me_10e0 != 3 ? now - time_1344[3] : 0;
    t2 = IsHumanPlayer_42D610(2) && me_10e0 != 2 ? now - time_1344[2] : 0;
    t1 = IsHumanPlayer_42D610(1) && me_10e0 != 1 ? now - time_1344[1] : 0;
    ((Sprintf8i_42D6C0)sub_5FCE14)(g_6646e0[5],
        "LastComm: P1=%-5d  P2=%-5d  P3=%-5d  P4=%-5d P5=%-5d P6=%-5d P7=%-5d P8=%-5d",
        t1, t2, t3, t4, t5, t6, t7, t8);
    if (gtdEnabled_1dcc)
        strcpy(tag, "RGE-Gt'd");
    else
        strcpy(tag, "SRVC-Gt'd");
    return g_6646e0[line];
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42DB70 — record of player index (0x80-byte rows at +0x12C8; the +0x10E0
// index maps to the +0x10F8 record); 0 past the +0x12D8 count.
MATCH_FUNC(0x42DB70)
int TCommunications_Handler::PlayerName_42DB70(int player)
{
    unsigned index = (unsigned)player;
    if (index > this->count_12d8)
        return 0;
    if (index == this->me_10e0)
        return (int)((char*)this + 0x10f8);
    return (int)(*(int*)((char*)this + 0x12c8) + (index << 7));
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42DBB0)
int TCommunications_Handler::IsLobbyLaunched_42DBB0()
{
    return ((T4337C0*)*(char**)((char*)this + 0x15f0))->Status_4337C0();
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42DBC0 — start from a lobby launch: connect through the lobby object
// (+0x15F0, 0x433890) into a new DirectPlay object, take the session and our
// names from it and either host (player 1) or join. Returns the lobby check
// result (0 not lobby-launched, -1 failed), kept in +0x1310.
MATCH_FUNC(0x42DBC0)
int TCommunications_Handler::CheckLobbyLaunch_42DBC0()
{
    IUnk42DBC0* dp;
    char* name;
    char* formal;
    unsigned long desc[0x14];
    TLobbyHandler* lobby;
    this->field_3528 = 0;
    this->field_3524 = 1;
    for (unsigned int i = 1; i <= count_12d8; i++)
        time_34fc[i] = timeGetTime();
    dp = 0;
    int r = ((TLobbyHandler*)lobby_15f0)->Connect_433890(&dp);
    ((Log4Fn_42DBC0)sub_4378C0)(log_160c, 8, "Lobby check returns %d", r);
    if (r == 0xff)
        return -1;
    if (r) {
        Release_42DBC0(this, (IUnk42DBC0*)g_665340);
        g_665340 = (int)dp;
        if (!dp) {
            ((Log3LFn_42DBC0)sub_4378C0)(log_160c, 8, "!glpIDC");
            return 0;
        }
        r = (unsigned char)((TLobbyHandler*)lobby_15f0)->GetSettings_433EA0(desc);
        if (r)
            ((Log4Fn_42DBC0)sub_4378C0)(log_160c, 8, "Get_sess_info returns %d", r);
        GetCaps_42F7A0();
        multiplayer_10e4 = 1;
        GetSessionDesc_42F6E0();
        ((TLobbyHandler*)lobby_15f0)->Get_433E70((int*)&name, (int*)&formal);
        SetMyName_42E2F0(name);
        M_42E2C0(formal);
        ((Log4Fn_42DBC0)sub_4378C0)(log_160c, 8, "Lobby name passed is %s", (int)name);
        ((Log4Fn_42DBC0)sub_4378C0)(log_160c, 8, "Lobby formal name passed is %s", (int)formal);
        programState_1e38 = 3;
        AddSelfPlayer_42EB70();
        isHost_1c = ((TLobbyHandler*)lobby_15f0)->IsHost_433E50();
        if (isHost_1c) {
            for (int k = 0; k < 10; k++)
                savedPos_2014[k] = 0xe;
            ((Log3LFn_42DBC0)sub_4378C0)(log_160c, 8, "Lobby Launched Host.");
            me_10e0 = 1;
            hostPlayer_2008 = 1;
            dpId_1e44[me_10e0] = g_665348;
            playerState_1fb4[me_10e0] = 2;
            this->field_20 = 1;
            programState_1e38 = 3;
            SetRandomSeed_42D3F0(*(int*)((char*)g_game_6645c4 + 0x44));
            this->mySerial_1d9c = 0x7d1;
        } else
            ((Log3LFn_42DBC0)sub_4378C0)(log_160c, 8, "Lobby Launched Join.");
        UpdateAllPlayers_42F0E0();
    }
    this->field_1310 = r;
    ((TLobbyHandler*)lobby_15f0)->RequestPresets_434570();
    return r;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42DE50)
void TCommunications_Handler::InitPlayerList_42DE50()
{
    ((Log2Fn_42DE50)sub_4378C0)(g_669558, "Initialize Player List");
    for (int i = 1; i <= count_12d8; i++)
        InitPlayer_42DEC0(i, 0, (int)g_str_x_64DB20, (int)g_str_x_64DB20);
    int* p = (&this->array_46bc[1]);
    sharedDirty_1e30 = 0;
    this->sharedSentTime_1e34 = 0;
    for (int j = 8; j; j--)
        *p++ = 5;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42DEC0 — four-argument player-slot reset: reject a1 outside [1, +0x12D8],
// zero the per-player array slots at the 0x1DD0..0x203C block, seed +0x2014
// with 0xE and +0x1E44 with a2, zero the +0x15D0..+0x15E4 counters, then run
// the +0x15E8 object's matched FlushPlayer_437490(a1) and log through the empty 0x4378C0
// variadic helper with the 0x64F860 format.
MATCH_FUNC(0x42DEC0)
void TCommunications_Handler::InitPlayer_42DEC0(unsigned int a1, int a2, int a3, int a4)
{
    if (a1 < 1)
        return;
    if (a1 > count_12d8)
        return;
    *(int*)((char*)this + a1 * 4 + 0x1e74) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1e9c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1ec4) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1eec) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f14) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f3c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f64) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f8c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1d70) = 0;
    *(int*)((char*)this + a1 * 4 + 0x2014) = 0xe;
    *((char*)this + a1 + 0x1fdc) = 0;
    *(int*)((char*)this + a1 * 4 + 0x203c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1fb4) = 0;
    dpId_1e44[a1] = a2;
    expectedSerial_1de0[a1] = 0;
    this->caps_15d0[0] = 0;
    this->caps_15d0[1] = 0;
    this->caps_15d0[2] = 0;
    this->caps_15d0[3] = 0;
    this->caps_15d0[4] = 0;
    this->caps_15d0[5] = 0;
    cmdQueue_15e8->FlushPlayer_437490((int)a1);
    sub_4378C0(g_669558, 0x64f860, (int)a1, a2, a3, a4);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42DFB0)
void TCommunications_Handler::M_42DFB0(char* name, void* guid, int n)
{
#ifndef MATCHED_NATIVE
    char buf[500];
    char tmp[500];
    buf[0] = 3;
    buf[1] = 2;
    buf[2] = ',';
    buf[3] = 0;
    ((T42DFB0Fmt*)g_saved_game_list_66450c)->M_438FD0(tmp, guid);
    strcat(buf, tmp);
    strcat(buf, ",");
    itoa_6087FE(n, tmp, 10);
    strcat(buf, tmp);
    strcat(buf, ",");
    strcat(buf, name);
    strcpy(this->text_11fa, buf);
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42E120)
void TCommunications_Handler::M_42E120(char* s, char* name, int* num, char* rest)
{
#ifndef MATCHED_NATIVE
    char buf[500];
    int n = 0;
    int i = 0;
    while (s[i++] != ',')
        ;
    char c;
    while ((c = s[i]) != ',') {
        i++;
        buf[n++] = c;
    }
    buf[n] = 0;
    ((Sprintf1_42E120)sub_5FCE14)(name, "%s", buf);
    n = 0;
    i++;
    while ((c = s[i]) != ',') {
        i++;
        buf[n++] = c;
    }
    buf[n] = 0;
    *num = atoi_5FD067(buf);
    if (rest)
        strcpy(rest, s + i + 1);
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
MATCH_FUNC(0x42E1E0)
int TCommunications_Handler::SetSessionName_42E1E0(char* name, char* keep)
{
#ifndef MATCHED_NATIVE
    if (!keep) {
        strcpy((char*)this + 0x27d0, name);
        long t;
        time_5FD3A5(&t);
        TTm* lt = localtime_5FD245(&t);
        strcpy((char*)this + 0x29c4, asctime_5FD16F(lt));
        ((char*)this + 0x29c4)[strlen((char*)this + 0x29c4) - 1] = 0;
        ((Sprintf2_42E1E0)sub_5FCE14)(this->text_11fa, "%s [%s]", name, text_10f8);
        return 1;
    }
    ((Sprintf1_42E120)sub_5FCE14)(this->text_11fa, "%s", name);
    return 1;
#else
    return 0;
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42E2C0 — copy the session name to +0x1179.
MATCH_FUNC(0x42E2C0)
void TCommunications_Handler::M_42E2C0(char* name)
{
    strcpy((char*)this + 0x1179, name);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42E2F0 — set our own player name: +0x10F8 and our +0x12C8 row.
MATCH_FUNC(0x42E2F0)
void TCommunications_Handler::SetMyName_42E2F0(char* name)
{
    strcpy(text_10f8, name);
    strcpy(names_12c8 + me_10e0 * 0x80, name);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42E360 — set player id's name row (ours goes through 0x42E2F0; NULL ->
// "NameIsNULL").
MATCH_FUNC(0x42E360)
void TCommunications_Handler::SetName_42E360(int id, char* name)
{
    if (id == me_10e0)
        SetMyName_42E2F0(name);
    else if (name == 0)
        strcpy(names_12c8 + id * 0x80, "NameIsNULL");
    else
        strcpy(names_12c8 + id * 0x80, name);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42E3D0 — set the +0x130C window handle.
MATCH_FUNC(0x42E3D0)
void TCommunications_Handler::SetWindow_42E3D0(int v)
{
    this->hwnd_130c = v;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42E3E0 — connect through the lobby: build a DirectPlay address for the
// service provider 0x62E3B8 from addr (an empty string when null), make it
// the service GUID, recreate DirectPlay (CoCreateInstance) and initialise
// the connection with that address. Returns the HRESULT (-1 out of memory).
// The Release counts reuse hr (open-coded, no helper taking `this` as a
// separate symbol), and the Lobby Create failure is its own early return:
// that splits hr's web so `this` outranks it for esi.
MATCH_FUNC(0x42E3E0)
long TCommunications_Handler::LobbyConnect_42E3E0(int addr)
{
    IUnk42E3E0* lobby;
    unsigned long size;
    ILobby42E3E0* lobby2;
    IDP42E3E0* dp;
    long hr;
    void* buf = calloc_5F8FF0(0x400, 1);
    if (!buf)
        return -1;
    size = 0x400;
    hr = sub_5ECE44(0, &lobby, 0, 0, 0);
    errors_1604->ReportError_424C20(hr, "Lobby Create");
    if (hr < 0) {
        free_5F90B0(buf);
        return hr;
    }
    long r = lobby->QueryInterface(g_62E428, &lobby2);
    if (lobby) {
        hr = lobby->Release();
        ((Log3Fn_42E3E0)sub_4378C0)(g_669558, "Release count = %d", hr);
        ((Log4Fn_42E3E0)sub_4378C0)(log_160c, 8, "Release count = %d", hr);
    }
    if (!lobby2) {
        free_5F90B0(buf);
        return r;
    }
    if (r < 0) {
        free_5F90B0(buf);
        return r;
    }
    if (!addr) {
        char none = 0;
        r = lobby2->CreateAddress(&g_62E3B8, g_62E518, &none, strlen(&none), buf, &size);
    } else
        r = lobby2->CreateAddress(&g_62E3B8, g_62E518, (char*)addr, strlen((char*)addr), buf, &size);
    if (lobby2) {
        hr = lobby2->Release();
        ((Log3Fn_42E3E0)sub_4378C0)(g_669558, "Release count = %d", hr);
        ((Log4Fn_42E3E0)sub_4378C0)(log_160c, 8, "Release count = %d", hr);
    }
    if (r < 0) {
        free_5F90B0(buf);
        return r;
    }
    SetGuid_42F0B0(g_62E3B8);
    if (((IUnk42E3E0*)g_665340)) {
        hr = ((IUnk42E3E0*)g_665340)->Release();
        ((Log3Fn_42E3E0)sub_4378C0)(g_669558, "Release count = %d", hr);
        ((Log4Fn_42E3E0)sub_4378C0)(log_160c, 8, "Release count = %d", hr);
    }
    dp = 0;
    field_2068 = CoInitialize(0);
    hr = CoCreateInstance(g_62E398, 0, 1, g_62E378, &dp);
    *(IDP42E3E0**)&g_665340 = dp;
    if (hr >= 0) {
        hr = dp->InitializeConnection(buf, 0);
        errors_1604->ReportError_424C20(hr, "InitializeConnection (Join IP Game)");
    }
    free_5F90B0(buf);
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42E650)
long TCommunications_Handler::CreateDirectPlay_42E650()
{
    IUnk42E650* obj;
    long hr = sub_5ECE4A(guid_12dc, &obj, 0);
    errors_1604->ReportError_424C20(hr, "DPCreate");
    if (g_665340) {
        ((Log2Fn_42E650)sub_4378C0)(g_669558, "Already have conversation.");
        return 0x88770005;
    }
    if (hr) {
        *(TCommGuid*)guid_12dc = *(TCommGuid*)guid_1318;
        return hr;
    }
    if (obj) {
        long r = obj->QueryInterface(g_62E378, &g_665340);
        if (r) {
            ((Log3Fn_42E650)sub_4378C0)(g_669558, "Get glpIDC returns...%ld", r);
            return r;
        }
        ((Log3Fn_42E650)sub_4378C0)(g_669558, "Release: Links=%d", obj->Release());
    }
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42E730)
long TCommunications_Handler::HostSession_42E730(int a1, int a2, int a3)
{
    this->field_3528 = 0;
    this->field_3524 = 1;
    ((T42E730Fmt*)g_saved_game_list_66450c)->M_438FA0(block_1ff0, a1);
    this->block_1ff0[4] = a2;
    for (int i = 0; i < 10; i++)
        savedPos_2014[i] = 0xe;
    multiplayer_10e4 = 1;
    this->field_20 = 0;
    cmdTurnOffset_1e70 = 2;
    turn_10c8 = 4;
    this->field_1e3c = 4;
    chatLog_18->ClearLines_422D00();
    long hr = CreateDirectPlay_42E650();
    errors_1604->ReportError_424C20(hr, "DPCreateConv");
    if (hr)
        return hr;
    isHost_1c = 1;
    Desc42E730 desc;
    for (int k = 0; k < 0x14; k++)
        ((unsigned long*)&desc)[k] = 0;
    desc.size = 0x50;
    desc.maxPlayers = count_12d8;
    desc.curPlayers = 1;
    desc.flags = 0x44;
    if (a3)
        desc.flags = 0x2044;
    desc.app = *(TCommGuid*)((char*)this + 0x12ec);
    desc.name = this->text_11fa;
    hr = (*(IDP42E730**)&g_665340)->Open(&desc, 2);
    errors_1604->ReportError_424C20(hr, "DP Open Create");
    if (hr) {
        if (hr == 0x887700aa) {
            PostNotify_428460(0x17b7);
            return hr;
        }
        programState_1e38 = 1;
        return hr;
    }
    SetRandomSeed_42D3F0(*(int*)((char*)g_game_6645c4 + 0x44));
    AddSelfPlayer_42EB70();
    GetCaps_42F7A0();
    GetSessionDesc_42F6E0();
    me_10e0 = 1;
    hostPlayer_2008 = 1;
    dpId_1e44[me_10e0] = g_665348;
    playerState_1fb4[me_10e0] = 2;
    this->field_20 = 1;
    programState_1e38 = 3;
    this->mySerial_1d9c = 0x7d1;
    UpdateAllPlayers_42F0E0();
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42E920 — close the gaps in the player slots: each slot that is neither
// live (0x42D610) nor 0x42D650 takes over the next one that is (names and
// all per-player arrays), which is then cleared (0x42DEC0); finally look up
// our own id again (0x429650).
MATCH_FUNC(0x42E920)
void TCommunications_Handler::M_42E920()
{
    for (int i = 1; i <= count_12d8; i++) {
        if (!IsHumanPlayer_42D610(i) && !IsComputerPlayer_42D650(i)) {
            for (int j = i; j <= count_12d8; j++) {
                if (IsHumanPlayer_42D610(j) || IsComputerPlayer_42D650(j)) {
                    strcpy(names_12c8 + i * 0x80, names_12c8 + j * 0x80);
                    strcpy(field_12cc + i * 0x80, field_12cc + j * 0x80);
                    ready_1e74[i] = ready_1e74[j];
                    dpId_1e44[i] = dpId_1e44[j];
                    civ_1e9c[i] = civ_1e9c[j];
                    slot_1ec4[i] = slot_1ec4[j];
                    opt3_1eec[i] = opt3_1eec[j];
                    color_1f14[i] = color_1f14[j];
                    team_1f3c[i] = team_1f3c[j];
                    array_1f64[i] = array_1f64[j];
                    array_1f8c[i] = array_1f8c[j];
                    playerState_1fb4[i] = playerState_1fb4[j];
                    savedPos_2014[i] = savedPos_2014[j];
                    ((int*)((char*)this + 0x1d70))[i] = ((int*)((char*)this + 0x1d70))[j];
                    playerTurn_203c[i] = playerTurn_203c[j];
                    time_1344[i] = time_1344[j];
                    ((Log4Fn_42E920)sub_4378C0)(g_669558, "Moved %d->%d", j, i);
                    ((Log4Fn_42E920)sub_4378C0)(g_669558, "Position %d *LOCKED*.   Plr=%s", i, PlayerName_42DB70(i));
                    InitPlayer_42DEC0(j, 0, (int)" ", (int)" ");
                    break;
                }
            }
        } else
            ((Log4Fn_42E920)sub_4378C0)(g_669558, "Position %d *LOCKED*.   Plr=%s", i, PlayerName_42DB70(i));
    }
    SetSelfId_429650();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x42EB70)
int TCommunications_Handler::AddSelfPlayer_42EB70()
{
    Name42EB70 n;
    memset(&n, 0, sizeof(n));
    n.size = 0x10;
    n.shortname = text_10f8;
    n.longname = (char*)this + 0x1179;
    if (n.longname)
        ((Log4Fn_42EB70)sub_4378C0)(log_160c, 8, "AddSelfPlayer: player name %s", n.longname);
    if (!g_665340)
        return 0;
    long hr = (*(IDP42EB70**)&g_665340)->CreatePlayer(&g_665348, &n, 0, 0, 0, 0);
    errors_1604->ReportError_424C20(hr, "Add SELF PLAYER");
    if (hr) {
        CloseSession_42F820();
        ReleaseComm_42F8E0();
        programState_1e38 = 1;
        return 0;
    }
    ((Log3Fn_42EB70)sub_4378C0)(g_669558, "Rcvd DPID of %d", g_665348);
    GetPlayerCaps_42EFD0();
    return 1;
}
#pragma function(memset)
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42EC50 — go networked: reset the 0x664524 table (0x422D00), mark +0x10E4,
// clear the host/session fields, then host (0x42E3E0(a2) or (0) when a1) or
// join (0x42E650).
MATCH_FUNC(0x42EC50)
void TCommunications_Handler::M_42EC50(int host, int a2)
{
    chatLog_18->ClearLines_422D00();
    multiplayer_10e4 = 1;
    this->field_20 = 0;
    isHost_1c = 0;
    this->field_14ac = 0;
    this->mySerial_1d9c = 0;
    if (a2)
    {
        LobbyConnect_42E3E0(a2);
        return;
    }
    if (host)
    {
        LobbyConnect_42E3E0(0);
        return;
    }
    CreateDirectPlay_42E650();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#ifndef MATCHED_NATIVE
// 0x42ECB0 — join the session inst: reset the per-player message times,
// keep the GUID in +0x12FC, DirectPlay Open (join), then create our player.
// 0 ok; 1 no DirectPlay; 2 not available / bad params; 3 / 4 other Open
// errors (4 sets state 1); 5 player creation failed.
MATCH_FUNC(0x42ECB0)
int TCommunications_Handler::JoinSession_42ECB0(TCommGuid* inst)
{
    if (!g_665340) {
        ((Log2Fn_42ECB0)sub_4378C0)(g_669558, "JMPG: Create w/no valid glpIDC");
        return 1;
    }
    this->field_3528 = 0;
    Desc42E730 desc;
    for (int k = 0; k < 0x14; k++)
        ((unsigned long*)&desc)[k] = 0;
    this->field_3524 = 1;
    for (unsigned int i = 1; i <= count_12d8; i++)
        time_34fc[i] = timeGetTime();
    desc.size = 0x50;
    *(TCommGuid*)guid_12fc = *inst;
    isHost_1c = 0;
    this->field_14ac = 0;
    desc.inst = *inst;
    desc.app = *(TCommGuid*)((char*)this + 0x12ec);
    ((Log3Fn_42ECB0)sub_4378C0)(g_669558, "Open session for JOIN  (Session Data1=%ld) ",
                                *(int*)guid_12fc);
    long hr = (*(IDP42E730**)&g_665340)->Open(&desc, 1);
    if (hr == 0x8877015e)
        return 2;
    if (hr == 0x88770005)
        return 2;
    if (hr == 0x8877014a) {
        errors_1604->ReportError_424C20(hr, "Join MP Game");
        return 3;
    }
    if (hr) {
        errors_1604->ReportError_424C20(hr, "Join MP Game");
        programState_1e38 = 1;
        return 4;
    }
    if (!AddSelfPlayer_42EB70())
        return 5;
    programState_1e38 = 3;
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
// 0x42EE70 — start the session: state 5, first/last slots, our expected
// serials (player i starts at i * 2000) and own serial, clear the other
// players' acknowledgements, then the 0x17AE notification.
MATCH_FUNC(0x42EE70)
void TCommunications_Handler::StartGameSession_42EE70()
{
    M_42FBD0(g_665340, 0);
    programState_1e38 = 5;
    UpdatePlayerRange_4256C0();
    field_200c = 1;
    M_42AE50();
    if (!Get1E31_432100())
        M_42E920();
    for (unsigned int i = 1; i <= count_12d8; i++) {
        if (dpId_1e44[i]) {
            expectedSerial_1de0[i] = i * 2000;
            ((Log4Fn_42EE70)sub_4378C0)(g_669558, "Set expected ser# for player %d to %d", i, i * 2000 + 1);
        }
    }
    this->mySerial_1d9c = me_10e0 * 2000 + 1;
    ((Log3Fn_42EE70)sub_4378C0)(g_669558, "HOST Set own serial to =%d", me_10e0 * 2000 + 1);
    SendSharedData_428C20(1, 1);
    M_4254D0();
    turn_10c8 = cmdTurnOffset_1e70 + 1;
    if (multiplayer_10e4) {
        ((Log2Fn_42EE70)sub_4378C0)(g_669558, "Clear player acknowledgements");
        for (unsigned int j = word_2006; j <= word_2004; j++)
            if (j != (unsigned int)me_10e0)
                playerTurn_203c[j] = 0;
    }
    ResetPingTimes_42D1D0();
    PostNotify_428460(0x17ae);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#pragma intrinsic(memset)
MATCH_FUNC(0x42EFD0)
long TCommunications_Handler::GetPlayerCaps_42EFD0()
{
#ifndef MATCHED_NATIVE
    if (!g_665340)
        return 0x80004005;
    Caps42EFD0 caps;
    memset(&caps, 0, sizeof(caps));
    caps.size = 0x28;
    if (!g_665348)
        return 0x80004005;
    long hr = DP42EFD0->GetPlayerCaps(g_665348, &caps, 1);
    errors_1604->ReportError_424C20(hr, "Get Player Caps");
    if (hr)
        return hr;
    caps_15d0[0] = caps.a[0];
    if (caps.a[0] & 0x40)
        gtdEnabled_1dcc = 1;
    else
        gtdEnabled_1dcc = 1;
    caps_15d0[1] = caps.a[1];
    caps_15d0[2] = caps.a[2];
    caps_15d0[3] = caps.a[3];
    caps_15d0[4] = caps.a[4];
    caps_15d0[5] = caps.a[5];
    return 0;
#else
    return 0;
#endif
}
#pragma function(memset)
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
MATCH_FUNC(0x42F0A0)
int Get_42F0A0()
{
    return g_665340;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
// 0x42F0B0 — store the 16-byte GUID (passed by value) at +0x12DC.
MATCH_FUNC(0x42F0B0)
void TCommunications_Handler::SetGuid_42F0B0(TCommGuid r)
{
    *(TCommGuid*)guid_12dc = r;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
// 0x42F0E0 — refresh every player slot (first..last, 0x42F130(i, 0)) and post
// 0x17AC.
MATCH_FUNC(0x42F0E0)
void TCommunications_Handler::UpdateAllPlayers_42F0E0()
{
    for (int i = word_2006; i <= word_2004; i++)
        UpdatePlayer_42F130(i, 0);
    PostNotify_428460(0x17ac);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
MATCH_FUNC(0x42F130)
void TCommunications_Handler::UpdatePlayer_42F130(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    int state = playerState_1fb4[a1];
    int id = dpId_1e44[a1];
    switch (state) {
    case 0:
    case 3:
        dpId_1e44[a1] = 0;
        ready_1e74[a1] = 0;
        if (a2)
            PostNotify_428460(0x17ac);
        return;
    case 1:
    case 4:
        dpId_1e44[a1] = 0;
        ready_1e74[a1] = 1;
        break;
    case 6:
        ready_1e74[a1] = 1;
    case 2:
    case 5:
    {
        if (id == 0)
            return;
        unsigned long size = 0;
        DP_42F130->vtbl->GetPlayerName(DP_42F130, id, 0, &size);
        DPName42F130* name = (DPName42F130*)calloc_5F8FF0(size, 1);
        long hr = DP_42F130->vtbl->GetPlayerName(DP_42F130, id, name, &size);
        switch (hr) {
        case (long)0x88770082:
        case (long)0x80070057:
        case (long)0x8877001e:
            strcpy(names_12c8 + a1 * 0x80, "Error!");
            playerState_1fb4[a1] = 0;
            break;
        default:
            playerState_1fb4[a1] = 0;
            dpId_1e44[a1] = 0;
            break;
        case 0:
            strcpy(names_12c8 + a1 * 0x80, name->shortName);
            strcpy(field_12cc + a1 * 0x80, name->longName);
            ((Log4Fn_42F130)sub_4378C0)(log_160c, 8, "UpdatePlayer: player name %s", name->longName);
            playerState_1fb4[a1] = 2;
            break;
        case (long)0x88770096:
            if (programState_1e38 == 3) {
                playerState_1fb4[a1] = 2;
                if (IsHumanPlayer_42D610(a1)) {
                    Msg42F130 msg;
                    ((Log2Fn_42F130)sub_4378C0)(g_669558, "INVALID PLAYER");
                    msg.player = id;
                    ((Log3Fn_42F130)sub_4378C0)(g_669558, "TX Missing Player report for player %d", id);
                    msg.type = '?';
                    FastSend_427550(0, (char*)&msg, 8, 0, 0, 1);
                }
            }
            break;
        }
        free_5F90B0(name);
        break;
    }
    default:
        strcpy(names_12c8 + a1 * 0x80, "Error");
        return;
    }
    if (a2)
        PostNotify_428460(0x17ac);
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
// 0x42F3E0 — store our eight readiness settings, log them and (as a client,
// +0x1C clear) send them as message 0x52; a9/a10 are unused.
MATCH_FUNC(0x42F3E0)
int TCommunications_Handler::SetMyReadiness_42F3E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                              int a9, int a10)
{
    Msg42F3E0 m;
    ready_1e74[me_10e0] = a1;
    civ_1e9c[me_10e0] = a2;
    slot_1ec4[me_10e0] = a3;
    opt3_1eec[me_10e0] = a4;
    color_1f14[me_10e0] = a5;
    team_1f3c[me_10e0] = a6;
    array_1f64[me_10e0] = a7;
    array_1f8c[me_10e0] = a8;
    m.a1 = (char)a1;
    m.a2 = (char)a2;
    m.a3 = (char)a3;
    m.a4 = (char)a4;
    m.a5 = (char)a5;
    m.a6 = (char)a6;
    m.a7 = a7;
    m.a8 = (char)a8;
    m.id = 0x52;
    ((Log12Fn_42F3E0)sub_4378C0)(log_160c, 6,
        "SET-MY-READINESS: P#%d RDY=%d O1=%d O2=%d O3=%d O4=%d O5=%d O6=%d O7=%d ",
        me_10e0, ready_1e74[me_10e0], civ_1e9c[me_10e0], slot_1ec4[me_10e0],
        opt3_1eec[me_10e0], color_1f14[me_10e0], team_1f3c[me_10e0],
        array_1f64[me_10e0], array_1f8c[me_10e0]);
    if (!isHost_1c)
        FastSend_427550(0, (char*)&m, 0x10, 0, 0, 1);
    PostNotify_428460(0x17ae);
    return 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#define A42F540(o) (*(int*)((char*)this + (o) + player * 4))
MATCH_FUNC(0x42F540)
void TCommunications_Handler::GetPlayerOptions_42F540(int player, int* a2, int* civ, unsigned int* slot,
                               int* ready, int* color, int* team, int* a8, int* a9)
{
    *a2 = A42F540(0x1e74);
    *civ = A42F540(0x1e9c);
    *slot = A42F540(0x1ec4);
    *ready = A42F540(0x1eec);
    *color = A42F540(0x1f14);
    *team = A42F540(0x1f3c);
    *a8 = A42F540(0x1f64);
    *a9 = A42F540(0x1f8c);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef A42F540

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
// 0x42F5C0 — player p's +0x1E74 value (0 outside 1..+0x12D8).
MATCH_FUNC(0x42F5C0)
int TCommunications_Handler::IsReady_42F5C0(int player)
{
    if ((unsigned)player >= 1 && (unsigned)player <= count_12d8)
        return ready_1e74[player];
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
// 0x42F5F0 — 1 when not networked (+0x10E4 == 0), else turn +0x10C8 > 6.
MATCH_FUNC(0x42F5F0)
int TCommunications_Handler::M_42F5F0()
{
    if (multiplayer_10e4 == 0)
        return 1;
    return turn_10c8 > 6;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
// 0x42F620 — past turn 6 (+0x10C8 > 6).
MATCH_FUNC(0x42F620)
int TCommunications_Handler::Cmp_42F620()
{
    return turn_10c8 > 6;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
// 0x42F640 — like 0x42F5F0, but before turn 7 run 0x428C20(0, 1) and poll
// 0x426740(0), returning 0.
MATCH_FUNC(0x42F640)
int TCommunications_Handler::M_42F640()
{
    if (multiplayer_10e4 == 0)
        return 1;
    if (turn_10c8 > 6)
        return 1;
    this->SendSharedData_428C20(0, 1);
    this->StartTurn_426740(0);
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
// 0x42F680 — 0 when an active player slot (0x42D610) still has a zero +0x1E74
// value, else 1.
MATCH_FUNC(0x42F680)
int TCommunications_Handler::AllReady_42F680()
{
    for (int i = word_2006; i <= word_2004; i++)
    {
        if (IsHumanPlayer_42D610(i) && ready_1e74[i] == 0)
            return 0;
    }
    return 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42F6E0)
long TCommunications_Handler::GetSessionDesc_42F6E0()
{
    unsigned long size;
    if (!g_665340)
        return 0x80004005;
    DP42F7A0->GetSessionDesc(0, &size);
    Desc42F6E0* d = (Desc42F6E0*)calloc_5F8FF0(size, 1);
    if (!d)
        return 0x8007000e;
    long hr = DP42F7A0->GetSessionDesc(d, &size);
    errors_1604->ReportError_424C20(hr, "Get Session Desc");
    if (!hr) {
        *(TCommGuid*)guid_12fc = d->inst;
        curPlayers_127c = d->players_2c;
        ((Log3Fn_42F6E0)sub_4378C0)(g_669558, "RX Current Players=%d", curPlayers_127c);
    }
    free_5F90B0(d);
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x42F7A0 — read the DirectPlay caps (plain, then guaranteed), report both
// results and enable GTD (+0x1DCC); E_FAIL without DirectPlay.
MATCH_FUNC(0x42F7A0)
long TCommunications_Handler::GetCaps_42F7A0()
{
    if (!g_665340)
        return 0x80004005;
    Caps42F7A0 caps;
    caps.size = 0x28;
    long hr = DP42F7A0->GetCaps(&caps, 0);
    errors_1604->ReportError_424C20(hr, "Get Caps");
    hr = DP42F7A0->GetCaps(&caps, 1);
    errors_1604->ReportError_424C20(hr, "Get guaranteed Caps");
    if (caps.flags & 0x40)
        gtdEnabled_1dcc = 1;
    else
        gtdEnabled_1dcc = 1;
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42F820)
long TCommunications_Handler::CloseSession_42F820()
{
    long hr = 0;
    if (g_665340) {
        unsigned long t = timeGetTime();
        DP42F7A0->scc(0, 0);
        hr = DP42F7A0->Close();
        ((Log4Fn_42F820)sub_4378C0)(log_160c, 7, "glpIDC->Close() time %ld", timeGetTime() - t);
    }
    *(TCommGuid*)guid_12fc = *(TCommGuid*)guid_1318;
    errors_1604->ReportError_424C20(hr, "Close Session");
    for (int i = 1; i <= count_12d8; i++)
        playerTurn_203c[i] = 0;
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42F8E0)
int TCommunications_Handler::ReleaseComm_42F8E0()
{
    if (g_665340)
    {
        ((Log3Fn_42F8E0)sub_4378C0)(g_669558, "1.Release COMM links=%d",
            DP42F7A0->Release());
        *(TCommGuid*)guid_12dc = *(TCommGuid*)guid_1318;
        g_665340 = 0;
    }
    return 0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42F940)
int TCommunications_Handler::Kick_42F940(unsigned int p)
{
#ifndef MATCHED_NATIVE
    if (p < 1 || p > count_12d8 || !g_665340 || !IsHumanPlayer_42D610(p))
        return 0;
    int id = dpId_1e44[p];
    if (id) {
        Msg4262E0 msg;
        msg.slot = p;
        msg.id = id;
        msg.turn = turn_10c8;
        ((Log4Fn_42F940)sub_4378C0)(g_669558, "Sent to all - drop player %d ID=%d ", p, id);
        TxMessage_42BAF0(0, 0x4b, (int)&msg, 0x10, 0);
        if (!stopTurn_13bc[p]) {
            DropPlayer_429770(p, dpId_1e44[p]);
            ((Log3Fn_4262E0)sub_4378C0)(log_160c, 1, "DropDeadPlayer() called from Kick()");
        }
    }
    PostNotify_428460(0x17ac);
    if (isHost_1c && turn_10c8 <= 6)
        SendSharedData_428C20(1, 1);
    return 1;
#else
    return 0;
#endif
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42FA40)
long TCommunications_Handler::ReleasePlayer_42FA40()
{
    if (!g_665340)
        return 0;
    if (!g_665348)
        return 0;
    unsigned long t = timeGetTime();
    DP42F7A0->scc(0, 0);
    long hr = DP42F7A0->DestroyPlayer(g_665348);
    ((Log4Fn_42FA40)sub_4378C0)(log_160c, 7, "glpIDC->DestroyPlayer() time %ld",
        timeGetTime() - t);
    errors_1604->ReportError_424C20(hr, "Release Player");
    if (hr == 0)
    {
        g_665348 = 0;
        me_10e0 = 0;
    }
    return hr;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x42FAE0)
int TCommunications_Handler::SetHostOptions_42FAE0(char* buf, unsigned int len)
{
#ifndef MATCHED_NATIVE
    if (len > 2000)
        return 0;
    this->FreeHostOptions_42FB90();
    if (buf != 0 && len != 0) {
        hostOptions_4 = (char*)operator new(len + 1);
        if (hostOptions_4 == 0)
            return 0;
        memcpy(hostOptions_4, buf, len);
        hostOptionsSize_2010 = len;
    }
    if (isHost_1c != 0)
        sharedDirty_1e30 = 1;
    ((Log3Fn_42FAE0)sub_4378C0)(g_669558, "Host Set Options to size %d", len);
#endif
    return 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x42FB70 — host options block (+0x04) and its size (+0x2010 to *out).
MATCH_FUNC(0x42FB70)
int TCommunications_Handler::GetHostOptions_42FB70(int* out)
{
    *out = hostOptionsSize_2010;
    return *(int*)((char*)this + 4);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42FB90)
void TCommunications_Handler::FreeHostOptions_42FB90()
{
    if (hostOptions_4 != 0)
    {
        hostOptionsSize_2010 = 0;
        free_5F90B0(hostOptions_4);
        hostOptions_4 = 0;
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x42FBC0)
int TCommunications_Handler::GetHostPlayer_42FBC0()
{
    return hostPlayer_2008;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x42FBD0)
long TCommunications_Handler::M_42FBD0(int dp, int a2)
{
    if (!dp)
        return 0x80070057;
    IDP42F7A0* q;
    long hr = ((IDP42F7A0*)dp)->QueryInterface(g_62E3E8, (void**)&q);
    if (hr < 0)
        return hr;
    long r = q->s28(a2);
    ((Log3Fn_42FBD0)sub_4378C0)(g_669558, "Released to links=%d", q->Release());
    return r;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x42FC30)
int TCommunications_Handler::SendZoneMessage_42FC30(void* data, unsigned int len)
{
#ifndef MATCHED_NATIVE
    if (!IsLobbyLaunched_42DBB0()) {
        ((Log2Fn_42FC30)sub_4378C0)(g_669558, "NOT LOBBY LAUNCHED.  EXITING");
        return 0;
    }
    ((Log2Fn_42FC30)sub_4378C0)(g_669558, "Sending zone message.");
    ((Log3Fn_42FC30)sub_4378C0)(log_160c, 8, "Sending zone message.");
    long hr = ((T42FC30Lobby*)lobby_15f0)->Send_434640(data, len,
        *(TCommGuid*)((char*)g_game_6645c4->progInfo_24 + 0x910));
    if (!hr)
        return 1;
    ((Log3Fn_42FC30)sub_4378C0)(log_160c, 8, "Error sending zone message!!");
    errors_1604->ReportError_424C20(hr, "SendGameOptions");
    return 0;
#else
    return 0;
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x42FD00)
void TCommunications_Handler::M_42FD00(int a1)
{
    (*(C_global_669558**)((char*)this + 0x15f8))->Other_438EB0(a1);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x42FD20)
void TCommunications_Handler::ResetRecv_42FD20()
{
    recvFile_17e4 = -1;
    field_1b7c = 0;
    this->ClearRecvWindow_4308C0();
    recvPos_17f8 = 0;
    field_1bb4 = 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x42FD60)
void TCommunications_Handler::ResetSend_42FD60()
{
    sendFile_1a50 = -1;
    for (int i = 0; i < 10; ++i) {
        array_1a64[i] = 0;
        array_1adc[i] = 0xc800;
        array_1b04[i] = 0xc800;
        array_1b80[i] = 0;
    }
    field_1bac = 0;
    field_1bb8 = 0x100;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x42FDB0 — dispatch a file-transfer message by its first byte ('#'
// announce 0x430B20, '$' data 0x430060, '%' none, '^' ack 0x430F40) once the
// sender is a known player, whose receive time is refreshed. 0 for any other
// message, else 1.
MATCH_FUNC(0x42FDB0)
int TCommunications_Handler::FileXferMessage_42FDB0(int a1, char* msg, int from, int a4)
{
    int r = 0;
    switch (msg[0]) {
    case '#':
        if (FindPlayer_430F40(from)) {
            time_1344[FindPlayer_430F40(from)] = timeGetTime();
            RecvFileAnnounce_430B20(msg, from);
            return 1;
        }
        r = 1;
        break;
    case '$':
        if (FindPlayer_430F40(from)) {
            time_1344[FindPlayer_430F40(from)] = timeGetTime();
            RecvFilePacket_430060(msg, from);
            return 1;
        }
        r = 1;
        break;
    case '%':
        if (FindPlayer_430F40(from)) {
            time_1344[FindPlayer_430F40(from)] = timeGetTime();
            return 1;
        }
        r = 1;
        break;
    case '^':
        if (FindPlayer_430F40(from)) {
            time_1344[FindPlayer_430F40(from)] = timeGetTime();
            HandleFileAck_430F40(msg, from, a4);
        }
        r = 1;
        break;
    }
    return r;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x430060 — a file data packet arrived: with no receive file open (+0x17E4
// -1) resend the "^3" done-ack; an in-order packet is written (0x4302F0), the
// window flushed and acked; an old one re-acks; a future one is queued.
MATCH_FUNC(0x430060)
void TCommunications_Handler::RecvFilePacket_430060(void* msg, int from)
{
    if (recvFile_17e4 != -1)
    {
        time_17ec = timeGetTime();
        unsigned int pos = ((unsigned int*)msg)[2];
        if (pos == (unsigned int)recvPos_17f8)
        {
            WriteRecvBlock_4302F0(msg);
            FlushRecvWindow_4309C0();
            SendRecvAck_430170(0);
            return;
        }
        if (pos < (unsigned int)recvPos_17f8)
        {
            SendRecvAck_430170(1);
            ((Log3Fn_430060)sub_4378C0)(log_160c, 3, "Dupe packet received.");
            return;
        }
        ((Log4Fn_430060)sub_4378C0)(log_160c, 3, "Adding packet to recv window with pos %ld.", pos);
        if (!QueueRecvBlock_4308E0(msg))
        {
            field_1bbc++;
            ((Log3Fn_430060)sub_4378C0)(log_160c, 3, "Failed to add packet to recv window.");
        }
        FlushRecvWindow_4309C0();
        return;
    }
    char buf[0xc];
    buf[0] = 0x5e;
    buf[1] = 0x33;
    FastSend_427550(from, buf, 0xc, 0, 0, 1);
    ((Log3Fn_430060)sub_4378C0)(log_160c, 3, "ERROR: Finished file, server still sending. Resending Done Ack.");
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x430170 — ack the receive window: with queued blocks send "^5" (pos) at
// most once a second; otherwise "^0" (pos) every 0x800 bytes. `force` sends now.
// WIP: logic exact; the second window scan keeps the row pointer in edi and
// the key in edx (original edx/edi like the first scan), and the "^0" arm
// caches 0 in edi (original pushes immediates). Tried shared/separate row
// pointers, indexed loops, a base local, compare forms; permuter plateau 27.
// W10: ralog: the second scan's row-pointer temp has prio 36 < key temp 40
// (first scan 42 > 40). `field_1bb4 = found` (0 there) gives immediates but
// reshuffles everything (67).
// Matched with Scripts/permute (Rule 2 split reassigned mn into mn_s2/mn_s1 in the two scans).
MATCH_FUNC(0x430170)
void TCommunications_Handler::SendRecvAck_430170(int force)
{
    char buf[0xc];
    unsigned int mn = 0;
    unsigned long t = timeGetTime();
    unsigned int mn_s2 = mn;
    int found = 0;
    int i;
    for (i = 0; i < 8; ++i)
    {
        if (rows_3658[i].used_208 && rows_3658[i].key_200 > mn_s2)
        {
            mn_s2 = rows_3658[i].key_200;
            found = 1;
        }
    }
    mn = mn_s2;
    if (found)
    {
        found = 0;
        unsigned int mn_s1 = mn;
        for (i = 0; i < 8; ++i)
        {
            if (rows_3658[i].used_208 && rows_3658[i].key_200 <= mn_s1)
            {
                mn_s1 = rows_3658[i].key_200;
                found = 1;
            }
        }
        mn = mn_s1;
        if (found)
        {
            if (t - time_17ec <= 1000 && !force)
                return;
            buf[0] = 0x5e;
            buf[1] = 0x35;
            *(int*)(buf + 4) = recvPos_17f8;
            field_1bb4 = 1;
            FastSend_427550(dpId_1e44[1], buf, 0xc, 0, 0, 1);
            time_17ec = timeGetTime();
            return;
        }
    }
    if (recvPos_17f8 - field_1820 <= 0x800 && !force)
        return;
    buf[0] = 0x5e;
    buf[1] = 0x30;
    *(int*)(buf + 4) = recvPos_17f8;
    field_1bb4 = 0;
    FastSend_427550(dpId_1e44[1], buf, 0xc, 0, 0, 1);
    field_1bbc = 0;
    ((Log6Fn_430170)sub_4378C0)(log_160c, 3, "Sending ACK at Pos %ld - Recv Rate %ld - mAnyRecvFileErrors %d",
                                *(int*)(buf + 4), *(int*)(buf + 8), field_1bb4);
    field_1820 = recvPos_17f8;
    time_17ec = timeGetTime();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4302F0)
void TCommunications_Handler::WriteRecvBlock_4302F0(void* msg)
{
    void* buf;
    Ack4302F0 ack;
    char src[0x104];
    char path[0x104];
    char dst[0x104];
    char name[0x104];
    char hdr[0xe48];
    if (field_475c) {
        ResetRecv_42FD20();
        ClearReceivingFile_430A70();
        return;
    }
    Blk4302F0* b = (Blk4302F0*)msg;
    ((Log4Fn_4302F0)sub_4378C0)(log_160c, 3, "Got good packet at Pos %ld", b->pos_8);
    field_1bbc = 0;
    lseek_5FDFB5(recvFile_17e4, b->pos_8, 0);
    int r = write_5FE04F(recvFile_17e4, b->data_c, b->len_4);
    recvPos_17f8 += b->len_4;
    if (r == -1) {
        if (this->f_17f4 == 1)
            ((Sprintf2Fn_4302F0)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, (char*)this + 0x1654);
        else
            ((Sprintf0Fn_4302F0)sub_5FCE14)(path, (char*)this + 0x1654);
        unlink_5FCC68(path);
        ack.type_0 = '^';
        ack.kind_1 = '2';
        FastSend_427550(dpId_1e44[1], (char*)&ack, 12, 0, 0, 1);
        ResetRecv_42FD20();
        ClearReceivingFile_430A70();
        PostNotify_428460(0x17c9);
        field_475c = 1;
        return;
    }
    PostToWindow_428470(0x17a8, me_10e0);
    if (recvPos_17f8 != recvSize_17e8)
        return;
    close_5FDA2B(recvFile_17e4);
    ResetRecv_42FD20();
    ack.type_0 = '^';
    ack.kind_1 = '3';
    FastSend_427550(dpId_1e44[1], (char*)&ack, 12, 0, 0, 1);
    if (this->f_17f4 == 2)
        field_26a4 = 0;
    if (this->f_17f4 == 1) {
        field_352c = 0;
        PostNotify_428460(0x17c7);
    }
    PostToWindow_428470(0x17aa, me_10e0);
    ((Log3Fn_4302F0)sub_4378C0)(log_160c, 3, "Done receiving file.");
    ((Log4Fn_4302F0)sub_4378C0)(log_160c, 3, "Filetype == %d", this->f_17f4);
    if (this->f_17f4 == 2) {
        strcpy(name, "multsave.tmp");
        strcpy(path, (char*)this + 0x1654);
        if (g_game_6645c4->GetB44_421730()) {
            ((Sprintf2Fn_4302F0)sub_5FCE14)(src, "%s%s", "c:\\", name);
            ((Sprintf2Fn_4302F0)sub_5FCE14)(dst, "%s%s", "c:\\", path);
        } else {
            ((Sprintf2Fn_4302F0)sub_5FCE14)(src, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, name);
            ((Sprintf2Fn_4302F0)sub_5FCE14)(dst, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, path);
        }
        ((Log4sFn_4302F0)sub_4378C0)(log_160c, 3, "sourcefile %s", src);
        ((Log4sFn_4302F0)sub_4378C0)(log_160c, 3, "targetfile %s", dst);
        int in = ((Open3Fn_4302F0)sub_5FDCD4)(src, 0x8002, 0x180);
        int out = ((Open3Fn_4302F0)sub_5FDCD4)(dst, 0x8102, 0x180);
        lseek_5FDFB5(in, 0, 0);
        lseek_5FDFB5(out, 0, 0);
        buf = calloc_5F8FF0(1, recvSize_17e8);
        int n = read_5FDADE(in, hdr, 0xe48);
        if (n != -1)
            n = read_5FDADE(in, buf, recvSize_17e8 - 0xe48);
        else
            ((Log4Fn_4302F0)sub_4378C0)(log_160c, 3, "ERROR: retval == -1 on _read of headerinfo - srchandle %d", in);
        ((T4302F0Store*)g_saved_game_list_66450c)->Default_439410(hdr);
        if (n != -1)
            n = write_5FE04F(out, hdr, 0xe48);
        else
            ((Log4Fn_4302F0)sub_4378C0)(log_160c, 3, "ERROR: retval == -1 on _read of buf - srchandle %d", in);
        if (n != -1)
            n = write_5FE04F(out, buf, recvSize_17e8 - 0xe48);
        else
            ((Log4Fn_4302F0)sub_4378C0)(log_160c, 3, "ERROR: retval == -1 on _write of header - tgthandle %d", out);
        close_5FDA2B(in);
        close_5FDA2B(out);
        unlink_5FCC68(src);
        if (g_game_6645c4->GetB44_421730())
            ((Sprintf2Fn_4302F0)sub_5FCE14)(src, "%s%s", "c:\\", text_26cc);
        else
            ((Sprintf2Fn_4302F0)sub_5FCE14)(src, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, text_26cc);
        if (strcmpi_5FF460(src, dst))
            ((T4302F0Store*)g_saved_game_list_66450c)->Delete_439A70(text_26cc);
        if (n != -1) {
            saveChecksum_20f8 = this->f_17f0;
            SaveMultiplayerGameHeader_4322F0(path, 0);
            return;
        }
        ((Log4Fn_4302F0)sub_4378C0)(log_160c, 3, "ERROR: retval == -1 on _write of buf - tgthandle %d", out);
        saveChecksum_20f8 = 0;
        unlink_5FCC68(dst);
        ((S422D50*)g_chat_log_664524)->AddLine_422A80(g_662be0, g_game_6645c4->GetStringStatic_020(0x2331), -1, 0);
        return;
    }
    g_registry_66451C->WriteString_4BDFB0(0, "ReceivingFile", "*", 2);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x430890 — index of the first free 0x20C-byte record (empty name) at
// +0x3860 (8 of them) into *out; 0 when all are used.
MATCH_FUNC(0x430890)
int TCommunications_Handler::FindFreeRecvSlot_430890(int* out)
{
    int i = 0;
    char* p = (char*)this + 0x3860;
    for (; i < 8; i++, p += 0x20c)
    {
        if (*p == 0)
        {
            *out = i;
            return 1;
        }
    }
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x4308C0)
void TCommunications_Handler::ClearRecvWindow_4308C0()
{
    for (int i = 0; i < 8; ++i)
        ((unsigned char*)this)[0x3860 + i * 0x20c] = 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4308E0 — queue a received block into the first free window row; when the
// window was empty, raise +0x1BB4 and send the ACK (0x430170) at once.
MATCH_FUNC(0x4308E0)
int TCommunications_Handler::QueueRecvBlock_4308E0(Msg4309C0* m)
{
    int any = 0;
    int idx;
    if (!FindFreeRecvSlot_430890(&idx))
        return 0;
    for (int i = 0; i < 8; i++)
        if (rows_3658[i].used_208)
            any = 1;
    rows_3658[idx].used_208 = 1;
    memcpy(rows_3658[idx].data_0, m->data_c, m->size_4);
    rows_3658[idx].key_200 = m->key_8;
    rows_3658[idx].size_204 = m->size_4;
    if (!any) {
        field_1bb4 = 1;
        SendRecvAck_430170(1);
    }
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4309C0 — drop window rows behind the receive position and write the row
// at the position (0x4302F0) until none matches.
MATCH_FUNC(0x4309C0)
void TCommunications_Handler::FlushRecvWindow_4309C0()
{
    for (;;)
    {
        int i = 0;
        do
        {
            if (rows_3658[i].used_208 && rows_3658[i].key_200 == (unsigned int)recvPos_17f8)
                goto found;
            if (rows_3658[i].key_200 < (unsigned int)recvPos_17f8)
                rows_3658[i].used_208 = 0;
            ++i;
        } while (i < 8);
        return;
found:
        Msg4309C0 m;
        memcpy(m.data_c, rows_3658[i].data_0, rows_3658[i].size_204);
        m.key_8 = rows_3658[i].key_200;
        m.size_4 = rows_3658[i].size_204;
        WriteRecvBlock_4302F0(&m);
        rows_3658[i].used_208 = 0;
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x430A70)
void sub_430A70()
{
    if (g_registry_66451C != 0)
    {
        char* p = g_registry_66451C->ReadString_4BE010(0, "ReceivingFile");
        if (p != 0)
        {
            char* rc = strstr_5FCC80(g_registry_66451C->ReadString_4BE010(0, "ReceivingFile"), "*");
            if (rc == 0)
            {
                char* r = g_registry_66451C->ReadString_4BE010(0, "ReceivingFile");
                unlink_5FCC68(r);
                g_registry_66451C->WriteString_4BDFB0(0, "ReceivingFile", "*", 2);
            }
        }
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
// 0x430AF0 — after the 0x430A70 setup, store `name` (with its NUL) as the
// "ReceivingFile" registry value.
MATCH_FUNC(0x430AF0)
void TCommunications_Handler::SetReceivingFile_430AF0(char* name)
{
    sub_430A70();
    g_registry_66451C->WriteString_4BDFB0(0, "ReceivingFile", name, strlen(name) + 1);
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define F430B20(T, o) (*(T*)((char*)this + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x430B20)
void TCommunications_Handler::RecvFileAnnounce_430B20(char* msg, int from)
{
    Ack430B20 ack;
    char path[0x104];
    char path2[0x104];
    char name[0x104];
    Ann430B20* a = (Ann430B20*)msg;
    if (!field_1c68)
        return;
    if (recvFile_17e4 != -1 || sendFile_1a50 != -1) {
        ack.type_0 = '^';
        ack.kind_1 = '1';
        FastSend_427550(from, (char*)&ack, 12, 0, 0, 1);
        ((Log3Fn_430B20)sub_4378C0)(log_160c, 3, "ERROR: Already receiving or sending file.");
        return;
    }
    ClearReceivingFile_430A70();
    time_17ec = timeGetTime();
    recvFile_17e4 = -1;
    if (a->kind_194 == 1) {
        ((Sprintf2Fn_430B20)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, a->name_2);
        int ck = g_game_6645c4->M_4221E0(path);
        recvFile_17e4 = ((Open3Fn_430B20)sub_5FDCD4)(path, 0x8101, 0x180);
        if (recvFile_17e4 != -1 && ck != a->checksum_198) {
            ((Log4Fn_430B20)sub_4378C0)(log_160c, 3, "Scenario checksum does not match local scenario by the same name", path);
            ack.type_0 = '^';
            ack.kind_1 = '2';
            FastSend_427550(from, (char*)&ack, 12, 0, 0, 1);
            PostNotify_428460(0x17ab);
            return;
        }
    } else if (a->kind_194 == 2) {
        strcpy(name, "multsave.tmp");
        if (g_game_6645c4->GetB44_421730())
            ((Sprintf2Fn_430B20)sub_5FCE14)(path2, "%s%s", "c:\\", name);
        else
            ((Sprintf2Fn_430B20)sub_5FCE14)(path2, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, name);
        recvFile_17e4 = ((Open3Fn_430B20)sub_5FDCD4)(path2, 0x8102, 0x180);
        F430B20(int, 0x17f0) = a->checksum_198;
        if (recvFile_17e4 == -1) {
            ((Log4Fn_430B20)sub_4378C0)(log_160c, 3, "Unable to open temp save file", path2);
            ack.type_0 = '^';
            ack.kind_1 = '2';
            FastSend_427550(from, (char*)&ack, 12, 0, 0, 1);
            PostNotify_428460(0x17c9);
            ResetRecv_42FD20();
            ClearReceivingFile_430A70();
            field_475c = 1;
            return;
        }
    } else {
        ((Sprintf1Fn_430B20)sub_5FCE14)(path, "%s", a->name_2);
        recvFile_17e4 = ((Open3Fn_430B20)sub_5FDCD4)(path, 0x8101, 0x180);
    }
    if (recvFile_17e4 == -1) {
        ((Log4Fn_430B20)sub_4378C0)(log_160c, 3, "ERROR: Unable to open file for receiving - %s", path);
        ack.type_0 = '^';
        ack.kind_1 = '2';
        FastSend_427550(from, (char*)&ack, 12, 0, 0, 1);
        PostNotify_428460(0x17c9);
        ResetRecv_42FD20();
        ClearReceivingFile_430A70();
        field_475c = 1;
        return;
    }
    strcpy((char*)this + 0x1654, a->name_2);
    recvSize_17e8 = a->size_19c;
    recvPos_17f8 = 0;
    field_1820 = 0;
    F430B20(int, 0x17f4) = a->kind_194;
    field_1bbc = 0;
    if (a->kind_194 == 1)
        ((Sprintf2Fn_430B20)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, a->name_2);
    else
        ((Sprintf1Fn_430B20)sub_5FCE14)(path, "%s", a->name_2);
    if (a->kind_194 != 2)
        SetReceivingFile_430AF0(path);
    ack.type_0 = '^';
    ack.kind_1 = '4';
    FastSend_427550(from, (char*)&ack, 12, 0, 0, 1);
    PostToWindow_428470(0x17a8, me_10e0);
    ((Log4Fn_430B20)sub_4378C0)(log_160c, 3, "Received start announcement from host. Filename: %s", (char*)this + 0x1654);
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#undef F430B20

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x430F40 — handle a FILEACK_* reply from the player owning DirectPlay id
// `from` (slot via the inlined +0x1E44 search).
MATCH_FUNC(0x430F40)
int TCommunications_Handler::HandleFileAck_430F40(char* msg, int from, int a3)
{
    int p = FindPlayer_430F40(from);
    Ack430F40* ack = (Ack430F40*)msg;
    switch (ack->kind_1 - 0x30)
    {
    case 0:
        if (ack->pos_4 > array_1a8c[p])
        {
            field_1be8 += ack->pos_4 - array_1a8c[p];
            array_1a8c[p] = ack->pos_4;
            array_1ab4[p] = 1;
            array_1c40[p] = 0;
            ((Log5Fn_430F40)sub_4378C0)(log_160c, 3, "Got FILEACK_POS from Player %d - LastAckPos: %ld", p, ack->pos_4);
            return 1;
        }
        ((Log4Fn_430F40)sub_4378C0)(log_160c, 3, "Position Ack is old from Player %d.", p);
        return 1;
    case 1:
        ((Log4Fn_430F40)sub_4378C0)(log_160c, 3, "ERROR: Received FILEACK_ALREADY_RECEIVING from player %i", p);
        break;
    case 2:
        field_1be8 += sendSize_1a54 - array_1a8c[p];
        array_1ab4[p] = 4;
        if (field_1a60 == 2)
            array_267C[FindPlayer_430F40(from)] = 0;
        else if (field_1a60 == 1)
            array_267C[FindPlayer_430F40(from)] = 0;
        ((Log5sFn_430F40)sub_4378C0)(log_160c, 3, "ERROR: Received FILEACK_EXISTS from player %i - %s", p, text_18c0);
        break;
    case 3:
        field_1be8 += sendSize_1a54 - array_1a8c[p];
        if (array_1ab4[p] != 6)
            ((Log4Fn_430F40)sub_4378C0)(log_160c, 3, "ERROR: Got FILEACK_DONE when not waiting for done from player %i", p);
        array_1ab4[p] = 4;
        if (field_1a60 == 2)
            array_267C[FindPlayer_430F40(from)] = 0;
        else if (field_1a60 == 1)
            array_267C[FindPlayer_430F40(from)] = 0;
        ((Log4Fn_430F40)sub_4378C0)(log_160c, 3, "Received FILEACK_DONE from player %i", p);
        return 1;
    case 4:
        time_1c18[p] = 0;
        array_1c40[p] = 0;
        array_1a64[p] = 0;
        array_1a8c[p] = 0;
        array_1ab4[p] = 1;
        ((Log4Fn_430F40)sub_4378C0)(log_160c, 3, "Received FILEACK_READY_TO_START from player %i", p);
        return 1;
    case 5:
    {
        int save = array_1a64[p];
        array_1a64[p] = ack->pos_4;
        array_1ab4[p] = 1;
        SendNextFilePacket_4317A0(p, 1);
        array_1ab4[p] = 2;
        array_1a64[p] = save;
        ((Log5Fn_430F40)sub_4378C0)(log_160c, 3, "ERROR: Received FILEACK_RESTART_AT_POS from player %i at pos %i", p, ack->pos_4);
        return 1;
    }
    case 6:
        ((Log4Fn_430F40)sub_4378C0)(log_160c, 3, "ERROR: Received FILEACK_NEVER_STARTED from player %i.", p);
        break;
    }
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4312B0 — announce a file (kind 1 scenario dir, 2 save dir / c:\, else
// as given) to `player`: reuse the open send file or open it, fill the 0x1A0
// "#\1" packet (name, kind, checksum, size) and send it.
// WIP: 36 lines off. The two send tails cross-jump differently (original keeps
// the pushes before the +0x1E44 load) and the open-failure `return 0` is
// merged with the early-out epilogue (original returns a fresh esi = 0).
// Tried positive guard, success-first open check, store orders; permuter 36.
// W10: root of the tail miss is arm 1's window: sched.sh gives the dpId load
// prio 62 (above the pushes), the original issues it after `lea edx`. An
// inline accessor or id/pkt locals did not move it.
// blk-near 2026-12-18: 1 try + guided_search (no improvement), best blk 18 (baseline), no drop.
// Tried early-return open failure (fh == -1 log/return 0 then success block) -> 29; guided_search 18 -> 18.
// 2026-12-21 wave 6 (18): send tail hoisted after the if/else (55), `return 0` after the else (54), explicit
// else (18), early `if (fh == -1)` failure (29; the original's failure path has its own `xor esi,esi; ...
// mov eax,esi` epilogue).
WIP_FUNC(0x4312B0)
int TCommunications_Handler::SendFileAnnounce_4312B0(int player, char* name, int kind)
{
    int fh;
    Pkt4312B0 pkt;
    char path[0x104];
    char path2[0x104];
    if (!IsHumanPlayer_42D610(player) || player == me_10e0 || recvFile_17e4 != -1 || array_1ab4[player] != 4)
        return 0;
    if (sendFile_1a50 != -1)
    {
        pkt.type_0 = 0x23;
        pkt.sub_1 = 1;
        strcpy(pkt.name_2, text_18c0);
        pkt.size_19c = sendSize_1a54;
        time_1c18[player] = 0;
        array_1c40[player] = 0;
        array_1ab4[player] = 5;
        array_1a8c[player] = 0;
        field_1a60 = kind;
        pkt.kind_194 = kind;
        if (kind == 1)
        {
            ((Sprintf2_4312B0)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, pkt.name_2);
            pkt.checksum_198 = g_game_6645c4->M_4221E0(path);
        }
        if (pkt.kind_194 == 2)
            pkt.checksum_198 = hdrChecksum_2c3c;
        FastSend_427550(dpId_1e44[player], (char*)&pkt, 0x1a0, 0, 0, 1);
        time_1a58 = timeGetTime();
        ((Log5sFn_4312B0)sub_4378C0)(log_160c, 3, "Sending FILESEND_ANNOUNCE to player %i - %s", player, text_18c0);
        return 1;
    }
    else
    {
        if (kind == 1)
            ((Sprintf2_4312B0)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, name);
        else if (kind == 2)
        {
            if (g_game_6645c4->GetB44_421730())
                ((Sprintf2_4312B0)sub_5FCE14)(path, "%s%s", "c:\\", name);
            else
                ((Sprintf2_4312B0)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, name);
        }
        else
            ((Sprintf1_4312B0)sub_5FCE14)(path, "%s", name);
        fh = ((Open2_4312B0)sub_5FDCD4)(path, 0x8002);
        if (fh != -1)
        {
            field_1a60 = kind;
            pkt.kind_194 = kind;
            pkt.type_0 = 0x23;
            pkt.sub_1 = 1;
            strcpy(pkt.name_2, name);
            lseek_5FDFB5(fh, 0, 2);
            pkt.size_19c = tell_5FDFA4(fh);
            lseek_5FDFB5(fh, 0, 0);
            sendFile_1a50 = fh;
            strcpy(text_18c0, name);
            sendSize_1a54 = pkt.size_19c;
            time_1c18[player] = 0;
            array_1c40[player] = 0;
            if (pkt.kind_194 == 1)
            {
                ((Sprintf2_4312B0)sub_5FCE14)(path2, "%s%s", g_game_6645c4->progInfo_24->dir_d44, pkt.name_2);
                pkt.checksum_198 = g_game_6645c4->M_4221E0(path2);
            }
            if (pkt.kind_194 == 2)
                pkt.checksum_198 = hdrChecksum_2c3c;
            array_1ab4[player] = 5;
            array_1a8c[player] = 0;
            FastSend_427550(dpId_1e44[player], (char*)&pkt, 0x1a0, 0, 0, 1);
            time_1a58 = timeGetTime();
            ((Log5sFn_4312B0)sub_4378C0)(log_160c, 3, "Sending FILESEND_ANNOUNCE to player %i - %s", player, text_18c0);
            return 1;
        }
        ((Log2Fn_4312B0)sub_4378C0)(log_160c, "FILEXFER ERROR: Host tried to send file - Bad Filename or other error opening file");
        return 0;
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x431680 — two chained helper calls.
MATCH_FUNC(0x431680)
void TCommunications_Handler::AbortTransfers_431680()
{
    this->AbortReceive_4316A0();
    this->AbortSend_431710();
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x4316A0 — close the +0x17E4 handle (unless -1), reset through 0x42FD20, then
// dispatch a 12-byte "^3" descriptor through 0x427550 using the +0x1E44 table
// entry selected by 0x42FBC0 (arguments built right-to-left: table id, length,
// buffer, 0, 0, 1). Finally, if +0x10E0 is set, notify through 0x428470 with
// message 0x17AA.
MATCH_FUNC(0x4316A0)
void TCommunications_Handler::AbortReceive_4316A0()
{
    if (recvFile_17e4 != -1)
    {
        close_5FDA2B(recvFile_17e4);
        this->ResetRecv_42FD20();
        char buf[0xc];
        buf[0] = 0x5e;
        buf[1] = 0x33;
        this->FastSend_427550(dpId_1e44[this->GetHostPlayer_42FBC0()], buf, 0xc, 0, 0, 1);
    }
    if (me_10e0 != 0)
        this->PostToWindow_428470(0x17aa, me_10e0);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x431710 — close the +0x1A50 handle (unless -1) and reset through 0x42FD60;
// always clear +0x1BE8/+0x1BEC.
MATCH_FUNC(0x431710)
void TCommunications_Handler::AbortSend_431710()
{
    if (sendFile_1a50 != -1)
    {
        close_5FDA2B(sendFile_1a50);
        this->ResetSend_42FD60();
    }
    field_1bec = 0;
    field_1be8 = 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x431740 / 0x431750 — receive / send file open (+0x17E4 / +0x1A50 != -1).
MATCH_FUNC(0x431740)
int TCommunications_Handler::IsReceiving_431740()
{
    return recvFile_17e4 != -1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x431750)
int TCommunications_Handler::IsSending_431750()
{
    return sendFile_1a50 != -1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431760 — receive progress in percent (-1 when no file is open).
MATCH_FUNC(0x431760)
int TCommunications_Handler::RecvPercent_431760()
{
    if (recvFile_17e4 == -1)
        return -1;
    return (int)(recvPos_17f8 / (float)recvSize_17e8 * 100.0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4317A0 — send `player` the next (at most 0x200-byte) block of the open
// send file, or mark it done (state 6) at the end.
MATCH_FUNC(0x4317A0)
void TCommunications_Handler::SendNextFilePacket_4317A0(int player, int a2)
{
    Pkt4317A0 pkt;
    unsigned int pos = array_1a64[player];
    if (pos >= sendSize_1a54)
    {
        array_1ab4[player] = 6;
        time_1c18[player] = timeGetTime();
        ((Log4Fn_4317A0)sub_4378C0)(log_160c, 3, "Done sending to player %i", player);
        return;
    }
    unsigned int left = sendSize_1a54 - pos;
    if (left <= 0x200)
    {
        pkt.len_4 = left;
        array_1b80[player] += left;
        pkt.type_0 = 0x24;
        pkt.pos_8 = pos;
        lseek_5FDFB5(sendFile_1a50, pos, 0);
        read_5FDADE(sendFile_1a50, pkt.data_c, pkt.len_4);
        FastSend_427550(dpId_1e44[player], (char*)&pkt, 0x20c, 0, 0, 1);
        ((Log5Fn_4317A0)sub_4378C0)(log_160c, 3, "Sending Final Packet at Pos %ld - Rate", pkt.pos_8, array_1adc[player]);
        array_1a64[player] = sendSize_1a54;
        return;
    }
    pkt.pos_8 = pos;
    array_1b80[player] += 0x200;
    pkt.type_0 = 0x24;
    pkt.len_4 = 0x200;
    lseek_5FDFB5(sendFile_1a50, array_1a64[player], 0);
    read_5FDADE(sendFile_1a50, pkt.data_c, 0x200);
    FastSend_427550(dpId_1e44[player], (char*)&pkt, 0x20c, 0, 0, 1);
    ((Log5sFn_4317A0)sub_4378C0)(log_160c, 3, "Sending MAX_PACKET at Pos %ld - %s", pkt.pos_8, text_18c0);
    array_1a64[player] += pkt.len_4;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431960 — file transfer tick: time out a stalled receive (120 s), then for
// the open send file re-prime stalled players (state 2, 5 s, at most 10
// times), re-announce (state 5, every 0.5 s), restart players stalled before
// DONE (state 6) at their last acked position, stream blocks to state-1
// players within a 4 KB window, and close the file once every player is idle
// (4) or gave up.
// Left: 126 lines. The loop's strength-reduced base is +0x1A64 (orig +0x1AB4),
// the constant 1 sits in edi (orig eax, copied to edi), the second `st == 1`
// re-test is folded away (orig re-tests and recomputes pos - ack), 4 extra
// frame bytes from the strcpy. Tried goto exit for the all-done scan, `> 0xfff`.
// WIP: 22 instructions differ (was 83; permute: inlined st = array_1ab4[p] reads; cleaned blank line).
// blk-near 2026-12-18: 3 tries + guided_search (no improvement), best blk 25 (baseline), no drop.
// Tried splitting p=1 declaration before for (25), moving p=1 before announce computation (27),
// changing p unsigned int -> int (25); guided_search 25 -> 25 (22 -> 22).
// 2026-12-20: blk 25 -> 11. The all-done scan uses a `done` flag (done = 0 on break, `if (done)`):
// VC6 threads the flag away, giving the original's `ja all-done; jmp top` loop tails and the shared
// return-1 epilogue (the `j > count` re-test was never threaded). pkt.size_19c stored before the two
// array stores fixes the sendSize load slot. Left (the "Left" lines above are stale): the loop init,
// original `mov eax,1; cmp word [count],ax; mov edi,eax` (#1 constant web in eax, copied to p); ours
// colours #1 edi from p's copy hint. `int p` / `count >= p` break another MATCH in this TU (C1 counter).
// 2026-12-21 (wave 4, 11): the original's jb to past `mov eax,1` means the #1 constant web (in eax) feeds
// both p's init and the loop-skip return; ours coalesces #1 into p (edi, ralog own edi-1). int p, split
// init, `p = 0; ++p <=`, a const local, an early `count < 1` / `!count` return (9-10, adds a test): no fix.
WIP_FUNC(0x431960)
int C66451C_431960::FileTransferTick_431960()
{
    unsigned long now = timeGetTime();
    if (recvFile_17e4 != -1) {
        if (now - time_17ec > 120000) {
            AbortReceive_4316A0();
            ((Log3Fn_431960)sub_4378C0)(log_160c, 3, "ERROR: File receive timed out");
        } else
            SendRecvAck_430170(0);
    }
    if (sendFile_1a50 == -1)
        return 1;
    int announce = now - time_1a58 > 500;
    for (unsigned int p = 1; p <= count_12d8; p++) {
        if (PlayerState_42D580(p) != 2)
            array_1ab4[p] = 4;
        if (array_1ab4[p] == 2 && (int)(now - time_1c18[p]) > 5000 && array_1c40[p] <= 10) {
            time_1c18[p] = now;
            array_1c40[p]++;
            ((Log4Fn_431960)sub_4378C0)(log_160c, 3, "ERROR: Player %d stalled - Priming", p);
            int save = array_1a64[p];
            array_1ab4[p] = 1;
            SendNextFilePacket_4317A0(p, 0);
            array_1ab4[p] = 2;
            array_1a64[p] = save;
        }
        if (array_1ab4[p] == 5 && announce) {
            Pkt4312B0 pkt;
            char path[0x104];
            pkt.kind_194 = field_1a60;
            pkt.type_0 = 0x23;
            pkt.sub_1 = 1;
            strcpy(pkt.name_2, text_18c0);
            pkt.size_19c = sendSize_1a54;
            array_1ab4[p] = 5;
            array_1a8c[p] = 0;
            time_1a58 = now;
            if (pkt.kind_194 == 1) {
                ((Sprintf2_4312B0)sub_5FCE14)(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, pkt.name_2);
                pkt.checksum_198 = g_game_6645c4->M_4221E0(path);
            }
            if (pkt.kind_194 == 2)
                pkt.checksum_198 = hdrChecksum_2c3c;
            FastSend_427550(dpId_1e44[p], (char*)&pkt, 0x1a0, 0, 0, 1);
            ((Log5sFn_431960)sub_4378C0)(log_160c, 3, "Resending Announcement to Player %d - %s.", p, text_18c0);
        }
        if (array_1ab4[p] == 6 && (int)(now - time_1c18[p]) > 5000) {
            time_1c18[p] = now;
            array_1a64[p] = array_1a8c[p];
            array_1c40[p]++;
            array_1ab4[p] = 1;
            ((Log5Fn_431960)sub_4378C0)(log_160c, 3, "ERROR: Player %d stalled while waiting for DONE - Restarting Player at LastAckPos - Total stalls: %d", p, array_1c40[p]);
        } else if (array_1ab4[p] == 1 && array_1a64[p] - array_1a8c[p] < 0x1000)
            SendNextFilePacket_4317A0(p, 0);
        else if (array_1ab4[p] == 1 && array_1a64[p] - array_1a8c[p] >= 0x1000) {
            array_1ab4[p] = 2;
            time_1c18[p] = now;
            array_1c40[p]++;
        }
        unsigned int j;
        int done = 1;
        for (j = 1; j <= count_12d8; j++)
            if (array_1ab4[j] != 4 && array_1c40[j] <= 10) {
                done = 0;
                break;
            }
        if (done) {
            AbortSend_431710();
            ((Log3Fn_431960)sub_4378C0)(log_160c, 3, "All done sending file.");
            PostToWindow_428470(0x17aa, -1);
            return 1;
        }
    }
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x431CD0)
int TCommunications_Handler::GetLoadPercent_431CD0(int player)
{
    return *(int*)((char*)this + 0x1bf0 + player * 4);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431CE0 — players whose route state is 0x42 for over 6 s become 0x45.
MATCH_FUNC(0x431CE0)
void TCommunications_Handler::TimeoutNoRoute_431CE0()
{
    if (field_15cc != 0)
    {
        for (unsigned int i = 1; i <= count_12d8; ++i)
        {
            if (state_157c[i] == 0x42)
            {
                if (timeGetTime() - time_152c[i] > 6000)
                    state_157c[i] = 0x45;
                ((Log5Fn_431CE0)sub_4378C0)(log_160c, 2, "(Turn#%6d) No Route to Player %d.", turn_10c8, i);
            }
        }
    }
    ((T4378C0_431CE0*)this)->Nop_4378C0();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431D60 — send message 0x38 carrying +0x46B8.
MATCH_FUNC(0x431D60)
long TCommunications_Handler::M_431D60(char* msg)
{
    msg[0] = 0x38;
    *(int*)(msg + 4) = voteCount_46b8;
    return TxMessage_42BAF0(0, 0x38, (int)msg, 0x10, 0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431D90 — forget the close-game dialog (+0x206C).
MATCH_FUNC(0x431D90)
void TCommunications_Handler::Clear206C_431D90()
{
    this->closeDlg_206c = 0x0;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431DA0 — open (once) the close-game dialog over the game screen and
// report every player's state to it; with the dialog open just update `player`.
MATCH_FUNC(0x431DA0)
void TCommunications_Handler::CloseGameScreens_431DA0(int a1, int a2, int player)
{
    if (closeDlg_206c == 0)
    {
        if (g_75ff38 != 0)
            return;
        int me = GetMe_42D470();
        if (g_game_6645c4->array_1095[me] != 0)
            return;
        if (g_game_6645c4->world_41C == 0)
            return;
        if (g_game_6645c4->world_41C->game_state_29 != 0)
            return;
        void* scr = g_game_6645c4->screen_game_149c;
        if (scr == 0)
            return;
        if (field_4764 != 0)
            return;
        field_4764 = 1;
        g_game_6645c4->UnregisterPanels_5B1560(0);
        g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        closeDlg_206c = (char*)new T45B600Dlg(scr, 0, a1, a2);
        ((Log3Fn_431DA0)sub_4378C0)(log_160c, 6, "Calling close_game_screens");
        ((T45B600Dlg*)closeDlg_206c)->SetVote_45C2F0(player, 3);
        for (int i = 1; i < 9; ++i)
        {
            if (array_4738[i] != 1)
                ((T45B600Dlg*)closeDlg_206c)->SetVote_45C2F0(i, array_4738[i]);
        }
        if (player == GetMe_42D470())
            ChatToAll_42A6A0(g_game_6645c4->GetStringStatic_020(0x3340));
        field_4764 = 0;
    }
    else
        ((T45B600Dlg*)closeDlg_206c)->SetVote_45C2F0(player, 3);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x431F50 — save the multiplayer game: mark players 1..8 state 4, close the
// close-game dialog, write the save through the world (slot +0xF0) and the
// header (0x4322F0; a null name on failure) and on failure show string
// 0x2331 on the game screen.
MATCH_FUNC(0x431F50)
void TCommunications_Handler::M_431F50(char* name, int checksum)
{
    for (int i = 1; i < 9; i++)
        M_433500(i, 4);
    if (closeDlg_206c)
        ((C_dlg_45C880*)closeDlg_206c)->Close_45C880();
    if (IsHost_42D490())
        M_4256A0(0);
    M_4329F0(0, PlayerName_42DB70(me_10e0));
    int ok = 0;
    if (g_game_6645c4->world_41C)
        ok = (unsigned char)g_game_6645c4->world_41C->Save_0f0(name, 2, 0);
    SetSaveChecksums_4329C0(checksum);
    if (ok) {
        SaveMultiplayerGameHeader_4322F0(name, 1);
        PostNotify_428460(0x17c8);
        return;
    }
    SaveMultiplayerGameHeader_4322F0(0, 1);
    TRIBE_Screen_Game* scr = g_game_6645c4->screen_game_149c;
    if (scr)
        scr->Sound_4DCB10((int)g_game_6645c4->GetStringStatic_020(0x2331), 0);
    PostNotify_428460(0x17c8);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432040 — 0 when +0x10E8 is set, else +0x10E4.
MATCH_FUNC(0x432040)
int TCommunications_Handler::M_432040()
{
    if (this->field_10e8 != 0)
        return 0;
    return this->multiplayer_10e4;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x432060)
int TCommunications_Handler::Get2C44_432060() { return field_2c44; }
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432070 — the +0x2C74 record for `player` (kinds 3/4 by slot, others by
// the +0x2014 id): its +0x0C value, or -1.
MATCH_FUNC(0x432070)
int TCommunications_Handler::M_432070(int player)
{
    for (int i = 0; i < 10; ++i)
    {
        if (recs_2c74[i].field_0 != 0)
        {
            if ((recs_2c74[i].field_4 == 3 || recs_2c74[i].field_4 == 4) && recs_2c74[i].field_8 == player)
                return recs_2c74[i].field_c;
            if (recs_2c74[i].field_8 == savedPos_2014[player])
                return recs_2c74[i].field_c;
        }
    }
    return -1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4320E0)
void S4320E0::M_4320E0(unsigned char v)
{
    if (*(int*)((char*)this + 0x1c) != 0)
        *(unsigned char*)((char*)this + 0x1e31) = v;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x432100)
int TCommunications_Handler::Get1E31_432100() { return field_1e31; }
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432110 — set the save name in the +0x26B0 header and, when hosting a
// started game (+0x1E31), announce the save file (kind 2) to every slot.
MATCH_FUNC(0x432110)
void TCommunications_Handler::M_432110(char* name)
{
    ((T66450C*)g_saved_game_list_66450c)->M_439C90(block_26b0, name);
    if (IsLobbyLaunched_42DBB0() && field_1e31)
    {
        char buf[0x104];
        strcpy(buf, text_26cc);
        for (int i = 1; i < 9; ++i)
        {
            if (array_267C[i] && IsHumanPlayer_42D610(i))
                SendFileAnnounce_4312B0(i, buf, 2);
        }
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4321B0 — save the multiplayer game: fold the out-of-sync state and world
// time into the checksum, save through world slot +0xF0 and write the header.
MATCH_FUNC(0x4321B0)
void TCommunications_Handler::M_4321B0()
{
    char path[0x104];
    M_4329F0(0, (int)g_game_6645c4->GetStringStatic_020(0x2649));
    RGE_Game_World* w = g_game_6645c4->world_41C;
    int oos = syncCheck_15fc->field_30;
    ((Log8Fn_4321B0)sub_4378C0)(log_160c, 7,
        "SaveGameChecksum: %ld, Me: %ld, oosWorldTime: %d, IsPlayerOutOfSync: %d, world_time %ld",
        saveChecksum_20f8, me_10e0, oos, syncCheck_15fc->Compare_43A0C0(me_10e0, oos), w->world_time_10);
    oos = syncCheck_15fc->field_30;
    w = g_game_6645c4->world_41C;
    saveChecksum_20f8 += syncCheck_15fc->Compare_43A0C0(me_10e0, oos) + w->world_time_10;
    MakeSaveName_426F50(path, g_game_6645c4->GetStringStatic_020(0x26e3), 1);
    if (g_game_6645c4->world_41C->Save_0f0(path, 2, 0))
    {
        SaveMultiplayerGameHeader_4322F0(path, 1);
        return;
    }
    SaveMultiplayerGameHeader_4322F0(0, 1);
    ((TChatLog*)g_chat_log_664524)->AddLine_422A80(g_str_empty_662BE0, g_game_6645c4->GetStringStatic_020(0x2331), -1, 0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4322F0 — record the save header (+0x26B0) and hand it to the 0x66450C store.
MATCH_FUNC(0x4322F0)
void TCommunications_Handler::SaveMultiplayerGameHeader_4322F0(char* name, int valid)
{
    field_20f4 = turn_10c8;
    if (valid)
        FillSaveHeader_432470((S26B0SaveHdr*)block_26b0);
    field_26c4 = 1;
    if (name)
    {
        validSave_26c8 = 1;
        hdrChecksum_2c3c = saveChecksum_20f8;
        strcpy(text_26cc, name);
        ((Log5Fn_4322F0)sub_4378C0)(log_160c, 4, "SaveMultiplayerGameHeader() valid save %s, checksum %ld", name, hdrChecksum_2c3c);
    }
    else
    {
        validSave_26c8 = 0;
        hdrChecksum_2c3c = 0;
        ((Log4Fn_4322F0)sub_4378C0)(log_160c, 4, "SaveMultiplayerGameHeader() invalid save, checksum %ld", hdrChecksum_2c3c);
    }
    ((T66450C*)g_saved_game_list_66450c)->SaveAuto_439BD0(block_26b0);
    if (validSave_26c8)
        ((T66450C*)g_saved_game_list_66450c)->DeleteTemp_439AE0(block_26b0);
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4323F0 — map slot `n` through a save header `p` (+0x2018 is the remapped slot).
MATCH_FUNC(0x4323F0)
int TCommunications_Handler::M_4323F0(char* p, int n)
{
    int c = savedPos_2014[1];
    if (c != 1)
    {
        if (n == 1)
            return c;
        if (*(int*)(p + n * 0xa0 + 0x5c4) != 0 && n == c)
            n = 1;
    }
    return n;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x432430)
void TCommunications_Handler::M_432430()
{
    ((S422D50*)g_chat_log_664524)->ClearLines_422D00();
    for (int i = 0; i < 9; i++)
        ((S422D50*)g_chat_log_664524)->SetChatTo_422D50(i,
            *(int*)((char*)this + 0x2c4c + M_4323F0((char*)block_26b0, i) * 4));
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432470 — fill the multiplayer save header: own name/checksum, one 0xA0
// record per slot (kind 1..4, name, colour data) and the game settings.
// WIP: 10 lines off. The +0x155 byte widens through edx (original eax after
// loading the player into edx) and the loop-end count reload uses eax
// (original ecx, after the +0x59C pointer bump). Tried an int getter for the
// byte and a walking +0x59C pointer; permuter plateau 17. W10: ralog shows
// the original needs one more round-robin pick at the +0x155 line; a named
// player local does not add it.
// 2026-12-21 (11 -> MATCH): the +0x155 read written out with a named slot index
// (`idx = Get_422210(i)`) instead of the inline player getter: the element load then
// no longer merges with the dying index register.
MATCH_FUNC(0x432470)
int TCommunications_Handler::FillSaveHeader_432470(S26B0SaveHdr* hdr)
{
    strcpy(hdr->name_508, text_10f8);
    hdr->checksum_58c = saveChecksum_20f8;
    hdr->me_590 = me_10e0;
    hdr->field_594 = g_game_6645c4->Get_422210(me_10e0);
    hdr->field_598 = randomSeed_1fec;
    ((T438FA0*)g_saved_game_list_66450c)->M_438FA0(hdr, block_1ff0);
    for (unsigned int i = 0; i <= count_12d8; ++i)
    {
        R2C74Rec* rec = &hdr->recs_5c4[i];
        if (rec->field_0 != 1
            && PlayerState_42D580(i) != 2 && PlayerState_42D580(i) != 4 && PlayerState_42D580(i) != 3
            && g_game_6645c4->Get_422210(i) <= 0)
        {
            rec->field_0 = 0;
            rec->name_10[0] = 0;
        }
        else
        {
            rec->field_0 = 1;
            if ((PlayerState_42D580(i) != 2 && PlayerState_42D580(i) != 4 || g_game_6645c4->array_1095[i])
                && (PlayerState_42D580(i) == 2 || PlayerState_42D580(i) == 4 || Player_432470(i)->Get_48F970()
                    || g_game_6645c4->array_1095[i]))
                rec->field_4 = Player_432470(i)->Get_48F970() ? 4 : 2;
            else
                rec->field_4 = Player_432470(i)->Get_48F970() ? 3 : 1;
            rec->field_8 = i;
            rec->field_c = g_game_6645c4->Get_422210(i);
            if (rec->field_4 == 3)
                strcpy(rec->name_10, Player_432470(i)->str_98);
            else
                strcpy(rec->name_10, (char*)PlayerName_42DB70(i));
            rec->field_94 = g_game_6645c4->Get_5BAFF0(i - 1);
            RGE_Game_World* w = g_game_6645c4->world_41C;
            int idx = g_game_6645c4->Get_422210(i);
            rec->field_98 = w->players_4c[idx]->b155;
            rec->field_9c = g_game_6645c4->GetIndexed9C0_421A00(i - 1);
        }
        hdr->array_59c[i] = ((TChatLog*)g_chat_log_664524)->GetChatTo_422D70(i);
    }
    hdr->field_c04 = g_game_6645c4->Get928_421760();
    if (hdr->field_c04)
        strcpy(hdr->text_c08, g_game_6645c4->Ptr9A9_4217A0());
    else
        strcpy(hdr->text_c08, g_str_empty_662BE0);
    hdr->field_dfc = g_game_6645c4->Get_5BB140();
    hdr->field_e00 = g_game_6645c4->Get_5BB150();
    hdr->field_e04 = g_game_6645c4->IsZero928_421770();
    hdr->field_e08 = g_game_6645c4->Get_5BAD70();
    hdr->field_e10 = g_game_6645c4->Get_5BAF50();
    hdr->field_e14 = g_game_6645c4->Get_5BAF60();
    hdr->field_e18 = g_game_6645c4->Get_5BB120();
    hdr->field_e1c = g_game_6645c4->Get_5BB110();
    hdr->field_e20 = g_game_6645c4->Get9BE_4219E0();
    hdr->field_e24 = g_game_6645c4->Get_5BB0F0();
    hdr->field_e28 = g_game_6645c4->Get_5BAD50();
    hdr->field_e2c = g_game_6645c4->Get_5BB100();
    hdr->field_e30 = g_game_6645c4->Get9AE_421800();
    hdr->field_e34 = g_game_6645c4->Get9AF_421A30();
    hdr->field_e3c = g_game_6645c4->Get9CC_421D20();
    hdr->field_e38 = g_game_6645c4->Get_5BB160();
    hdr->field_e0c = g_game_6645c4->Get_5BAEA0();
    hdr->field_e40 = g_game_6645c4->GetC9_421D50();
    hdr->field_e44 = g_game_6645c4->GetCA_421D60();
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4328E0)
void TCommunications_Handler::M_4328E0(int flag)
{
    char buf[400];
    if (!field_26c4)
    {
        Set26A4_432B60(flag);
        return;
    }
    if (flag)
        ((Sprintf3Fn_4328E0)sub_5FCE14)(buf, "%iY", this->mySlot_2c40);
    else
        ((Sprintf3Fn_4328E0)sub_5FCE14)(buf, "%iN", this->mySlot_2c40);
    M_42E2C0(buf);
    Set26A4_432B60(flag);
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x432970)
void TCommunications_Handler::M_432970(int a1, int* out)
{
    if (g_saved_game_list_66450c)
    {
        ((T438FA0_432970*)g_saved_game_list_66450c)->M_438FA0(a1, block_1ff0);
        *out = block_1ff0[4];
        return;
    }
    *out = block_1ff0[4];
}
#endif
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4329B0)
void TCommunications_Handler::Set1C68_4329B0(int v) { field_1c68 = v; }
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4329C0 — SetSaveChecksums.
MATCH_FUNC(0x4329C0)
void TCommunications_Handler::SetSaveChecksums_4329C0(int v)
{
    ((Log4Fn_4329C0)sub_4378C0)(log_160c, 4, "SetSaveChecksums() %ld", v);
    saveChecksum_20f8 = v;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x4329F0 — unless the current player is type +0xA2, show `a2` on the game
// screen (kept at +0x4700) and with `a1` broadcast message 0x7D ("0").
MATCH_FUNC(0x4329F0)
void TCommunications_Handler::M_4329F0(int a1, int a2)
{
    if (g_game_6645c4->CurrentPlayer_41F840()->field_a2)
        return;
    gameScreen_4700 = (char*)(int)g_game_6645c4->screen_game_149c;
    if (gameScreen_4700)
        ((T4DB790Scr*)gameScreen_4700)->ShowPause_4DB790(1, a2);
    if (a1)
    {
        char c = 0x30;
        TxMessage_42BAF0(0, 0x7d, (int)&c, 1, 0);
    }
    g_game_6645c4->M_41F8A0();
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432A60 — queue a save command for `name` (a1 0 = also show the
// "saving" status first); bumps the +0x20F8 sequence.
MATCH_FUNC(0x432A60)
int TCommunications_Handler::IssueSave_432A60(char* name, int a1)
{
    if (!g_game_6645c4->CurrentPlayer_41F840()->field_a2)
    {
        if (a1 == 0)
            M_4329F0(1, PlayerName_42DB70(me_10e0));
        Msg432A60 msg;
        msg.type_0 = 0x1b;
        msg.seq_108 = ++saveChecksum_20f8;
        msg.a1_1 = (char)a1;
        msg.player_2 = (char)GetMe_42D470();
        strcpy(msg.name_3, name);
        NewCommand_426620((int)&msg, 0x10c, 0, -1);
    }
    return 1;
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x432B30)
void TCommunications_Handler::Set_432B30(int index, int v)
{
    array_267C[index] = v;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x432B50)
int TCommunications_Handler::Get26A4_432B50() { return field_26a4; }
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

MATCH_FUNC(0x432B60)
void C_cluster_4328E0::Set26A4_432B60(int v)
{
    field_26A4 = v;
}

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432B70 — message '0': unless the current player is type +0xA2, show
// player's 0x42DB70 value on the game screen (kept at +0x4700).
MATCH_FUNC(0x432B70)
void TCommunications_Handler::M_432B70(char kind, int player)
{
    if (kind == 0x30 && !g_game_6645c4->CurrentPlayer_41F840()->field_a2)
    {
        gameScreen_4700 = (char*)(int)g_game_6645c4->screen_game_149c;
        if (gameScreen_4700)
            ((T4DB790Scr*)gameScreen_4700)->ShowPause_4DB790(1, PlayerName_42DB70(player));
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
// 0x432BD0 — broadcast the receive percentage ("50"); with a name marker and
// no +0x1E31/+0x475C, also send "52" to the 0x42FBC0 player.
MATCH_FUNC(0x432BD0)
void TCommunications_Handler::BroadcastRecvProgress_432BD0()
{
    Msg432BD0 msg;
    msg.type_0 = 0x35;
    msg.sub_1 = 0x30;
    msg.pct_c = RecvPercent_431760();
    FastSend_427550(0, (char*)&msg, 0x10, 0, 0, 1);
    if (!Get1E31_432100() && field_352c && !field_475c)
    {
        msg.sub_1 = 0x32;
        FastSend_427550(dpId_1e44[GetHostPlayer_42FBC0()], (char*)&msg, 0x10, 0, 0, 1);
    }
}
#endif
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x432C50 — when the first argument is zero, run 0x4316A0 and clear the
// +0x352C marker; otherwise, when a name is supplied, set the marker and copy
// the name into the +0x3530 buffer.
MATCH_FUNC(0x432C50)
void TCommunications_Handler::M_432C50(int a1, char* a2)
{
    if (a1 == 0)
    {
        this->AbortReceive_4316A0();
        field_352c = 0;
        return;
    }
    if (a2 != 0)
    {
        field_352c = 1;
        strcpy(text_3530, a2);
    }
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
MATCH_FUNC(0x432CB0)
int TCommunications_Handler::Get352C_432CB0() { return field_352c; }
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
// 0x432CC0 — host: mark every player slot's +0x267C flag, flag +0x3528 and
// keep the announced file name at +0x1C6C.
MATCH_FUNC(0x432CC0)
void TCommunications_Handler::M_432CC0(char* name)
{
    if (isHost_1c)
    {
        for (unsigned int i = 1; i <= count_12d8; i++)
            Set_432B30(i, 1);
        this->field_3528 = 1;
        strcpy(text_1c6c, name);
    }
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
// 0x432D30 — clear every player slot's +0x267C flag; the host also runs
// 0x431680.
MATCH_FUNC(0x432D30)
void TCommunications_Handler::M_432D30()
{
    for (unsigned int i = 1; i <= count_12d8; i++)
        Set_432B30(i, 0);
    if (isHost_1c)
        AbortTransfers_431680();
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
// 0x432D70 — handle a '5' game message from a known player: stamp its
// receive time, and once the game runs (+0x1E38 == 3) dispatch on the
// subtype digit (cases in body-address order; the +0x15F0 +0x17C branches
// of cases 4/5/6 are identical in the original), then stamp its +0x34FC
// message time. The nesting (no early returns for '5' / state 3) is needed.
MATCH_FUNC(0x432D70)
int TCommunications_Handler::HandleGameMessage_432D70(void* a1, char* msg, int* from, unsigned long size)
{
    Msg432D70* m = (Msg432D70*)msg;
    if (m->type_0 == 0x35)
    {
        if (FindPlayer_430F40(*from) == 0)
            return 1;
        time_1344[FindPlayer_430F40(*from)] = timeGetTime();
        if (programState_1e38 == 3)
        {
            switch (m->sub_1 - '0')
            {
            case 8:
#ifndef MATCHED_NATIVE
                ((Log3Fn_432D70)sub_4378C0)(log_160c, 1, g_str_host_migrating_during_pregam_6504F8);
#endif
                PostNotify_428460(0x17b2);
                M_42FBD0(g_665340, 1);
                break;
            case 4:
            {
                T4F9890* p = (T4F9890*)g_panel_system_66ea48.FindPanel_49F630(g_str_mp_setup_screen_6504E8);
                if (((int*)(S434530*)lobby_15f0)[0x17c / 4] == 1)
                {
                    if (p)
                        p->M_4F9890(0x17d0, FindPlayer_430F40(*from), m->arg_8);
                }
                else
                {
                    if (p)
                        p->M_4F9890(0x17d0, FindPlayer_430F40(*from), m->arg_8);
                }
                break;
            }
            case 5:
            {
                T4F9890* p = (T4F9890*)g_panel_system_66ea48.FindPanel_49F630(g_str_mp_setup_screen_6504E8);
                if (((int*)(S434530*)lobby_15f0)[0x17c / 4] == 1)
                {
                    if (p)
                        p->M_4F9890(0x17cf, FindPlayer_430F40(*from), m->arg_8);
                }
                else
                {
                    if (p)
                        p->M_4F9890(0x17cf, FindPlayer_430F40(*from), m->arg_8);
                }
                break;
            }
            case 6:
            {
                T4F9890* p = (T4F9890*)g_panel_system_66ea48.FindPanel_49F630(g_str_mp_setup_screen_6504E8);
                if (((int*)(S434530*)lobby_15f0)[0x17c / 4] == 1)
                {
                    if (p)
                        p->M_4F9890(0x17d1, FindPlayer_430F40(*from), m->arg_8);
                }
                else
                {
                    if (p)
                        p->M_4F9890(0x17d1, FindPlayer_430F40(*from), m->arg_8);
                }
                break;
            }
            case 7:
#ifndef MATCHED_NATIVE
                ((Log3Fn_432D70)sub_4378C0)(log_160c, 1, g_str_got_startnotify_message_post_6504C4);
#endif
                PostToWindow_428470(0x17d2, m->arg_8);
                break;
            case 0:
                if (m->arg_c == -1)
                {
                    if (array_1bf0[FindPlayer_430F40(*from)] == -1)
                        break;
                    PostToWindow_428470(0x17aa, FindPlayer_430F40(*from));
                    array_1bf0[FindPlayer_430F40(*from)] = -1;
                }
                else
                {
                    PostToWindow_428470(0x17a8, FindPlayer_430F40(*from));
                    array_1bf0[FindPlayer_430F40(*from)] = m->arg_c;
                }
                break;
            case 2:
                SendFileAnnounce_4312B0(FindPlayer_430F40(*from), text_1c6c, 1);
                break;
            }
            time_34fc[FindPlayer_430F40(*from)] = timeGetTime();
        }
        return 1;
    }
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
// 0x4332E0 — send a '5' game message to `to` (-1 = everyone).
MATCH_FUNC(0x4332E0)
int TCommunications_Handler::SendGameMessage_4332E0(void* msg, int to)
{
    *(char*)msg = 0x35;
    if (to == -1)
        FastSend_427550(0, (char*)msg, 0x10, 0, 0, 1);
    else
        FastSend_427550(dpId_1e44[to], (char*)msg, 0x10, 0, 0, 1);
    return 0;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
// 0x433320 — from turn 7 on, pump messages and stamp this player's receive time.
MATCH_FUNC(0x433320)
void TCommunications_Handler::M_433320()
{
    if (turn_10c8 >= 7)
    {
        ReceivePump_427120();
        time_1344[me_10e0] = timeGetTime();
    }
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
// 0x433350 — per-frame comm tick: pump, stamp our receive time, run the
// file transfer (0x431960); in state 3 broadcast progress every 2 s and time
// out silent players (120 s, 420 s while a file moves): the host kicks
// them, a client whose host went silent drops itself (0x429700).
MATCH_FUNC(0x433350)
int TCommunications_Handler::M_433350()
{
    unsigned long now = timeGetTime();
    ReceivePump_427120();
    time_1344[me_10e0] = now;
    FileTransferTick_431960();
    if (programState_1e38 == 3) {
    if ((int)(now - field_34f8) > 2000) {
        BroadcastRecvProgress_432BD0();
        field_34f8 = now;
        array_1bf0[me_10e0] = RecvPercent_431760();
    }
    for (unsigned int i = 1; i <= count_12d8; i++) {
        if (IsSending_431750() || IsReceiving_431740()) {
            if (isHost_1c && i != me_10e0 && IsHumanPlayer_42D610(i) && (int)(now - time_34fc[i]) > 420000)
                Kick_42F940(i);
            else if (!isHost_1c && i == hostPlayer_2008 && i != me_10e0 && IsHumanPlayer_42D610(i)
                     && (int)(now - time_34fc[i]) > 420000)
                SelfDropped_429700();
        } else {
            if (isHost_1c && i != me_10e0 && IsHumanPlayer_42D610(i) && (int)(now - time_34fc[i]) > 120000)
                Kick_42F940(i);
            else if (!isHost_1c && i == hostPlayer_2008 && i != me_10e0 && IsHumanPlayer_42D610(i)
                     && (int)(now - time_34fc[i]) > 120000)
                SelfDropped_429700();
        }
    }
    }
    return 1;
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x4334F0)
int TCommunications_Handler::Get_4334F0(int index)
{
    return *(int*)((char*)this + 0x46bc + index * 4);
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)

MATCH_FUNC(0x433500)
int C_cluster_42A9F0::Set_433500(int index, int value)
{
    int result = index;
    int* slot = (int*)((char*)this + 0x46bc + index * 4);
    if (*slot == 5)
        *slot = value;
    return result;
}

#ifndef MATCHED_NATIVE
#define DP_4262E0 (*(IDP4262E0**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427200 (*(IDP427200**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP_427510 (*(IDP427510**)&g_665340)
#endif
#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
#define MI427600(o) (*(int*)(buf + (o)))
#endif
#endif
#ifndef MATCHED_NATIVE
#define APP_LOG_429930 (((int)g_game_6645c4->field_1CC))
#endif
#define DP42EFD0 (*(IDP42EFD0**)&g_665340)
#ifndef MATCHED_NATIVE
#define DP_42F130 ((IDP42F130*)g_665340)
#endif
#ifndef MATCHED_NATIVE
#define DP42F7A0 (*(IDP42F7A0**)&g_665340)
#endif
#pragma function(strcpy)
// 0x433520 — set PlayerOptions.SavedPos[i] (+0x2014) and log it.
MATCH_FUNC(0x433520)
void TCommunications_Handler::SetSavedPos_433520(int i, int v)
{
    savedPos_2014[i] = v;
#ifndef MATCHED_NATIVE
    ((Log5Fn_433520)sub_4378C0)(log_160c, 8, "4: PlayerOptions.SavedPos[%d] = %d", i, v);
#endif
}
#undef DP_4262E0
#undef DP_427200
#undef DP_427510
#undef MI427600
#undef APP_LOG_429930
#undef DP42EFD0
#undef DP_42F130
#undef DP42F7A0
#pragma intrinsic(strcpy)
