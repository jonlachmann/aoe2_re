// tribe_player.cpp: TU268 of the original link order (0x59BC60-0x5A5C50), low confidence; name: inferred: core vt:0x62B5A0 TRIBE_Player.
// Classes: vt:0x62B5A0 vt:0x62B750 nv:0x59E300 nv:0x4AC3E0 nv:0x5A4D90 nv:0x5A5310; TRIBE_Player
// Assembled by Scripts/tu_move.py from Source/app/C_vt61D890.cpp, Source/sim/C_cluster_456360.cpp, Source/sim/C_vt62B5A0.cpp, Source/sim/C_vt62B750.cpp, Source/ui/C_vt622368.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62B5A0.cpp
#include "C_vt62B5A0.hpp"
#include "ui/C_mouseptr.hpp"
#include "globals.hpp"
#include "game/C_cluster_422A40.hpp"
#include "crt/crt_callees.hpp"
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

// Types used by 0x5A0F60.
struct T5A0F60Proto {
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16
    char pad_18[0x1fa - 0x18];
    short field_1fa;              // +0x1FA
};
struct T5A0F60Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    T5A0F60Proto* proto_08;       // +0x08
};
class T5A0F60List {
public:
    void UnitCreated_5502B0(T5A0F60Obj* obj, int flag);
};
class T5A0F60View {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Add_40(T5A0F60Obj* obj);   // slot +0x40
    char pad_04[0x104 - 4];
    T5A0F60List list_104;         // +0x104
};
class T5A0F60Set {
public:
    void Add_499D90(T5A0F60Obj* obj);
};
struct T5A0F60Game {
    char pad_00[0x29];
    unsigned char mode_29;        // +0x29
};
#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt

class S5A02C0Row {
public:
    char pad_00[0x5a];
    unsigned char field_5a;
};

// 0x59D7F0 — tail-call forwarder to 0x4AC4B0.
extern void sub_4AC4B0();

// 0x5A10E0 — thiscall wrapper around the cdecl helper at 0x55A0D0.
extern void __cdecl sub_55A0D0(int a1);

// Scalar deleting destructor wrappers.

// 0x580B20 — the dword at +0x3F8 (argument unused).
#include "ui/C_cluster_4ED280.hpp"
#include "crt/win32_imports.hpp"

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
struct T59BC60Game { char pad_00[0x1f4]; void* techsrc_1f4; };
class T59BC60Tech { public: T59BC60Tech(int fd, void* src, void* player, int flag); char pad_00[0x10]; };  // 0x5900E6
class T59BC60Res { public: T59BC60Res(void* owner, int fd); char pad_00[0xcc]; };                         // 0x538660
class T59BC60Ai { public: T59BC60Ai(int id, char* name, void* player, int fd); char pad_00[0x52fc]; };    // 0x56AC30
class T59BC60Set { public: T59BC60Set(); char pad_00[0x10]; };                                            // 0x499CA0
class B59BC60 {
public:
    B59BC60(int fd, T59BC60Game* g, int a3);   // 0x4A9FD0 base player load ctor
    virtual ~B59BC60();                         // 0x4AAB20
    int f_04;                     // +0x04
    char pad_08[0x98 - 8];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    unsigned char b_a0;           // +0xA0
    char pad_a1[0xa8 - 0xa1];
    float* attr_a8;               // +0xA8
    char pad_ac[0x102c - 0xac];
};
class C_vt62B5A0_59BC60 : public B59BC60 {
public:
    C_vt62B5A0_59BC60(int fd, T59BC60Game* g, int a3);
    ~C_vt62B5A0_59BC60();         // 0x59CBE0 (defined there on its own view)
    T59BC60Tech* tech_102c;       // +0x102C
    int f_1030;                   // +0x1030
    int f_1034;                   // +0x1034
    int f_1038;                   // +0x1038
    int f_103c;                   // +0x103C
    unsigned char b_1040;         // +0x1040
    char pad_1041[3];
    int f_1044;                   // +0x1044
    int f_1048;                   // +0x1048
    int f_104c;                   // +0x104C
    unsigned char b_1050;         // +0x1050
    char pad_1051[3];
    int f_1054;                   // +0x1054
    int f_1058;                   // +0x1058
    void* alerts_105c;            // +0x105C
    int f_1060;                   // +0x1060
    float f_1064;                 // +0x1064 (float: 0x59D370 fadd/fst)
    T59BC60Ai* view_1068;         // +0x1068
    char pad_106c[0x166c - 0x106c];
    float f_166c;                 // +0x166C
    float f_1670;                 // +0x1670
    T59BC60Res* res_1674;         // +0x1674
    int f_1678;                   // +0x1678
    int f_167c, f_1680, f_1684, f_1688, f_168c, f_1690, f_1694, f_1698;   // +0x167C
    int arr_169c[9];              // +0x169C
    TRIBE_Tech_Tree* obj_16c0;   // +0x16C0
    unsigned char b_16c4;         // +0x16C4
    unsigned char b_16c5;         // +0x16C5
    unsigned char stance_16c6[9]; // +0x16C6
    unsigned char b_16cf[9];      // +0x16CF
    unsigned char b_16d8[9];      // +0x16D8
    char pad_16e1[3];
    TB5Slot slots_16e4[9];        // +0x16E4
    char pad_1b64[0x1bac - 0x1b64];
    short ally_1bac;              // +0x1BAC
    char buf_1bae[20];            // +0x1BAE
    char buf_1bc2[20];            // +0x1BC2
    char pad_1bd6[2];
    T59BC60Set* set_1bd8;         // +0x1BD8
    char pad_1bdc[0x1bfc - 0x1bdc];
    unsigned char b_1bfc;         // +0x1BFC
    char pad_1bfd[3];
    T59BC60Set* set_1c00;         // +0x1C00
    int count_1c04;               // +0x1C04
    int f_1c08, f_1c0c, f_1c10, f_1c14, f_1c18, f_1c1c, f_1c20, f_1c24;   // +0x1C08
    float f_1c28;                 // +0x1C28
    int f_1c2c;                   // +0x1C2C
    int f_1c30;                   // +0x1C30
};
#endif

class Td59cbe0 {
public:
    void Other_59cbe0();
};

#ifndef MATCHED_NATIVE
// 0x59C600 — tribe player constructor (new game): base player ctor 0x4AA600,
// cleared diplomacy/message slots, the +0x164 object (0x5DD260), the AI
// (0x56A880, computer players on the host; rand state kept around it), the
// three object lists and the +0x88 object for a full player, default stances
// to every other player, a fresh tech tree (0x59030F), tech-link object
// (0x591C10), resource tracker (0x538660), two object sets, civ bonuses and
// the tech refresh. Local views as for 0x59BC60.
class T59C600Civ { public: void M_595B60(short civ, void* p); };
struct T59C600World {
    char pad_00[0x34];
    int f_34;                     // +0x34
    char pad_38[0x48 - 0x38];
    short count_48;               // +0x48 player count
    char pad_4a[0x58 - 0x4a];
    T59C600Civ* civ_58;           // +0x58
    char pad_5c[0x1f4 - 0x5c];
    void* techsrc_1f4;            // +0x1F4
    char pad_1f8[0x29c - 0x1f8];
    void* links_29c;              // +0x29C
};
struct T59C600Info { char pad_00[0x2a]; short civ_2a; };
class T59C600Obj164 { public: T59C600Obj164(void* player, int n); char pad_00[0x14]; };      // 0x5DD260
class T59C600Ai { public: T59C600Ai(int a1, int id, char* name, void* player, int a5, int a6, int a7); char pad_00[0x52fc]; };  // 0x56A880
class T59C600List { public: T59C600List(int size, int grow); char pad_00[0x18]; };          // 0x59BB70
class T59C600Obj88 { public: T59C600Obj88(int a1, void* player); char pad_00[0x38]; };      // 0x5DD890
class T102CPlayerTech { public: T102CPlayerTech(void* src, void* player, int flag); char pad_00[0x10]; void Sweep_591290(); };  // 0x59030F
class T59C600Links { public: T59C600Links(void* src, int a2); char pad_00[0x2c]; void ApplyCiv_593D30(void* p); };      // 0x591C10
class T59C600Res { public: T59C600Res(void* owner, int fd); char pad_00[0xcc]; };           // 0x538660
class T59C600Set { public: T59C600Set(); char pad_00[0x10]; };                               // 0x499CA0
class B59C600 {
public:
    B59C600(T59C600World* w, T59C600Info* info, int a3, int a4, int a5, int a6);   // 0x4AA600
    virtual ~B59C600();           // 0x4AAB20
    int f_04;                     // +0x04
    char pad_08[0x78 - 8];
    T59C600List* list_78;         // +0x78
    T59C600List* list_7c;         // +0x7C
    T59C600List* list_80;         // +0x80
    char pad_84[4];
    T59C600Obj88* obj_88;         // +0x88
    T59C600World* world_8c;       // +0x8C
    char pad_90[0x98 - 0x90];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    unsigned char b_a0;           // +0xA0
    char pad_a1[0x164 - 0xa1];
    T59C600Obj164* obj_164;       // +0x164
    char pad_168[0x102c - 0x168];
};
class C_vt62B5A0_59C600 : public B59C600 {
public:
    C_vt62B5A0_59C600(T59C600World* w, T59C600Info* info, int a3, int a4, int a5,
                      char computer, char full, int a8, int a9, int a10);
    ~C_vt62B5A0_59C600();         // 0x59CBE0 (defined there on its own view)
    void New84_5A23B0();
    void SetStance_5A47A0(int p, int v);
    void SetA_5A4800(int p, int v);
    void SetB_5A4820(int p, int v);
    T102CPlayerTech* tech_102c;       // +0x102C
    int f_1030;                   // +0x1030
    int f_1034;                   // +0x1034
    int f_1038;                   // +0x1038
    int f_103c;                   // +0x103C
    unsigned char b_1040;         // +0x1040
    char pad_1041[3];
    int f_1044;                   // +0x1044
    int f_1048;                   // +0x1048
    int f_104c;                   // +0x104C
    unsigned char b_1050;         // +0x1050
    char pad_1051[3];
    int f_1054;                   // +0x1054
    int f_1058;                   // +0x1058
    void* alerts_105c;            // +0x105C
    int f_1060;                   // +0x1060
    float f_1064;                 // +0x1064 (float: 0x59D370 fadd/fst)
    T59C600Ai* view_1068;         // +0x1068
    char pad_106c[0x166c - 0x106c];
    float f_166c;                 // +0x166C
    float f_1670;                 // +0x1670
    T59C600Res* res_1674;         // +0x1674
    int f_1678;                   // +0x1678
    int f_167c, f_1680, f_1684, f_1688, f_168c, f_1690, f_1694, f_1698;   // +0x167C
    int arr_169c[9];              // +0x169C
    T59C600Links* obj_16c0;       // +0x16C0
    unsigned char b_16c4;         // +0x16C4
    unsigned char b_16c5;         // +0x16C5
    unsigned char stance_16c6[9]; // +0x16C6
    unsigned char b_16cf[9];      // +0x16CF
    unsigned char b_16d8[9];      // +0x16D8
    char pad_16e1[3];
    TB5Slot slots_16e4[9];        // +0x16E4
    int arr_1b64[9];              // +0x1B64
    int arr_1b88[9];              // +0x1B88
    short ally_1bac;              // +0x1BAC
    char buf_1bae[20];            // +0x1BAE
    char buf_1bc2[20];            // +0x1BC2
    char pad_1bd6[2];
    T59C600Set* set_1bd8;         // +0x1BD8
    int f_1bdc, f_1be0, f_1be4, f_1be8, f_1bec, f_1bf0, f_1bf4, f_1bf8;   // +0x1BDC
    unsigned char b_1bfc;         // +0x1BFC
    char pad_1bfd[3];
    T59C600Set* set_1c00;         // +0x1C00
    int count_1c04;               // +0x1C04
    int f_1c08, f_1c0c, f_1c10, f_1c14, f_1c18, f_1c1c, f_1c20, f_1c24;   // +0x1C08
    float f_1c28;                 // +0x1C28
    int f_1c2c;                   // +0x1C2C
    int f_1c30;                   // +0x1C30
};
#endif
#ifndef MATCHED_NATIVE
// 0x59CBE0 — destructor body: free the tech tree (+0x102C, dtor 0x590381),
// the +0x16C0 object (dtor 0x592960), the AI (+0x1068, virtual), the
// resource tracker (+0x1674, dtor 0x5387B0), the two +0x1BD8/+0x1C00 lists
// (cleared by 0x499D50 first, dtor 0x499CC0) and the +0x105C chain, then the
// base player dtor 0x4AAB20.
class T59CBE0Tech { public: ~T59CBE0Tech(); };      // 0x590381
class T59CBE0Obj16C0 { public: ~T59CBE0Obj16C0(); };   // 0x592960
class T59CBE0Ai { public: virtual ~T59CBE0Ai(); };
class T59CBE0Res { public: ~T59CBE0Res(); };        // 0x5387B0
class T59CBE0List { public: ~T59CBE0List(); void Clear_499D50(); };   // 0x499CC0
class B59CBE0 {
public:
    virtual ~B59CBE0();           // 0x4AAB20
    char pad_04[0x102c - 4];
};
class C_vt62B5A0_59CBE0 : public B59CBE0 {
public:
    T59CBE0Tech* tech_102c;       // +0x102C
    char pad_1030[0x105c - 0x1030];
    TB5Alert* chain_105c;      // +0x105C
    char pad_1060[0x1068 - 0x1060];
    T59CBE0Ai* ai_1068;           // +0x1068
    char pad_106c[0x1674 - 0x106c];
    T59CBE0Res* res_1674;         // +0x1674
    char pad_1678[0x16c0 - 0x1678];
    T59CBE0Obj16C0* obj_16c0;     // +0x16C0
    char pad_16c4[0x1bd8 - 0x16c4];
    T59CBE0List* list_1bd8;       // +0x1BD8
    char pad_1bdc[0x1c00 - 0x1bdc];
    T59CBE0List* list_1c00;       // +0x1C00
    ~C_vt62B5A0_59CBE0();
};
#endif

// 0x59CD30 — create an object of master id at (x, y, z) through the
// master's slot +0x1C (ids reserved for scenario/terrain objects give 0):
// state >= 7 finishes it (slot +0x70), 3..6 slot +0x74, else sets its hit
// points (slot +0xC0 for types > 0x1E, the +0x35 byte otherwise); a type
// 0x50 in state 2 also gets 0x52F5D0(10000).
class T59CD30Proto {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual TB5Obj* Make_1C(TRIBE_Player* p, float x, float y, float z);   // +0x1C
    unsigned char type_04;        // +0x04
};

// 0x59CE70 — TRIBE_Player save: the base player save (0x4AC4E0), then the
// player fields, tech tree, resource tracker, the nine per-player
// diplomacy/message slots (text as a length byte + bytes), the claimed
// slots, the counters and the tech-link object (0x593590), and, for a
// computer player, whether an AI follows plus the AI itself (slot +0x3C).
// Sections are separated by the marker byte at 0x65CA24.
#include "ui/C_vt622368.hpp"
class T59CE70Links { public: void Save_593590(int fd); };
class T59CE70Ai {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual void Save_3C(int fd);    // +0x3C
};
extern char g_65ca24;              // save section marker
#define P59CE70(o) ((char*)this + (o))
#undef P59CE70

// 0x59D370 — per-tick player update: run whole 1.0 s steps of the
// accumulated world time (resource tracker, score attribute +0x58, +0xB0
// clamp, 9 timed slots, alert node countdown with sound/chat), then the
// defeat test over the object list; afterwards the base update, the
// current-player check and the end-of-turn view notification.
class T59D370View { public: void AddPing_5C3260(TB5Obj* o, int a2); };
#include "ui/C_scr_game.hpp"   // folded: T59D370Main
class T59D370ViewVt {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void EndTurn_30(int a);
};
extern int __cdecl sprintf_5FCE14(char* buf, const char* fmt, ...);

// 0x59DAC0 — base 0x4AB660, then map every other player's diplomacy
// 0x59D890 — load: the base player load 0x4AB2C0, the version-dependent
// stock attributes, then a new tech tree (read from fd up to version 1.03,
// else built fresh and the civ bonuses / tech links / scenario tech state
// applied), refreshed through 0x591290.
#include "sim/C_cluster_593D30.hpp"
class T59D890Tech {
public:
    T59D890Tech(int fd, void* src, void* player, int flag);   // 0x5900E6
    T59D890Tech(void* src, void* player, int flag);           // 0x59030F
    ~T59D890Tech();                                            // 0x590381
    char pad_00[0x10];
};
#include "sim/C_vt62AF98.hpp"
class T59D890Scen { public: int M_5C1A30(int a); void ApplyPlayerLists_5C21F0(TRIBE_Player* p); };
struct T59D890World {
    char pad_00[0x58];
    TRIBE_Tech* civ_58;           // +0x58
    char pad_5c[0x6c - 0x5c];
    T59D890Scen* scen_6c;         // +0x6C
    char pad_70[0x1f4 - 0x70];
    void* techsrc_1f4;            // +0x1F4
};

// 0x59DB40 — load the player's objects: the master table (count, pointers,
// then each present master through 0x59DF30), the +0x88 / +0x164 helpers,
// the three object lists (+0x78/+0x7C/+0x80, sized by gaia or not) and the
// +0x1C00 set of finished buildings with a +0x1FA link. Files from version
// 10.55 carry a marker byte (g_75fc58) between the sections.
extern char g_75fc58;
class T59DB40Obj88 { public: T59DB40Obj88(int fd, RGE_Game_World* w); char pad_00[0x38]; };     // 0x5DD960
class T59DB40Obj164 { public: T59DB40Obj164(int fd, TRIBE_Player* p); char pad_00[0x14]; };  // 0x5DD310
class T59DB40List {
public:
    T59DB40List(int size, int grow);   // 0x59BB70
    void Load_49A1A0(int fd, RGE_Game_World* w);
    char pad_00[0x18];
};
#define B5_MARK(fd) if (g_6611fc >= 10.55f) sub_4BE980(fd, &g_75fc58, 1)
#undef B5_MARK

// 0x59DF30 — load master i of the given kind: buildings (0x50), living
// units (0x46) and doppelgangers (0xF) get their tribe master class (from
// 10.8 with the civ's sound/graphics set world +0x54[civ]->+0x1C), the rest
// go to the base loader 0x4ABBD0.
// Every case ends in `break` (not `return`): that gives the original's two
// alternating null/store exit copies (hint from 0x4ABBD0, W6-3).
class T59DF30Civ { public: char pad_00[0x1c]; int set_1c; };
#include "engine-late/C_vt62D238.hpp"   // folded: T59DF30World, T5A02F0World, T5A2800World
class T59DF30Bldg { public: T59DF30Bldg(int fd, int set, int a, int b, int f); T59DF30Bldg(int fd, int a, int b, int f); char pad_00[0x214]; };   // 0x5962A0 / 0x5961B0
class T59DF30Unit { public: T59DF30Unit(int fd, int set, int a, int b, int f); T59DF30Unit(int fd, int a, int b, int f); char pad_00[0x1b8]; };   // 0x597B30 / 0x597A40
class T59DF30Dopp { public: T59DF30Dopp(int fd, int set, int a, int b, int f); T59DF30Dopp(int fd, int a, int b, int f); char pad_00[0xc4]; };    // 0x5990B0 / 0x598FB0

// 0x59E740 / 0x59E910 — build a calloc'd list of 0x28-byte entries (id, index,
// +0x2C/+0x54 word, three cost (kind, amount) pairs, two dwords) for the
// available techs (0x59E740, tech-tree status 1 and record +0x30 == kind) or
// master objects (0x59E910, +0x180 == kind; kind 0x76 may append 0x26D).
// The second 0x59E910 loop tests masters[0x26D]->+0x5B, not masters[i] (original).
struct T59E740Item {              // 0x28 bytes
    int id_00;                    // +0x00
    short idx_04;                 // +0x04
    short w_06;                   // +0x06
    short k0_08;                  // +0x08
    char pad_0a[2];
    float a0_0c;                  // +0x0C
    short k1_10;                  // +0x10
    char pad_12[2];
    float a1_14;                  // +0x14
    short k2_18;                  // +0x18
    char pad_1a[2];
    float a2_1c;                  // +0x1C
    int f_20;                     // +0x20
    int f_24;                     // +0x24
};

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
#ifndef MATCHED_NATIVE
class T59F250Cmd {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual void Cmd_18(int player, int a1, int a2, float a3, int a4);   // +0x18
};
#endif

// 0x59ED30 — queue master object id (0x58DA50) for the selection; 0xC7 uses
// selection kind 0x15, the rest kind 4 plus the slot +0x30 hook of type 0xD4
// (leader type +0x10C == 2) or 0x76.
#ifndef MATCHED_NATIVE
class T59ED30Proto { public: virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C(); virtual void V20();
    virtual void V24(); virtual void V28(); virtual void V2C(); virtual void Hook_30(TRIBE_Player* p); };
#endif

// 0x59F2A0 — repair command: our / allied / gaia damaged buildings (type
// 0x50), or mutually allied damaged objects of the repairable classes, with
// +0x48 < 3; the selection leader's slot +0xC8 result gets slot +0x30(this),
// then command 0x58E330.
#ifndef MATCHED_NATIVE
class T59F400Res { public: virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C(); virtual void V20();
    virtual void V24(); virtual void V28(); virtual void V2C(); virtual void Bind_30(TRIBE_Player* p); };
#endif
static inline int Hurt59F2A0(TB5Obj* t) { return (float)t->proto_08->hp_2a > t->hp_30; }

// 0x59FD70 — place the player's start: with no objects yet, drop a town
// centre (0x6D, or 0x1BC when +0x148 is set) at a random free spot (5000
// tries), centre the view on it, give it 10000 hp-units and scatter +0x150
// villagers (0x53 / 0x125) within 3 tiles; with objects, centre on the
// existing town centre. Player 1 in a scenario with a camera start uses it.
class T59FD70Master {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual TB5Obj* Make_1C(TRIBE_Player* owner, float x, float y, int a4);
    virtual void V20();
    virtual char Blocked_24(TRIBE_Player* owner, float x, float y, int a4, int a5,
                            int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    char pad_04[0x34 - 4];
    float sx_34;                  // +0x34
    float sy_38;                  // +0x38
};

// 0x5A01F0 — add the (full-price) cost of master object id to a resource
// accumulator (0x4118E0 per pair).
class T5A01F0Out { public: void Add_4118E0(int kind, int amount); };

// 0x5A02F0 — turn the player into a computer player: create the AI object
// (0x56A880), name it, then feed its knowledge base every visible tile
// (0x55EB20) and the objects there (0x55FF90: own type-0x19 objects; gold
// (class 0xF) within 30 and class 5 within 100 tiles of the town center
// 0x6D when there is one), add the player's own objects (+0x40) and start
// the plan (+0x3818 slot +0x30).
extern "C" int __cdecl abs(int);
extern char g_662be0[];

#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
struct T5A02F0Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    RGE_Master_Static_Object* proto_08;       // +0x08
    void* owner_0c;               // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0xa8 - 0x40];
    int f_a8;                     // +0xA8
};
struct T5A02F0Tile {              // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0xe];
    T5A02F0Obj** objs_14;         // +0x14
    char pad_18[4];
};
#include "ui/C_vt6213C0.hpp"   // folded: T5A02F0Map
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710
struct T5A02F0List {
    char pad_00[4];
    T5A02F0Obj** items_04;        // +0x04
    int count_08;                 // +0x08
    T5A02F0Obj* Find_49A920(int type, float x, float y, int a4, int a5, int a6);
};
class T5A02F0Know { public: void Clear_55EB20(int x, int y); void NoteObject_55FF90(T5A02F0Obj* o, int a); };
class T5A02F0Plan {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void Start_30(int a);   // +0x30
};
class T5A02F0Ai {
public:
    T5A02F0Ai(int a, int id, char* name, void* player, char* s1, char* s2, char* s3);   // 0x56A880
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void Add_40(T5A02F0Obj* o);   // +0x40
    char pad_04[0x1658 - 4];
    T5A02F0Know know_1658;        // +0x1658
    char pad_1659[0x3818 - 0x1659];
    T5A02F0Plan plan_3818;        // +0x3818
    char pad_381c[0x52fc - 0x381c];
};
class Cv_5A02F0 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28();
    virtual void Name_2C(char* a, char* b, char* c, int d, int e);   // +0x2C
    int f_04;                     // +0x04
    char pad_08[0x78 - 8];
    T5A02F0List* list_78;         // +0x78
    char pad_7c[0x88 - 0x7c];
    VisGrid* vis_88;           // +0x88
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0x98 - 0x90];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    unsigned char b_a0;           // +0xA0
    char pad_a1[0x1068 - 0xa1];
    T5A02F0Ai* ai_1068;           // +0x1068
    void MakeAi_5A02F0();
};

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
typedef void (__cdecl *FnLog5A0EE0)(void* m, char* s);
#endif

// 0x5A10F0 / 0x5A1310 — allocate a 4-byte holder for a1, hand it to the
// world's +0x68 manager (58DB40 / 43D7B0) as (id_9c, holder, 1, a2, a3, a4, a5),
// then free it. 0x5A1240 is the same manager call without a holder (58D8D0).

// 0x5A1150 / 0x5A11B0 — seven-argument +0x1068 view forwards: 0x58DD40 with a
// fresh 4-byte holder carrying a1, then free it; and the +0x104 list entry
// 0x550600 followed by the +0x1658 object update 0x408650 when a6 > 10000.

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

struct T5A2800Player {
    char pad_00[0x9C];
    int id_9C;                    // +0x9C
};

struct T5A2800Attr {
    char pad_00[0x30];
    float amount_30;              // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char b_48;           // +0x48
};

struct T5A2800Obj {
    char pad_00[8];
    RGE_Master_Static_Object* master_08;     // +0x08
    T5A2800Player* player_0C;     // +0x0C
    char pad_10[0x30 - 0x10];
    float amount_30;              // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char b_48;           // +0x48
    char pad_49[0x4E - 0x49];
    unsigned char kind_4E;        // +0x4E
    char pad_4F[0xA8 - 0x4F];
    T5A2800Attr* attr_A8;         // +0xA8
    char pad_AC[0xB0 - 0xAC];
    RGE_Master_Static_Object* master_B0;     // +0xB0
    int owner_B4;                 // +0xB4
    char pad_B8[0x1C4 - 0xB8];
    T5A2800Obj* inner_1C4;        // +0x1C4
};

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

struct T5A2800Res {
    char pad_00[0x6C];
    float f_6C;                   // +0x6C
    float f_70;                   // +0x70
};

class T5A2800Self {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8();
    virtual void Vac_AC();        // slot +0xAC

    char pad_04[0x8C - 4];
    RGE_Game_World* world_8C;       // +0x8C
    char pad_90[0x9C - 0x90];
    int player_9C;                // +0x9C
    char pad_A0[0xA8 - 0xA0];
    T5A2800Res* res_A8;           // +0xA8
    char pad_AC[0xD8 - 0xAC];
    int stance_D8[0x5C];          // +0xD8
    int flags_248;                // +0x248
    int alt_24C;                  // +0x24C
};

#endif

// 0x5A19C0 — player notification (vtable): codes 0x201/0x212 raise or
// refresh an "under attack" alert node (+0x105C list, merged within 10
// tiles of an existing node from the same attacker), 0x206/0x207/0x20C post
// game notifications; then forward to the view slot +0x18C, with the RNG
// state preserved around it.
class T5A19C0Act { public: int Target_412C00(); };
#include "globals.hpp"

// 0x5A3F60 — buy the enemy-reveal for 400 gold (attribute 3): every allied
// player gets a type-0x2B9 marker at each non-allied player's type-0x1B2
// object (or its +0x20 parent), with the local sound and a map ping.
class TB5Map30 { public: void AddPing_5C3260(TB5Obj* o, int notify); };

// 0x5A4840 — diplomacy message from player: when seq matches the slot,
// fill the slot (sender, ticks, game time, stance changes, text), bump the
// sequence and copy it into the sender's slot of player; a = 0 answers it at
// once (flag 2, local sound + screen refresh), else 0x5A4A60 with code 3.
#include "ui/C_scr_game.hpp"

#include <math.h>

// 0x5A5340 — upgrade an object to its +0x1FA type (slot +0x5C); live
// objects (+0x3C > 0) then refresh (slot +0x74) the up to 25 objects 0x531D80
// lists and stamp +0x114 with the world time.
extern int g_75fbec[25];

#undef P59CE70
#undef B5_MARK
#undef P59E910

// ---- from Source/sim/C_cluster_456360.cpp
#include "C_cluster_456360.hpp"
#include "ui/C_vt622368.hpp"
#include "sim/C_vt62B5A0.hpp"
#include "app/C_cluster_40F0C0.hpp"

// 0x551B90 / 0x552300 / 0x552AE0: cdecl free functions (AI rule engine) that expand a
// player wildcard (-101..-111 "any-*" -> remember the first player whose
// callback succeeds in g_ej_740b00[k]; -201..-205 "every-*") over the players
// of the world at 0x741F70, relative to the current player at 0x741F68.
// No owning class; kept here because 0x5532F0 directly follows them, and so do
// the rule-engine fact functions 0x553540..0x5569A0 (cdecl, reached only through
// the fact table, compare a player/AI value against an operand with op 0..5).

// The player (world players[] and the current player at 0x741F68).
class RGE_Master_Static_Object;
class EJ_Obj84 { public: int Get_4A2060(); };
class EJ_Player552 {
public:
    char pad_00[0x74];
    class RGE_Master_Static_Object** types_74; // +0x74 type-object pointer array
    char pad_78[0x84 - 0x78];
    EJ_Obj84* obj_84;        // +0x84
    char pad_88[0x9c - 0x88];
    int id;                  // +0x9c
    char pad_a0[0xa2 - 0xa0];
    unsigned char fa2;       // +0xa2
    unsigned char fa3;       // +0xa3
    char pad_a4[0xa8 - 0xa4];
    float* attrs;            // +0xa8 attribute/resource values
    char pad_ac[0x155 - 0xac];
    unsigned char b155;      // +0x155
    char pad_156[0x2d0 - 0x156];
    short counts_2d0[754];   // +0x2d0
    short total_8b4;         // +0x8b4
    char pad_8b6[0x974 - 0x8b6];
    short counts_974[754];   // +0x974
    short total_f58;         // +0xf58
    char pad_f5a[0x1018 - 0xf5a];
    short f1018;             // +0x1018
    short f101a;             // +0x101a
    short f101c;             // +0x101c
    short f101e;             // +0x101e
    char pad_1020[0x102c - 0x1020];
    class T59C600Tech* list_102c; // +0x102c
    char pad_1030[0x1068 - 0x1030];
    char* ai_1068;           // +0x1068 AI player object
    char pad_106c[0x1674 - 0x106c];
    struct EJ_Tbl554* tbl_1674; // +0x1674
    int M_5A4D90(int id, int* out, int a, int b);
    int IsActive_48F970();
    char Stance_4AD440(int player);
    int Has_4AB180(int id);
    char Can_59F7F0(int id, int a, float f, int b, int c, int d);
    int Count_5A4E00(int id, int a);
    float Get50_4AECC0(int id);
    int Can_5A4D40(int id, int a, int b);
    int Can_59FA90(int a, int b);
};
#include "types/sim/T59C600Tech.h"   // folded: EJ_List552, T449290Tree, T514980Tech, T514Tech, Tech52DD40
typedef EJ_Player552 EJ_Me552;
class EJ_World552 {
public:
    char pad_00[0x10];
    unsigned time_10;        // +0x10 world time (ms)
    char pad_14[0x48 - 0x14];
    short numPlayers;        // +0x48
    char pad_4a[2];
    EJ_Player552** players;  // +0x4c
    char pad_50[0x200 - 0x50];
    int f200;                // +0x200
    EJ_Player552* Player(int i)
    {
        if (i < numPlayers && i >= 0)
            return players[i];
        return 0;
    }
};
struct EJ_Match552 { int player; int value; };

extern EJ_Me552* g_ej_741f68;
extern TAIRuleEngine* g_ai_rule_engine_741f6c;   // the expert-system context (0x40F0C0 cluster)
extern EJ_World552* g_ej_741f70;
extern EJ_Match552 g_ej_740b00[11];

typedef int (*EJ_Cb2)(int, int);

// The +0x40E4 attribute block of the current AI player (0x741F5C).
#include "sim/C_vt629C5C.hpp"
class TribeTacticalAIModule;
extern TribeTacticalAIModule* g_ej_741f5c;

// 0x551480 — the same wildcard expansion with a one-argument callback.
typedef int (*EJ_Cb1)(int);

typedef int (*EJ_Cb3)(int, int, int);

typedef int (*EJ_Cb4)(int, int, int, int);

// The AI info object (TribeInformationAIModule, the AI player's +0x1658 sub-object) the
// fact functions below query through 0x741F60.
class EJ_Info553 {
public:
    char pad_00[0x19c];
    struct Rec { int a, b, c, d; };
    Rec rec_19c[8];          // +0x19c per-player
    Rec rec_21c[8];          // +0x21c per-player
    char pad_29c[0x11bc - 0x29c];
    int f11bc;               // +0x11bc
    int f11c0;               // +0x11c0
    int f11c4;               // +0x11c4
    int f11c8;               // +0x11c8
    char pad_11cc[0x130c - 0x11cc];
    unsigned char b130c[0x18]; // +0x130c per-player flags
    int f1324;               // +0x1324
    int f1328;               // +0x1328
    int f132c;               // +0x132c
    int f1330;               // +0x1330
    int Map_560BE0(int id);
    int Map_560E10(int id);
    int Get_562EE0(int index);
    int Map_5612F0(int id);
    int Find_55F170(int id);
    int Find_55F1B0(int id);
    int Count_567B90(int player, int id);
    int Get_567BC0(int player);
    int Get_567BE0(int player);
    int Sum_5625F0(int index);
    struct EJ_Slot553* Open_5628D0(int index);
    int Find_562920(int index, int* a, int* b, int* c, int d);
    int Get_562550(int index);
    int Pct_562580(int index);
    int Ratio_5625B0(int index);
};
class EJ_Ctx553 {
public:
    int Get_5508F0(int id);
};
extern EJ_Info553* g_ej_741f60;
extern EJ_Ctx553* g_ej_741f64;
extern int g_ej_740af8;
extern int g_ej_741f88;
extern int g_ej_741f94;
extern int g_ej_741f8c;
extern int g_ej_741758[256];
extern unsigned char g_ej_740e58[][256];

int Fact_553F20(int player, int id, int op, int x);
int Fact_554110(int player, int id, int op, int x);
int Fact_555470(int player, int op, int x);
int Fact_555690(int player, int op, int x);
int Fact_555900(int player, int x);
int Fact_5551A0(int player, int id, int op, int x);
int Fact_5553A0(int player, int op, int x);
int Fact_556360(int player, int x);
int Fact_556650(int player, int x);

#define EJ_CMP(v, op, x) \
    { int r = 0; \
    switch (op) { \
    case 0: r = v < x; break; \
    case 1: r = v <= x; break; \
    case 2: r = v > x; break; \
    case 3: r = v >= x; break; \
    case 4: r = v == x; break; \
    case 5: r = v != x; break; \
    } \
    return r; }

struct EJ_Slot553 { char pad_00[0x14]; int f14; };
struct EJ_Obj554 { char pad_00[8]; unsigned f8; };
struct EJ_Tbl554 { EJ_Obj554* Find_539870(int i); };
int Fact_553E50(int player, int op, int x);
int Fact_554040(int player, int op, int x);

// The per-player body of 0x553F20 (an inline helper keeps the edi save
// after the wildcard dispatch, as in the original).
static inline int PlayerCount2d0_553F20(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v;
    if (id < -397 && id > -400) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += p->counts_2d0[i];
    } else {
        v = p->counts_2d0[id];
    }
    EJ_CMP(v, op, x)
}

static inline int PlayerCount974_554110(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v;
    if (id == 0x53) {
        v = p->total_f58;
        EJ_CMP(v, op, x)
    }
    if (id < -270 && id > -300) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += p->counts_974[i];
    } else {
        v = p->counts_974[id];
    }
    EJ_CMP(v, op, x)
}

extern int g_741f90;

#include "matched_mem.h"
extern int* g_741f68;

extern int g_741f78;

// sub_5548B0 (VA 0x5548B0) - cdecl: whether the dword at [global 0x741F60 +
// 0x104] equals the arg.
extern char* g_741F60;

class S5549A0Global {
public:
    char pad_00[0x2064];
    int field_2064;
};

extern S5549A0Global* g_741f60;

extern int g_741f80;
extern int g_741f84;

extern "C" int __cdecl sub_551480(int which, EJ_Cb1 cb);

// The per-player body of 0x5551A0 (inline helper: late ebp/edi save, as 0x553F20).
static inline int PlayerCount_5551A0(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int ally;
    if (g_ej_741f68->id == player
        || (!g_ej_741f68->Stance_4AD440(player) && !p->Stance_4AD440(g_ej_741f68->id)))
        ally = 1;
    else
        ally = 0;
    int v = 0;
    if (id < -397 && id > -400) {
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i)) {
            if (ally)
                v += p->counts_2d0[i];
            else
                v += g_ej_741f60->Count_567B90(player, i);
        }
    } else if (ally) {
        v = p->counts_2d0[id];
    } else {
        v = g_ej_741f60->Count_567B90(player, id);
    }
    EJ_CMP(v, op, x)
}

// The per-player body of 0x555CB0 (inline helper: late ebp save, as 0x5551A0).
static inline int PlayerCount974_555CB0(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int ally;
    if (g_ej_741f68->id == player
        || (!g_ej_741f68->Stance_4AD440(player) && !p->Stance_4AD440(g_ej_741f68->id)))
        ally = 1;
    else
        ally = 0;
    int v;
    if (id == 0x53) {
        if (ally) {
            v = p->total_f58;
            EJ_CMP(v, op, x)
        }
        v = g_ej_741f60->Count_567B90(player, 0x53);
        EJ_CMP(v, op, x)
    }
    if (id < -270 && id > -300) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i)) {
            if (ally)
                v += p->counts_974[i];
            else
                v += g_ej_741f60->Count_567B90(player, i);
        }
    } else if (ally) {
        v = p->counts_974[id];
    } else {
        v = g_ej_741f60->Count_567B90(player, id);
    }
    EJ_CMP(v, op, x)
}

extern int g_741f7c;

// sub_5562A0 (VA 0x5562A0) - cdecl: whether global table 0x740B54[id]
// equals the second arg, for id in [1,0x100].
extern int g_740B54[];

// 0x5566D0 — AI script fact: entry (current player id +0x9C, b) of the
// 0x741F58 table (0x411B40).
#include "app/S411A40.hpp"   // folded: EJ_Obj55A440, S5566D0Table
extern TAIScriptTimers* g_741f58;

extern int* g_741f5c;

// 0x5575D0 — register the AI rule-script vocabulary with the script parser
// (cdecl, called from C_TribeWorld::InitScripts_5C9A50): logic words,
// comparison operators, player wildcards and constants (0x40ECA0), and the
// fact/action functions above (0x40ECE0: kind 1 = fact, 2 = action; argc).
// Entries newer than script version 0.04..0.26 are gated on the loaded
// version at 0x741F9C.
#include "../app/C_cluster_40F0C0.hpp"
extern float g_ej_ver_741f9c;
class TRIBE_World;
int __cdecl False_409A10();          // COMDAT-folded `return 0` body
extern "C" bool __cdecl sub_555010(int v); // sim/C_cluster_551480.cpp

// 0x556D50 — refresh the rule engine's game-setup symbols: cache the game
// settings in 0x741F78..0x741F94, then (unless skip) define each player's
// my-player-number / my-civ / unique-unit constants and civ flag, and the map
// size, map type, victory, starting age, difficulty, population cap,
// resources and lock flags. With useTable the player contexts come from
// table[] (a guest pointer, -1 = none), otherwise from each active AI player (+0x3F48).
#include "sim/C_vt62C1E0.hpp"
extern int g_741f78, g_741f7c, g_741f80, g_741f84, g_741f88, g_741f8c, g_741f90, g_741f94;
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#else
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif

extern int g_ej_741f58;
extern int g_ej_741f98;
extern int g_ej_741f9c;
extern int g_ej_629780;
extern int g_ej_62977c;
extern int g_ej_740b58[256];
extern int g_ej_740f58[512];
extern int g_ej_741b58[256];

#ifndef MATCHED_NATIVE
struct EJ_Type55A010;
#include "engine-late/C_vt62D238.hpp"   // folded: EJ_World55A010
#endif

extern int g_741b58[];

#pragma intrinsic(memset)
class EJ_Ctx55A110;

// 0x55A1D0 — load constructor: read the rule-engine globals and fact tables
// (gated on the save version and the stored engine version 0x741F98).
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* p, int n);
#define EJ_VER (*(float*)&g_ej_741f98)

// 0x55A440 — free the 0x411A40 object. Its dtor (`count = 0`) is COMDAT-folded
// with S43F8C0::Empty_43F9B0 (game/S43F8C0.hpp), the same 0x43F9B0 body.
#include "game/S43F8C0.hpp"

#include "ui/C_vt621200.hpp"   // folded: EJ_Type559

#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER
#pragma function(memset)

// ---- from Source/sim/C_vt62B750.cpp
#include "C_vt62B750.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt622368.hpp"
#include "engine-late/C_vt62D238.hpp"

// The +0x1C5C list (C_vt621EC8, ui/C_vt621EC8.cpp): short count at +0x08.
class T62B750List {
public:
    char pad_00[4];
    void* field_04;               // +0x04
    short count_8;                // +0x08
    char pad_a[2];
    void* field_c;                // +0x0C
    T62B750List();                // 0x499CA0
    void D_499CC0();              // list destructor 0x499CC0
    void* AddHead_499D90(S622368Ent* data);
    void Remove_499DD0(S622368Ent* data, void* node);
    void MoveAfter_49A0E0(S622368Ent* data, int index);
};
extern "C" int __cdecl rand(void);
extern int g_62B570;

// 0x5A4350 — vtable-0x62B750 constructor: the TRIBE_Player base ctor with ten
// args, then the +0x1C34 tail (five 0x10-byte list records, timing fields,
// the 18-float -1 table and two -1 sentinels).
class B5A4350 {
public:
    char pad_00[0x1C34];
    B5A4350(int a1, int a2, int a3, int a4, int a5, int a6,
            int a7, int a8, int a9, int a10);
    ~B5A4350();                   // gives the ctor its EH unwind frame
};
struct R5A4350 {
    T62B750List* list_0;          // +0x00
    float one_4;                  // +0x04
    int zero_8;                   // +0x08
    int lim_c;                    // +0x0C
};
class C_vt62B750_5A4350 : public B5A4350 {
public:
    float time_1C34;              // +0x1C34
    int field_1C38;               // +0x1C38 0x3B
    R5A4350 recs_1C3C[5];         // +0x1C3C..+0x1C8C
    unsigned char b_1C8C;         // +0x1C8C
    int field_1C90;               // +0x1C90 0
    int field_1C94;               // +0x1C94 1000
    int field_1C98;               // +0x1C98 random timing
    int field_1C9C;               // +0x1C9C g_62B570
    float arr_1CA0[18];           // +0x1CA0..+0x1CE8 all -1.0f
    int field_1CE8;               // +0x1CE8 0
    char pad_1CEC[0x1D14 - 0x1CEC];
    int field_1D14;               // +0x1D14 -1
    char pad_1D18[0x1EAC - 0x1D18];
    int field_1EAC;               // +0x1EAC -1
    C_vt62B750_5A4350(int a1, int a2, int a3, int a4, int a5);
};

// 0x5A44B0 — class destructor: loop the five 0x10-byte list records from
// +0x1C3C, destroy (0x499CC0) and free each list, then the base dtor 0x59CBE0.
class S5A44B0Base {
public:
    virtual void Vt_00();          // polymorphic by +0; dtor stays non-virtual
    ~S5A44B0Base();               // non-virtual base dtor call (masked)
    char pad_04[0x1C34 - 4];
};
class C_vt62B750_5A44B0 : public S5A44B0Base {
public:
    float time_1C34;              // +0x1C34
    int field_1C38;               // +0x1C38
    R5A4350 recs_1C3C[5];         // +0x1C3C..+0x1C8C
    ~C_vt62B750_5A44B0();
};

// 0x5A40D0 — vtable-0x62B750 load constructor: the TRIBE_Player load ctor
// (0x59BC60), then the +0x1C34 tail read field by field, gated by the data
// file version g_6611fc (<= 9.07: two dropped dwords and zeroed records;
// >= 9.97: timing block and the -1 table; > 9.98: the +0x1CE8.. block).
class B5A40D0 {
public:
    char pad_00[0xa0];
    unsigned char b_a0;           // +0xA0
    char pad_a1[0x1C34 - 0xa1];
    B5A40D0(int fd, int a2, int a3);   // 0x59BC60
    ~B5A40D0();                   // gives the ctor its EH unwind frame
};
class C_vt62B750_5A40D0 : public B5A40D0 {
public:
    float time_1C34;              // +0x1C34
    int field_1C38;               // +0x1C38
    R5A4350 recs_1C3C[5];         // +0x1C3C..+0x1C8C
    unsigned char b_1C8C;         // +0x1C8C
    int field_1C90;               // +0x1C90
    int field_1C94;               // +0x1C94
    int field_1C98;               // +0x1C98
    int field_1C9C;               // +0x1C9C
    float arr_1CA0[9];            // +0x1CA0
    float arr_1CC4[9];            // +0x1CC4
    int field_1CE8;               // +0x1CE8
    char buf_1CEC[0x28];          // +0x1CEC
    int field_1D14;               // +0x1D14
    int field_1D18;               // +0x1D18
    char buf_1D1C[0xc8];          // +0x1D1C
    char pad_1DE4[0x1EAC - 0x1DE4];
    int field_1EAC;               // +0x1EAC
    char buf_1EB0[0x28];          // +0x1EB0
    C_vt62B750_5A40D0(int fd, int a2, int a3);
};

// Scalar deleting destructor wrappers.

class Td5a44b0 {
public:
    void Other_5a44b0();
};

// ---- from Source/app/C_vt61D890.cpp
#include "app/C_vt61D890.hpp"
#include "ui/C_cluster_494560.hpp"   // TPtList_4A6E60

// Family at 0x412BE0: a pair of "active" fields at +0x28/+0x30 with a saved
// copy at +0x50/+0x54. Each setter first snapshots the active value into the
// saved slot, then stores the new value.

// ---- 0x412C30: unit-AI update(time) (slot of UnitAIModule; S412C30AI is a view of
// this). The catalog cuts it at 0x412D99 (361 bytes); the real body runs to
// 0x4132B7 plus two switch tables (0x4132B8/0x4132D8).
extern int g_6642E0;
extern int g_6642E4;
extern int g_6642E8;
extern int g_6642EC;

class S412C30Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: S412C30World, S417A40World, S418930List, T662World
#include "ui/C_vt622368.hpp"   // folded: S412C30Player, T662Player, T53F670Player, Info62A1AC, Owner568DA0
#include "ui/C_vt620E50.hpp"   // folded: M61C524, S412C30Master
class S412C30AIx { public: int F_412C00(); };
class S412C30Obj {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014();
    virtual void u_018(); virtual void u_01C(); virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C();
    virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C(); virtual void u_040(); virtual void u_044();
    virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070(); virtual void u_074();
    virtual void u_078(); virtual float V_7C(int a1, int a2, float f); virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C();
    virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C(); virtual void u_0A0(); virtual void u_0A4();
    virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void u_0C0(); virtual void u_0C4(); virtual void u_0C8(); virtual void u_0CC(); virtual void u_0D0(); virtual void u_0D4();
    virtual void u_0D8(); virtual void u_0DC(); virtual void u_0E0(); virtual void u_0E4(); virtual void u_0E8(); virtual void u_0EC();
    virtual void u_0F0(); virtual void u_0F4(); virtual void u_0F8(); virtual void u_0FC(); virtual void u_100(); virtual char V_104();
    virtual void V_108(int f); virtual float V_10C(S412C30Obj* o, RGE_Player* owner, S412C30Obj* o2); virtual void u_110(); virtual void u_114(); virtual void u_118(); virtual void u_11C();
    virtual void u_120(); virtual void u_124(); virtual float V_128(); virtual void u_12C(); virtual void u_130(); virtual void u_134();
    virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148(); virtual void u_14C();
    virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164();
    virtual void u_168(); virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C();
    virtual void u_180(); virtual void u_184(); virtual void u_188(); virtual void u_18C(); virtual void u_190(); virtual void u_194();
    virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8(); virtual void u_1AC();
    virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC(); virtual void u_1C0(); virtual void u_1C4();
    virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual unsigned char V_1E0();
    S412C30AIx* Act_52BDA0();
    float Dist_52B460(S412C30Obj* o);
    int id_04;                       // +0x04
    RGE_Master_Combat_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[0x20];
    float r_30;                      // +0x30
    char pad_34[4];
    float x_38, y_3c, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[5];
    unsigned char class_4e;          // +0x4e
    char pad_4f[0x29];
    int group_78;                    // +0x78
};

// ---- 0x413350..0x417690: unit-AI slots (UnitAIModule is a view of UnitAIModule) ----
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"
extern int g_77224C[5];
extern unsigned int g_61D804;
struct S413Rec { int id; unsigned char val_4; unsigned char kind_5; char pad_6[2]; };
extern S413Rec* g_772260[5];
extern int g_77225C;
extern int* g_772270;            // 8-byte rows (id at +0, value at +4), indexed i*2
#include "engine-late/C_occgrid.hpp"   // g_occ_grid_772278 unit occupancy grid
extern OccGrid* g_occ_grid_772278;
class RGE_Action_Object;
// Memory record (0x34 bytes) of the unit AI's +0x60 ring (sentinel + count).
#include "sim/S4199Rec.hpp"
extern int __cdecl Classify_411C30(int id, int kind);
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "app/C_vt61CE24.hpp"   // folded: S413Obj

// 0x411F80 / 0x411F60 — the AI-object destructor pair. The real body must be a
// compiler-generated C++ destructor to carry the EH frame (fs:[0] chain, state
// var 0 -> -1) and the vptr store before the field frees; a plain function cannot.
// T_411F80 is a local view of the same object (vtable 0x61D890), named with the
// dtor address so match.py finds ??1T_411F80. Excluded natively so the local
// vtable/dummy slots don't affect the native layout or link.

// 0x412530 — load the unit AI from fd (0x4BE980 reads), the
// mirror of 0x412080 with data-version gates: the scalar state, the order and
// notify lists (re-added through 0x419310 / 0x4195B0), the +0x9C ids (added
// once each), an obsolete 0x1C8-byte record before g_61d98c, the path list
// (new 0x4A6E60, then 0x4A7440) when present, the +0x60 memory ring (rebuilt
// through 0x419EB0), and the later fields with their defaults.
#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern float g_61d98c, g_61d988, g_61d984, g_61d980, g_61d97c, g_61d978, g_61d974;
#include "app/S4116E0_4116E0.hpp"
#endif

// 0x413810 — pick a target near pt: score the remembered enemies (+0x60 ring,
// last 60 s) per class, feed the current target, the given ids and the
// g_772260 rows (classes 4..2, or 4..0 for a computer player) through the
// static scorer, then try the best few (keep the current target, the nearest
// attacker, or the top 3 by score). -1 when nothing qualifies.
#pragma intrinsic(memset)
#include "app/C_global_662C70.hpp"
class T662Obj;
static inline RGE_Game_World* W413810() { return g_game_6645c4->world_41C; }

// 0x414310 / 0x4145D0 — the unit AI's static target scorer (0x662C70, used
// only by 0x413810): Add() records one candidate (up to 128) and the min/max
// ranges, Score() turns them into weighted scores (10 / 75 / 10 + 5 bonus).
class T662AI;
#include "types/game/M401930.h"
class T662Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();                 // +0x118
    virtual float V_11C();                 // +0x11C
    virtual float V_120(T662Obj* from);    // +0x120
    virtual float V_124();                 // +0x124
    virtual float V_128();                 // +0x128

    T662AI* AI_52BDA0();
    RGE_Player* Owner() { return owner_0c; }
    int id_04;                       // +0x04
    M401930* master_08;           // +0x08
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[0x30 - 0x10];
    float f_30;                      // +0x30
};
class T662AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual int V_C0(int id, int f);       // +0xC0
    int Target_412C00();
};
extern const float g_61D880;   // 5.0
extern const float g_61D884;   // 10.0
extern const float g_61D888;   // 75.0
extern const float g_61D88C;   // 10.0
#include "app/C_global_662C70.hpp"   // static target scorer (was view C_global_662C70)

// 0x414720 — rank the scored records into sorted_146c (best total first,
// used flags in the 128-byte table 0x662BF0): flagged ones first when
// `flagged`, then (for players whose +4 is 1) live ones, then non-type-0x31,
// then type-0x31 targets, then the flagged ones last when not `flagged`.
// WIP: second ranking loop (V_128 test) swaps esi/edi (i vs record pointer)
// and the following loops' scratch registers rotate from it; everything
// else matches (n-before-memset order from permute.py).
// W8-6 ralog: loop 2's i gets prio 92 vs the record-pointer temp 88 (loops 3/4:
// temp 96, i 88). No o local, bv/best store order: same 65.
// W9-3: function-scope i / best / bv: same 65; explicit r++ record pointer: 74.
// 2026-12-21 wave 4 (22 -> MATCH): the world read through the file's W413810() getter at all
// three GetObject sites (acc2.py; first site alone 8, the others alone 18).
extern unsigned char g_662BF0[0x80];

#include "engine-late/C_objlists.hpp"   // unit owner +0x164 tile-object lists

// 0x4153F0 — pick an explore tile: scan the box (unit radius + 3, or 7
// around the +0x3C target for order 0x2DA) for unexplored, same-zone,
// passable tiles (optionally not yet visited), nearest to the unit (plus the
// target), with a random 0..2 slack; move there (unit slot +0x1C0).
// WIP: frame slots rotated (orig best 0x20 / x 0x24 / y 0x28; ours 0x24/0x28/0x20)
// and the target-distance block keeps a = x - tx in ebx (orig spills it to x's slot).
// W8-6 ralog: a (prio 240, w=40) is coloured before the split y piece (176) and
// takes ebx; the orig spills a. `a = x; a -= tx` changes nothing (50).
// W9-3: named tx/ty + `(x-tx)*(x-tx)+d+(y-ty)*(y-ty)` -> 7: only diff left is the
// The distance term keeps the tx_3c/ty_40 int casts inline, so C2 spills tx
// across the ty ftol instead of hoisting the dx difference before the call.
#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt

#include <math.h>
// Inline world getter (0x416610/0x419B20: keeps the original eax/ecx/edx rotation).
static inline RGE_Game_World* W419B20(RGE_Action_Object* u) { return u->owner_0c->world_8c; }

// 0x416610 — slot +0xA0: flee from the tracked +0x9C objects (or from id when
// none): sum the offsets to them; a civilian with a tracked class-0x16 object
// and no id first calls the nearby band-0 units to attack it (their AI slot
// +0xA0); then move 2 * speed (10 for a class-0x14 human player unit) the
// other way, random when the sum is ~0, or toward the +0x16C home when it's
// more than 5 away in mode 1 (slot +0x98).
extern int g_772250[5];
#include "sim/T586330Row.hpp"
extern T586330Row* g_772264[5];

// ---- 0x417A40: unit-AI notify handler (processNotify(event, time)) ----
// View types for this body (offsets from the asm); S417A40AI is a view of
// UnitAIModule itself. The catalog cuts this function at 0x4181C7 (1927 bytes);
// the real body runs to 0x418781 plus the switch tables (0x418784/0x4187B0).
struct S417A40Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
class S417A40Obj;
class S417A40Act {
public:
    virtual void a_0(); virtual void a_4(); virtual void a_8(); virtual void a_C(); virtual void a_10(); virtual void a_14(); virtual void a_18(); virtual void a_1C();
    virtual void a_20(); virtual void a_24(); virtual void a_28(); virtual void a_2C(); virtual void a_30(); virtual void a_34(); virtual void a_38(); virtual void a_3C();
    virtual void a_40(); virtual void a_44(); virtual void a_48(); virtual void a_4C(); virtual void a_50(); virtual void a_54(); virtual void a_58(); virtual void a_5C();
    virtual void a_60(); virtual void a_64(); virtual void a_68(); virtual void a_6C(); virtual void a_70(); virtual void a_74(); virtual void a_78(); virtual void a_7C();
    virtual void a_80(); virtual void a_84(); virtual void a_88(); virtual void a_8C(); virtual void a_90(); virtual void a_94(); virtual void a_98(); virtual void a_9C();
    virtual void a_A0(); virtual void a_A4(); virtual void a_A8(); virtual void a_AC(); virtual void a_B0(); virtual void a_B4(); virtual void a_B8(); virtual void a_BC();
    virtual int V_C0(int id, int f);   // +0xC0
};
class S417A40Obj {
public:
    virtual void u_0(); virtual void u_4(); virtual void u_8(); virtual void u_C(); virtual void u_10(); virtual void u_14(); virtual void u_18(); virtual void u_1C();
    virtual void u_20(); virtual void u_24(); virtual void u_28(); virtual void u_2C(); virtual void u_30(); virtual void u_34(); virtual void u_38(); virtual void u_3C();
    virtual void u_40(); virtual void u_44(); virtual void u_48(); virtual void u_4C(); virtual void u_50(); virtual void u_54(); virtual void u_58(); virtual void u_5C();
    virtual void u_60(); virtual void u_64(); virtual void u_68(); virtual void u_6C(); virtual void u_70(); virtual void u_74(); virtual void u_78(); virtual void u_7C();
    virtual void u_80(); virtual void u_84(); virtual void u_88(); virtual void u_8C(); virtual void u_90(); virtual void u_94(); virtual void u_98(); virtual void u_9C();
    virtual void u_A0(); virtual void u_A4(); virtual void u_A8(); virtual void u_AC(); virtual void u_B0(); virtual void u_B4(); virtual void u_B8(); virtual void u_BC();
    virtual void u_C0(); virtual void u_C4(); virtual void u_C8(); virtual void u_CC(); virtual void u_D0(); virtual void u_D4(); virtual void u_D8(); virtual void u_DC();
    virtual void u_E0(); virtual void u_E4(); virtual void u_E8(); virtual void u_EC(); virtual void u_F0(); virtual void u_F4(); virtual void u_F8(); virtual void u_FC();
    virtual void u_100(); virtual void u_104();
    virtual void V_108(int f);   // +0x108
    virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float V_118();   // +0x118
    virtual void u_11C();
    virtual float V_120(S417A40Obj* o);   // +0x120
    virtual float V_124();   // +0x124
    virtual float V_128();   // +0x128
    virtual void u_12C(); virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C(); virtual void u_140(); virtual void u_144(); virtual void u_148();
    virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C(); virtual void u_160(); virtual void u_164(); virtual void u_168();
    virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C(); virtual void u_180(); virtual void u_184(); virtual void u_188();
    virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C(); virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8();
    virtual void u_1AC(); virtual void u_1B0();
    virtual void V_1B4();   // +0x1B4
    virtual void u_1B8();
    virtual int V_1BC(int id, float range, int a, int b, int c, int d);   // +0x1BC
    virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8(); virtual void u_1EC(); virtual void u_1F0(); virtual void u_1F4(); virtual void u_1F8(); virtual void u_1FC();
    virtual void u_200(); virtual void u_204(); virtual void u_208(); virtual void u_20C(); virtual void u_210(); virtual void u_214(); virtual void u_218(); virtual void u_21C();
    virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22C(); virtual void u_230(); virtual void u_234(); virtual void u_238();
    virtual Point3i Pos_23C(float r, int a, int b, int* ids, int n, char f1, char f2);   // +0x23C
    S417A40Act* Act_52BDA0();
    int id_04;                       // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[0x20];
    float f_30;                      // +0x30
    char pad_34[4];
    float x_38, y_3c;                // +0x38
    char pad_40[0x38];
    int field_78;                    // +0x78
};
class S417A40AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18();
    virtual void V_1C(S417A40Notify* n);   // +0x1C
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int id, int a, int b, int c, int d, int e);   // +0x3C
    virtual int V_40(int id, int a, int b, int c);   // +0x40
    virtual int V_44(int* a, int* b, int f);   // +0x44
    virtual void m_48(); virtual void m_4C(); virtual void m_50();
    virtual void V_54(int f);   // +0x54
    virtual int V_58(int id, int f);   // +0x58
    virtual void m_5C(); virtual void m_60();
    virtual int V_64(int id, int f);   // +0x64
    virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78();
    virtual int V_7C(int a, int b, int f);   // +0x7C
    virtual void m_80(); virtual void m_84(); virtual void m_88();
    virtual int V_8C(float x, float y, float z, float range, int a, int b);   // +0x8C
    virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual int V_A0(int a, int b);   // +0xA0
    virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8();
    virtual int V_BC(int id);   // +0xBC
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8(); virtual void m_CC(); virtual void m_D0(); virtual void m_D4();
    virtual int V_D8(int a);   // +0xD8
    void F_412BF0(int v);
    void F_413580(S417A40Notify* n);
    int F_413810(Point3i p);
    void F_4156B0(int a, int b);
    void F_416D20();
    void F_417250(int id);
    void F_419700(unsigned long t);
    S417A40Obj* Lookup_419790(int id);
    void F_419820();

    S417A40Obj* unit_04;             // +0x04
    char pad_08[8];
    int field_10;                    // +0x10
    char pad_14[0x14];
    int order_28;                    // +0x28
    int field_2c;                    // +0x2c
    int field_30;                    // +0x30
    int target_34;                   // +0x34
    int field_38;                    // +0x38
    float tx_3c, ty_40, tz_44;       // +0x3c
    float range_48;                  // +0x48
    char pad_4c[4];
    int field_50;                    // +0x50
    char pad_54[8];
    int field_5c;                    // +0x5c
    char pad_60[0x3c];
    int* arr_9c;                     // +0x9c
    int num_a0;                      // +0xa0
    char pad_a4[4];
    int max_a8;                      // +0xa8
    char pad_ac[0xc0];
    float hx_16c, hy_170;            // +0x16c
    char pad_174[0x18];
    int field_18c;                   // +0x18c

    int Contains(int v) {
        for (int i = 0; i < num_a0; i++) {
            if (i >= max_a8) return 0;
            if (arr_9c[i] == v) return 1;
        }
        return 0;
    }
    void Add(int v) {
        if (num_a0 > max_a8 - 1) {
            int need = num_a0 + 1;
            int size;
            if (need < max_a8) size = need;
            else size = max_a8 + 32 > need ? max_a8 + 32 : need;
            int* p = new int[size];
            if (p != 0) {
                for (int i = 0; i < max_a8 && i < size; i++)
                    p[i] = arr_9c[i];
                delete[] arr_9c;
                arr_9c = p;
                max_a8 = size;
            }
        }
        arr_9c[num_a0] = v;
        num_a0++;
    }
    void AddUnique(int v) { if (!Contains(v)) Add(v); }
    void Remove(int v) {
        int i;
        for (i = 0; i < max_a8; i++)
            if (arr_9c[i] == v) break;
        if (i < max_a8) {
            for (; i < max_a8 - 1; i++)
                arr_9c[i] = arr_9c[i + 1];
            num_a0--;
            if (num_a0 < 0) num_a0 = 0;
        }
    }
};

// WIP: same blocks/statements as the original; remaining diff: frame 0x2c vs 0x30
// (original has one extra unused slot at +0x24), notify ptr in ebx vs edi / -1 cached
// in edi vs ebx, and VC6 tail-merge placement in cases 0x1F9/0x1FA/0x1FB (original
// keeps the shared F_416D20+V_54(1)+V_1C block inside 0x1F9; ours lands at the end).
// W9-3: the default label IS that 0x1F9 block in the original (`ja 0x8c7`); ours keeps
// the last copy. `break` instead of `return 2` on the default (573), on the 0x1F9 arm
// (510), on every return 2 in the switch (573): no. Busy/grp definition order: same;
// orig puts `caller` (&caller) in n's dead param home and busy in its own slot,
// ours the reverse.
// WIP: 277 instructions differ (was 327; permute: return->break branch ending at switch return 2, decl reorder sx/sy, pads; rejected candidate 275 that moved caller=n->caller_0 past Pos_23C(&caller), restored caller before call; cleaned blank/pad2). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 85/84 = codegen: the original keeps a second inline `0x48F970(); test; jne` copy (+0x951), ours cross-jumps to the copy at +0x84B
// WIP: 260 instructions differ (was 277; permute: temp tmp1 = n->caller_0 kept for gain; repaired invalid caller/tgt swap and restored neutral decl/paren/comm). Left: register/scheduling differences.
// big-WIP wave 2026-12-17: pickwhatif --scan best 252 (no rr phase lever); the 0x1F9 shared-tail placement and the arg-load order of the V_8C/V_1BC calls are what is left besides colours.
// 2026-12-21 wave 6 (223 -> 213): accgreedy: unit_04 through an accessor at three sites (the
// grp F_46E810(1) test, the tgtAct V_C0 id and the 0x1FB Get_48F970 test).
static inline S417A40Obj* U417A40(S417A40AI* p) { return p->unit_04; }

// ---- 0x418930 (vtable slot +0xDC): unit-AI order/target update ----
// View types for this one body; offsets come from the asm. S418930AI is a
// view of UnitAIModule itself (vptr, +0x04 unit, order state at +0x28..+0x4C,
// leash/home data at +0x169..+0x188); fold it into the class once the other
// slots of 0x61D890 are reconstructed. The two Pos_23C views exist because the
// original calls slot +0x23C on the unit with 1 arg and with 7 args (two
// different derived interfaces at the same slot).

class S418930Act { public: virtual void A0(); virtual void A4(); virtual void A8(); virtual void AC();
  virtual void A10(); virtual void A14(); virtual void A18(); virtual void A1C(); virtual void A20();
  virtual void A24(); virtual void A28(); virtual void A2C(); virtual void A30(); virtual void A34();
  virtual int Find_38(int a); };
class S418930Obj;
class S418930Obj {
public:
    virtual void O_0(); virtual void O_4(); virtual void O_8(); virtual void O_C(); virtual void O_10(); virtual void O_14(); virtual void O_18(); virtual void O_1C();
    virtual void O_20(); virtual void O_24(); virtual void O_28(); virtual void O_2C(); virtual void O_30(); virtual void O_34(); virtual void O_38(); virtual void O_3C();
    virtual void O_40(); virtual void O_44(); virtual void O_48(); virtual void O_4C(); virtual void O_50(); virtual void O_54(); virtual void O_58(); virtual void O_5C();
    virtual void O_60(); virtual void O_64(); virtual void O_68(); virtual void O_6C(); virtual void O_70(); virtual void O_74(); virtual void O_78(); virtual void O_7C();
    virtual void O_80(); virtual void O_84(); virtual void O_88(); virtual void O_8C(); virtual void O_90(); virtual void O_94(); virtual void O_98(); virtual void O_9C();
    virtual void O_A0(); virtual void O_A4(); virtual void O_A8(); virtual void O_AC(); virtual void O_B0(); virtual void O_B4(); virtual void O_B8(); virtual void O_BC();
    virtual void O_C0(); virtual void O_C4(); virtual void O_C8(); virtual void O_CC(); virtual void O_D0(); virtual void O_D4(); virtual void O_D8(); virtual void O_DC();
    virtual void O_E0(); virtual void O_E4(); virtual void O_E8(); virtual void O_EC(); virtual void O_F0(); virtual void O_F4(); virtual void O_F8(); virtual void O_FC();
    virtual void O_100(); virtual void O_104(); virtual void O_108(); virtual void O_10C(); virtual void O_110(); virtual void O_114(); virtual void O_118(); virtual void O_11C();
    virtual void O_120(); virtual void O_124();
    virtual float V_128();   // +0x128
    virtual void O_12C(); virtual void O_130(); virtual void O_134();
    virtual int V_138();   // +0x138
    virtual void O_13C(); virtual void O_140(); virtual void O_144(); virtual void O_148(); virtual void O_14C();
    virtual unsigned char V_150();   // +0x150
    virtual void O_154(); virtual void O_158(); virtual void O_15C(); virtual void O_160(); virtual void O_164(); virtual void O_168(); virtual void O_16C(); virtual void O_170();
    virtual void O_174(); virtual void O_178(); virtual void O_17C(); virtual void O_180(); virtual void O_184(); virtual void O_188(); virtual void O_18C(); virtual void O_190();
    virtual void O_194(); virtual void O_198(); virtual void O_19C(); virtual void O_1A0(); virtual void O_1A4(); virtual void O_1A8(); virtual void O_1AC(); virtual void O_1B0();
    virtual void O_1B4(); virtual void O_1B8();
    virtual int V_1BC(int id, float range, int a, int b, int c, int d);   // +0x1BC
    virtual int V_1C0(Point3i pt, float range, int a, int b, int c, int d, int e);   // +0x1C0
    virtual void O_1C4(); virtual void O_1C8(); virtual void O_1CC(); virtual void O_1D0(); virtual void O_1D4(); virtual void O_1D8(); virtual void O_1DC(); virtual void O_1E0();
    virtual void O_1E4(); virtual void O_1E8(); virtual void O_1EC(); virtual void O_1F0(); virtual void O_1F4(); virtual void O_1F8(); virtual void O_1FC(); virtual void O_200();
    virtual void O_204(); virtual void O_208(); virtual void O_20C(); virtual void O_210(); virtual void O_214(); virtual void O_218(); virtual void O_21C(); virtual void O_220();
    virtual void O_224(); virtual void O_228(); virtual void O_22C(); virtual void O_230(); virtual void O_234(); virtual void O_238();
    virtual Point3i Pos_23C(float r, int a, int b, int c, int d, char f1, char f2);   // +0x23C
    virtual void O_240(); virtual void O_244();
    virtual int V_248(int k);   // +0x248
    float Dist_52B460(S418930Obj* o);
    float Dist_52B510(float x, float y, float z);
    S418930Act* Act_52BDA0();
    int id_04;                       // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08
    RGE_Player* owner_0c;         // +0x0c
    char pad_10[0x28];
    float x_38, y_38, z_40;          // +0x38
    char pad_44[4];
    unsigned char state_48;          // +0x48
    char pad_49[0x2f];
    int field_78;                    // +0x78
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4197C0 — cdecl vtable slot +0x48 (implicit `this` arrives on the stack):
// format (fmt,val) into a 0x400 buffer through the CRT va helper 0x5FD11E, then,
// when the +0x04 unit is non-null, forward the buffer through its cdecl slot
// +0x16C (the implicit unit pointer is pushed as the first stack argument).

#pragma function(memset)

// ---- from Source/ui/C_vt622368.cpp
#include "ui/C_vt622368.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "sim/C_vt62C1E0.hpp"
#include "ui/S4ACC84.hpp"
#include "ui/S4ACC84.hpp"
#include "sim/C_vt627094.hpp"
#include "sim/C_cluster_48F830.hpp"
#include "game/C_global_66451C.hpp"

extern float g_61c588;            // 0.5f
extern double g_6224c0;           // +0x4AB2C0 lower gate
extern double g_61c948;           // +0x4AB2C0 second gate
extern double g_6224b8;           // +0x4AB2C0/4AB660 stance gate
extern double g_6224d8;           // +0x4AB660 attribute gate
extern double g_6224c8;           // +0x4AB660 tail gate
extern float g_6224d0;           // +0x4AB660 tab gate

// 0x4ACB60 owner node view (shared authoritative header; body in ui/C_cluster_4ACA10.cpp).
#include "ui/S4ACB60.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

extern unsigned char g_6536d4;
extern unsigned char g_6536d5;
extern unsigned char g_6536d6;
extern int g_73e29c[];            // 4ADD70 collected-entry table

// 0x4AB240 — increment the dword at +0x10.

class T4AA600SlotVT {
public:
    virtual void V00(); virtual void V04();
    virtual void V08(short id, void* player);  // +0x08
};
struct T4AA600Def { char pad_00[0x20]; short attr_count_20; };
struct T4AA600World {
    char pad_00[0x34];
    S622368Map34* map_34;         // +0x34
    char pad_38[0x48 - 0x38];
    short player_count_48;        // +0x48
    char pad_4a[0x54 - 0x4a];
    T4AA600Def** defs_54;         // +0x54 (defs_54[0]->attr_count_20)
    T4AA600SlotVT* slot_58;       // +0x58
};
class T4AA600Vec_4AF060 {
public:
    char pad_00[0x14];
    T4AA600Vec_4AF060(int n);     // 0x4AF060
    ~T4AA600Vec_4AF060();         // 0x4AF0A0
};
// One field list for the player-ctor views (0x4A9FD0 load, 0x4AA600 new).
#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
extern int g_64d4cc;
extern int g_64d4f0;
extern void __cdecl sub_499C40(void** a1, char* a2);
#ifdef MATCHED_NATIVE
#include <string.h>
#else
extern "C" void* __cdecl memcpy(void* d, const void* s, unsigned int n);
extern "C" void* __cdecl memset(void* d, int c, unsigned int n);
#endif
extern float g_622364;
extern float g_622360;
extern float g_62235c;
extern float g_622358;

#include "types/engine-late/C_cluster_5D03A0.h"
#include "engine-late/C_visgrid.hpp"
#include "gfx/C_cluster_45DAB0.hpp"
#include "engine-late/C_objlists.hpp"

#include "app/C_vt61CE24.hpp"   // unit class (slot +0x210, +0x38..+0x40)

// Queue-side view of a unit (0x4AD5A0/0x4AD680): +0x36 queued flags, +0x37
// group byte, +0x48 state, +0x78 formation key, 0x52C040 "can group".
#include "ui/C_cluster_51FB60.hpp"
#include "ui/C_vt621200.hpp"   // folded: S622368QRec
extern int g_772248;
extern int g_65e578;

// 0x4AED80 — start a view scroll from the current point (+0x168/+0x16C) to
// (x, y) clamped to the map: start, end, delta, distance, elapsed = 0.
extern "C" double __cdecl sqrt(double v);

extern TRIBE_Game* g_game_6645c4;

// Local thiscall view for the +0x84 score subobject's 0x5D03A0 clear.
#include "types/engine-late/C_cluster_5D03A0.h"

#include "engine-late/C_vt62D238.hpp"   // folded: T4AB9A0World, T4ABBD0World

// 0x4AC420 — index the +0x74 type-record table by the signed short id and,
// when the record exists, store the arg byte through 0x47A910 (at +0x5A when
// the +0x5B flag is clear).
#include "ui/C_vt620C7C.hpp"

#include "sim/C_vt62B5A0.hpp"   // TRIBE_Player: the stance bytes live past RGE_Player's 0x102C

// ---- 0x5A5B10-0x5A5B50: small player methods (formerly sim/free_sim.cpp;
// 0x5A4800..0x5A5AD0 moved to sim/C_vt62B5A0.cpp).
#include "sim/C_cluster_520CE0.hpp"

// 0x5A5B10/0x5A5B50 — player (ui/C_vt622368) start-view x/y: the position of
// the first town centre (type 0x6D) in the +0x78 object list, else the stored
// +0x170/+0x172 words.
#include "ui/C_vt622368.hpp"

#undef C622368_VIEW_FIELDS

#ifndef MATCHED_NATIVE
// W11 (247): first real miss is the 9.17/9.18 buffer clears: the orig zeroes
// them with a local `xor ecx/eax` + [ebp+disp] stores, ours with the ebx
// zero register, which forces an `xor ebx,ebx` at the end of the 9.13 arm and
// shifts the rest. memset fixes the ebx part but adds `lea edx` (318);
// unsigned/float stores and a POD struct assign: no change or worse.
#pragma intrinsic(memset)
WIP_FUNC(0x59BC60)
C_vt62B5A0_59BC60::C_vt62B5A0_59BC60(int fd, T59BC60Game* g, int a3)
    : B59BC60(fd, g, a3), view_1068(0)
{
    int i;
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    sub_4BE980(fd, &b_a0, 1);
    sub_4BE980(fd, &f_1034, 4);
    sub_4BE980(fd, &f_1060, 4);
    if (g_6611fc >= 10.02f) {
        sub_4BE980(fd, &f_1038, 4);
        sub_4BE980(fd, &f_103c, 4);
        sub_4BE980(fd, &b_1040, 1);
        sub_4BE980(fd, &f_1044, 4);
        sub_4BE980(fd, &f_1048, 4);
        sub_4BE980(fd, &f_104c, 4);
        sub_4BE980(fd, &b_1050, 1);
        sub_4BE980(fd, &f_1054, 4);
        sub_4BE980(fd, &f_1058, 4);
    }
    sub_4BE980(fd, &f_1030, 4);
    sub_4BE980(fd, &f_1064, 4);
    tech_102c = new T59BC60Tech(fd, g->techsrc_1f4, this, 0);
    if (g_6611fc > 5.0f) {
        sub_4BE980(fd, &f_1678, 4);
        res_1674 = new T59BC60Res(this, fd);
    } else {
        f_1678 = 0;
        res_1674 = new T59BC60Res(this, -1);
    }
    if (g_6611fc >= 5.3f) {
        sub_4BE980(fd, &f_166c, 4);
        sub_4BE980(fd, &f_1670, 4);
    } else {
        f_166c = -1.0f;
        f_1670 = -1.0f;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (g_6611fc >= 9.13f) {
        for (i = 0; i < 9; i++) {
            unsigned char len;
            sub_4BE980(fd, &stance_16c6[i], 1);
            sub_4BE980(fd, &b_16cf[i], 1);
            sub_4BE980(fd, &b_16d8[i], 1);
            sub_4BE980(fd, &slots_16e4[i].b_00, 1);
            sub_4BE980(fd, &slots_16e4[i].b_01, 1);
            sub_4BE980(fd, &slots_16e4[i].time_08, 4);
            sub_4BE980(fd, &slots_16e4[i].b_0c, 1);
            sub_4BE980(fd, &slots_16e4[i].b_0d, 1);
            sub_4BE980(fd, &slots_16e4[i].b_0e, 1);
            sub_4BE980(fd, &slots_16e4[i].b_0f, 1);
            sub_4BE980(fd, &slots_16e4[i].b_10, 1);
            sub_4BE980(fd, &slots_16e4[i].b_11, 1);
            sub_4BE980(fd, &slots_16e4[i].b_12, 1);
            sub_4BE980(fd, &slots_16e4[i].b_13, 1);
            sub_4BE980(fd, &slots_16e4[i].i_14, 4);
            len = 0;
            sub_4BE980(fd, &len, 1);
            if (len > 0)
                sub_4BE980(fd, slots_16e4[i].text_18, len);
            slots_16e4[i].text_18[len] = 0;
            sub_4BE980(fd, &slots_16e4[i].flag_7c, 1);
        }
        sub_4BE980(fd, &ally_1bac, 2);
    } else {
        memset(stance_16c6, 0, 9);
        memset(b_16cf, 0, 9);
        memset(b_16d8, 0, 9);
        memset(slots_16e4, 0, sizeof(slots_16e4));
        ally_1bac = 0;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (g_6611fc >= 9.17f)
        sub_4BE980(fd, buf_1bae, 0x14);
    else
    {
        ((int*)buf_1bae)[0] = 0;
        ((int*)buf_1bae)[1] = 0;
        ((int*)buf_1bae)[2] = 0;
        ((int*)buf_1bae)[3] = 0;
        ((int*)buf_1bae)[4] = 0;
    }
    if (g_6611fc >= 9.18f)
        sub_4BE980(fd, buf_1bc2, 0x14);
    else
    {
        ((int*)buf_1bc2)[0] = 0;
        ((int*)buf_1bc2)[1] = 0;
        ((int*)buf_1bc2)[2] = 0;
        ((int*)buf_1bc2)[3] = 0;
        ((int*)buf_1bc2)[4] = 0;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (g_6611fc >= 9.22f) {
        sub_4BE980(fd, &f_1c08, 4);
        sub_4BE980(fd, &f_1c0c, 4);
        sub_4BE980(fd, &f_1c10, 4);
        sub_4BE980(fd, &f_1c14, 4);
        sub_4BE980(fd, &f_1c18, 4);
        sub_4BE980(fd, &f_1c1c, 4);
        sub_4BE980(fd, &f_1c20, 4);
        sub_4BE980(fd, &f_1c24, 4);
        sub_4BE980(fd, &f_1c28, 4);
        sub_4BE980(fd, &f_1c2c, 4);
        sub_4BE980(fd, &f_1c30, 4);
    } else {
        f_1c08 = 1;
        f_1c0c = 1;
        f_1c24 = 100;
        f_1c10 = 100;
        f_1c14 = 100;
        f_1c18 = 100;
        f_1c1c = 100;
        f_1c20 = 100;
        f_1c30 = 500;
        f_1c28 = 0.1f;
        f_1c2c = 501;
    }
    if (g_6611fc >= 9.67f)
        sub_4BE980(fd, &b_1bfc, 1);
    else
        b_1bfc = 1;
    if (g_6611fc >= 9.9f) {
        sub_4BE980(fd, &b_16c4, 1);
        sub_4BE980(fd, &b_16c5, 1);
    } else {
        b_16c4 = 100;
        b_16c5 = 100;
    }
    if (g_6611fc >= 11.42f)
        sub_4BE980(fd, &count_1c04, 4);
    else
        count_1c04 = 0;
    if (g_6611fc >= 9.3f) {
        sub_4BE980(fd, &f_167c, 4);
        sub_4BE980(fd, &f_1684, 4);
        sub_4BE980(fd, &f_1688, 4);
        sub_4BE980(fd, &f_168c, 4);
        sub_4BE980(fd, &f_1690, 4);
        sub_4BE980(fd, &f_1698, 4);
    } else {
        f_167c = 0;
        f_1684 = 0;
        f_1688 = 0;
        f_168c = 0;
        f_1690 = 0;
        f_1698 = 0;
    }
    if (g_6611fc >= 9.31f) {
        sub_4BE980(fd, &f_1680, 4);
        sub_4BE980(fd, &f_1694, 4);
    } else {
        f_1680 = 0;
        f_1694 = 0;
    }
    if (g_6611fc >= 9.32f) {
        for (i = 0; i < 9; i++)
            sub_4BE980(fd, &arr_169c[i], 4);
    } else {
        for (i = 0; i < 9; i++)
            arr_169c[i] = 0;
    }
    if (g_6611fc >= 9.38f)
        obj_16c0 = new TRIBE_Tech_Tree(fd, 0);
    else
        obj_16c0 = 0;
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (b_a0 == 3) {
        int flag = 1;
        if (g_6611fc >= 7.03f)
            sub_4BE980(fd, &flag, 4);
        if (flag == 1)
            view_1068 = new T59BC60Ai(id_9c, name_98, this, fd);
        f_04 = 1;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    set_1bd8 = new T59BC60Set();
    set_1c00 = new T59BC60Set();
    alerts_105c = 0;
    attr_a8[7] = 0.0f;
}
#pragma function(memset)
#endif
#pragma function(memset)

MATCH_FUNC(0x59C5E0)
TRIBE_Player* TRIBE_Player::D_59C5E0(int flags)
{
    ((Td59cbe0*)this)->Other_59cbe0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x59C600)
C_vt62B5A0_59C600::C_vt62B5A0_59C600(T59C600World* w, T59C600Info* info, int a3, int a4,
                                     int a5, char computer, char full, int a8, int a9, int a10)
    : B59C600(w, info, a3, a4, a5, 0), view_1068(0)
{
    int i;
    memset(stance_16c6, 0, 9);
    memset(b_16cf, 0, 9);
    memset(b_16d8, 0, 9);
    memset(slots_16e4, 0, sizeof(slots_16e4));
    ally_1bac = 0;
    b_16c4 = 100;
    b_16c5 = 100;
    count_1c04 = 0;
    obj_164 = new T59C600Obj164(this, 7);
    int seed = rand_5FCA45();
    if (computer == 0)
        b_a0 = 1;
    else
    {
        b_a0 = 3;
        f_04 = 1;
        if (g_comm_handler_664520->IsHost_42D490() == 1)
            view_1068 = new T59C600Ai(0, id_9c, name_98, this, a8, a9, a10);
    }
    srand_5FCA3B(seed);
    if (full != 0)
    {
        list_78 = new T59C600List(0x800, 0x200);
        if (id_9c == 0)
            list_7c = new T59C600List(0x4000, 0x2000);
        else
            list_7c = new T59C600List(0x40, 0x80);
        list_80 = new T59C600List(0x200, 0x200);
        New84_5A23B0();
        obj_88 = new T59C600Obj88(w->f_34, this);
    }
    for (i = 1; i < world_8c->count_48; i++)
    {
        if (i != id_9c)
        {
            SetStance_5A47A0(i, 2);
            SetA_5A4800(i, 1);
            SetB_5A4820(i, 3);
        }
    }
    for (i = 0; i < 10; i++)
    {
        arr_1b64[i] = 0;
        arr_1b88[i] = 0;
    }
    f_1034 = 0;
    f_1038 = 0;
    f_1060 = 0;
    f_103c = 0;
    b_1040 = 0;
    f_1044 = 0;
    f_1048 = 0;
    f_104c = 0;
    b_1050 = 0;
    f_1054 = 0;
    f_1058 = 0;
    f_1030 = rand_5FCA45() * 3 / 0x7fff + 3;
    f_1064 = 0;
    tech_102c = new T102CPlayerTech(w->techsrc_1f4, this, 0);
    obj_16c0 = new T59C600Links(w->links_29c, 0);
    res_1674 = new T59C600Res(this, -1);
    f_166c = -1.0f;
    f_1670 = -1.0f;
    set_1bd8 = new T59C600Set();
    f_1c08 = 1;
    f_1c24 = 100;
    f_1c0c = 1;
    f_1c10 = 100;
    f_1c14 = 100;
    f_1c18 = 100;
    f_1c1c = 100;
    f_1c20 = 100;
    b_1bfc = 1;
    f_1c30 = 500;
    f_1c28 = 0.1f;
    f_1c2c = 501;
    f_1678 = 0;
    f_167c = 0;
    f_1680 = 0;
    f_1684 = 0;
    f_1690 = 0;
    f_1694 = 0;
    f_1698 = 0;
    f_1688 = 0;
    f_168c = 0;
    for (i = 0; i < 9; i++)
        arr_169c[i] = 0;
    f_1bdc = 0;
    f_1be8 = 0;
    f_1be4 = 0;
    f_1be0 = 0;
    f_1bec = 0;
    f_1bf8 = 0;
    f_1bf4 = 0;
    f_1bf0 = 0;
    for (i = 0; i < 5; i++)
        ((int*)buf_1bae)[i] = 0;
    for (i = 0; i < 5; i++)
        ((int*)buf_1bc2)[i] = 0;
    if (full != 0 && info->civ_2a >= 0 && !g_game_6645c4->Get_5BB100())
        world_8c->civ_58->M_595B60(info->civ_2a, this);
    if (!g_game_6645c4->Get9D4_421780() && !g_game_6645c4->Get928_421760())
        tech_102c->Sweep_591290();
    obj_16c0->ApplyCiv_593D30(this);
    set_1c00 = new T59C600Set();
    alerts_105c = 0;
}
#pragma function(memset)
#endif
#pragma function(memset)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x59CBE0)
C_vt62B5A0_59CBE0::~C_vt62B5A0_59CBE0()
{
    if (tech_102c) {
        delete tech_102c;
        tech_102c = 0;
    }
    if (obj_16c0) {
        delete obj_16c0;
        obj_16c0 = 0;
    }
    if (ai_1068) {
        delete ai_1068;
        ai_1068 = 0;
    }
    if (res_1674) {
        delete res_1674;
        res_1674 = 0;
    }
    if (list_1bd8) {
        list_1bd8->Clear_499D50();
        delete list_1bd8;
        list_1bd8 = 0;
    }
    if (list_1c00) {
        list_1c00->Clear_499D50();
        delete list_1c00;
        list_1c00 = 0;
    }
    while (chain_105c) {
        TB5Alert* next = chain_105c->next_18;
        delete chain_105c;
        chain_105c = next;
    }
}
#endif

MATCH_FUNC(0x59CD30)
TB5Obj* TRIBE_Player::Create_59CD30(float x, float y, float z, short id, unsigned char state, float hp)
{
    TB5Obj* o;
    switch (id) {
    case 0x50: case 0x51: case 0x180: case 0x1e1: case 0x1e2: case 0x1e3:
    case 0x263: case 0x264: case 0x265: case 0x266: case 0x267: case 0x268:
    case 0x26a: case 0x26b: case 0x26c: case 0x297: case 0x298: case 0x29f: case 0x2a0:
        return 0;
    }
    o = 0;
    if (((TB5Proto**)masters_74)[id]) {
        o = ((T59CD30Proto*)((TB5Proto**)masters_74)[id])->Make_1C(this, x, y, z);
        if (state >= 7)
            o->Built_70();
        else if (state > 2)
            o->Vb5_1d();
        else if (o->proto_08->type_04 > 0x1e)
            o->SetHp_C0(hp);
        else
            o->b_35 = (unsigned char)hp;
        if (((TB5Proto**)masters_74)[id]->type_04 == 0x50 && state == 2)
            o->M_52F5D0(10000.0f);
    }
    return o;
}

#define P59CE70(o) ((char*)this + (o))
MATCH_FUNC(0x59CE70)
void TRIBE_Player::Save_59CE70(int fd)
{
#ifndef MATCHED_NATIVE
    this->RGE_Player::Save_4AC4E0(fd);
    sub_4BEBD0(fd, &g_65ca24, 1);
    sub_4BEBD0(fd, P59CE70(0xa0), 1);
    sub_4BEBD0(fd, P59CE70(0x1034), 4);
    sub_4BEBD0(fd, P59CE70(0x1060), 4);
    sub_4BEBD0(fd, P59CE70(0x1038), 4);
    sub_4BEBD0(fd, P59CE70(0x103c), 4);
    sub_4BEBD0(fd, P59CE70(0x1040), 1);
    sub_4BEBD0(fd, P59CE70(0x1044), 4);
    sub_4BEBD0(fd, P59CE70(0x1048), 4);
    sub_4BEBD0(fd, P59CE70(0x104c), 4);
    sub_4BEBD0(fd, P59CE70(0x1050), 1);
    sub_4BEBD0(fd, P59CE70(0x1054), 4);
    sub_4BEBD0(fd, P59CE70(0x1058), 4);
    sub_4BEBD0(fd, P59CE70(0x1030), 4);
    sub_4BEBD0(fd, &time_1064, 4);
    tech_102c->Save_591594(fd);
    sub_4BEBD0(fd, P59CE70(0x1678), 4);
    res_1674->Save_5387F0(fd);
    sub_4BEBD0(fd, P59CE70(0x166c), 4);
    sub_4BEBD0(fd, P59CE70(0x1670), 4);
    sub_4BEBD0(fd, &g_65ca24, 1);
    int i;
    for (i = 0; i < 9; i++)
    {
        sub_4BEBD0(fd, &stance_16c6[i], 1);
        sub_4BEBD0(fd, &b_16cf[i], 1);
        sub_4BEBD0(fd, &b_16d8[i], 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_00, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_01, 1);
        sub_4BEBD0(fd, &slots_16e4[i].time_08, 4);
        sub_4BEBD0(fd, &slots_16e4[i].b_0c, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_0d, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_0e, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_0f, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_10, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_11, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_12, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_13, 1);
        sub_4BEBD0(fd, &slots_16e4[i].i_14, 4);
        unsigned char len = (unsigned char)strlen(slots_16e4[i].text_18);
        sub_4BEBD0(fd, &len, 1);
        if (len > 0)
            sub_4BEBD0(fd, slots_16e4[i].text_18, len);
        sub_4BEBD0(fd, &slots_16e4[i].flag_7c, 1);
    }
    sub_4BEBD0(fd, &ally_1bac, 2);
    sub_4BEBD0(fd, &g_65ca24, 1);
    sub_4BEBD0(fd, P59CE70(0x1bae), 0x14);
    sub_4BEBD0(fd, slots_1bc2, 0x14);
    sub_4BEBD0(fd, &g_65ca24, 1);
    sub_4BEBD0(fd, P59CE70(0x1c08), 4);
    sub_4BEBD0(fd, P59CE70(0x1c0c), 4);
    sub_4BEBD0(fd, P59CE70(0x1c10), 4);
    sub_4BEBD0(fd, P59CE70(0x1c14), 4);
    sub_4BEBD0(fd, P59CE70(0x1c18), 4);
    sub_4BEBD0(fd, P59CE70(0x1c1c), 4);
    sub_4BEBD0(fd, P59CE70(0x1c20), 4);
    sub_4BEBD0(fd, &count_1c24, 4);
    sub_4BEBD0(fd, P59CE70(0x1c28), 4);
    sub_4BEBD0(fd, P59CE70(0x1c2c), 4);
    sub_4BEBD0(fd, P59CE70(0x1c30), 4);
    sub_4BEBD0(fd, P59CE70(0x1bfc), 1);
    sub_4BEBD0(fd, P59CE70(0x16c4), 1);
    sub_4BEBD0(fd, P59CE70(0x16c5), 1);
    sub_4BEBD0(fd, &count_1c04, 4);
    sub_4BEBD0(fd, P59CE70(0x167c), 4);
    sub_4BEBD0(fd, P59CE70(0x1684), 4);
    sub_4BEBD0(fd, P59CE70(0x1688), 4);
    sub_4BEBD0(fd, P59CE70(0x168c), 4);
    sub_4BEBD0(fd, P59CE70(0x1690), 4);
    sub_4BEBD0(fd, P59CE70(0x1698), 4);
    sub_4BEBD0(fd, P59CE70(0x1680), 4);
    sub_4BEBD0(fd, P59CE70(0x1694), 4);
    for (i = 0; i < 9; i++)
        sub_4BEBD0(fd, (int*)P59CE70(0x169c) + i, 4);
    ((T59CE70Links*)obj_16c0)->Save_593590(fd);
    sub_4BEBD0(fd, &g_65ca24, 1);
    if (*(int*)P59CE70(4) == 1)
    {
        int hasAi;
        if (view_1068 && g_comm_handler_664520->IsHost_42D490() == 1)
        {
            hasAi = 1;
            sub_4BEBD0(fd, &hasAi, 4);
            ((T59CE70Ai*)view_1068)->Save_3C(fd);
        }
        else
        {
            hasAi = 0;
            sub_4BEBD0(fd, &hasAi, 4);
        }
    }
    sub_4BEBD0(fd, &g_65ca24, 1);
#endif
}
#undef P59CE70

MATCH_FUNC(0x59D370)
void TRIBE_Player::Update_59D370()
{
    char buf[400];
    time_1064 += world_8c->delta_sec_a8;
    while (time_1064 >= 1.0f) {
        time_1064 -= 1.0f;
        res_1674->Update_538F90();
        if (g_game_6645c4->Get_5BAD50() == 1)
            attrs[0x58 / 4] = 100.0f;
        else if (g_game_6645c4->Get_5BAD50() == 2)
            attrs[0x58 / 4] = 100.0f;
        else
            attrs[0x58 / 4] = ((VisGrid*)visible_88)->Ratio_5DDCF0() * 100.0f;
        attrs[0xb0 / 4] = attrs[0x50 / 4] - (attrs[0x4c / 4] - attrs[0x2c / 4]);
        if (attrs[0xb0 / 4] < 0.0f)
            attrs[0xb0 / 4] = 0.0f;
        int i;
        for (i = 0; i < 9; i++) {
            if (slots_16e4[i].flag_7c == 1
                && world_8c->world_time_10 - slots_16e4[i].time_08 >= 240000)
                M_5A4A60(i, slots_16e4[i].b_00, 6, 0, 0);
        }
        TB5Alert** pp = &alerts_105c;
        while (*pp) {
            if ((*pp)->flags_14 & 4) {
                TB5Obj* o = ((TB5Obj*)world_8c->GetObject_5EA420((*pp)->id_00));
                if (o) {
                    if ((*pp)->flags_14 & 1)
                        g_game_6645c4->PlaySound_4222C0(0x10, 0, 0);
                    else if ((*pp)->flags_14 & 8)
                        g_game_6645c4->PlaySound_4222C0(0x2f, 0, 0);
                    else
                        g_game_6645c4->PlaySound_4222C0(0xf, 0, 0);
                    if (g_game_6645c4->screen_game_149c->map_1068)
                        ((T59D370View*)g_game_6645c4->screen_game_149c->map_1068)->AddPing_5C3260(o, 1);
                    if (g_game_6645c4->helpMode_B48 && g_chat_log_664524) {
                        if ((*pp)->flags_14 & 8)
                            sprintf_5FCE14(buf, g_game_6645c4->GetStringStatic_020(0x2912d));
                        else
                            sprintf_5FCE14(buf, g_game_6645c4->GetStringStatic_020(0x29128),
                                           world_8c->players_4c[(*pp)->player_08]->str_98);
                        g_chat_log_664524->AddLine_422A80(0, buf, (*pp)->player_08, 1);
                    }
                }
                (*pp)->flags_14 -= 4;
            }
            (*pp)->count_04--;
            if ((*pp)->count_04 < 0) {
                TB5Alert* next = (*pp)->next_18;
                free_5F90B0(*pp);
                *pp = next;
            } else {
                pp = &(*pp)->next_18;
            }
        }
        if (player_id > 0) {
            TB5ObjList* l = ((TB5ObjList*)list_78);
            int n = l->count_08;
            for (i = 0; i < n; i++) {
                TB5Obj* o = l->items_04[i];
                int cls = o->proto_08->class_16;
                int id = o->proto_08->id_10;
                if (!(cls == 0xb || cls == 0x1e || cls == 0x1b || cls == 0x34 || cls == 0x27
                      || cls == 1 || cls == 0x2a || cls == 0x15 || cls == 0x14 || cls == 2
                      || cls == 0x13 || cls == 0x31 || cls == 0x25 || cls == 0x3a || cls == 0xe
                      || id == 0x46 || id == 0x67 || id == 0xd1 || id == 0x80 || id == 0x256
                      || id == 0x248 || id == 0x44 || id == 0x232
                      || (id >= 0x270 && id <= 0x272) || (id >= 0x2c8 && id <= 0x2cf))
                    && o->b_48 == 2)
                    goto found;
                if ((cls == 0x33 || cls == 0x36) && !o->b_48)
                    goto found;
            }
            goto lost;
        found:
            if (!g_game_6645c4->Get_5BB150() || type_count_2d0[434] != 0)
                continue;
        lost:
            this->SetState_4AACE0(2);
            attrs[0xb4 / 4] = 0.0f;
        }
    }
    RGE_Player::Update_4AC440();
    int seed = rand_5FCA45();
    int cur = world_8c->player_index_11c;
    if (cur == -1 || (cur == player_id && (!view_1068 || b_a2)))
        world_8c->NextPlayer_5EA1F0(3);
    if (view_1068 && g_comm_handler_664520->IsHost_42D490() && g_comm_handler_664520->M_42F5F0() == 1
        && g_comm_handler_664520->cmdLog_1610->playing_4 <= 0 && !b_a2)
        ((T59D370ViewVt*)view_1068)->EndTurn_30(0);
    srand_5FCA3B(seed);
    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Poll_48B5B0();
}

MATCH_FUNC(0x59D7F0)
void __cdecl sub_59D7F0()
{
    sub_4AC4B0();
}

MATCH_FUNC(0x59D800)
void TRIBE_Player::Save_59D800(int fd)
{
    Base_408650(fd);
    sub_4BEBD0(fd, &attrs[0], 4);
    sub_4BEBD0(fd, &attrs[1], 4);
    sub_4BEBD0(fd, &attrs[3], 4);
    sub_4BEBD0(fd, &attrs[2], 4);
    sub_4BEBD0(fd, &attrs[56], 4);
    sub_4BEBD0(fd, &attrs[9], 4);
}

MATCH_FUNC(0x59D890)
void TRIBE_Player::Load_59D890(int fd, int a2, float ver)
{
#ifndef MATCHED_NATIVE
    Load_4AB2C0(fd, a2, ver);
    if (tech_102c)
        delete (T59D890Tech*)tech_102c;
    if (ver > 1.06) {
        sub_4BE980(fd, attrs, 4);
        sub_4BE980(fd, (attrs + 1), 4);
        sub_4BE980(fd, (attrs + 3), 4);
        sub_4BE980(fd, (attrs + 2), 4);
    }
    if (ver > 1.12) {
        sub_4BE980(fd, (attrs + 0x38), 4);
        sub_4BE980(fd, (attrs + 9), 4);
    }
    attrs[0x1e] = 0;
    attrs[0x15] = 0;
    if (ver <= 1.03) {
        tech_102c = (TB5Tech*)new T59D890Tech(fd, ((T59D890World*)world_8c)->techsrc_1f4, this, 0);
    } else {
        tech_102c = (TB5Tech*)new T59D890Tech(((T59D890World*)world_8c)->techsrc_1f4, this, 0);
        if (f_15c >= 0 && !g_game_6645c4->Get_5BB100() && !((T59D890World*)world_8c)->scen_6c->M_5C1A30(2))
            ((T59D890World*)world_8c)->civ_58->M_595B60((short)f_15c, this);
        obj_16c0->ApplyCiv_593D30(this);
        if (g_game_6645c4->field_1DC != 7)
            ((T59D890World*)world_8c)->scen_6c->ApplyPlayerLists_5C21F0(this);
    }
    tech_102c->Sweep_591290();
#endif
}

// relation (+0xD4) onto the +0x16C6 stance bytes (0 -> 4, 1 -> 3, 3 -> 2).
MATCH_FUNC(0x59DAC0)
void TRIBE_Player::LoadGated_59DAC0(int a1, int a2, int a3)
{
    LoadGated_4AB660(a1, a2, a3);
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (i != player_id) {
            switch (((unsigned char*)diplomacy)[i]) {
            case 3:
                stance_16c6[i] = 2;
                break;
            case 1:
                stance_16c6[i] = 3;
                break;
            case 0:
                stance_16c6[i] = 4;
                break;
            }
        }
    }
}

#define B5_MARK(fd) if (g_6611fc >= 10.55f) sub_4BE980(fd, &g_75fc58, 1)
MATCH_FUNC(0x59DB40)
void TRIBE_Player::LoadObjs_59DB40(int fd)
{
#ifndef MATCHED_NATIVE
    int kind;
    B5_MARK(fd);
    if (g_6611fc >= 9.28f) {
        sub_4BE980(fd, &obj_count, 4);
    } else {
        short n;
        sub_4BE980(fd, &n, 2);
        obj_count = n;
    }
    if (!player_id)
        ((unsigned char*)this)[0x155] = 0;
    if (obj_count > 0) {
        masters_74 = (S622368Obj**)((TB5Proto**)calloc_5F8FF0(obj_count, 4));
        sub_4BE980(fd, masters_74, obj_count * 4);
        B5_MARK(fd);
        for (short i = 0; i < obj_count; i++) {
            if (((TB5Proto**)masters_74)[i]) {
                B5_MARK(fd);
                sub_4BE980(fd, &kind, 1);
                LoadMaster_59DF30(fd, i, kind, ((int)world_8c->sprites_44), ((int)world_8c->sounds_3c));
                B5_MARK(fd);
            }
        }
    } else {
        masters_74 = 0;
    }
    B5_MARK(fd);
    visible_88 = (T5DDB90*)((VisGrid*)new T59DB40Obj88(fd, world_8c));
    map_164 = (S622368Map*)(new T59DB40Obj164(fd, this));
    B5_MARK(fd);
    list_78 = (S622368List*)((TB5ObjList*)new T59DB40List(0x800, 0x200));
    if (!player_id)
        list_7c = (S622368List*)((TB5ObjList*)new T59DB40List(0x4000, 0x2000));
    else
        list_7c = (S622368List*)((TB5ObjList*)new T59DB40List(0x40, 0x80));
    list_80 = (S622368List*)((TB5ObjList*)new T59DB40List(0x200, 0x200));
    ((T59DB40List*)list_78)->Load_49A1A0(fd, world_8c);
    B5_MARK(fd);
    ((T59DB40List*)list_7c)->Load_49A1A0(fd, world_8c);
    B5_MARK(fd);
    ((T59DB40List*)list_80)->Load_49A1A0(fd, world_8c);
    for (int k = 0; k < list_78->count; k++) {
        TB5Obj* o = ((TB5ObjList*)list_78)->items_04[k];
        if (o->proto_08->type_04 == 0x50 && o->proto_08->field_1fa >= 0)
            set_1c00->Add_499D90(o);
    }
    B5_MARK(fd);
#endif
}
#undef B5_MARK

MATCH_FUNC(0x59DF30)
void TRIBE_Player::LoadMaster_59DF30(int fd, short i, char kind, int a, int b)
{
#ifndef MATCHED_NATIVE
    if (g_6611fc >= 10.8f) {
        switch (kind) {
        case 0x46:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Unit(fd, ((T59DF30Civ**)world_8c->entries_54)[((unsigned char*)this)[0x155]]->set_1c, a, b, 1);
            break;
        case 0x50:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Bldg(fd, ((T59DF30Civ**)world_8c->entries_54)[((unsigned char*)this)[0x155]]->set_1c, a, b, 1);
            break;
        case 0xf:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Dopp(fd, ((T59DF30Civ**)world_8c->entries_54)[((unsigned char*)this)[0x155]]->set_1c, a, b, 1);
            break;
        default:
            RGE_Player::LoadRec_4ABBD0(fd, i, kind, a, b);
            break;
        }
    } else {
        switch (kind) {
        case 0x46:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Unit(fd, a, b, 1);
            break;
        case 0x50:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Bldg(fd, a, b, 1);
            break;
        case 0xf:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Dopp(fd, a, b, 1);
            break;
        default:
            RGE_Player::LoadRec_4ABBD0(fd, i, kind, a, b);
            break;
        }
    }
#endif
}

// 0x59E300 — cost of master object id scaled by mult into three
// (kind, amount) pairs (kind -1 = unused); optional name id. When the
// player can afford it (0x59F7F0) amounts above the stock are capped and the
// 0x59E1F0 — set the player state; on resigning (state 2) hand all six
// stock resources (0..3, 9, 0x38) and the transferable objects (+0x97 >= 2,
// slot +0x4C) to the heir player +0x1BAC.
MATCH_FUNC(0x59E1F0)
void TRIBE_Player::SetState_59E1F0(char st)
{
    char old = b_a2;
    RGE_Player::SetState_4AACE0(st);
    if (b_a2 == 2 && old != 2) {
        Resign_5A5890();
        if (ally_1bac > 0 && !world_8c->game_state_29) {
            TRIBE_Player* heir = (TRIBE_Player*)world_8c->players_4c[ally_1bac];
            for (int k = 0; k < 6; k++) {
                int r = 0;
                switch (k) {
                case 0: r = 0; break;
                case 1: r = 1; break;
                case 2: r = 2; break;
                case 3: r = 3; break;
                case 4: r = 9; break;
                case 5: r = 0x38; break;
                }
                heir->attrs[r] = attrs[r] + heir->attrs[r];
                attrs[r] = 0;
            }
            TB5Obj** objs = ((TB5ObjList*)list_78)->items_04;
            for (int i = 0; i < list_78->count; i++) {
                if (objs[i]->proto_08->b_97 >= 2)
                    objs[i]->Give_4C(heir);
            }
        }
    }
}

// shortfall is moved onto the gold (3) entry.
MATCH_FUNC(0x59E300)
void TRIBE_Player::GetCost_59E300(short id, int* name, short* k0, short* a0, short* k1, short* a1,
                                short* k2, short* a2, float mult)
{
    short extra = 0;
    short have;
    *k0 = -1;
    *a0 = 0;
    *k1 = -1;
    *a1 = 0;
    *k2 = -1;
    *a2 = 0;
    char ok = CanAfford_59F7F0(id, 0, 1.0f, 0, 0, 0);
    TB5Proto* m = ((TB5Proto**)masters_74)[id];
    if (!m || m->type_04 < 0x46)
        return;
    if (name)
        *name = m->name_08;
    *k0 = m->cost_16c[0].kind;
    if (*k0 >= 0) {
        *a0 = (short)(m->cost_16c[0].amount * mult);
        if (*a0 > attrs[*k0] && ok) {
            have = (short)attrs[*k0];
            extra += *a0 - have;
            *a0 = have;
        }
    }
    *k1 = m->cost_16c[1].kind;
    if (*k1 >= 0) {
        *a1 = (short)(m->cost_16c[1].amount * mult);
        if (*a1 > attrs[*k1] && ok) {
            have = (short)attrs[*k1];
            extra += *a1 - have;
            *a1 = have;
        }
    }
    *k2 = m->cost_16c[2].kind;
    if (*k2 >= 0) {
        *a2 = (short)(m->cost_16c[2].amount * mult);
        if (*a2 > attrs[*k2] && ok) {
            have = (short)attrs[*k2];
            extra += *a2 - have;
            *a2 = have;
        }
    }
    if (extra > 0) {
        if (*k0 == 3 || *k0 == -1) {
            *k0 = 3;
            *a0 += extra;
        } else if (*k1 == 3 || *k1 == -1) {
            *k1 = 3;
            *a1 += extra;
        } else if (*k2 == 3 || *k2 == -1) {
            *k2 = 3;
            *a2 = extra;
        }
    }
    if (*a0 <= 0)
        *k0 = -1;
    if (*a1 <= 0)
        *k1 = -1;
    if (*a2 <= 0)
        *k2 = -1;
}

// 0x59E570 — next object of master type `type` after `after` in the
// object list (+0x48 <= 2); else the first one with +0x48 == 2.
MATCH_FUNC(0x59E570)
TB5Obj* TRIBE_Player::NextOfType_59E570(short type, TB5Obj* after)
{
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int n = list_78->count;
    int i;
    if (after) {
        int found = 0;
        for (i = 0; i < n; i++) {
            TB5Obj* o = items[i];
            if (found) {
                if (o->proto_08->id_10 == type && o->b_48 <= 2)
                    return o;
            } else if (o == after) {
                found = 1;
            }
        }
    }
    for (i = 0; i < n; i++) {
        TB5Obj* o = items[i];
        if (o && o->proto_08->id_10 == type && o->b_48 == 2)
            return o;
    }
    return 0;
}

// 0x59E600 — create an object (base 0x4AD4F0); for new placements also tell
// the world (0x5C9E10) and give buildings (type 0x50) 10000 of +0x38 via
// 0x52F5D0; in game mode 7 notify the +0x18 owner of classes 5/0x21/0x1F.
// Then mark it explored for every player that can see its tile. The second
// half dereferences obj without a null check (original behaviour).
MATCH_FUNC(0x59E600)
TB5Obj* TRIBE_Player::Make_59E600(int a1, float a2, float a3, float a4, int a5)
{
    TB5Obj* obj = Base_4AD4F0(a1, a2, a3, a4, a5);
    if (obj) {
        if (a5) {
            ((TRIBE_World*)world_8c)->ClearFootprint_5C9E10((short)player_id, a1, a2, a3, 0);
            if (obj->proto_08->type_04 == 0x50)
                obj->M_52F5D0(10000.0f);
        }
        if (g_game_6645c4->gameMode_1D8 == 7) {
            short c = obj->proto_08->class_16;
            if ((c == 5 || c == 0x21 || c == 0x1f) && obj->sub_18)
                obj->sub_18->Notify_1C(obj->f_10, 5);
        }
    }
    if (obj->proto_08->b_b1 && !world_8c->game_state_29) {
        int x = (int)obj->x_38;
        int y = (int)obj->y_3c;
        for (int i = 0; i < world_8c->player_count_48; i++) {
            if (((TB5Visible*)world_8c->players_4c[i]->visible_88)->Get_5DDB50(x, y))
                ((C_objlists*)world_8c->players_4c[i]->map_164)->Add_5DD5F0(obj->id_04, obj->proto_08->b_b3);
        }
    }
    return obj;
}

MATCH_FUNC(0x59E740)
void TRIBE_Player::List_59E740(T59E740Item** out, short* count, short kind)
{
    short n = 0;
    C_cluster_58F260_Rec* recs = ((C_cluster_58F260*)((TRIBE_World*)world_8c)->obj_1f4)->recs_0;
    short i;
    short k0, a0, k1, a1, k2, a2;
    for (i = 0; i < tech_102c->count_04; i++) {
        if (((short*)(tech_102c->table_00 + (i << 4)))[2] == 1 && recs[i].w30 == kind)
            n++;
    }
    if (*out) {
        free_5F90B0(*out);
        *out = 0;
    }
    *count = n;
    if (n == 0)
        return;
    *out = (T59E740Item*)calloc_5F8FF0(n, 0x28);
    short j = 0;
    for (i = 0; i < tech_102c->count_04; i++) {
        if (((short*)(tech_102c->table_00 + (i << 4)))[2] == 1 && recs[i].w30 == kind) {
            (*out)[j].idx_04 = i;
            (*out)[j].w_06 = recs[i].w2c;
            (*out)[j].id_00 = (int)recs[i].name_0;
            tech_102c->Costs_59088F(i, &k0, &a0, &k1, &a1, &k2, &a2);
            (*out)[j].k0_08 = k0;
            (*out)[j].a0_0c = a0;
            (*out)[j].k1_10 = k1;
            (*out)[j].a1_14 = a1;
            (*out)[j].k2_18 = k2;
            (*out)[j].a2_1c = a2;
            (*out)[j].f_20 = tech_102c->M_591AD5(i);
            (*out)[j].f_24 = tech_102c->M_591B0E(i);
            j++;
        }
    }
}

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x59E910)
void TRIBE_Player::List_59E910(T59E740Item** out, short* count, short kind)
{
    short n = 0;
    short flag = 0;
    short i;
    short k0, a0, k1, a1, k2, a2;
    for (i = 0; i < obj_count; i++) {
        T59E910Proto* m = P59E910(i);
        if (m && m->type_04 >= 0x46 && m->b_5a && m->w_180 == kind && !m->b_5b)
            n++;
    }
    if (kind == 0x76 && attrs[0x30] == g_61c584 && !P59E910(0x26d)->b_5b &&
        obj_count > 0x26d && P59E910(0x26d) && !P59E910(0x26d)->b_5a) {
        flag = 1;
        for (int k = 0; k < list_78->count; k++) {
            short id = ((TB5ObjList*)list_78)->items_04[k]->proto_08->id_10;
            if (id == 0x26d || id == 0x6d)
                flag = 0;
        }
        if (flag)
            n++;
    }
    if (*out) {
        free_5F90B0(*out);
        *out = 0;
    }
    *count = n;
    if (n == 0)
        return;
    *out = (T59E740Item*)calloc_5F8FF0(n, 0x28);
    short j = 0;
    for (i = 0; i < obj_count; i++) {
        if (P59E910(i) && P59E910(i)->type_04 >= 0x46 && P59E910(i)->b_5a &&
            P59E910(i)->w_180 == kind && !P59E910(0x26d)->b_5b) {
            (*out)[j].idx_04 = i;
            (*out)[j].w_06 = P59E910(i)->w_54;
            (*out)[j].id_00 = P59E910(i)->name_08;
            GetCost_59E300(i, 0, &k0, &a0, &k1, &a1, &k2, &a2, 1.0f);
            (*out)[j].k0_08 = k0;
            (*out)[j].a0_0c = a0;
            (*out)[j].k1_10 = k1;
            (*out)[j].a1_14 = a1;
            (*out)[j].k2_18 = k2;
            (*out)[j].a2_1c = a2;
            (*out)[j].f_20 = P59E910(i)->Get_40A430();
            (*out)[j].f_24 = P59E910(i)->Get_47ADA0();
            j++;
        }
    }
    if (flag) {
        (*out)[j].idx_04 = 0x26d;
        (*out)[j].w_06 = P59E910(0x26d)->w_54;
        (*out)[j].id_00 = P59E910(0x26d)->name_08;
        GetCost_59E300(0x26d, 0, &k0, &a0, &k1, &a1, &k2, &a2, 1.0f);
        (*out)[j].k0_08 = k0;
        (*out)[j].a0_0c = a0;
        (*out)[j].k1_10 = k1;
        (*out)[j].a1_14 = a1;
        (*out)[j].k2_18 = k2;
        (*out)[j].a2_1c = a2;
        (*out)[j].f_20 = P59E910(0x26d)->Get_40A430();
        (*out)[j].f_24 = P59E910(0x26d)->Get_47ADA0();
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59EC80 — build command for object o: types 0x165 / 0x116 queue master
// object 0x32 / 0xC7 at o (0x59ED30) when affordable, else notify 0x7E;
// anything else goes to the base (0x4AE130).
MATCH_FUNC(0x59EC80)
char TRIBE_Player::Build_59EC80(TB5Obj* o, int a2, int a3)
{
    short tid;
    if (o && ((tid = o->proto_08->id_10) == 0x165 || tid == 0x116)) {
        short t = tid == 0x165 ? 0x32 : 0xc7;
        short why;
        if (CanAfford_59F7F0(t, &why, 1.0f, 0, 0, 0))
            return Cmd_59ED30(t, o->x_38, o->y_3c, 0);
        g_game_6645c4->Notify_40(0x7e, player_id, o->id_04, 0, 0);
        return 0;
    }
    return CmdOrder_4AE130(o, a2, a3);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x59ED30)
char TRIBE_Player::Cmd_59ED30(short id, float x, float y, int a4)
{
#ifndef MATCHED_NATIVE
    TB5Proto* p = ((TB5Proto**)masters_74)[id];
    if (p && (p->b_5a || id == 0x26d)) {
        TB5Obj** objs;
        int n;
        if (id == 0xc7) {
            if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, 0x15, -1, -1, 0, 0)) {
                ((TB5World68*)world_8c->sim_68)->Send102_58DA50(objs, n, id, x, y, a4);
                return 1;
            }
        } else if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, 4, -1, -1, 0, 0)) {
            if (objs[0]->proto_08->b_10c == 2)
                ((T59ED30Proto*)((TB5Proto**)masters_74)[0xd4])->Hook_30(this);
            else
                ((T59ED30Proto*)((TB5Proto**)masters_74)[0x76])->Hook_30(this);
            ((TB5World68*)world_8c->sim_68)->Send102_58DA50(objs, n, id, x, y, a4);
            return 1;
        }
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59EE50 — queue master object id (0x58DBF0) for the selection (kind 4)
// with the same slot +0x30 hook.
MATCH_FUNC(0x59EE50)
char TRIBE_Player::Cmd_59EE50(short id, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    TB5Proto* p = ((TB5Proto**)masters_74)[id];
    if (!p || !p->b_5a)
        return 0;
    TB5Obj** objs;
    int n;
    if (!this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, 4, -1, -1, 0, 0))
        return 0;
    if (objs[0]->proto_08->b_10c == 2)
        ((T59ED30Proto*)((TB5Proto**)masters_74)[0xd4])->Hook_30(this);
    else
        ((T59ED30Proto*)((TB5Proto**)masters_74)[0x76])->Hook_30(this);
    ((TB5World68*)world_8c->sim_68)->Send105_58DBF0(objs, n, id, a2, a3, a4, a5);
    return 1;
#else
    return 0;
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59EF10 — command 0x65 for the +0x1A4 object when it is a building.
MATCH_FUNC(0x59EF10)
char TRIBE_Player::Cmd_59EF10(int a)
{
    TB5Obj* o = ((TB5Obj*)ADDR(selected_1a4));
    if (o && o->proto_08->type_04 == 0x50) {
        ((TB5World68*)world_8c->sim_68)->Send101_58D950(o, a);
        return 1;
    }
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59EF50 — command 0x6A for one of our own buildings / type-0x46 objects.
MATCH_FUNC(0x59EF50)
char TRIBE_Player::Cmd_59EF50(TB5Obj* o)
{
    if (o && o->owner_0c == this) {
        unsigned char t = o->proto_08->type_04;
        if (t == 0x50 || t == 0x46) {
            ((TB5World68*)world_8c->sim_68)->Send106_58E080(o);
            return 1;
        }
    }
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59EF90 — command for the current selection (kind 5).
MATCH_FUNC(0x59EF90)
char TRIBE_Player::Cmd_59EF90(int a)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, -1, -1, 5, 0, 0)) {
        objs[0]->Vb5_2e();
        ((TB5World68*)world_8c->sim_68)->Send109_58E230(objs, n, a);
        return 1;
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F000 — command 0x?? (a, player, b).
MATCH_FUNC(0x59F000)
char TRIBE_Player::Cmd_59F000(int a, int b)
{
    ((TB5World68*)world_8c->sim_68)->Send109_58E2E0(a, player_id, b);
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F030 — command for the current selection (kind 4).
MATCH_FUNC(0x59F030)
char TRIBE_Player::Cmd_59F030(int a, int b)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, -1, -1, 4, 0, 0)) {
        objs[0]->Vb5_2e();
        ((TB5World68*)world_8c->sim_68)->Send107_58E0E0(objs, n, a, b);
        return 1;
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F0A0 — command 6 for the selection; the first live (+0x44 > 0)
// member that is a class-0x15 type, or a class-4 unit whose civ (+0x4C)
// selects one of the per-civ types, gets its type's slot +0x30(this) hook.
MATCH_FUNC(0x59F0A0)
char TRIBE_Player::Cmd_59F0A0()
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    short n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)((int*)&n), 4, -1, -1, -1, 0, 0)) {
    TB5Proto* t = 0;
    for (int i = 0; i < n; i++) {
        if (t)
            break;
        TB5Obj* o = objs[i];
        if (o->f44 > 0.0f) {
            TB5Proto* p = o->proto_08;
            if (p->class_16 == 0x15) {
                t = p;
            } else if (p->class_16 == 4) {
                int b = p->b_10c == 1;
                switch (o->civ_4c) {
                case 0:
                    t = ((TB5Proto**)masters_74)[b ? 0x250 : 0x24e];
                    break;
                case 0x10:
                    t = ((TB5Proto**)masters_74)[b ? 0x78 : 0x162];
                    break;
                case 1:
                    t = ((TB5Proto**)masters_74)[b ? 0x7b : 0xda];
                    break;
                case 2:
                    t = ((TB5Proto**)masters_74)[b ? 0x7c : 0xdc];
                    break;
                case 3:
                    t = ((TB5Proto**)masters_74)[b ? 0x243 : 0x245];
                    break;
                case 0xf:
                    t = ((TB5Proto**)masters_74)[b ? 0x7a : 0xd8];
                    break;
                case 0x11:
                    t = ((TB5Proto**)masters_74)[b ? 0x38 : 0x39];
                    break;
                }
            }
        }
    }
    if (t)
        ((T59ED30Proto*)t)->Hook_30(this);
    ((TB5World68*)world_8c->sim_68)->SendUnitOrder_58E4A0(objs, n, 6, 0, 0, -1.0f, -1.0f, -1);
    return 1;
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F250 — command slot +0x18 (player, a1, a2, a3, a4) unless a2 is -1 or a3 is 0.
MATCH_FUNC(0x59F250)
char TRIBE_Player::Cmd_59F250(int a1, int a2, float a3, int a4)
{
    if (a2 == -1 || a3 == 0.0f)
        return 0;
#ifndef MATCHED_NATIVE
    ((T59F250Cmd*)world_8c->sim_68)->Cmd_18(player_id, a1, a2, a3, a4);
#endif
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x59F2A0)
char TRIBE_Player::Repair_59F2A0(TB5Obj* t)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (((t->owner_0c == this || this->IsSelf_4AAEE0(t->owner_0c->player_id)
          || t->owner_0c->player_id == 0)
         && t->proto_08->type_04 == 0x50 && Hurt59F2A0(t) && t->b_48 < 3)
        || ((t->owner_0c == this
             || (this->IsSelf_4AAEE0(t->owner_0c->player_id)
                 && t->owner_0c->IsSelf_4AAEE0(player_id)))
            && (t->proto_08->class_16 == 0x14 || t->proto_08->class_16 == 0x15
                || t->proto_08->class_16 == 0x16 || t->proto_08->class_16 == 2
                || t->proto_08->class_16 == 0x35 || t->proto_08->class_16 == 0xd
                || t->proto_08->class_16 == 0x33 || t->proto_08->class_16 == 0x36
                || t->proto_08->class_16 == 0x37)
            && Hurt59F2A0(t) && t->b_48 < 3)) {
        if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, 4, -1, -1, 0, 0)) {
            T59F400Res* r = (T59F400Res*)objs[0]->Find_C8((int)t, 0, 0, 0);
            if (r)
                r->Bind_30(this);
            ((TB5World68*)world_8c->sim_68)->Send110_58E330(objs, n, t);
            return 1;
        }
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F400 — selection command (kind -1): the leader's slot +0xC8 result
// gets slot +0x30(this); then command 0x58E4A0 (type 5).
MATCH_FUNC(0x59F400)
char TRIBE_Player::Cmd_59F400(int a)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, -1, -1, -1, 0, 0)) {
        T59F400Res* r = (T59F400Res*)objs[0]->Find_C8(a, 0, 0, 0);
        if (r)
            r->Bind_30(this);
        ((TB5World68*)world_8c->sim_68)->SendUnitOrder_58E4A0(objs, n, 5, 0, a, -1.0f, -1.0f, -1);
        return 1;
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F490 — selection command (kind 7) 0x58E5E0.
MATCH_FUNC(0x59F490)
char TRIBE_Player::Cmd_59F490(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, -1, -1, 7, 0, 0)) {
        objs[0]->Vb5_2e();
        ((TB5World68*)world_8c->sim_68)->Send111_58E5E0(objs, n, a1, a2, 0, -1);
        return 1;
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F500 — attack-building command (needs the +0x1A4 object and attribute
// 0x52 > 0): enemy buildings with +0x48 < 3 above ~half health use mode 1;
// a class-0x39 +0x1A4 object against enemy class-4 objects uses mode 2.
MATCH_FUNC(0x59F500)
char TRIBE_Player::Cmd_59F500(TB5Obj* t)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (selected_1a4 && attrs[0x52] > 0.0f) {
        if (t->owner_0c != this && !this->IsSelf_4AAEE0(t->owner_0c->player_id)
            && t->proto_08->type_04 == 0x50 && t->b_48 < 3
            && t->hp_30 / t->proto_08->hp_2a >= 0.5045f) {
            if (!this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, 0x39, -1, 4, 0, 0))
                return 0;
            T59F400Res* r = (T59F400Res*)objs[0]->Find_C8((int)t, 0, 0, 0);
            if (r)
                r->Bind_30(this);
            ((TB5World68*)world_8c->sim_68)->Send116_58E3E0(objs, n, t, 1);
            return 1;
        }
        if (((TB5Obj*)ADDR(selected_1a4))->proto_08->class_16 == 0x39 && t->owner_0c != this
            && !this->IsSelf_4AAEE0(t->owner_0c->player_id)
            && t->proto_08->class_16 == 4 && t->b_48 < 3) {
            if (!this->GetSelected_4ADD70((int*)(&objs), (short*)(&n), 4, 0x39, -1, -1, 0, 0))
                return 0;
            T59F400Res* r = (T59F400Res*)objs[0]->Find_C8((int)t, 0, 0, 0);
            if (r)
                r->Bind_30(this);
            ((TB5World68*)world_8c->sim_68)->Send116_58E3E0(objs, n, t, 2);
            return 1;
        }
    }
#endif
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F6B0 / 0x59F750 — commands 0x58E910 / 0x58E950 for kinds 0, 1, 2 and
// 0x38 with the +0x1A4 object's id (-1 none).
// The original's byte-indexed jump table (2 entries) needs explicit labels for
// 3..0x37 that `goto` the default (a `break` is dropped before lowering, a
// separate `return 0` gives a third entry).
MATCH_FUNC(0x59F6B0)
char TRIBE_Player::Cmd_59F6B0(unsigned char a)
{
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 0x38:
        ((TB5World68*)world_8c->sim_68)->Send122_58E910((char)player_id, a, selected_1a4 ? ((TB5Obj*)ADDR(selected_1a4))->id_04 : -1);
        return 1;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
    case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55:
        goto none;
    default:
    none:
        return 0;
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x59F750)
char TRIBE_Player::Cmd_59F750(unsigned char a)
{
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 0x38:
        ((TB5World68*)world_8c->sim_68)->Send123_58E950((char)player_id, a, selected_1a4 ? ((TB5Obj*)ADDR(selected_1a4))->id_04 : -1);
        return 1;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
    case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55:
        goto none;
    default:
    none:
        return 0;
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59F7F0 — can the player afford master object id (cost scaled by mult)?
// Buildings with an upgrade use the upgraded type's cost. Kind 4 is the
// population check (skipped with noPop): *why = 0x20 when housed out, 4 when
// a house would help. Resources 0..3 optionally net of the +0x40 / +0x50
// reservations; *why = the missing resource.
// WIP: 1-byte diff: original re-reads type_04 for the == 0x50 test (cmp byte
// [eax+4] twice), ours caches it in dl. Tried split ifs, a local, a second
// struct view, masters_74[id] re-index, permute.py (no gain).
// W7-8: a TU-local view does not stop the CSE; declaring m after the first
// guard and reading masters_74[id] directly in it prevents it (0x50 re-read).
MATCH_FUNC(0x59F7F0)
char TRIBE_Player::CanAfford_59F7F0(short id, short* why, float mult, int noPop, int a5, int a6)
{
    if (why)
        *why = -1;
    if (!((TB5Proto**)masters_74)[id] || ((TB5Proto**)masters_74)[id]->type_04 < 0x46) {
        if (why)
            *why = -1;
        return 0;
    }
    TB5Proto* m = ((TB5Proto**)masters_74)[id];
    if (m->type_04 == 0x50 && m->upgrade_1f8 != -1 && ((TB5Proto**)masters_74)[m->upgrade_1f8])
        m = ((TB5Proto**)masters_74)[m->upgrade_1f8];
    for (int i = 0; i < 3; i++) {
        int kind = m->cost_16c[i].kind;
        if (kind < 0)
            continue;
        float need = m->cost_16c[i].amount * mult;
        if (kind == 4) {
            if (noPop)
                continue;
            if (!(attrs[0x2c / 4] < attrs[0x80 / 4])) {
                if (why)
                    *why = 0x20;
                return 0;
            }
            float cap = attrs[0x10 / 4] + attrs[0x2c / 4];
            float lim = attrs[0x80 / 4];
            if (lim < cap)
                cap = attrs[0x80 / 4];
            if (attrs[0x140 / 4] + attrs[0x2c / 4] + need > cap) {
                if (why) {
                    if (attrs[0x2c / 4] + attrs[0x10 / 4] < attrs[0x80 / 4])
                        *why = 4;
                    else
                        *why = 0x20;
                }
                return 0;
            }
        } else {
            float have = attrs[kind];
            if (kind == 0 || kind == 1 || kind == 2 || kind == 3) {
                if (a5)
                    have -= field_40[kind];
                if (a6)
                    have -= field_50[kind];
            }
            if (have < need) {
                if (why)
                    *why = kind;
                return 0;
            }
        }
    }
    return 1;
}
#undef P59E910

#define EJ_CMP(v, op, x) \
    { int r = 0; \
    switch (op) { \
    case 0: r = v < x; break; \
    case 1: r = v <= x; break; \
    case 2: r = v > x; break; \
    case 3: r = v >= x; break; \
    case 4: r = v == x; break; \
    case 5: r = v != x; break; \
    } \
    return r; }
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
#define EJ_VER (*(float*)&g_ej_741f98)
#pragma intrinsic(memset)
MATCH_FUNC(0x59F980)
char TRIBE_Player::Can_59F980(int id, float f, int b)
{
#ifndef MATCHED_NATIVE
    if (CanAfford_59F7F0(id, 0, f, b, 0, 0))
    {
        RGE_Master_Static_Object* t = (RGE_Master_Static_Object*)masters_74[(short)id];
        char* c = (char*)t + 0x170;
        int n = 3;
        do
        {
            int idx = *(short*)(c - 4);
            if (idx >= 0 && *(unsigned char*)c)
                attrs[idx] = attrs[idx] - (float)*(short*)(c - 2) * f;
            c += 6;
        } while (--n);
        return 1;
    }
    return 0;
#else
    return 0;
#endif
}
#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER
#pragma function(memset)

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59FA00 — add master object id's flagged cost entries (types >= 0x46) to
// the attributes.
MATCH_FUNC(0x59FA00)
void TRIBE_Player::AddCost_59FA00(short id)
{
    TB5Proto* p = ((TB5Proto**)masters_74)[id];
    if (p->type_04 >= 0x46) {
        for (int i = 0; i < 3; i++) {
            if (p->cost_16c[i].kind >= 0 && (char)p->cost_16c[i].flag)
                attrs[p->cost_16c[i].kind] += p->cost_16c[i].amount;
        }
    }
}
#undef P59E910

#define EJ_CMP(v, op, x) \
    { int r = 0; \
    switch (op) { \
    case 0: r = v < x; break; \
    case 1: r = v <= x; break; \
    case 2: r = v > x; break; \
    case 3: r = v >= x; break; \
    case 4: r = v == x; break; \
    case 5: r = v != x; break; \
    } \
    return r; }
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
#define EJ_VER (*(float*)&g_ej_741f98)
#pragma intrinsic(memset)
MATCH_FUNC(0x59FA60)
char TRIBE_Player::Can_59FA60(int id, int a, int b, int c)
{
#ifndef MATCHED_NATIVE
    return ((EJ_Player552*)this)->list_102c->CanAfford_590AFF(id, a, b, c);   // TRIBE_Player +0x102C
#else
    return 0;
#endif
}
#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER
#pragma function(memset)

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59FA90 — attribute 3 (net of the +0x4C / +0x5C reservations when asked)
// is at least 400.
MATCH_FUNC(0x59FA90)
int TRIBE_Player::M_59FA90(int a1, int a2)
{
    float v = attrs[3];
    if (a1)
        v -= field_40[3];
    if (a2)
        v -= field_50[3];
    if (v < 400.0f)
        return 0;
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59FAD0 — tech tree +0x102C: 0x591A3D when flag is set, else 0x5919A5.
MATCH_FUNC(0x59FAD0)
void TRIBE_Player::Tech_59FAD0(int a1, char flag)
{
    if (flag)
        tech_102c->M_591A3D(a1);
    else
        tech_102c->M_5919A5(a1);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x59FB00 — age advance a (0x17..0x19, 0x27, 0x3A): apply the previous
// stages first (recursively), then push the age attributes into the tech
// tree (0x5919A5 / 0x5918FC / 0x591A3D / 0x5904DD); always clears attr 99.
MATCH_FUNC(0x59FB00)
void TRIBE_Player::Age_59FB00(int a)
{
    switch (a) {
    case 0x3a:
        tech_102c->Research_5904DD((short)attrs[58]);
        break;
    case 0x19:
        tech_102c->M_5919A5((short)attrs[25]);
        tech_102c->Complete_5918FC((short)attrs[58]);
        tech_102c->M_591A3D((short)attrs[25]);
        tech_102c->Research_5904DD((short)attrs[25]);
        break;
    case 0x17:
        Age_59FB00(0x19);
        tech_102c->M_5919A5((short)attrs[23]);
        tech_102c->Complete_5918FC((short)attrs[25]);
        tech_102c->M_591A3D((short)attrs[23]);
        tech_102c->Research_5904DD((short)attrs[23]);
        break;
    case 0x18:
        Age_59FB00(0x17);
        tech_102c->M_5919A5((short)attrs[24]);
        tech_102c->Complete_5918FC((short)attrs[23]);
        tech_102c->M_591A3D((short)attrs[24]);
        tech_102c->Research_5904DD((short)attrs[24]);
        break;
    case 0x27:
        Age_59FB00(0x18);
        tech_102c->Complete_5918FC((short)attrs[24]);
        break;
    }
    attrs[99] = 0.0f;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x59FCF0)
// 0x59FCF0 — AI resource-site tracker feed: below threshold sends (0,0,0).
void TRIBE_Player::Res_59FCF0()
{
    float* attr = attrs;
    if (attr[0x2c / 4] < g_61c584)
        res_1674->Add_539720(0, 0, 0);
    else
        res_1674->Add_539720(0, (float)(short)attr[0x94 / 4], (float)(short)attr[0xa0 / 4]);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x59FD70)
void TRIBE_Player::Start_59FD70()
{
    if (list_78->count == 0) {
        int idx = 0x6d;
        if (!Get_48F970() && attrs[0x148 / 4] > 0.0f)
            idx = 0x1bc;
        T59FD70Master* m = (T59FD70Master*)((TB5Proto**)masters_74)[idx];
        float hx = (m->sx_34 - (short)m->sx_34 > 0.0f) ? 0.5f : 0.0f;
        float hy = (m->sy_38 - (short)m->sy_38 > 0.0f) ? 0.5f : 0.0f;
        float y = (float)(rand_5FCA45() * (world_8c->map_34->height - 30) / 32767 + 15) + hy;
        float x = (float)(rand_5FCA45() * (world_8c->map_34->width - 30) / 32767 + 15) + hx;
        int tries;
        for (tries = 1; tries < 5000; tries++) {
            if (!m->Blocked_24(this, x, y, 0, 0, 1, 1, 1, 1, 1, 0, 0))
                break;
            y = (float)(rand_5FCA45() * (world_8c->map_34->height - 30) / 32767 + 15) + hy;
            x = (float)(rand_5FCA45() * (world_8c->map_34->width - 30) / 32767 + 15) + hx;
        }
        if (tries < 5000) {
            TB5Obj* tc = m->Make_1C(this, x, y, 0);
            Set_4ACA10((int)x, (int)y);
            SetPos_4ACA30(x, y, 0);
            tc->M_52F5D0(10000.0f);
            int n = (int)attrs[0x150 / 4];
            for (int k = 0; k < n; k++) {
                short type = 0x53;
                if (rand_5FCA45() % 100 >= 50)
                    type = 0x125;
                float px, py;
                do {
                    int dy = rand_5FCA45() * 6 / 32767 - 3;
                    int dx = rand_5FCA45() * 6 / 32767 - 3;
                    py = rand_5FCA45() * 3.0518509e-05f + dy + y;
                    px = rand_5FCA45() * 3.0518509e-05f + dx + x;
                } while (py < 0.0f || world_8c->map_34->height <= py
                         || px < 0.0f || world_8c->map_34->width <= px
                         || ((T59FD70Master*)((TB5Proto**)masters_74)[type])->Blocked_24(this, px, py, 0, 0, 1, 1, 1, 1, 1, 0, 0));
                ((T59FD70Master*)((TB5Proto**)masters_74)[type])->Make_1C(this, px, py, 0);
            }
        }
    } else {
        TB5Obj* o = ((TB5ObjList*)list_78)->Find_49A920(0x6d, 0, 0, 0, 0, 0);
        if (!o) {
            o = ((TB5ObjList*)list_78)->Find_49A920(0x1bc, 0, 0, 0, 0, 0);
            if (!o)
                o = ((TB5ObjList*)list_78)->items_04[0];
        }
        Set_4ACA10((int)o->x_38, (int)o->y_3c);
        SetPos_4ACA30(o->x_38, o->y_3c, 0);
    }
    if (player_id == 1 && g_game_6645c4->Get9A9_4217B0()
        && (g_game_6645c4->Get928_421760() || g_game_6645c4->Get9D4_421780())) {
        TB5Scen* sc = ((TB5Scen*)world_8c->obj_6c);
        if (sc) {
            int sx = sc->x_61f0;
            if (sx != -1)
                SetPos_4ACA30((float)sx, (float)sc->y_61f4, 0);
        }
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A01F0)
void TRIBE_Player::AddCost_5A01F0(short id, int a2, T5A01F0Out* out, int a4)
{
    short k0, a0, k1, a1, k2, a2_;
    GetCost_59E300(id, 0, &k0, &a0, &k1, &a1, &k2, &a2_, 1.0f);
    out->Add_4118E0(k0, a0);
    out->Add_4118E0(k1, a1);
    out->Add_4118E0(k2, a2_);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A0270 — total cost (sum of the three amounts) of master object id.
MATCH_FUNC(0x5A0270)
int TRIBE_Player::TotalCost_5A0270(short id)
{
    short k0, a0, k1, a1, k2, a2;
    GetCost_59E300(id, 0, &k0, &a0, &k1, &a1, &k2, &a2, 1.0f);
    return a0 + a1 + a2;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A02C0)
int TRIBE_Player::Check_5A02C0(int index)
{
    S5A02C0Row* row = (*(S5A02C0Row ***)&masters_74)[index];
    if ((row != 0 && row->field_5a != 0) || index == 0x6d)
        return 1;
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A02F0)
void Cv_5A02F0::MakeAi_5A02F0()
{
    char buf[256];
    if (ai_1068)
        return;
    b_a0 = 3;
    f_04 = 1;
    ai_1068 = new T5A02F0Ai(0, id_9c, name_98, this, g_662be0, g_662be0, g_662be0);
    g_game_6645c4->GetString_41C920(0x277b, buf, 0x100);
    Name_2C(buf, buf, buf, 0, g_game_6645c4->Get_5BAEA0());
    int x = -1;
    int y = -1;
    if (list_78) {
        T5A02F0Obj* tc = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
        if (tc) {
            x = (int)tc->x_38;
            y = (int)tc->y_3c;
        }
    }
    for (int row = 0; row < world_8c->map_34->height; row++) {
        for (int col = 0; col < world_8c->map_34->width; col++) {
            char vis = vis_88->Get_5DDB50(col, row);
            if (vis) {
                ai_1068->know_1658.Clear_55EB20(col, row);
                T5A02F0Tile* tile = &((T5A02F0Tile**)world_8c->map_34->rows)[row][col];
                if (tile && tile->count_0d > 0) {
                    for (int k = 0; k < tile->count_0d; k++) {
                        T5A02F0Obj* o = tile->objs_14[k];
                        if (o->id_04 > 0) {
                            RGE_Master_Static_Object* pr = o->proto_08;
                            if (pr->type_04 != 0x19) {
                                if (vis != 0xf && (vis != (char)0x80 || !pr->fog_visibility_6d))
                                    continue;
                                int cls = pr->cls_16;
                                if (cls == 0xf) {
                                    if (x != -1) {
                                        if (abs(x - (int)o->x_38) > 30)
                                            continue;
                                        if (abs(y - (int)o->y_3c) > 30)
                                            continue;
                                    }
                                } else if (cls == 5) {
                                    if (x != -1) {
                                        if (abs(x - (int)o->x_38) > 100)
                                            continue;
                                        if (abs(y - (int)o->y_3c) > 100)
                                            continue;
                                    }
                                }
                            } else {
                                if (vis != (char)0x80 || o->owner_0c != this || !o->f_a8)
                                    continue;
                            }
                            ai_1068->know_1658.NoteObject_55FF90(o, 0);
                        }
                    }
                }
            }
        }
    }
    if (list_78) {
        for (int i = 0; i < list_78->count_08; i++) {
            T5A02F0Obj* o = list_78->items_04[i];
            if (o && o->id_04 > 0)
                ai_1068->Add_40(o);
        }
    }
    ai_1068->plan_3818.Start_30(0);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// WIP 2026-12-17 (Scripts/guided_search.py) blk 43 -> 15: the AI-status sprintf jumps to the shared `return lines_106c[0]` (done:), `task` read before units/type.
// MATCH 2026-12-21 (wave 4): the volatile NthUnit read replaced by a slot pointer `TacticalAIGroup** pg =
// &..group_f0; (*pg)->NthUnit_570AA0(0)` (15 -> 11), then the four group reads in the binary's load order
// task, units, type, id (24 orders, only this one matches).
MATCH_FUNC(0x5A0640)
char* TRIBE_Player::Status_5A0640(int line)
{
    if (view_1068 == 0) {
        if (world_8c->player_index_11c != -1 && world_8c->players_4c[world_8c->player_index_11c] != 0) {
            TB5View* ai = ((TRIBE_Player*)world_8c->players_4c[world_8c->player_index_11c])->view_1068;
            if (ai != 0) {
                int last = ai->lastMs_5004;
                int ave = ai->aveMs_5008;
                sprintf_5FCE14(lines_106c[0], "ConCP=%d, CurCP=%d, AveUAms=%3d, LastUAms=%3d, UA=%s.",
                               ((TRIBE_World*)world_8c)->field_216, world_8c->player_index_11c, ave, last,
                               ai->tact_40e4.StepName_573680());
                return lines_106c[0];
            }
            sprintf_5FCE14(lines_106c[0], "ConCP=%d, CurCP=%d.", ((TRIBE_World*)world_8c)->field_216, world_8c->player_index_11c);
            return lines_106c[0];
        }
        return "Invalid currentUpdateComputerPlayer...";
    }
    if (line == 1) {
        if (view_1068->tact_40e4.group_f0 == 0 && world_8c->player_index_11c != -1) {
            TB5View* ai = ((TRIBE_Player*)world_8c->players_4c[world_8c->player_index_11c])->view_1068;
            int last = ai->lastMs_5004;
            int ave = ai->aveMs_5008;
            sprintf_5FCE14(lines_106c[0], "No selected AI group:  CurCP=%d, AveUAms=%3d, LastUAms=%3d, UA=%s.",
                           world_8c->player_index_11c, ave, last,
                           ai->tact_40e4.StepName_573680());
            goto done;
        }
        if (view_1068->tact_40e4.group_f0 == 0) {
            strcpy(lines_106c[0], "No selected AI group, curCP=-1.");
        done:
            return lines_106c[0];
        }
        char buf[0x100];
        TacticalAIGroup** pg = &view_1068->tact_40e4.group_f0;
        TB5FormGroup* fg = 0;
        TB5Obj* u = ((TB5Obj*)world_8c->GetObject_5EA420((*pg)->NthUnit_570AA0(0)));
        if (u != 0 && u->group_78 != -1)
            fg = ((TB5FormGroup*)world_8c->FindEffect_5EB0F0(u->group_78));
        TB5Obj* t = 0;
        if (view_1068->tact_40e4.group_f0->f_fc != -1)
            t = ((TB5Obj*)world_8c->GetObject_5EA420(view_1068->tact_40e4.group_f0->f_fc));
        int task = view_1068->tact_40e4.group_f0->sub_f8;
        int units = view_1068->tact_40e4.group_f0->count_f0;
        int type = view_1068->tact_40e4.group_f0->type_48;
        int id = view_1068->tact_40e4.group_f0->id_40;
        sprintf_5FCE14(lines_106c[0], "AIGroup ID=%d: Type=%d (%s), %d Units, Action=%d (%s), ",
                       id, type, view_1068->tact_40e4.group_f0->TypeName_570710(), units, task,
                       view_1068->tact_40e4.group_f0->TaskName_570AF0());
        if (t != 0)
            sprintf_5FCE14(buf, "Target=%d (%s, (%6.2f, %6.2f)), ", t->id_04,
                           (char*)t->proto_08->name_08, t->x_38, t->y_3c);
        else
            sprintf_5FCE14(buf, "No Target, ");
        strcat(lines_106c[0], buf);
        if (fg == 0)
            sprintf_5FCE14(buf, "No FormGroup.");
        else {
            int fid = fg->id_c4;
            sprintf_5FCE14(buf, "FormGroupID=%d (%6.2f, %6.2f).", fid, fg->Pos_04()[0],
                           fg->Pos_04()[2]);
        }
        strcat(lines_106c[0], buf);
        return lines_106c[0];
    }
    if (line == 2) {
        sprintf_5FCE14(lines_106c[1], "Gatherer percentage: Food %d%%, Wood %d%%, Gold %d%%, Stone %d%%",
                       view_1068->tact_40e4.Get_579640(0x75),
                       view_1068->tact_40e4.Get_579640(0x78),
                       view_1068->tact_40e4.Get_579640(0x76),
                       view_1068->tact_40e4.Get_579640(0x77));
        return lines_106c[1];
    }
    if (line == 3) {
#define SN() (&view_1068->tact_40e4)
#define RES() ((TribeResourceAIModule*)((char*)view_1068 + 0x3720))
        sprintf_5FCE14(lines_106c[2], "Gatherer count: %s %d, %s %d, %s %d, %s %d.  Total civilians %d",
                       RES()->Name_56C5F0(0), SN()->Get_580E50(0), RES()->Name_56C5F0(1),
                       SN()->Get_580E50(1), RES()->Name_56C5F0(2), SN()->Get_580E50(2),
                       RES()->Name_56C5F0(3), SN()->Get_580E50(3), SN()->Get_579580());
        return lines_106c[2];
    }
    if (line == 4) {
#define G(i) view_1068->obj_1658.Get_562EE0(i)
        sprintf_5FCE14(lines_106c[3], "Goals: %4d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d",
                       G(0), G(1), G(2), G(3), G(4), G(5), G(6), G(7), G(8), G(9),
                       G(10), G(11), G(12), G(13), G(14), G(15), G(16), G(17), G(18), G(19));
        return lines_106c[3];
    }
    if (line == 5) {
        sprintf_5FCE14(lines_106c[4], "            %4d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d",
                       G(20), G(21), G(22), G(23), G(24), G(25), G(26), G(27), G(28), G(29),
                       G(30), G(31), G(32), G(33), G(34), G(35), G(36), G(37), G(38), G(39));
        return lines_106c[4];
    }
#undef G
#undef SN
#undef RES
    if (line == 6) {
        sprintf_5FCE14(lines_106c[5], "Doctrine: %4d;     Timing per loop: %dms with %d rules evaluated, and %d rules fired",
                       view_1068->obj_1658.doctrine_104, view_1068->loopMs_3f50,
                       view_1068->rulesEval_3f4c, view_1068->rulesFired_3f4e);
        return lines_106c[5];
    }
    return "Invalid status line number.";
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A0EB0 — read strategic number a from the +0x40E4 stat holder; -1 when
// there is no view.
MATCH_FUNC(0x5A0EB0)
int TRIBE_Player::GetSN_5A0EB0(int a)
{
    if (view_1068)
        return view_1068->tact_40e4.Get_579640(a);
    return -1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A0EE0)
void __cdecl Log_5A0EE0(TRIBE_Player* p, const char* fmt, ...)
{
#ifndef MATCHED_NATIVE
    char buf[1024];
    if (p->view_1068) {
        vsprintf_5FD11E(buf, fmt, (char*)(&fmt + 1));
        ((FnLog5A0EE0)log_411630)(p->view_1068, buf);
    }
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A0F30 — forward five command args to the +0x1068 view entry 0x56BE30;
// returns 0 when there is no view.
MATCH_FUNC(0x5A0F30)
int TRIBE_Player::M_5A0F30(int a1, int a2, int a3, int a4, int a5)
{
    if (!view_1068)
        return 0;
    return view_1068->Notify_56BE30(a1, a2, a3, a4, a5);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A0F60 — vtable +0x110: base add (0x4AE810), then (unless proto id 11)
// register the object with the +0x1068 view and its +0x104 list (flag 0 in
// game modes 2/3), and with the +0x1BD8 / +0x1C00 sets by proto id/kind.
MATCH_FUNC(0x5A0F60)
int TRIBE_Player::AddObject_5A0F60(void* obj, int a2, int a3)
{
    T5A0F60Obj* o = (T5A0F60Obj*)obj;
    TRIBE_Player* self = this;
    int r = RGE_Player::Added_4AE810(o, a2, a3);
    if (o->proto_08->id_16 == 11)
        return r;
    if (self->view_1068 && o->id_04 >= 0)
    {
        ((T5A0F60View*)self->view_1068)->Add_40(o);
        int flag = 1;
        if (((T5A0F60Game*)self->world_8c)->mode_29 == 2 || ((T5A0F60Game*)self->world_8c)->mode_29 == 3)
            flag = 0;
        ((T5A0F60View*)self->view_1068)->list_104.UnitCreated_5502B0(o, flag);
    }
    if (o->proto_08->id_16 == 0x2a || o->proto_08->id_16 == 0x2b)
        ((T5A0F60Set*)self->set_1bd8)->Add_499D90(o);
    if (o->proto_08->kind_04 == 0x50 && o->proto_08->field_1fa >= 0)
        ((T5A0F60Set*)self->set_1c00)->Add_499D90(o);
    return r;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A1020 — counterpart of 0x5A0F60: unregister from the view, base remove
// (0x4AE880), then drop from the +0x1BD8 / +0x1C00 sets.
MATCH_FUNC(0x5A1020)
void TRIBE_Player::Remove_5A1020(TB5Obj* o, int a2, int a3, int a4)
{
    if (view_1068 && o->proto_08->class_16 != 11 && o->id_04 >= 0)
        view_1068->Remove_44(o->id_04);
    RGE_Player::Removed_4AE880(o, a2, a3, a4);
    if (o->proto_08->class_16 == 0x2a || o->proto_08->class_16 == 0x2b)
        set_1bd8->Remove_499DD0(o, 0);
    if (o->proto_08->type_04 == 0x50 && o->proto_08->field_1fa >= 0)
        set_1c00->Remove_499DD0(o, 0);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A10B0 — apply float change a2 to player command a1 on the world +0x68
// manager entry (0x43D9A0).
MATCH_FUNC(0x5A10B0)
void TRIBE_Player::M_5A10B0(int a1, int a2)
{
    ((TB5World68*)world_8c->sim_68)->SendAddAttribute_43D9A0(player_id, a1, (float)a2);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A10E0)
void TRIBE_Player::M_5A10E0(int a1)
{
    sub_55A0D0(a1);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A10F0)
void TRIBE_Player::M_5A10F0(int a1, int a2, int a3, int a4, int a5)
{
    int* p = (int*)calloc_5F8FF0(1, 4);
    *p = a1;
    ((TB5World68*)world_8c->sim_68)->Send102_58DB40(player_id, p, 1, a2, a3, a4, a5);
    free_5F90B0(p);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A1150)
void TRIBE_Player::M_5A1150(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int* p = (int*)calloc_5F8FF0(1, 4);
    *p = a1;
    ((TB5World68*)world_8c->sim_68)->Send105_58DD40(player_id, p, 1, a2, a3, a4, a5, a6, a7);
    free_5F90B0(p);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A11B0)
void TRIBE_Player::M_5A11B0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    if (view_1068) {
        view_1068->list_104.M_550600(a1, a2, a3, a4, a5, a6, a7);
        if (a6 > 0x2710)
            view_1068->obj_1658.M_408650(a6);
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A1210)
void TRIBE_Player::M_5A1210(int a1, int a2)
{
    if (view_1068)
        view_1068->list_104.BindUnit_550380(a1, a2);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A1240)
void TRIBE_Player::M_5A1240(int a1, int a2, int a3)
{
    ((TB5World68*)world_8c->sim_68)->Send100_58D8D0(player_id, a2, a1, a3);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A1270 / 0x5A12D0 — when the +0x1068 view exists, forward a2 to its
// +0x40E4 sub-object entry (0x56BC40). The unused args keep the original
// 0x10 / 0xc stack pops.
MATCH_FUNC(0x5A1270)
void TRIBE_Player::M_5A1270(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a3; (void)a4;
    if (view_1068)
        view_1068->M_56BC40(a2);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A1290)
void TRIBE_Player::M_5A1290(int a1, int a2, int a3)
{
    ((TB5World68*)world_8c->sim_68)->Send101_58D9D0(player_id, a2, a1, a3);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A12C0)
void TRIBE_Player::M_5A12C0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A12D0)
void TRIBE_Player::M_5A12D0(int a1, int a2, int a3)
{
    (void)a1; (void)a3;
    if (view_1068)
        view_1068->M_56BC40(a2);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A12F0 — forward the object's short id to the +0x68 world manager entry
// (0x58DFD0).
MATCH_FUNC(0x5A12F0)
void TRIBE_Player::M_5A12F0()
{
    ((TB5World68*)world_8c->sim_68)->Send103Sub10_58DFD0((short)player_id);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A1310)
void TRIBE_Player::M_5A1310(int a1, int a2, int a3, int a4, int a5)
{
    int* p = (int*)calloc_5F8FF0(1, 4);
    *p = a1;
    ((TB5World68*)world_8c->sim_68)->Cmd02_43D7B0(player_id, p, 1, a2, a3, a4, a5);
    free_5F90B0(p);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A1370 — short-id variant of the same world +0x68 command entry (0x58DE90).
MATCH_FUNC(0x5A1370)
void TRIBE_Player::M_5A1370(int a1, int a2)
{
    ((TB5World68*)world_8c->sim_68)->SendStance_58DE90((short)player_id, (short)a1, (short)a2);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A13A0)
void TRIBE_Player::InitAI_5A13A0(int a1, char* plan, char* rules, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    char path[224];
    char rname[224];
    char sel[256];
    char none[256];
    char noplan[256];
    char tmp[256];
    int seed = rand_5FCA45();
    if (view_1068) {
        g_game_6645c4->GetString_41C920(0x2775, noplan, 256);
        g_game_6645c4->GetString_41C920(0x277b, none, 256);
        strcpy(tmp, g_662be0);
        strcpy(sel, g_662be0);
        if (plan) {
            if (strcmp(plan, none) == 0) {
                ((FnLog5A13A0_2)log_411630)(view_1068, "Loading no city plan (influence placement will be used).");
                view_1068->name_1030.Load_40("NONE", world_8c->map_34->width, world_8c->map_34->height, 0, 0, 0);
            } else {
                ((FnLog5A13A0_3)log_411630)(view_1068, "Loading city plan=%s.", plan);
                view_1068->name_1030.Load_40(plan, world_8c->map_34->width, world_8c->map_34->height, 0, 0, 0);
            }
        } else {
            ((FnLog5A13A0_2)log_411630)(view_1068, "Loading no city plan (influence placement will be used).");
            view_1068->name_1030.Load_40("NONE", world_8c->map_34->width, world_8c->map_34->height, 0, 0, 0);
        }
        view_1068->obj_1658.M_55F910();
        view_1068->obj_1658.M_55F940();
        strcpy(path, g_662be0);
        strcpy(rname, g_662be0);
        if (*g_game_6645c4->M_5BB060(player_id - 1)) {
            ((FnLog5A13A0_3)log_411630)(view_1068, "Loading rule set=%s.", g_game_6645c4->M_5BB060(player_id - 1));
            char* dir = g_game_6645c4->progInfo_24->dir_156c;
            ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", dir, g_game_6645c4->M_5BB060(player_id - 1));
            view_1068->plan_3818.SetNames_56F350(0, path, g_game_6645c4->M_5BB060(player_id - 1));
        } else if (rules && strcmp(rules, none) != 0) {
            ((FnLog5A13A0_3)log_411630)(view_1068, "Loading rule set=%s.", rules);
            TB5Scen* sc = ((TB5Scen*)g_game_6645c4->world_41C->obj_6c);
            if (sc) {
                ((FnSpr5A13A0_3)sprintf_5FCE14)(rname, "%s", sc->aiNames_1398[player_id]);
                ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c, rname);
            }
            if (strcmp(rname, g_662be0) != 0)
                view_1068->plan_3818.SetNames_56F350(rules, path, rname);
        } else if (strcmp(sel, "RandomGameSpecialized") != 0) {
            ((FnLog5A13A0_3)log_411630)(view_1068, "Loading random game selected rule set=%s.", sel);
            ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c, "RandomGame");
            view_1068->plan_3818.SetNames_56F350(sel, path, "RandomGame");
        } else {
            ((FnLog5A13A0_2)log_411630)(view_1068, "Rule set has been initialized with code-controlled options.");
            ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c, "RandomGame");
            view_1068->plan_3818.SetNames_56F350(0, path, "RandomGame");
        }
        ((FnLog5A13A0_3i)log_411630)(view_1068, "Setting difficulty level to %d.", g_game_6645c4->Get9BE_4219E0());
        ((TribeMainDecisionAIModule*)view_1068)->Refresh_56BCD0();
        int i;
        for (i = 1; i < world_8c->player_count_48; i++) {
            if (i == player_id) {
                view_1068->dipl_1348.M_40CE70(i, 0, 0);
                view_1068->dipl_1348.M_40CE70(i, 2, 0x64);
            } else if (this->IsEnemy_4AAEA0(i)) {
                view_1068->dipl_1348.M_40CE70(i, 0, 0x4a);
                view_1068->dipl_1348.M_40CE70(i, 2, 0x18);
            } else if (this->IsSelf_4AAEE0(i)) {
                view_1068->dipl_1348.M_40CE70(i, 0, 0x18);
                view_1068->dipl_1348.M_40CE70(i, 2, 0x4a);
            }
        }
        for (i = 1; i < world_8c->player_count_48; i++) {
            if (this->IsEnemy_4AAEA0(i) || this->IsSelf_4AAEE0(i))
                view_1068->dipl_1348.Set_40CFB0(i, 0);
            else
                view_1068->dipl_1348.Set_40CFB0(i, 1);
        }
        view_1068->diff_1498.SetPersonality_40D690(a4);
        char* file = ((TB5Scen*)world_8c->obj_6c)->aiFile_1050;
        if (file && strlen(file))
            view_1068->obj_1658.Learn_565670(file);
    }
    srand_5FCA3B(seed);
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A19A0 — when the +0x1068 view exists, tail-forward to the object embedded
// at view+0x3818 (0x56F3B0).
MATCH_FUNC(0x5A19A0)
int TRIBE_Player::M_5A19A0()
{
#ifndef MATCHED_NATIVE
    if (view_1068 == 0)
        return 0;
    return view_1068->plan_3818.Load_56F3B0();
#else
    return 0;
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A19C0)
void TRIBE_Player::Notify_5A19C0(int a1, int a2, int code, int a4, int a5, int a6)
{
    switch (code) {
    case 0x201:
    case 0x212:
        if (player_id == world_8c->curr_player_94 && !g_664544) {
            TB5Obj* target = ((TB5Obj*)world_8c->GetObject_5EA420(a1));
            TB5Obj* attacker = ((TB5Obj*)world_8c->GetObject_5EA420(a4));
            if (target && attacker && attacker->Act_52BDA0()
                && ((T5A19C0Act*)attacker->Act_52BDA0())->Target_412C00() == a1
                && attacker->proto_08->class_16 != 0x12 && attacker->proto_08->id_10 != 0x30) {
                unsigned char kind;
                if (attacker->proto_08->class_16 != 0xa) {
                    switch (target->proto_08->class_16) {
                    case 3: case 4: case 21: case 27: case 52:
                        kind = 1;
                        break;
                    default:
                        kind = 2;
                        break;
                    }
                } else
                    kind = 8;
                float x = target->x_38;
                float y = target->y_3c;
                TB5Alert* n;
                for (n = alerts_105c; n; n = n->next_18) {
                    float dx = x - n->x_0c;
                    float dy = y - n->y_10;
                    if (dx < 0.0f)
                        dx = -dx;
                    if (dy < 0.0f)
                        dy = -dy;
                    if (dx < 10.0f && dy < 10.0f && n->player_08 == attacker->owner_0c->player_id) {
                        if ((kind & 1) && (n->flags_14 & 2)) {
                            n->flags_14 = 5;
                            n->count_04 = 0xf;
                            n->x_0c = x;
                            n->y_10 = y;
                            n->player_08 = attacker->owner_0c->player_id;
                            n->id_00 = target->id_04;
                        } else {
                            n->count_04 = 0xf;
                        }
                        break;
                    }
                }
                if (!n) {
                    TB5Alert* p = (TB5Alert*)new_5F8F60(0x1c);
                    p->flags_14 = kind + 4;
                    p->count_04 = 0xf;
                    p->x_0c = x;
                    p->y_10 = y;
                    p->player_08 = attacker->owner_0c->player_id;
                    p->id_00 = target->id_04;
                    p->next_18 = alerts_105c;
                    alerts_105c = p;
                }
            }
        }
        break;
    case 0x20c:
        if (a4 == 0x267)
            g_game_6645c4->Notify_40(3, player_id, 0, 0, 0);
        break;
    case 0x207:
        g_game_6645c4->Notify_40(1, player_id, 0, 0, 0);
        break;
    case 0x206:
        g_game_6645c4->Notify_40(2, player_id, 0, 0, 0);
        break;
    }
    int seed = rand_5FCA45();
    if (view_1068)
        this->M_5A1D30(a1, a2, code, a4, a5, a6);
    srand_5FCA3B(seed);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A1CD0 — nonzero test on the +0x40E4 stat holder entry (0x580180); 0 when
// there is no view.
MATCH_FUNC(0x5A1CD0)
int TRIBE_Player::M_5A1CD0(int a)
{
    if (!view_1068)
        return 0;
    return view_1068->tact_40e4.M_580180(a);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A1CF0 — when the +0x1068 view exists, call the embedded +0x1658 object's
// setup with a2 and then its two-argument update with (a1, a2).
MATCH_FUNC(0x5A1CF0)
void TRIBE_Player::M_5A1CF0(int a1, int a2)
{
    if (view_1068) {
        view_1068->obj_1658.M_5603C0(a2);
        view_1068->obj_1658.Track_569DD0(a1, a2);
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A1D30 — AI notification a3 about object a1: unless a3 is one of the
// always-forwarded codes, the object must exist and be active. Then one switch
// (VC6 lowers it to the original's compare tree + 0x202..0x20D table): shared
// V_40 forward, 0x1F9 disband, 0x202 spot/detask (inner switch on a4), 0x207
// scatter, 0x209/0x20A adds, 0x20D the +0x1658 setup. Cases in body order.
MATCH_FUNC(0x5A1D30)
void TRIBE_Player::M_5A1D30(int a1, int a2, int a3, int a4, int a5, int a6)
{
    TB5Obj* o = ((TB5Obj*)world_8c->GetObject_5EA420(a1));
    if (!(a3 == 0x20a || a3 == 0x72 || a3 == 0x73 || a3 == 0x74 || a3 == 0x75 ||
          a3 == 0x6d || a3 == 0x6e || a3 == 0x6c || a3 == 0x88 || a3 == 0x68 ||
          a3 == 0x20d)) {
        if (!o || !o->Act_52BDA0())
            return;
    }
    switch (a3) {
    case 0x1f9: {
        if (a4 != 0x25d)
            return;
        S5A1D30Res* r = (S5A1D30Res*)view_1068->tact_40e4.FindGroup_5800B0(a1);
        if (!r || r->f48 != 0x69)
            return;
        view_1068->tact_40e4.Disband_57FCD0(r->f40);
        return;
    }
    case 0x68:
    case 0x6c:
    case 0x6d:
    case 0x6e:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x88:
    case 0x201:
        view_1068->tact_40e4.V_40(a1, a2, a3, a4, a5, a6);
        return;
    case 0x202:
        switch (a4) {
        case 0x25d:
        case 0x26f:
            if (view_1068->obj_1658.Spot_55E710(a1, o->x_38, o->y_3c, &a5, &a4) == 1)
                view_1068->tact_40e4.Mark_57D3D0(a1, a5, a4);
            else
                view_1068->tact_40e4.Detask_579600(a1);
        }
        return;
    case 0x209: {
        TB5Obj* r = ((TB5Obj*)world_8c->GetObject_5EA420(a4));
        if (!r)
            return;
        int id = r->owner_0c->player_id;
        view_1068->dipl_1348.Add_40CD50(id, 0, 0xa);
        return;
    }
    case 0x20a:
        view_1068->Add_56BDF0(a1, a4, a5);
        return;
    case 0x20d:
        view_1068->obj_1658.M_5603C0(a4);
        return;
    case 0x207:
        view_1068->tact_40e4.ScatterFrom_583E60(a1);
        return;
    default:
        return;
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A1FC0)
void TRIBE_Player::Dump_5A1FC0(void* f, int detail)
{
    char buf[256];
    if (!f)
        return;
    ((Fn5A1FC0P3)sub_5FD58E)(f, "Player %d:\n", player_id);
    if (detail == 1) {
        g_game_6645c4->GetString_41C920(b155 + 0x27f6, buf, 0x100);
        if (!view_1068) {
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  Human Player, %s.\n", buf);
        } else {
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  Computer Player, %s.\n", buf);
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  City Plan:       %s.\n", view_1068->name_1030.Get_40C520());
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  VC File:         %s.\n", view_1068->plan_3818.Get_56F2D0());
        }
    }
    ((Fn5A1FC0P2)sub_5FD58E)(f, "  Points:\n");
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Combat         %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(0));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Economy        %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(1));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Religion       %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(2));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Science        %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(3));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Survival       %d.\n", ((TB5Obj84*)score_84)->Last_5D1F00(0x16));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Wonder         %d.\n", ((TB5Obj84*)score_84)->Last_5D1F00(0x17));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "      Total:       %d.\n", ((TB5Obj84*)score_84)->M_4A2060());
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Population:      %d.\n", (int)attrs[0xb]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Kills:           %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(0));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Kill Ratio:      %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(2));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Razings:         %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(1));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Food:            %d.\n", (int)attrs[0]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Gold:            %d.\n", (int)attrs[3]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Stone:           %d.\n", (int)attrs[2]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Wood:            %d.\n", (int)attrs[1]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Technology:      %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(0x11));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Exploration:     %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(7));
    if (view_1068) {
        ((Fn5A1FC0P7)sub_5FD58E)(f, "Civilians: Total=%d, Exp(%d/%d), Gat(%d/%d).\n",
            view_1068->tact_40e4.Get_579580(), view_1068->tact_40e4.Get_579590(), view_1068->tact_40e4.Get_5795B0(),
            view_1068->tact_40e4.Get_5795A0(), view_1068->tact_40e4.Get_5795C0());
        ((Fn5A1FC0P3)sub_5FD58E)(f, "Number Soldiers=%d.\n", view_1068->tact_40e4.Get_5795D0());
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A2310 — forward the three command args to the +0x40E4 stat holder entry
// (0x580B30) when the view exists.
MATCH_FUNC(0x5A2310)
void TRIBE_Player::AddSN_5A2310(int a1, int a2, int a3)
{
    if (view_1068)
        view_1068->tact_40e4.AddSN_580B30(a1, a2, a3);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A2340 — replace the +0x84 object (0x5C3090 ctor).
MATCH_FUNC(0x5A2340)
void TRIBE_Player::New84_5A2340(int a1, int a2, int a3)
{
    score_84 = (new TB5Obj84(this, a1, a2, a3));
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A23B0)
void TRIBE_Player::New84_5A23B0()
{
    score_84 = (new TB5Obj84(this));
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A2410 — set attribute (base 0x4AC250); attr 0x32 / 0xB7 refresh the world.
MATCH_FUNC(0x5A2410)
void TRIBE_Player::SetAttr_5A2410(short attr, float v)
{
    if (attr == 0x32) {
        ally_all_150 = 1;
        world_8c->UpdateAllies_5EA9D0();
    }
    RGE_Player::SetAttr_4AC250(attr, v);
    if (attr == 0xb7) {
        world_8c->UpdateAllies_5EA9D0();
        g_game_6645c4->Notify_40(0x8b, player_id, 0, 0, 0);
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A2480 — add to an attribute (base 0x4AC310) with the side effects of
// food/wood/stone/gold (running totals 0xA6..0xA9); notify 0x80 when a
// resource crosses zero.
MATCH_FUNC(0x5A2480)
void TRIBE_Player::AddAttr_5A2480(short attr, float v, char flag)
{
    if (attr == 3) {
        if (flag)
            attrs[0x31] += v;
        if (flag == 1)
            RGE_Player::AddAttr_4AC310(0xa9, v, 1);
    } else if (attr == 0) {
        if (flag == 1)
            RGE_Player::AddAttr_4AC310(0xa6, v, 1);
    } else if (attr == 1) {
        if (flag == 1)
            RGE_Player::AddAttr_4AC310(0xa7, v, 1);
    } else if (attr == 2) {
        if (flag == 1)
            RGE_Player::AddAttr_4AC310(0xa8, v, 1);
    } else if (attr == 0x32) {
        ally_all_150 = 1;
        world_8c->UpdateAllies_5EA9D0();
    } else if (attr == 0xb7) {
        world_8c->UpdateAllies_5EA9D0();
        g_game_6645c4->Notify_40(0x8b, player_id, 0, 0, 0);
    }
    float old = attrs[attr];
    RGE_Player::AddAttr_4AC310(attr, v, flag);
    if (attr == 1 || attr == 0 || attr == 2 || attr == 0x38) {
        if ((old >= g_61d990 && attrs[attr] < g_61d990) || (old < g_61d990 && attrs[attr] >= g_61d990))
            g_game_6645c4->Notify_40(0x80, attr, 0, 0, 0);
    } else if (attr == 3) {
        g_game_6645c4->Notify_40(0x80, 3, 0, 0, 0);
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A2640)
void TRIBE_Player::Flags_5A2640()
{
    g_75FC54 = 0;
    field_248 = 0;
    if (sel_count_24c == 0)
        return;
    int n = 0;
    for (int i = 0; i < 40; i++) {
        if (n >= sel_count_24c)
            return;
        if (sel_list_1a8[i]) {
            if (((TB5Obj*)ADDR(sel_list_1a8[i]))->owner_0c->player_id == player_id) {
                int cls = ((TB5Obj*)ADDR(sel_list_1a8[i]))->proto_08->class_16;
                if (cls >= 0 && cls < g_65ca20) {
                    if (cls == 0x12) {
                        field_248 |= 0x116;
                        g_75FC54++;
                        g_75FC50 = ((TB5Obj*)ADDR(sel_list_1a8[i]))->id_04;
                        if (((TB5Obj*)ADDR(sel_list_1a8[i]))->f44 >= g_61d990)
                            field_248 |= 0x80;
                    } else {
                        field_248 |= g_65c930[cls];
                        if (cls == 4) {
                            if (((TB5Obj*)ADDR(sel_list_1a8[i]))->f44 > g_61c584) {
                                switch (((TB5Obj*)ADDR(sel_list_1a8[i]))->civ_4c) {
                                case 2: case 3:
                                    field_248 |= 0x2000;
                                    break;
                                case 1:
                                    field_248 |= 0x1000;
                                    break;
                                case 0: case 15: case 16: case 17:
                                    field_248 |= 0x800;
                                    break;
                                }
                            }
                        } else if (((TB5Obj*)ADDR(sel_list_1a8[i]))->proto_08->id_10 == 0xd) {
                            if (((TB5Obj*)ADDR(sel_list_1a8[i]))->f44 > g_61c584)
                                field_248 |= 0x4000;
                        } else if (cls == 0x2b) {
                            field_248 |= 0x8000;
                        }
                    }
                }
                int id = ((TB5Obj*)ADDR(sel_list_1a8[i]))->proto_08->id_10;
                if (id == 0x4f || id == 0xea || id == 0xeb || id == 0xec)
                    field_248 |= 1;
            }
            n++;
        }
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// Hover help for the object under the cursor: writes cursor id / help string id.
// Catalog size 703 is wrong: the body runs to 0x5A3308 (+ jump tables); the
// catalog "start" 0x5A2ABF is a chunk of this function. size_overrides.json
// now says 2824, so the whole body is compared (ours is 3056 bytes, about 230 too long).
// WIP: control flow and layout match; remaining diffs are register/slot choice
// (owner gets edi instead of a stack slot, this/base slots 0x14/0x18 swapped),
// case 0's shared "*help=h; *cursor=3" tail is not cross-jumped, and the
// class-0x14 hp check threads one jump further than the original.
// WIP: 106 instructions differ (was 166; permute: swapped independent field assignments, pre/post ++i, inlined c/fl reads, comm swaps bit &, if->ternary civ, swapped cursor/help stores, paren remove pass cond; cleaned tmp1, ternary parens, blank lines). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/1 = codegen: +0x7090609 is our switch table data disassembled past the body end
// WIP: 104 instructions differ (was 106; permute: moved owner=obj->owner_B4 after cls/id assignments kept for gain; restored neutral paren around flags & 0x100). Left: register/scheduling differences.
// 2026-12-17 big-WIP wave: 104 -> 85 (the count is mostly our jump table
// disassembled past the end; one real diff left). The 0xC7 civ branch is two
// full arms `{ *cursor = 3; *help = base + K; }`: VC6 head-merges their common
// first instructions (base load, cursor store) above the branch like the
// original; case 5 stores cursor before help. Left: the loop back edge reloads
// cls (ebp) before this (edi), the original this first; `this` macro instead of
// the self local and three loop-tail spellings: no change.
// blk-near 2026-12-17: 18 tries, best blk 2 (baseline), no drop; guided_search no improvement.
// Left: loop back edge reloads cls (ebp) before this (edi); orig this first. Tried loop tail/condition forms,
// for/while/do/goto, declaration/assignment order, self alias; only swaps touching loop header/assignments worsened (4-402).
// W13: move self decl after mode/base, swap loop-local arr/cnt decls, guided baseline --force all blk 2; drop.
WIP_FUNC(0x5A2800)
int TRIBE_Player::GetHelp_5A2800(int a1, int a2, int a3, int a4, int a5, int* cursor, int* help)
{
#ifndef MATCHED_NATIVE
    T5A2800Self* self = (T5A2800Self*)this;
    int mode = g_app5A2800_6645C4->mode_1DC;
    int base = 0;
    if (g_app5A2800_6645C4->opts_24->w_8E0 != 1)
        base = 200;

    switch (mode) {
    case 105:
        *cursor = 15;
        *help = base + 0xE83;
        return 1;
    case 111:
        *cursor = 18;
        *help = base + 0xE88;
        return 1;
    case 136:
        *cursor = 10;
        *help = base + 0xE85;
        return 1;
    case 107:
        *cursor = 9;
        *help = base + 0xE86;
        return 1;
    case 106:
        *cursor = 11;
        *help = base + 0xE87;
        return 1;
    case 109:
        *cursor = 18;
        *help = base + 0xE89;
        return 1;
    case 113:
        *cursor = 14;
        *help = 0;
        return 1;
    case 100:
        *cursor = 8;
        *help = 0;
        return 1;
    case 7:
    case 104:
        *cursor = 7;
        *help = 0;
        return 1;
    default:
        break;
    }

    *cursor = 0;
    *help = 0;
    if (a1 == 0)
        return 0;
    T5A2800Obj* obj = ((T5A2800Obj*)self->world_8C->GetObject_5EA420(a2));
    *cursor = 0;
    *help = 0;
    if (obj == 0)
        return 0;
    if (obj->master_08->type_04 == 0x50 && obj->inner_1C4 != 0)
        obj = obj->inner_1C4;

    int owner;
    int cls;
    int id;
    int maxHp;
    float amount;
    unsigned char civ;
    unsigned char extra;
    if (obj->kind_4E == 0x19) {
        T5A2800Attr* at = obj->attr_A8;
        if (at == 0)
            return 0;
        RGE_Master_Static_Object* m = obj->master_B0;
        if (m == 0)
            return 0;
        cls = m->cls_16;
        id = m->id_10;
        owner = obj->owner_B4;
        maxHp = m->hit_points_2a;
        civ = at->b_48;
        extra = m->garrison_capacity_30;
        amount = at->amount_30;
    } else {
        RGE_Master_Static_Object* m = obj->master_08;
        owner = obj->player_0C->id_9C;
        maxHp = m->hit_points_2a;
        cls = m->cls_16;
        id = m->id_10;
        civ = obj->b_48;
        extra = m->garrison_capacity_30;
        amount = obj->amount_30;
    }
    if (owner < 0 || owner >= self->world_8C->player_count_48)
        return 0;
    self->Vac_AC();

    int useAlt;
    int bonus;
    int f;
    int kind;
    int str;
    for (;;) {
        if (id == 0x9E || id == 0xA3)
            bonus = 50;
        else
            bonus = 0;
        T5A2800Entry* arr;
        int cnt;
        if (self->alt_24C != 0 && self->flags_248 != 0) {
            useAlt = 1;
            arr = g_app5A2800_6645C4->alt_11C0;
            cnt = g_app5A2800_6645C4->altCount_11C4;
        } else {
            useAlt = 0;
            arr = g_app5A2800_6645C4->list_11C8;
            cnt = g_app5A2800_6645C4->listCount_11CC;
        }
        T5A2800Entry* e = 0;
        if (cls >= 0 && cls < cnt && arr[cls].id_00 == cls)
            e = &arr[cls];
        if (e == 0) {
            for (int i = 0; i < cnt; ++i) {
                if (arr[i].id_00 == cls) {
                    e = &arr[i];
                    break;
                }
            }
        }
        if (e == 0)
            return 0;

        switch (self->stance_D8[owner]) {
        case 0: kind = e->s0C; str = e->s10; break;
        case 1: kind = e->s04; str = e->s08; break;
        case 2: kind = e->s14; str = e->s18; break;
        case 3: kind = e->s1C; str = e->s20; break;
        case 4: kind = e->s24; str = e->s28; break;
        default: kind = -1; str = -1; break;
        }

        if (obj != 0) {
            int fl = self->flags_248;
            if (fl & 0x20) {
                RGE_Master_Static_Object* m = obj->master_08;
                if ((float)m->hit_points_2a > obj->amount_30) {
                    if (m->cls_16 == 2) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                    if (m->cls_16 == 0x14 && !(fl & 2)) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                    if (m->cls_16 == 0x15 || m->cls_16 == 0x16 || m->cls_16 == 0xD || m->cls_16 == 0x33 || 0x36 == m->cls_16 || m->cls_16 == 0x37) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                }
            }
        }
        if (kind == -1)
            return 0;

    again:
        switch (kind) {
        case 0:
            if (owner == self->player_9C) {
                int fl = self->flags_248;
                if (fl != 0) {
                    if (id == 0x165) {
                        if ((fl & 0x40) && (fl & 1)) {
                            *help = base + 0xE92;
                            *cursor = 3;
                            break;
                        }
                    } else if (id == 0x116) {
                        if ((fl & 0x40) && !(fl & 1)) {
                            *help = base + 0xE93;
                            *cursor = 3;
                            break;
                        }
                    }
                }
                if (id == 0x165) {
                    *help = 0xEF6;
                    *cursor = 0;
                } else if (id == 0x116) {
                    *help = 0xEF7;
                    *cursor = 0;
                } else {
                    *cursor = 0;
                    *help = str + bonus;
                    if (id == 0xC7)
                        *help = str + bonus + 1;
                }
            } else {
                *cursor = 0;
                *help = str + bonus;
            }
            break;
        case 1:
        case 8:
            if ((self->flags_248 & 1) && civ <= 2) {
                *cursor = 4;
                *help = str + bonus;
                break;
            }
            if (kind == 8) {
                bonus = 50;
                kind = 7;
                goto again;
            }
            break;
        case 2:
            if (self->flags_248 & 2) {
                *cursor = 16;
                *help = str + bonus;
            }
            break;
        case 3:
            if (self->flags_248 & 4) {
                *cursor = 5;
                *help = str + bonus;
            }
            break;
        case 4:
            if (self->flags_248 & 0x10) {
                if (g_75FC54 == 1 && a2 == g_75FC50)
                    break;
                int n = (int)amount;
                if (n > 0 && n < maxHp) {
                    *cursor = 5;
                    *help = str + bonus;
                }
            }
            break;
        case 5:
            if (0x20 & self->flags_248) {
                if (civ == 0)
                    bonus = 50;
                int n = (int)amount;
                if (n > 0 && n < maxHp) {
                    *cursor = 3;
                    *help = str + bonus;
                }
            }
            break;
        case 6:
        case 9:
            if (self->flags_248 & 0x40) {
                if (self->flags_248 & 1) {
                    if (id == 0x32) {
                        if (civ == 0) {
                            *cursor = 3;
                            *help = base + 0xEAB;
                            break;
                        }
                    } else if (id == 0xC7) {
                        break;
                    }
                    if (cls == 5 || cls == 0x1F)
                        break;
                    *cursor = 3;
                    *help = str + bonus;
                } else {
                    if (id == 0xC7) {
                        if (civ == 0) {
                            *cursor = 3;
                            *help = base + 0xE8C;
                        } else {
                            *cursor = 3;
                            *help = base + 0xE90;
                        }
                        break;
                    }
                    if (cls == 5 || cls == 0x1F || cls == 0x21) {
                        *cursor = 3;
                        *help = str + bonus;
                    }
                }
                break;
            }
            if (kind == 9) {
                bonus = 50;
                kind = 1;
                goto again;
            }
            break;
        case 7:
            if (self->flags_248 & 0x80) {
                if ((cls == 0x12 || cls == 0x2B) && self->res_A8->f_6C == 0.0f)
                    break;
                if (cls == 3) {
                    if (self->res_A8->f_70 == 0.0f)
                        break;
                    if (id == 0x6D || id == 0x114)
                        break;
                }
                *cursor = 5;
                *help = str + bonus;
            }
            break;
        case 10:
            if ((self->flags_248 & 0x100) && civ == 2) {
                *cursor = 14;
                *help = str + bonus;
            }
            break;
        case 11: {
            f = g_app5A2800_6645C4->f_1C90;
            for (int pass = 1; pass < 3; pass++) {
                if (pass == 1 && f == 0 || (pass == 2 && f != 0)) {
                    if (civ == 2) {
                        if (((self->flags_248 & 0x800) && (id == 0x6D || id == 0x44)) ||
                            ((self->flags_248 & 0x1000) && (id == 0x6D || id == 0x232)) ||
                            ((self->flags_248 & 0x2000) && (id == 0x6D || id == 0x248)) ||
                            ((self->flags_248 & 0x4000) && id == 0x2D)) {
                            *cursor = 3;
                            *help = base + 0xE8B;
                            return 1;
                        }
                        if ((0x8000 & self->flags_248) && id == 0x68) {
                            *cursor = 3;
                            *help = base + 0xE94;
                            return 1;
                        }
                    }
                    if (self->flags_248 & 0x20) {
                        if (civ == 0 && id != 0xC7) {
                            *cursor = 3;
                            *help = base + 0xEAB;
                            return 1;
                        }
                        int n = (int)amount;
                        if (n > 0 && n < maxHp) {
                            *cursor = 3;
                            *help = base + 0xE79;
                            return 1;
                        }
                    }
                }
                if ((pass == 2 && f == 0) || (pass == 1 && f != 0)) {
                    if (civ == 2) {
                        if (id == 0x6D || cls == 0x34) {
                            if (extra > 0 && (self->flags_248 & 0x100))
                                goto garrison;
                        } else if (extra > 0 && id == 0x52 && (self->flags_248 & 0x500)) {
                            goto garrison;
                        }
                    }
                }
            }
            break;
        }
        default:
            *cursor = 0;
            *help = 0;
            break;
        }

        if (useAlt != 1 || *cursor != 0 || *help != 0)
            return 1;
        self->flags_248 = 0;
    }

garrison:
    if (f != 0) {
        *cursor = 14;
        *help = base + 0xE96;
        return 1;
    }
    if (GetKeyState(0x12) < 0)
        *cursor = 14;
    *help = str + bonus;
    return 1;
#else
    return 0;
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3480 / 0x5A3500 — wrap base 0x4ACFC0 / 0x4AD150 with 0x537610 before
// and 0x537690 after on every object of type 0x46/0x50 in the +0x78 list.
// 0x5A3400 / 0x5A3480 / 0x5A3500 — wrap base 0x4ACE30 / 0x4ACFC0 / 0x4AD150 with
// 0x537610 before and 0x537690 after on every object of type 0x46/0x50 in the
// +0x78 list.
MATCH_FUNC(0x5A3400)
void TRIBE_Player::Notify_5A3400(int a1, int a2, int a3, int a4)
{
    int n = list_78->count;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    RGE_Player::Notify_4ACE30(a1, a2, a3, a4);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A3480)
void TRIBE_Player::Notify_5A3480(int a1, int a2, int a3, int a4)
{
    int n = list_78->count;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    RGE_Player::Notify_4ACFC0(a1, a2, a3, a4);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A3500)
void TRIBE_Player::Notify_5A3500(int a1, int a2, int a3, int a4)
{
    int n = list_78->count;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    RGE_Player::Notify_4AD150(a1, a2, a3, a4);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3580 — wrap base 0x4AD2E0 with 0x537610 before and 0x537690 after.
MATCH_FUNC(0x5A3580)
void TRIBE_Player::M_5A3580(int a1, int a2)
{
    int n = list_78->count;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    RGE_Player::M_4AD2E0(a1, a2);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3600 — add the cost of a tech (tech != 0, via 0x59088F) or of a master
// object (its three +0x16C cost entries) to the four resource counters.
MATCH_FUNC(0x5A3600)
void TRIBE_Player::Costs_5A3600(short id, int tech, short* c0, short* c1, short* c2, short* c3)
{
    if (tech) {
        if (tech_102c && id >= 0 && id < tech_102c->count_04) {
            short amt[3];
            short kind[3];
            tech_102c->Costs_59088F(id, &kind[0], &amt[0], &kind[1], &amt[1], &kind[2], &amt[2]);
            for (int i = 0; i < 3; i++) {
                switch (kind[i]) {
                case 0: *c0 += amt[i]; break;
                case 1: *c1 += amt[i]; break;
                case 2: *c2 += amt[i]; break;
                case 3: *c3 += amt[i]; break;
                }
            }
        }
    } else {
        if (id >= 0 && id < obj_count) {
            TB5Proto* p = ((TB5Proto**)masters_74)[id];
            if (p && (p->type_04 == 0x46 || p->type_04 == 0x50)) {
                for (int i = 0; i < 3; i++) {
                    switch (p->cost_16c[i].kind) {
                    case 0: *c0 += p->cost_16c[i].amount; break;
                    case 1: *c1 += p->cost_16c[i].amount; break;
                    case 2: *c2 += p->cost_16c[i].amount; break;
                    case 3: *c3 += p->cost_16c[i].amount; break;
                    }
                }
            }
        }
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A3760)
void TRIBE_Player::Add_5A3760(int index, float value)
{
    unsigned idx = index & 0xff;
    float* p = (float*)((char*)this + 0x40 + idx * 4);
    float t = value;
    t += *p;
    *p = t;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3780 — accumulate that cost into the float totals at +0x40..+0x4C.
MATCH_FUNC(0x5A3780)
void TRIBE_Player::AddCosts_5A3780(short id, int tech)
{
    short c0 = 0;
    short c1 = 0;
    short c2 = 0;
    short c3 = 0;
    Costs_5A3600(id, tech, &c0, &c1, &c2, &c3);
    field_40[0] += c0;
    field_40[1] += c1;
    field_40[2] += c2;
    field_40[3] += c3;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A3810)
void TRIBE_Player::Sub_5A3810(int index, float value)
{
    unsigned idx = index & 0xff;
    float* p = (float*)((char*)this + 0x40 + idx * 4);
    *p -= value;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3830 — subtract that cost from the float totals at +0x40..+0x4C.
MATCH_FUNC(0x5A3830)
void TRIBE_Player::SubCosts_5A3830(int id, int tech)
{
    int c0 = 0;
    int c1 = 0;
    int c2 = 0;
    int c3 = 0;
    Costs_5A3600(id, tech, (short*)&c0, (short*)&c1, (short*)&c2, (short*)&c3);
    field_40[0] -= (float)(short)c0;
    field_40[1] -= (float)(short)c1;
    field_40[2] -= (float)(short)c2;
    field_40[3] -= (float)(short)c3;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A38C0 — town bell around object id (type 0x6D): every type 0x6D /
// class 0x34 / type 0x52 building within 25 tiles opens for garrison (sound,
// +0x184 = 1), then the class-4 units there are sent, in rings of growing
// radius (5..625 squared tiles), into the nearest building with room left.
MATCH_FUNC(0x5A38C0)
void TRIBE_Player::TownBell_5A38C0(int id)
{
    TB5Obj* o = ((TB5Obj*)world_8c->GetObject_5EA420(id));
    if (!o || o->proto_08->id_10 != 0x6d)
        return;
    int x = (int)o->x_38;
    int x0 = x - 25;
    int y = (int)o->y_3c;
    int y0 = y - 25;
    int x1 = x + 25;
    int y1 = y + 25;
    char used[1000];
    TB5Obj* units[999];
    int cap[999];
    TB5Obj* bld[999];
    int dist[999];
    int target[999];
    int nu = ((TB5ObjList*)list_78)->Find_49AC80(-1, 4, 2, x0, y0, x1, y1, -1, units);
    int nb = ((TB5ObjList*)list_78)->Find_49AC80(0x6d, -1, 2, x0, y0, x1, y1, -1, bld);
    nb += ((TB5ObjList*)list_78)->Find_49AC80(-1, 0x34, 2, x0, y0, x1, y1, -1, &bld[nb]);
    nb += ((TB5ObjList*)list_78)->Find_49AC80(0x52, -1, 2, x0, y0, x1, y1, -1, &bld[nb]);
    int i;
    for (i = 0; i < nb; i++) {
        int k = (int)bld[i]->kids_24;
        if (k)
            k = bld[i]->kids_24->count_04;
        cap[i] = bld[i]->proto_08->cap_30 - k;
        int a;
        int b;
        bld[i]->M_52C240(&a, &b);
        if (b > -3000)
            g_game_6645c4->PlaySound_4222C0(0x27, a, b);
        bld[i]->b_184 = 1;
    }
    for (i = 0; i < nu; i++) {
        used[i] = 0;
        dist[i] = 999999;
        target[i] = -1;
    }
    int r = 5;
    while (1) {
        if (r > 0x271)
            return;
        char done = 1;
        for (i = 0; i < nu; i++) {
            if (used[i] || units[i]->parent_20)
                continue;
            int t = target[i];
            int d = dist[i];
            done = 0;
            if (t < 0 || cap[t] <= 0) {
                t = -1;
                d = 999999;
                int ux = (int)units[i]->x_38;
                int uy = (int)units[i]->y_3c;
                for (int j = 0; j < nb; j++) {
                    if (cap[j] > 0) {
                        int dx = (int)bld[j]->x_38 - ux;
                        int dy = (int)bld[j]->y_3c - uy;
                        int dd = dy * dy + dx * dx;
                        if (dd < d) {
                            d = dd;
                            t = j;
                        }
                    }
                }
            }
            if (t >= 0 && d <= r) {
                units[i]->Alert_538150(1);
                units[i]->Garrison_308(bld[t], bld[t]->x_38, bld[t]->y_3c, 0, 1, 3);
                cap[t]--;
                used[i] = 1;
            } else if (d > 0x271) {
                used[i] = 1;
            } else {
                dist[i] = d;
                target[i] = t;
            }
        }
        r += 5;
        if (done)
            break;
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3C10 — town bell all-clear around object id (type 0x6D): every type
// 0x6D / class 0x34 / type 0x52 object within 25 tiles releases its
// garrison (0x52C240 + sound, contained type-0x46 objects flagged +0x184 go
// back out via 0x530460), then the idle units there resume (0x538200).
MATCH_FUNC(0x5A3C10)
void TRIBE_Player::AllClear_5A3C10(int id)
{
    TB5Obj* o = ((TB5Obj*)world_8c->GetObject_5EA420(id));
    if (!o || o->proto_08->id_10 != 0x6d)
        return;
    int x = (int)o->x_38;
    int x0 = x - 25;
    int y = (int)o->y_3c;
    int y0 = y - 25;
    int x1 = x + 25;
    int y1 = y + 25;
    TB5Obj* found[999];
    TB5Obj* units[999];
    int n = ((TB5ObjList*)list_78)->Find_49AC80(0x6d, -1, 2, x0, y0, x1, y1, -1, found);
    n += ((TB5ObjList*)list_78)->Find_49AC80(-1, 0x34, 2, x0, y0, x1, y1, -1, &found[n]);
    n += ((TB5ObjList*)list_78)->Find_49AC80(0x52, -1, 2, x0, y0, x1, y1, -1, &found[n]);
    if (n == 0)
        return;
    for (int i = 0; i < n; i++) {
        int a;
        int b;
        found[i]->M_52C240(&a, &b);
        if (b > -3000)
            g_game_6645c4->PlaySound_4222C0(0x28, a, b);
        found[i]->b_184 = 0;
        if (found[i]->kids_24) {
            for (int j = found[i]->kids_24->count_04 - 1; j >= 0; j--) {
                if (found[i]->kids_24->items_00[j]->proto_08->type_04 == 0x46) {
                    TB5Obj* c = found[i]->kids_24->items_00[j];
                    if (c && c->b_184) {
                        if (!found[i]->M_530460(c, c->f_18c, c->f_190))
                            break;
                        c->b_184 = 1;
                    }
                }
            }
        }
    }
    int m = ((TB5ObjList*)list_78)->Find_49AC80(-1, 4, 2, x0, y0, x1, y1, -1, units);
    for (int k = 0; k < m; k++)
        if (!units[k]->parent_20)
            units[k]->Resume_538200();
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3E00 — every selected object of type 0x50 gets world command 0x58EA20.
MATCH_FUNC(0x5A3E00)
void TRIBE_Player::M_5A3E00()
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    short n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)((int*)&n), -1, -1, -1, -1, 0, 0)) {
        for (int i = 0; i < n; i++) {
            TB5Obj* o = objs[i];
            if (o->proto_08->type_04 == 0x50)
                ((TB5World68*)world_8c->sim_68)->Send128_58EA20(o);
        }
    }
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3E70 — type-0x50 object o: for each contained type-0x46 class-4 object
// (last first), 0x530460 with its +0x18C/+0x190; stop on failure, else mark
// +0x184 and resume it (0x538200).
// WIP: the class test reloads the proto as `mov ecx,eax; cmp [ecx+0x16]` and
// the two pushed fields swap registers (edx/eax vs eax/ecx); tried a proto
// local, an inline accessor, nested ifs, permute.py.
// W7-8: CSE of c->proto_08 (no p local), an inline Class() accessor on a
// TU-local proto view, named f_18c/f_190 locals in both orders: no change.
// W8-5: ralog: the proto load is a global eax temp; the original adds a local
// copy (rr pick ecx). No change from p used twice, p at function scope, an
// int-typed reload, one && condition. Park candidate.
// close-0: same copy pattern as 0x48C240 and 0x50A060; (pp = c->proto_08)->,
// inline Cls(c)/Cls(proto), a reference, char* offset, ternary: all 6.
// MATCH 2026-12-21 (wave 4, blk 6 -> 0): the class test reads the proto through a slot pointer
// (`TB5Proto** pp = &c->proto_08; (*pp)->class_16`): the original's `mov ecx,eax` copy of the proto.
MATCH_FUNC(0x5A3E70)
void TRIBE_Player::Unload_5A3E70(TB5Obj* o)
{
    if (o && o->proto_08->type_04 == 0x50 && o->kids_24) {
        for (int i = o->kids_24->count_04 - 1; i >= 0; i--) {
            TB5Obj* c = o->kids_24->items_00[i];
            TB5Proto** pp = &c->proto_08;
            if (c->proto_08->type_04 == 0x46 && c && (*pp)->class_16 == 4) {
                if (!o->M_530460(c, c->f_18c, c->f_190))
                    return;
                c->b_184 = 1;
                c->Resume_538200();
            }
        }
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A3EE0 — every selected object of type id 0x6D gets world command
// 0x58E9D0 with !+0x184.
MATCH_FUNC(0x5A3EE0)
void TRIBE_Player::M_5A3EE0()
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    short n;
    if (this->GetSelected_4ADD70((int*)(&objs), (short*)((int*)&n), -1, -1, -1, -1, 0, 0)) {
        for (int i = 0; i < n; i++) {
            TB5Obj* o = objs[i];
            if (o->proto_08->id_10 == 0x6d) {
                if (o->b_184)
                    ((TB5World68*)world_8c->sim_68)->Send127_58E9D0(o, 0);
                else
                    ((TB5World68*)world_8c->sim_68)->Send127_58E9D0(o, 1);
            }
        }
    }
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A3F60)
void TRIBE_Player::Reveal_5A3F60()
{
#ifndef MATCHED_NATIVE
    if (attrs[3] < 400.0f)
        return;
    if (!g_game_6645c4->Get_5BB150())
        return;
    attrs[3] -= 400.0f;
    g_game_6645c4->Notify_40(0x91, player_id, 0, 0, 0);
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (this->IsSelf_4AAEE0(i))
            continue;
        TB5Obj* o = ((TB5ObjList*)world_8c->players_4c[i]->list_78)->Find_49A920(0x1b2, -1.0f, -1.0f, 0, 0, 0);
        if (!o)
            continue;
        if (o->parent_20)
            o = o->parent_20;
        for (int j = 1; j < world_8c->player_count_48; j++) {
            if (this->IsSelf_4AAEE0(j)) {
                ((TB5Obj*)world_8c->players_4c[j]->Make_4AD4F0(0x2b9, o->x_38, o->y_3c, o->z_40, 0));
                if (j == world_8c->curr_player_94)
                    g_game_6645c4->PlaySound_4222C0(0x11, 0, 0);
                TB5Map30* m = (TB5Map30*)g_game_6645c4->slot_012();
                if (m)
                    m->AddPing_5C3260(o, 1);
            }
        }
    }
#endif
}
#undef P59E910

MATCH_FUNC(0x5A40D0)
C_vt62B750_5A40D0::C_vt62B750_5A40D0(int fd, int a2, int a3)
    : B5A40D0(fd, a2, a3)
{
    *(int*)this = 0x62B750;
    b_a0 = 2;
    b_1C8C = 0;
    sub_4BE980(fd, &time_1C34, 4);
    sub_4BE980(fd, &field_1C38, 4);
    if (g_6611fc <= 9.07f) {
        sub_4BE980(fd, &a2, 4);
        sub_4BE980(fd, &a2, 4);
    }
    for (int i = 0; i < 5; i++) {
        recs_1C3C[i].list_0 = new T62B750List();
        if (g_6611fc > 9.07f) {
            sub_4BE980(fd, &recs_1C3C[i].one_4, 4);
            sub_4BE980(fd, &recs_1C3C[i].zero_8, 4);
            sub_4BE980(fd, &recs_1C3C[i].lim_c, 4);
        } else {
            recs_1C3C[i].one_4 = 0.0f;
            recs_1C3C[i].lim_c = 0;
        }
    }
    if (g_6611fc >= 9.97f) {
        sub_4BE980(fd, &field_1C90, 4);
        sub_4BE980(fd, &field_1C94, 4);
        sub_4BE980(fd, &field_1C98, 4);
        sub_4BE980(fd, &field_1C9C, 4);
        sub_4BE980(fd, arr_1CA0, 0x24);
        sub_4BE980(fd, arr_1CC4, 0x24);
        field_1CE8 = 0;
        field_1D14 = -1;
        field_1EAC = -1;
    }
    if (g_6611fc > 9.98f) {
        sub_4BE980(fd, &field_1CE8, 4);
        sub_4BE980(fd, buf_1CEC, 0x28);
        sub_4BE980(fd, &field_1D14, 4);
        sub_4BE980(fd, &field_1D18, 4);
        sub_4BE980(fd, buf_1D1C, 0xc8);
        sub_4BE980(fd, &field_1EAC, 4);
        sub_4BE980(fd, buf_1EB0, 0x28);
    }
}

MATCH_FUNC(0x5A4330)
TRIBE_Gaia* TRIBE_Gaia::D_5A4330(int flags)
{
    ((Td5a44b0*)this)->Other_5a44b0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x5A4350 — vtable-0x62B750 constructor. The body follows the lifted stores:
// literal vtable, byte +0xA0 = 2, then five 0x10-byte list records each
// {new C_vt621EC8 list, 1.0f, 0, 100}, then +0x1C90..+0x1C9C timing/global,
// the 18-float -1 table from +0x1CA0, and the two +0x1D14/+0x1EAC sentinels.
MATCH_FUNC(0x5A4350)
C_vt62B750_5A4350::C_vt62B750_5A4350(int a1, int a2, int a3, int a4, int a5)
    : B5A4350(a1, a2, a3, a4, a5, 0, 1, 0, 0, 0)
{
    *(int*)this = 0x62B750;
    *(unsigned char*)((char*)this + 0xa0) = 2;
    b_1C8C = 0;
    time_1C34 = 0.0f;
    field_1C38 = 0x3b;
    for (int i = 0; i < 5; i++)
    {
        T62B750List* l = new T62B750List();
        recs_1C3C[i].list_0 = l;
        recs_1C3C[i].one_4 = 1.0f;
        recs_1C3C[i].zero_8 = 0;
        recs_1C3C[i].lim_c = 100;
    }
    field_1C90 = 0;
    field_1C94 = 1000;
    field_1C98 = (rand() * 360 / 32767 + 0x528) * 1000;
    field_1C9C = g_62B570;
    float* p = (&this->arr_1CA0[9]);
    int n = 9;
    do
    {
        *(p - 9) = -1.0f;
        *p = -1.0f;
        p++;
        n--;
    } while (n);
    field_1D14 = -1;
    field_1EAC = -1;
    field_1CE8 = 0;
}

// 0x5A44B0 — class destructor: destroy/free the five list slots, base dtor.
MATCH_FUNC(0x5A44B0)
C_vt62B750_5A44B0::~C_vt62B750_5A44B0()
{
    R5A4350* r = recs_1C3C;
    int n = 5;
    do
    {
        T62B750List* l = r->list_0;
        if (l != 0)
        {
            l->D_499CC0();
            free_5F90B0(l);
        }
        r = (R5A4350*)((char*)r + 0x10);
        n--;
    } while (n);
}

MATCH_FUNC(0x5A4530)
void TRIBE_Gaia::Save_5A4530(int fd)
{
    Save_59CE70(fd);
    sub_4BEBD0(fd, &time_1C34, 4);
    sub_4BEBD0(fd, &field_1C38, 4);
    for (int i = 0; i < 5; i++) {
        sub_4BEBD0(fd, (char*)this + 0x1c40 + i * 0x10, 4);
        sub_4BEBD0(fd, (char*)this + 0x1c44 + i * 0x10, 4);
        sub_4BEBD0(fd, (char*)this + 0x1c48 + i * 0x10, 4);
    }
    if (g_6611fc >= 9.97f) {
        sub_4BEBD0(fd, &field_1C90, 4);
        sub_4BEBD0(fd, &field_1C94, 4);
        sub_4BEBD0(fd, &field_1C98, 4);
        sub_4BEBD0(fd, &field_1C9C, 4);
        sub_4BEBD0(fd, arr_1CA0, 0x24);
        sub_4BEBD0(fd, arr_1CC4, 0x24);
    }
    if (g_6611fc > 9.98f) {
        sub_4BEBD0(fd, &field_1CE8, 4);
        sub_4BEBD0(fd, buf_1CEC, 0x28);
        sub_4BEBD0(fd, &field_1D14, 4);
        sub_4BEBD0(fd, &field_1D18, 4);
        sub_4BEBD0(fd, buf_1D1C, 0xc8);
        sub_4BEBD0(fd, &field_1EAC, 4);
        sub_4BEBD0(fd, buf_1EB0, 0x28);
    }
}

// 0x5A46A0 — accumulate the world's frame seconds (+0x1C34), then the
// player's update (0x4AC440).
MATCH_FUNC(0x5A46A0)
void TRIBE_Gaia::Update_5A46A0()
{
    time_1C34 = world_8c->delta_sec_a8 + time_1C34;
    this->RGE_Player::Update_4AC440();
}

// 0x5A46C0 — clear five consecutive (offset pair) dwords from 0x1C40 through
// 0x1C58 and return the first dword past the cleared tail (0x1C5C).
MATCH_FUNC(0x5A46C0)
int* TRIBE_Gaia::ClearTail_5A46C0()
{
    int* result = (int*)this + 1810;
    int v2 = 5;
    do {
        *(result - 2) = 0;
        *result = 0;
        result += 4;
        --v2;
    } while (v2);
    return result;
}

// 0x5A46E0 — object added: a type-0x7E object goes on the +0x1C5C list at a
// random position, then the base handler (0x5A0F60).
MATCH_FUNC(0x5A46E0)
void TRIBE_Gaia::Added_5A46E0(S622368Ent* e, int a2, int a3)
{
    if (e->rec_8->id_10 == 0x7e) {
        list_1C5C->AddHead_499D90(e);
        list_1C5C->MoveAfter_49A0E0(e, rand() * (list_1C5C->count_8 - 1) / 0x7fff);
    }
    AddObject_5A0F60(e, a2, a3);
}

// 0x5A4750 — object removed: drop a type-0x7E object from the +0x1C5C list,
// then the base handler (0x5A1020).
MATCH_FUNC(0x5A4750)
void TRIBE_Gaia::Removed_5A4750(S622368Ent* e, int a2, int a3, int a4)
{
    if (e->rec_8->id_10 == 0x7e)
        list_1C5C->Remove_499DD0(e, 0);
    Remove_5A1020((TB5Obj*)e, a2, a3, a4);
}

#pragma intrinsic(memset)
MATCH_FUNC(0x5A4790)
int UnitAIModule::M_5A4790(int unused)
{
    (void)unused;
    return -1;
}
#pragma function(memset)

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
// 0x5A47A0 — set one player's +0x16C6 stance byte, then map stances 1..5 to
// the 3/1/0 stance class through 0x4AD450.
MATCH_FUNC(0x5A47A0)
void TRIBE_Player::SetStance_5A47A0(short p, char v)
{
    this->stance_16c6[p] = v;
    switch ((unsigned char)v) {
    case 1:
    case 2:
        SetDiplomacy_4AD450(p, 3);
        break;
    case 3:
        SetDiplomacy_4AD450(p, 1);
        break;
    case 4:
    case 5:
        SetDiplomacy_4AD450(p, 0);
        break;
    }
}
#undef C622368_VIEW_FIELDS

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A4800)
void TRIBE_Player::SetA_5A4800(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16cf + index] = v;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A4820)
void TRIBE_Player::SetB_5A4820(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16d8 + index] = v;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A4840)
int TRIBE_Player::DiploMessage_5A4840(short player, unsigned char seq, char a, unsigned char b,
                         unsigned char c, unsigned char d, char e, short f, char* text)
{
    TB5Slot* s = &slots_16e4[player];
    if (seq != slots_16e4[player].b_00)
        return 0;
    TRIBE_Player* other = (TRIBE_Player*)world_8c->players_4c[player];
    slots_16e4[player].b_01 = (char)player_id;
    slots_16e4[player].tick_04 = timeGetTime();
    slots_16e4[player].time_08 = world_8c->world_time_10;
    slots_16e4[player].b_0c = a;
    if (b && b != stance_16c6[player]) {
        slots_16e4[player].b_0d = stance_16c6[player];
        slots_16e4[player].b_0e = b;
    } else {
        slots_16e4[player].b_0d = 0;
        slots_16e4[player].b_0e = 0;
    }
    if (c && c != b_16cf[player]) {
        slots_16e4[player].b_0f = b_16cf[player];
        slots_16e4[player].b_10 = c;
    } else {
        slots_16e4[player].b_0f = 0;
        slots_16e4[player].b_10 = 0;
    }
    if (d && d != b_16d8[player]) {
        slots_16e4[player].b_11 = b_16d8[player];
        slots_16e4[player].b_12 = d;
    } else {
        slots_16e4[player].b_11 = 0;
        slots_16e4[player].b_12 = 0;
    }
    slots_16e4[player].b_13 = e;
    slots_16e4[player].i_14 = f;
    if (text == 0)
        slots_16e4[player].text_18[0] = 0;
    else
        strcpy(slots_16e4[player].text_18, text);
    slots_16e4[player].flag_7c = 1;
    if (seq < 0xff)
        seq++;
    else
        seq = 0;
    s->b_00 = seq;
    other->slots_16e4[player_id] = *s;
    if (a == 0) {
        other->slots_16e4[player_id].flag_7c = 2;
        if (world_8c->curr_player_94 == player) {
            TRIBE_Screen_Game* scr = g_game_6645c4->screen_game_149c;
            if (scr) {
                g_game_6645c4->PlaySound_4222C0(4, 0, 0);
                scr->M_4E63F0(1);
                return 1;
            }
        }
    } else {
        M_5A4A60(player, seq, 3, 0, g_662be0);
    }
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A4A60)
int TRIBE_Player::M_5A4A60(short idx, char b, char code, short a4, void* a5)
{
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4A70 — distance-scaled cost for o: from the nearest other object of
// its type (edge to edge, 0x49A920), (d / map width + 0.3) * d * 0.46,
// rounded; 100 when there is none.
MATCH_FUNC(0x5A4A70)
int TRIBE_Player::Cost_5A4A70(TB5Obj* o)
{
    int cost = 100;
    TB5Obj* m = ((TB5ObjList*)list_78)->Find_49A920(o->proto_08->id_10, o->x_38, o->y_3c, 1, 2, (int)o);
    if (m) {
        float dx = o->x_38 - m->x_38;
        float dy = o->y_3c - m->y_3c;
        if (dx < 0.0f)
            dx = -dx;
        if (dy < 0.0f)
            dy = -dy;
        TB5Proto* p = o->proto_08;
        dx = dx - (p->size_34 + p->size_34);
        dy = dy - (p->size_38 + p->size_38);
        if (dx < 0.0f)
            dx = 0.0f;
        if (dy < 0.0f)
            dy = 0.0f;
        float d = (float)sqrt(dx * dx + dy * dy);
        cost = (int)((d / world_8c->map_34->width + 0.3f) * d * 0.46f + 0.5f);
    }
    return cost;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4B70 — market sale: when the stock of resource res covers the trade
// amount (+0x1C24) and its price is positive, lower the price (0x5CE3F0),
// credit gold (attribute 3) less the +0x138 commission and debit res.
MATCH_FUNC(0x5A4B70)
char TRIBE_Player::Sell_5A4B70(unsigned char res)
{
    float have = 0;
    GetRecord_4AC3E0(res, &have);
    if ((float)count_1c24 <= have) {
        float rate;
        ((TRIBE_World*)world_8c)->GetRate_5CE1C0(res, &rate);
        if (rate > 0.0f) {
            ((TRIBE_World*)world_8c)->RateDown_5CE3F0(res);
            float v = count_1c24 * rate;
            float fee = v * attrs[78];
            int gain = (int)(v - fee + 0.5f);
            AddAttr_4AC310(3, (float)gain, 1);
            AddAttr_4AC310(res, (float)-count_1c24, 0);
            return 1;
        }
    }
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4C50 — market purchase of the trade amount of resource res: gold cost
// (price plus the +0x138 commission, at least 25) when affordable; raises the
// price (0x5CE280).
MATCH_FUNC(0x5A4C50)
char TRIBE_Player::Buy_5A4C50(unsigned char res)
{
    int amt = count_1c24;
    if (amt >= 1) {
        float gold;
        GetRecord_4AC3E0(3, &gold);
        float rate;
        ((TRIBE_World*)world_8c)->GetRate_5CE1C0(res, &rate);
        if (rate > 0.0f) {
            float famt = (float)amt;
            float v = famt * rate;
            float fee = v * attrs[78];
            float cost = v + fee + 0.5f;
            if (cost < 25.0f)
                cost = 25.0f;
            if (cost <= gold) {
                AddAttr_4AC310(3, -(float)(int)cost, 0);
                ((TRIBE_World*)world_8c)->RateUp_5CE280(res);
                AddAttr_4AC310(res, famt, 0);
                return 1;
            }
        }
    }
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4D40 — whether resource res, optionally minus the +0x40 / +0x50
// reservations, is at least 100.
MATCH_FUNC(0x5A4D40)
int TRIBE_Player::Has_5A4D40(unsigned char res, int sub40, int sub50)
{
    float v = attrs[res];
    if (sub40)
        v -= field_40[res];
    if (sub50)
        v -= field_50[res];
    int r = 0;
    if (!(v < 100.0f))
        r = 1;
    return r;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4D90 — whether the commission-inclusive price of id (0x5A4E00) is
// covered by gold (attribute 3) less the optional reservations; *out = 100.
MATCH_FUNC(0x5A4D90)
int TRIBE_Player::M_5A4D90(int id, int* out, int a, int b)
{
    *out = 100;
    float v = attrs[3];
    if (a)
        v -= field_40[3];
    if (b)
        v -= field_50[3];
    int r = 0;
    if (Count_5A4E00(id, 1) <= v)
        r = 1;
    return r;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4E00 — resource id's market price as a percentage: plain, or with the
// +0x138 commission added (a = 1, at least 25) or taken off (a = 2).
// Case 2 assigns v and breaks to the shared return (a direct return kept v live
// on x87); `(r * 100.0f)` parenthesised schedules the fld before the `a` load.
MATCH_FUNC(0x5A4E00)
int TRIBE_Player::Count_5A4E00(int id, unsigned char a)
{
    float r = 0;
    ((TRIBE_World*)world_8c)->GetRate_5CE1C0(id, &r);
    double v = (r * 100.0f);
    float fee;
    switch (a) {
    case 2:
        fee = attrs[78] * v;
        v = v - fee + 0.5;
        break;
    case 1:
        fee = attrs[78] * v;
        v = v + fee + 0.5;
        if (v < 25.0)
            v = 25.0;
    }
    return (int)v;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A4E90 — tribute amount of resource res to player to: the fee (rate, 1.0
// = this player's attribute 46) comes on top, the gift is capped to what
// is left; both sides' tribute statistics (0x35/0xAF/0x66+to, 0xAB/0x9C+id)
// are updated, then the chat notice (7) and the receiver's event 0x20A.
// WIP: one scheduling diff: the original compares against [eax+ebp*4] and
// only then forms lea edx for the cap subtraction (ours hoists the lea);
// permute.py found nothing.
// W11: `attr < fee+amount`, `-fee + attr`: no change (fcomp operand form is
// codegen, not the scheduler). Park candidate.
// 2026-12-21 (wave 5): accessor / slot pointer for attrs (value or pointer) at the compare or at the
// cap, an else arm: 2..9.
WIP_FUNC(0x5A4E90)
char TRIBE_Player::Tribute_5A4E90(int to, int res, float amount, int a4, float rate)
{
    float fee = 0;
    if (to < 0 || to > world_8c->player_count_48)
        return 0;
    RGE_Player* p = world_8c->players_4c[to];
    if (!p)
        return 0;
    float r = rate == 1.0f ? attrs[46] : rate;
    float give = amount;
    if (amount > 0.0)
        fee = r * amount;
    if (fee + amount > attrs[res])
        give = attrs[res] - fee;
    p->AddAttr_4AC310(res, give, 0);
    amount = give + fee;
    AddAttr_4AC310(res, -amount, 0);
    AddAttr_4AC310(0x35, give, 0);
    AddAttr_4AC310(0xaf, amount, 0);
    switch (to) {
    case 1:
        AddAttr_4AC310(0x66, give, 0);
        break;
    case 2:
        AddAttr_4AC310(0x67, give, 0);
        break;
    case 3:
        AddAttr_4AC310(0x68, give, 0);
        break;
    case 4:
        AddAttr_4AC310(0x69, give, 0);
        break;
    case 5:
        AddAttr_4AC310(0x6a, give, 0);
        break;
    case 6:
        AddAttr_4AC310(0x6b, give, 0);
        break;
    case 7:
        AddAttr_4AC310(0x6c, give, 0);
        break;
    case 8:
        AddAttr_4AC310(0x6d, give, 0);
        break;
    }
    world_8c->players_4c[to]->AddAttr_4AC310(0xab, give, 0);
    switch (player_id) {
    case 1:
        world_8c->players_4c[to]->AddAttr_4AC310(0x9c, give, 0);
        break;
    case 2:
        world_8c->players_4c[to]->AddAttr_4AC310(0x9d, give, 0);
        break;
    case 3:
        world_8c->players_4c[to]->AddAttr_4AC310(0x9e, give, 0);
        break;
    case 4:
        world_8c->players_4c[to]->AddAttr_4AC310(0x9f, give, 0);
        break;
    case 5:
        world_8c->players_4c[to]->AddAttr_4AC310(0xa0, give, 0);
        break;
    case 6:
        world_8c->players_4c[to]->AddAttr_4AC310(0xa1, give, 0);
        break;
    case 7:
        world_8c->players_4c[to]->AddAttr_4AC310(0xa2, give, 0);
        break;
    case 8:
        world_8c->players_4c[to]->AddAttr_4AC310(0xa3, give, 0);
        break;
    }
    int n = (int)give;
    g_game_6645c4->Notify_40(7, player_id, to, res, n);
    world_8c->players_4c[to]->Notify_4AE900(player_id, to, 0x20a, res, n, 0);
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5190 / 0x5A51E0 — bump the +0x1C04 counter and re-run 0x49BBB0 /
// 0x49B660 on g_object_manager_66db74 for every +0x1C00 object whose slot +0x2E0 accepts a1.
MATCH_FUNC(0x5A5190)
void TRIBE_Player::Inc_5A5190(int a1)
{
    count_1c04++;
    for (TB5Node* n = set_1c00->head_04; n; n = n->next_04)
        if (n->obj_00->Test_2E0(a1))
            g_object_manager_66db74->Remove_49BBB0(n->obj_00);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A51E0)
void TRIBE_Player::Dec_5A51E0(int a1)
{
    count_1c04--;
    for (TB5Node* n = set_1c00->head_04; n; n = n->next_04)
        if (n->obj_00->Test_2E0(a1))
            g_object_manager_66db74->Add_49B660(n->obj_00);
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5230 — run 0x5A5310 on object id (when the id is valid and live): 1,
// else 0.
MATCH_FUNC(0x5A5230)
int TRIBE_Player::M_5A5230(int id)
{
    TB5Obj* o = ((TB5Obj*)world_8c->GetObject_5EA420(id));
    if (id >= 0 && o) {
        M_5A5310(o);
        return 1;
    }
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5270 — run 0x5A52C0 on object id unless its slot +0x2D8 says 1.
MATCH_FUNC(0x5A5270)
int TRIBE_Player::M_5A5270(int id)
{
    TB5Obj* o = ((TB5Obj*)world_8c->GetObject_5EA420(id));
    if (id >= 0 && o && o->Kind_2D8() != 1) {
        M_5A52C0(o);
        return 1;
    }
    return 0;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A52C0 — 0x5A5340 for an object whose type +0x3C is at least 1 and whose
// slot +0x2D8 is not 1.
MATCH_FUNC(0x5A52C0)
char TRIBE_Player::M_5A52C0(TB5Obj* o)
{
    if (o->proto_08->f3c < 1.0f)
        return 0;
    if (o->Kind_2D8() == 1)
        return 0;
    Upgrade_5A5340(o);
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5310 — 0x5A5340 for an object whose type +0x3C is not positive.
MATCH_FUNC(0x5A5310)
char TRIBE_Player::M_5A5310(TB5Obj* o)
{
    if (o->proto_08->f3c > 0.0f)
        return 0;
    Upgrade_5A5340(o);
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A5340)
void TRIBE_Player::Upgrade_5A5340(TB5Obj* o)
{
    short t;
    if (o && (t = o->proto_08->field_1fa) != -1) {
        TB5Proto* np = ((TB5Proto**)o->owner_0c->masters_74)[t];
        if (np) {
            o->SetType_5C(np);
            if (o->proto_08->f3c > 0.0f) {
                int n;
                int m;
                o->Scan_531D80(g_75fbec, &n, 0x19, &m);
                for (int i = 0; i < n; i++) {
                    TB5Obj* c = ((TB5Obj*)world_8c->GetObject_5EA420(g_75fbec[i]));
                    if (c)
                        c->Vb5_1d();
                }
                o->time_114 = g_game_6645c4->world_41C->world_time_10;
            }
        }
    }
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5400 — claim a random free slot of the ten at +0x1BC2 (+10 unless
// o's class is 0x14); -1 when all are taken.
MATCH_FUNC(0x5A5400)
int TRIBE_Player::Claim_5A5400(TB5Obj* o)
{
    int n = 0;
    int base = o->proto_08->class_16 == 0x14 ? 0 : 10;
    int i;
    for (i = 0; i < 10; i++)
        if (!slots_1bc2[base + i])
            n++;
    int pick = rand_5FCA45() * n / 32767;
    int k = 0;
    for (i = 0; i < 10; i++) {
        if (!slots_1bc2[base + i]) {
            if (pick == k) {
                int slot = base + i;
                slots_1bc2[slot] = 1;
                return slot;
            }
            k++;
        }
    }
    return -1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A5490)
void TRIBE_Player::Set_5A5490(int unused, int index)
{
    *(unsigned char*)((char*)this + 0x1bae + index) = 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A54A0 — random value for slot k (0..19, the two halves share one
// range table); -1 otherwise.
MATCH_FUNC(0x5A54A0)
int TRIBE_Player::Roll_5A54A0(int k)
{
    int r = -1;
    switch (k) {
    case 0: case 10:
        r = rand_5FCA45() * 180 / 32767 + 810;
        break;
    case 1: case 11:
        r = rand_5FCA45() * 118 / 32767 + 545;
        break;
    case 2: case 12:
        r = rand_5FCA45() * 230 / 32767 + 1037;
        break;
    case 3: case 13:
        r = rand_5FCA45() * 82 / 32767 + 373;
        break;
    case 4: case 14:
        r = rand_5FCA45() * 98 / 32767 + 444;
        break;
    case 5: case 15:
        r = rand_5FCA45() * 108 / 32767 + 486;
        break;
    case 6: case 16:
        r = rand_5FCA45() * 196 / 32767 + 883;
        break;
    case 7: case 17:
        r = rand_5FCA45() * 116 / 32767 + 527;
        break;
    case 8: case 18:
        r = rand_5FCA45() * 2002 / 32767 + 916;
        break;
    case 9: case 19:
        r = rand_5FCA45() * 54 / 32767 + 243;
        break;
    }
    return r;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A56C0 — slot k's value/chance pair: an object in state 9 keeps value *
// +0x44 unless a 0..100 roll is within the chance (then 0); state becomes 3.
MATCH_FUNC(0x5A56C0)
void TRIBE_Player::Apply_5A56C0(int k, TB5Obj* o)
{
    int val = 0;
    int chance = 100;
    float f = 0;
    switch (k) {
    case 0: case 10:
        val = 100;
        chance = 10;
        break;
    case 1: case 11:
        val = 120;
        chance = 20;
        break;
    case 2: case 12:
        val = 140;
        chance = 10;
        break;
    case 3: case 13:
        val = 160;
        chance = 30;
        break;
    case 4: case 14:
        val = 180;
        chance = 40;
        break;
    case 5: case 15:
        val = 200;
        chance = 50;
        break;
    case 6: case 16:
        val = 220;
        chance = 20;
        break;
    case 7: case 17:
        val = 240;
        chance = 70;
        break;
    case 8: case 18:
        val = 260;
        chance = 30;
        break;
    case 9: case 19:
        val = 280;
        chance = 40;
        break;
    }
    if (o->civ_4c == 9)
        f = val * o->f44;
    int r = rand_5FCA45() * 100 / 32767;
    if (chance >= r)
        f = 0.0f;
    o->civ_4c = 3;
    o->f44 = f;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5840 — o's +0x130 component 0x83 (created through o's slot +0x310
// when missing) gets value a.
// The found case's own `SetInt; return;` (cross-jumped into the second one)
// makes the round-robin pick that puts the vptr load in edx.
MATCH_FUNC(0x5A5840)
void TRIBE_Player::M_5A5840(int a, TB5Obj* o)
{
#ifndef MATCHED_NATIVE
    TB5Obj130Res* r = o->obj_130->FindByType_406180(0x83);
    if (r) {
        r->SetInt_548110(a);
        return;
    }
    o->Make_310(0x83);
    r = o->obj_130->FindByType_406180(0x83);
    if (r)
        r->SetInt_548110(a);
#endif
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5890 — on resigning (state 2, not +0xA3 == 1): the other player with
// the highest of attributes 69..76 (one per player id) gets an AI site node
// (mode 0x14, 0x5397F0) with its id and the value.
MATCH_FUNC(0x5A5890)
int TRIBE_Player::Resign_5A5890()
{
    unsigned char who = 1;
    int best = 0;
    if (b_a2 != 2 || b_a3 == 1 || player_id <= 0)
        return 0;
    for (int i = 0; i < world_8c->player_count_48; i++) {
        TRIBE_Player* p = (TRIBE_Player*)world_8c->players_4c[i];
        if (p->player_id == 0 || p->player_id == player_id)
            continue;
        switch (p->player_id) {
        case 1:
            if (best < p->attrs[69]) {
                best = (int)p->attrs[69];
                who = (unsigned char)p->player_id;
            }
            break;
        case 2:
            if (best < p->attrs[70]) {
                best = (int)p->attrs[70];
                who = (unsigned char)p->player_id;
            }
            break;
        case 3:
            if (best < p->attrs[71]) {
                best = (int)p->attrs[71];
                who = (unsigned char)p->player_id;
            }
            break;
        case 4:
            if (best < p->attrs[72]) {
                best = (int)p->attrs[72];
                who = (unsigned char)p->player_id;
            }
            break;
        case 5:
            if (best < p->attrs[73]) {
                best = (int)p->attrs[73];
                who = (unsigned char)p->player_id;
            }
            break;
        case 6:
            if (best < p->attrs[74]) {
                best = (int)p->attrs[74];
                who = (unsigned char)p->player_id;
            }
            break;
        case 7:
            if (best < p->attrs[75]) {
                best = (int)p->attrs[75];
                who = (unsigned char)p->player_id;
            }
            break;
        case 8:
            if (best < p->attrs[76]) {
                best = (int)p->attrs[76];
                who = (unsigned char)p->player_id;
            }
            break;
        }
    }
    res_1674->AddSite_5397F0(0x14, (float)who, (float)best, 0);
    return 1;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5AD0 — negated sum of the type-4 cost slots (+0x72 words, +0x78
// floats) of master a2 in the +0x74 table.
MATCH_FUNC(0x5A5AD0)
double TRIBE_Player::Sum_5A5AD0(int a2)
{
    float result = 0.0;
    int* v3 = *(int**)((char*)this->masters_74 + 4 * a2);
    if (v3) {
        float* v4 = (float*)((char*)v3 + 120);
        __int16* v5 = (__int16*)((char*)v3 + 114);
        int v6 = 3;
        do {
            if (*v5 == 4)
                result = result - *v4;
            ++v5;
            ++v4;
            --v6;
        } while (v6);
    }
    return result;
}
#undef P59E910

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
MATCH_FUNC(0x5A5B10)
int TRIBE_Player::ViewX_5A5B10()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->x_38;
    return view_170;
}
#undef C622368_VIEW_FIELDS

#define C622368_VIEW_FIELDS \
    int vt_00; \
    int field_4; \
    int field_8; \
    int field_c; \
    int field_10; \
    int total_14; \
    int total_18; \
    int total_1c; \
    char b20; \
    char pad_21[3]; \
    int field_24; \
    int field_28; \
    int field_2c; \
    int field_30; \
    int field_34; \
    float field_38; \
    int field_3c; \
    float field_40[4]; \
    float field_50[4]; \
    float field_60[4]; \
    int obj_count; \
    S622368Obj** objs; \
    void* list_78; \
    void* list_7c; \
    void* list_80; \
    void* score_84; \
    void* visible_88; \
    T4AA600World* world_8c; \
    void* field_90; \
    void* field_94; \
    char* str_98; \
    int player_id; \
    char b_a0; \
    char b_a1; \
    char b_a2; \
    char b_a3; \
    int attr_count; \
    float* attrs; \
    T4AA600Vec_4AF060 member_ac; \
    T4AA600Vec_4AF060 member_c0; \
    char* diplomacy; \
    int stance_d8[9]; \
    int shared_fc[9]; \
    int mask_120; \
    int mask_124; \
    int mask_128; \
    int via_12c[9]; \
    int ally_all_150; \
    unsigned char b154; \
    unsigned char b155; \
    char pad_156[2]; \
    int field_158; \
    int field_15c; \
    int field_160; \
    void* map_164; \
    float view_x_168; \
    float view_y_16c; \
    short view_170; \
    short view_172; \
    float scroll_dx_174; \
    float scroll_dy_178; \
    float scroll_end_x_17c; \
    float scroll_end_y_180; \
    float scroll_start_x_184; \
    float scroll_start_y_188; \
    float scroll_time_18c; \
    float scroll_elapsed_190; \
    char pad_194[0x2d0 - 0x194]; \
    short type_count_2d0[750]; \
    short class_count_8ac[100]; \
    short type_count2_974[750]; \
    short class_count2_f50[100]; \
    short field_1018; \
    short field_101a; \
    short field_101c; \
    short field_101e; \
    int f1020; \
    int f1024; \
    char f1028;
MATCH_FUNC(0x5A5B50)
int TRIBE_Player::ViewY_5A5B50()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->y_3c;
    return view_172;
}
#undef C622368_VIEW_FIELDS

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
// 0x5A5B90 — summed attribute 0x25 (+0x94) of every other live player that
// is not mutually allied with this one.
MATCH_FUNC(0x5A5B90)
int TRIBE_Player::M_5A5B90()
{
    int total = 0;
#ifndef MATCHED_NATIVE
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (i != player_id && !world_8c->players_4c[i]->b_a2) {
            if (!this->IsSelf_4AAEE0(i)
                || !world_8c->players_4c[i]->IsSelf_4AAEE0(player_id))
                total += (int)world_8c->players_4c[i]->attrs[0x25];
        }
    }
#endif
    return total;
}
#undef P59E910

#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])
MATCH_FUNC(0x5A5C20)
void TRIBE_Player::M_5A5C20(int a1, int a2)
{
    if (view_1068)
        view_1068->obj_1658.Clear_55EB20(a1, a2);
}
#undef P59E910
