// tribetacticalaimodule_580B60.cpp: TU238 of the original link order (0x580B60-0x583FA0), low confidence; name: inferred: 33 of 35 functions are TribeTacticalAIModule; TU236 holds more of the class.
// Classes: nv:0x582B90
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_580060.cpp, Source/sim/C_vt629C5C.cpp, Source/sim/C_vt629E10.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_cluster_580060.cpp
// C_cluster_580060 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include <stdlib.h>
#include "C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
typedef void (__cdecl *Log0Fn_629C5C)(void*, const char*);

// The influence grid (C_vt620BF8) painted by 0x580290.
class T580290Map {
public:
    int FillRect_473710(int x1, int y1, int x2, int y2, unsigned char value);
    int Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount);
};

// A player of the world (the AI's info +0xF0 is one): slot +0x1C ally test,
// +0x4C message.
#include "ui/C_vt622368.hpp"   // folded: T580BF0Player

// The player's retasker (+0x5278) seen through its vtable: slot +0x188.
class T580E70Retask {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8(); virtual void v0FC();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12C(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C();
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14C(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C();
    virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16C(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17C();
    virtual void v180(); virtual void v184();
    virtual void Send_188(int id, int target, int a, float x, float y); // +0x188
};

// 0x5812A0 — this unused (called from 0x43F532): o is usable when its type
// (+0x08) has no +0x1B1 flag and slot +0x118 is at least 0.81.
struct T5812A0Type { char pad_00[0x1b1]; char f1b1; };

// 0x581340 — form new groups (type 100 from 0x57E4E0's candidates at sn[227]%,
// type 102 from 0x57F0E0's at sn[228]%): split list +0xCB8 with the grouping
// helper (0x43F460, radius sn[230]) and fill one numbered group per split.
#include "game/C_cluster_43EB70.hpp"
extern T43EB70 g_665660;
extern int g_6670ac_581340;
extern unsigned int g_629d04_581340;

// 0x5815E0 — respond to an attack on unit `id` by `target`: collect nearby
// defenders (candidate list +0x118, then list +0xF8), estimate the fight with
// world +0x1E4 (0x440760) and either send everyone at the attacker or (mode 1)
// counter-attack, sending ranged/class-4 units to the nearest type-0x6D site.
static inline RGE_Game_World* W5815E0() { return g_game_6645c4->world_41C; }

// 0x582100 — free every node of the +0xF30 list (sentinel embedded in the
// module; links +0x11C / +0x120).
extern void __cdecl sub_5F90B0(void* p);

// 0x582160 — tracked record i is idle (+0x04 0/-1), its unit's action target
// is not a dead (state 2) class-0x30 object, the unit is not in list +0xCC8,
// and it is within 10 tiles of target.
#include "ui/C_vt621200.hpp"   // folded: T582160Type, T582250Type

// 0x582250 — time-sliced retargeting pass (start, budget; 0 = out of time):
// phase 2 walks the unit groups (+0xA1C) of type 0x64 near the town center
// (0x6D) and moves each to the site map's (+0x1658) better target; phase 1
// retargets ungrouped candidates (+0x118); phase 3 the +0xF8 units when
// nothing was retargeted. +0x1084 phase, +0x1088 resume index.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0

static inline void SetTarget_582250(T629C5CGroup* g, float x, float y, float z)
{
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}
// Matched by an `id` local for the GetObject_5EA420(g->f_fc) argument (fixes
// the eax/ecx/edx rotation) and reading the phase-1/3 loop bounds through an
// inline count helper: through a pointer VC6 no longer hoists the count load
// above the idx_1088 store.
static inline int Cnt_582250(T629C5CList* l) { return l->count; }

// Unit view for 0x582730: current action list (+0x130), slots +0x128 range
// and +0x1BC attack test.
struct T582730Cur { int vtbl; short kind_4; };
class T582730Acts { public: T582730Cur* Cur_406170(); };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T582730Unit {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8();
    virtual char Hostile_0FC(void* info); // +0x0FC
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124();
    virtual float Range_128();    // +0x128
    virtual void v12C(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C(); virtual void v140(); virtual void v144(); virtual void v148();
    virtual void v14C(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C(); virtual void v160(); virtual void v164(); virtual void v168();
    virtual void v16C(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17C(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18C(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19C(); virtual void v1A0(); virtual void v1A4(); virtual void v1A8();
    virtual void v1AC(); virtual void v1B0(); virtual void v1B4(); virtual void v1B8();
    virtual int Attack_1BC(int target, float range, int a, int b, int c, int d); // +0x1BC
    T629C5CAction* Get_52BDA0();
    int id_04;                    // +0x04
    RGE_Master_Static_Object* type_08;         // +0x08
    class RGE_Player* owner_0c; // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
    char pad_49[0x130 - 0x49];
    T582730Acts* acts_130;        // +0x130
    float Dist_52B460(void* o);
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt627094.hpp"   // folded: T582730Obj

// Garrison building view for 0x5836B0: type hit points (+0x2A) and capacity
// (+0x30), garrison list (+0x24), hit points (+0x30), slot +0x128 range.
#include "types/game/T5836B0Units.h"
class T5836B0Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8(); virtual void v0FC();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124();
    virtual float Range_128();    // +0x128
    float Dist_52B460(void* o);
    int id_04;                    // +0x04
    RGE_Master_Static_Object* type_08;         // +0x08
    char pad_0c[0x24 - 0x0c];
    T5836B0Units* units_24;       // +0x24
    char pad_28[0x30 - 0x28];
    float hp_30;                  // +0x30
};

// 0x583930 — for each of the player's buildings (+0x1990) that is alive
// (state <= 2), holds units (+0x24 list) and is not busy (slot +0x104):
// when no live enemy (+0x36D8) it can see (slot +0xFC; 0x80 only for types
// with +0x6D) is within its range (slot +0x128, below 1 the type's +0x2C),
// order the player's own garrisoned units (not class 0x3B, +0x180 <= 0) out
// through the world's +0x68 commander (0x58E5E0).
// Matched by reading each list id into a local before the world lookup
// (the original evaluates the id first; fixed registers and frame slots too).
#ifndef MATCHED_NATIVE
class T583930Obj;
#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units
class T583930Obj {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8(); virtual void m_CC(); virtual void m_D0(); virtual void m_D4(); virtual void m_D8(); virtual void m_DC();
    virtual void m_E0(); virtual void m_E4(); virtual void m_E8(); virtual void m_EC(); virtual void m_F0(); virtual void m_F4(); virtual void m_F8();
    virtual char Sees_FC(void* info);       // +0xFC
    virtual void m_100();
    virtual char Busy_104();                // +0x104
    virtual void m_108(); virtual void m_10C(); virtual void m_110(); virtual void m_114(); virtual void m_118(); virtual void m_11C(); virtual void m_120(); virtual void m_124();
    virtual float Range_128();              // +0x128
    float Dist_52B460(T583930Obj* o);
    int id_04;                    // +0x04
    RGE_Master_Static_Object* type_08;         // +0x08
    RGE_Player* owner_0c;        // +0x0C
    char pad_10[0x24 - 0x10];
    T49AD80List* units_24;       // +0x24
    char pad_28[0x48 - 0x28];
    unsigned char state_48;       // +0x48
    char pad_49[0x180 - 0x49];
    int f180;                     // +0x180
};
class T583930Cmd { public: void Order_58E5E0(T583930Obj** objs, int n, float x, float y, int kind, int target); };
struct T583930InfoW { char pad_00[0x8c]; RGE_Game_World* world_8c; char pad_90[0x9c - 0x90]; int id_9c; };
#endif

// 0x583DD0 — at most every 3 s: scatter list +0x148 (8 tiles) away from a
// class-0x2D object id, list +0x118 (4 tiles) from anything else.
// Matched by re-reading the class field in each select (a shared `c` local
// let VC6 thread the second `c == 0x2d` test into the first) and reading the
// 3/4/8 ranges from their rdata globals.
extern float g_629d80;    // 3.0f
extern float g_629d84;    // 4.0f
extern float g_629d88;    // 8.0f

// ---- from Source/sim/C_vt629C5C.cpp
// TribeTacticalAIModule — tactical AI module (vtable 0x629C5C). Methods in address order;
// the unit-group class itself lives in sim/C_vt629C38.cpp.
#include "Function.hpp"
#include "matched_mem.h"
#include <math.h>
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"

extern unsigned int g_629bb8[32];   // 0x629BB8 single-bit masks

// 0x571760 — default constructor of the tactical AI module (vtable 0x629C5C,
// base AI module 0x4119E0): empty id lists, the group ring and +0xF30 node
// sentinels, zeroed state, -1 strategic numbers and records. One-function
// ctor view with the 0x571B70 layout.
// WIP (full size): the original's unwind map has 18 states (base, 11 lists,
// group, +C98..+CC8, +1054): a dead call in the list ctor reproduces them and
// their scheduler-window markers (W5-11: 31 -> 19 diff lines; ea0..ea8 now in
// place). Left: `or ecx,-1; lea edx,[ebx+0xF30]` one store before +0xD08
// (orig after), the strcpy setup before the node's +0x00 store (orig after
// +0x118), and at the end ours pops edi early and puts +0x1058/+0x1068 before
// the +0x104C/+0x1050 edx stores (sched: edx stores lack the ebp->pop edge).
#ifndef MATCHED_NATIVE
#include <string.h>
extern char g_659c64[];
class B_571760 {                     // AI module base: ctor 0x4119E0, dtor 0x411A30
public:
    B_571760(int a, int b);
    ~B_571760();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct L_571760 : T629C5CList {      // id list, dtor 0x40B4C0
    L_571760() { if (0) sub_5F90B0(0); data = 0; count = 0; limit = 0; cap = 0; }
    ~L_571760();
};
class G_571760 {                     // unit group (TacticalAIGroup): ctor 0x56F9C0, dtor 0x56FAF0
public:
    G_571760();
    ~G_571760();
    char pad_00[0x38];
    G_571760* next_38;
    G_571760* prev_3c;
    char pad_40[0x258 - 0x40];
};
struct V3_571760 {
    float x, z, y;
    V3_571760() { x = 0; z = 0; y = 0; }
};
struct N_571760 {                    // 0x124-byte +0xF30 list node
    int f0, f4, f8, fc, f10, f14;
    char name_18[0x100];
    int f118;
    N_571760* next_11c;
    N_571760* prev_120;
    N_571760()
    {
        f0 = 0;
        f4 = -1;
        f8 = 0;
        fc = 0;
        f10 = 0;
        f14 = -1;
        f118 = 0;
        next_11c = this;
        prev_120 = this;
        strcpy(name_18, g_659c64);
        f118 = 0;
    }
};
class T_571760 : public B_571760 {
public:
    T_571760(int a, int b);
    int f0f0;                   // +F0
    int f0f4;                   // +F4
    L_571760 list_f8;           // +F8
    L_571760 list_108;          // +108
    L_571760 list_118;          // +118
    L_571760 list_128;          // +128
    L_571760 list_138;          // +138
    L_571760 list_148;          // +148
    L_571760 list_158;          // +158
    L_571760 list_168;          // +168
    L_571760 list_178;          // +178
    L_571760 list_188;          // +188
    L_571760 list_198;          // +198
    int sn_1a8[0xef];           // +1A8
    T629C5CRec recs_564[50];    // +564
    int recCount_a14;           // +A14
    int fa18;                   // +A18
    G_571760 groups_a1c;        // +A1C
    int next_group_id_c74;      // +C74
    int group_count_c78;        // +C78
    int fc7c;                   // +C7C
    int fc80;                   // +C80
    int fc84, fc88, fc8c, fc90, fc94; // +C84
    L_571760 list_c98;          // +C98
    L_571760 list_ca8;          // +CA8
    L_571760 list_cb8;          // +CB8
    L_571760 list_cc8;          // +CC8
    int fcd8[4];                // +CD8
    int fce8[4];                // +CE8
    int fcf8[4];                // +CF8
    int fd08;                   // +D08
    int step_d0c;               // +D0C
    int fd10[4];                // +D10
    int fd20[4];                // +D20
    int fd30;                   // +D30
    int fd34;                   // +D34
    int fd38[0x5a];             // +D38 (+E44 cleared)
    int fea0, fea4, fea8;       // +EA0
    int feac, feb0, feb4, feb8, febc, fec0, fec4, fec8, fecc; // +EAC
    int fed0[11];               // +ED0 (+EF8 cleared)
    int fefc[9];                // +EFC
    struct Q_571760 { int a, b, c, d; Q_571760() { a = -1; b = -1; c = 0; d = 0; } } ff20; // +F20
    N_571760 nodes_f30;         // +F30
    L_571760 list_1054;         // +1054
    L_571760 list_1064;         // +1064
    int f1074;                  // +1074
    V3_571760 pos_1078;         // +1078
    int f1084, f1088, f108c;    // +1084
    int f1090, f1094;           // +1090
    int f1098, f109c;           // +1098
};
#endif

class Td573360 {
public:
    void Other_573360();
};

// 0x571B70 — load constructor of the tactical AI module (vtable 0x629C5C,
// base AI module 0x4119E0): builds the id lists, the group ring sentinel
// (+0xA1C) and the +0xF30 node sentinel, then reads the saved state from fd,
// gated on the data file version g_6611fc. One-function ctor view (match.py
// needs the address in the class name); offsets as in TribeTacticalAIModule.
// WIP (39 bytes, all in the member-init prologue): the original hoists
// `or ecx,-1; lea edx,[ebx+0xF30]` right after the +0xD08 store (ours after
// +0xD30 / +0xD34), and schedules the inline strcpy setup (`mov edi,0x659C64;
// xor eax,eax`) after the node's +0x118 store (ours before its +0x00 store).
// Tried: node ctor statement orders (15), SetName helper, structs with inline
// ctors over +0xD08/+0xD30/+0xEA0/+0xEAC/+0xD30..+0xF2C (only +0xF20 helped).
// (close2) alias log (c2.py raw alog): +0xD08..+0xD34 sit at the boundary of
// this's 31 tracked locations (bit 31 = chained). Taking one later this-store
// off the list (a pointer local for +0x1090) fixes +0xD30, two (+0x1090 and
// +0x1094) fix +0xD0C but move `or ecx,-1` above +0xD08 (pos_1078 through an
// inline Zero() takes three off). The original seems to want +0xD08 chained
// and +0xD0C not, which no count gives here; the node strcpy setup is unchanged.
#ifndef MATCHED_NATIVE
#include <string.h>
extern float g_6611fc;
class B_571B70 {                     // AI module base: ctor 0x4119E0, dtor 0x411A30
public:
    B_571B70(int a4, int player);
    ~B_571B70();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct L_571B70 : T629C5CList {      // id list, dtor 0x40B4C0
    L_571B70() { data = 0; count = 0; limit = 0; cap = 0; }
    ~L_571B70();
};
class G_571B70 {                     // unit group (TacticalAIGroup): ctor 0x56F9C0, dtor 0x56FAF0
public:
    G_571B70();
    ~G_571B70();
    void Load_56FB00(int fd);
    char pad_00[0x38];
    G_571B70* next_38;
    G_571B70* prev_3c;
    char pad_40[0x258 - 0x40];
};
struct V3_571B70 {
    float x, z, y;
    V3_571B70() { x = 0; z = 0; y = 0; }
};
struct N_571B70 {                    // 0x124-byte +0xF30 list node
    int f0, f4, f8, fc, f10, f14;
    char name_18[0x100];
    int f118;
    N_571B70* next_11c;
    N_571B70* prev_120;
    N_571B70()
    {
        f0 = 0;
        f4 = -1;
        f8 = 0;
        fc = 0;
        f10 = 0;
        f14 = -1;
        f118 = 0;
        next_11c = this;
        prev_120 = this;
        strcpy(name_18, g_659c64);
        f118 = 0;
    }
};
class T_571B70 : public B_571B70 {
public:
    T_571B70(int player, int fd);
    G_571B70* NewGroup_57FC20(int numbered);
    int f0f0;                   // +F0
    int f0f4;                   // +F4
    L_571B70 list_f8;           // +F8
    L_571B70 list_108;          // +108
    L_571B70 list_118;          // +118
    L_571B70 list_128;          // +128
    L_571B70 list_138;          // +138
    L_571B70 list_148;          // +148
    L_571B70 list_158;          // +158
    L_571B70 list_168;          // +168
    L_571B70 list_178;          // +178
    L_571B70 list_188;          // +188
    L_571B70 list_198;          // +198
    int sn_1a8[0xef];           // +1A8
    T629C5CRec recs_564[50];    // +564
    int recCount_a14;           // +A14
    int fa18;                   // +A18
    G_571B70 groups_a1c;        // +A1C
    int next_group_id_c74;      // +C74
    int group_count_c78;        // +C78
    int fc7c;                   // +C7C
    int fc80;                   // +C80
    int fc84, fc88, fc8c, fc90, fc94; // +C84
    L_571B70 list_c98;          // +C98
    L_571B70 list_ca8;          // +CA8
    L_571B70 list_cb8;          // +CB8
    L_571B70 list_cc8;          // +CC8
    int fcd8[4];                // +CD8
    int fce8[4];                // +CE8
    int fcf8[4];                // +CF8
    int fd08;                   // +D08
    int step_d0c;               // +D0C
    int fd10[4];                // +D10
    int fd20[4];                // +D20
    int fd30;                   // +D30
    int fd34;                   // +D34
    int fd38[0x5a];             // +D38 (+E44 cleared again)
    int fea0, fea4, fea8;       // +EA0
    int feac, feb0, feb4, feb8, febc, fec0, fec4, fec8, fecc; // +EAC
    int fed0[11];               // +ED0 (+EF8 cleared again)
    int fefc[9];                // +EFC
    struct Q_571B70 { int a, b, c, d; Q_571B70() { a = -1; b = -1; c = 0; d = 0; } } ff20; // +F20
    N_571B70 nodes_f30;         // +F30
    L_571B70 list_1054;         // +1054
    L_571B70 list_1064;         // +1064
    int f1074;                  // +1074
    V3_571B70 pos_1078;         // +1078
    int f1084, f1088, f108c;    // +1084
    int f1090, f1094;           // +1090
    int f1098, f109c;           // +1098
};
#endif

// 0x573360 — destructor of the tactical AI module: disband every group
// (0x57FD30), free the +0xF30 nodes (0x582100); the member lists free
// themselves (inline dtor; past the inline budget VC6 calls the out-of-line
// copy 0x40B4C0), the group sentinel via 0x56FAF0, the base via 0x411A30.
// One-function dtor view (match.py needs the address in the class name).
#ifndef MATCHED_NATIVE
class B_573360 {                     // AI module base: dtor 0x411A30
public:
    ~B_573360();
    virtual void v00();
    char pad_04[0xf0 - 4];
};
struct LD573360 : T629C5CList {      // id list, inline dtor (out-of-line copy 0x40B4C0)
    ~LD573360()
    {
        if (data) {
            sub_5F90B0(data);
            data = 0;
        }
        count = 0;
        limit = 0;
        cap = 0;
    }
};
struct LO573360 : T629C5CList {      // the same list where VC6 called the out-of-line copy
    ~LO573360();                     // 0x40B4C0
};
class G_573360 {                     // unit group (TacticalAIGroup), dtor 0x56FAF0
public:
    ~G_573360();
    char pad_00[0x258];
};
class T_573360 : public B_573360 {
public:
    ~T_573360();
    int DisbandType_57FD30(int type);
    void FreeNodes_582100();
    int f0f0;                   // +F0
    int f0f4;                   // +F4
    LO573360 list_f8;           // +F8
    LO573360 list_108;          // +108
    LO573360 list_118;          // +118
    LO573360 list_128;          // +128
    LD573360 list_138;          // +138
    LD573360 list_148;          // +148
    LD573360 list_158;          // +158
    LD573360 list_168;          // +168
    LD573360 list_178;          // +178
    LD573360 list_188;          // +188
    LD573360 list_198;          // +198
    char pad_1a8[0xa1c - 0x1a8];
    G_573360 groups_a1c;        // +A1C
    char pad_c74[0xc98 - 0xc74];
    LD573360 list_c98;          // +C98
    LD573360 list_ca8;          // +CA8
    LD573360 list_cb8;          // +CB8
    LD573360 list_cc8;          // +CC8
    char pad_cd8[0x1054 - 0xcd8];
    LD573360 list_1054;         // +1054
    LD573360 list_1064;         // +1064
    char pad_1074[0x10a0 - 0x1074];
};
#endif

// 0x573CC0 — every 10 s: drop dead entries from +0x1054 and flag +0x1074
// when one is near a 0x6D target; then update every group.
// The world getter is an inline call (fixes the GetObject_5EA420 load order).
static inline RGE_Game_World* W573CC0() { return g_game_6645c4->world_41C; }

// 0x574CA0 — per-tick AI state machine (step +0xD0C, 20 states) run under a
// time slice; same object as S576120 below (0x576120 is state 2). Caller
// 0x573C78 (vt 0x629C5C class). Inline vector At(k - 1) with k = i + 1
// reproduces the original i/i+1 induction pair; the ternary grow shape and
// At returning by value are what make the global register split match.
// WIP: 1983/1983 bytes, one SIB byte off: inline At's data[i] read gives
// [edx+ecx] where the original has [ecx+edx] (0x574F98, case 11 loop).

#include "app/C_vt61D5A8.hpp"   // folded: S574CA0Game, T410BA0
#include "ui/C_vt621200.hpp"   // folded: T575660Type, S574CA0Type
struct S574CA0Obj {
    char pad_00[4];
    int id_4;
    RGE_Master_Static_Object* type_8;
    char pad_0c[0x38 - 0x0c];
    float x_38;
    float y_3c;
    char pad_40[0x48 - 0x40];
    char state_48;
};
struct S574CA0Sub104 { int Next_54FED0(int a1); };
struct S574CA0Sub1030 { int M_550C70(int a1, int a2, void* a3, unsigned long a4, int a5); };
struct S574CA0Sub1658 { void Step_562790(); };
struct S574CA0IntVec {
    int* data;
    int count;
    int pad_08;
    int cap;
    int At(int i)
    {
        if (i > cap - 1) {
            int need = i + 1;
            int nc;
            if (need < cap)
                nc = need;
            else
                nc = (cap + 32 > need) ? cap + 32 : need;
            int* p = (int*)operator new(nc * 4);
            if (p) {
                for (int j = 0; j < cap && j < nc; j++)
                    p[j] = data[j];
                operator delete(data);
                data = p;
                cap = nc;
            }
        }
        return data[i];
    }
};
struct S574CA0Player {
    char pad_00[0xf0];
    C_vt61D5A8* game_f0;
    char pad_f4[0x104 - 0xf4];
    S574CA0Sub104 sub_104;
    char pad_105[0x1030 - 0x105];
    S574CA0Sub1030 sub_1030;
    char pad_1031[0x1658 - 0x1031];
    S574CA0Sub1658 sub_1658;
    char pad_1659[0x1990 - 0x1659];
    S574CA0IntVec ids_1990;
    int Count_410E10(int type);
    int Find_410F40(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
    S574CA0Obj* Find_4111E0(int a1, int a2, int a3);
};

struct S574CA0Pt { int x; int y; };

class S574CA0 {
public:
    char pad_00[0xf4];
    S574CA0Player* player_f4;          // 0xf4
    char pad_f8[4];
    int fc;                         // 0xfc
    char pad_100[0x11c - 0x100];
    int f11c;                       // 0x11c
    char pad_120[0x13c - 0x120];
    int f13c;                       // 0x13c
    char pad_140[0x19c - 0x140];
    int f19c;                       // 0x19c
    char pad_1a0[0x1b8 - 0x1a0];
    int limit_1b8;                  // 0x1b8
    char pad_1bc[0x548 - 0x1bc];
    int f548;                       // 0x548
    char pad_54c[0xd0c - 0x54c];
    int step_d0c;                   // 0xd0c
    char pad_d10[0xd30 - 0xd10];
    int fd30;                       // 0xd30
    int fd34;                       // 0xd34
    char d38[0xe40 - 0xd38];        // 0xd38
    int fe40;                       // 0xe40
    int fe44;                       // 0xe44
    char pad_e48[0xe5c - 0xe48];
    int fe5c;                       // 0xe5c
    char pad_e60[0xea0 - 0xe60];
    int fea0;                       // 0xea0
    int fea4;                       // 0xea4
    int fea8;                       // 0xea8
    char pad_eac[0xeb4 - 0xeac];
    int time_eb4;                   // 0xeb4
    char pad_eb8[0xf20 - 0xeb8];
    unsigned long last_f20;         // 0xf20
    int avg_f24;                    // 0xf24
    int n_f28;                      // 0xf28
    int sum_f2c;                    // 0xf2c

    int Update_574CA0();
    void Plan_575F30();
    void Update_576120(unsigned long start, unsigned long slice);
    void Gatherers_5767F0();
    void Update_576B40(unsigned long start, unsigned long slice);
    void Update_576DB0(unsigned long start, unsigned long slice);
    void Scan_577D20();
    void Scan_577E20();
    void Groups_5787C0();
    void Prune_579070();
    int Nearest_57B7B0(S574CA0Pt* pt);
    int Build_57C4D0(int a1, int a2, int a3, unsigned long a4);
    int M_57C830(int idx, S574CA0Obj* obj);
    void Order_57CB10(int idx, S574CA0Obj* obj);
    void Regroup_57DE40();
    void Assign_57E250();
    void Regroup_57E780();
    void Fill_57EDF0();
    int M_580BA0();
    void Rebalance_581070();
    void Rally_581F10();
    bool M_582250(unsigned long start, unsigned long slice);
    void M_582D30();
    int CountTraders_583510(int* out);
    void Garrison_583930();
    char pad_f30[0x1084 - 0xf30];
    int f1084;
    int f1088;
    int f108c;
};

// 0x576120 — owner unknown (called only from 0x574CA0; same object as the
// TribeTacticalAIModule getters: +0xF8/+0x108 int arrays, +0xA14/+0xA18, +0xEA0 cursor).
// Catalog size 1579 is short: the body runs to 0x5767E1 (1729 bytes).
// WIP (fd: grow ternary + k=i+1/At(k-1) fixed the Contains ebp/edx swap). Remaining:
// (1) at +0x16C the original pushes ebx (id) for Add_580A20 after mov ecx,edi,
// ours pushes ecx (oid) before it; (2) at +0x390 the original builds k=i+1 in
// eax, spills it to [esp+0x10] and reloads ecx from there after result++; ours
// keeps it in ecx (4 bytes shorter, so everything after shifts).
void* __cdecl S576120_new_5F8F60(int);
void __cdecl S576120_delete_5F90B0(void*);

struct S576120Arr {
    int* data;   // +0
    int count;   // +4
    int limit;   // +8
    int cap;     // +C
    int Resize_440A20(int n);
    int Grow(int n) {
        int nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        int* p = (int*)S576120_new_5F8F60(nc * 4);
        if (!p) return 0;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        S576120_delete_5F90B0(data);
        data = p;
        cap = nc;
        return 1;
    }
    int& operator[](int i) { if (i > cap - 1) Resize_440A20(i + 1); return data[i]; }
    int& At(int i) { if (i > cap - 1) Grow(i + 1); return data[i]; }
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int AddUnique(int v) {
        if (Contains(v)) return 0;
        if (count > cap - 1) Resize_440A20(count + 1);
        data[count] = v;
        count++;
        return 1;
    }
    void Remove(int v) {
        int k;
        for (k = 0; k < cap; k++)
            if (data[k] == v) break;
        if (k < cap) {
            while (k < cap - 1) {
                data[k] = data[k + 1];
                k++;
            }
            count--;
            if (count < 0)
                count = 0;
        }
    }
};

struct S576120Obj {
    char pad_00[4];
    int f4;        // +4
    char pad_08[0x30];
    float f38, f3c; // +38
    char pad_40[4];
    float f44;     // +44
};

struct S576120Pt { int x, y; };

struct S576120Find {
    S576120Obj* Find_410F40(int, int, int, int, int, int, int, int, int, int);
};

class S576120 {
public:
    char pad_00[0xf4];
    S576120Find* f4_;      // +F4
    S576120Arr a;          // +F8
    S576120Arr b;          // +108
    char pad_118[0xa14 - 0x118];
    int a14;               // +A14
    int a18;               // +A18
    char pad_a1c[0xcd8 - 0xa1c];
    int types[4];          // +CD8
    char pad_ce8[0xea0 - 0xce8];
    int cur;               // +EA0

    int Pick_57B190(int);
    int PickNear_57B420(int, S576120Pt*, int);
    void Drop_57BE80(int, int);
    void Step_57BAC0();
    void Hit_57BF70(int, int);
    int Try_57C0D0(int, int);
    int Add_580950(int);
    void Add_580A20(int);
    int Update_576120(unsigned long t0, unsigned long limit);
};

#include "sim/C_cluster_55FA40.hpp"   // C_cluster_55FA40::Find_568DA0 (the +0x1658 object)

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt
// local view kept: slots +0x1BC/+0x1C0 (RGE_Action_Object::Path_48D820/48D790) are declared with int
// parameters; these calls pass a float range / a by-value tile point.
class T57C830Path {
public:
#define S57C830(n) virtual void s##n();
#define S57C830x8(n) S57C830(n##0) S57C830(n##1) S57C830(n##2) S57C830(n##3) S57C830(n##4) \
    S57C830(n##5) S57C830(n##6) S57C830(n##7)
    S57C830x8(0) S57C830x8(1) S57C830x8(2) S57C830x8(3) S57C830x8(4) S57C830x8(5) S57C830x8(6)
    S57C830x8(7) S57C830x8(8) S57C830x8(9) S57C830x8(a) S57C830x8(b) S57C830x8(c)
    S57C830(d0) S57C830(d1) S57C830(d2) S57C830(d3) S57C830(d4) S57C830(d5) S57C830(d6)
#undef S57C830x8
#undef S57C830
    virtual int Path_1BC(int id, float r, int a, int b, int c, int d);              // +0x1BC
    virtual int Path_1C0(Point3i p, float r, int a, int b, int c, int d, int e);   // +0x1C0
};
#endif

#ifndef MATCHED_NATIVE
// Local views for 0x577890: the target's unit type (+0x08) and RGE_Action_Object slot +0xFC
// (declared void M_407B50 in the owner header; here it returns the stance byte).
struct T577890Type { char pad_00[4]; unsigned char class_4; char pad_05[0x6d - 5]; char f6d; };
class T577890Slot {
public:
#define S577890(n) virtual void s##n();
#define S577890x8(n) S577890(n##0) S577890(n##1) S577890(n##2) S577890(n##3) S577890(n##4) \
    S577890(n##5) S577890(n##6) S577890(n##7)
    S577890x8(0) S577890x8(1) S577890x8(2) S577890x8(3) S577890x8(4) S577890x8(5) S577890x8(6)
    S577890(70) S577890(71) S577890(72) S577890(73) S577890(74) S577890(75) S577890(76)
#undef S577890x8
#undef S577890
    virtual char Stance_FC(int owner);                                              // +0xFC
};
#endif

// Local view of a Get_410F20 result for the class tests of 0x577A90/0x577B30.
#include "types/game/M401930.h"
#include "sim/C_vt627094.hpp"   // folded: T406830, T52AF30Sub, T5409A0Obj, Tg403250, A405710, T52AF50Self, T577A90Obj, T57CCA0Obj
static inline RGE_Game_World* W577A90() { return g_game_6645c4->world_41C; }

// Local views for the candidate scans (0x577D20/0x577E20).
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T577D20Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    int Owner_52BDA0();
};
struct T577D20World { char pad_00[0x8c]; RGE_Game_World* objects_8c; };
struct T577D20Site { int f0; short s4; };
class T577D20Sites { public: T577D20Site* Find_5671F0(int id); };
struct T577D20Player {
    char pad_00[0x1658];
    T577D20Sites sites_1658;      // +0x1658
    char pad_1659[0x5278 - 0x1659];
    T577D20World* world_5278;     // +0x5278
};

#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0

#ifndef MATCHED_NATIVE
// Point list used as path output (TPtList_4A6E60, 0x34 bytes).
class T5782D0Pts {
public:
    T5782D0Pts(int id);           // 0x4A6E60
    ~T5782D0Pts();                // 0x4A6ED0
    char pad_00[0x34];
};
// RGE_Action_Object slots +0x1CC/+0x1D0 (Path_48DC00/Line_48DCD0) with the tile point by value.
class T5782D0Path : public T57C830Path {
public:
    virtual void s1c4();
    virtual void s1c8();
    virtual int Path_1CC(Point3i p, int a, int owner, int c, int d, int e, int f, int g, int h,
                         T5782D0Pts* pts);                                          // +0x1CC
    virtual int Line_1D0(int a, float* x, float* y, T5782D0Pts* pts);              // +0x1D0
};
#endif

// 0x5787C0 — group task driver. Pass 1: idle (task 0/1) attack groups that
// are full, gathered (0x571540) and flagged start their attack task (0x69 ->
// 8, 0x6A -> 9, 0x68 -> 1); the others regroup (task 7). Pass 2: busy groups
// that have no target yet pick one (0x69: up to 5 candidates from 0x55EB60
// the leader can reach; 0x6A: nearest recorded enemy site it can path to);
// task 6 groups re-check their target; tasks 8/9 drop a lost or captured
// (0x581510) target and 9 re-aims at a closer site.
// WIP: full size, all blocks and calls in place (norm diff ~240 of 600 lines,
// mostly register/slot choice). Open: (1) pass 1 lays the 0x69/0x6A/0x68
// state block before the regroup (task 7) call, the original after it (no
// if/else/goto/inline-helper spelling changed it); (2) the original keeps
// 9 in ebp for pass 1 and per-block zero registers in pass 2 (found = ebp,
// xor ebx/ebp before the NthUnit(0) pushes) where ours registers 1 (ebx) and
// -1 (ebp) for the whole pass; (3) after `g->sub_f8 = 6` the original
// reloads sub_f8 for the 0x570BF0 call (ours pushes 6; a volatile read
// reproduces it, so something in the original defeats store forwarding);
// (4) frame 0x68 vs 0x70 (two dword slots missing).
extern unsigned int g_629cf8;   // 0x629CF8 group-ready flag mask

// Local views for 0x57B7B0.
class T57B7B0Action { public: int Id_412BD0(); };
class T57B7B0Obj {
public:
    int vtbl_00;
    int id_4;                     // +0x4
    RGE_Master_Static_Object* type_8;          // +0x8
    char pad_0c[0x40 - 0x0c];
    float z_40;                   // +0x40
    float f44;                    // +0x44
    T57B7B0Action* Owner_52BDA0();
    float Dist_52B510(float x, float y, float z);
};

static inline int ContainsRef(T629C5CList& l, const int& v)
{
    for (int k = 0; k < l.count && k < l.cap; k++)
        if (l.data[k] == v)
            return 1;
    return 0;
}

// 0x579070 — prune the unit lists: idle +0xF8 units (speed 0, hp > 0, not
// busy, state <= 2) not yet in +0xCC8 get a site through 0x566C80 (notify
// slot +0x40 and remember them in +0xCC8) or order 0x64; those whose
// action 0x2BC lost its target get order 0x64 too. Dead or action-less
// units leave +0xF8/+0x118/+0x138 (0x575C20). Groups 0x68 in task 10 reset
// when their partner group is gone, else promote the partner from 0xE to
// 0xD once its leader holds units.
#include "sim/C_vt627094.hpp"   // folded: T579070F, T579070U
#include "ui/T49AD80List.hpp"

typedef void (__cdecl *FnLog579600)(void* self, const char* fmt, int id);

// 0x579640 — 239-entry bounded dword table.
#include "sim/S579640.hpp"

// 0x579AF0 — notification handler: site flags (0x6C..0x6E, 0x72/0x73), dropsite
// recheck (0x68), retarget a building's attacker (0x88) and the big "unit id was
// attacked by other" case 0x201: remember the victim, update diplomacy toward
// the attacker's player, send the nearest defence group or, failing that, every
// candidate in +0xCB8 that can reach the attacker (time-boxed by world +0x24).
// Notes: the accessors are macros (inline helpers exhaust VC6's inline budget here
// and the list AddUnique/Grow stop inlining); case 0x88 written before 0x201 in
// source (body order puts it after) fixes its register rotation.
#ifndef MATCHED_NATIVE
// local view kept: unit-AI (+0x6C) vtable slots +0x4C/+0xC0 are not modelled in a header.
class T579AF0Act {
public:
#define S579AF0(n) virtual void s##n();
    S579AF0(00) S579AF0(01) S579AF0(02) S579AF0(03) S579AF0(04) S579AF0(05) S579AF0(06)
    S579AF0(07) S579AF0(08) S579AF0(09) S579AF0(0a) S579AF0(0b) S579AF0(0c) S579AF0(0d)
    S579AF0(0e) S579AF0(0f) S579AF0(10) S579AF0(11) S579AF0(12)
    virtual int Can_4C(RGE_Action_Object* t);                                   // +0x4C
    S579AF0(14) S579AF0(15) S579AF0(16) S579AF0(17) S579AF0(18) S579AF0(19) S579AF0(1a)
    S579AF0(1b) S579AF0(1c) S579AF0(1d) S579AF0(1e) S579AF0(1f) S579AF0(20) S579AF0(21)
    S579AF0(22) S579AF0(23) S579AF0(24) S579AF0(25) S579AF0(26) S579AF0(27) S579AF0(28)
    S579AF0(29) S579AF0(2a) S579AF0(2b) S579AF0(2c) S579AF0(2d) S579AF0(2e) S579AF0(2f)
#undef S579AF0
    virtual int M_C0(int id, int a);                                     // +0xC0
};
#define Own579AF0(o) ((C_vt629C5C_World*)(o)->owner_int_0c)
#define Type579AF0(o) ((RGE_Master_Static_Object*)(o)->master_08)
#define Act579AF0(o) (((T629C5CUnit*)(o))->Get_52BDA0())
#endif
#undef Own579AF0
#undef Type579AF0
#undef Act579AF0

// 0x57BA60 — is unit id's current action of the given kind?
struct T57BA60Retask { char pad_00[0x8c]; C_vt629C5C_Clock* objects_8c; };

// Same object as S576120 / S574CA0 (Update_576120 calls Step_57BAC0 and
// Try_57C0D0 on its this). Kept as its own struct so the shared S576120 layout is
// not disturbed. ents[] at +0x564 is a table of (unit id, slot 0..3, ...);
// counts/want at +0xCE8/+0xCF8 are per-slot current and target totals.
struct S57BAC0Ord {
    int Kind_5BF820();
    int Val_412C00();
    int Order_412BD0();
    int Get_5BFA50();
};
#define S57BAC0_V4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
struct S57BAC0Obj {
    S57BAC0_V4(0) S57BAC0_V4(1) S57BAC0_V4(2) S57BAC0_V4(3) S57BAC0_V4(4) S57BAC0_V4(5) S57BAC0_V4(6)
    S57BAC0_V4(7) S57BAC0_V4(8) S57BAC0_V4(9) S57BAC0_V4(10) S57BAC0_V4(11) S57BAC0_V4(12)
    virtual void V13a(); virtual void V13b();
    virtual S57BAC0Obj* Target_d8();
    int f4;                 // +4
    RGE_Master_Static_Object* type_8;    // +8
    char pad_0c[0x44 - 0xc];
    float f44;              // +44
    S57BAC0Ord* Order_52BDA0();
    unsigned char Side_52BEA0();
};
#undef S57BAC0_V4
struct S57BAC0Game { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct S57BAC0Player { char pad_00[0xf0]; S57BAC0Game* game_f0; S57BAC0Obj* Get_410F20(int id); };
struct S57BAC0Pt { int x; int y; };
struct S57BAC0Node {
    char pad_00[0x38];
    S57BAC0Node* next;      // +38
    char pad_3c[4];
    int f40;                // +40
    char pad_44[4];
    int type_48;            // +48
    char pad_4c[0xf8 - 0x4c];
    int owner_f8;           // +F8
    char pad_fc[0x114 - 0xfc];
    float x_114;            // +114
    float y_118;            // +118
    char pad_11c[0x128 - 0x11c];
    int f128;               // +128
    int Id_570AA0(int a);
};
struct S57BAC0Ent { int id; int slot; int f8; int fc; int val; int f14; };
struct S57BAC0Arr {
    int* data; int count; int limit; int cap;
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
};
struct S57BAC0Quad {
    int v[4];
    void Clear() { for (int k = 0; k < 4; k++) v[k] = 0; }
    int Sum() { int s = 0; for (int i = 0; i < 4; i++) s += v[i]; return s; }
};

class S57BAC0 {
public:
    char pad_00[0xf4];
    S57BAC0Player* player_f4;     // +F4
    char pad_f8[0x37c - 0xf8];
    int b37c, b380, b384, b388;   // +37C
    char pad_38c[0x418 - 0x38c];
    int a418, a41c, a420, a424;   // +418
    char pad_428[0x564 - 0x428];
    S57BAC0Ent ents[(0xa14 - 0x564) / 0x18]; // +564
    int a14;                      // +A14
    int a18;                      // +A18
    S57BAC0Node head;             // +A1C
    char pad_b48[0xcc8 - 0xb48];
    S57BAC0Arr known;             // +CC8
    int order[4];                 // +CD8
    S57BAC0Quad counts;                // +CE8
    S57BAC0Quad want;             // +CF8
    char pad_d08[0xec8 - 0xd08];
    int ec8;                      // +EC8
    void Step_57BAC0();
    int Try_57C0D0(int id, unsigned long t0);
    int Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried);
    S57BAC0Node* Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side);
    char Keep_582CE0(S57BAC0Ent* e, int* tried, unsigned long t0);
};

// 0x57C4D0 — place the next build-list node: take one (0x54FED0) if none is
// given, find its spot (0x550C70), pick a builder (nearest when id = -1)
// and, if it can path there (0x4A8010), mark the node started, make the
// builder busy (+0xCC8) and hand the order to the retasker (vtable +0x158).
class T57C4D0Retask {
public:
#define S57C4D0(n) virtual void s##n();
    S57C4D0(00) S57C4D0(01) S57C4D0(02) S57C4D0(03) S57C4D0(04) S57C4D0(05) S57C4D0(06) S57C4D0(07)
    S57C4D0(08) S57C4D0(09) S57C4D0(0a) S57C4D0(0b) S57C4D0(0c) S57C4D0(0d) S57C4D0(0e) S57C4D0(0f)
    S57C4D0(10) S57C4D0(11) S57C4D0(12) S57C4D0(13) S57C4D0(14) S57C4D0(15) S57C4D0(16) S57C4D0(17)
    S57C4D0(18) S57C4D0(19) S57C4D0(1a) S57C4D0(1b) S57C4D0(1c) S57C4D0(1d) S57C4D0(1e) S57C4D0(1f)
    S57C4D0(20) S57C4D0(21) S57C4D0(22) S57C4D0(23) S57C4D0(24) S57C4D0(25) S57C4D0(26) S57C4D0(27)
    S57C4D0(28) S57C4D0(29) S57C4D0(2a) S57C4D0(2b) S57C4D0(2c) S57C4D0(2d) S57C4D0(2e) S57C4D0(2f)
    S57C4D0(30) S57C4D0(31) S57C4D0(32) S57C4D0(33) S57C4D0(34) S57C4D0(35) S57C4D0(36) S57C4D0(37)
    S57C4D0(38) S57C4D0(39) S57C4D0(3a) S57C4D0(3b) S57C4D0(3c) S57C4D0(3d) S57C4D0(3e) S57C4D0(3f)
    S57C4D0(40) S57C4D0(41) S57C4D0(42) S57C4D0(43) S57C4D0(44) S57C4D0(45) S57C4D0(46) S57C4D0(47)
    S57C4D0(48) S57C4D0(49) S57C4D0(4a) S57C4D0(4b) S57C4D0(4c) S57C4D0(4d) S57C4D0(4e) S57C4D0(4f)
    S57C4D0(50) S57C4D0(51) S57C4D0(52) S57C4D0(53) S57C4D0(54) S57C4D0(55)
    virtual void Build_158(int id, int type, float x, float y, int node);   // +0x158
    S57C4D0(57) S57C4D0(58) S57C4D0(59) S57C4D0(5a) S57C4D0(5b) S57C4D0(5c) S57C4D0(5d)
    S57C4D0(5e) S57C4D0(5f) S57C4D0(60) S57C4D0(61)
#undef S57C4D0
    virtual void Assign_188(int id, int b, int c, float x, float y);       // +0x188
};

#ifndef MATCHED_NATIVE
// Local views for 0x57CCA0: the chosen resource object and the retasker's +0x188 slot.
class T57CCA0Retask {
public:
#define S57CCA0(n) virtual void s##n();
#define S57CCA0x8(n) S57CCA0(n##0) S57CCA0(n##1) S57CCA0(n##2) S57CCA0(n##3) S57CCA0(n##4) \
    S57CCA0(n##5) S57CCA0(n##6) S57CCA0(n##7)
    S57CCA0x8(0) S57CCA0x8(1) S57CCA0x8(2) S57CCA0x8(3) S57CCA0x8(4) S57CCA0x8(5)
    S57CCA0x8(6) S57CCA0x8(7) S57CCA0x8(8) S57CCA0x8(9) S57CCA0x8(a) S57CCA0x8(b)
    S57CCA0(c0) S57CCA0(c1)
#undef S57CCA0x8
#undef S57CCA0
    virtual void Gather_188(int id, int target, int owner, float a, float b);          // +0x188
};
#endif

// 0x57D850 — order the unit to (x, y) (0x57BED0) or to attack target
// (order 0x2BC), marking the a/b waypoints (16-byte x/y records) first.
// WIP (parked): only the inlined +0xCC8 Grow differs. Target-local GrowT with
// `int cap32 = l.cap + 32; nc = (cap32 > n) ? cap32 : n;` gets nc=ebx/p=edi and
// only 2 diff: the lea [ecx+0x20] is hoisted before cmp eax,ecx/jl (orig computes
// it after the branch). Moving cap32 into the else branch (block-scoped or
// assigned after the branch) keeps the lea after the branch but swaps roles or
// adds ecx/mov ebx (16 diff, +16 bytes). Tried earlier: p-first decl, split/merged
// helper, store order, cond flips, waypoint loop forms, manual inline, NewCap/Max
// helper, goto/||, inverted test. Shared helper priority forcing (_nc$/_p$) fixes
// target but breaks ~10 TU neighbors.
// prio scan 2026-12-17 (docs/prio_scan.md): nc must fall below the loop piece of p
// (31 -> 23); comparing cap + 32 itself instead of re-reading nc does it (as in
// the matched 0x440A20): 10 -> 3. Left: the original computes cap+32 in the dying
// ecx and copies it (`add ecx,20; cmp; mov ebx,ecx`), ours `lea ebx`; c/ternary/
// += spellings all coalesce the same way.
// 2026-12-21: the line above reads the diff backwards (left = original): the ORIGINAL is
// `lea ebx,[ecx+0x20]; cmp ebx,eax; jg; mov ebx,eax` and ours (this form) the add ecx/mov ebx copy.
// `else { nc = l.cap + 32; if (nc <= n) nc = n; }` gives the original's shape with only nc/p swapped
// (edi/ebx, blk 10): prio nc 31 vs p 23 (prio.sh: loop body block N=3, p +12 / nc -6). The add/copy
// form is kept for its lower number (3). 0x56E5E0 is the real add/copy case.
struct T57D850Pt { float x; float y; int f8; int fc; };

// 0x57DE40 — rebuild the group set: disband empty groups, make a 0x6D
// group per unit in +0xCB8, then grow/shrink the 0x65 groups to
// ceil(candidates / sn[43]) (max sn[42]) and the 0x64 groups to
// ceil(rest / sn[16]) (max sn[36]; size sn[16] + rand % (sn[98] + 1),
// max sn[26]). A busy 0x64 group (flags & g_629d04) stops the shrink.
// Matched with the 0x57E780 shapes: Add copies its argument into a local
// before the Contains call (scratch rotation), the target copy goes through
// an inline float setter (fld/fstp for y/z), each ceil is an inline helper
// whose int parameter gives the spilled fild temp (and the
// count - want*sn subtraction the original recomputes), and the disbanded id
// is read into a local.
#ifndef MATCHED_NATIVE
extern unsigned int g_629d04;
struct T57DE40List : T629C5CList {
    T57DE40List() { data = 0; count = 0; limit = 0; cap = 0; }
    ~T57DE40List() { if (data) sub_5F90B0(data); }
    int Add(int v)
    {
        int t = v;
        if (Contains_567FC0(t) == 1)
            return 0;
        if (count > cap - 1)
            Resize_440A20(count + 1);
        data[count] = t;
        count++;
        return 1;
    }
};
#endif

// Unit-grouping helper object at 0x665660 (0x43EC00/0x43EC20/0x43F460).
#include "game/C_cluster_43EB70.hpp"
extern int g_6670ac;
extern unsigned int g_629d04;

// Group deletion goes through the group's virtual deleting destructor (slot 0).
class T57FCD0Del { public: virtual void Delete(int flags); };

#undef Own579AF0
#undef Type579AF0
#undef Act579AF0
#undef S57BAC0_V4

// ---- from Source/sim/C_vt629E10.cpp
// TribePreyUnitAIModule — AI expert-family class (vtable 0x629E10): a unit AI (base
// vtable 0x61D890, app/C_vt61D890.hpp) whose slots 53/54 are
// overridden here. VC6-only view of the AI object; the unit at +0x04 is the
// authoritative RGE_Action_Object.
#include "C_vt629E10.hpp"
#include "C_cluster_411D20.hpp"
#include "app/C_vt61CE24.hpp"

#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T584300Type, T583FA0Type
class C_vt629E10_583FA0 : public C_cluster_411D20 {
public:
    C_vt629E10_583FA0(RGE_Action_Object* unit, int b);
    virtual void vslot_00();
    float home_y_1a4;    // +0x1A4 (f1a0 holds x)
    float home_z_1a8;    // +0x1A8
};

struct S629E10Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };

// 0x584300 — slot 54 (update). Class 0x3B units (not type 0x2C0) that are
// idle with no target and whose owner passes 0x48F970 head for the nearest
// object of kind 0x52 / 0x6D / 0x34 (by the owner's counters at +0xA18 /
// +0xA4E / +0xFB8). Others pick a target through slot +0x3C and step 3x the
// unit's range away from it (slot +0x98); with none, 1 in 7 ticks wander
// back toward the home point (+0x1A0) or jitter around it (slot +0x8C).
// The step-away offset goes through named locals (sx/sy): inline -(a) + u
// folds into fsubr, the original keeps fchs; fadd.
#include "sim/C_vt627094.hpp"   // folded: T584300Found
class T584300Finder {
public:
    RGE_Static_Object* Find_49A920(int kind, float x, float y, int a, int b, int c);
    RGE_Static_Object* Find_49AAD0(int kind, float x, float y, int a, int b, int c);
};
#include "engine-late/C_vt62D238.hpp"   // folded: T584300World
class T584300Owner {
public:
    int F_48F970();
    char pad_00[0x78];
    T584300Finder* finder_78;        // +0x78
    char pad_7c[0x8c - 0x7c];
    RGE_Game_World* world_8c;          // +0x8C
    char pad_90[0xa18 - 0x90];
    short count_a18;                 // +0xA18
    char pad_a1a[0xa4e - 0xa1a];
    short count_a4e;                 // +0xA4E
    char pad_a50[0xfb8 - 0xa50];
    short count_fb8;                 // +0xFB8
};
extern "C" int __cdecl rand_5FCA45();
#endif


// 0x580B60 — 1 when the retasker (+0x5278, 0x59EF50) accepts unit id.
MATCH_FUNC(0x580B60)
int TribeTacticalAIModule::Retaskable_580B60(int id)
{
    RGE_Static_Object* o = player_f4->Get_410F20(id);
    if (o && player_f4->retask_5278->Can_59EF50(o) == 1)
        return 1;
    return 0;
}

MATCH_FUNC(0x580BA0)
int TribeTacticalAIModule::M_580BA0()
{
    if (f444 <= 0)
        return 1;
    return (int)(player_f4->info_f0->ratio_88->Ratio_5DDCF0() * 100.0f) >= f444;
}

// The game world seen through info +0x8C: players and the elected leader.
// 0x580BF0 — when sn[196] is 1, every sn[197] seconds: elect a leader among
// the active players (the only one, else a random one), then send message
// (kind 2, a, b, c) to each active mutual ally when we lead, or when the
// ally outranks us and is not the leader.
MATCH_FUNC(0x580BF0)
void TribeTacticalAIModule::AllyMessage_580BF0(int a, int b, int c)
{
    if (f4b8 != 1)
        return;
    C_vt629C5C_Owner* p = player_f4;
    unsigned int now = p->info_f0->clock_8c->time_10;
    if ((int)(now - time_ec4) / 1000 < f4bc)
        return;
    time_ec4 = now;
    RGE_Game_World* w = (RGE_Game_World*)(C_vt629C5C_Clock*)p->info_f0->clock_8c;
    int i;
    if (((TRIBE_World*)w)->field_216 == 0xff) {
        int k = 0;
        for (i = 1; i < w->player_count_48; i++) {
            if (w->players_4c[i]->Get_48F970() == 1)
                k++;
        }
        if (k == 1) {
            ((TRIBE_World*)w)->field_216 = (unsigned char)((C_vt629C5C_World*)player_f4->info_f0)->id_9c;
        } else {
            int r = rand() % k + 1;
            for (i = 1; i < w->player_count_48; i++) {
                RGE_Player* q = w->players_4c[i];
                if (q->Get_48F970() == 1 && --r == 0)
                    ((TRIBE_World*)w)->field_216 = (unsigned char)q->player_id;
            }
        }
    }
    for (i = 1; i < w->player_count_48; i++) {
        RGE_Player* q = w->players_4c[i];
        if (q->player_id == player_f4->info_f0->id_9c)
            continue;
        if (!q->Get_48F970())
            continue;
        if (!((RGE_Player*)(C_vt629C5C_World*)player_f4->info_f0)->IsSelf_4AAEE0(i))
            continue;
        if (!q->IsSelf_4AAEE0(player_f4->info_f0->id_9c))
            continue;
        int me = player_f4->info_f0->id_9c;
        int pid = q->player_id;
        if ((me < pid && pid != ((TRIBE_World*)w)->field_216) || me == ((TRIBE_World*)w)->field_216)
            q->Slot_04C(me, 2, a, b, c);
    }
}

// 0x580DD0 — when +0xD08 is set: diplomacy value 100 for player p, and clamp
// +0xF4 to the unit count of every 100/102 group.
MATCH_FUNC(0x580DD0)
int TribeTacticalAIModule::M_580DD0(int unused, int p, int b, int c)
{
    if (!fd08)
        return 0;
    player_f4->diplo_1348.Set_40CE70(p, 0, 100);
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 100 || g->type_48 == 102) && g->count_f4 > g->count_f0)
            g->count_f4 = g->count_f0;
    }
    return 1;
}

// 0x580E50 — per-kind count fce8[a2] for a2 in 0..3, else -1.
MATCH_FUNC(0x580E50)
int TribeTacticalAIModule::Get_580E50(int a2)
{
    if (a2 < 0 || a2 > 3)
        return -1;
    return this->fce8[a2];
}

// 0x580E70 — send up to max idle tracked units near unit tid (0x582160) to
// it through the retasker and remember them in list +0xCC8.
MATCH_FUNC(0x580E70)
void TribeTacticalAIModule::Send_580E70(int unused, int max, int tid)
{
    RGE_Static_Object* t = player_f4->Get_410F20(tid);
    if (!t)
        return;
    int n = 0;
    for (int i = 0; i < recCount_a14 && n < max; i++) {
        if (!Near_582160(i, (RGE_Action_Object*)t))
            continue;
        RGE_Game_World* w = g_game_6645c4->world_41C;
        RGE_Action_Object* o = w->GetObject_5EA420(recs_564[i].id);
        if (!o)
            continue;
        ((T580E70Retask*)(T629C5CRetask*)player_f4->retask_5278)->Send_188(o->id_04, tid, 0, t->world_x_38, t->world_y_3c);
        list_cc8.AddUnique(o->id_04);
        n++;
    }
}

// 0x581020 — number of tracked records near target (0x582160).
MATCH_FUNC(0x581020)
int TribeTacticalAIModule::CountNear_581020(RGE_Action_Object* target)
{
    if (!target)
        return 0;
    int n = 0;
    for (int i = 0; i < recCount_a14; i++) {
        if (Near_582160(i, target))
            n++;
    }
    return n;
}

// 0x581070 — move gatherers off resources already above sn[216] onto the
// first other resource at or above it (list +0x168 walked with the growing
// At). The `id` local flips the deref to the original [edx+ecx].
MATCH_FUNC(0x581070)
void TribeTacticalAIModule::Rebalance_581070()
{
    for (int i = 0; i < list_168.count; i++) {
        RGE_Static_Object* u = player_f4->Get_410F20(list_168.AtG(i));
        if (!u)
            continue;
        int res = u->attribute_type_held_4c;
        if (player_f4->res_3720.Amount_56C520(res) >= f508)
            continue;
        for (int r = 2; r >= 0; r--) {
            if (r == res)
                continue;
            if (player_f4->res_3720.Amount_56C520(r) >= f508) {
                int id = list_168.AtG(i);
                player_f4->retask_5278->Retask_59F000(id, r);
                break;
            }
        }
    }
}

// 0x581250 — number of 0x66..0x6A groups whose task is 6.
MATCH_FUNC(0x581250)
int TribeTacticalAIModule::CountPending_581250()
{
    int n = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 0x66 || g->type_48 == 0x67 || g->type_48 == 0x68 || g->type_48 == 0x69
             || g->type_48 == 0x6a) && g->sub_f8 == 6)
            n++;
    }
    return n;
}

MATCH_FUNC(0x5812A0)
char TribeTacticalAIModule::Usable_5812A0(RGE_Action_Object* o)
{
    if (!o)
        return 0;
    if (((T5812A0Type*)o->master_08)->f1b1)
        return 0;
    if ((float)o->Get_48E2D0() < 0.81f)
        return 0;
    return 1;
}

// 0x5812E0 — sum a record field over a linked list matching tag 100.
MATCH_FUNC(0x5812E0)
int TribeTacticalAIModule::Sum_5812E0()
{
    int* v1 = *(int**)((char*)this + 661*4);   // groups_a1c next (+0xA54)
    int* v2 = (int*)this + 647;
    int result;
    for (result = 0; v1 != v2; v1 = *(int**)((char*)v1 + 56)) {
        if (!v1)
            break;
        if (*(int*)((char*)v1 + 72) == 100)
            result += *(int*)((char*)v1 + 240);
    }
    return result;
}

// 0x581310 — same sum for tag 102.
MATCH_FUNC(0x581310)
int TribeTacticalAIModule::Sum_581310()
{
    int* v1 = *(int**)((char*)this + 661*4);   // groups_a1c next (+0xA54)
    int* v2 = (int*)this + 647;
    int result;
    for (result = 0; v1 != v2; v1 = *(int**)((char*)v1 + 56)) {
        if (!v1)
            break;
        if (*(int*)((char*)v1 + 72) == 102)
            result += *(int*)((char*)v1 + 240);
    }
    return result;
}

MATCH_FUNC(0x581340)
void TribeTacticalAIModule::Form_581340()
{
    for (int k = 0; k < 2; k++) {
        int n;
        if (k == 0) {
            if (f534 <= 0)
                continue;
            n = Collect_57E4E0();
            n = (int)ceil((float)f534 * n * 0.01f);
        } else {
            if (k == 1 && f538 <= 0)
                continue;
            n = Collect_57F0E0();
            n = (int)ceil((float)f538 * n * 0.01f);
        }
        g_6670ac_581340 = 0;
        g_665660.Cluster_43F460((S440A20*)&list_cb8, n, (float)f540, 0, this);
        int done = 0;
        for (int i = 0; i < g_665660.groupCount_A8; i++) {
            int* ids = g_665660.Ids_43EC20(i);
            int cnt = g_665660.Count_43EC00(i);
            if (!ids || cnt <= 0)
                continue;
            T629C5CGroup* g = NewGroup_57FC20(1);
            if (!g)
                break;
            if (k == 0)
                g->type_48 = 100;
            else
                g->type_48 = 102;
            g->sub_f8 = 1;
            g->f_fc = -1;
            g->f100 = -1;
            g->f44 = 0;
            { unsigned* p = &g->flags_1a0.bits; *p |= g_629d04_581340; }
            for (int j = 0; j < cnt; j++) {
                if (done >= n)
                    break;
                g->AddUnit_570790(ids[j]);
                Order_57BE80(ids[j], 100);
                done++;
            }
            g->count_f4 = g->count_f0;
        }
    }
}

MATCH_FUNC(0x581510)
bool TribeTacticalAIModule::M_581510(int id)
{
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u)
        return false;
    int t = u->ActionState_408B90();
    if (t != 0 && t != 1 && t != 2 && t != 13 && t != 3 && t != 14)
        return false;
    if (!(u->Get_52BDA0()->Id_5BF820() == 0x267 && u->Get_52BDA0()->Target_412C00() == -1 && t == 2)) {
        if (u->Get_52BDA0()->Id_5BF820() != -1)
            return false;
    }
    int target = u->group_id_78;
    T629C5CWorldGroup* g = (T629C5CWorldGroup*)g_game_6645c4->world_41C->FindEffect_5EB0F0(target);
    if (g && !g->IsIdle_46E810(0))
        return false;
    return true;
}

MATCH_FUNC(0x5815E0)
void TribeTacticalAIModule::M_5815E0(int id, int target)
{
#ifndef MATCHED_NATIVE
    int ids[50];
    int foes[50];
    T5E2CF0Obj1E4* est = g_game_6645c4->world_41C->obj_1e4;
    if (!est)
        return;
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u || id == -1 || !u->Get_52BDA0())
        return;
    T629C5CUnit* t = (T629C5CUnit*)player_f4->Get_410F20(target);
    if (!t || target == -1 || t->master_08->id_10 == 0x30)
        return;
    int n = 1;
    foes[0] = target;
    u->Get_52BDA0()->Candidates_417040(t->owner_0c->player_id, foes, &n, 50);
    int alive = 0;
    int ranged;
    if (t->F_474800() > 0.0f)
        ranged = 1;
    else
        ranged = 0;
    int i;
    for (i = 0; i < n; i++) {
        RGE_Action_Object* o = W5815E0()->GetObject_5EA420(foes[i]);
        if (o && o->F_474800() > 0.0f)
            alive++;
    }
    int cnt = 0;
    if (!ranged || u->master_08->cls_16 != 4) {
        ids[0] = id;
        cnt = 1;
    }
    for (i = 0; i < list_118.count && cnt < 50; i++) {
        T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(list_118.AtG(i));
        if (!o || !o->Get_52BDA0())
            continue;
        RGE_Master_Static_Object* ty = o->master_08;
        if (ty->cls_16 == 0xd) {
            short c = ty->id_10;
            if (c == 0x23 || c == 0x1a6 || c == 0x224)
                continue;
            if (alive < n / 2 && (c == 0x118 || c == 0x226 || c == 0x24c))
                continue;
        }
        T629C5CGroup* g = FindGroup_5800B0(o->id_04);
        if (g) {
            if (g->count_f0 > 1 || g->sub_f8 != 0x65)
                continue;
            T629C5CUnit* m = (T629C5CUnit*)W5815E0()->GetObject_5EA420(g->NthUnit_570AA0(0));
            if (!m)
                continue;
            short mc = m->master_08->id_10;
            if (mc != 0x1c0 && mc != 0x222)
                continue;
        }
        if (!M_581510(o->id_04))
            continue;
        float d = u->Dist_52B460(o);
        float r = o->F_474800();
        if (r < 10.0f)
            r = 10.0f;
        if (d <= r) {
            char z = o->Sound_52BDB0((int)t->world_x_38, (int)t->world_y_alias_3c);
            if (o->Sound_52BEA0() == z)
                ids[cnt++] = o->id_04;
        }
    }
    int total = cnt;
    int extra = 0;
    for (i = 0; i < list_f8.count && cnt < 50; i++) {
        T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(list_f8.AtG(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (!ranged && o == u)
            continue;
        if (u->Dist_52B460(o) > 5.0f)
            continue;
        char z = o->Sound_52BDB0((int)t->world_x_38, (int)t->world_y_alias_3c);
        if (o->Sound_52BEA0() == z) {
            ids[total] = o->id_04;
            if (!ranged) {
                cnt++;
                extra++;
            }
            total++;
        }
    }
    if (t->master_08->id_10 == 0x7e) {
        int over = extra - 2;
        if (over > 0) {
            extra = 2;
            cnt -= over;
        }
    }
    float a = 0.0f;
    float b = 0.0f;
    if (cnt == 0)
        a = 3.4028235e38f;
    else
        est->Estimate_440760(ids, cnt, foes, n, &a, &b);
    RGE_Static_Object* site = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    float sd = 3.4028235e38f;
    if (site)
        sd = u->Dist_52B460(site);
    // Both arms are identical in the original too (kept apart, not merged).
    int mode;
    if (sd <= (float)f2d0) {
        if ((b > a && extra < list_f8.count / 3 && n < 5) || t->master_08->id_10 == 0x7e)
            mode = 0;
        else
            mode = 1;
    } else {
        if ((b > a && extra < list_f8.count / 3 && n < 5) || t->master_08->id_10 == 0x7e)
            mode = 0;
        else
            mode = 1;
    }
    switch (mode) {
    case 1: {
        int r = rand() % 3;
        player_f4->sites_1658.Hit_5677B0(id, target);
        for (i = 0; i < total; i++) {
            T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(ids[i]);
            if (!o || !o->Get_52BDA0())
                continue;
            if (o->Get_52BDA0()->Id_5BF820() == 600 && o->Get_52BDA0()->Target_412C00() == target)
                continue;
            if (o->Get_52BDA0()->Id_5BF820() == 600
                && (o->Get_52BDA0()->Id_412BD0() != 0x2bc || o->Get_52BDA0()->M_5BFA50() > 50))
                continue;
            if (o->master_08->cls_16 == 4) {
                if (o->Get_52BDA0()->Id_5BF820() == 0x262)
                    continue;
                if (r > 0 && site)
                    Order_57BED0(o->id_04, site->world_x_38, site->world_y_3c, 3.0f, 100);
                else
                    player_f4->info_f0->Order_30(player_f4->info_f0->id_9c, o->id_04, 0x2c3, -1, -1,
                                                 -1.0f, -1.0f, -1.0f, -1.0f, 1, 0, 100);
            } else {
                Order_57D850(o->id_04, t->world_x_38, t->world_y_alias_3c, t->id_04,
                             t->owner_0c->player_id, 0, 0, -1, 0, 100);
            }
        }
        break;
    }
    case 0:
        for (i = 0; i < cnt; i++) {
            T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(ids[i]);
            if (!o || !o->Get_52BDA0())
                continue;
            if (o->Get_52BDA0()->Id_5BF820() == 600)
                continue;
            if (o->Get_52BDA0()->Target_412C00() == t->id_04)
                continue;
            Order_57D850(o->id_04, t->world_x_38, t->world_y_alias_3c, t->id_04,
                         t->owner_0c->player_id, 0, 0, -1, 0, 100);
        }
        break;
    }
#endif
}

// 0x581F10 — once a minute, send idle candidates (list +0x118) to the
// rally point (+0x1078/+0x1080) when they are far (>= 7) and reachable.
// Growing the list first and reading g_game_6645c4->field_41c into a local before
// the data[i] deref fixed the scratch rotation; a function-scope list pointer
// (`l = &list_118`, declared first) gives the original [offset+data] SIB order
// (declared just before the loop it does not).
MATCH_FUNC(0x581F10)
void TribeTacticalAIModule::Rally_581F10()
{
    T629C5CList* l = &list_118;
    unsigned int now = g_game_6645c4->world_41C->world_time_10;
    if (now - time_1090 < 60000)
        return;
    time_1090 = now;
    if (f1074 != 0)
        return;
    if (x_1078 < 1e-7f && y_1080 < 1e-7f)
        return;
    for (int i = 0; i < l->count; i++) {
        l->AtG(i);
        RGE_Game_World* w = g_game_6645c4->world_41C;
        T629C5CUnit* u = (T629C5CUnit*)w->GetObject_5EA420(l->data[i]);
        if (!u || !u->Get_52BDA0())
            continue;
        if (FindGroup_5800B0(u->id_04))
            continue;
        if (!M_581510(u->id_04))
            continue;
        if (u->Dist_52B510(x_1078, y_1080, z_107c) < 7.0f)
            continue;
        char a = u->Sound_52BDB0((int)x_1078, (int)y_1080);
        if (u->Sound_52BEA0() != a)
            continue;
        Order_57BED0(u->id_04, x_1078, y_1080, 5.0f, 1);
    }
}

MATCH_FUNC(0x582100)
void TribeTacticalAIModule::FreeNodes_582100()
{
#ifndef MATCHED_NATIVE
    T629C5CNodeF30* next;
    for (T629C5CNodeF30* n = nodes_f30.next_11c; n != &nodes_f30; n = next) {
        if (!n)
            break;
        n->prev_120->next_11c = n->next_11c;
        n->next_11c->prev_120 = n->prev_120;
        next = n->next_11c;
        sub_5F90B0(n);
    }
#endif
}

MATCH_FUNC(0x582160)
int TribeTacticalAIModule::Near_582160(int i, RGE_Action_Object* target)
{
    if (!target)
        return 0;
    if (recs_564[i].f4 != 0 && recs_564[i].f4 != -1)
        return 0;
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(recs_564[i].id);
    if (!u)
        return 0;
    if (!u->Get_52BDA0())
        return 0;
    RGE_Game_World* w = g_game_6645c4->world_41C;
    RGE_Action_Object* o = w->GetObject_5EA420(u->Get_52BDA0()->Target_412C00());
    if (o && o->master_08->id_10 == 0x30 && o->state_48 == 2)
        return 0;
    int id = u->id_04;
    if (list_cc8.Contains(id))
        return 0;
    if (u->Dist_52B460(target) < 10.0f)
        return 1;
    return 0;
}

MATCH_FUNC(0x582250)
char TribeTacticalAIModule::Retarget_582250(unsigned int start, unsigned int budget)
{
#ifndef MATCHED_NATIVE
    if (player_f4->f36bc > 0)
    for (;;) {
        switch (phase_1084) {
        case 2: {
            RGE_Static_Object* town = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (!town)
                return 1;
            T629C5CGroup* g = groups_a1c.next_38;
            int i = 0;
            while (g != &groups_a1c && g && i <= idx_1088) {
                g = g->next_38;
                i++;
            }
            {
                while (g != &groups_a1c) {
                    if (!g)
                        break;
                    if (g->type_48 == 0x64
                        && (g->sub_f8 == 0 || g->sub_f8 == 1 || g->sub_f8 == 2 || g->sub_f8 == 0x12)) {
                        Vector3 p = *(Vector3*)&g->f194;
                        float d = town->Dist_52B510(p.x, p.z, 0); if (d < (float)f2d0 * 1.2f) {
                            int cur = -1;
                            if (g->sub_f8 == 2) {
                                int id = g->f_fc;
                                RGE_Action_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(id);
                                if (t) {
                                    if (!player_f4->sites_1658.M_5605B0(t))
                                        goto next;
                                    cur = Cost_582960(t->master_08->id_10);
                                }
                            }
                            RGE_Action_Object* u = player_f4->info_f0->clock_8c->GetObject_5EA420(g->NthUnit_570AA0(0));
                            if (!u)
                                goto next;
                            int tid = player_f4->sites_1658.Pick_56A0A0(u);
                            if (tid < 0 || tid == g->f_fc)
                                goto next;
                            RGE_Action_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(tid);
                            if (!t)
                                goto next;
                            int c = Cost_582960(t->master_08->id_10);
                            if (c < cur || c <= Cost_582960(0x46))
                                goto next;
                            if (!u->Path_48D820(tid, u->F_474800(), 0, -1, -1, 0))
                                goto next;
                            g->f_fc = tid;
                            g->f100 = t->master_08->id_10;
                            SetTarget_582250(g, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                            g->sub_f8 = 2;
                            g->Task_570BF0(this, player_f4, 2, 0);
                        }
                    }
                next:
                    g = g->next_38;
                    idx_1088++;
                    if (timeGetTime() - start > budget)
                        return 0;
                }
            }
            phase_1084 = 3;
            idx_1088 = 0;
            break;
        }
        case 1:
            for (; idx_1088 < Cnt_582250(&list_118); idx_1088++) {
                if (timeGetTime() - start > budget)
                    return 0;
                RGE_Action_Object* u = player_f4->info_f0->clock_8c->GetObject_5EA420(list_118.At(idx_1088));
                if (u && u->state_48 <= 2 && ((T629C5CUnit*)u)->Get_52BDA0() && !FindGroup_5800B0(u->id_04)
                    && Retarget_582730((T582730Unit*)u))
                    retargeted_108c++;
            }
            phase_1084 = 2;
            idx_1088 = 0;
            break;
        case 3:
            if (retargeted_108c > 0)
                return 1;
            for (; idx_1088 < Cnt_582250(&list_f8); idx_1088++) {
                if (timeGetTime() - start > budget)
                    return 0;
                RGE_Action_Object* u = player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(idx_1088));
                if (u && u->state_48 <= 2 && ((T629C5CUnit*)u)->Get_52BDA0() && Retarget_582730((T582730Unit*)u))
                    retargeted_108c++;
            }
            return 1;
        default:
            return 1;
        }
    }
#endif
    return 1;
}

// 0x582730 — retarget unit u: skip units whose current action (+0x130) is
// kind 0x7C/0x7D, busy villagers (type 4 tasks 0x2BC/0x2C6) and units in list
// +0xCC8; pick a target with the site map (+0x1658, 0x56A0A0) and attack it
// (0x57D850) when it outweighs (0x582960) the current 0x258 target.
// Slot +0x128 takes no args: the four constants are +0x1BC's trailing args.
MATCH_FUNC(0x582730)
char TribeTacticalAIModule::Retarget_582730(T582730Unit* u)
{
    if (!u || !u->Get_52BDA0())
        return 0;
    T582730Cur* a = u->acts_130->Cur_406170();
    if (a && (a->kind_4 == 0x7d || a->kind_4 == 0x7c))
        return 0;
    int cur = -1;
    if (u->Get_52BDA0()->Id_5BF820() == 0x258) {
        RGE_Action_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(u->Get_52BDA0()->Target_412C00());
        if (t) {
            if (!player_f4->sites_1658.M_5605B0(t))
                return 0;
            cur = Cost_582960(t->master_08->id_10);
        }
    } else if (u->type_08->cls_16 != 4 && u->Get_52BDA0()->Id_5BF820() != -1
               && u->Get_52BDA0()->Id_5BF820() != 0x262) {
        return 0;
    }
    if (u->type_08->cls_16 == 4
        && (u->Get_52BDA0()->Id_412BD0() == 0x2c6 || u->Get_52BDA0()->Id_412BD0() == 0x2bc))
        return 0;
    int id = u->id_04;
    if (list_cc8.Contains(id))
        return 0;
    int tid = player_f4->sites_1658.Pick_56A0A0(u);
    if (tid < 0)
        return 0;
    RGE_Static_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(tid);
    if (!t)
        return 0;
    if (Cost_582960(t->master_08->id_10) <= cur)
        return 1;
    if (!u->Attack_1BC(tid, u->Range_128(), 0, -1, -1, 0))
        return 0;
    char r = Order_57D850(u->id_04, t->world_x_38, t->world_y_3c, tid, t->owner_0c->player_id, 0, 0, -1, 0, 50) != 0;
    return r;
}

// 0x582960 — per-object-type weight table (-1 for unlisted types); cases in
// original body-address order.
MATCH_FUNC(0x582960)
int TribeTacticalAIModule::Cost_582960(short type)
{
    switch (type) {
    case 0x52: return 10000;
    case 0x4f: return 2000;
    case 0x46: return 250;
    case 0x54: return 100;
    case 0x44: return 40;
    case 0x48: return 2;
    case 0x0c: case 0x2d: case 0x31: case 0x57: case 0x65: case 0x68: return 500;
    case 0xea: return 3000;
    case 0x6d: return 1000;
    case 0x67: case 0xd1: return 20;
    case 0x32: case 0xc7: return 10;
    case 0x75: case 0x9b: return 3;
    case 0xeb: return 4000;
    case 0x1e7: return 4;
    case 0x114: return 20000;
    case 0xec: return 5000;
    case 0x232: return 30;
    case 0x256: return 5;
    case 0x248: return 50;
    }
    return -1;
}

// 0x582B90 — re-assign the tracked gatherers of the resource slots the
// dropsite type of o serves (0x6D town center: all four; 0x44 mill: food;
// 0x232 lumber camp: wood; 0x248 mining camp: stone + gold).
MATCH_FUNC(0x582B90)
void TribeTacticalAIModule::Dropsite_582B90(RGE_Action_Object* o)
{
#ifndef MATCHED_NATIVE
    if (o) {
        switch (o->master_08->id_10) {
        case 0x6d:
            Reassign_582C10(2);
            Reassign_582C10(3);
            Reassign_582C10(1);
        case 0x44:
            Reassign_582C10(0);
            break;
        case 0x232:
            Reassign_582C10(1);
            break;
        case 0x248:
            Reassign_582C10(2);
            Reassign_582C10(3);
            break;
        }
    }
#endif
}

// 0x582C10 — every tracked record of resource slot `slot` whose unit is
// alive (state <= 2) and not busy with actions 0x258 / 0x25A / 0x26A goes
// through 0x582CE0.
MATCH_FUNC(0x582C10)
void TribeTacticalAIModule::Reassign_582C10(int slot)
{
#ifndef MATCHED_NATIVE
    int tried[4];
    for (int i = 0; i < recCount_a14; i++) {
        if (recs_564[i].f4 == slot) {
            T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(recs_564[i].id);
            if (u && u->Get_52BDA0() && u->state_48 <= 2 && u->Get_52BDA0()->Id_5BF820() != 0x258
                && u->Get_52BDA0()->Id_5BF820() != 0x25a && u->Get_52BDA0()->Id_5BF820() != 0x26a)
                Keep_582CE0(&recs_564[i], tried, timeGetTime());
        }
    }
#endif
}

// 0x582CE0 — mark e's slot tried and re-assign it (0x57CCA0); on failure
// clear the entry's slot/counts.
MATCH_FUNC(0x582CE0)
char S57BAC0::Keep_582CE0(S57BAC0Ent* e, int* tried, unsigned long t0)
{
    tried[e->slot] = 1;
    int r = Assign_57CCA0(e->id, e->slot, 0, t0, 0);
    if (r == 1)
        return (char)r;
    e->slot = -1;
    e->f8 = -1;
    e->fc = -1;
    return 0;
}

// 0x582D30 — with a monastery-class object (0x6D) present: send busy
// candidates (list +0xF8, task 0x2BC, action value <= 50) whose target is a
// type-4 object out of range (+0x2D0) through 0x57BE80; then, while list
// +0x118 holds at most one id, for each enemy (player list +0x36C8) in range
// that is hostile (slot +0xFC) and attacking (0x25A) and not yet answered,
// order up to two candidates within 10 to attack it (0x57D850).
// The four dead locals shift the symbol ids of the inlined AtG `this` by 4,
// which gives the first loop the original [data+off] SIB order
// (docs/matching.md, "SIB base/index order").
MATCH_FUNC(0x582D30)
void TribeTacticalAIModule::Retarget_582D30()
{
    RGE_Static_Object* m = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!m)
        return;
    int i;
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0;  // symbol-id padding (SIB order)
    for (i = 0; i < list_f8.count; i++) {
        T582730Unit* u = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!u || !u->Get_52BDA0() || u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Id_412BD0() != 0x2bc)
            continue;
        if (u->Get_52BDA0()->M_5BFA50() > 0x32)
            continue;
        T582730Unit* t = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(u->Get_52BDA0()->Target_412C00());
        if (!t || t->type_08->cls_16 != 4)
            continue;
        float d = m->Dist_52B460((RGE_Action_Object*)u);
        float r = (float)f2d0;
        if (d > r)
            Order_57BE80(u->id_04, 100);
    }
    if (list_118.count > 1)
        return;
    int cnt = player_f4->list_36c8.count;
    for (int j = 0; j < cnt; j++) {
        int eid = player_f4->list_36c8.AtG(j);
        T582730Unit* e = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(eid);
        if (!e || !e->Get_52BDA0() || e->state_48 > 2)
            continue;
        char h = e->Hostile_0FC(player_f4->info_f0);
        if (!h)
            continue;
        if (h == (char)0x80 && !e->type_08->fog_visibility_6d)
            continue;
        if (e->Get_52BDA0()->Id_5BF820() != 0x25a)
            continue;
        float de = m->Dist_52B460((RGE_Action_Object*)e);
        float re = (float)f2d0;
        if (de > re)
            continue;
        if (CountOn_5833D0(e->id_04) > 0)
            continue;
        int k = CountOn_583290(e->id_04);
        int lim = 2 - k;
        for (i = 0; i < list_f8.count; i++) {
            if (k >= lim)
                break;
            T582730Unit* u = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
            if (!u || !u->Get_52BDA0() || u->state_48 > 2)
                continue;
            if (u->Get_52BDA0()->Id_5BF820() == 0x258)
                continue;
            if (u->Get_52BDA0()->Id_412BD0() == 0x2bc)
                continue;
            if (u->Get_52BDA0()->Id_412BD0() == 0x2c6)
                continue;
            if (!(u->Dist_52B460(e) <= 10.0f))
                continue;
            int id = u->id_04;
            if (list_cc8.Contains(id))
                continue;
            if (!u->Attack_1BC(e->id_04, u->Range_128(), 0, -1, -1, 0))
                continue;
            if (Order_57D850(u->id_04, e->x_38, e->y_3c, e->id_04, e->owner_0c->player_id, 0, 0, -1, 0, 0x32))
                k++;
        }
    }
}

// 0x583290 — live candidates (list +0xF8) whose action targets target with
// action id 0x258.
MATCH_FUNC(0x583290)
int TribeTacticalAIModule::CountOn_583290(int target)
{
    int n = 0;
    for (int i = 0; i < list_f8.count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!u || !u->Get_52BDA0())
            continue;
        if (u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Target_412C00() == target && u->Get_52BDA0()->Id_5BF820() == 0x258)
            n++;
    }
    return n;
}

// 0x5833D0 — the same count over list +0x118.
MATCH_FUNC(0x5833D0)
int TribeTacticalAIModule::CountOn_5833D0(int target)
{
    int n = 0;
    for (int i = 0; i < list_118.count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_118.AtG(i));
        if (!u || !u->Get_52BDA0())
            continue;
        if (u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Target_412C00() == target && u->Get_52BDA0()->Id_5BF820() == 0x258)
            n++;
    }
    return n;
}

// 0x583510 — count candidates (list +0xF8) whose action is 0x25A with state
// <= 2; *out counts those whose target object is type 0x1B.
// Matched by computing the target id into a local before the second lookup
// (scratch-register order follows the evaluation order).
MATCH_FUNC(0x583510)
int TribeTacticalAIModule::CountTraders_583510(int* out)
{
    int n = 0;
    *out = 0;
    for (int i = 0; i < list_f8.count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!u || !u->Get_52BDA0())
            continue;
        if (u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Id_5BF820() != 0x25a)
            continue;
        int tid = u->Get_52BDA0()->Target_412C00();
        RGE_Action_Object* t = player_f4->info_f0->clock_8c->GetObject_5EA420(tid);
        if (t && t->master_08->cls_16 == 0x1b)
            (*out)++;
        n++;
    }
    return n;
}

// 0x583670 — search the same list for tag 108 and a matching value field.
MATCH_FUNC(0x583670)
char TribeTacticalAIModule::Contains_583670(int a2)
{
    int* v2 = *(int**)((char*)this + 661*4);   // groups_a1c next (+0xA54)
    int* v3 = (int*)this + 647;
    while (v2 != v3 && v2) {
        if (*(int*)((char*)v2 + 72) == 108 &&
            *(int*)((char*)v2 + 252) == a2)
            return 1;
        v2 = *(int**)((char*)v2 + 56);
    }
    return 0;
}

// 0x5836B0 — garrison into building b (or the first 0x6D object) when it is
// above 20% hit points and threat is within its range - 0.5: up to min(20,
// free capacity) live candidates (list +0xF8) within 8 tiles that are not
// busy on task 0x258 (unless 0x2BC with 0x5BFA50 <= 50), via commander 0x58E4A0.
// Matched by walking the list through a pointer local (`l = &list_f8`):
// the strength-reduced read then comes out as [offset+data] like the
// original (units[n++] fixed the frame/store order).
MATCH_FUNC(0x5836B0)
void TribeTacticalAIModule::Garrison_5836B0(RGE_Action_Object* b, RGE_Action_Object* threat)
{
    if (!b || !threat)
        return;
    T5836B0Obj* m;
    if (b->master_08->cls_16 == 0x6d)
        m = (T5836B0Obj*)b;
    else
        m = (T5836B0Obj*)player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!m)
        return;
    if (!(m->type_08->hit_points_2a * 0.2f < m->hp_30))
        return;
    float d = m->Dist_52B460(threat);
    if (m->Range_128() - 0.5f < d)
        return;
    int have = m->units_24 == 0 ? 0 : m->units_24->count_4;
    int room = 20;
    if (m->type_08->garrison_capacity_30 - have <= 20)
        room = m->type_08->garrison_capacity_30 - have;
    int n = 0;
    RGE_Action_Object* units[20];
    T629C5CList* l = &list_f8;
    for (int i = 0; i < l->count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(l->AtG(i));
        if (!u || u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Id_5BF820() == 0x258
            && (u->Get_52BDA0()->Id_412BD0() != 0x2bc || u->Get_52BDA0()->M_5BFA50() > 50))
            continue;
        if (u->Dist_52B460((RGE_Action_Object*)m) <= 8.0f) {
            units[n++] = u;
            if (n >= room)
                break;
        }
    }
    if (n > 0)
        player_f4->info_f0->clock_8c->cmd_68->Order_58E4A0(units, n, 5, 0, (RGE_Action_Object*)m, -1.0f, -1.0f, -1);
}

// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
MATCH_FUNC(0x583930)
void TribeTacticalAIModule::Garrison_583930()
{
#ifndef MATCHED_NATIVE
    int n = player_f4->list_1990.count;
    for (int i = 0; i < n; i++) {
        int id = player_f4->list_1990.AtG(i);
        T583930Obj* b = ((T583930Obj*)((T583930InfoW*)player_f4->info_f0)->world_8c->GetObject_5EA420(id));
        if (!b || b->state_48 > 2 || !b->units_24 || b->units_24->count_4 < 1 || b->Busy_104())
            continue;
        int m = player_f4->list_36d8.count;
        int found = 0;
        for (int j = 0; j < m; j++) {
            int eid = player_f4->list_36d8.AtG(j);
            T583930Obj* e = ((T583930Obj*)((T583930InfoW*)player_f4->info_f0)->world_8c->GetObject_5EA420(eid));
            if (!e || e->state_48 > 2)
                continue;
            char s = e->Sees_FC(player_f4->info_f0);
            if (!s)
                continue;
            if (s == (char)0x80 && !e->type_08->fog_visibility_6d)
                continue;
            float range = b->Range_128();
            if (range < 1.0f)
                range = b->type_08->line_of_sight_2c;
            if (b->Dist_52B460(e) <= range) {
                found = 1;
                break;
            }
        }
        if (found)
            continue;
        for (int k = 0; k < b->units_24->count_4; k++) {
            T583930Obj* u = ((T583930Obj**)b->units_24->data_0)[k];
            if (u && u->f180 <= 0
                && u->owner_0c->player_id == player_f4->info_f0->id_9c
                && u->type_08->cls_16 != 0x3b) {
                T583930InfoW* info = (T583930InfoW*)player_f4->info_f0;
                ((T583930Cmd*)info->world_8c->sim_68)->Order_58E5E0(&b, 1, -1.0f, -1.0f, 3, u->id_04);
            }
        }
    }
#endif
}

// 0x583C40 — push every idle (action id -1) live unit of list within range of
// src out to dist tiles away from src along the src->unit direction.
MATCH_FUNC(0x583C40)
void TribeTacticalAIModule::Scatter_583C40(RGE_Action_Object* src, T629C5CList* list, float range, float dist)
{
    if (!src || list->count <= 0)
        return;
    for (int i = 0; i < list->count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list->AtG(i));
        if (!o || !o->Get_52BDA0() || o->state_48 > 2 || o->Get_52BDA0()->Id_5BF820() != -1)
            continue;
        if (src->Dist_52B460(o) <= range) {
            float dx = o->world_x_38 - src->world_x_38;
            float dy = o->world_y_alias_3c - src->world_y_alias_3c;
            float d = dx * dx + dy * dy;
            if (d >= 1e-7f) {
                float inv = (float)(1.0 / sqrt(d));
                Order_57BED0(o->id_04, inv * dx * dist + o->world_x_38, inv * dy * dist + o->world_y_alias_3c, 0.0f, 50);
            }
        }
    }
}

MATCH_FUNC(0x583DD0)
void TribeTacticalAIModule::Scatter_583DD0(int id)
{
    unsigned int now = player_f4->info_f0->clock_8c->time_10;
    if (now - time_109c < 3000)
        return;
    time_109c = now;
    RGE_Action_Object* o = player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return;
    T629C5CList* list = o->master_08->id_10 == 0x2d ? &list_148 : &list_118;
    float d = o->master_08->id_10 == 0x2d ? g_629d88 : g_629d84;
    Scatter_583C40(o, list, g_629d80, d);
}

// 0x583E60 — at most every 3 s: when the map (+0x34, 0x481740) reports 2 at
// object id's tile, stop it there (commander +0x68) and scatter lists +0x118
// and +0xF8 5 tiles away from it.
MATCH_FUNC(0x583E60)
void TribeTacticalAIModule::ScatterFrom_583E60(int id)
{
    unsigned int now = player_f4->info_f0->clock_8c->time_10;
    if (now - time_1098 < 3000)
        return;
    time_1098 = now;
    RGE_Action_Object* o = player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return;
    if (player_f4->info_f0->clock_8c->map_34->TerrainAt_481740((int)o->world_x_38, (int)o->world_y_alias_3c) != 2)
        return;
    player_f4->info_f0->clock_8c->cmd_68->Order_58E5E0(&o, 1, o->world_x_38, o->world_y_alias_3c, 0, -1);
    Scatter_583C40(o, &list_118, 2.0f, 5.0f);
    Scatter_583C40(o, &list_f8, 2.0f, 5.0f);
}

// 0x583F60 — cdecl predicate on an object's master class word (+0x08 -> +0x16):
// true for classes 0x15, 2, 0x14, 0x16, 0x35 (caller: 0x587A20).
MATCH_FUNC(0x583F60)
int IsClass_583F60(char* p)
{
    short id = *(short*)(*(char**)(p + 8) + 0x16);
    if (id == 0x15 || id == 2 || id == 0x14 || id == 0x16 || id == 0x35)
        return 1;
    return 0;
}
