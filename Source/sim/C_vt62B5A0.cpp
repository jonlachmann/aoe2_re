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

MATCH_FUNC(0x580B20)
int T4ED280Bulk::Get_580B20(int unused)
{
    return *(int*)((char*)this + 0x3f8);
}

// 0x580B30 — look up a1 in the +0x564 table and, when its +0x04 key equals a2,
// add a3 to the record counter at +0x0c.
MATCH_FUNC(0x580B30)
void TB5View40E4::AddSN_580B30(int a1, int a2, int a3)
{
    TB5Rec40E4* r = FindSN_580920(a1);
    if (r != 0 && r->key_04 == a2)
        r->count_0c += a3;
}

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

// 0x59D800 — save: base (0x408650, folded empty) then six attributes.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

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
extern char g_662be0[];
typedef void (__cdecl* FnLog5A13A0_2)(void* m, const char* fmt);
typedef void (__cdecl* FnLog5A13A0_3)(void* m, const char* fmt, char* a);
typedef void (__cdecl* FnLog5A13A0_3i)(void* m, const char* fmt, int a);
typedef int (__cdecl* FnSpr5A13A0_3)(char* buf, const char* fmt, char* a);
typedef int (__cdecl* FnSpr5A13A0_4)(char* buf, const char* fmt, char* a, char* b);
extern void __cdecl log_411630(void* m, const char* fmt, ...);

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

inline T5A2800Entry* FindEntry5A2800(T5A2800Entry* arr, int cnt, int id)
{
    if (id >= 0 && id < cnt && arr[id].id_00 == id)
        return &arr[id];
    for (int i = 0; i < cnt; i++)
        if (arr[i].id_00 == id)
            return &arr[i];
    return 0;
}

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
extern char g_662be0[];

#include <math.h>

// 0x5A5340 — upgrade an object to its +0x1FA type (slot +0x5C); live
// objects (+0x3C > 0) then refresh (slot +0x74) the up to 25 objects 0x531D80
// lists and stamp +0x114 with the world time.
extern int g_75fbec[25];
