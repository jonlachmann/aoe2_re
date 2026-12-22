// tu_58F260.cpp: TU257 of the original link order (0x58F260-0x591BC0), high confidence; name: placeholder: tech/effect records (TB5Tech, a 0x44-byte record table) with no engine name.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_58F260.cpp, Source/sim/C_vt62B5A0.cpp; functions in address order (docs/source_layout.md).
// VC6_FLAGS: /nologo /c /Od /GX /W3
// The original compiled this object without optimisation and without /Gy (packed,
// unaligned function starts, int3 padding after the last one), so the whole file is
// built that way (Scripts/match.py reads the VC6_FLAGS line) instead of per-function
// #pragma optimize.

// ---- from Source/sim/C_cluster_58F260.cpp
// C_cluster_58F260 — a 0x44-byte record table (+0x00 records, +0x04 short
// count, +0x08 owner; loader 0x58F260). This module (0x58F260-0x5900xx) was
// built without optimisation (ebp frames, `this` spilled to the stack), so the
// TU compiles with optimisation off. Its authoritative header is
// Source/sim/C_cluster_58F260.hpp.
#include "sim/C_cluster_58F260.hpp"

// 0x58F65D — text form of 0x58F260: "%d %d" record count / entry count,
// then per entry its index, name ('_' read as ' ') and fields.
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
extern void __cdecl sub_499C40(void** dst, char* src);     // replace heap string
#ifndef MATCHED_NATIVE
extern "C" unsigned int __cdecl strlen(const char* s);
#endif

// 0x58FB0F — write the table in the 0x58F260 layout (name last, with its
// length + 1 as a short).
void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// ---- from Source/sim/C_vt62B5A0.cpp
#include "C_vt62B5A0.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "engine-late/C_objlists.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"

class TGlobal66DB74 { public: void Add_49B660(TB5Obj* o); void Remove_49BBB0(TB5Obj* o); };
extern TGlobal66DB74* g_object_manager_66db74;
extern float g_61d990;          // 0.0f
extern float g_61c584;          // x87 scale threshold
extern double g_61c690;         // tech-tree output clamp threshold
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt

// 0x59D7F0 — tail-call forwarder to 0x4AC4B0.
extern void sub_4AC4B0();

// 0x5A10E0 — thiscall wrapper around the cdecl helper at 0x55A0D0.
extern void __cdecl sub_55A0D0(int a1);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(int a1, int a2);

// 0x580B20 — the dword at +0x3F8 (argument unused).
#include "ui/C_cluster_4ED280.hpp"

#ifndef MATCHED_NATIVE
// 0x59BC60 — tribe player load constructor: base player load ctor 0x4A9FD0,
// then the tribe fields read from fd gated by the data version g_6611fc,
// a new tech tree (0x5900E6), resource tracker (0x538660), tech-link object
// (0x591BC0), the AI (0x56AC30, computer players only) and two object sets.
// Local views kept: the EH load ctor needs a polymorphic base view with a
// ctor/dtor, and every new'd member needs a C++ ctor for its EH state.
// WIP: structure, EH states and every read/store match. Remaining: after the
// 9.13 per-player loop (ebx = loop pointer) ours re-zeroes ebx (`xor ebx,ebx`,
// +2 bytes) and stores the +0x1BAE/+0x1BC2 clears from ebx; the original
// clears them with fresh `xor ecx,ecx` / `xor eax,eax`. That shifts the rest
// (scratch-register rotation in the reads that follow; the final +0xA8 load
// is scheduled earlier). Tried: block-scoped loop index, float / inline-helper
// clears, memset forms.
#include "sim/C_cluster_591BC0.hpp"
extern char g_75fc58;
#endif

#ifndef MATCHED_NATIVE
// 0x59C600 — tribe player constructor (new game): base player ctor 0x4AA600,
// cleared diplomacy/message slots, the +0x164 object (0x5DD260), the AI
// (0x56A880, computer players on the host; rand state kept around it), the
// three object lists and the +0x88 object for a full player, default stances
// to every other player, a fresh tech tree (0x59030F), tech-link object
// (0x591C10), resource tracker (0x538660), two object sets, civ bonuses and
// the tech refresh. Local views as for 0x59BC60.
extern int __cdecl rand_5FCA45();
extern void __cdecl srand_5FCA3B(int seed);
#endif

// 0x59CE70 — TRIBE_Player save: the base player save (0x4AC4E0), then the
// player fields, tech tree, resource tracker, the nine per-player
// diplomacy/message slots (text as a length byte + bytes), the claimed
// slots, the counters and the tech-link object (0x593590), and, for a
// computer player, whether an AI follows plus the AI itself (slot +0x3C).
// Sections are separated by the marker byte at 0x65CA24.
#include "ui/C_vt622368.hpp"
extern char g_65ca24;              // save section marker
#define P59CE70(o) ((char*)this + (o))
#undef P59CE70

#include "ui/C_scr_game.hpp"   // folded: T59D370Main
class T59D370Chat { public: void AddLine_422A80(int a1, char* text, int player, int a4); };
class T59D370Mouse { public: void Poll_48B5B0(); };
extern T59D370Chat* g_chat_log_664524;
extern T59D370Mouse* g_mouse_pointer_66db7c;
extern int __cdecl rand_5FCA45();
extern void __cdecl srand_5FCA3B(int seed);
extern int __cdecl sprintf_5FCE14(char* buf, const char* fmt, ...);

// 0x59DAC0 — base 0x4AB660, then map every other player's diplomacy
// 0x59D890 — load: the base player load 0x4AB2C0, the version-dependent
// stock attributes, then a new tech tree (read from fd up to version 1.03,
// else built fresh and the civ bonuses / tech links / scenario tech state
// applied), refreshed through 0x591290.
#include "sim/C_cluster_593D30.hpp"
#include "sim/C_vt62AF98.hpp"

// 0x59DB40 — load the player's objects: the master table (count, pointers,
// then each present master through 0x59DF30), the +0x88 / +0x164 helpers,
// the three object lists (+0x78/+0x7C/+0x80, sized by gaia or not) and the
// +0x1C00 set of finished buildings with a +0x1FA link. Files from version
// 10.55 carry a marker byte (g_75fc58) between the sections.
extern char g_75fc58;
#define B5_MARK(fd) if (g_6611fc >= 10.55f) sub_4BE980(fd, &g_75fc58, 1)
#undef B5_MARK

#include "engine-late/C_vt62D238.hpp"   // folded: T59DF30World, T5A02F0World, T5A2800World

class T59E910Proto {
public:
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[3];
    int name_08;                  // +0x08
    char pad_0c[0x54 - 0x0c];
    short w_54;                   // +0x54
    char pad_56[0x5a - 0x56];
    unsigned char b_5a;           // +0x5A
    unsigned char b_5b;           // +0x5B
    char pad_5c[0x180 - 0x5c];
    short w_180;                  // +0x180
    int Get_40A430();
    int Get_47ADA0();
};
#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])

// ---- command senders 0x59EF10..0x59F250: queue a world command (+0x8C +0x68).
// Local views: the player's selection getter (vtable +0xA8) and the command
// object's slot +0x18.

// 0x59ED30 — queue master object id (0x58DA50) for the selection; 0xC7 uses
// selection kind 0x15, the rest kind 4 plus the slot +0x30 hook of type 0xD4
// (leader type +0x10C == 2) or 0x76.

// 0x59F2A0 — repair command: our / allied / gaia damaged buildings (type
// 0x50), or mutually allied damaged objects of the repairable classes, with
// +0x48 < 3; the selection leader's slot +0xC8 result gets slot +0x30(this),
// then command 0x58E330.
static inline int Hurt59F2A0(TB5Obj* t) { return (float)t->proto_08->hp_2a > t->hp_30; }

// 0x5A02F0 — turn the player into a computer player: create the AI object
// (0x56A880), name it, then feed its knowledge base every visible tile
// (0x55EB20) and the objects there (0x55FF90: own type-0x19 objects; gold
// (class 0xF) within 30 and class 5 within 100 tiles of the town center
// 0x6D when there is one), add the player's own objects (+0x40) and start
// the plan (+0x3818 slot +0x30).
extern "C" int __cdecl abs(int);
extern char g_662be0[];

#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
#include "ui/C_vt6213C0.hpp"   // folded: T5A02F0Map
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710

// 0x5A0640 — AI debug status line `line` (1..6) into the matching +0x106C
// buffer: selected AI group / target / formation, gatherer split and counts,
// the 40 goal values, doctrine and rule timing. Without an AI of its own the
// player reports the world's current computer player instead.
// WIP (full size, 2160 vs 2153; lines 0 and 2..6 match): in line 1 the original
// keeps the selected group (+0x41D4) test value in edi and the view (eax) live,
// re-loading [eax+0x41D4] for NthUnit_570AA0 and re-testing edi before the
// strcpy arm; VC6 here reuses the test value (eax) for the call, which shifts
// the text/last registers (ebx/edi swapped) and the eax/ecx/edx rotation of the
// rest of line 1. Tried: named g (threads the 2nd test), volatile read, nested
// ifs, test through the +0x40E4 sub-object path, SP3 compiler: no change.
// Batch 48: a volatile read in the NthUnit_570AA0 call only (the tests stay
// plain) gives the orig's edi test value + reload (diff 242 -> 66 lines). Left:
// text/last ebx/edi swapped in the first arm, `fg = 0` stored before `push 0`
// (orig after), and the id/units/type/task slots (orig ebp = task, [0x14] type,
// [0x18] id, [0x1c] units); 48 orders of those statements and of `fg = 0`: best
// 47 vs 48 lines, no fix.
// W11: nested `if (g==0) { if (cp != -1) {...} }` without volatile: 229.
// The volatile can't stay in a MATCH body anyway; park candidate.
#include "sim/C_vt629C38.hpp"
#include "sim/C_vt629AB0.hpp"

// 0x5A0EE0 — printf-style log through the +0x1068 view (0x411630).
extern void __cdecl log_411630(void* m, const char* fmt, ...);
#ifndef MATCHED_NATIVE
extern "C" int __cdecl vsprintf_5FD11E(char* buf, const char* fmt, char* args);
typedef void (__cdecl *FnLog5A0EE0)(void* m, char* s);
#endif

// 0x5A10F0 / 0x5A1310 — allocate a 4-byte holder for a1, hand it to the
// world's +0x68 manager (58DB40 / 43D7B0) as (id_9c, holder, 1, a2, a3, a4, a5),
// then free it. 0x5A1240 is the same manager call without a holder (58D8D0).
extern void* __cdecl Calloc_5F8FF0(int count, int size);
extern void __cdecl Free_5F90B0(void* p);

// 0x5A1150 / 0x5A11B0 — seven-argument +0x1068 view forwards: 0x58DD40 with a
// fresh 4-byte holder carrying a1, then free it; and the +0x104 list entry
// 0x550600 followed by the +0x1658 object update 0x408650 when a6 > 10000.
extern void* __cdecl sub_5F8FF0(int n, int size);

// 0x5A13A0 — set up the AI of this player (only with a +0x1068 AI view):
// load the city plan (+0x1030 slot +0x40), reset the +0x1658 build lists,
// load the rule set (+0x3818, 0x56F350) from the lobby name, the scenario
// per-player name, "RandomGameSpecialized" or "RandomGame", set diplomacy
// stances (+0x1348) toward every player, the difficulty (+0x1498) and an
// optional scenario AI file. The RNG state is preserved around it.
#include "sim/C_vt6299CC.hpp"
typedef void (__cdecl* FnLog5A13A0_2)(void* m, const char* fmt);
typedef void (__cdecl* FnLog5A13A0_3)(void* m, const char* fmt, char* a);
typedef void (__cdecl* FnLog5A13A0_3i)(void* m, const char* fmt, int a);
typedef int (__cdecl* FnSpr5A13A0_3)(char* buf, const char* fmt, char* a);
typedef int (__cdecl* FnSpr5A13A0_4)(char* buf, const char* fmt, char* a, char* b);

// 0x5A1FC0 — debug dump of the player to FILE f (fprintf 0x5FD58E): id, civ /
// AI names (detail 1), score points, population, kills, resources and the
// AI tactical civilian/soldier counts.
extern "C" int __cdecl sub_5FD58E(void* f, const char* fmt, ...);
typedef int (__cdecl* Fn5A1FC0P2)(void* f, const char* fmt);
typedef int (__cdecl* Fn5A1FC0P3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn5A1FC0P3s)(void* f, const char* fmt, char* a);
typedef int (__cdecl* Fn5A1FC0P7)(void* f, const char* fmt, int a, int b, int c, int d, int e);

// 0x5A2640: rebuild the +0x248 selection-flag mask from the 40 selected units
// (+0x1A8, +0x24C non-null count); g_75FC54/g_75FC50 count/remember class-0x12 units.
extern int g_75FC50;
extern int g_75FC54;
extern int g_65ca20;              // class flag table size
extern int g_65c930[];            // per-class flag bits

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);

struct T5A2800Entry {             // 0x2C bytes
    int id_00;
    int s04, s08, s0C, s10, s14, s18, s1C, s20, s24, s28;
};

struct T5A2800Opts {
    char pad_00[0x8E0];
    short w_8E0;                  // +0x8E0
};

struct T5A2800App {
    char pad_00[0x24];
    T5A2800Opts* opts_24;         // +0x24
    char pad_28[0x1DC - 0x28];
    int mode_1DC;                 // +0x1DC
    char pad_1E0[0x11C0 - 0x1E0];
    T5A2800Entry* alt_11C0;       // +0x11C0
    int altCount_11C4;            // +0x11C4
    T5A2800Entry* list_11C8;      // +0x11C8
    int listCount_11CC;           // +0x11CC
    char pad_11D0[0x1C90 - 0x11D0];
    int f_1C90;                   // +0x1C90
};

extern T5A2800App* g_app5A2800_6645C4;
extern int g_75FC50;
extern int g_75FC54;

inline T5A2800Entry* FindEntry5A2800(T5A2800Entry* arr, int cnt, int id)
{
    if (id >= 0 && id < cnt && arr[id].id_00 == id)
        return &arr[id];
    for (int i = 0; i < cnt; i++)
        if (arr[i].id_00 == id)
            return &arr[i];
    return 0;
}

#endif

extern unsigned char g_664544;
extern void* __cdecl new_5F8F60(int size);

// 0x5A4840 — diplomacy message from player: when seq matches the slot,
// fill the slot (sender, ticks, game time, stance changes, text), bump the
// sequence and copy it into the sender's slot of player; a = 0 answers it at
// once (flag 2, local sound + screen refresh), else 0x5A4A60 with code 3.
#include "ui/C_scr_game.hpp"
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#include <math.h>

// 0x5A5340 — upgrade an object to its +0x1FA type (slot +0x5C); live
// objects (+0x3C > 0) then refresh (slot +0x74) the up to 25 objects 0x531D80
// lists and stamp +0x114 with the world time.
extern int g_75fbec[25];

#undef P59CE70
#undef B5_MARK
#undef P59E910

// 0x58F260 — read the table from fd (version-dependent fields; the name is a
// length-prefixed string). Under /Od the local stack slots follow the names:
// the inner counter must be `m` to land at [ebp-0xC].
MATCH_FUNC(0x58F260)
C_cluster_58F260* C_cluster_58F260::Load_58F260(int fd, C_cluster_58F260_Owner* owner)
{
#ifndef MATCHED_NATIVE
    short i;
    short len;
    short m;
    short n;
    owner_8 = owner;
    sub_4BE980(fd, &count_4, 2);
    if (count_4 > 0) {
        recs_0 = (C_cluster_58F260_Rec*)sub_5F8FF0(0x44, count_4);
        for (i = 0; i < count_4; i++) {
            n = 6;
            if (g_6611fc < 9.72f)
                n = 4;
            for (m = 0; m < n; m++)
                sub_4BE980(fd, &recs_0[i].attr_4[m], 2);
            for (m = 0; m < 3; m++) {
                sub_4BE980(fd, &recs_0[i].a16[m], 2);
                sub_4BE980(fd, &recs_0[i].a1c[m], 2);
                sub_4BE980(fd, &recs_0[i].a22[m], 1);
            }
            sub_4BE980(fd, &recs_0[i].w10, 2);
            if (g_6611fc >= 10.22f)
                sub_4BE980(fd, &recs_0[i].w12, 2);
            else
                recs_0[i].w12 = -1;
            if (g_6611fc >= 10.77f)
                sub_4BE980(fd, &recs_0[i].w14, 2);
            else
                recs_0[i].w14 = 0;
            sub_4BE980(fd, &recs_0[i].w30, 2);
            sub_4BE980(fd, &recs_0[i].w32, 2);
            sub_4BE980(fd, &recs_0[i].w34, 2);
            sub_4BE980(fd, &recs_0[i].w26, 2);
            sub_4BE980(fd, &recs_0[i].id_28, 2);
            sub_4BE980(fd, &recs_0[i].w2a, 2);
            sub_4BE980(fd, &recs_0[i].w2c, 2);
            sub_4BE980(fd, &recs_0[i].b2e, 1);
            sub_4BE980(fd, &recs_0[i].i38, 4);
            sub_4BE980(fd, &recs_0[i].i3c, 4);
            sub_4BE980(fd, &recs_0[i].i40, 4);
            sub_4BE980(fd, &len, 2);
            if (len > 0) {
                recs_0[i].name_0 = (char*)sub_5F8FF0(1, len);
                sub_4BE980(fd, recs_0[i].name_0, len);
            } else {
                recs_0[i].name_0 = 0;
            }
        }
    } else {
        recs_0 = 0;
        count_4 = 0;
    }
#endif
    return this;
}

#pragma function(strlen)
MATCH_FUNC(0x58F65D)
C_cluster_58F260* C_cluster_58F260::LoadText_58F65D(char* path)
{
#ifndef MATCHED_NATIVE
    // /Od stack slots follow the name hash (scratch probe), not declaration order.
    short id;
    short m;
    char name[100];
    short index;
    void* src;
    int ch;
    int chr;
    short jj;
    short total;
    int length;
    recs_0 = 0;
    src = sub_5FCE01(path, "r");
    if (src) {
        if (fscanf_5FE1FC(src, "%d %d", &count_4, &total) != -1 && count_4 > 0) {
            recs_0 = (C_cluster_58F260_Rec*)sub_5F8FF0(0x44, count_4);
            for (index = 0; index < total; index++) {
                fscanf_5FE1FC(src, "%d", &id);
                fscanf_5FE1FC(src, "%s %hd %hd %hd %hd %hd %hd %hd %hd %hd", name, &recs_0[id].w10,
                              &recs_0[id].w12, &recs_0[id].w14, &recs_0[id].w26, &recs_0[id].id_28,
                              &recs_0[id].w2a, &recs_0[id].w2c, &ch, &recs_0[id].w30);
                recs_0[id].b2e = (unsigned char)ch;
                length = strlen(name);
                for (chr = 0; chr < length; chr++) {
                    if (name[chr] == '_')
                        name[chr] = ' ';
                }
                recs_0[id].name_0 = 0;
                sub_499C40((void**)&recs_0[id].name_0, name);
                for (m = 0; m < 6; m++)
                    fscanf_5FE1FC(src, "%hd", &recs_0[id].attr_4[m]);
                for (m = 0; m < 3; m++) {
                    fscanf_5FE1FC(src, "%hd %hd %hd", &recs_0[id].a16[m], &recs_0[id].a1c[m], &jj);
                    recs_0[id].a22[m] = (unsigned char)jj;
                }
                fscanf_5FE1FC(src, "%hd %hd %d %d %d", &recs_0[id].w32, &recs_0[id].w34,
                              &recs_0[id].i38, &recs_0[id].i3c, &recs_0[id].i40);
            }
        }
        sub_5FCD00(src);
    }
#endif
    return this;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FA2F — free every record name, then the table.
MATCH_FUNC(0x58FA2F)
void C_cluster_58F260::Free_58FA2F()
{
    if (recs_0) {
        for (int i = 0; i < count_4; i++) {
            if (recs_0[i].name_0)
                sub_5F90B0(recs_0[i].name_0);
        }
        sub_5F90B0(recs_0);
        recs_0 = 0;
    }
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FAA3 — range-check record i and forward its id (+0x28, if set) to the
// owner's +0x58 sink (slot +0x08).
MATCH_FUNC(0x58FAA3)
bool C_cluster_58F260::Forward_58FAA3(short i, int a)
{
#ifndef MATCHED_NATIVE
    if (i < 0 || i > count_4)
        return false;
    if (recs_0[i].id_28 >= 0)
        owner_8->sink_58->Put_08(recs_0[i].id_28, a);
#endif
    return true;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
MATCH_FUNC(0x58FB0F)
void C_cluster_58F260::Save_58FB0F(int fd)
{
#ifndef MATCHED_NATIVE
    short m;
    short len;
    short i;
    sub_4BEBD0(fd, &count_4, 2);
    for (i = 0; i < count_4; i++) {
        if (recs_0[i].name_0)
            len = strlen(recs_0[i].name_0) + 1;
        else
            len = 0;
        for (m = 0; m < 6; m++)
            sub_4BEBD0(fd, &recs_0[i].attr_4[m], 2);
        for (m = 0; m < 3; m++) {
            sub_4BEBD0(fd, &recs_0[i].a16[m], 2);
            sub_4BEBD0(fd, &recs_0[i].a1c[m], 2);
            sub_4BEBD0(fd, &recs_0[i].a22[m], 1);
        }
        sub_4BEBD0(fd, &recs_0[i].w10, 2);
        sub_4BEBD0(fd, &recs_0[i].w12, 2);
        sub_4BEBD0(fd, &recs_0[i].w14, 2);
        sub_4BEBD0(fd, &recs_0[i].w30, 2);
        sub_4BEBD0(fd, &recs_0[i].w32, 2);
        sub_4BEBD0(fd, &recs_0[i].w34, 2);
        sub_4BEBD0(fd, &recs_0[i].w26, 2);
        sub_4BEBD0(fd, &recs_0[i].id_28, 2);
        sub_4BEBD0(fd, &recs_0[i].w2a, 2);
        sub_4BEBD0(fd, &recs_0[i].w2c, 2);
        sub_4BEBD0(fd, &recs_0[i].b2e, 1);
        sub_4BEBD0(fd, &recs_0[i].i38, 4);
        sub_4BEBD0(fd, &recs_0[i].i3c, 4);
        sub_4BEBD0(fd, &recs_0[i].i40, 4);
        sub_4BEBD0(fd, &len, 2);
        if (len > 0)
            sub_4BEBD0(fd, recs_0[i].name_0, len);
    }
#endif
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FE5A / 0x58FE93 / 0x58FECC — return record i's dword at +0x38 / +0x3C /
// +0x40; -1 when i is outside [0, count_4] (an index equal to count is valid).
MATCH_FUNC(0x58FE5A)
int C_cluster_58F260::M_58FE5A(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i38;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
MATCH_FUNC(0x58FE93)
int C_cluster_58F260::M_58FE93(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i3c;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
MATCH_FUNC(0x58FECC)
int C_cluster_58F260::M_58FECC(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i40;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FF05 — return record i's +0x2C short as int; -1 when out of range.
MATCH_FUNC(0x58FF05)
int C_cluster_58F260::M_58FF05(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].w2c;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FF3F — return record i's +0x00 name pointer; out-of-range returns the
// shared default string at 0x75FBE4 (original behaviour).
MATCH_FUNC(0x58FF3F)
char* C_cluster_58F260::GetName_58FF3F(short i)
{
    if (i < 0 || i > count_4)
        return (char*)0x75fbe4;
    return recs_0[i].name_0;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FF79 — return record i's +0x32 short; -1 when out of range.
MATCH_FUNC(0x58FF79)
short C_cluster_58F260::M_58FF79(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].w32;
}
#pragma intrinsic(strlen)

#pragma function(strlen)
// 0x58FFB4 — fill the six cost-pair out shorts from record i: each of the
// three slots with a non-zero +0x22 flag copies its +0x16 value into the even
// out pointer and, when that value is >= 0, its +0x1C value into the odd one;
// then each pair whose odd value is <= 0 resets its even value to -1. The six
// defaults are -1/0/-1/0/-1/0; a bad index leaves them at those defaults.
MATCH_FUNC(0x58FFB4)
void C_cluster_58F260::GetCosts_58FFB4(short i, short* p0, short* p1, short* p2,
                                short* p3, short* p4, short* p5)
{
    *p0 = -1;
    *p1 = 0;
    *p2 = -1;
    *p3 = 0;
    *p4 = -1;
    *p5 = 0;
    if (i < 0 || i >= count_4)
        return;
    C_cluster_58F260_Rec* rec = &recs_0[i];
    if (rec->a22[0]) {
        *p0 = rec->a16[0];
        if (*p0 >= 0)
            *p1 = rec->a1c[0];
    }
    if (rec->a22[1]) {
        *p2 = rec->a16[1];
        if (*p2 >= 0)
            *p3 = rec->a1c[1];
    }
    if (rec->a22[2]) {
        *p4 = rec->a16[2];
        if (*p4 >= 0)
            *p5 = rec->a1c[2];
    }
    if (*p1 <= 0)
        *p0 = -1;
    if (*p3 <= 0)
        *p2 = -1;
    if (*p5 <= 0)
        *p4 = -1;
}
#pragma intrinsic(strlen)

// 0x5900E6 — load ctor: read the entry count and the 0x10-byte entries
// (version-dependent: float/short +0x00, the three +0x06 slots, +0x0C);
// with a3's low byte set, restart every in-progress (status 3) entry
// through 0x5904DD, then refresh 0x591290.
MATCH_FUNC(0x5900E6)
TB5Tech* TB5Tech::Load_5900E6(int fd, C_cluster_58F260* src, TRIBE_Player* player, int flag)
{
#ifndef MATCHED_NATIVE
    short i;
    int j;
    int k;
    sub_4BE980(fd, &count_04, 2);
    src_08 = src;
    field_0c = player;
    table_00 = 0;
    if (count_04 > 0) {
        table_00 = (char*)sub_5F8FF0(0x10, count_04);
        for (i = 0; i < count_04; i++) {
            if (g_6611fc <= 7.03f)
                sub_4BE980(fd, table_00 + (i << 4), 2);
            else
                sub_4BE980(fd, table_00 + (i << 4), 4);
            sub_4BE980(fd, table_00 + (i << 4) + 4, 2);
            if (g_6611fc >= 10.09f) {
                for (j = 0; j < 3; j++)
                    sub_4BE980(fd, &((short*)(table_00 + (i << 4)))[j + 3], 2);
            } else {
                for (k = 0; k < 3; k++)
                    ((short*)(table_00 + (i << 4)))[k + 3] = 0;
            }
            if (g_6611fc >= 10.45f)
                sub_4BE980(fd, table_00 + (i << 4) + 0xc, 2);
        }
        if ((flag & 0xff) != 0) {
            for (i = 0; i < count_04; i++) {
                if (((short*)(table_00 + (i << 4)))[2] == 3) {
                    ((short*)(table_00 + (i << 4)))[2] = 1;
                    Research_5904DD(i);
                }
            }
            Sweep_591290();
        }
    }
#endif
    return this;
}

// 0x59030F — initialize the tech table: adopt the source table at +0x08, the
// world/player object at +0x0C, copy its short count, allocate count*0x10
// output entries at +0, and run the refresh 0x591290 when a3's low byte is set.
MATCH_FUNC(0x59030F)
TB5Tech* TB5Tech::Init_59030F(C_cluster_58F260* a1, TRIBE_Player* player, int a3)
{
    src_08 = a1;
    field_0c = player;
    count_04 = a1->count_4;
    if (count_04 > 0)
        table_00 = (char*)sub_5F8FF0(0x10, count_04);
    else
        table_00 = 0;
    if ((a3 & 0xff) != 0)
        Sweep_591290();
    return this;
}

// 0x590381 — release the +0x00 output table through 5F90B0 and clear it.
MATCH_FUNC(0x590381)
void TB5Tech::Free_590381()
{
    if (table_00 != 0) {
        sub_5F90B0(table_00);
        table_00 = 0;
    }
}

// 0x5903AB — return the status halfword (byte +0x04) of entry idx, or -1 when
// idx is outside [0, count_04).
MATCH_FUNC(0x5903AB)
short TB5Tech::M_5903AB(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return ((short*)(table_00 + (idx << 4)))[2];
}

// 0x5903E6 — clear entry idx's status when it is at least 1 and refresh the
// table, reporting 1; otherwise report 0.
MATCH_FUNC(0x5903E6)
char TB5Tech::ClearStatus_5903E6(short idx)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)(table_00 + (idx << 4)))[2] >= 1) {
        ((short*)(table_00 + (idx << 4)))[2] = 0;
        Sweep_591290();
        return 1;
    }
    return 0;
}

// 0x590445 — clear entry idx's status when it is at least 1, reporting 1;
// otherwise report 0 (no refresh).
MATCH_FUNC(0x590445)
char TB5Tech::ClearStatusNoSweep_590445(short idx)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)(table_00 + (idx << 4)))[2] >= 1) {
        ((short*)(table_00 + (idx << 4)))[2] = 0;
        return 1;
    }
    return 0;
}

// 0x59049C — clear every entry's status; reports 1.
MATCH_FUNC(0x59049C)
char TB5Tech::Clear_59049C()
{
    for (int i = 0; i < count_04; i++)
        ((short*)(table_00 + (i << 4)))[2] = 0;
    return 1;
}

// 0x5904DD — begin research on entry idx. Guard range; require the table
// status in (-1,3) then set it to 3; forward to the record sink
// 0x58FAA3(idx, field_0c); refresh 0x591290. For a reachable record
// (idx < src count, w30 >= 0, b2e > 0) send the 0x15 marker, read the six
// cost slots via Costs_59088F and send their amount sum as 0x63. Then per
// idx 0x65/0x66/0x67 feed the +0x1674 resource tracker with mode 0/1/2, and
// for idx in 0x65..0x68, when field_04 is set and the game byte +0x9BE is
// clear, send the four 0x5B..0x5E markers at 1000.0. Reports 1 on success.
MATCH_FUNC(0x5904DD)
char TB5Tech::Research_5904DD(short idx)
{
    int total = 0;
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)(table_00 + (idx << 4)))[2] < 3 &&
        ((short*)(table_00 + (idx << 4)))[2] > -1)
    {
        ((short*)(table_00 + (idx << 4)))[2] = 3;
        src_08->Forward_58FAA3(idx, (int)field_0c);
        Sweep_591290();
        if (idx < src_08->count_4)
        {
            if (src_08->recs_0[idx].w30 >= 0)
            {
                if (src_08->recs_0[idx].b2e > 0)
                {
                    field_0c->AddAttr_4AC310(0x15, 1.0f, 0);
                    struct T5904DDCosts { int a1, k2, k1, k0, a0, a2; };
                    T5904DDCosts c;
                    Costs_59088F(idx, (short*)&c.k0, (short*)&c.a0, (short*)&c.k1,
                                 (short*)&c.a1, (short*)&c.k2, (short*)&c.a2);
                    total = (short)c.a0 + (short)c.a1 + (short)c.a2;
                    field_0c->AddAttr_4AC310(0x63, (float)total, 0);
                }
            }
        }
        if (idx == 0x65)
            field_0c->res_1674->AddSite_5397F0(0, 0, 0, 0);
        else if (idx == 0x66)
            field_0c->res_1674->AddSite_5397F0(1, 0, 0, 0);
        else if (idx == 0x67)
            field_0c->res_1674->AddSite_5397F0(2, 0, 0, 0);
        if (idx == 0x68 || idx == 0x65 || idx == 0x66 || idx == 0x67)
        {
            if (field_0c->Get_48F970())
            {
                if (g_game_6645c4->Get9BE_4219E0() == 0)
                {
                    field_0c->AddAttr_4AC310(0 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                    field_0c->AddAttr_4AC310(1 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                    field_0c->AddAttr_4AC310(3 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                    field_0c->AddAttr_4AC310(2 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                }
            }
        }
        return 1;
    }
    return 0;
}

// 0x590793 — when entry idx has status 2 and its output float at +0x00, add v;
// then scale the record's +0x26 value by the world sound factor at
// [field_0c+0xA8]->[0x158] (only when above g_61c584) and compare
// outputFloat[idx] against slot6 + scale: 1 when it is smaller, else clear
// through Research_5904DD and report 0. Bad idx or status != 2 reports 0.
// Built without optimisation ("" off): the /Od stack slots follow the
// local names' hash buckets, and the compare's left operand loads first.
MATCH_FUNC(0x590793)
char TB5Tech::M_590793(short idx, float v)
{
    float mul;   // /Od slots follow the name hash: mul [ebp-8], x [ebp-4]
    float x;
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)(table_00 + (idx << 4)))[2] == 2)
    {
        *(float*)(table_00 + (idx << 4)) += v;
        mul = (float)src_08->recs_0[idx].w26;
        x = *(float*)(((char *)field_0c->attrs) + 0x158);
        if (x > g_61c584)
            mul *= x;
        if (!(*(float*)(table_00 + (idx << 4)) < (float)((short*)(table_00 + (idx << 4)))[6] + mul)) {
            Research_5904DD(idx);
            return 0;
        }
        return 1;
    }
    return 0;
}

// 0x59088F — the three (kind, amount) cost pairs of tech id: each flagged
// record slot gives its kind (+0x16) and, for a valid kind, its amount
// (+0x1C plus the entry's +0x06 slot) scaled by the player attribute 0x55
// (0 for ids 0x65..0x67; id 0x198 multiplies it by 0x5A5B90 clamped to
// 1..150). Pairs with no positive amount get kind -1.
MATCH_FUNC(0x59088F)
void TB5Tech::Costs_59088F(short id, short* k0, short* a0, short* k1, short* a1, short* k2, short* a2)
{
    int n;   // /Od slots follow the name hash: n -0xC, f -8, r -4
    float f;
    C_cluster_58F260_Rec* r;
    f = field_0c->attrs[0x55];
    if (id >= 0x65 && id <= 0x67)
        f = 0;
    if (id == 0x198) {
        n = field_0c->M_5A5B90();
        if (n < 1)
            n = 1;
        if (n > 0x96)
            n = 0x96;
        if (f <= g_61c584)
            f = 1.0f;
        f = n * f;
    }
    *k0 = -1;
    *a0 = 0;
    *k1 = -1;
    *a1 = 0;
    *k2 = -1;
    *a2 = 0;
    if (id < 0 || id >= count_04)
        return;
    r = &src_08->recs_0[id];
    if (r->a22[0]) {
        *k0 = r->a16[0];
        if (*k0 >= 0) {
            *a0 = r->a1c[0] + ((short*)(table_00 + (id << 4)))[3];
            if (f > g_61c584)
                *a0 = (short)(*a0 * f);
        }
    }
    if (r->a22[1]) {
        *k1 = r->a16[1];
        if (*k1 >= 0) {
            *a1 = r->a1c[1] + ((short*)(table_00 + (id << 4)))[4];
            if (f > g_61c584)
                *a1 = (short)(*a1 * f);
        }
    }
    if (r->a22[2]) {
        *k2 = r->a16[2];
        if (*k2 >= 0) {
            *a2 = r->a1c[2] + ((short*)(table_00 + (id << 4)))[5];
            if (f > g_61c584)
                *a2 = (short)(*a2 * f);
        }
    }
    if (*a0 <= 0)
        *k0 = -1;
    if (*a1 <= 0)
        *k1 = -1;
    if (*a2 <= 0)
        *k2 = -1;
}

// 0x590AFF — whether the player can afford tech id (status 1 only): each
// flagged cost (scaled as in 0x59088F) against the player attribute,
// resources 0..3 optionally minus the 0x4AEC90 / 0x4AECC0 reservations; the
// first short kind goes to *miss (-1 when the tech is unavailable).
MATCH_FUNC(0x590AFF)
int TB5Tech::CanAfford_590AFF(short id, short* miss, int sub40, int sub50)
{
    // /Od slots follow the name hash buckets (avail, n, kk, ratio, k, pr, price).
    float avail;
    int n;
    int kk;
    float ratio;
    int k;
    C_cluster_58F260_Rec* pr;
    float price;
    ratio = field_0c->attrs[0x55];
    if (id < 0 || id >= count_04) {
        if (miss)
            *miss = -1;
        return 0;
    }
    pr = &src_08->recs_0[id];
    if (id >= 0x65 && id <= 0x67)
        ratio = 0;
    if (id == 0x198) {
        n = field_0c->M_5A5B90();
        if (n < 1)
            n = 1;
        if (n > 0x96)
            n = 0x96;
        if (ratio <= g_61c584)
            ratio = 1.0f;
        ratio = n * ratio;
    }
    if (((short*)(table_00 + (id << 4)))[2] == 1) {
        for (kk = 0; kk < 3; kk++) {
            k = pr->a16[kk];
            if (k >= 0 && pr->a22[kk]) {
                price = (float)(pr->a1c[kk] + ((short*)(table_00 + (id << 4)))[kk + 3]);
                if (ratio > g_61c584)
                    price = (short)(ratio * price);
                avail = field_0c->attrs[k];
                if (k == 0 || k == 1 || k == 2 || k == 3) {
                    if (sub40)
                        avail = avail - field_0c->Get40_4AEC90(k);
                    if (sub50)
                        avail = avail - field_0c->Get50_4AECC0(k);
                }
                if (avail < price) {
                    if (miss)
                        *miss = (short)k;
                    return 0;
                }
            }
        }
        return 1;
    }
    if (miss)
        *miss = -1;
    return 0;
}

// 0x590D26 — apply the three research slots of record a1: for each flag byte,
// when the record's +0x16 slot equals a2, write a3 (or a3 minus the +0x1C
// slot when a4's low byte is zero) into the output table entry's short slots
// +6/+8/+10, then return. The outer success-first `if` with an explicit
// trailing `continue` reproduces the original's far continue-merge block
// (0xC4 -> jmp 0x42), placed after the store-return merge.
MATCH_FUNC(0x590D26)
void TB5Tech::M_590D26(short a1, short a2, short a3, int a4)
{
    if (a1 < 0 || a1 >= count_04)
        return;
    C_cluster_58F260_Rec* rec = &src_08->recs_0[a1];
    for (int i = 0; i < 3; i++)
    {
        if (rec->a22[i] && rec->a16[i] == a2)
        {
            if ((a4 & 0xff) != 0)
                ((short*)(table_00 + (a1 << 4)))[i + 3] = a3;
            else
                ((short*)(table_00 + (a1 << 4)))[i + 3] = a3 - rec->a1c[i];
            return;
        }
        continue;
    }
}

// 0x590DF5 — set the research output entry slot at +0xC for index a1: when the
// a3 low byte is set write a2, else write a2 minus the record's +0x26 short.
MATCH_FUNC(0x590DF5)
void TB5Tech::M_590DF5(short a1, short a2, int a3)
{
    if (a1 < 0 || a1 >= count_04)
        return;
    C_cluster_58F260_Rec* rec = &src_08->recs_0[a1];
    if ((a3 & 0xff) != 0)
        ((short*)(table_00 + (a1 << 4)))[6] = a2;
    else
        ((short*)(table_00 + (a1 << 4)))[6] = a2 - rec->w26;
}

// 0x590E73 — start researching tech id: civ filter (+0x30 vs civ, -1 = any),
// then 0x590AFF; with pay set, deduct each scaled cost from its resource
// (a shortfall is taken from resource 3 and the resource zeroed) and mark the
// entry in progress (2). *miss gets the missing kind, -1 when unavailable.
MATCH_FUNC(0x590E73)
char TB5Tech::Start_590E73(short id, int pay, short* miss, int civ)
{
    // /Od slots follow the name hash buckets (n, kk, ratio, k, pr, price).
    int n;
    int kk;
    float ratio;
    int k;
    C_cluster_58F260_Rec* pr;
    float price;
    ratio = field_0c->attrs[0x55];
    if (id < 0 || id >= count_04) {
        if (miss)
            *miss = -1;
        return 0;
    }
    pr = &src_08->recs_0[id];
    if (civ > -1 && pr->w30 > -1 && pr->w30 != civ)
        return 0;
    if (id >= 0x65 && id <= 0x67)
        ratio = 0;
    if (id == 0x198) {
        n = field_0c->M_5A5B90();
        if (n < 1)
            n = 1;
        if (n > 0x96)
            n = 0x96;
        if (ratio <= g_61c584)
            ratio = 1.0f;
        ratio = n * ratio;
    }
    if (CanAfford_590AFF(id, miss, 0, 0)) {
        if ((pay & 0xff) != 0) {
            for (kk = 0; kk < 3; kk++) {
                k = pr->a16[kk];
                if (k >= 0 && pr->a22[kk]) {
                    price = (float)(pr->a1c[kk] + ((short*)(table_00 + (id << 4)))[kk + 3]);
                    if (ratio > g_61c584)
                        price = (short)(ratio * price);
                    if (field_0c->attrs[k] < price) {
                        field_0c->attrs[3] = field_0c->attrs[3] - (price - field_0c->attrs[k]);
                        field_0c->attrs[k] = 0;
                    } else {
                        field_0c->attrs[k] = field_0c->attrs[k] - price;
                    }
                }
            }
            ((short*)(table_00 + (id << 4)))[2] = 2;
        }
        return 1;
    }
    if (miss)
        *miss = -1;
    return 0;
}

// 0x5910EE — cancel the in-progress (2) tech id: with refund set, give the
// scaled costs back; status 1, progress 0. Reports 1, else 0.
MATCH_FUNC(0x5910EE)
char TB5Tech::Refund_5910EE(short id, int refund)
{
    short kk;
    float ratio;
    C_cluster_58F260_Rec* pr;
    float price;
    if (id < 0 || id >= count_04)
        return 0;
    pr = &src_08->recs_0[id];
    ratio = field_0c->attrs[0x55];
    if (id >= 0x65 && id <= 0x67)
        ratio = 0;
    if (((short*)(table_00 + (id << 4)))[2] == 2) {
        if ((refund & 0xff) != 0) {
            for (kk = 0; kk < 3; kk++) {
                if (pr->a16[kk] >= 0 && pr->a22[kk]) {
                    price = (float)(pr->a1c[kk] + ((short*)(table_00 + (id << 4)))[kk + 3]);
                    if (ratio > g_61c584)
                        price = (short)(ratio * price);
                    field_0c->attrs[pr->a16[kk]] = price + field_0c->attrs[pr->a16[kk]];
                }
            }
        }
        ((short*)(table_00 + (id << 4)))[2] = 1;
        *(int*)(table_00 + (id << 4)) = 0;
        return 1;
    }
    return 0;
}

// 0x591290 — research progress sweep over the entry table (repeated while
// `flag` is set): available entries (status 0/1) are rejected (-1) when their
// civ (+0x12) doesn't match [field_0c+0x155] or 0x5BB100 is live without
// +0x14, and entry 0x198 when 0x5BB150 or 0x5BB140 is live; otherwise count
// them, count the prerequisite slots (+0x04) whose entry is researched
// (status 3): too few drop the status to 0, else when w26 + slot3 exceeds the
// entry float the status becomes at least 1, otherwise research completes
// (0x5904DD). Status 2 entries count too. With none counted, the player
// attribute 0x27 resets to 1.0 when it equals g_61c690. Reports 1.
// Built without optimisation: /Od stack slots follow the local names' hash
// buckets (file, id, kk, num, cnt2, total, flag).
MATCH_FUNC(0x591290)
char TB5Tech::Sweep_591290()
{
    C_cluster_58F260_Rec* file;
    short id;
    short kk;
    unsigned char num;
    short cnt2;
    short total;
    unsigned char flag;
    total = 0;
    file = src_08->recs_0;
    do {
        flag = 0;
        for (id = 0; id < count_04; id++) {
            if (((short*)(table_00 + (id << 4)))[2] < 2 && ((short*)(table_00 + (id << 4)))[2] > -1) {
                if (file[id].w12 > 0 && (file[id].w12 != ((unsigned char*)field_0c)[0x155]
                                         || (g_game_6645c4->Get_5BB100() && file[id].w14 == 0))) {
                    ((short*)(table_00 + (id << 4)))[2] = -1;
                    continue;
                }
                if (id == 0x198 && (g_game_6645c4->Get_5BB150() || g_game_6645c4->Get_5BB140())) {
                    ((short*)(table_00 + (id << 4)))[2] = -1;
                    continue;
                }
                total++;
                num = 0;
                cnt2 = 0;
                for (kk = 0; kk < 6; kk++) {
                    if (file[id].attr_4[kk] >= 0) {
                        cnt2++;
                        if (((short*)(table_00 + (file[id].attr_4[kk] << 4)))[2] == 3)
                            num++;
                    }
                }
                if (num >= file[id].w10) {
                    if ((float)(file[id].w26 + ((short*)(table_00 + (id << 4)))[6]) <= *(float*)(table_00 + (id << 4))) {
                        Research_5904DD(id);
                        total--;
                    } else {
                        if (((short*)(table_00 + (id << 4)))[2] < 1)
                            ((short*)(table_00 + (id << 4)))[2] = 1;
                    }
                } else {
                    if (((short*)(table_00 + (id << 4)))[2] > 0)
                        ((short*)(table_00 + (id << 4)))[2] = 0;
                }
            } else {
                if (((short*)(table_00 + (id << 4)))[2] == 2)
                    total++;
            }
        }
    } while (flag);
    if (total == 0) {
        if (field_0c->attrs[0x27] == g_61c690)
            field_0c->attrs[0x27] = 1.0f;
    }
    return 1;
}

// 0x591594 — write the entry table (count, then per entry the float,
// status, the three +0x06 slots and +0x0C).
MATCH_FUNC(0x591594)
void TB5Tech::Save_591594(int fd)
{
    short i;
    int j;
    sub_4BEBD0(fd, &count_04, 2);
    for (i = 0; i < count_04; i++) {
        sub_4BEBD0(fd, table_00 + (i << 4), 4);
        sub_4BEBD0(fd, table_00 + (i << 4) + 4, 2);
        for (j = 0; j < 3; j++)
            sub_4BEBD0(fd, &((short*)(table_00 + (i << 4)))[j + 3], 2);
        sub_4BEBD0(fd, table_00 + (i << 4) + 0xc, 2);
    }
}

// 0x59167D — research percentage of idx: in progress (2) = progress * 100 /
// (w26 + slot3) when positive, researched (3) = 100, else 0.
MATCH_FUNC(0x59167D)
short TB5Tech::Pct_59167D(short idx)
{
    short r;
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)(table_00 + (idx << 4)))[2] == 2
        && src_08->recs_0[idx].w26 + ((short*)(table_00 + (idx << 4)))[6] > 0)
        r = (short)(*(float*)(table_00 + (idx << 4)) * 100.0f
                    / (src_08->recs_0[idx].w26 + ((short*)(table_00 + (idx << 4)))[6]));
    else if (((short*)(table_00 + (idx << 4)))[2] == 3)
        r = 100;
    else
        r = 0;
    return r;
}

// 0x591761 / 0x59179E / 0x5917DC / 0x59181A — return record idx's +0x00 name
// pointer / +0x32 short / +0x34 short / +0x2E byte; out-of-range reports the
// default 0x75FBE8 / -1 / -1 / 0.
MATCH_FUNC(0x591761)
char* TB5Tech::Name_591761(short idx)
{
    if (idx < 0 || idx >= count_04)
        return (char*)0x75fbe8;
    return src_08->recs_0[idx].name_0;
}

MATCH_FUNC(0x59179E)
short TB5Tech::M_59179E(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->recs_0[idx].w32;
}

MATCH_FUNC(0x5917DC)
short TB5Tech::M_5917DC(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->recs_0[idx].w34;
}

MATCH_FUNC(0x59181A)
char TB5Tech::M_59181A(short idx)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    return src_08->recs_0[idx].b2e;
}

// 0x591855 — grant tech idx with its prerequisites: recurse into every
// prerequisite slot (+0x04) that is available but not researched, then
// complete idx (0x5904DD).
MATCH_FUNC(0x591855)
void TB5Tech::Grant_591855(short idx)
{
    int j;
    int p;
    if (idx < 0 || idx >= count_04)
        return;
    for (j = 0; j < 6; j++) {
        p = src_08->recs_0[idx].attr_4[j];
        if (p >= 0 && ((short*)(table_00 + (p << 4)))[2] < 3 && ((short*)(table_00 + (p << 4)))[2] >= 0)
            Grant_591855((short)p);
    }
    Research_5904DD(idx);
}

// 0x5918FC — complete tech a, then grant every tech (but 0x198) that lists a
// as a prerequisite. Reports 1, 0 for a bad index.
MATCH_FUNC(0x5918FC)
char TB5Tech::Complete_5918FC(short a)
{
    int j;
    int i;
    if (a < 0 || a >= count_04)
        return 0;
    Research_5904DD(a);
    for (i = 0; i < count_04; i++) {
        for (j = 0; j < 6; j++) {
            if (src_08->recs_0[i].attr_4[j] == a && i != 0x198)
                Grant_591855((short)i);
        }
    }
    return 1;
}

// 0x5919A5 — clear (to -1) every table status slot differing from 3 for a1<0
// entries; for a valid index clear only when the status is not 3.
MATCH_FUNC(0x5919A5)
void TB5Tech::M_5919A5(short a1)
{
    if (a1 < 0)
    {
        for (int i = 0; i < count_04; i++)
            if (((short*)(table_00 + (i << 4)))[2] != 3)
                ((short*)(table_00 + (i << 4)))[2] = -1;
    }
    else if (a1 < count_04 && ((short*)(table_00 + (a1 << 4)))[2] != 3)
    {
        ((short*)(table_00 + (a1 << 4)))[2] = -1;
    }
}

// 0x591A3D — clear (to 0) every table status slot equal to -1 for a1<0 entries;
// for a valid index clear only when the status is -1.
MATCH_FUNC(0x591A3D)
void TB5Tech::M_591A3D(short a1)
{
    if (a1 < 0)
    {
        for (int i = 0; i < count_04; i++)
            if (((short*)(table_00 + (i << 4)))[2] == -1)
                ((short*)(table_00 + (i << 4)))[2] = 0;
    }
    else if (a1 < count_04 && ((short*)(table_00 + (a1 << 4)))[2] == -1)
    {
        ((short*)(table_00 + (a1 << 4)))[2] = 0;
    }
}

// 0x591AD5 / 0x591B0E / 0x591B47 / 0x591B80 — forward a valid entry index to
// the four source-table helpers (this = src_08), reporting -1 for an index
// outside [0, count_04).
MATCH_FUNC(0x591AD5)
int TB5Tech::M_591AD5(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FE5A(idx);
}

MATCH_FUNC(0x591B0E)
int TB5Tech::M_591B0E(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FE93(idx);
}

MATCH_FUNC(0x591B47)
int TB5Tech::M_591B47(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FECC(idx);
}

MATCH_FUNC(0x591B80)
int TB5Tech::M_591B80(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FF05(idx);
}
