// scr_sed.cpp: TU180 of the original link order (0x505C60-0x51BB40), low confidence; name: placeholder.
// Classes: vt:0x626338 nv:0x507F10 nv:0x516600 nv:0x4A6040 nv:0x506290; debug name "scr_sed" (scenario editor screen)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4A6040.cpp, Source/ui/C_scr_game.cpp, Source/ui/C_scr_sed.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_scr_sed.cpp
#include "C_scr_sed.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/S4BD5E0.hpp"
#include "ui/C_cluster_4BD5A0.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_vt621F6C.hpp"
// S4BCE50: see ui/C_pnl_lst.hpp
#include "ui/S4BD400.hpp"
// S4BCEA0: see ui/C_pnl_lst.hpp
// S4BCE90: see ui/C_pnl_lst.hpp
#include "ui/S5C07A0.hpp"
class T516List { public: void SetColors_4BD710(int row, int a, int b, int c, int d); };
class T516Entry { public: char Check_5BFC40(); };
#include "ui/C_cluster_4BAE20.hpp"
#include "sim/C_vt627094.hpp"
#include <string.h>

extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
extern char g_662be0[];   // ""
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);   // calloc
extern "C" void __cdecl sub_5F90B0(void* p);                // free
extern "C" int __stdcall sub_4A2140(int id, char* buf, int len);  // display string fetch
#ifndef MATCHED_NATIVE
struct T5135Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T5135Find* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T5135Find* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
#endif

// World views used by the player/trigger helpers below (completing the
// engine-late/C_vt62D238.hpp forward declarations).
// Master object type (player +0x74 table / civ +0x1C table).
class TSedMaster {
public:
    virtual void s00();
    virtual void CopyFrom_04(TSedMaster* src);                  // +0x04
    virtual void s08(); virtual void s0c(); virtual void s10();
    virtual void s14(); virtual void s18(); virtual void s1c();
    virtual TSedMaster* Clone_20();                             // +0x20
    char type_4;                  // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x14 - 0x12];
    short field_14;               // +0x14
    char pad_16[0x18 - 0x16];
    int graphic_18;               // +0x18
    char pad_1c[0x56 - 0x1c];
    unsigned char field_56;       // +0x56
    char pad_57[0x1b1 - 0x57];
    unsigned char field_1b1;      // +0x1B1
};
typedef TSedMaster T516Unit;
struct TSedCiv { char pad_00[0x18]; short count_18; char pad_1a[2]; TSedMaster** masters_1c; char pad_20[8]; unsigned char style_28; };
struct TSedObjList { void* Find_49AA90(int id); char pad_00[4]; RGE_Static_Object** items_4; int count_8; };
// Unit picked on the editor map (+0x7EC/+0x80C/+0x814 slots, player +0x1A4/+0x1A8).
struct TSedObj { int pad_0; int id_4; char pad_08[0x38 - 8]; float x_38; float y_3c; };
class TSedAc { public: void Reset_4AF020(); char pad_00[4]; };
struct T516Rec { int id_0; int owner_4; char pad_08[0x14 - 8]; };
struct T516RecList { int count_0; char pad_04[0xc - 4]; T516Rec* recs_c; };
#include "engine-late/T5E5CF0Map.hpp"
struct TSedAttrs { char pad_00[0x18]; float age_18; };
#include "types/sim/T59C600Tech.h"   // folded: EJ_List552, T449290Tree, T514980Tech, T514Tech, Tech52DD40
// Player object (ui/C_vt622368.hpp; also what 0x41F840 returns) as the editor
// reads it: float view position at +0x168 (engine-late's T5E5CF0Player reads it as int).
class TSedPlayer {
public:
    void Research_59FB00(int tech);
    void Set_4ACA10(unsigned short x, unsigned short y);
    void SetPos_4ACA30(float x, float y, int force);
    void SetTab_4ACB40(unsigned char i);
    void ResetSelection_4AD530();
    void SelectAdd_4AD680(TSedObj* o, int a);
    void Show_4AD680(TSedObj* o, int a);   // = SelectAdd_4AD680 (second name keeps 0x517440's arms apart)
    void SelectClear_4AD800();
    void SelectRemove_4AD860(TSedObj* o);
    void M_4AE910();
    char pad_00[0x70]; int count_70; T516Unit** units_74; TSedObjList* objs_78;
    char pad_7c[0x9c - 0x7c]; int id_9c; char pad_a0;
    unsigned char style_a1; char pad_a2[0xa8 - 0xa2]; TSedAttrs* attrs_a8;
    TSedAc sub_ac; char pad_b0[0x155 - 0xb0]; unsigned char civ_155;
    char pad_156[0x168 - 0x156]; float x_168; float y_16c;
    char pad_170[0x1a4 - 0x170]; TSedObj* sel_1a4; TSedObj* sels_1a8[41]; int sel_count_24c;
    char pad_250[0x102c - 0x250]; T59C600Tech* tech_102c;
};
#include "sim/S5BFCC0.hpp"   // S5C05A0 / S5C06B0 / S5BFBB0 (trigger system views)

// 0x505C60 — the scenario editor screen ctor ("Scenario Editor Screen",
// vtable 0x626338; screen base ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0).
// Written as the ctor of an address-suffixed view over a local screen base
// (like 0x51E060): resets the editor state, loads scenario `name` (or a new
// map), creates the map view (+0x908), minimap (+0x90C), help text (+0x910)
// and the control panel (+0x914), builds the controls and selects the first
// tab of every page. A failure sets +0xDC. The map/minimap cross links go
// through inline setters (plain stores pick edx instead of ecx for the first).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
class B505C60 {                   // local view kept: real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void vslot_00(int a1);
    B505C60(char* name);          // 0x4B9B30
    ~B505C60();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetupShadowArea_4A2D50(int force);
    void SetCurrChild_4A1DD0(void* child);
    char pad_04[0x20 - 4];
    void* field_20;               // +0x20 draw area
    char pad_24[0xdc - 0x24];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class T505C60Map {                // map view (ctor 0x5C5330, 0x978 bytes)
public:
    T505C60Map();
    int M_5D2410(void* area, void* parent, int a3, int a4, int a5, int a6, int a7, int a8, char* border);
    void M_4A1E50(int a, int b);
    void SetE8_4A21B0(int a, int b);
    char pad_00[0xdc];
    int field_dc;
    char pad_e0[0x8b0 - 0xe0];
    void* field_8b0;              // +0x8B0 minimap
    char pad_8b4[0x978 - 0x8b4];
    void SetMini(void* m) { field_8b0 = m; }
};
class T505C60Mini {               // minimap (ctor 0x5C3170, 0x228 bytes)
public:
    T505C60Mini();
    int M_443B00(void* area, void* parent, int a3, int a4, int a5, int a6, int a7, int a8, int pal);
    void LoadMask_443B50(char* pic, int id);
    char pad_00[0xdc];
    int field_dc;
    char pad_e0[0x154 - 0xe0];
    T505C60Map* field_154;        // +0x154 map view
    char pad_158[0x228 - 0x158];
    void SetMap(T505C60Map* m) { field_154 = m; }
};
class T505C60Pnl {                // panel with Setup at slot +0x04
public:
    virtual void s00();
    virtual int Setup_04(void* area, void* parent, int a3, int a4, int a5, int a6, int a7);
    virtual void s08(); virtual void s0c(); virtual void s10();
    virtual void Show_14(int on);
};
class T505C60Help : public T505C60Pnl {   // help text (ctor 0x4B6890, 0x398 bytes)
public:
    T505C60Help(int a, int b, int c);
    void M_4B6C30(int a, int b, int c);
    char pad_04[0xdc - 4];
    int field_dc;
    char pad_e0[0x398 - 0xe0];
};
class T505C60Panel : public T505C60Pnl {  // control panel (ctor 0x4A0270, 0xf8 bytes)
public:
    T505C60Panel();
    char pad_04[0xdc - 4];
    int field_dc;
    char pad_e0[0xf8 - 0xe0];
};
struct T505C60Fonts { int a, b, c; };
class T505C60Game {
public:
    virtual void s00(); virtual void s04(); virtual void s08();
    virtual void SetMode_0c(int v);                   // +0x0C
    int M_409A10();
    T505C60Fonts* Font_41F6A0(int i);
    char pad_04[0x6c - 4];
    int field_6c;
    char pad_70[0x10a0 - 0x70];
    int field_10a0;
};
class T505C60Scn { public: void M_4CE380(char* name); int M_4CEDC0(int i); };
#include "ui/C_vt6213C0.hpp"   // folded: T505C60MapGen
class C_scr_sed_505C60 : public B505C60 {
public:
    virtual void vslot_00(int a1);
    C_scr_sed_505C60(char* name, int mode);
    void Zero_50DCA0();
    int Setup_513A90(char* name, int mode, int a3, int w, int h, int progress);
    void Setup_50E2C0();
    void M_513790();
    void Layout_511830();
    void M_506210();
    void M_509060(int mode, int show);
    void M_5091B0(int mode, int show);
    void M_509320(int i);
    void M_5093F0(int mode, int show);
    void PlayersTab_5099A0(short player, char save, char load);
    void M_509F50(short player, int v);
    void M_509F70(int v);
    void M_50A190(int a1, int on);
    void M_507F10(int tab);
    void M_50A060(short sel);
    int field_7e4;                // +0x7E4
    char pad_7e8[0x7ec - 0x7e8];
    void* field_7ec;              // +0x7EC
    void* field_7f0;              // +0x7F0
    char pad_7f4[0x804 - 0x7f4];
    int field_804;                // +0x804
    int field_808;                // +0x808
    void* field_80c;              // +0x80C
    int field_810;
    void* field_814;              // +0x814
    int field_818;
    int field_81c, field_820, field_824, field_828; // +0x81C
    int field_82c, field_830;     // +0x82C
    int field_834;                // +0x834
    int field_838[25];
    void* field_89c;              // +0x89C
    short field_8a0;
    short pad_8a2;
    int field_8a4, field_8a8, field_8ac, field_8b0;
    int field_8b4, field_8b8, field_8bc, field_8c0;   // +0x8B4
    int field_8c4, field_8c8, field_8cc, field_8d0;   // +0x8C4
    int field_8d4;
    int field_8d8;                // +0x8D8
    int field_8dc;                // +0x8DC
    int field_8e0;                // +0x8E0
    int field_8e4;                // +0x8E4
    int field_8e8;                // +0x8E8
    int field_8ec;
    int field_8f0;                // +0x8F0
    int field_8f4;                // +0x8F4
    short field_8f8;              // +0x8F8
    short field_8fa;
    int field_8fc;                // +0x8FC
    unsigned char field_900;      // +0x900
    unsigned char field_901;      // +0x901
    char pad_902[0x908 - 0x902];
    T505C60Map* field_908;        // +0x908
    T505C60Mini* field_90c;       // +0x90C
    T505C60Help* field_910;       // +0x910
    T505C60Panel* field_914;      // +0x914
    char pad_918[0xa2c - 0x918];
    TDropDownPanel* field_a2c;        // +0xA2C
    char pad_a30[0xad8 - 0xa30];
    void* field_ad8;              // +0xAD8
    char pad_adc[0xb24 - 0xadc];
    void* field_b24;              // +0xB24
    char pad_b28[0xeb4 - 0xb28];
    RGE_Game_World* field_eb4;      // +0xEB4
    unsigned field_eb8;           // +0xEB8
    unsigned field_ebc;           // +0xEBC
    unsigned field_ec0;           // +0xEC0
    unsigned field_ec4;           // +0xEC4
    int field_ec8;                // +0xEC8
    int field_ecc;                // +0xECC
    int field_ed0;                // +0xED0
};
#define G505C60 ((T505C60Game*)g_game_6645c4)
typedef int (__cdecl *Sprintf_505C60)(char* dst, const char* fmt, int v);
#undef G505C60
#endif

class Td507160 {
public:
    void Other_507160();
};

// 0x506210 — point the map view (+0x908) and the minimap (+0x90C) at the
// editor world and the current player.
class T506210Map {
public:
    void SetWorld_5D4000(struct T514World* w);
    void SetPlayer_5D40C0(T41F840Player* p);
};
class T506210Mini {
public:
    void SetWorld_443D90(struct T514World* w);
    void SetPlayer_4441C0(T41F840Player* p);
};

// Scenario object at the editor world's +0x6C.
#include "ui/S4CGetBulk.hpp"
#include "ui/C_cluster_4CED80.hpp"
#include "ui/C_cluster_4CED80.hpp"
class T514Scn {
public:
    int Age_5C1A40(int index);
    void Add3_5C1630(int player, int id);
    void Add2_5C1680(int player, int id);
    void Add1_5C16D0(int player, int id);
    void Clear3_5C1720(int player);
    void Clear2_5C1770(int player);
    void Clear1_5C17C0(int player);
    void Set_4CE570(int player, int civ);
    void SetName_4CE5B0(int player, char* name);
    void SetVal_4CE5F0(int player, int v);
    char* Name_4CED60(int player);
    int Val_4CED70(int player);   // 0x4CED70 player name string id (0x51A2E0)
    void Set_4CF740(char* text, int i);
    void Set_4CF870(int v, int i);
    char* Text_4CFA00(int i);
    int Val_4CFA60(int i);
    void SetFlag_5C1590(int a);
    void M_5C1810(int a, int b);
    void M_5C1830(int player, int age);
    void Refresh_5C1C30(int a);         // 0x5C1C30 refresh before saving
    int Players_4CF690();         // 0x4CF690 (< 1: message 0x2742)
    int Players_4CF6C0();         // 0x4CF6C0 (< 1: message 0x2743)
    char* Name_4CE680();          // 0x4CE680 file name
    int Flag_5C1390();            // victory getters used by 0x50D960
    void SetFlag_5C1360(int v);   // victory setters used by 0x50D710
    void SetMode_5C13A0(int v);
    void SetScore_5C13D0(int v);
    void SetTime_5C13F0(int v);
    void SetVal_5C15D0(int v);
    void SetVal_5C15F0(int v);
    int Mode_5C13C0();
    int Score_5C13E0();
    int Time_5C1400();
    int Flag_5C19D0();
    int Val_5C19E0();
    int Val_5C19F0();
    int M_5C1A30(int a);          // 0x5C1A30
    char* M_4CE6A0();             // 0x4CE6A0..0x4CE6D0 the four file-name strings
    char* M_4CE6B0();
    char* M_4CE6C0();
    char* M_4CE6D0();
    void SetName156c_4CE3C0(int v);         // 0x4CE3C0..0x4CE480 their setters
    void SetName164c_4CE400(int v);
    void SetName172c_4CE440(int v);
    void SetName180c_4CE480(int v);
    char pad_00[0x61f0];
    int view_x_61f0;              // +0x61F0
    int view_y_61f4;              // +0x61F4
};
// Player object slot +0x114 (place a found unit).
class TSedPlV {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
    virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc(); virtual void vd0(); virtual void vd4();
    virtual void vd8(); virtual void vdc(); virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110();
    virtual void Place_114(void* o, int a, int b, int c);     // +0x114
};
// The +0xB24 object slot +0xEC.
class TSedB24V {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
    virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc(); virtual void vd0(); virtual void vd4();
    virtual void vd8(); virtual void vdc(); virtual void ve0(); virtual void ve4(); virtual void ve8();
    virtual void Add_ec(void* o);                              // +0xEC
};
// Editor world views: map generator (+0x34), trigger list (+0x298).
struct T514World;
class TSedMap {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual void Gen_2c(int w, int h, char* name, int seed);       // +0x2C
    void Gen_47C210(TSedPlayer* p, T514World* w, int type, int cw, int ch);
    void SetArea_47F3F0(int x0, int y0, int x1, int y1);
    char GetSize_47F770(int* w, int* h);
    void Rotate_47F7A0(int dir);
    void Flip_47F9F0(int dir);
};
class TSedTrig {
public:
    TSedTrig* Cond_5BF570(int i);
    TSedTrig* Cond_5BF6B0(int i);
    TSedTrig* Eff_5BF830(int i);
    TSedTrig* Eff_5BF970(int i);
    void Reset_5BDBD0();
    void Reset_5BE880();
    void SetType_5BE8D0(int v);
    int Get_47D9F0();
    int Get_48F970();
    int Count_460650();
    void Name_5BFBB0(char** out);  // 0x5BFBB0 trigger name
    char Used_5BEB10(int i, int* f); // 0x5BEB10 field i used by this type
    void Desc_5BFBD0(char** desc, int* num); // trigger getters used by 0x516600
    char State_5BFBC0();
    int Objective_5BFBF0();
    char Loop_5BFC00();
    void Set_5BDBF0(int i, int v);   // 0x5BDBF0 set field i
    void SetE_5BE8E0(int i, int v);  // effect setters used by 0x518C20
    void SetPoint_5BE940(int x, int y);
    void SetArea_5BE970(int x0, int y0, int x1, int y1);
    void SetText_5BE9B0(char* text, int n);
    char Text_5BEBB0(char** text, int* num);   // 0x5BEBB0 effect text (0x51A2E0, 0x517440)
    char Sound_5BEBE0(char** name, int* id);   // 0x5BEBE0 effect sound (0x517440)
    void Units_5BEC10(int** ids, int* n);      // 0x5BEC10 effect unit ids (0x517440)
    void Point_5BEB40(int* x, int* y);         // 0x5BEB40 (0x517440)
    void Area_5BEB70(int* x0, int* y0, int* x1, int* y1);   // 0x5BEB70 (0x517440)
    void SetDesc_5BFB30(char* text, int n);    // 0x5BFB30 trigger description (0x51A2E0)
    void SetName_5BE9F0(char* name, int n);
    void ClearUnits_5BEA30();
    void AddUnit_5BEA60(int id);
    int Effs_5BF820();             // 0x5BF820 effect count
};
class TSedTrigList { public: TSedTrig* Get_5C06B0(int i); void Del_5C06D0(int i); int Count_5C05A0(); };
struct T514World { char pad_00[0x34]; TSedMap* map_34; char pad_38[0x48 - 0x38]; short player_count_48; char pad_4a[2]; class TSedPlayer** players_4c; short entry_count_50; char pad_52[0x6c - 0x52]; T514Scn* scn_6c;
                   char pad_70[0x298 - 0x70]; TSedTrigList* trig_298; };

// Control helpers used by 0x50E2C0 (bodies elsewhere): radio grouping and
// state text of buttons (0x4AF400/0x4AF720), bulk int setter (0x48A850),
// panel mode (0x4A1E50), text panel colours (0x4BB9E0), and the
// panel_ez text creator 0x4A4570 (returns the slot +0x128 result).
#include "ui/C_cluster_4AF360.hpp"
class S4AF720 { public: int SetTextId_4AF720_4AF720(short state, int text); };          // ui/C_pnl_pic.cpp
#include "ui/C_mouseptr.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/C_pnl_txt.hpp"
class S4A4570 {
public:
    int M_4A4570(TPanel* parent, void* out, int text, int x, int y, int w,
                 int h, int font, int a9, int a10, int a11);
};
// 0x970-byte panel built from the unit button shapes (vtable 0x626E04,
// ctor 0x523A40 over the 0x5A7420 base).
class T523A40Panel : public TPanel {
public:
    T523A40Panel(TDrawArea* area, TPanel* parent, int c0, int c1, int c2,
                 TShape* shape, TShape** icons, int a8);
    void Set_523AD0(T516Unit* unit, TSedPlayer* p);
    char pad_f8[0x970 - 0xf8];
};

// 0x506290..0x507100 — control factories: create one control on `parent`
// into *out through the panel_ez creators, set it up (mode 1, hidden);
// 0 on failure.
class T506290Ez {
public:
    int M_4A4570(TPanel* parent, void* out, int text, int x, int y, int w,
                 int h, int font, int a9, int a10, int a11);
    int M_4A4830(TPanel* parent, void* out, const char* text, int x, int y,
                 int w, int h, int font, int a9, int a10, int a11);
    int M_4A4CE0(TPanel* parent, void* out, const char* text, int max,
                 int a5, int x, int y, int w, int h, int font, int a11,
                 int a12, int a13);
    int CreateList_4A5230(TPanel* parent, void* out, int x, int y, int w, int h,
                 int font);
    int CreateButton_4A3DE0(TPanel* parent, void* out, const char* text,
                            int text2, int x, int y, int w, int h, int style,
                            int font, int id);
};
class T506290Ctl : public TPanel {
public:
    void M_4A1E50(int a1, short a2);
    void SetText_4AF510_4AF510(int a1, int text2);
    void SetBevel_4AF930(int n, int c0, int c1, int c2, int c3, int c4, int c5);
    void Clear_4BD5E0();
};

// 0x5064B0 — drop-down factory: create the drop-down `out` (width by which
// control it is), set it up (mode 1, hidden, cleared) and fill its items:
// map types, sizes, AI files (ai\*.ai), cinematics (*.avi), bitmaps, colours,
// civilisations, numbers 1..256, ...; then select its default.
#include "sim/C_cluster_58F260.hpp"
extern "C" char* __cdecl sub_6087FE(int v, char* buf, int radix); // _itoa
typedef int (__cdecl *Sed5064Sprintf)(char* dst, const char* fmt, char* a, char* b);
#define SEDTECH ((C_cluster_58F260*)((TRIBE_World*)g_game_6645c4->world_41C)->obj_1f4)
// WIP: same size (3140 of 3143 B); 2 diffs, both tail-merge/rotation: (1) the
// original cross-jumps the two c08 FillFiles calls (c08[3] arm = 5 pushes +
// jmp into the c08[0..2] block's `mov edx,[esi]; mov ecx,edi; push edx; call`);
// SP5 hoists the *o load in each arm and never merges them (tried: inline
// helper, volatile load, nested if/else, goto-to-end; vc6sp3 same). (2) from
// there the e3c loop keeps the tech table in eax (orig: world eax, table ecx,
// table reloaded in the body) and the ddc/de4 compares rotate eax/edx.
// `goto both_978` reproduces the original's inline 978||a20 body (a plain ||
// put it after the last arm).
// WIP: 107 instructions differ (was 115; permute: comm swap &field_de4 == out). Left: tail-merge/rotation differences.
// big-WIP 2026-12-17 (no change, 107): pickwhatif: one rr pick fewer before the e3c
// loop's world load (@52-1) gives 11, so the c08 tail merge and the e3c registers are
// one phase problem: the original's c08[3] arm makes no *o pick of its own (it jumps
// into the c08[0..2] block's `mov edx,[esi]`). A path temp, an `oo = *o` local and an
// array-index path spelling all gave 107.
static inline TRIBE_World* W5064B0() { return (TRIBE_World*)g_game_6645c4->world_41C; }
#undef SEDTECH

// Control view used by slot_49: the panel_ez control methods the editor
// calls on its buttons, labels, edit boxes, drop-downs and lists.
class TSedCtl : public TPanel {
public:
    virtual void SetState_F4(int v);          // +0xF4 (pnl_btn)
    virtual void SetTextId_F8(int id);        // +0xF8 (label)
    virtual void SetText_FC(char* t, int a);  // +0xFC (text)
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69(); virtual void s70();
    virtual char* Text_11C(int i);            // +0x11C (list)
    char* Get_4A2060();
    void SetRect_5D40F0(int x0, int y0, int x1, int y1);
    int GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int sort);
    void SetCurrChild_4A1DD0(int a);
    void SetE8_4A21B0(int id, int a);
    void SetTextId_4AF720_4AF720(short state, int id);
    void SelectRadio_4AF870();
    void SetDisabled_4AF980(int disabled);
    int Get_4AF9F0();
    int Type_4AFA00();
    void ForceCancel_4B0E70();
    int M_4B2710();
    void SelectByValue_4B2810(int v);
    int M_4B29F0();
    char* GetSelectedText_4B2A50();
    int M_4B2A90();
    int M_4B2AB0(int a);
    int M_4B2A30(char* text);
    void Set_4B3160(char* t);
    int SetCapacity_4B36D0(int max);    // 0x4B36D0 edit length
    char* Get_4B32E0();
    void SetInt_4B67D0(int a);
    int M_4B67E0();
    int M_4BCE40();
    int GetCurLine_4BCE60();
    void SetCurLine_4BCEB0(short v);
    void Add_4BCF90(char* t, int v, int a);
    void RemoveLine_4BD310(int a);
    int M_4BD3E0();
    int M_4BD5A0();
    int M_4BD5B0(int i);
    void Clear_4BD5E0();
};
#define SEDCTL(p) ((TSedCtl*)(p))
// Game object fields read here (app/C_vt61DF78.hpp pads).
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
class T51BB40Dlg { public: T51BB40Dlg(); char pad_00[0x800]; };   // "Scenario Editor Open" (ctor 0x51BB40)
#include "globals.hpp"
extern "C" int __cdecl sub_5FD067(const char* s);                // atoi
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const void* rect, int erase);
extern int __cdecl sub_5FCA45();                                  // rand
#endif

// 0x507160 — scenario editor screen destructor: drop the save/menu dialogs
// by name, release every child control (0x4A2120), free the record table,
// delete the unit panel (+0xB40) and the button shapes, tell the editor
// world (+0xEB4 slot +0xCC) and run the screen base dtor 0x4B9B50.
// Address-suffixed dtor view over a local vptr-carrying base (like 0x4D0AF0).
class B507160 {                   // local view kept: real screen-base dtor (0x4B9B50) for the EH frame
public:
    virtual void vslot_00(int a1);
    ~B507160();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x904 - 4];
};
class T507160Obj { public: virtual ~T507160Obj(); };
class C_scr_sed_507160 : public B507160 {
public:
    virtual void vslot_00(int a1);
    ~C_scr_sed_507160();
    TShape* field_904;      // +0x904 cursor shape
    void* field_908;              // +0x908
    void* field_90c;              // +0x90C
    void* field_910;              // +0x910
    void* field_914;              // +0x914
    void* field_918[10];          // +0x918
    void* field_940;              // +0x940
    void* field_944;              // +0x944
    void* field_948[3];           // +0x948
    void* field_954;              // +0x954
    void* field_958;              // +0x958
    void* field_95c;              // +0x95C
    void* field_960;              // +0x960
    void* field_964;              // +0x964
    void* field_968;              // +0x968
    void* field_96c;              // +0x96C
    void* field_970;              // +0x970
    void* field_974;              // +0x974
    void* field_978;              // +0x978
    void* field_97c;              // +0x97C
    void* field_980;              // +0x980
    void* field_984;              // +0x984
    void* field_988;              // +0x988
    void* field_98c;              // +0x98C
    void* field_990;              // +0x990
    void* field_994;              // +0x994
    void* field_998[5];           // +0x998
    void* field_9ac;              // +0x9AC
    void* field_9b0;              // +0x9B0
    void* field_9b4;              // +0x9B4
    void* field_9b8;              // +0x9B8
    void* field_9bc;              // +0x9BC
    void* field_9c0;              // +0x9C0
    void* field_9c4[5];           // +0x9C4
    void* field_9d8;              // +0x9D8
    void* field_9dc;              // +0x9DC
    void* field_9e0;              // +0x9E0
    void* field_9e4;              // +0x9E4
    void* field_9e8;              // +0x9E8
    void* field_9ec;              // +0x9EC
    void* field_9f0;              // +0x9F0
    void* field_9f4;              // +0x9F4
    void* field_9f8;              // +0x9F8
    void* field_9fc;              // +0x9FC
    void* field_a00;              // +0xA00
    void* field_a04;              // +0xA04
    void* field_a08;              // +0xA08
    void* field_a0c;              // +0xA0C
    void* field_a10;              // +0xA10
    void* field_a14;              // +0xA14
    void* field_a18;              // +0xA18
    void* field_a1c;              // +0xA1C
    void* field_a20;              // +0xA20
    void* field_a24;              // +0xA24
    void* field_a28;              // +0xA28
    void* field_a2c;              // +0xA2C
    void* field_a30;              // +0xA30
    char pad_a34[0xa38 - 0xa34];
    void* field_a38[4];           // +0xA38
    char pad_a48[0xa54 - 0xa48];
    void* field_a54[4];           // +0xA54
    void* field_a64[3];           // +0xA64
    void* field_a70;              // +0xA70
    void* field_a74;              // +0xA74
    void* field_a78[2];           // +0xA78
    void* field_a80;              // +0xA80
    void* field_a84[2];           // +0xA84
    void* field_a8c;              // +0xA8C
    void* field_a90;              // +0xA90
    void* field_a94;              // +0xA94
    void* field_a98;              // +0xA98
    void* field_a9c;              // +0xA9C
    void* field_aa0;              // +0xAA0
    void* field_aa4;              // +0xAA4
    void* field_aa8[5];           // +0xAA8
    void* field_abc;              // +0xABC
    void* field_ac0;              // +0xAC0
    void* field_ac4;              // +0xAC4
    void* field_ac8;              // +0xAC8
    void* field_acc;              // +0xACC
    void* field_ad0;              // +0xAD0
    void* field_ad4;              // +0xAD4
    TSedRec* field_ad8;           // +0xAD8
    void* field_adc;              // +0xADC
    void* field_ae0;              // +0xAE0
    void* field_ae4;              // +0xAE4
    void* field_ae8;              // +0xAE8
    void* field_aec;              // +0xAEC
    void* field_af0[9];           // +0xAF0
    void* field_b14[4];           // +0xB14
    void* field_b24;              // +0xB24
    TShape* field_b28;      // +0xB28
    TShape* field_b2c[5];   // +0xB2C
    T507160Obj* field_b40;        // +0xB40
    short field_b44;              // +0xB44
    char pad_b46[0xb48 - 0xb46];
    void* field_b48;              // +0xB48
    void* field_b4c;              // +0xB4C
    void* field_b50;              // +0xB50
    void* field_b54[2];           // +0xB54
    void* field_b5c;              // +0xB5C
    void* field_b60;              // +0xB60
    void* field_b64;              // +0xB64
    void* field_b68;              // +0xB68
    void* field_b6c;              // +0xB6C
    void* field_b70;              // +0xB70
    void* field_b74;              // +0xB74
    void* field_b78;              // +0xB78
    void* field_b7c;              // +0xB7C
    void* field_b80;              // +0xB80
    void* field_b84;              // +0xB84
    void* field_b88;              // +0xB88
    void* field_b8c;              // +0xB8C
    void* field_b90;              // +0xB90
    void* field_b94;              // +0xB94
    void* field_b98;              // +0xB98
    void* field_b9c[5];           // +0xB9C
    void* field_bb0;              // +0xBB0
    void* field_bb4;              // +0xBB4
    void* field_bb8;              // +0xBB8
    void* field_bbc;              // +0xBBC
    void* field_bc0;              // +0xBC0
    void* field_bc4[5];           // +0xBC4
    void* field_bd8[5];           // +0xBD8
    void* field_bec;              // +0xBEC
    void* field_bf0;              // +0xBF0
    int field_bf4;                // +0xBF4
    void* field_bf8[3];           // +0xBF8
    void* field_c04;              // +0xC04
    void* field_c08[4];           // +0xC08
    void* field_c18;              // +0xC18
    void* field_c1c;              // +0xC1C
    void* field_c20;              // +0xC20
    void* field_c24;              // +0xC24
    void* field_c28;              // +0xC28
    void* field_c2c[3];           // +0xC2C
    void* field_c38[3];           // +0xC38
    void* field_c44;              // +0xC44
    void* field_c48;              // +0xC48
    void* field_c4c;              // +0xC4C
    void* field_c50;              // +0xC50
    void* field_c54;              // +0xC54
    void* field_c58;              // +0xC58
    void* field_c5c;              // +0xC5C
    void* field_c60;              // +0xC60
    void* field_c64;              // +0xC64
    void* field_c68;              // +0xC68
    void* field_c6c;              // +0xC6C
    void* field_c70;              // +0xC70
    void* field_c74;              // +0xC74
    char pad_c78[0xc98 - 0xc78];
    void* field_c98[8];           // +0xC98
    void* field_cb8;              // +0xCB8
    void* field_cbc;              // +0xCBC
    void* field_cc0;              // +0xCC0
    void* field_cc4;              // +0xCC4
    void* field_cc8;              // +0xCC8
    void* field_ccc[8][3];        // +0xCCC
    void* field_d2c[8];           // +0xD2C
    void* field_d4c;              // +0xD4C
    void* field_d50;              // +0xD50
    void* field_d54;              // +0xD54
    void* field_d58;              // +0xD58
    void* field_d5c;              // +0xD5C
    void* field_d60;              // +0xD60
    void* field_d64;              // +0xD64
    void* field_d68;              // +0xD68
    void* field_d6c;              // +0xD6C
    void* field_d70;              // +0xD70
    void* field_d74;              // +0xD74
    void* field_d78;              // +0xD78
    void* field_d7c;              // +0xD7C
    void* field_d80;              // +0xD80
    void* field_d84;              // +0xD84
    void* field_d88;              // +0xD88
    void* field_d8c;              // +0xD8C
    void* field_d90;              // +0xD90
    void* field_d94;              // +0xD94
    void* field_d98;              // +0xD98
    void* field_d9c;              // +0xD9C
    void* field_da0;              // +0xDA0
    void* field_da4;              // +0xDA4
    void* field_da8;              // +0xDA8
    void* field_dac;              // +0xDAC
    void* field_db0[2];           // +0xDB0
    void* field_db8;              // +0xDB8
    void* field_dbc[2];           // +0xDBC
    void* field_dc4;              // +0xDC4
    void* field_dc8;              // +0xDC8
    void* field_dcc;              // +0xDCC
    void* field_dd0[2];           // +0xDD0
    void* field_dd8;              // +0xDD8
    void* field_ddc;              // +0xDDC
    void* field_de0;              // +0xDE0
    void* field_de4;              // +0xDE4
    void* field_de8;              // +0xDE8
    void* field_dec;              // +0xDEC
    void* field_df0;              // +0xDF0
    void* field_df4;              // +0xDF4
    void* field_df8;              // +0xDF8
    void* field_dfc;              // +0xDFC
    void* field_e00;              // +0xE00
    void* field_e04;              // +0xE04
    void* field_e08;              // +0xE08
    void* field_e0c;              // +0xE0C
    void* field_e10;              // +0xE10
    void* field_e14;              // +0xE14
    void* field_e18;              // +0xE18
    void* field_e1c;              // +0xE1C
    void* field_e20;              // +0xE20
    void* field_e24;              // +0xE24
    void* field_e28;              // +0xE28
    void* field_e2c;              // +0xE2C
    void* field_e30;              // +0xE30
    void* field_e34;              // +0xE34
    void* field_e38;              // +0xE38
    void* field_e3c;              // +0xE3C
    void* field_e40;              // +0xE40
    void* field_e44;              // +0xE44
    void* field_e48;              // +0xE48
    void* field_e4c;              // +0xE4C
    void* field_e50;              // +0xE50
    void* field_e54;              // +0xE54
    void* field_e58;              // +0xE58
    void* field_e5c;              // +0xE5C
    void* field_e60;              // +0xE60
    void* field_e64;              // +0xE64
    void* field_e68;              // +0xE68
    void* field_e6c;              // +0xE6C
    void* field_e70;              // +0xE70
    void* field_e74;              // +0xE74
    void* field_e78;              // +0xE78
    void* field_e7c;              // +0xE7C
    void* field_e80;              // +0xE80
    void* field_e84;              // +0xE84
    void* field_e88;              // +0xE88
    void* field_e8c;              // +0xE8C
    void* field_e90;              // +0xE90
    void* field_e94;              // +0xE94
    void* field_e98;              // +0xE98
    void* field_e9c;              // +0xE9C
    void* field_ea0;              // +0xEA0
    void* field_ea4;              // +0xEA4
    void* field_ea8;              // +0xEA8
    void* field_eac;              // +0xEAC
    void* field_eb0;              // +0xEB0
    RGE_Game_World* field_eb4;      // +0xEB4
};

// 0x507F10 — switch the editor tab: pass 0 hides the controls of the current
// tab (+0x8D8) and stores its state, pass 1 shows the controls of `tab`
// (0xB = keep the current one) and loads them; then remember the tab,
// highlight its button, re-lay out and redraw.
// WIP (~14 diff lines, all cases transcribed): the original reloads `tab`
// into eax in the loop latch (before the `jl`), ours at the loop top; in
// case 9 the original keeps &field_c08[0] in ebx for the whole case (loop-1
// counter spilled to [esp+0x10], c08[0] read as [ebx]), ours uses ebx as the
// counter and [ebp+0xc08]. Tried for/do/while, arm orders, a pointer local,
// permute.py (5 rounds).
// close2 (2026-12-17): ralog shows our &c08 CSE as a low-priority temp (prio
// 40, two webs, the [0] reads not part of it); `*field_c08`, `(&c08[0])[i]`,
// `TDropDownPanel** dd = field_c08` (dd propagated back, 22), `(*dd)` reads: no
// hit. Latch: `pass <= 1` (20), `!= 2` (15), short/char pass, a `t = tab`
// copy for the tail, show-before-cur: 14..41.
class T507F10Self {              // local view kept: 0x509F70 is passed the short player index here (owner decl takes int)
public:
    void M_509F70(short player);
    void M_4378C0();              // folded empty body
};
typedef int (__cdecl *SedSprintf0)(char* dst, const char* fmt);
typedef int (__cdecl *SedSprintf1)(char* dst, const char* fmt, int v);

// 0x509000 — pick the editor cursor: a gate-type (0x50, id 0x1B) object
// selected in the current player's +0x74 table gets cursor 0x15, else the
// game's default cursor (+0x1E0) as mode 8.
struct T509000Obj {
    char pad_00[4];
    unsigned char type_4;         // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16
};
struct T509000Player {
    char pad_00[0x74];
    T509000Obj** objs_74;         // +0x74
};

// 0x5099A0 — switch the players tab to player `player` (1..8): with `save`,
// store the old player's controls (resources, name, string id, civ, colour,
// age, AI file) into the scenario first; with `load` == 1, show the new
// player's values in the controls.
class T5099A0Scn {
public:
    void SetRes0_5C1550(int p, int v);
    void SetRes1_5C1530(int p, int v);
    void SetRes2_5C1570(int p, int v);
    void SetRes3_5C1510(int p, int v);
    int Res0_5C1990(int p);
    int Res1_5C1970(int p);
    int Res2_5C19B0(int p);
    int Res3_5C1950(int p);
    void SetName_4CE5B0(int p, char* name);
    void SetVal_4CE5F0(int p, int v);
    void SetCiv_4CE550(int p, int v);
    void SetColor_4CE570(int p, int v);
    void SetAge_5C1830(int p, int age);
    void SetAiMode_4CE4C0(int p, int mode);
    void SetAi_4CE4E0(int p, char* name, int a);
    char* Name_4CED60(int p);
    int Val_4CED70(int p);
    int Civ_4CED80(int p);
    int Color_4CEDA0(int p);
    int Age_5C1A40(int p);
    char* Ai_4CEAF0(int p, int a);
    char AiMode_4CEAE0(int p);
};
#include "ui/C_vt622368.hpp"   // folded: T5099A0Pl, T50A060Player, T50DB40Player
class T5099A0Tab { public: int M_4ACB60(); };
typedef int (__cdecl *Sprintf1_5099A0)(char* dst, const char* fmt, int v);
typedef int (__cdecl *Sprintf0_5099A0)(char* dst, const char* fmt);
#define SCN5099A0 ((T5099A0Scn*)world_eb4->scn_6c)
#define PL5099A0 ((RGE_Player*)world_eb4->players_4c[player_sel_8f8])
#undef SCN5099A0
#undef PL5099A0

// 0x509F50 — forward (player, v) to the scenario's 0x4CE590 setter.
class T509F50Scn {
public:
    void M_4CE590(int player, int v);
};

// 0x509F70 — switch the edited player: keep the view position (+0x168..)
// of the old current player, make `player` current (game slot +0x14), give
// it that view, point the map views at it, select it in +0xAA4 and rebuild
// the unit list.
class T509F70Player {
public:
    char pad_00[0x168];
    float x_168;                  // +0x168
    float y_16c;                  // +0x16C
    short a_170;                  // +0x170
    short b_172;                  // +0x172
    void SetPos_4ACA30(float x, float y, int force);
    void Set_4ACA10(short a, short b);
};

// 0x50A060 — pick unit record `sel` of the +0xAD8 table as the brush unit
// (game +0x424) with a random frame (+0x426) of its master's frame count;
// -1 clears it. Selects the line in +0xAD0.
// Wave 10 (40 -> 36): a named field pointer `pp` at symbol id 8 (four pads)
// fixes both record SIB orders ([esi+eax]); reading the tail record into `r`
// before g fixes the tail store order (left: r in si, original cx).
// WIP: the master pointer
// stays in ecx with a `mov edx,ecx` copy (ralog: our master CSE temp takes eax
// because u dies there, prio 38, no preference); rand()*n movsx temp eax vs
// ours edx follows from it. Wave 5: `m = u->master_18` after the test plus
// `u->master_18->frames_60 == 1` gives the in-memory +0x60 compare (55 -> 45
// diff lines). Tried (sel + tbl), tbl[sel], n * rand(), m assigned in the
// condition, no m at all, permute.py (6x60, no gain).
#include "ui/C_vt621200.hpp"   // folded: T50A060Master
struct T50A060Unit { char pad_00[0x18]; RGE_Master_Static_Object* master_18; };

extern unsigned (__cdecl *g_61C3C8)();   // timeGetTime

// 0x50A2A0 — mouse move: show the help string of the active child under the
// cursor (editor screen children first, then the +0x914 panel's) in +0x910.
class T50A2A0Panel : public TPanel {
public:
    int GetId_4A21A0();
};
class T50A2A0Txt : public TPanel {
public:
    void M_4B6C60(int a, char* text, int c, int d, int e, int f, int g, int h, int i, int j);
};

// 0x50A3E0 — key handler (slot +0x58): ignored while a panel slot is open
// or with Alt; Ctrl+letter switches tabs (M..R, A toggles the game mode
// 0/3, B cycles g_772208, X/Y/Z run the editor-only tools); digits pick the
// player / list row of the current tab, Tab focuses +0xA54, Esc resets the view.
extern int g_772208;

// 0x50A8A0 — child notify of the editor screen (vtable +0xC4): map-view picks
// (codes 0x10, 0x11, 0x19, 0x1A, 0), the tab buttons, then the controls of the
// current tab (+0x8D8 switch), then the Quit/Open/New save dialogs.
// WIP: 1911 instructions differ (was 2688; ~464 after masking relocs, was
// ~1355). Fixed: the code-0 map-pick test reads app +0x1E0, not +0x1DC
// (logic bug), and strcpy is inline (local #pragma intrinsic).
// Remaining: (1) return layout - the original puts the exit right after the
// code-0x10 path, every `return 1` jumps to that path's `mov eax,1` and the
// trailing `return 0`s jump up to the top `xor eax,eax`; VC6 here keeps the
// last return-0 copy falling into the exit at the end, so dupB copies
// `mov eax,1; jmp exit` back into every site (tried goto ret0/ret1 labels,
// if(who){...} wrapper, the 0x10 body moved to the end behind a goto, a
// trailing `return 0` after the NewSaveDialog block, the cjrev C2 tree);
// (2) case 3: the a98/a54 edit-box loop and the `sel ? sel-1 : 8` arms are
// laid out of line in the original; pick-area (e0c/e14) tails the original
// keeps apart are cross-jumped here; (3) stack slots of the block-local
// temps (original s18/s1c/s24/s28 shared by different temps); (4) case 1
// size in ebx (ours edi), state-5 loop bound `mov ecx,[+0x24c]; test ecx,ecx`.
#pragma intrinsic(strcpy)
// WIP: 464 instructions differ (was 491; permute: field ptr fp1=&SEDPL->sel_1a4 kept for gain, decl reorder c/n, swapped pick_area_820 and pick_x_82c stores). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 510/511 = codegen: per-callee counts differ only by cross-jumps (Set_4ACA10 3/4: the five SetPos+Set tails share one copy in the original, two in ours; 0x4BD3E0 18/17 and v+0x10 20/21: tail sharing of the d78/d7c/d80 arms) plus the EH operator delete after new T51BB40Dlg (original: no EH state)
static inline T514World* W50A8A0() { return (T514World*)g_game_6645c4->world_41C; }
// wave 3 2026-12-21 (blk 421 -> 368): the world read through an inline accessor W50A8A0() (as the
// later W5xxxxx bodies) at six of the seven sites; the first trig_298->Get_5C06B0(n) stays direct
// (all seven: 386; 2^7 scan).
// wave 5 2026-12-21 (blk 368 -> 356): view_y_61f4 in the SetPos call and the first Set_523AD0 player id
// through inline accessors (accx sweep: singly 361 / 363; view_x too: 367).
static inline int AcVY_50A8A0(T514World* w) { return w->scn_6c->view_y_61f4; }
static inline int AcID_50A8A0(TSedPlayer* p) { return p->id_9c; }

// 0x50D610 — reset the current player's view state (0x4AD800, 0x4ADF40).
class T50D610Player {
public:
    void SelectClear_4AD800();
    void Reset_4ADF40();
};

// 0x50D640 — open the 0x824-byte dialog (ctor 0x44D1B0 on this screen);
// one that failed to build (+0xDC) is deleted again: returns 0, else 1.
class T50D640Dlg {
public:
    T50D640Dlg(TRIBE_Screen_Sed* parent);    // 0x44D1B0
    virtual void Delete_00(int flags);
    char pad_04[0xdc - 4];
    int field_dc;                     // +0xDC error
    char pad_e0[0x824 - 0xe0];
};

// 0x50DB40 — store player's diplomacy row (ally / neutral / enemy toggles
// -> 0/1/3) and the allied-victory check into the scenario and the player.
class T50DB40Scn {
public:
    void SetDip_5C14A0(int player, int other, int state);
    int GetDip_5C14E0(int player, int other);
    void SetAllied_5C1610(int player, int v);
    int GetAllied_5C1A20(int player);
};

// 0x513970 / 0x513A00 — check / toggle button factories (0x4A4010 /
// 0x4A4270, font 1): mode 1, hidden, bevel colours when enabled.
class T513970Ez {
public:
    int M_4A4010(TPanel* parent, void* out, int x, int y, int w, int h,
                 int font, int id);
    int CreateShapeButton_4A4270(TPanel* parent, void* out, int x, int y, int w, int h,
                 int font, int id);
};

// 0x513A90 — (re)build the editor's world: create it if missing, fill the
// 0x8D0-byte setup block (8 players, default names 0x2865.., cycling civs)
// for world slot +0xEC, then set every player's civ/age (from the scenario
// object when `load`, else keep the civ at Dark Age) and re-seat the
// player-count drop-down.
struct TSedSetup {
    char names_0[9][0x41];
    unsigned char flags_249[9];
    unsigned char civs_252[9];
    char pad_25b;
    short ids_25c[9];
    char pad_26e[2];
    int index_270[9];
    short count_294;
    short pad_296;
    int load_298;
    short* ptr_29c;
    short pad_2a0;
    short w_2a2;
    short h_2a4;
    short f_2a6;
    char pad_2a8[0x3b0 - 0x2a8];
    short f_3b0;
    char pad_3b2[0x8d0 - 0x3b2];
};
struct TSedMusic { char pad_00[5]; char busy_5; };

// 0x513DB0 — "open scenario": with unsaved changes ask through the
// "OpenSaveDialog", else build the open dialog (0x800 bytes, ctor 0x51BB40)
// and show "Scenario Editor Open".
class T513DB0Open {
public:
    T513DB0Open();                // 0x51BB40
    char pad_00[0x800];
};

// 0x513EE0 — save the scenario under its name (a nameless one goes to
// "Save As" 0x514140), optionally closing the scenario menu first; then by
// `mode`: 1 reopen the editor, 2 the "Scenario Editor Open" screen, 3 load.
#ifndef MATCHED_NATIVE
class T513EE0Open {               // local view kept: real ctor (0x51BB40) for the new-expression EH state
public:
    T513EE0Open();                // 0x51BB40 (TRIBE_Screen_Edit_Scenario)
    char pad_00[0x800];
};
typedef int (__cdecl *Sprintf1_513EE0)(char* dst, const char* fmt, int a);
class T513EE0Game { public: int M_409A10(); };

// 0x514140 — "Save As": check the scenario like 0x513EE0, then open the
// save screen (0x504EB0, scenario mode 2) and close the scenario menu.
class T514140Save {               // local view kept: real ctor (0x504EB0) for the new-expression EH state
public:
    T514140Save(int kind, char* name, int mode, int a4);   // 0x504EB0 (TRIBE_Screen_Save_Game)
    char pad_00[0xa18];
};
#endif

// 0x514260 — the scenario file name; an empty one becomes "default%d.scn".
class T514260Game {
public:
    int M_409A10();
};
class T514260Scn {
public:
    char* Name_4CE680();
    void SetName_4CE380(char* name);
};
#ifndef MATCHED_NATIVE
typedef int (__cdecl *Sprintf1_514260)(char* dst, const char* fmt, int a);
#endif

// 0x5142F0 — save the scenario as "default%d.scn" (the game counter) and
// return its "default%d" name in the shared 0x740698 buffer; 0 on failure.
#ifndef MATCHED_NATIVE
extern char g_740698[];
#endif

// 0x514980 — fill the +0xC58 (available) and +0xC50 (disabled) lists of
// the units tab for `kind` (1: buildings, 2: units, 3: techs) from the
// player's +0x16C0 tables and the scenario's per-player disabled ids of
// player `player`; 0 without the player's tables.
struct T514980Rec1 { int id; char pad_04[0x88 - 4]; };
struct T514980Rec2 { int id; char pad_04[0x7c - 4]; };
struct T514980Rec3 { int id; char pad_04[0x84 - 4]; };
struct T514980Lists {
    char pad_00[8];
    unsigned char count_8; char pad_09[3]; T514980Rec1* recs_c;
    unsigned char count_10; char pad_11[3]; T514980Rec2* recs_14;
    unsigned char count_18; char pad_19[3]; T514980Rec3* recs_1c;
};
struct T514980Pl { char pad_00[0x74]; void** units_74; char pad_78[0x155 - 0x78]; unsigned char civ_155;
                   char pad_156[0x102c - 0x156]; T59C600Tech* tech_102c; char pad_1030[0x16c0 - 0x1030];
                   T514980Lists* lists_16c0; };
struct T514980Master { char pad_00[8]; char* name_8; short str_c; };
struct T514980Civ { char pad_00[0x1c]; T514980Master** masters_1c; };
class T514980Scn {
public:
    int Disabled3_5C1850(int player, int i);
    int Disabled2_5C1890(int player, int i);
    int Disabled1_5C18D0(int player, int i);
    char pad_00[0x5230];
    int count3_5230[(0x59f0 - 0x5230) / 4];
    int count2_59f0[(0x61b0 - 0x59f0) / 4];
    int count1_61b0[8];
};
#define PL514980 ((T514980Pl*)g_game_6645c4->CurrentPlayer_41F840())
#define SCN514980 ((T514980Scn*)world_eb4->scn_6c)
#undef PL514980
#undef SCN514980

// 0x515120 — refill the +0xAE0 list from the +0xB24 entry table: each row is
// the entry's string-table name (falling back to its own name) with its value.
struct TSed515Info { char pad_00[8]; char* name_8; short id_c; };
struct TSed515Entry { int pad_0; int value_4; TSed515Info* info_8; };
struct TSed515List { TSed515Entry** items_0; int count_4; };
struct TSed515120 { char pad_00[0x24]; TSed515List* list_24; };

// 0x5152D0 — rebuild the +0xAD8 record table for the current player
// (0x5154F0 counts, 0x515780 fills; row 0 is the "none" entry) and load
// its names into the +0xAD0 list, selecting the row whose id is the app's
// +0x424.
class TSed5152List : public TPanel {
public:
    virtual void SetRows_F4(char** rows, short count);   // +0xF4
};

// 0x515780 — fill recs[1..n) with the player's master object types listed
// by the record filter `mode` (the twin of the 0x5154F0 count): each record
// gets the type index and its display name (string table id at +0xC, else
// the +0x8 name); then sort all n records by name. Mode 2 tests the editor's
// own +0xAD8 table for the empty name (as the original does).
#include "ui/C_vt6234C8.hpp"
struct T515780Master { char pad_00[8]; char* name_8; short str_c; };
extern "C" void __cdecl sub_5FF9BF(void* base, unsigned int n, unsigned int size,
                                   int (__cdecl* cmp)(const void*, const void*));   // qsort
#define PL515780 ((TSedPlayer*)p)
#define UNIT515780 ((T515780Master*)PL515780->units_74[i])
#define FILL515780()                                                        \
    r = &recs[n];                                                           \
    r->id_64 = (short)i;                                                    \
    r->name[0] = 0;                                                         \
    if (UNIT515780->str_c > 0)                                              \
        g_game_6645c4->GetMessage_01C(2, UNIT515780->str_c, r->name, 100);        \
    if (!r->name[0])                                                        \
        strcpy(r->name, UNIT515780->name_8);                                \
    n++;
#undef FILL515780
#undef UNIT515780
#undef PL515780

// 0x5162E0 — refill the +0xD4C list with the world's +0x298 entries
// (coloured by 0x5BFC40), keep the old scroll window when `sel` is still
// inside it, and hand the selected row's value to 0x516600.
// The +0x298 reload after the null check comes from an inline world getter
// (like W518110); `vis - 1` is a named local defined after the first Set call,
// and slot_08(2) is written in both arms (VC6 merges them; one copy after the
// if/else leaves the round-robin one pick short).
static inline T514World* W5162E0() { return (T514World*)g_game_6645c4->world_41C; }

// 0x516600 — show trigger t in the editor: clear the line controls
// (0x516920), activate the trigger controls and fill name, description,
// its number, the order value and the state/objective/loop toggles.
static inline T514World* W516600() { return (T514World*)g_game_6645c4->world_41C; }

// 0x516DB0 / 0x516E20 — show trigger c's condition (effect) b in the editor
// controls and select a in the +0xDDC (+0xDE4) drop-down; 0 without the
// trigger list or the trigger.
static inline T514World* W516DB0() { return (T514World*)g_game_6645c4->world_41C; }

// 0x516EA0 — show condition c in the condition editor controls: for each of
// its 16 fields that the condition type uses (0x5BEB10), show the field's
// label and control and load the value; a complete area is then marked on
// the map (+0x908). Twin of 0x517440.
#ifndef MATCHED_NATIVE
static inline RGE_Game_World* W516EA0() { return g_game_6645c4->world_41C; }
#endif

// 0x517440 — show effect e in the effect editor controls: for each of its 23
// fields that the effect type uses (0x5BEB10), show the field's label and
// control and load the value (drop-down selection, edit text, unit pick, map
// point/area); a complete point or area is then marked on the map (+0x908).
// Type 6 calls 0x4AD680 by a second name (Show_4AD680): SP5 otherwise merges
// the identical type-6/type-7 arms, which the original keeps apart.
// The default-type unit loop takes `units++, field_834++` in the for increment
// (as statements in the body, field_834 lands in edi instead of edx).
#ifndef MATCHED_NATIVE
static inline RGE_Game_World* W517440() { return g_game_6645c4->world_41C; }
#define SEDW517440 W517440()
#undef SEDW517440
#endif

// 0x518110 — add a trigger named "<Trigger> <n>" (string 0x29EF); returns
// its index, -1 without the trigger list.
class T518110Trig {
public:
    void SetName_5BFAF0(char* name);
    void SetByte_5BFB10(int v);
    void SetInt_5BFB20(int v);
    void SetText_5BFB30(char* text, int v);
    void SetState_5BFB50(int v);
    void SetByte_5BFBA0(int v);
};
class T518110Trigs {
public:
    T518110Trig* Add_5C05B0();
    int Count_5C05A0();
    T518110Trig* Get_5C06B0(int i);
};
static inline T514World* W518110() { return (T514World*)g_game_6645c4->world_41C; }
#ifndef MATCHED_NATIVE
typedef int (__cdecl *Sprintf2_518110)(char* dst, const char* fmt, char* a, char* b);

// 0x5181C0 — refill the +0xD6C list with trigger t's conditions (0x29F4)
// and effects (0x29F5), coloured by whether each is complete; then select
// the line of value v (kind 2: a condition, kind 1: an effect), keep it in
// view and show it in the editor controls. 0 without the trigger.
class T5181C0List : public TPanel {
public:
    char pad_f8[0x100 - 0xf8];
    short bot_100;
    short top_102;
    void Clear_4BD5E0();
    int AppendLineId_4BCFE0(int text, int v);
    void SetCurLine_4BCEB0(short v);
    void Add_4BCF90(char* t, int v, int a);
    void SetColors_4BD710(int row, int a, int b, int c, int d);
    int GetVisibleLines_4BCE50();
    int M_4BCE40();
    int FindValue_4BD400(int value);
    int M_4BD5B0(int index);
    void M_4BCEA0(unsigned short v);
    void M_4BCE90(unsigned short v);
    int M_4BD3E0();
};
class T5181C0Item {
public:
    char Valid_5BDC20(void* w, int a, int b, int c);
    char Valid_5BEC70(void* w, int a, int b, int c, int d, int e);
    int Get_48F970();
};
class T5181C0Trig {
public:
    int Count_460650();
    int Count_5BF820();
    int* Conds_4A2060();
    int* Effs_5BFA50();
    T5181C0Item* Cond_5BF6B0(int i);
    T5181C0Item* Eff_5BF970(int i);
};
class T5181C0Trigs { public: T5181C0Trig* Get_5C06B0(int i); };
#define L5181C0 ((T5181C0List*)list_d6c)
#undef L5181C0

#endif

// 0x518730 — delete line sel (condition or effect) of trigger t and refresh
// the +0xD6C list around it; 0 on a bad trigger/line.
// (was WIP) the original pushes the `sel > 0 ? sel - 1 : 0` / `sel > nc ? sel - 1
// : nc` index in each arm (dec ebx; push ebx | push 0) before loading +0xD6C;
// ours computes it into eax (lea/xor). if/else with two calls is not merged;
// that variant also swaps this/tr (esi/edi). Wave 5: `sel - 1` arms, an
// if/else assignment before one call, permute.py (4x60): no gain.
// W7-6 fix: one lookup call per arm assigned to `k` (`k = ctl->M_4BD5B0(--sel)`
// / `(0)`); VC6 cross-jumps the two calls, leaving `dec ebx; push ebx | push 0`.
class T518730Trig {
public:
    int Count_460650();           // condition count
    int Count_5BF820();           // effect count
    unsigned char DelCond_5BF6D0(int i);
    unsigned char DelEff_5BF990(int i);
    int MoveCond_5BF790(int from, int to);
    int MoveEff_5BFA60(int from, int to);
};
class T518730Trigs {
public:
    int Count_5C05A0();
    T518730Trig* Get_5C06B0(int i);
};

// 0x519720 / 0x5197D0 — move the selected trigger up (down) one place and
// refresh the trigger controls; 0 without the trigger list or on failure.
class T519720Trigs {
public:
    int Count_5C05A0();
    int Move_5C07B0(int from, int to);
};
static inline T514World* W519720() { return (T514World*)g_game_6645c4->world_41C; }

// 0x5199A0 — record-filter mode (1..4, see 0x5154F0) of the current player's
// live master object type `id`; 1 when it isn't found, 0 without a player.
// WIP: only the last 14 bytes differ. The original's last test (type 0x46, id
// 0x11D/0x2B0) has its own `mode = 3` copy (`mov ebx,3 ... mov eax,ebx`); a
// `return mode;` in that arm keeps it apart (every else-if/nested/goto/do-while/
// switch spelling with `break` merges the two 3s under SP5) but VC6 then
// constant-propagates it to `mov eax,3`. Tried goto to a second `return mode`,
// a void inline + outer return, `mode + 0`, dead stores.
static inline int Mode5199A0(TSedPlayer* p, int id, int& mode)
{
    for (int i = 0; i < p->count_70; i++)
    {
        TSedMaster* m = p->units_74[i];
        if (m && m->field_56 != 1 && m->id_10 == id)
        {
            m = p->units_74[i];
            if (m->type_4 == 0x46 && m->field_1b1 == 0)
            {
                if (m->id_10 != 0x11d && m->id_10 != 0x11f && m->id_10 != 0x120 &&
                    m->id_10 != 0x121 && m->id_10 != 0x122 && m->id_10 != 0x124 &&
                    m->id_10 != 0x126 && m->id_10 != 0x127 && m->id_10 != 0x128 &&
                    m->id_10 != 0x129 && m->id_10 != 0x12a && m->id_10 != 0x2b0)
                    mode = 1;
            }
            else if (m->type_4 == 0x50)
            {
                if (m->id_10 == 0x14b || m->id_10 == 0x2a)
                    mode = 1;
                else if (m->id_10 == 0x2aa || m->id_10 == 0x2da || m->id_10 == 0x2ab ||
                         m->id_10 == 0x2d9)
                    mode = 4;
                else if (m->id_10 == 0x1bd || m->id_10 == 0x28f || m->id_10 == 0x2b8 ||
                         m->id_10 == 0x2b2 || m->id_10 == 0x2ac || m->id_10 == 0x2ad ||
                         m->id_10 == 0x270 || m->id_10 == 0x272 || m->id_10 == 0x271)
                    mode = 3;
                else
                    mode = 2;
            }
            else if (m->type_4 == 0x46 && m->field_1b1 == 1)
                mode = 4;
            else if (m->type_4 != 0x46)
                mode = 3;
            else if (m->id_10 == 0x11d || m->id_10 == 0x2b0)
            {
                mode = 3;
                return mode;
            }
            else
                mode = 1;
            break;
        }
    }
    return mode;
}

// 0x519B40 — debug dump: write "<scenario>.txt" (default "trigger_text.txt")
// listing every trigger and, for its chat / instruction effects, whether the
// effect is valid, the player culture, the string table id / message and the
// sound id / file. 0 without triggers or when the file can't be opened.
extern void* __cdecl sub_5FCE01(const char* name, const char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                                 // fclose
extern int __cdecl sub_5FD58E(void* f, const char* fmt, ...);          // fprintf
extern "C" char* __cdecl sub_5FED10(char* d, const char* s, unsigned n);       // strncat
extern "C" char* __cdecl sub_5FEE50(const char* s, int c);                     // strrchr
class T519B40Eff {
public:
    int Get_48F970();
    char Valid_5BEC70(void* w, int a, int b, int c, int d, int e);
    char Used_5BEB10(int i, int* f);
    char Text_5BEBB0(char** text, int* num);
    char Sound_5BEBE0(char** name, int* id);
};
class T519B40Trig {
public:
    void Name_5BFBB0(char** out);
    int Count_460650();
    int Effs_5BF820();
    void* Cond_5BF6B0(int i);
    T519B40Eff* Eff_5BF970(int i);
};
class T519B40Trigs { public: int Count_5C05A0(); T519B40Trig* Get_5C06B0(int i); };
typedef int (__cdecl *Sprintf0_519B40)(char* dst, const char* fmt);
typedef int (__cdecl *Sprintf1_519B40)(char* dst, const char* fmt, int a);
typedef int (__cdecl *SprintfS_519B40)(char* dst, const char* fmt, char* a);
typedef int (__cdecl *SprintfIS_519B40)(char* dst, const char* fmt, int a, char* b);
typedef int (__cdecl *SprintfSS_519B40)(char* dst, const char* fmt, char* a, char* b);
typedef int (__cdecl *Fprintf_519B40)(void* f, const char* text);
static inline T514World* W519B40() { return (T514World*)g_game_6645c4->world_41C; }
#define TRIGS519B40 ((T519B40Trigs*)W519B40()->trig_298)
#undef TRIGS519B40

extern void* __cdecl Open_5FCE01(const char* name, const char* mode);  // = sub_5FCE01 (second name keeps the arms apart)
typedef int (__cdecl *Sprintf51A120)(char* dst, const char* fmt, int n, char* name);
typedef int (__cdecl *Sprintf51A120b)(char* dst, const char* fmt);
typedef int (__cdecl *Fprintf51A120)(void* f, const char* text);

// 0x51A2E0 — export the open campaign scenario's strings: map the scenario
// file name (Wallace_scn1..Mongols_scn6) to its string-id base, write
// "StrTbl_<name>.txt" with the player names, the five scenario texts and every
// trigger description / effect text as `id "text"` lines (quotes and newlines
// escaped), assign each its string id, then refresh the player/text edit
// boxes. 0 when the name is unknown or the file can't be opened.
// WIP (full size, 114 normalised diff lines): (1) SP5 merges the two inline
// `return 0` epilogues (empty name at +0x29, fopen failure at +0x8CF; the
// unknown-name test jumps to the second) into one block at the end, shifting
// everything by 9 bytes; goto/label variants, plain returns, a label inside
// the fopen-fail `if` (batch 44) don't help; no call in the tails, so the
// callee-alias trick doesn't apply. (2) From the trigger loop's Get_5C06B0 call (orig +0x12CE) to the end
// the scratch-register round-robin is one step off (orig eax/eax/ecx, ours
// ecx/edx/ecx), source order of the trigger part otherwise verified.
extern "C" int __cdecl sub_5FF7F0(const char* a, const char* b, unsigned n);   // strncmp
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n);       // strncpy
typedef int (__cdecl *Sprintf51A2E0)(char* dst, const char* fmt, char* a);
typedef int (__cdecl *Fprintf51A2E0a)(void* f, const char* fmt);
typedef int (__cdecl *Fprintf51A2E0b)(void* f, const char* fmt, char* a);
typedef int (__cdecl *Fprintf51A2E0d)(void* f, const char* fmt, int a);
typedef int (__cdecl *Fprintf51A2E0c)(void* f, const char* fmt, int id, char* s);

#define SED_ESCAPE()                                                     \
        out[0] = 0;                                                      \
        len = strlen(buf);                                               \
        for (j = 0, o = 0; j < len && o < 0x401; j++)                    \
        {                                                                \
            char* s = &buf[j];                                           \
            if (sub_5FF7F0(s, "\n", 1))                                  \
            {                                                            \
                sub_5FED10(out, s, 1);                                   \
                o++;                                                     \
            }                                                            \
            if (!sub_5FF7F0(s, "\"", 1) && o < 0x400)                    \
            {                                                            \
                sub_5FED10(out, "\"", 1);                                \
                o++;                                                     \
            }                                                            \
            if (!sub_5FF7F0(s, "\n", 1) && o < 0x3ff)                    \
            {                                                            \
                sub_5FED10(out, "\\", 1);                                \
                sub_5FED10(out, "n", 1);                                 \
                o += 2;                                                  \
            }                                                            \
        }

#undef G505C60
#undef SEDTECH
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef SCN5099A0
#undef PL5099A0
#undef PL514980
#undef SCN514980
#undef PL515780
#undef UNIT515780
#undef FILL515780
#undef SEDW517440
#undef L5181C0
#undef TRIGS519B40
#undef SED_ESCAPE
#pragma intrinsic(strcpy)

// ---- from Source/ui/C_cluster_4A6040.cpp
#include "C_cluster_4A6040.hpp"

// ---- from Source/ui/C_scr_game.cpp
#include "C_scr_game.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "C_pnl_lst.hpp"
#include "sim/C_vt62AAE0.hpp"

extern int g_74067C;          // close-request latch (WM_CLOSE seen once)

// 0x4DA4B0 — a panel's rect changed: when the focused panel of the 0x66EA48
// panel system overlaps it (either rect has an edge inside or spanning the
// other on both axes), forward to the focused panel's slot +0x20.
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class SGOvPanel_4DA4B0 {
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void Redraw_20(int a);
    char pad_04[0x24 - 4];
    TRect rect_24;      // +0x24
};

// 0x4DA4A0 — thiscall forwarder to 0x4A08C0.
#include "ui/C_scr_game_views.hpp"   // T4A08C0 / T4364F0

// 0x4DC7B0 — thiscall forwarder to 0x4364F0 with two stacked arguments.

#ifndef MATCHED_NATIVE
#include <stdio.h>
#include <string.h>
extern char g_vt_624914;
extern unsigned g_740674;
extern int g_740678;
extern int g_740680;
extern unsigned char g_6645d8;

class G4D70Pnl {                  // panels / buttons built by the game screen
public:
    virtual void s00();
    virtual int Setup_04(int area, G4D70Pnl* parent, int a3, int a4, int a5, int a6, int a7);
    virtual void s08(); virtual void s0c(); virtual void s10();
    virtual void Show_14(int on);

    void SetTextColors_4AF800(int a, int b, int c);
    void M_4B0EA0(int a);
    void Set_4AF4B0(short index, int a, int b);
    void SetTextId_5A5D90(int id);
    void SetE8_4A21B0(int a, int b);
    void SetInt_5AED50(int v);
    void M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6);
    void Set_4AF930(int a, int b, int c, int d, int e, int f, int g);
    void Set_5A6790();
    void SetShape_4AF4D0(short index, int value, short flag);
    void SetRadioGroup_4AF400(int* group, short n);
    void SelectRadio_4AF870();
    void M_4B6C30(int a, int b, int c);
    void SetTextColors_4BBA80(int color, int shadow);
    void SetBackground_4BBAC0(int a, int b);
    void SetBackgroundShape_4BBAE0(char* name, int id);
    void SetFont_4BB990(int* a1, int a2, int a3);
    void SetAlign_4BB9E0(int a1, int a2);
    int M_4BA310(int a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11, int a12, int a13, int a14, int a15, int a16);
    void M_4A1E50(int a1, short a2);
    void SetMultiState_4AF490(short v);
    void Refresh_5AC630();
    void SetPlayer_5AC660(int kind, int id);
    void M_4BBA40(int v);
    int Setup_5D2410(int a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, char* a9);
    void SetTable_5D4000(void* t);
    void SetWorld_5D40C0(void* p);
    int Setup_443B00(int a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
    void SetWorld_443D90(void* w);
    void     SetPlayer_4441C0(void* p);

    char pad_04[0xdc - 4];
    int f_dc;                     // +0xDC creation error
};
class G4D70Msg : public G4D70Pnl {                                             // 0x4B6890
public:
    G4D70Msg(int a1, int a2, int a3);
    char pad_e0[0x390 - 0xe0];
    G4D70Msg* f_390;              // +0x390 radio partners
    G4D70Msg* f_394;              // +0x394
};
class G4D70View : public G4D70Pnl {                                            // 0x5C5330
public:
    G4D70View();
    char pad_e0[0x364 - 0xe0];
    G4D70Msg* f_364;              // +0x364
    char pad_368[0x978 - 0x368];
};
class G4D70Map : public G4D70Pnl {                                             // 0x5C3170
public:
    G4D70Map();
    char pad_e0[0x154 - 0xe0];
    G4D70View* f_154;             // +0x154
    char pad_158[0x228 - 0x158];
};
class G4D70P68 : public G4D70Pnl {                                             // 0x5A68A0
public:
    G4D70P68(int a1, void* a2, int a3, void* a4);
    char pad_e0[0x194 - 0xe0];
};
class G4D70P74 : public G4D70Pnl {                                             // 0x5A7420
public:
    G4D70P74(int a1, void* a2, int a3, int a4, int a5, TShape* a6, TShape* a7,
             TShape** a8, void* a9);
    char pad_e0[0x968 - 0xe0];
};
class G4D70Btn : public G4D70Pnl {                                             // 0x5A5C50
public:
    G4D70Btn(int a1, void* a2, int a3, int a4, int a5, int a6, TShape* a7);
    char pad_e0[0x2e4 - 0xe0];
    unsigned char f_2e4;          // +0x2E4
    char pad_2e5[0x2e8 - 0x2e5];
    int f_2e8;                    // +0x2E8
    char pad_2ec[0x624 - 0x2ec];
};
class G4D70Tim : public G4D70Pnl {                                             // 0x5AC2E0
public:
    G4D70Tim(int a1, G4D70Pnl* a2);
    char pad_e0[0x178 - 0xe0];
};
class G4D70Txt : public G4D70Pnl {                                             // 0x4B9F70
public:
    G4D70Txt();
    char pad_e0[0x1a8 - 0xe0];
};
class G4D70Unit : public G4D70Pnl {                                            // 0x4CC540
public:
    G4D70Unit(int a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
              int a10, void* a11, G4D70Pnl* a12, G4D70Pnl* a13);
    char pad_e0[0x124 - 0xe0];
};
class G4D70Drop : public G4D70Pnl {                                            // 0x4A4ED0 result
public:
    char pad_e0[0x100 - 0xe0];
    G4D70Pnl* f_100;              // +0x100 its list
};
class G4D70Snd { public: int AddId_524690(int id, int a2, int a3, int a4, int a5, int a6, int a7); };
#include "engine-late/C_vt62D238.hpp"   // folded: G4D70World, SGGame_4E43A0
struct G4D70Player { char pad_00[0x9c]; int f_9c; };

class A4D70 {                     // the game object g_game_6645c4 as seen here
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual char* GetString_20(int id);
    void* Entry_41F6A0(int index);
    int Sound_41F6E0(int i);
    G4D70Player* CurrentPlayer_41F840();
    void Set9D0_421B60(unsigned char v);
    char pad_04[0x24 - 4];
    char* f_24;                   // +0x24
    char pad_28[0x6c - 0x28];
    int f_6c;                     // +0x6C
    char pad_70[0x41c - 0x70];
    RGE_Game_World* f_41c;            // +0x41C
    char pad_420[0x914 - 0x420];
    int f_914;                    // +0x914
    char pad_918[0xb48 - 0x918];
    int f_b48;                    // +0xB48
    char pad_b4c[0x10a0 - 0xb4c];
    int f_10a0;                   // +0x10A0
    char pad_10a4[0x1c8c - 0x10a4];
    int f_1c8c;                   // +0x1C8C
};

class TScr4D70 {
public:
    TScr4D70(char* name);         // 0x4B9B30
    ~TScr4D70();                  // 0x4B9B50

    int M_4B9B60(int a1, char* a2, int a3, int a4);
    int M_4A4830(G4D70Pnl* parent, G4D70Pnl** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4570(void* parent, G4D70Pnl** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4ED0(void* parent, G4D70Pnl** out, int a3, int a4, int a5, int a6, int a7,
                 int a8, int a9);
    void SetCurrChild_4A1DD0(G4D70Pnl* p);

    char pad_00[0x14];
    int f_14;                     // +0x14 width
    int f_18;                     // +0x18 height
    char pad_1c[0x20 - 0x1c];
    int f_20;                     // +0x20 draw area
    char pad_24[0xdc - 0x24];
    int f_dc;                     // +0xDC error flag
    char pad_e0[0x328 - 0xe0];
    unsigned char f_328[6];       // +0x328 button colours
    char pad_32e[0x45c - 0x32e];
    int f_45c;                    // +0x45C
    char pad_460[0x470 - 0x460];
    char f_470;                   // +0x470
    char pad_471[0x7e4 - 0x471];
};

class C_scr_game_4D70C0 : public TScr4D70 {
public:
    C_scr_game_4D70C0();

    void HistoryReset_4E7C60(int mode);
    int SetButton_4DFDB0(G4D70Pnl* btn, int a2, int type, int a4, char* text, int id);
    void Layout_4E45C0(int show, int width, int height);
    int M_4DA600(int w, int h);
    void SetPlayer_4DF230(int unused, int id);
    void FillScores_4E0110();
    void SetPanelMode_4E84C0(int a);
    void M_4E8570();

    int f_7e4;
    int f_7e8;
    int f_7ec;
    int f_7f0[5];
    int f_804[5];
    char pad_818[0x82c - 0x818];
    int f_82c;
    char pad_830[0x1008 - 0x830];
    TShape* f_1008;
    TShape* f_100c;
    TShape* f_1010;
    TShape* f_1014;
    TShape* f_1018;
    TShape* f_101c;
    TShape* f_1020;
    TShape* f_1024;
    TShape* f_1028[5];
    char pad_103c[0x1040 - 0x103c];
    TShape* f_1040;
    TShape* f_1044;
    TShape* f_1048;
    TShape* f_104c;
    TShape* f_1050;
    TShape* f_1054;
    TShape* f_1058;
    TShape* f_105c;
    TShape* f_1060;
    G4D70View* f_1064;
    G4D70Map* f_1068;
    G4D70Pnl* f_106c;
    G4D70Pnl* f_1070;
    G4D70Btn* f_1074[29];
    G4D70Btn* f_10e8;
    G4D70Btn* f_10ec;
    G4D70Btn* f_10f0;
    G4D70Btn* f_10f4;
    G4D70Btn* f_10f8;
    G4D70Btn* f_10fc;
    G4D70Btn* f_1100;
    G4D70Btn* f_1104;
    int f_1108;
    TShape* f_110c;
    int f_1110;
    char pad_1114[0x1118 - 0x1114];
    G4D70Pnl* f_1118;
    G4D70Pnl* f_111c;
    G4D70Pnl* f_1120;
    G4D70Pnl* f_1124;
    G4D70Msg* f_1128;
    char pad_112c[0x1130 - 0x112c];
    G4D70Pnl* f_1130;
    G4D70Pnl* f_1134;
    G4D70Tim* f_1138;
    G4D70Tim* f_113c[10];
    G4D70Msg* f_1164;
    G4D70Msg* f_1168;
    G4D70Msg* f_116c;
    G4D70Msg* f_1170;
    G4D70Msg* f_1174;
    G4D70Msg* f_1178;
    G4D70Msg* f_117c[8];
    int f_119c;
    G4D70Pnl* f_11a0;
    G4D70Txt* f_11a4;
    G4D70Pnl* f_11a8;
    G4D70Txt* f_11ac;
    G4D70Msg* f_11b0[15];
    char pad_11ec[0x11f4 - 0x11ec];
    G4D70Msg* f_11f4[3];
    RGE_Game_World* f_1200;
    int f_1204;
    unsigned long f_1208;
    int f_120c;
    unsigned long f_1210;
    int f_1214;
    char pad_1218[0x121c - 0x1218];
    int f_121c;
    int f_1220;
    int f_1224;
    int f_1228;
    short f_122c;
    short f_122e;
    short f_1230;
    short f_1232;
    short f_1234;
    char pad_1236[0x12c8 - 0x1236];
    int f_12c8;
    unsigned long f_12cc;
    int f_12d0;
    int f_12d4;
    int f_12d8;
    int f_12dc;
    int f_12e0;
    int f_12e4;
    int f_12e8;
    int f_12ec;
    int f_12f0;
    int f_12f4;
    int f_12f8;
    int f_12fc;
    int f_1300;
    int f_1304;
    char f_1308[0x400];
    int f_1708;
    int f_170c;
    int f_1710;
    int f_1714;
    int f_1718;
    int f_171c;
    int f_1720;
    unsigned long f_1724;
    int f_1728;
    unsigned long f_172c;
    int f_1730;
    int f_1734;
    int f_1738;
    int f_173c;
    int f_1740;
    int f_1744;
    int f_1748;
    int f_174c;
    int f_1750;
    int f_1754;
    int f_1758;
    int f_175c;
    char f_1760;
    char pad_1761[0x1794 - 0x1761];
    int f_1794;
    int f_1798;
    unsigned long f_179c;
    int f_17a0;
    int f_17a4;
    int f_17a8;
    int f_17ac;
    int f_17b0;
    int f_17b4;
    char f_17b8;
    char pad_17b9[0x17bc - 0x17b9];
    int f_17bc;
    int f_17c0;
    int f_17c4;
    int f_17c8;
    int f_17cc;
    int f_17d0;
    int f_17d4;
    int f_17d8;
    int f_17dc;
    int f_17e0;
    char f_17e4;
    char pad_17e5[0x17e8 - 0x17e5];
    int f_17e8;
    int f_17ec;
    int f_17f0;
    int f_17f4;
    char f_17f8;
    char f_17f9;
    char f_17fa;
    char pad_17fb[0x17fc - 0x17fb];
    int f_17fc;
    unsigned long f_1800;
    int f_1804;
    int f_1808;
    unsigned char f_180c;
    unsigned char f_180d;
    unsigned char f_180e;
    char pad_180f[0x1814 - 0x180f];
    int f_1814;
    int f_1818;
};

#define APP4D70 ((A4D70*)g_game_6645c4)
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())

#pragma intrinsic(memset)
#endif

class Td4d9b10 {
public:
    void Other_4d9b10();
};

// 0x4D9B10 — game screen destructor: stop the +0x1200 world sound (0x740680),
// destroy the config dialog, release the end sound (+0x17AC), delete the
// interface shapes (+0x1008..+0x1060), free the record lists (+0x121C..+0x1228),
// delete the child panels (slot 0, flag 1), release the button panels through
// 0x4A2120, then the screen base dtor 0x4B9B50. Address-suffixed dtor view
// like 0x4D0AF0 (local view kept: real screen-base dtor for the EH frame).
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_520720.hpp"
class Pnl_4D9B10 {
public:
    virtual ~Pnl_4D9B10();
};
class B4D9B10 {
public:
    virtual void vslot_00(int a1);
    ~B4D9B10();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x1008 - 4];
};
class C_scr_game_4D9B10 : public B4D9B10 {
public:
    virtual void vslot_00(int a1);
    ~C_scr_game_4D9B10();
    TShape* shape_1008[8];  // +0x1008..+0x1024
    TShape* shape_1028[6];  // +0x1028 ([1..4] owned)
    TShape* shape_1040[9];  // +0x1040..+0x1060
    Pnl_4D9B10* view_1064;        // +0x1064
    Pnl_4D9B10* map_1068;         // +0x1068
    Pnl_4D9B10* pnl_106c;         // +0x106C
    Pnl_4D9B10* pnl_1070;         // +0x1070
    Pnl_4D9B10* btn_1074[29];     // +0x1074
    void* pnl_10e8;               // +0x10E8
    void* pnl_10ec;
    void* pnl_10f0;
    void* pnl_10f4;
    void* pnl_10f8;
    void* pnl_10fc;
    void* pnl_1100;
    void* pnl_1104;
    void* pnl_1108;               // +0x1108
    TShape* shape_110c;     // +0x110C
    char pad_1110[0x1118 - 0x1110];
    void* pnl_1118;               // +0x1118
    void* pnl_111c;
    void* pnl_1120;
    void* pnl_1124;
    Pnl_4D9B10* pnl_1128;         // +0x1128
    char pad_112c[0x1130 - 0x112c];
    Pnl_4D9B10* pnl_1130;         // +0x1130
    Pnl_4D9B10* pnl_1134;
    Pnl_4D9B10* pnl_1138;
    Pnl_4D9B10* pnl_113c[10];     // +0x113C
    Pnl_4D9B10* pnl_1164;
    Pnl_4D9B10* pnl_1168;
    Pnl_4D9B10* pnl_116c;
    Pnl_4D9B10* pnl_1170;
    Pnl_4D9B10* pnl_1174;
    Pnl_4D9B10* pnl_1178;
    Pnl_4D9B10* chat_117c[8];     // +0x117C
    int chat_n_119c;
    Pnl_4D9B10* ovl_11a0;         // +0x11A0
    Pnl_4D9B10* pnl_11a4;
    Pnl_4D9B10* pnl_11a8;
    Pnl_4D9B10* pnl_11ac;
    Pnl_4D9B10* rows_11b0[15];    // +0x11B0
    char pad_11ec[0x11f4 - 0x11ec];
    Pnl_4D9B10* pnl_11f4[3];      // +0x11F4
    SGGame* game_1200;                // +0x1200
    char pad_1204[0x121c - 0x1204];
    void* rec_121c;               // +0x121C
    void* rec_1220;
    void* rec_1224;
    void* rec_1228;
    char pad_122c[0x17ac - 0x122c];
    C_cluster_520720* sound_17ac;     // +0x17AC
};
#endif

// 0x4DB890 - per-frame game-screen tick (called from the app idle tick
// 0x5BB2D0 via app+0x149C). Rate-limited by +0x1204/+0x1208; runs the world
// update once (twice when g_6542C4 is set, the 0x42D470-indexed value is in
// 0x43..0x7D and the 0x41C880/0x41C8E0 : 0x41C8A0 ratio is <= 2), handles the game-over
// transition (won/lost screen, won.wav/lost.wav), then redraws the view/map
// panels on their own intervals when this screen is on top.
// Structure and length match (2369 bytes); the remaining diff is a pure
// register-rotation phase: from +0x1B2 on the original picks eax where we pick
// edx (first temp after the +0xD0 virtual call), and the vptr/temp registers
// of every later virtual call / time compare alternate the other way round.
// The third `new` uses g_6543C4 (the same "lost.wav") so VC6 does not
// cross-jump it into the first one; the original keeps the three apart.
// Also tried (identical output): nested `if (won||st==4) { if (52c) }`,
// unsigned char st, dropping the `now` block, an SGRpt* local for field_90.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W11: a named `log` local for g_comm_handler_664520->cmdLog_1610 (globally coloured, one rr
// pick fewer) fixes the +0x1B2 phase through +0x590 (189 -> 156); a
// copy-through inline getter for the three `new SGSound(soundSystem_80, ...)`
// args fixes the rest: byte-exact.

// 0x4DC440 — slot +0x80 WM_MOUSEWHEEL: a wheel turn bound as hotkey 2/3/0/1
// (key 0xFF up / 0xFE down with matching ctrl/shift) runs that view command;
// otherwise it becomes the 0xFF / 0xFE key (key handler, WM_KEYDOWN + WM_KEYUP).
#include "ui/C_cluster_472E50.hpp"
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)

// 0x4DCB10 — play sound a1 (volume a2) through the comm sound service.
class T4DCB10Snd {                // the 0x664524 comm/chat object
public:
    void AddLine_422A80(int a1, int a2, int a3, int a4);
    char* GetLine_422CE0(int i);        // chat line i
    int M_422E00();               // chat ring size
    int Get_422E10();             // ring wrapped
    int GetBufLeft_438680();             // chat line count
};
extern T4DCB10Snd* g_chat_log_664524;

// 0x4DCBF0 — key_down_action: unless a modal panel is up, offer the key to
// the +0x11A0 overlay first; Ctrl+Alt+Shift+letter/digit (not multiplayer
// state 5) types into the cheat line (+0x1760, checked through the game's
// chat-command slot +0x5C); else run the row-1 hotkey command (0x5BC9B0
// table): view/map/speed/idle/chat/score/save commands. Unbound keys: row-0
// command 0xC (unless multiplayer), digit groups (0x4E3650 / 0x4E3310 / Alt
// also 0x4E40D0), Alt+T, the hotkeys of the train (+0x1224) and research
// (+0x1220) button lists, then Ctrl+F12, Esc and F1.
// Matching notes: the cheat letter is folded into `key` itself (a copy `c`
// gave key ebx instead of ctrl); the Alt and Esc/F1 tests are switches.
#ifndef MATCHED_NATIVE
#include "game/C_global_6645C4.hpp"   // hotkey table (0x5BC9B0) and its key record
extern int g_6542c0;
// local views kept: the save-screen ctors have no class header yet; the
// overlay's key_down_action slot (+0xBC) and the sound object's +0xE8 slot.
class SGKeySave {                    // 0x4FFE70 multiplayer save screen
public:
    SGKeySave(char* name, int a2);
    char pad[0xa10];
};
class SGKeySave2 {                   // 0x504EB0 save screen
public:
    SGKeySave2(int a1, int a2, int a3, int a4);
    char pad[0xa18];
};
class SGKeyPanel {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10)
    virtual void sb0(); virtual void sb4(); virtual void sb8();
    virtual int KeyDown_BC(int key, int count, int alt, int ctrl, int shift);   // +0xBC
    virtual void sc0();
    virtual int Action_C4(SGPnl* who, int code, int a, int b);   // +0xC4
    char pad_04[0x6c - 4];
    int active_6c;                // +0x6C
};
class SGKeySnd {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10)
    VS4(s11) VS4(s12) VS4(s13)
    virtual void se0(); virtual void se4();
    virtual void V_E8();          // +0xE8
};
struct SGKeyUnit { char pad[0x38]; float x_38; float y_3c; };
#endif

// 0x4DD780 - game-screen action handler (slot +0xC4): the overlay at +0x11A0
// first, then the game-settings checkboxes (+0x10EC..+0x1104, written into
// g_comm_handler_664520's +0x1610 settings), the confirm dialogs (restart, quit, close,
// resign, quit-and-load, config) and the 29 command buttons.
// WIP (2245 of 2249 bytes, ~90 diff lines, all in the +0x10F0 lock/team
// block and after it): the original keeps game_1200 in ecx across the two arms
// and re-reads settings+0x540 from memory for each of the four compares (ours
// caches it in ecx), loads +0x8ECE into cl before +0x8ECD, and keeps `who` in
// ebx afterwards where ours registers the constant 5 in ebx. The dialog tails
// (shared resume block after CloseProgramDialog) and the rest match.
// Batch 46 (ralog): the +0x540 re-reads are a CSE temp that got no register in
// the original (eax = settings ptr, ecx = game_1200, edx = constant 1 there), so
// the root is game_1200's temp taking eax in ours; a local settings pointer and
// a volatile read both left it in eax. The constant 5 (2 uses, prio -8) is
// coloured before the who piece (prio -148) and takes ebx; the original
// colours who first.
#include "ui/C_vt622368.hpp"
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_520CE0.hpp"
class SGLoadScr {                    // 0x4EAB30 "Load Saved Game Screen"
public:
    SGLoadScr();
    char pad[0x800];
};
#endif
// guided search 2026-12-17: blk 34 -> 29 via L2669: `g_comm_handler_664520->cmdLog_1610` through a block-scoped TCommandLog*; L2674: `g_comm_handler_664520->cmdLog_1610` through a block-scoped TCommandLog*
// blk-near 2026-12-18: 3 tries + guided_search (no improvement), best blk 29 (baseline), no drop.
// Tried scoped SGGame* g local in pnl_10f0 block (109), swap lock/team decl order (29), swap old_lock/old_team decl order (35);
// guided_search 29 -> 29 (37 -> 37).
// wave 3 2026-12-21 (blk 29 -> 17): game mode and the field_53c settings store through inline accessors
// (acc2 scan of every g_game_6645c4/g_comm_handler_664520 member read: gameMode all sites 19, plus cmdLog at that one site 17).
// wave 4 2026-12-21 (blk 17 -> 8): the four field_540 mode tests through one `int* mode` to the field
// (the this/game_1200 and settings-pointer registers of the whole lock block fall into place). Left: that
// block only: the original re-reads +0x540 from memory for each test (first into edx, then `cmp [eax+0x540],
// K`) with the settings pointer in eax; ours CSEs the address and the value (`add eax,0x540; mov eax,[eax]`).
// Mixed */full-chain/`c->field_540` spellings (48 combos), value and pointer accessors: 17..46.
static inline int GM_4DD780() { return g_game_6645c4->gameMode_1D8; }
static inline TCommandLog* CL_4DD780() { return g_comm_handler_664520->cmdLog_1610; }

// 0x4DE050 - game-screen command dispatcher (button / hotkey command cmd with
// arguments a, b). With g_6542C0 clear only the map, score, speed, chat and
// menu commands run. Command 168 news the 0x820-byte 0x58EA60 record.
// logic-check 2026-12-17: callee flags are false positives; 0x58EA60 x1 is
// the same single `new SGRec820(this)` call ours makes (our ctor symbol has no
// address in its name so triage leaves it unresolved); 0x4E34C0 4/5 is tail
// merging of the else-switch case-24 into the first switch's call.
// WIP (full size, 89 byte misses, all from one cross-jump): the original's
// second-switch case 24 computes its two args and jumps into the first
// switch's case-24 `mov ecx,esi; call 0x4E34C0` + epilogue (at +0x37A); SP5
// keeps that tail separate (+0x11 bytes), which shifts every later jump. Tried:
// moving case 24 within the second switch, `!f214`, shared locals + goto.
// W11 jumps.sh -v: the two case-24 blocks (L2824, L2991) are compared in pass 22
// with all 11 IL kinds equal, yet no @K (n=2 call+epilogue merges elsewhere in
// this function do happen); the operand mismatch is not visible in the log.
#ifndef MATCHED_NATIVE
extern int g_6542C0;
// local view kept: 0x58EA60 has no class header yet (also T5B9430Rec in sim).
class SGRec820 {
public:
    SGRec820(TRIBE_Screen_Game* game);   // 0x58EA60
    char pad[0x820];
};
#endif

typedef int (__cdecl* Sprintf1_4DF230)(char*, const char*, int);
extern char g_654448[];
extern char g_654438[];
extern char g_654428[];
extern char g_654418[];
extern char g_654408[];
extern char g_6543f8[];
extern char g_6543e8[];

// 0x4DF6B0 - track the current player's selected object (+0x1214, player
// +0x1A4) and +0x1218; on a change leave the 0x15 state's view mode, drop
// the game-object mode outside the in-game states, update the command
// map with the selection's target when it is an own building (type 0x50)
// with a pending target, and rebuild the command buttons (0x4E4CE0). No
// change refreshes them via 0x4E8180.
// WIP: one diff: the ORIGINAL loads +0x1214 into eax, tests it and copies it
// to edi (`mov edi,eax`); ours loads edi directly. Tried: assignment in the
// condition, testing the field, reusing `changed`, goto, function-scope local,
// if/else vs early return, a separate `sel` copy, an inline getter
// (w6); permute.py --climb 6: no change. w8: field test then `(o = ...)->`
// in the condition, `changed` reused as the pointer (second def): no change.
extern int g_740680;

// 0x4DFA70 — button label: the object's name (string `id`) followed by its
// cost "(food: n  wood: n  stone: n)" from the three type/amount pairs of the
// cost record (type -1 or > 3 = unused). Returns `out`.
struct SGCost3 {                  // three resource cost slots at +0x8
    char pad_00[8];
    struct { short type; float amount; } c[3];
};

typedef int (__cdecl* Sprintf3_4DFDB0)(char*, const char*, const char*);
typedef int (__cdecl* Sprintf4_4DFDB0)(char*, const char*, const char*, const char*);
extern char g_64e428[];

// 0x4E00D0 — reset the tooltip tracking: position -1/-1, timer and hovered
// panel cleared, force the next tooltip check and invalidate the cached
// help id/word.
extern int g_740678;
extern short g_6542c8;
extern int g_6542cc;

// 0x4E0330 — qsort comparator (latches both pointers in 0x74066C/0x740670):
// orders records by +0x10, +0x8, +0xC, +0x4, larger first.
extern void* g_74066C;
extern void* g_740670;
struct SGSortRec_4E0330 { int f0; int f4; int f8; int fc; int f10; };

// 0x4E03B0 — the in-game score list (rows +0x11B0): one record per player
// slot 1..0x4219F0 whose 0x422210 player is valid: slot, player, team number
// (allied players share the first one's), own score (+0x84 0x4A2060) and the
// team's average score; sorted by 0x4E0330. In multiplayer the human with
// the slowest turn timing (1000/frame time) is remembered. Each row gets
// "[ally][enemy] name: score/team" (strings 0xC22/0xC23 by 0x4E8230/0x4E8270),
// the player colour, font 8 (or 0xB) and the ovl2 lag icons (0x11 slowest,
// 0x13/0x14 for a 0x42D690 lag over 500/1100); the rows above are hidden.
struct SGScoreRec_4E03B0 { int slot_0; int player_4; int team_8; int score_c; int team_score_10; };

// 0x4E0A40 — minimap mode 2 info: count the current player's objects by
// class/id into 13 buckets, show the three resource rows (+0x11E8/+0x11E4/
// +0x11E0, strings 0x5014..0x5016) when the player has +0xA1C, then one row
// per non-empty bucket (strings 0x5017..0x5022, 0x502B) and hide the rest.
#include "ui/C_vt621200.hpp"   // folded: SGMaster_4E0A40, SGMaster_4E2CD0, SGMaster_4E3AB0, SGMaster_4E3D00, SGMaster_4E7A80, T4E4510Master
class SGUnit_4E0A40 {
public:
    VS4(t0) VS4(t1) VS4(t2) VS4(t3) VS4(t4) VS4(t5) VS4(t6) VS4(t7) VS4(t8) VS4(t9) VS4(t10)
    VS4(t11) VS4(t12) VS4(t13) VS4(t14) VS4(t15) VS4(t16) VS4(t17) VS4(t18) VS4(t19) VS4(t20)
    VS4(t21) virtual void t22();
    virtual char V_164();
    int f4;
    RGE_Master_Static_Object* master_8;
};
struct SGObjList { int f0; SGUnit_4E0A40** objs_4; int count_8; };
typedef int (__cdecl* Sprintf3_4E0A40)(char* dst, char* fmt, int a);
typedef int (__cdecl* Sprintf4_4E0A40)(char* dst, char* fmt, int a, int b);

#define CNT_4E1060(id) (((RGE_Player*)game_1200->objs_4c[game_1200->cur_94])->type_count2_974[id])
#undef CNT_4E1060

// 0x4E6680 — kind-3 arm: like 0x4E68A0 for list kind 0x76: buttons for each
// record with an id in 0..0xE5 whose type is 2 or (player +0xA8 +0x148 > 0).
// Fixed W8: the cost label gets the record (not the object) and the final
// 0xD button is set when +0x148 is NOT > 0 (`test ah,0x41; je skip`). The
// dead pad moves plist's C2 symbol id so `&(*plist)[i]` adds base + offset
// (docs/matching.md "SIB base/index order").
struct SGAttr_4E6680 { char pad[0x148]; float f148; };

// 0x4E6C30 — building command buttons for the selected own building (master
// type 0x50): unless it is busy with command 0x66/0x67/0x7B..0x7D (or its
// status word is 100), when built (+0x48 == 2) list its trainable units
// (+0x1220 list, picture/name/cost buttons in the bank of f17c4 1/10) and,
// with an empty queue, its researches (+0x121C list; a town centre below age
// 3 gets the next-age research); then the fixed buttons: ungarrison (0x2D),
// town bell (0x6D) / back to work (0x1BC), garrison/ungarrison, the market's
// buy/sell rows (0x54), gate lock (class 0x27), the town-centre flare (0x6D)
// and the trade toggle (0x52).
// WIP: full size (3088 = 3088), blocks, calls and argument order match; the
// diff is register/slot allocation: (1) the original keeps the player in ebx
// and a whole-region zero in ebp from the entry (push ebp for the zero args),
// ours keeps the player only in its [esp+0x24] home; (2) scalar stack slots:
// original queue/button index 0x10, id 0x14, i 0x18, sel 0x1c, pic2 0x20,
// player 0x24, flag 0x28, with the six 0x59088F cost shorts sharing the
// id/i/pic2/flag slots; ours puts id at 0x10, sel 0x18, i 0x1c, flag 0x2c.
// Tried: a zero local before the first test, `sel = 0` init. Siblings
// 0x4E6680/0x4E68A0 sit on the same loop-register plateau.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62B5A0.hpp"   // the player's +0x102C tech tree
#include "ui/T49AD80List.hpp"   // 0x49AEB0 unit list
#endif

// Idle-unit cycling (0x4E7840 / 0x4E7930): units of the player's +0x78 list,
// +0x20 is the unit this one is attached to (garrison/transport).
class SGUnit_4E7A80 {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9)
    VS4(s10) VS4(s11) VS4(s12) VS4(s13) VS4(s14) VS4(s15) VS4(s16) VS4(s17) VS4(s18) VS4(s19)
    VS4(s20) VS4(s21) virtual void s58();
    virtual char V_164();
    int id_4;                     // +0x04
    RGE_Master_Static_Object* master_8;    // +0x08
    char pad_0c[0x20 - 0xc];
    SGUnit_4E7A80* owner_20;      // +0x20
    char pad_24[0x38 - 0x24];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x48 - 0x40];
    char b48;                     // +0x48
};
struct SGList_4E7A80 { int f0; SGUnit_4E7A80** objs_4; int count_8; };
class SGPly_4E7840 {
public:
    void SelectClear_4AD800();
    void SelectGroup_4AD5A0(SGUnit_4E7A80* obj, int a);
    void SetPos_4ACA30(float x, float y, int force);
    void Set_4ACA10(unsigned short a, unsigned short b);
    char pad[0x78];
    SGList_4E7A80* list_78;       // +0x78
    char pad_7c[0x1a4 - 0x7c];
    SGUnit_4E7A80* sel_1a4;       // +0x1A4
};

// 0x4E7A80 — find the next idle villager after unit id (wrapping, the +0x830
// history table records attached owners already visited).
// WIP: register swap only: the original has this in ebx and idx in edi (ours
// this edi, idx ebx). Tried: late idx init, permute (8 rounds, no gain).
// w8 ralog: this prio 15 vs idx prio 13 (both w=20); HistoryReset(idx) in the
// wrap (copy-propagated to 0): no change.
#include "types/engine-late/C_cluster_5EA420.h"

// 0x4E7E40 — commands 0x7F..0x82 / 0x83..0x86: player 0x59F6B0 / 0x59F750
// with 1, 0, 2, 0x38.
class SGPly_4E7E40 { public: void Cmd_59F6B0(int a); void Cmd_59F750(int a); };

// 0x4E7EC0 — with a pending view target (+0x1BEC), centre the player's view
// on +0x1BF0/+0x1BF4 and redraw.
class T4E7EC0Player {
public:
    void SetPos_4ACA30(float x, float y, int force);
    void Set_4ACA10(unsigned short a, unsigned short b);
    char pad_00[0x1bdc];
    int f1bdc;                    // +0x1BDC
    float f1be0;                  // +0x1BE0
    float f1be4;                  // +0x1BE4
    char pad_1be8[0x1bec - 0x1be8];
    int f1bec;                    // +0x1BEC
    float f1bf0;                  // +0x1BF0
    float f1bf4;                  // +0x1BF4
};

// 0x4E80B0 — open the one-button tech tree screen (0x44F1D0, 0x1D98 bytes);
// on failure delete it again.
class T4E80B0Tree {
public:
    T4E80B0Tree(TRIBE_Screen_Game* parent, void* player, int a3);   // 0x44F1D0
    virtual void Destroy_00(int flags);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x1d98 - 0xe0];
};

// 0x4E8230 — two-level live-object predicate.

// 0x4E82B0 — scroll the chat window by six lines (dir < 0 up, > 0 down) and
// redraw its eight lines from the comm object's chat ring.

// 0x4E8510 — the +0x1028 table entry of the current player's +0xA1 index.
class T4E8510Player { public: char pad_00[0xa1]; unsigned char field_a1; };

extern unsigned g_740674;     // last tooltip show time
typedef int (__cdecl* Sprintf3_4E1FD0)(char*, const char*, const char*);
typedef int (__cdecl* Sprintf3_4E1E10)(char*, const char*, char*);
extern int g_75FF18;

// 0x4E1850 — refresh the resource readout `res` (0 food .. 2 stone; 0x38
// ignored) of the selected trade object: its stock button (count, enabled,
// tooltip, help text) and the matching market button (price, limit, shape).

// 0x4E1AC0 - game-screen draw (slot 12, +0x30). With g_6645D8 set: pre-draw,
// fill the +0x106C panel's +0x90 rect (colour 0x74) and grow the clip top to
// its bottom, draw the +0x1008 shape, post-draw, restore the clip. Otherwise:
// draw the +0x1008 shape (+ the +0x1050 overlay, x 0x56, y 10 at 1280 wide
// else 4) when it is loaded, else fill the interface frame (0x89 bars around
// the view, 0x84 boxes behind two panels, five black slots on the top bar).
// The slot_10 argument is a flag set in both arms of an if/else: the
// `== 2` setcc form took one round-robin pick too many before the draw3
// area load (ecx instead of the original's eax).
extern unsigned char g_6645D8;
#include "ui/C_cluster_47DA00.hpp"
#include "sim/S5BFCC0.hpp"   // S5C05A0
#include "ui/S5C07A0.hpp"
#define PX_(p) ((C_cluster_47DA00*)(p))->GetX_47DA00()
#define PY_(p) ((TPanelSystem*)(p))->GetCurrentPanel_49F620()
#define PW_(p) ((S5C07A0*)(p))->Get_5C07A0()
#define PH_(p) ((S5C05A0*)(p))->Get_5C05A0()

#pragma intrinsic(strcpy)
typedef int (__cdecl* Sprintf3_4E2370)(char*, const char*, const char*);
typedef int (__cdecl* Sprintf4_4E2370)(char*, const char*, const char*, const char*);

// 0x4E2A50 — research/build request `id` for the current player: when the
// player can afford it (0x59F7F0), latch the id (+0x424/+0x426/+0x428 of the
// game object), post string 0xC18/0xC17 and send command 0x15/7; otherwise
// post the 0x67 "cannot afford" text the game object formats.
struct SGTechInfo_4E2A50 { char pad[0x5e]; short n_5e; char pad_60[0x70 - 0x60]; unsigned char flags_70; };
struct SGTech_4E2A50 { char pad[0x16]; short type_16; SGTechInfo_4E2A50* info_18; };
class SGPly_4E2A50 {
public:
    char CanAfford_59F7F0(int id, short* need, float f, int a, int b, int c);
    char pad_00[0x74];
    SGTech_4E2A50** tech_74;      // +0x74
};

// Current player (0x41F840) and its selected object, as used by 0x4E3F50 /
// 0x4E6160 / 0x4E61F0.
class T4E6160Obj {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10)
    virtual void x2c(); virtual void x2d();
    virtual void V_B8();          // +0xB8
    char pad_04[0x78 - 4];
    int field_78;                 // +0x78 id
};
class T4E6160Player {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10)
    virtual void xb0();
    virtual void V_B4(int a1, float x, float y);   // +0xB4
    virtual void xb8(); virtual void xbc();
    VS4(s12) VS4(s13)
    virtual void V_E0(char mode); // +0xE0
    virtual void xe4(); virtual void xe8(); virtual void xec();
    virtual void xf0();
    virtual void V_F4(int mode);  // +0xF4
    virtual void xf8();
    virtual void V_FC(int id, int a1);   // +0xFC
    virtual void V_100(int id);          // +0x100
    char pad_04[0x1a4 - 4];
    T4E6160Obj* obj_1a4;          // +0x1A4 selected object
    char pad_1a8[0x1be0 - 0x1a8];
    float f1be0;                  // +0x1BE0
    float f1be4;                  // +0x1BE4
    char pad_1be8[0x1bf0 - 0x1be8];
    float f1bf0;                  // +0x1BF0
    float f1bf4;                  // +0x1BF4
};

// 0x4E2CD0 — select the first of the current player's 40 tracked objects
// that is owned by the player (or by a mutually allied type-2 player) and is
// not of master type 0x3A/0x2A/1, through the world's +0x68 manager.
class SGPly_4E2CD0;
struct SGSel_4E2CD0 { void* vptr; int f4; RGE_Master_Static_Object* master_8; SGPly_4E2CD0* owner_c; };
class SGPly_4E2CD0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual int Ally_1C(int id);
    char pad_04[0x9c - 4];
    int id_9c;                    // +0x9C
    char pad_a0[2];
    char type_a2;                 // +0xA2
    char pad_a3[0x1a8 - 0xa3];
    SGSel_4E2CD0* sel_1a8[40];    // +0x1A8
    char pad_248[4];
    int count_24c;                // +0x24C
};

// Dialogs the game-screen buttons open (operator new + ctor(screen)).
class SGDlg_44D7E0 { public: SGDlg_44D7E0(TRIBE_Screen_Game* scr); char pad[0x8fc]; };
class SGDlg_44EE00 { public: SGDlg_44EE00(TRIBE_Screen_Game* scr, int a); char pad[0x80c]; };
class SGDlg_449290 { public: SGDlg_449290(TRIBE_Screen_Game* scr); char pad[0xa54]; };

// 0x4E3020 — toggle the explored-map view (world +0x8ECE) when allowed and
// redraw the view. (0x421C70/0x421C90 take a byte flag here.)
class T4E3020App { public: void M_421C70(char v); void M_421C90(char v); };

// 0x4E30C0 — toggle the game object's +0x914 flag (first toggle-off only
// arms 0x75FF48) and swap the +0x11AC / +0x106C panels.
extern int g_75FF48;

// 0x4E3440 — unless vetoed, run the current player's 0x59F0A0.
class T4E3440Player { public: void Cmd_59F0A0(); };

// 0x4E3650 — player 0x4AD800 (when b), then 0x4ADAD0(a, default 10); refresh.
class SGPly_4E3650 {
public:
    void SelectClear_4AD800();
    void SelectGroupId_4ADAD0(int a);
    void Reset_4ADF40();
    void ClearSelGroup_4ADF60();
};

// 0x4E36B0 — (game mode 6: world manager 0x43A720) pause, open the 0x44BD30
// dialog.
class SGDlg_44BD30 { public: SGDlg_44BD30(TRIBE_Screen_Game* scr); char pad[0x830]; };

// 0x4E3760 — when the player's slot +0xA8 query succeeds: string 0xBE0,
// command 4.
class SGPly_4E3760 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b();
    virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29();
    virtual char V_A8(void** out0, short* out1, int a, int b, int c, int d, int e, int f);
};

// 0x4E3960 — (0x421800) player 0x4AD800, refresh, (screen 6 / +0x1E0 == 1:
// command 0) then game-object slot +0x14(a).
#include "sim/C_vt62C1E0.hpp"   // folded: S4655B0Game, SGApp_4E3960, T509F70Game, T5CD1C0App, TSedGame

// 0x4E39D0 — build request `id`: when the player can afford it (0x59FA60)
// queue it (0x59EF10); otherwise post the 0x67 "cannot afford" text.
class SGPly_4E39D0 {
public:
    char M_59FA60(int id, short* need, int a, int b);
    void Cmd_59EF10(int id);
};

// 0x4E3AB0 — go to the next of the player's objects of type idx (15 unit
// kinds; town centre 0x6D falls back to 0x1BC): select it, centre the view.
struct SGObj_4E3AB0 { char pad[8]; RGE_Master_Static_Object* master_8; char pad_0c[0x38 - 0xc]; float x_38; float y_3c; };
class SGPly_4E3AB0 {
public:
    SGObj_4E3AB0* NextOfType_59E570(int id, SGObj_4E3AB0* after);
    void SelectClear_4AD800();
    void SelectGroup_4AD5A0(SGObj_4E3AB0* obj, int a);
    void SetPos_4ACA30(float x, float y, int force);
    void Set_4ACA10(unsigned short a, unsigned short b);
    char pad[0x1a4];
    SGObj_4E3AB0* sel_1a4;        // +0x1A4
};

// 0x4E3CD0 — unless vetoed, the current player's slot +0xC4.
class T4E3CD0Player {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48();
    virtual void V_C4();          // +0xC4
};

// 0x4E3D00 — train n (capped so the queue stays <= 15) of `id` at the
// selected building (+0x1214, master type 0x50): full queue posts 0xC10;
// otherwise try n, n-1, ... until affordable (0x59F7F0), posting the "cannot
// afford" text when n was not; then latch the id and queue (0x58E590).
struct SGObj_4E3D00 { char pad[8]; RGE_Master_Static_Object* master_8; char pad_0c[0x1e4 - 0xc]; short queue_1e4; };
class SGPly_4E3D00 {
public:
    char CanAfford_59F7F0(int id, short* need, float f, int a, int b, int c);
};

// 0x4E4280 — player 0x59EF90(a).
class SGPly_4E4280 { public: void Cmd_59EF90(int a); };

// 0x4E43A0 — with a player +0x1A4 selection: view 0x5DB200 + redraw; for
// selection kinds 10/2 flash the +0x20C target of the +0x1214 object;
// string 0xC0C, command 0x6F.
class SGView_4E43A0 {
public:
    void FreeAnims_5DB200();
    void Flash_5D3AA0(int id, int ms, int a, int b);
};
#include "app/C_vt61CE24.hpp"   // folded: SGHit_4E43A0, VtU588830
#include "engine-late/C_vt62D238.hpp"   // folded: G4D70World, SGGame_4E43A0
class SGPly_4E43A0 { public: char CommonClass_4ADCB0(); };

// 0x4E4490 — with a player +0x1A4 selection: flash it in the view and hand
// its id to the object manager 0x58E8B0.
struct SGSel_4E4490 { void* vptr; int id_4; };
class SGPly_4E4490 { public: char pad[0x1a4]; SGSel_4E4490* sel_1a4; };
class SGMgr_4E4490 { public: void Send121_58E8B0(int id); };

// 0x4E4510 — does the current player own a building (master type 0x28..0x50)
// whose slot +0x164 test fails? Walks the 40-entry +0x1A8 object table.
// The `cmp i,40; jge exit; jmp top` latch is an explicit `if (++i >= 40)
// break;` inside while (1).
class T4E4510Obj {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10) VS4(s11)
    VS4(s12) VS4(s13) VS4(s14) VS4(s15) VS4(s16) VS4(s17) VS4(s18) VS4(s19) VS4(s20) VS4(s21)
    virtual void s160();
    virtual char V_164();         // +0x164
    char pad_04[8 - 4];
    RGE_Master_Static_Object* master_8;      // +0x08
};
class T4E4510Player {
public:
    char pad_00[0x1a8];
    T4E4510Obj* obj_1a8[40];      // +0x1A8
    char pad_248[0x24c - 0x248];
    int count_24c;                // +0x24C
};

// 0x4E4570 — delete the +0x17AC sound, then the panel base 0x4A2280.
#include "ui/C_TRIBE_Screen_Options.hpp"   // folded: T4A2280, T4E4570Base

// 0x4E4CE0 - rebuild the command buttons for the current selection (+0x1214)
// of the player: foreign objects (allied market / gate), the player's own
// object by kind (0x4ADCB0), the stance / formation / guard rows for military
// groups (0x4ADC10 kinds 3/4/6/7/9) and the formation buttons for groups.
// WIP (full size, structure/layout matches block for block): the remaining
// diff is allocation. Ours has a 4-byte larger frame (0x47C) and spills the
// first selection-loop counter `i` to the stack (original: edi = i, edx =
// &grp[i], with the zero register edi hoisted into both arms of the
// 0x4E4510 test); later stack slots are shifted by 4..8 and the 0x59E300
// short locals land in different slots. `i = 0` before the 0x4E4510 test is
// what keeps the original's early ebx=1 / no global zero register: setting it
// at the loop, block-scoping it, or a cached btn_1074[3] pointer makes VC6
// pick a whole-function zero register (ebp/ebx) instead.
#ifndef MATCHED_NATIVE
class RGE_Static_Object;
#endif
// Player view for the 0x4E5E40..0x4E6340 command handlers: slot +0xA8 picks
// a target (out object, out id), +0xF8 selects, +0x1A4 is the selection and
// +0x1A8 the 0x24C-entry group table.
struct SGGrp_4E5F60 { char pad[0x37]; unsigned char id_37; };
#include "sim/C_vt627094.hpp"   // folded: SGSel_4E5E40
class SGPly_4E5E40 {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9)
    virtual void s28(); virtual void s29();
    virtual char V_A8(int* out0, int* out1, int a, int b, int c, int d, char e, int f);
    VS4(t0) VS4(t1) VS4(t2) VS4(t3)
    virtual void u0(); virtual void u1(); virtual void u2();
    virtual void V_F8(int id);
    char pad_04[0x1a4 - 4];
    RGE_Static_Object* sel_1a4;        // +0x1A4
    SGGrp_4E5F60* grp_1a8[41];    // +0x1A8
    int ngrp_24c;                 // +0x24C
};
class SGMgr_4E5E40 {
public:
    void Send111_58E5E0(int obj, int id, float x, float y, int a, int b);
    void SendUnitOrder_58E4A0(int obj, int id, int a, int b, int c, float x, float y, int d);
};

// 0x4E63F0 — set the +0x17B8 flag; clearing it resets the +0x10B4 button.
#include "sim/C_tpnl_btn.hpp"   // folded: SGBtn_4E63F0

// 0x4E6480 — per-frame flash of the +0x10E0 button (btn_1074[27]): while the
// world's +0x298 flag is set, toggle its state 8 <-> 10 once a second;
// otherwise force it back to 8.
#include "ui/C_cluster_4AF360.hpp"
#include "engine-late/C_vt62D238.hpp"

// 0x514410 - slot 52 (+0xD0) set-active, shared with scr_sed: the panel_ez
// body 0x4B9BB0, then app 0x41F980(+0x78 ? 0 : 1).
#include "ui/C_vt622F54.hpp"

#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef CNT_4E1060
#undef PX_
#undef PY_
#undef PW_
#undef PH_
#pragma function(memset)
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define G505C60 ((T505C60Game*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x505C60)
C_scr_sed_505C60::C_scr_sed_505C60(char* name, int mode) : B505C60("Scenario Editor Screen")
{
    char buf[260];
    field_7e4 = 0;
    field_8d8 = 0;
    field_8dc = 0;
    field_8e0 = 2;
    field_8e4 = 0;
    field_ad8 = 0;
    field_8f0 = 1;
    field_89c = 0;
    field_8f4 = 1;
    field_8f8 = 1;
    field_8e8 = 1;
    field_8fc = 0;
    field_7ec = 0;
    field_7f0 = 0;
    field_80c = 0;
    field_814 = 0;
    field_81c = -1;
    field_820 = -1;
    field_824 = -1;
    field_828 = -1;
    field_82c = -1;
    field_830 = -1;
    field_834 = 0;
    field_8b4 = 0xff00;
    field_8b8 = 0x2e8837;
    field_8bc = 0xffff;
    field_8c0 = 0xffff;
    field_8c4 = 0xff;
    field_8c8 = 0x17c7;
    field_8cc = 0xffff;
    field_8d0 = 0xffff;
    field_808 = 0;
    field_900 = 0;
    field_901 = 0;
    field_b24 = 0;
    Zero_50DCA0();
    field_eb8 = 200;
    field_ebc = timeGetTime();
    field_ec0 = 1000;
    field_ec4 = timeGetTime();
    field_ecc = 0;
    field_ed0 = 0;
    field_ec8 = 0;
    field_804 = 0;
    G505C60->SetMode_0c(7);
    if (!Setup_513A90(name, mode, 0, 0x90, 0x90, 1))
    {
        field_dc = 1;
        return;
    }
    ((Sprintf_505C60)sub_5FCE14)(buf, "default%d.scn", G505C60->M_409A10());
    if (name && !strcmp(name, buf))
        field_900 = 1;
    int dd = G505C60->field_6c;
    if (!M_4B9B60(dd, "scr5", 0xc387, 1))
    {
        field_dc = 1;
        return;
    }
    SetupShadowArea_4A2D50(0);
    field_908 = new T505C60Map();
    if (!field_908 || field_908->field_dc)
    {
        field_dc = 1;
        return;
    }
    if (!field_908->M_5D2410(field_20, this, 0, 0, 0, 0, 0xa1, 0, "bordline"))
    {
        field_dc = 1;
        return;
    }
    field_908->M_4A1E50(1, 0);
    field_90c = new T505C60Mini();
    if (!field_90c || field_90c->field_dc)
    {
        field_dc = 1;
        return;
    }
    int pal = G505C60->field_10a0;
    if (!field_90c->M_443B00(field_20, this, 0, 0, 0, 0, 0xa1, 0, pal))
    {
        field_dc = 1;
        return;
    }
    field_90c->LoadMask_443B50("map640.bmp", 0xc4e1);
    field_90c->SetMap(field_908);
    field_908->SetMini(field_90c);
    field_908->SetE8_4A21B0(-1, -1);
    T505C60Fonts* f = G505C60->Font_41F6A0(0xb);
    field_910 = new T505C60Help(f->a, f->b, f->c);
    if (!field_910 || field_910->field_dc)
    {
        field_dc = 1;
        return;
    }
    if (!field_910->Setup_04(field_20, field_908, 0, 0, 0, 0, 0))
    {
        field_dc = 1;
        return;
    }
    field_910->M_4B6C30(2, 1, 1);
    field_910->Show_14(1);
    field_914 = new T505C60Panel();
    if (!field_914 || field_914->field_dc)
    {
        field_dc = 1;
        return;
    }
    if (!field_914->Setup_04(field_20, this, 0, 0, 0, 0, 0))
    {
        field_dc = 1;
        return;
    }
    Setup_50E2C0();
    if (name && *name)
    {
        ((T505C60Scn*)field_eb4->obj_6c)->M_4CE380(name);
        int i;
        for (i = 0; i < 8; i++)
            if (!((T505C60Scn*)field_eb4->obj_6c)->M_4CEDC0(i))
                break;
        field_a2c->SelectByValue_4B2810(i - 1);
    }
    else
    {
        M_509F50(0, 1);
        M_509F50(1, 1);
        field_a2c->SelectByValue_4B2810(1);
    }
    M_513790();
    SetCurrChild_4A1DD0(field_914);
    Layout_511830();
    M_506210();
    M_509060(1, 0);
    M_5091B0(1, 0);
    M_509320(1);
    M_5093F0(1, 0);
    PlayersTab_5099A0(1, 0, 0);
    M_509F70(1);
    M_50A190(1, 0);
    M_507F10(1);
    M_50A060(-1);
    field_eb4->map_34->SetByte_47C1F0(1);
    field_eb4->map_34->SetByte_47C200(0);
}
#endif
#undef G505C60

MATCH_FUNC(0x5061F0)
TRIBE_Screen_Sed* TRIBE_Screen_Sed::D_5061F0(int flags)
{
    ((Td507160*)this)->Other_507160();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x506210)
void TRIBE_Screen_Sed::M_506210()
{
    ((T506210Map*)panel_908)->SetWorld_5D4000(world_eb4);
    ((T506210Map*)panel_908)->SetPlayer_5D40C0(g_game_6645c4->CurrentPlayer_41F840());
    ((T506210Mini*)panel_90c)->SetWorld_443D90(world_eb4);
    ((T506210Mini*)panel_90c)->SetPlayer_4441C0(g_game_6645c4->CurrentPlayer_41F840());
}

// 0x506270 — fetch display string `id` into `dst` (`len` bytes); forwards to
// the panel string lookup 0x4A2140 (thiscall, this passes through).
MATCH_FUNC(0x506270)
void TRIBE_Screen_Sed::M_506270(char* dst, int id, int len)
{
    Hook_4A2140(id, dst, len);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x506290)
int TRIBE_Screen_Sed::MakeButton_506290(TPanel* parent, void* out, int text, int a4)
{
    char buf[0x78];
    Hook_4A2140(text, buf, 0x78);
    return M_5062E0(parent, out, buf, 0, 0, 0);
}
#endif

MATCH_FUNC(0x5062E0)
int TRIBE_Screen_Sed::M_5062E0(TPanel* parent, void* out, const char* text,
                         int a4, int a5, int a6)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->CreateButton_4A3DE0(parent, out, text, a4, 0, 0, 0, 0, 0xa, 1, 0))
        return 0;
    if (a5)
        (*o)->SetText_4AF510_4AF510(2, a5);
    if (a6)
        (*o)->SetText_4AF510_4AF510(3, a6);
    (*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    if (draw_fill_320)
        (*o)->SetBevel_4AF930(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                       bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}

MATCH_FUNC(0x5063B0)
int TRIBE_Screen_Sed::MakeLabel_5063B0(TPanel* parent, void* out, int text)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A4570(parent, out, text, 0, 0, 0, 0, 0xa, 0, 0, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    return 1;
}

MATCH_FUNC(0x506400)
int TRIBE_Screen_Sed::MakeText_506400(TPanel* parent, void* out, const char* text)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A4830(parent, out, text, 0, 0, 0, 0, 0xa, 0, 0, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    return 1;
}

MATCH_FUNC(0x506450)
int TRIBE_Screen_Sed::M_506450(TPanel* parent, void* out, const char* text,
                         int max, int a5, int a6, int a7)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A4CE0(parent, out, text, max, a5, 0, 0, 0, 0, 0xa, a6, a7, 1))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    return 1;
}

#define SEDTECH ((C_cluster_58F260*)((TRIBE_World*)g_game_6645c4->world_41C)->obj_1f4)
// wave 3 2026-12-21: MATCH: the tech table read through a world accessor W5064B0() (one rr pick less
// before the e3c loop, as the 2026-12-17 pickwhatif predicted) and the permuter's `&field_de4 == out`
// swap undone (`out == &field_de4`, cmp esi,ecx).
MATCH_FUNC(0x5064B0)
int TRIBE_Screen_Sed::MakeDropDown_5064B0(TPanel* parent, void* out)
{
    TDropDownPanel** o = (TDropDownPanel**)out;
    char num[32];
    char name[256];
    char line[256];
    int w;
    int i;
    if (out == &drop_down_panel_a8c)
        w = 0x14a;
    else if (out == &drop_down_panel_970 || out == &drop_down_panel_978 || out == &drop_down_panel_968)
        w = 0xfa;
    else if (out == &drop_down_panel_bbc || out == &field_c08[0] || out == &field_c08[1]
             || out == &field_c08[2] || out == &field_c08[3] || out == &drop_down_panel_ddc
             || out == &drop_down_panel_de4 || out == &drop_down_panel_e24 || out == &drop_down_panel_ea0)
        w = 0xdc;
    else if (out == &drop_down_panel_a20 || out == &drop_down_panel_e64 || out == &drop_down_panel_e54
             || out == &drop_down_panel_e3c || out == &drop_down_panel_e4c || out == &drop_down_panel_e5c
             || out == &drop_down_panel_e90 || out == &drop_down_panel_e68 || out == &drop_down_panel_e98)
        w = 0xc8;
    else if (out == &drop_down_panel_a30)
        w = 0xaa;
    else if (out == &drop_down_panel_a28 || out == &drop_down_panel_a2c || out == &drop_down_panel_aa4
             || out == &drop_down_panel_c20 || out == &drop_down_panel_cb8 || out == &drop_down_panel_c28
             || out == &drop_down_panel_a14 || out == &drop_down_panel_e44 || out == &drop_down_panel_d90
             || out == &drop_down_panel_e88 || out == &drop_down_panel_e1c || out == &drop_down_panel_ea8
             || out == &drop_down_panel_a9c || out == &drop_down_panel_a84[0] || out == &drop_down_panel_a84[1]
             || out == &drop_down_panel_eb0)
        w = 0x96;
    else
        w = 0x82;
    if (!CreateDropDown_4A4ED0((int)parent, (T4A4ED0Drop**)out, w, 100, 0, 0, w, 0x16, 0xa))
        return 0;
    ((T506290Ctl*)*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    (*o)->Clear_4B2AD0();
    if (out == &drop_down_panel_970) {
        drop_down_panel_970->AddString_4B2940(0x2973, 0);
        drop_down_panel_970->AddString_4B2940(0x2974, 0);
        drop_down_panel_970->AddString_4B2940(0x2975, 0);
        drop_down_panel_970->AddString_4B2940(0x2976, 0);
        drop_down_panel_970->AddString_4B2940(0x2977, 0);
        drop_down_panel_970->AddString_4B2940(0x2978, 0);
        drop_down_panel_970->SelectByValue_4B2810(1);
    } else if (out == &drop_down_panel_978) {
        goto both_978;
    } else if (out == &drop_down_panel_a20) {
both_978:
        (*o)->AddString_4B2940(0x2a7b, 9);
        (*o)->AddString_4B2940(0x2a7c, 0xa);
        (*o)->AddString_4B2940(0x2a7d, 0xb);
        (*o)->AddString_4B2940(0x2a7e, 0xc);
        (*o)->AddString_4B2940(0x2a7f, 0xd);
        (*o)->AddString_4B2940(0x2a80, 0xe);
        (*o)->AddString_4B2940(0x2a81, 0xf);
        (*o)->AddString_4B2940(0x2a82, 0x10);
        (*o)->AddString_4B2940(0x2a83, 0x11);
        (*o)->AddString_4B2940(0x2a84, 0x12);
        (*o)->AddString_4B2940(0x2a85, 0x13);
        (*o)->AddString_4B2940(0x2a86, 0x14);
        (*o)->AddString_4B2940(0x2a87, 0x15);
        (*o)->AddString_4B2940(0x2a88, 0x16);
        (*o)->AddString_4B2940(0x2a89, 0x17);
        (*o)->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_a2c) {
        for (i = 0; i < 8; i++)
            drop_down_panel_a2c->AddString_4B2940(i + 0x2877, 0);
        drop_down_panel_a2c->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_968) {
        drop_down_panel_968->AddString_4B2940(0x297d, 0);
        drop_down_panel_968->AddString_4B2940(0x297e, 6);
        drop_down_panel_968->AddString_4B2940(0x2980, 1);
        drop_down_panel_968->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_a84[0]) {
        ((TDropDownPanel*)drop_down_panel_a84[0])->AddString_4B2940(0x27e3, 0);
        ((TDropDownPanel*)drop_down_panel_a84[0])->AddString_4B2940(0x27e4, 0);
        ((TDropDownPanel*)drop_down_panel_a84[0])->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_a84[1]) {
        for (i = 0; i < 13; i++)
            ((TDropDownPanel*)drop_down_panel_a84[1])->AddString_4B2940(i + 0x27f7, 2);
        ((TDropDownPanel*)drop_down_panel_a84[1])->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_a8c) {
        (*o)->M_4B27F0(1);
        FillFiles_5135E0((TDropDownPanel*)drop_down_panel_a8c, "ai\\", ".ai", 0, 0, 0);
        (*o)->M_4B27F0(0);
        ((TDropDownPanel*)drop_down_panel_a8c)->M_4B29A0(0, 0x2896, -2);
        ((TDropDownPanel*)drop_down_panel_a8c)->M_4B29A0(1, 0x2897, -3);
        (*o)->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_a9c) {
        (*o)->AddString_4B2940(0x2988, 0);
        (*o)->AddString_4B2940(0x2989, 1);
        (*o)->AddString_4B2940(0x298d, 2);
        (*o)->AddString_4B2940(0x298a, 3);
        (*o)->AddString_4B2940(0x298f, 4);
        (*o)->AddString_4B2940(0x298b, 5);
        (*o)->AddString_4B2940(0x298e, 6);
        (*o)->AddString_4B2940(0x298c, 7);
        (*o)->SelectByValue_4B2810(0);
    } else if (out == &field_c08[0] || out == &field_c08[1] || out == &field_c08[2]) {
        FillFiles_5135E0(*o, g_game_6645c4->progInfo_24->dir_1671, ".avi", 1, 0, 0);
        (*o)->SelectByValue_4B2810(0);
    } else if (out == &field_c08[3]) {
        FillFiles_5135E0(*o, g_662be0, ".bmp", 1, 0, 0);
        (*o)->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e3c) {
        drop_down_panel_e3c->M_4B27F0(1);
        for (i = 0; i < ((C_cluster_58F260*)W5064B0()->obj_1f4)->count_4; i++) {
            char* s = GetString_4A2180(((C_cluster_58F260*)W5064B0()->obj_1f4)->recs_0[i].w32);
            if (s && *s)
                drop_down_panel_e3c->AddText_4B2910(s, i);
        }
        drop_down_panel_e3c->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e24) {
        drop_down_panel_e24->M_4B27F0(0);
        drop_down_panel_e24->Clear_4B2AD0();
        field_8f4 = 1;
        M_519890();
        drop_down_panel_e24->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e1c) {
        drop_down_panel_e1c->M_4B27F0(0);
        drop_down_panel_e1c->Clear_4B2AD0();
        drop_down_panel_e1c->AddString_4B2940(0x2a0d, 1);
        drop_down_panel_e1c->AddString_4B2940(0x2a0e, 2);
        drop_down_panel_e1c->AddString_4B2940(0x2a0f, 4);
        drop_down_panel_e1c->AddString_4B2940(0x2a10, 3);
        drop_down_panel_e1c->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e4c) {
        drop_down_panel_e4c->M_4B27F0(1);
        drop_down_panel_e4c->AddString_4B2940(0x285c, 0);
        drop_down_panel_e4c->AddString_4B2940(0x285d, 1);
        drop_down_panel_e4c->AddString_4B2940(0x285b, 3);
        drop_down_panel_e4c->AddString_4B2940(0x285e, 2);
        drop_down_panel_e4c->AddString_4B2940(0x285f, 0xb);
        drop_down_panel_e4c->AddString_4B2940(0x2882, 0x2b);
        drop_down_panel_e4c->AddString_4B2940(0x2883, 0x29);
        drop_down_panel_e4c->AddString_4B2940(0x2884, 0x2c);
        drop_down_panel_e4c->AddString_4B2940(0x2886, 0x28);
        drop_down_panel_e4c->AddString_4B2940(0x2887, 0x15);
        drop_down_panel_e4c->AddString_4B2940(0x2888, 0x14);
        drop_down_panel_e4c->AddString_4B2940(0x2889, 0x25);
        drop_down_panel_e4c->AddString_4B2940(0x2898, 7);
        drop_down_panel_e4c->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e54) {
        drop_down_panel_e54->M_4B27F0(1);
        drop_down_panel_e54->AddString_4B2940(0x285c, 0);
        drop_down_panel_e54->AddString_4B2940(0x285d, 1);
        drop_down_panel_e54->AddString_4B2940(0x285b, 3);
        drop_down_panel_e54->AddString_4B2940(0x285e, 2);
        drop_down_panel_e54->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e88) {
        drop_down_panel_e88->M_4B27F0(1);
        drop_down_panel_e88->AddString_4B2940(0x29cd, 0);
        drop_down_panel_e88->AddString_4B2940(0x29ce, 1);
        drop_down_panel_e88->AddString_4B2940(0x29cf, 3);
        drop_down_panel_e88->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_ddc) {
        M_5168E0();
    } else if (out == &drop_down_panel_de4) {
        M_5168A0();
    } else if (out == &drop_down_panel_e64) {
    } else if (out == &drop_down_panel_e90) {
        name[0] = 0;
        g_game_6645c4->GetString_41C920(0x29d4, name, 0x100);
        for (i = 1; i <= 0x100; i++) {
            num[0] = 0;
            sub_6087FE(i, num, 10);
            ((Sed5064Sprintf)sub_5FCE14)(line, "%s %s", name, num);
            drop_down_panel_e90->AddText_4B2910(line, i);
        }
        drop_down_panel_e90->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_e98) {
        name[0] = 0;
        g_game_6645c4->GetString_41C920(0x2a15, name, 0x100);
        for (i = 0; i <= 0xff; i++) {
            num[0] = 0;
            sub_6087FE(i, num, 10);
            ((Sed5064Sprintf)sub_5FCE14)(line, "%s %s", name, num);
            drop_down_panel_e98->AddText_4B2910(line, i);
        }
        drop_down_panel_e98->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_ea0) {
        drop_down_panel_ea0->AddString_4B2940(0x2775, -1);
        drop_down_panel_ea0->AddString_4B2940(0x28a0, 0);
        drop_down_panel_ea0->AddString_4B2940(0x28a2, 2);
        drop_down_panel_ea0->AddString_4B2940(0x28a3, 3);
        drop_down_panel_ea0->AddString_4B2940(0x28a4, 4);
        drop_down_panel_ea0->AddString_4B2940(0x28a5, 6);
        drop_down_panel_ea0->AddString_4B2940(0x28a6, 0xc);
        drop_down_panel_ea0->AddString_4B2940(0x28a7, 0xd);
        drop_down_panel_ea0->AddString_4B2940(0x28aa, 0x12);
        drop_down_panel_ea0->AddString_4B2940(0x28ab, 0x14);
        drop_down_panel_ea0->AddString_4B2940(0x28ac, 0x15);
        drop_down_panel_ea0->AddString_4B2940(0x28ad, 0x16);
        drop_down_panel_ea0->AddString_4B2940(0x28b2, 0x1b);
        drop_down_panel_ea0->AddString_4B2940(0x28b5, 0x1e);
        drop_down_panel_ea0->AddString_4B2940(0x28b7, 0x24);
        drop_down_panel_ea0->AddString_4B2940(0x28b8, 0x27);
        drop_down_panel_ea0->AddString_4B2940(0x28bb, 0x2c);
        drop_down_panel_ea0->AddString_4B2940(0x28bc, 0x2d);
        drop_down_panel_ea0->AddString_4B2940(0x28bd, 0x2e);
        drop_down_panel_ea0->AddString_4B2940(0x28be, 0x2f);
        drop_down_panel_ea0->AddString_4B2940(0x28bf, 0x31);
        drop_down_panel_ea0->AddString_4B2940(0x28c0, 0x32);
        drop_down_panel_ea0->AddString_4B2940(0x28c1, 0x33);
        drop_down_panel_ea0->AddString_4B2940(0x28c2, 0x34);
        drop_down_panel_ea0->AddString_4B2940(0x28c4, 0x36);
        drop_down_panel_ea0->AddString_4B2940(0x28c8, 0x3a);
        drop_down_panel_ea0->AddString_4B2940(0x28c9, 0x3b);
        drop_down_panel_ea0->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_ea8) {
        drop_down_panel_ea8->AddString_4B2940(0x2775, -1);
        drop_down_panel_ea8->AddString_4B2940(0x2a08, 2);
        drop_down_panel_ea8->AddString_4B2940(0x2a09, 3);
        drop_down_panel_ea8->AddString_4B2940(0x2a0a, 4);
        drop_down_panel_ea8->AddString_4B2940(0x2a0b, 1);
        drop_down_panel_ea8->SelectByValue_4B2810(0);
    } else if (out == &drop_down_panel_eb0) {
        drop_down_panel_eb0->AddString_4B2940(0x2a1e, 4);
        drop_down_panel_eb0->AddString_4B2940(0x2a1f, 3);
        drop_down_panel_eb0->AddString_4B2940(0x2a20, 2);
        drop_down_panel_eb0->AddString_4B2940(0x2a21, 1);
        drop_down_panel_eb0->AddString_4B2940(0x2a22, 0);
        drop_down_panel_eb0->SelectByValue_4B2810(0);
    }
    return error_dc == 0;
}
#undef SEDTECH

// 0x507100 — list factory: create the list, hide and clear it, attach the
// scroll bar (0x4A55F0, 0x14).
MATCH_FUNC(0x507100)
int TRIBE_Screen_Sed::MakeList_507100(TPanel* parent, void* out, void* scroll)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->CreateList_4A5230(parent, out, 0, 0, 0, 0, 0xa))
        return 0;
    (*o)->SetActive_14(0);
    (*o)->Clear_4BD5E0();
    return M_4A55F0(scroll, *o, 0x14) != 0;
}

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x507160)
C_scr_sed_507160::~C_scr_sed_507160()
{
    int i;

    g_panel_system_66ea48.DestroyPanel_49F960("QuitSaveDialog");
    g_panel_system_66ea48.DestroyPanel_49F960("OpenSaveDialog");
    g_panel_system_66ea48.DestroyPanel_49F960("NewSaveDialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Save Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
    Destroy_4A2120(&field_960);
    for (i = 0; i < 3; i++)
    {
        Destroy_4A2120(&field_948[i]);
        Destroy_4A2120(&(&field_954)[i]);
    }
    Destroy_4A2120(&field_964);
    Destroy_4A2120(&field_968);
    Destroy_4A2120(&field_96c);
    Destroy_4A2120(&field_970);
    Destroy_4A2120(&field_978);
    Destroy_4A2120(&field_974);
    Destroy_4A2120(&field_990);
    Destroy_4A2120(&field_97c);
    Destroy_4A2120(&field_980);
    Destroy_4A2120(&field_984);
    Destroy_4A2120(&field_988);
    Destroy_4A2120(&field_98c);
    Destroy_4A2120(&field_a1c);
    Destroy_4A2120(&field_a20);
    Destroy_4A2120(&field_994);
    for (i = 0; i < 5; i++)
    {
        Destroy_4A2120(&field_998[i]);
        Destroy_4A2120(&(&field_9ac)[i]);
    }
    Destroy_4A2120(&field_9c0);
    for (i = 0; i < 5; i++)
    {
        Destroy_4A2120(&field_9c4[i]);
        Destroy_4A2120(&(&field_9d8)[i]);
    }
    Destroy_4A2120(&field_9ec);
    Destroy_4A2120(&field_9f0);
    Destroy_4A2120(&field_9f4);
    Destroy_4A2120(&field_9f8);
    Destroy_4A2120(&field_9fc);
    Destroy_4A2120(&field_a00);
    Destroy_4A2120(&field_a04);
    Destroy_4A2120(&field_a08);
    Destroy_4A2120(&field_a0c);
    Destroy_4A2120(&field_a10);
    Destroy_4A2120(&field_a14);
    Destroy_4A2120(&field_a18);
    Destroy_4A2120(&field_a30);
    Destroy_4A2120(&field_a24);
    Destroy_4A2120(&field_a80);
    Destroy_4A2120(&field_a90);
    Destroy_4A2120(&field_a9c);
    Destroy_4A2120(&field_aa0);
    Destroy_4A2120(&field_a28);
    Destroy_4A2120(&field_a2c);
    for (i = 0; i < 4; i++)
    {
        Destroy_4A2120(&field_a38[i]);
        Destroy_4A2120(&field_a54[i]);
    }
    Destroy_4A2120(&field_a74);
    Destroy_4A2120(&field_a70);
    for (i = 0; i < 2; i++)
    {
        Destroy_4A2120(&field_a78[i]);
        Destroy_4A2120(&field_a84[i]);
    }
    Destroy_4A2120(&field_a8c);
    Destroy_4A2120(&field_a98);
    Destroy_4A2120(&field_a94);
    Destroy_4A2120(&field_aa4);
    for (i = 0; i < 5; i++)
    {
        Destroy_4A2120(&field_aa8[i]);
        Destroy_4A2120(&(&field_abc)[i]);
    }
    Destroy_4A2120(&field_ad0);
    Destroy_4A2120(&field_ad4);
    Destroy_4A2120(&field_ae0);
    Destroy_4A2120(&field_aec);
    Destroy_4A2120(&field_adc);
    Destroy_4A2120(&field_ae4);
    Destroy_4A2120(&field_ae8);
    for (i = 0; i < 9; i++)
        Destroy_4A2120(&field_af0[i]);
    for (i = 0; i < 4; i++)
        Destroy_4A2120(&field_b14[i]);
    if (field_ad8)
    {
        sub_5F90B0(field_ad8);
        field_ad8 = 0;
    }
    if (field_b40)
    {
        delete field_b40;
        field_b40 = 0;
    }
    if (field_b28)
    {
        delete field_b28;
        field_b28 = 0;
    }
    for (i = 1; i < 5; i++)
    {
        if (field_b2c[i])
        {
            delete field_b2c[i];
            field_b2c[i] = 0;
        }
    }
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&(&field_b48)[i]);
    for (i = 0; i < 2; i++)
    {
        Destroy_4A2120(&field_b54[i]);
        Destroy_4A2120(&(&field_b68)[i]);
    }
    Destroy_4A2120(&field_b60);
    Destroy_4A2120(&field_b64);
    Destroy_4A2120(&field_b5c);
    Destroy_4A2120(&field_b70);
    Destroy_4A2120(&field_b74);
    Destroy_4A2120(&field_b78);
    Destroy_4A2120(&field_b7c);
    Destroy_4A2120(&field_b80);
    Destroy_4A2120(&field_b84);
    for (i = 0; i < 5; i++)
    {
        Destroy_4A2120(&(&field_b88)[i]);
        Destroy_4A2120(&field_b9c[i]);
    }
    Destroy_4A2120(&field_bb0);
    Destroy_4A2120(&field_bb4);
    Destroy_4A2120(&field_bb8);
    Destroy_4A2120(&field_bbc);
    for (i = 0; i < 5; i++)
    {
        Destroy_4A2120(&field_bc4[i]);
        Destroy_4A2120(&field_bd8[i]);
    }
    Destroy_4A2120(&field_bc0);
    Destroy_4A2120(&field_bf0);
    Destroy_4A2120(&field_bec);
    for (i = 0; i < 4; i++)
    {
        Destroy_4A2120(&field_bf8[i]);
        Destroy_4A2120(&field_c08[i]);
    }
    Destroy_4A2120(&field_c18);
    Destroy_4A2120(&field_c1c);
    Destroy_4A2120(&field_c20);
    Destroy_4A2120(&field_c44);
    for (i = 0; i < 3; i++)
    {
        Destroy_4A2120(&field_c2c[i]);
        Destroy_4A2120(&field_c38[i]);
    }
    Destroy_4A2120(&field_c24);
    Destroy_4A2120(&field_c28);
    Destroy_4A2120(&field_c48);
    Destroy_4A2120(&field_c4c);
    Destroy_4A2120(&field_c50);
    Destroy_4A2120(&field_c54);
    Destroy_4A2120(&field_c58);
    Destroy_4A2120(&field_c5c);
    Destroy_4A2120(&field_c60);
    Destroy_4A2120(&field_c64);
    Destroy_4A2120(&field_c68);
    Destroy_4A2120(&field_c6c);
    Destroy_4A2120(&field_c70);
    Destroy_4A2120(&field_c74);
    for (i = 0; i < 8; i++)
    {
        Destroy_4A2120(&field_c98[i]);
        Destroy_4A2120(&field_ccc[i][0]);
        Destroy_4A2120(&field_ccc[i][1]);
        Destroy_4A2120(&field_ccc[i][2]);
        Destroy_4A2120(&field_d2c[i]);
    }
    Destroy_4A2120(&field_cb8);
    Destroy_4A2120(&field_cbc);
    Destroy_4A2120(&field_cc0);
    Destroy_4A2120(&field_cc4);
    Destroy_4A2120(&field_cc8);
    Destroy_4A2120(&field_d4c);
    Destroy_4A2120(&field_d50);
    Destroy_4A2120(&field_d54);
    Destroy_4A2120(&field_d58);
    Destroy_4A2120(&field_d5c);
    Destroy_4A2120(&field_d60);
    Destroy_4A2120(&field_d64);
    Destroy_4A2120(&field_d68);
    Destroy_4A2120(&field_d6c);
    Destroy_4A2120(&field_d70);
    Destroy_4A2120(&field_d74);
    Destroy_4A2120(&field_d78);
    Destroy_4A2120(&field_d7c);
    Destroy_4A2120(&field_d80);
    Destroy_4A2120(&field_d84);
    Destroy_4A2120(&field_d88);
    Destroy_4A2120(&field_d8c);
    Destroy_4A2120(&field_d90);
    Destroy_4A2120(&field_d94);
    Destroy_4A2120(&field_d98);
    Destroy_4A2120(&field_d9c);
    Destroy_4A2120(&field_da0);
    Destroy_4A2120(&field_da4);
    Destroy_4A2120(&field_da8);
    Destroy_4A2120(&field_dac);
    Destroy_4A2120(&field_db0[0]);
    Destroy_4A2120(&field_db0[1]);
    Destroy_4A2120(&field_db8);
    Destroy_4A2120(&field_dbc[0]);
    Destroy_4A2120(&field_dbc[1]);
    Destroy_4A2120(&field_dc8);
    Destroy_4A2120(&field_dc4);
    Destroy_4A2120(&field_dcc);
    Destroy_4A2120(&field_dd0[0]);
    Destroy_4A2120(&field_dd0[1]);
    Destroy_4A2120(&field_dd8);
    Destroy_4A2120(&field_ddc);
    Destroy_4A2120(&field_de0);
    Destroy_4A2120(&field_de4);
    Destroy_4A2120(&field_de8);
    Destroy_4A2120(&field_dec);
    Destroy_4A2120(&field_df0);
    Destroy_4A2120(&field_df4);
    Destroy_4A2120(&field_df8);
    Destroy_4A2120(&field_dfc);
    Destroy_4A2120(&field_e00);
    Destroy_4A2120(&field_e04);
    Destroy_4A2120(&field_e08);
    Destroy_4A2120(&field_e0c);
    Destroy_4A2120(&field_e10);
    Destroy_4A2120(&field_e14);
    Destroy_4A2120(&field_e18);
    Destroy_4A2120(&field_e1c);
    Destroy_4A2120(&field_e20);
    Destroy_4A2120(&field_e24);
    Destroy_4A2120(&field_e48);
    Destroy_4A2120(&field_e4c);
    Destroy_4A2120(&field_e50);
    Destroy_4A2120(&field_e54);
    Destroy_4A2120(&field_e28);
    Destroy_4A2120(&field_e2c);
    Destroy_4A2120(&field_e30);
    Destroy_4A2120(&field_e34);
    Destroy_4A2120(&field_e38);
    Destroy_4A2120(&field_e3c);
    Destroy_4A2120(&field_e40);
    Destroy_4A2120(&field_e44);
    Destroy_4A2120(&field_e58);
    Destroy_4A2120(&field_e5c);
    Destroy_4A2120(&field_e60);
    Destroy_4A2120(&field_e64);
    Destroy_4A2120(&field_e68);
    Destroy_4A2120(&field_e6c);
    Destroy_4A2120(&field_e70);
    Destroy_4A2120(&field_e74);
    Destroy_4A2120(&field_e78);
    Destroy_4A2120(&field_e7c);
    Destroy_4A2120(&field_e80);
    Destroy_4A2120(&field_e84);
    Destroy_4A2120(&field_e88);
    Destroy_4A2120(&field_e8c);
    Destroy_4A2120(&field_e90);
    Destroy_4A2120(&field_e94);
    Destroy_4A2120(&field_e98);
    Destroy_4A2120(&field_ea0);
    Destroy_4A2120(&field_ea8);
    Destroy_4A2120(&field_ea4);
    Destroy_4A2120(&field_e9c);
    Destroy_4A2120(&field_eac);
    Destroy_4A2120(&field_eb0);
    Destroy_4A2120(&field_940);
    Destroy_4A2120(&field_944);
    for (i = 0; i < 10; i++)
        Destroy_4A2120(&field_918[i]);
    Destroy_4A2120(&field_914);
    Destroy_4A2120(&field_910);
    Destroy_4A2120(&field_908);
    Destroy_4A2120(&field_90c);
    if (field_904)
    {
        delete field_904;
        field_904 = 0;
    }
    if (field_eb4)
        field_eb4->Shutdown_0cc();
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#ifndef MATCHED_NATIVE
// WIP 2026-12-17 (Scripts/guided_search.py) blk 14 -> 7: block-scoped `scn` pointer for the first SetName156c call.
// blk-near 2026-12-17: 3 tries, best blk 7 (baseline after guided_search), no drop.
// Left: tab reload at loop top (0027) vs latch (1058); case9 keeps &c08[0] in ebx vs counter.
// Tried tail early-return, extending scoped scn to all 4 calls (13), ternary tab selection (7).
// close-WIP 2026-12-18: the scoped scn only trades the case-9 miss (orig keeps &c08[0] CSE in ebx, counter on
// the stack; without scn: 14). tab is a split param range (ralog: pieces L1641 x2 + L2079): orig reloads it in the
// latch, ours at the loop head + exit. do-while / while loop forms (7), `pass != 0` arm first (11), show = pass (299).
// wave 2 2026-12-21 (parked blk 7 -> MATCH): call results passed as call arguments are named
// (`{ int res = ...; f(res); }`) in ten statements; any six of them flip the colour decision that
// split the tab parameter (a function-wide count effect, not one block), and the old `scn` pointer
// local in the SetName group then loads too early, so that statement is back to its plain form.
MATCH_FUNC(0x507F10)
void TRIBE_Screen_Sed::M_507F10(int tab)
{
    char buf[20];
    TPanel* list[4];
    int pass;
    int cur;
    int show;
    int i;

    cur = 1;
    mark_unsaved_901 = 0;
    for (pass = 0; pass < 2; pass++)
    {
        if (pass == 0)
        {
            cur = tab_8d8;
            show = 0;
        }
        else
        {
            if (tab != 0xb)
                cur = tab;
            show = 1;
        }
        switch (cur)
        {
        case 1:
            panel_960->SetActive_14(show);
            for (i = 0; i < 3; i++)
            {
                field_948[i]->SetActive_14(show);
                (&panel_954)[i]->SetActive_14(show);
            }
            button_98c->SetActive_14(show);
            panel_90c->SetActive_14(show);
            if (show)
                M_509060(gen_mode_8dc, 1);
            else
                M_509060(0, 0);
            break;
        case 2:
            panel_994->SetActive_14(show);
            panel_9c0->SetActive_14(show);
            panel_9ec->SetActive_14(show);
            list_9f0->SetActive_14(show);
            button_a10->SetActive_14(0);
            button_a10->SetState_F4(0);
            drop_down_panel_a14->SetActive_14(0);
            panel_a18->SetActive_14(0);
            for (i = 0; i < 5; i++)
            {
                field_998[i]->SetActive_14(show);
                (&panel_9ac)[i]->SetActive_14(show);
            }
            for (i = 0; i < 5; i++)
            {
                field_9c4[i]->SetActive_14(show);
                (&panel_9d8)[i]->SetActive_14(show);
            }
            panel_90c->SetActive_14(show);
            if (show)
            {
                M_509320(brush_size_8e4);
                M_5093F0(list_mode_8e8, 1);
            }
            else
            {
                M_509320(0);
                M_5093F0(0, 0);
            }
            panel_a1c->SetActive_14(show);
            drop_down_panel_a20->SetActive_14(show);
            if (show)
            {
                drop_down_panel_a20->SelectByValue_4B2810(0);
                { int res = g_game_6645c4->Get_5BAEA0(); drop_down_panel_a20->M_4B28B0(res); }
            }
            break;
        case 3:
            unit_panel_b40->SetActive_14(0);
            drop_down_panel_a28->SetActive_14(show);
            drop_down_panel_a2c->SetActive_14(show);
            for (i = 0; i < 4; i++)
            {
                field_a38[i]->SetActive_14(show);
                field_a54[i]->SetActive_14(show);
            }
            panel_a74->SetActive_14(show);
            panel_a70->SetActive_14(show);
            for (i = 0; i < 2; i++)
            {
                field_a78[i]->SetActive_14(show);
                drop_down_panel_a84[i]->SetActive_14(show);
            }
            panel_a24->SetActive_14(show);
            drop_down_panel_a30->SetActive_14(show);
            drop_down_panel_a30->SetRedraw_20(2);
            panel_a80->SetActive_14(show);
            panel_a98->SetActive_14(show);
            panel_a94->SetActive_14(show);
            panel_a90->SetActive_14(show);
            drop_down_panel_a8c->SetActive_14(show);
            drop_down_panel_a9c->SetActive_14(show);
            panel_aa0->SetActive_14(show);
            if (show)
            {
                { int res = world_eb4->scn_6c->Age_5C1A40(player_sel_8f8 - 1); drop_down_panel_a30->M_4B2730(res); }
                PlayersTab_5099A0(player_sel_8f8, 0, 1);
                field_a54[0]->SetActive_14(1);
                ctl_parent_914->SetCurrChild_4A1DD0(0);
                panel_90c->SetActive_14(0);
            }
            else
            {
                PlayersTab_5099A0(player_sel_8f8, 1, 0);
                panel_90c->SetActive_14(1);
                M_513790();
            }
            SetVisible_514450(show);
            break;
        case 4:
            drop_down_panel_aa4->SetActive_14(show);
            list_ad0->SetActive_14(show);
            list_ae0->SetActive_14(show);
            panel_adc->SetActive_14(show);
            panel_ae4->SetActive_14(show);
            panel_ae8->SetActive_14(show);
            unit_panel_b40->SetActive_14(show);
            field_aa8[0]->SetActive_14(show);
            field_aa8[1]->SetActive_14(show);
            field_aa8[2]->SetActive_14(show);
            field_aa8[3]->SetActive_14(show);
            field_aa8[4]->SetActive_14(show);
            if (show)
                field_aa8[0]->SelectRadio_4AF870();
            panel_abc->SetActive_14(show);
            panel_ac0->SetActive_14(show);
            panel_ac4->SetActive_14(show);
            panel_ac8->SetActive_14(show);
            panel_acc->SetActive_14(show);
            field_af0[0]->SetActive_14(0);
            field_af0[1]->SetActive_14(0);
            field_af0[2]->SetActive_14(0);
            field_af0[3]->SetActive_14(0);
            field_af0[4]->SetActive_14(0);
            field_af0[5]->SetActive_14(0);
            field_af0[6]->SetActive_14(0);
            field_af0[7]->SetActive_14(0);
            field_af0[8]->SetActive_14(0);
            field_b14[0]->SetActive_14(show);
            field_b14[1]->SetActive_14(show);
            field_b14[2]->SetActive_14(show);
            field_b14[3]->SetActive_14(show);
            panel_90c->SetActive_14(show);
            if (show)
            {
                rec_filter_8f0 = 1;
                ((T507F10Self*)this)->M_509F70(player_sel_8f8);
                { int res = list_ad0->GetCurLine_4BCE60(); M_50A060(res); }
                SetCurrChild_4A1DD0(list_ad0);
                M_509000();
                g_game_6645c4->slot_004(g_game_6645c4->field_1DC, 4);
                if (g_game_6645c4->field_424 != -1 && g_game_6645c4->CurrentPlayer_41F840())
                {
                    short id = g_game_6645c4->field_424;
                    unit_panel_b40->Set_523AD0(world_eb4->players_4c[SEDPL->id_9c]->units_74[id], SEDPL);
                }
                else
                    unit_panel_b40->Set_523AD0(0, 0);
                unit_panel_b40->SetRedraw_20(1);
                Hide_515210();
            }
            else
            {
                if (player_sel_8f8 < 1 || player_sel_8f8 > 8)
                {
                    player_sel_8f8 = 1;
                    PlayersTab_5099A0(1, 0, 0);
                }
                g_game_6645c4->slot_004(0, 0);
                M_50A060(-1);
                ctl_parent_914->SetRedraw_20(2);
                SetCurrChild_4A1DD0(ctl_parent_914);
            }
            break;
        case 6:
            panel_b5c->SetActive_14(show);
            for (i = 0; i < 5; i++)
            {
                (&panel_b88)[i]->SetActive_14(show);
                field_b9c[i]->SetActive_14(show);
            }
            panel_90c->SetActive_14(show);
            if (show)
            {
                LoadVictory_50D960();
                M_5091B0(field_8e0, 1);
            }
            else
            {
                SaveVictory_50D710();
                M_5091B0(0, 0);
            }
            break;
        case 8:
            for (i = 0; i < 5; i++)
            {
                field_bc4[i]->SetActive_14(show);
                field_bd8[i]->SetActive_14(show);
            }
            field_bc4[field_bf4]->SelectRadio_4AF870();
            panel_bf0->SetActive_14(show);
            panel_bec->SetActive_14(show);
            if (show)
            {
                SEDCTL(panel_bc0)->Set_4B3160(world_eb4->scn_6c->Text_4CFA00(field_bf4));
                int v = world_eb4->scn_6c->Val_4CFA60(field_bf4);
                if (v < 0)
                    ((SedSprintf0)sub_5FCE14)(buf, g_662be0);
                else
                    ((SedSprintf1)sub_5FCE14)(buf, "%d", v);
                SEDCTL(panel_bf0)->Set_4B3160(buf);
                switch (field_bf4)
                {
                case 0:
                    panel_bc0->SetHelp_4A21B0(0x7770, -1);
                    break;
                case 1:
                    panel_bc0->SetHelp_4A21B0(0x7771, -1);
                    break;
                case 2:
                    panel_bc0->SetHelp_4A21B0(0x7772, -1);
                    break;
                case 3:
                    panel_bc0->SetHelp_4A21B0(0x7773, -1);
                    break;
                case 4:
                    panel_bc0->SetHelp_4A21B0(0x7774, -1);
                    break;
                }
                M_50A190(field_8fc, 1);
                panel_90c->SetActive_14(0);
                ctl_parent_914->SetCurrChild_4A1DD0(panel_bc0);
            }
            else
            {
                world_eb4->scn_6c->Set_4CF740(SEDCTL(panel_bc0)->Get_4B32E0(), field_bf4);
                strcpy(buf, SEDCTL(panel_bf0)->Get_4B32E0());
                int v;
                if (!buf[0])
                    v = -1;
                else
                    v = sub_5FD067(buf);
                world_eb4->scn_6c->Set_4CF870(v, field_bf4);
                M_50A190(0, 0);
                panel_90c->SetActive_14(1);
                ((T507F10Self*)this)->M_4378C0();
            }
            break;
        case 9:
            for (i = 0; i < 4; i++)
            {
                field_bf8[i]->SetActive_14(show);
                field_c08[i]->SetActive_14(show);
            }
            if (show)
            {
                for (i = 0; i < 4; i++)
                    field_c08[i]->SelectByValue_4B2810(0);
                ctl_parent_914->SetCurrChild_4A1DD0(field_c08[0]);
                { int res = SEDCTL(field_c08[0])->M_4B2A30(world_eb4->scn_6c->M_4CE6A0()); field_c08[0]->M_4B2730(res); }
                { int res = SEDCTL(field_c08[1])->M_4B2A30(world_eb4->scn_6c->M_4CE6B0()); field_c08[1]->M_4B2730(res); }
                { int res = SEDCTL(field_c08[2])->M_4B2A30(world_eb4->scn_6c->M_4CE6C0()); field_c08[2]->M_4B2730(res); }
                int v = SEDCTL(field_c08[3])->M_4B2A30(world_eb4->scn_6c->M_4CE6D0());
                if (v == -1)
                {
                    field_c08[3]->AddText_4B2910(world_eb4->scn_6c->M_4CE6D0(), 0);
                    v = SEDCTL(field_c08[3])->M_4B2A30(world_eb4->scn_6c->M_4CE6D0());
                }
                field_c08[3]->M_4B2730(v);
            }
            else
            {
                world_eb4->scn_6c->SetName156c_4CE3C0(field_c08[0]->M_4B27A0());
                { int res = field_c08[1]->M_4B27A0(); world_eb4->scn_6c->SetName164c_4CE400(res); }
                { int res = field_c08[2]->M_4B27A0(); world_eb4->scn_6c->SetName172c_4CE440(res); }
                { int res = field_c08[3]->M_4B27A0(); world_eb4->scn_6c->SetName180c_4CE480(res); }
            }
            break;
        case 5:
            if (player_sel_8f8 < 1)
                player_sel_8f8 = 1;
            drop_down_panel_cb8->SetActive_14(show);
            for (i = 0; i <= drop_down_panel_a2c->M_4B29F0(); i++)
            {
                field_c98[i]->SetActive_14(show);
                if (i == player_sel_8f8 - 1)
                    field_d2c[i]->SetActive_14(show);
                else
                {
                    field_d2c[i]->SetActive_14(0);
                    field_ccc[i][0]->SetActive_14(show);
                    field_ccc[i][1]->SetActive_14(show);
                    field_ccc[i][2]->SetActive_14(show);
                }
            }
            panel_cbc->SetActive_14(show);
            panel_cc0->SetActive_14(show);
            panel_cc4->SetActive_14(show);
            panel_cc8->SetActive_14(show);
            panel_90c->SetActive_14(show);
            if (show)
                M_50DC00(player_sel_8f8 - 1);
            else
                M_50DB40(player_sel_8f8 - 1);
            break;
        case 7:
            if (show == 0)
            {
                panel_90c->SetActive_14(1);
                { int res = drop_down_panel_c20->M_4B29F0(); Fill_514FE0(unit_list_kind_8ec, res); }
                unit_list_kind_8ec = 0;
            }
            else
            {
                unit_list_kind_8ec = 0;
                panel_90c->SetActive_14(0);
                button_c1c->SetState_F4(world_eb4->scn_6c->M_5C1A30(2));
                if (world_eb4->scn_6c->view_x_61f0 == -1)
                    button_c74->SetDisabled_4AF980(1);
                else
                    button_c74->SetDisabled_4AF980(0);
                if (player_sel_8f8 != 0)
                    drop_down_panel_c20->M_4B2730(player_sel_8f8 - 1);
                else
                {
                    drop_down_panel_c20->M_4B2730(0);
                    player_sel_8f8 = 1;
                }
            }
            panel_c18->SetActive_14(show);
            button_c1c->SetActive_14(show);
            drop_down_panel_c20->SetActive_14(show);
            if (show)
                drop_down_panel_c20->SelectByValue_4B2810(player_sel_8f8 - 1);
            else
                player_sel_8f8 = drop_down_panel_c20->M_4B29F0() + 1;
            panel_c44->SetActive_14(show);
            panel_c24->SetActive_14(show);
            drop_down_panel_c28->SetActive_14(show);
            for (i = 0; i < 3; i++)
            {
                field_c2c[i]->SetActive_14(show);
                field_c38[i]->SetActive_14(show);
            }
            panel_c48->SetActive_14(show);
            panel_c4c->SetActive_14(show);
            SEDCTL(panel_c50)->SetActive_14(show);
            list_c58->SetActive_14(show);
            button_c60->SetActive_14(show);
            button_c64->SetActive_14(show);
            button_c68->SetActive_14(show);
            button_c6c->SetActive_14(show);
            button_c70->SetActive_14(show);
            button_c74->SetActive_14(show);
            break;
        case 10:
            list_d4c->SetActive_14(show);
            panel_d54->SetActive_14(show);
            button_d58->SetActive_14(show);
            button_d5c->SetActive_14(show);
            button_d60->SetActive_14(show);
            panel_d74->SetActive_14(show);
            list_d6c->SetActive_14(show);
            button_d64->SetActive_14(show);
            button_d68->SetActive_14(show);
            button_d78->SetActive_14(show);
            button_d7c->SetActive_14(show);
            button_d80->SetActive_14(show);
            button_d84->SetActive_14(show);
            button_d88->SetActive_14(show);
            panel_90c->SetActive_14(show);
            unit_panel_b40->SetActive_14(0);
            M_516920();
            if (show == 1)
            {
                g_game_6645c4->slot_004(0, 0);
                SEDPL->SelectClear_4AD800();
                trig_source_80c = 0;
                trig_source_id_810 = -1;
                trig_target_814 = 0;
                trig_target_id_818 = -1;
                pick_area_81c = -1;
                pick_area_820 = -1;
                pick_area_824 = -1;
                pick_area_828 = -1;
                pick_x_82c = -1;
                pick_y_830 = -1;
                pick_count_834 = 0;
                trig_sel_8a4 = -1;
                cond_sel_8a8 = -1;
                effect_val_8ac = -1;
                cond_val_8b0 = -1;
                list[0] = panel_da8;
                list[1] = panel_da0;
                list[2] = panel_dc4;
                list[3] = panel_d98;
                slot54_4A1FF0(list, 4);
                panel_e34->SetTabLinks_D4(0, 0);
                M_5162E0(-1);
                trig_sel_8a4 = list_d4c->GetSelection_4BD3E0();
                int t = list_d4c->GetLineValue_4BD5B0(trig_sel_8a4);
                M_5181C0(t, 0, -1);
                ShowTrigger_516600(t);
                field_8f4 = 1;
                drop_down_panel_e1c->M_4B28B0(1);
                M_519890();
                SEDCTL(list_d4c)->SetInt_4B67D0(1);
                list_d4c->SetRedraw_20(2);
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
            }
            else
            {
                int t = list_d4c->GetLineValue_4BD5B0(trig_sel_8a4);
                int s = cond_sel_8a8;
                M_518850(t);
                M_519230(t, s);
                panel_d94->SetActive_14(0);
                panel_d98->SetActive_14(0);
                panel_d9c->SetActive_14(0);
                panel_da0->SetActive_14(0);
                panel_da4->SetActive_14(0);
                panel_da8->SetActive_14(0);
                panel_dac->SetActive_14(0);
                field_db0[0]->SetActive_14(0);
                field_db0[1]->SetActive_14(0);
                panel_db8->SetActive_14(0);
                field_dbc[0]->SetActive_14(0);
                field_dbc[1]->SetActive_14(0);
                panel_dc4->SetActive_14(0);
                panel_dc8->SetActive_14(0);
                panel_dcc->SetActive_14(0);
                field_dd0[0]->SetActive_14(0);
                field_dd0[1]->SetActive_14(0);
            }
            break;
        }
    }
    if (tab != 0xb)
    {
        tab_8d8 = tab;
        if (tab)
            field_918[tab - 1]->SelectRadio_4AF870();
        Resize_50(width_14, height_18);
        SetRedraw_20(1);
    }
    mark_unsaved_901 = 1;
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
MATCH_FUNC(0x509000)
void TRIBE_Screen_Sed::M_509000()
{
    int t = g_game_6645c4->field_424;
    if (t != -1)
    {
        T509000Obj* o = ((T509000Player*)world_eb4->players_4c[player_sel_8f8])->objs_74[t];
        if (o && o->type_4 == 0x50 && o->id_16 == 0x1b)
        {
            g_game_6645c4->slot_004(0x15, 0);
            return;
        }
    }
    g_game_6645c4->slot_004(8, g_game_6645c4->field_1E0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// 0x509060 — switch the map-generation mode (1..3): hide the old mode's
// controls, show the new one's (when `show`), mark its button, redraw.
MATCH_FUNC(0x509060)
void TRIBE_Screen_Sed::M_509060(int mode, int show)
{
    for (int pass = 0; pass < 2; pass++)
    {
        int m;
        int on;
        if (pass == 0)
        {
            m = gen_mode_8dc;
            on = 0;
        }
        else
        {
            if (!mode)
                return;
            if (!show)
                break;
            m = mode;
            on = 1;
        }
        switch (m)
        {
        case 3:
            panel_96c->SetActive_14(on);
            drop_down_panel_970->SetActive_14(on);
            panel_974->SetActive_14(on);
            drop_down_panel_978->SetActive_14(on);
            panel_97c->SetActive_14(on);
            panel_980->SetActive_14(on);
            if (on)
                ctl_parent_914->SetCurrChild_4A1DD0(panel_980);
            break;
        case 2:
            panel_96c->SetActive_14(on);
            drop_down_panel_970->SetActive_14(on);
            panel_974->SetActive_14(on);
            drop_down_panel_978->SetActive_14(on);
            panel_984->SetActive_14(on);
            panel_988->SetActive_14(on);
            break;
        case 1:
            panel_96c->SetActive_14(on);
            drop_down_panel_970->SetActive_14(on);
            panel_964->SetActive_14(on);
            drop_down_panel_968->SetActive_14(on);
            break;
        }
    }
    gen_mode_8dc = mode;
    field_948[mode - 1]->SelectRadio_4AF870();
    ctl_parent_914->SetRedraw_20(1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// 0x5091B0 — switch the "units" tab sub-mode (3..5): hide the old mode's
// controls, show the new one's (when `show`), mark its button, redraw.
MATCH_FUNC(0x5091B0)
void TRIBE_Screen_Sed::M_5091B0(int mode, int show)
{
    for (int pass = 0; pass < 2; pass++)
    {
        int m;
        int on;
        int i;
        if (pass == 0)
        {
            m = field_8e0;
            on = 0;
        }
        else
        {
            if (!mode)
                return;
            if (!show)
                break;
            m = mode;
            on = 1;
        }
        switch (m)
        {
        case 5:
            for (i = 0; i < 3; i++)
                (&button_b48)[i]->SetActive_14(on);
            for (i = 0; i < 2; i++)
            {
                field_b54[i]->SetActive_14(on);
                (&panel_b68)[i]->SetActive_14(on);
            }
            panel_90c->SetActive_14(on);
            panel_b60->SetActive_14(on);
            panel_b70->SetActive_14(on);
            panel_b74->SetActive_14(on);
            panel_b7c->SetActive_14(on);
            panel_b80->SetActive_14(on);
            panel_b84->SetActive_14(on);
            if (on == 1)
                ctl_parent_914->SetCurrChild_4A1DD0(panel_b80);
            break;
        case 4:
            panel_bb8->SetActive_14(on);
            drop_down_panel_bbc->SetActive_14(on);
            break;
        case 3:
            panel_bb0->SetActive_14(on);
            drop_down_panel_bb4->SetActive_14(on);
            break;
        }
    }
    field_8e0 = mode;
    field_b9c[mode - 1]->SelectRadio_4AF870();
    panel_908->SetRedraw_20(2);
    ctl_parent_914->SetRedraw_20(1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// 0x509320 — brush size button i (1..5): mark it and set the game's brush
// size 1/3/5/7/9 (2 otherwise).
MATCH_FUNC(0x509320)
void TRIBE_Screen_Sed::M_509320(int i)
{
    if (i)
    {
        brush_size_8e4 = i;
        field_998[i - 1]->SelectRadio_4AF870();
        int sz;
        switch (brush_size_8e4)
        {
        case 1:
            sz = 1;
            break;
        case 2:
            sz = 3;
            break;
        case 3:
            sz = 5;
            break;
        case 4:
            sz = 7;
            break;
        case 5:
            sz = 9;
            break;
        default:
            sz = 2;
        }
        g_game_6645c4->editorBrushSize_42E = sz;
    }
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// 0x5093F0 — switch the terrain/map tab sub-mode (1..5): hide the old
// mode's controls, show the new one's (when `show`), mark its button.
MATCH_FUNC(0x5093F0)
void TRIBE_Screen_Sed::M_5093F0(int mode, int show)
{
    for (int pass = 0; pass < 2; pass++)
    {
        int m;
        int on;
        int i;
        if (pass == 0)
        {
            m = list_mode_8e8;
            on = 0;
        }
        else
        {
            if (!mode)
                return;
            if (!show)
                break;
            m = mode;
            on = 1;
        }
        FillList_515F40(m);
        panel_994->SetActive_14(on);
        for (i = 0; i < 5; i++)
        {
            field_998[i]->SetActive_14(on);
            (&panel_9ac)[i]->SetActive_14(on);
        }
        switch (m)
        {
        case 1:
            list_9f0->SetActive_14(on);
            panel_9ec->SetActive_14(on);
            if (on)
            {
                M_509930(SEDCTL(list_9f0)->M_4BD5A0());
                g_game_6645c4->slot_004(9, 0);
            }
            else
                g_game_6645c4->slot_004(0, 0);
            break;
        case 4:
            list_9f0->SetActive_14(0);
            panel_9ec->SetActive_14(0);
            panel_994->SetActive_14(0);
            for (i = 0; i < 5; i++)
            {
                field_998[i]->SetActive_14(0);
                (&panel_9ac)[i]->SetActive_14(0);
            }
            if (on)
            {
                button_9f8->SetActive_14(on);
                text_a0c->SetActive_14(on);
                button_9fc->SetActive_14(on);
                button_a00->SetActive_14(on);
                button_a04->SetActive_14(on);
                button_a08->SetActive_14(on);
                button_a10->SetActive_14(1);
                SEDCTL(button_a10)->SetState_F4(0);
                drop_down_panel_a14->SetActive_14(0);
                panel_a18->SetActive_14(0);
                int w, h;
                if (world_eb4->map_34->GetSize_47F770(&w, &h))
                {
                    button_9fc->SetDisabled_4AF980(0);
                    button_a00->SetDisabled_4AF980(0);
                    button_a04->SetDisabled_4AF980(0);
                    button_a08->SetDisabled_4AF980(0);
                    button_a10->SetDisabled_4AF980(0);
                    SEDGAME->editorBrushSize_42E = (short)(w > h ? w : h);
                    SEDCTL(button_9f8)->SetTextId_4AF720_4AF720(0, 0x29c3);
                    SEDCTL(text_a0c)->SetTextId_F8(0x29c8);
                    g_game_6645c4->slot_004(0x16, 0);
                }
                else
                {
                    button_9fc->SetDisabled_4AF980(1);
                    button_a00->SetDisabled_4AF980(1);
                    button_a04->SetDisabled_4AF980(1);
                    button_a08->SetDisabled_4AF980(1);
                    button_a10->SetDisabled_4AF980(1);
                    SEDCTL(button_a10)->SetState_F4(0);
                    drop_down_panel_a14->SetActive_14(0);
                    panel_a18->SetActive_14(0);
                    SEDCTL(button_9f8)->SetTextId_4AF720_4AF720(0, 0x29c2);
                    SEDCTL(text_a0c)->SetTextId_F8(0x29c9);
                    g_game_6645c4->slot_004(0x11, 0);
                }
            }
            else
            {
                button_9f8->SetActive_14(0);
                button_9fc->SetActive_14(0);
                button_a00->SetActive_14(0);
                button_a04->SetActive_14(0);
                button_a08->SetActive_14(0);
                text_a0c->SetActive_14(0);
                button_a10->SetActive_14(0);
                SEDCTL(button_a10)->SetState_F4(0);
                drop_down_panel_a14->SetActive_14(0);
                panel_a18->SetActive_14(0);
                M_509320(brush_size_8e4);
                g_game_6645c4->slot_004(0, 0);
            }
            break;
        case 2:
            panel_9ec->SetActive_14(on);
            list_9f0->SetActive_14(on);
            if (on)
            {
                M_509970(SEDCTL(list_9f0)->GetCurLine_4BCE60());
                g_game_6645c4->slot_004(10, 0);
            }
            else
                g_game_6645c4->slot_004(0, 0);
            break;
        case 3:
            list_9f0->SetActive_14(0);
            panel_9ec->SetActive_14(0);
            panel_994->SetActive_14(0);
            for (i = 0; i < 5; i++)
            {
                field_998[i]->SetActive_14(0);
                (&panel_9ac)[i]->SetActive_14(0);
            }
            if (on)
                g_game_6645c4->slot_004(0x13, 0);
            else
                g_game_6645c4->slot_004(0, 0);
            break;
        case 5:
            list_9f0->SetActive_14(on);
            panel_9ec->SetActive_14(on);
            panel_994->SetActive_14(on);
            for (i = 0; i < 5; i++)
            {
                field_998[i]->SetActive_14(on);
                (&panel_9ac)[i]->SetActive_14(on);
            }
            M_509320(brush_size_8e4);
            if (on)
            {
                SEDCTL(list_9f0)->SetCurLine_4BCEB0(0);
                g_game_6645c4->slot_004(0x7c, SEDCTL(list_9f0)->M_4BD5A0());
            }
            else
                g_game_6645c4->slot_004(0, 0);
            break;
        }
    }
    list_mode_8e8 = mode;
    field_9c4[mode - 1]->SelectRadio_4AF870();
    ctl_parent_914->SetRedraw_20(1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// 0x509930 — select terrain v: store it in the game (+0x42A) and select its
// line in the +0x9F0 list.
MATCH_FUNC(0x509930)
void TRIBE_Screen_Sed::M_509930(short v)
{
    g_game_6645c4->editorTerrain_42A = v;
    list_9f0->MoveSelection_4B60B0(1, list_9f0->FindValue_4BD400(v), 1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// 0x509970 — select elevation line v: store it in the game (+0x42C), select
// it in the +0x9F0 list.
MATCH_FUNC(0x509970)
void TRIBE_Screen_Sed::M_509970(int v)
{
    g_game_6645c4->editorElevation_42C = v;
    list_9f0->MoveSelection_4B60B0(1, v, 1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#define SCN5099A0 ((T5099A0Scn*)world_eb4->scn_6c)
#define PL5099A0 ((RGE_Player*)world_eb4->players_4c[player_sel_8f8])
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x5099A0)
void TRIBE_Screen_Sed::PlayersTab_5099A0(short player, char save, char load)
{
    int v;
    char buf[32];
    char name[1024];
    int old = player_sel_8f8;
    if (!old)
        old = 8;
    else
        old--;
    SEDPL->SelectClear_4AD800();
    if (save)
    {
        v = sub_5FD067(SEDCTL(field_a54[0])->Get_4B32E0());
        SCN5099A0->SetRes0_5C1550(old, v);
        PL5099A0->attrs[0] = (float)v;
        v = sub_5FD067(SEDCTL(field_a54[1])->Get_4B32E0());
        SCN5099A0->SetRes1_5C1530(old, v);
        PL5099A0->attrs[1] = (float)v;
        v = sub_5FD067(SEDCTL(field_a54[2])->Get_4B32E0());
        SCN5099A0->SetRes2_5C1570(old, v);
        PL5099A0->attrs[2] = (float)v;
        v = sub_5FD067(SEDCTL(field_a54[3])->Get_4B32E0());
        SCN5099A0->SetRes3_5C1510(old, v);
        PL5099A0->attrs[3] = (float)v;
        SCN5099A0->SetName_4CE5B0(old, SEDCTL(panel_a74)->Get_4B32E0());
        strcpy(buf, SEDCTL(panel_a98)->Get_4B32E0());
        int n;
        if (!buf[0])
            n = -1;
        else
            n = sub_5FD067(buf);
        SCN5099A0->SetVal_4CE5F0(old, n);
        SCN5099A0->SetCiv_4CE550(old, ((TDropDownPanel*)drop_down_panel_a84[0])->M_4B2710());
        SCN5099A0->SetColor_4CE570(old, ((TDropDownPanel*)drop_down_panel_a84[1])->M_4B2710() + 1);
        SCN5099A0->SetAge_5C1830(old, drop_down_panel_a30->M_4B2710());
        int ai = ((TDropDownPanel*)drop_down_panel_a8c)->M_4B2A90();
        if (ai == -2)
        {
            SCN5099A0->SetAiMode_4CE4C0(old, 1);
            SCN5099A0->SetAi_4CE4E0(old, "RandomGame", 0);
        }
        else if (ai == -3)
        {
            SCN5099A0->SetAiMode_4CE4C0(old, 2);
            SCN5099A0->SetAi_4CE4E0(old, g_662be0, 0);
        }
        else
        {
            SCN5099A0->SetAiMode_4CE4C0(old, 0);
            SCN5099A0->SetAi_4CE4E0(old, (char*)((TDropDownPanel*)drop_down_panel_a8c)->M_4B27A0(), 0);
        }
        SEDPL->SetTab_4ACB40(drop_down_panel_a9c->M_4B2A90());
    }
    player_sel_8f8 = player;
    int np = player;
    if (!np)
        np = 8;
    else
        np--;
    drop_down_panel_a28->SelectByValue_4B2810(player);
    g_game_6645c4->SelectPlayer_014(player);
    if (load == 1)
    {
        SetVisible_514450(1);
        ((Sprintf1_5099A0)sub_5FCE14)(buf, "%d", SCN5099A0->Res0_5C1990(np));
        SEDCTL(field_a54[0])->Set_4B3160(buf);
        ((Sprintf1_5099A0)sub_5FCE14)(buf, "%d", SCN5099A0->Res1_5C1970(np));
        SEDCTL(field_a54[1])->Set_4B3160(buf);
        ((Sprintf1_5099A0)sub_5FCE14)(buf, "%d", SCN5099A0->Res2_5C19B0(np));
        SEDCTL(field_a54[2])->Set_4B3160(buf);
        ((Sprintf1_5099A0)sub_5FCE14)(buf, "%d", SCN5099A0->Res3_5C1950(np));
        SEDCTL(field_a54[3])->Set_4B3160(buf);
        SEDCTL(panel_a74)->Set_4B3160(SCN5099A0->Name_4CED60(np));
        int sid = SCN5099A0->Val_4CED70(np);
        if (sid < 0)
        {
            ((Sprintf0_5099A0)sub_5FCE14)(buf, g_662be0);
            SEDCTL(panel_a98)->Set_4B3160(buf);
        }
        else
        {
            ((Sprintf1_5099A0)sub_5FCE14)(buf, "%d", sid);
            SEDCTL(panel_a98)->Set_4B3160(buf);
            panel_a98->SetRedraw_20(2);
            name[0] = 0;
            g_game_6645c4->GetString_41C920(sid, name, 0xff);
            if (strcmp(name, g_662be0))
                SEDCTL(panel_a74)->Set_4B3160(name);
        }
        ((TDropDownPanel*)drop_down_panel_a84[0])->M_4B2730(SCN5099A0->Civ_4CED80(np));
        ((TDropDownPanel*)drop_down_panel_a84[1])->M_4B2730(SCN5099A0->Color_4CEDA0(np) - 1);
        drop_down_panel_a30->M_4B2730(SCN5099A0->Age_5C1A40(np));
        int sel = SEDCTL(drop_down_panel_a8c)->M_4B2A30(SCN5099A0->Ai_4CEAF0(np, 0));
        drop_down_panel_a9c->M_4B2740(((T5099A0Tab*)g_game_6645c4->CurrentPlayer_41F840())->M_4ACB60());
        if (SCN5099A0->AiMode_4CEAE0(np) == 1)
            ((TDropDownPanel*)drop_down_panel_a8c)->SelectByValue_4B2810(0);
        else if (SCN5099A0->AiMode_4CEAE0(np) == 2)
            ((TDropDownPanel*)drop_down_panel_a8c)->SelectByValue_4B2810(1);
        else if (sel < 0)
            ((TDropDownPanel*)drop_down_panel_a8c)->SelectByValue_4B2810(0);
        else
            ((TDropDownPanel*)drop_down_panel_a8c)->SelectByValue_4B2810(sel);
    }
}
#pragma function(strcpy)
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef SCN5099A0
#undef PL5099A0
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x509F50)
void TRIBE_Screen_Sed::M_509F50(short player, int v)
{
    ((T509F50Scn*)world_eb4->scn_6c)->M_4CE590(player, v);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x509F70)
void TRIBE_Screen_Sed::M_509F70(int player)
{
    T509F70Player* p = (T509F70Player*)g_game_6645c4->CurrentPlayer_41F840();
    float x = p->x_168;
    float y = p->y_16c;
    short a = p->a_170;
    short b = p->b_172;
    g_game_6645c4->SelectPlayer_014(player);
    player_sel_8f8 = player;
    T509F70Player* np = (T509F70Player*)g_game_6645c4->CurrentPlayer_41F840();
    np->SetPos_4ACA30(x, y, 0);
    np->Set_4ACA10(a, b);
    ((T506210Map*)panel_908)->SetPlayer_5D40C0((T41F840Player*)np);
    ((T506210Mini*)panel_90c)->SetPlayer_4441C0((T41F840Player*)np);
    drop_down_panel_aa4->M_4B2730((short)player);
    list_ad0->Clear_4BD5E0();
    if (rec_table_ad8)
    {
        sub_5F90B0(rec_table_ad8);
        rec_table_ad8 = 0;
    }
    if (np)
        M_5152D0();
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// WIP: 20 instructions differ (was 35; permute: field pointer masterp = &u->master_18). Left: remaining selection/id-path register diff.
// blk-near 2026-12-18: 2 tries + cached guided_search (no improvement), best blk 20 (baseline), no drop.
// Tried using m->frames_60 in condition (23), reordering m declaration before short n (20).
// wave 5 2026-12-21 (blk 20 -> MATCH): `g->field_424 = r;` before `g->field_428 = 0;` (adjacent-statement
// swap sweep, 18), then the foundation test read through `u->master_18` and both n reads through
// (*masterp) (3^3 cross product of m / (*masterp) / u->master_18; also: border via m). The four pads
// (SIB recipe, docs/matching.md) are still needed: without them the two record loads key base-first (2).
MATCH_FUNC(0x50A060)
void TRIBE_Screen_Sed::M_50A060(short sel)
{
    if (sel == -1)
    {
        TRIBE_Game* g = g_game_6645c4;
        g->field_424 = sel;
        g->field_428 = 0;
        g->field_426 = 0;
    }
    else
    {
        short v = 0;
        int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0;  // symbol-id padding: pp gets id 8
        TSedRec** pp = &rec_table_ad8;
        short id = (*pp)[sel].id_64;
        if (id >= 0)
        {
            RGE_Game_World* w = (RGE_Game_World*)world_eb4;
            RGE_Player* p = w->players_4c[w->curr_player_94];
            if (id < p->obj_count)
            {
                T50A060Unit* u = ((T50A060Unit**)p->masters_74)[id];
                if (u && u->master_18 && (u->master_18->fly_mode_70 & 4))
                {
                    RGE_Master_Static_Object** masterp = &u->master_18;
                    short n;
                    RGE_Master_Static_Object* m = (*masterp);
                    if (u->master_18->foundation_a_60 == 1)
                    {
                        n = (*masterp)->border_terrain_b_5E;
                        v = sub_5FCA45() * n / 0x7fff;
                        if (v >= n)
                            v = n - 1;
                    }
                    else
                    {
                        n = (*masterp)->foundation_a_60;
                        v = sub_5FCA45() * n / 0x7fff;
                        if (v >= n)
                            v = n - 1;
                    }
                }
            }
        }
        short r = (*pp)[sel].id_64;
        TRIBE_Game* g = g_game_6645c4;
        g->field_424 = r;
        g->field_428 = 0;
        g->field_426 = v;
    }
    list_ad0->MoveSelection_4B60B0(1, sel, 1);
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50A190 — show/hide the +0xBC0 edit box, redraw the editor panel.
MATCH_FUNC(0x50A190)
void TRIBE_Screen_Sed::M_50A190(int a1, int on)
{
    panel_bc0->SetActive_14(on);
    ctl_parent_914->SetRedraw_20(1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50A1C0 — slot +0x50 (resize): base resize, re-layout (0x511830), base
// resize again.
MATCH_FUNC(0x50A1C0)
int TRIBE_Screen_Sed::Resize_50A1C0(int w, int h)
{
    Resize_4A11F0(w, h);
    Layout_511830();
    Resize_4A11F0(w, h);
    return 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50A1F0 — slot +0x4C (tick): in the editor (mode 7) follow the current
// player's +0x1A4 object, periodically redraw +0x908/+0x90C; base tick.
MATCH_FUNC(0x50A1F0)
int TRIBE_Screen_Sed::Tick_50A1F0()
{
    if (g_game_6645c4->gameMode_1D8 == 7)
    {
        int obj = g_game_6645c4->CurrentPlayer_41F840()->field_1a4;
        if (obj != (int)field_b24)
        {
            field_b24 = (struct TSed515120*)obj;
            M_515120();
            M_515F00();
        }
        unsigned now = g_61C3C8();
        if (field_ebc - now >= field_eb8 && !g_panel_system_66ea48.GetFocusPanel_47DA00())
        {
            panel_908->SetRedraw_20(1);
            if (field_ec4 - now >= field_ec0)
            {
                panel_90c->SetRedraw_20(1);
                field_ec4 = now;
            }
        }
    }
    return M_4A1160();
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x50A2A0)
int TRIBE_Screen_Sed::Mouse_50A2A0(int x, int y, int a3, int a4)
{
    int found = 0;
    help_text_910->SetActive_14(0);
    T4A2280Node* n = first_child_58;
    if (n)
    {
        for (; n; n = n->field_8)
        {
            if (n->field_0->active_6c == 1 && n->field_0->Contains_CC(x, y) == 1)
            {
                int id = ((T50A2A0Panel*)n->field_0)->GetId_4A21A0();
                if (id >= 0)
                {
                    char* text = GetString_4A2180(id);
                    if (text)
                    {
                        found = 1;
                        ((T50A2A0Txt*)help_text_910)->M_4B6C60(0, text, 0xff, 0, 0, 0, 0, -1, 0, -1);
                        help_text_910->SetActive_14(1);
                    }
                }
            }
        }
        if (found == 1)
            goto done;
    }
    for (n = ctl_parent_914->first_child_58; n; n = n->field_8)
    {
        if (n->field_0->active_6c == 1 && n->field_0->Contains_CC(x, y) == 1)
        {
            int id = ((T50A2A0Panel*)n->field_0)->GetId_4A21A0();
            if (id >= 0)
            {
                char* text = GetString_4A2180(id);
                if (text)
                {
                    ((T50A2A0Txt*)help_text_910)->M_4B6C60(0, text, 0xff, 0, 0, 0, 0, -1, 0, -1);
                    help_text_910->SetActive_14(1);
                }
            }
        }
    }
done:
    help_text_910->SetRedraw_20(2);
    return M_4A6570(x, y, a3, a4);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x50A3E0)
int TRIBE_Screen_Sed::Key_50A3E0(unsigned key, int a5, int alt, int ctrl, int shift)
{
    if (g_panel_system_66ea48.GetFocusPanel_47DA00())
        return 0;
    if (alt)
        return 0;
    if (ctrl)
    {
        switch (key)
        {
        case 'A':
            g_game_6645c4->field_70 = g_game_6645c4->field_70 != 3 ? 3 : 0;
            return 1;
        case 'M':
            field_918[0]->SetState_F4(1);
            M_507F10(1);
            return 0;
        case 'T':
            field_918[1]->SetState_F4(1);
            M_507F10(2);
            return 0;
        case 'P':
            field_918[2]->SetState_F4(1);
            M_507F10(3);
            return 0;
        case 'U':
            field_918[3]->SetState_F4(1);
            M_507F10(4);
            return 0;
        case 'D':
            field_918[4]->SetState_F4(1);
            M_507F10(5);
            return 0;
        case 'V':
            field_918[5]->SetState_F4(1);
            M_507F10(6);
            return 0;
        case 'O':
            field_918[6]->SetState_F4(1);
            M_507F10(7);
            return 0;
        case 'W':
            field_918[7]->SetState_F4(1);
            M_507F10(8);
            return 0;
        case 'C':
            field_918[8]->SetState_F4(1);
            M_507F10(9);
            return 0;
        case 'R':
            field_918[9]->SetState_F4(1);
            M_507F10(10);
            return 0;
        case 'B':
            g_772208++;
            if (g_game_6645c4->Get9B4_421850())
            {
                if (g_772208 > 8)
                    g_772208 = 0;
            }
            else if (g_772208 > 1)
                g_772208 = 0;
            panel_908->SetRedraw_20(2);
            return 0;
        case 'X':
        case 'x':
            if (g_game_6645c4->Get9B4_421850() == 1)
            {
                ExportStrings_51A2E0();
                return 0;
            }
            break;
        case 'Z':
        case 'z':
            if (g_game_6645c4->Get9B4_421850() == 1)
            {
                DumpTriggers_519B40();
                return 0;
            }
            break;
        case 'Y':
        case 'y':
            if (g_game_6645c4->Get9B4_421850() == 1)
            {
                DumpTriggers_51A120();
                return 0;
            }
            break;
        }
        return 0;
    }
    switch (key)
    {
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8':
    {
        int d = key - '0';
        if (tab_8d8 == 7 && d > 0)
        {
            Fill_514FE0(unit_list_kind_8ec, drop_down_panel_c20->M_4B29F0());
            drop_down_panel_c20->M_4B2730(d - 1);
            Notify_C4(drop_down_panel_c20, 3, 0, 0);
            PlayersTab_5099A0(d, 0, 0);
            player_sel_8f8 = d;
            FillUnitLists_514980(unit_list_kind_8ec, drop_down_panel_c20->M_4B29F0());
            return 0;
        }
        if (tab_8d8 == 3 && d > 0)
        {
            if (ctl_parent_914->curr_child_3c)
                return 0;
            drop_down_panel_a28->M_4B2730(d);
            Notify_C4(drop_down_panel_a28, 0, 0, 0);
            return 0;
        }
        if (tab_8d8 == 4)
        {
            drop_down_panel_aa4->M_4B2730(d);
            Notify_C4(drop_down_panel_aa4, 0, 0, 0);
            return 0;
        }
        if (tab_8d8 == 5)
        {
            if (d <= 0)
                return 0;
            drop_down_panel_cb8->M_4B2730(d - 1);
            Notify_C4(drop_down_panel_cb8, 1, 0, 0);
            return 0;
        }
        if (d > 0)
        {
            PlayersTab_5099A0(d, 0, 0);
            player_sel_8f8 = d;
        }
        return 0;
    }
    case 9:
        if (tab_8d8 == 3 && !ctl_parent_914->curr_child_3c)
            ctl_parent_914->SetCurrChild_4A1DD0(field_a54[0]);
        return 0;
    case 0x1b:
        M_50D610();
        return 0;
    }
    return 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
// wave 6 2026-12-21 (blk 356 -> 296): the age-combo test written `field_a30 == who` (an operand swap
// of one of the ~200 compares, scripted: scratchpad B6/tools/swapcmp.py; no other single swap moves).
// Then (296 -> 293) the list-mode-5 selection passed to slot_004 as a named local `v5` (D5 argloc.py);
// the symbol-counter TU's SymPad for 0x51A2E0 drops to 10 enumerators to keep its 4. (Structure pass 2: 11, after the TClipSpan typedefs left TDrawArea.hpp / sim/C_cluster_522EB0.hpp; structure pass 3: 6, after TU180 merged scr_sed.cpp; a 1..63 scan gives blk 4 at 6/15/17/25/48/49/52/59-61.)
WIP_FUNC(0x50A8A0)
int TRIBE_Screen_Sed::Notify_50A8A0(TPanel* who, int code, int id1, int id2)
{
#ifndef MATCHED_NATIVE
    char buf[24];
    int x0, y0, x1, y1;
    int i;
    int v;
    int sel;
    int half;
    TSedTrig* o;
    TSedTrig* e;

    if (!who)
        return 0;
    if (who != panel_908)
    {
        if (pick_unit1_7ec)
            SEDPL->SelectAdd_4AD680(pick_unit1_7ec, 0);
        if (pick_unit2_7f0)
            SEDPL->SelectAdd_4AD680(pick_unit2_7f0, 0);
        if (trig_source_80c)
            SEDPL->SelectAdd_4AD680(trig_source_80c, 0);
        if (trig_target_814)
            SEDPL->SelectAdd_4AD680(trig_target_814, 0);
    }
    if (code == 0)
    {
        if (who == panel_980 || who == field_a54[0] || who == field_a54[1] ||
            who == field_a54[2] || who == field_a54[3] || who == panel_a74 ||
            who == panel_b80 || who == panel_b84 || who == panel_bc0)
            unsaved_900 = 1;
    }
    if (who == panel_908)
    {
        if (code == 0x10)
        {
            SEDPL->SelectClear_4AD800();
            if (pick_mode_8d4 == 1)
                pick_unit1_7ec = (TSedObj*)id1;
            if (pick_mode_8d4 == 2)
                pick_unit2_7f0 = (TSedObj*)id1;
            if (pick_unit1_7ec)
                SEDPL->SelectAdd_4AD680(pick_unit1_7ec, 0);
            if (pick_unit2_7f0)
                SEDPL->SelectAdd_4AD680(pick_unit2_7f0, 0);
            if (pick_mode_8d4 == 5)
            {
                trig_source_80c = (TSedObj*)id1;
                trig_source_id_810 = ((TSedObj*)id1)->id_4;
                pick_ids_838[pick_count_834] = trig_source_id_810;
                pick_count_834++;
            }
            if (pick_mode_8d4 == 6)
            {
                trig_target_814 = (TSedObj*)id1;
                trig_target_id_818 = ((TSedObj*)id1)->id_4;
            }
            if (trig_source_80c)
                SEDPL->SelectAdd_4AD680(trig_source_80c, 0);
            if (trig_target_814)
                SEDPL->SelectAdd_4AD680(trig_target_814, 0);
            g_game_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0x19)
        {
            trig_target_814 = (TSedObj*)id2;
            if (id2)
            {
                trig_target_id_818 = ((TSedObj*)id2)->id_4;
                if (trig_target_814)
                    SEDPL->SelectAdd_4AD680(trig_target_814, 0);
            }
            pick_x_82c = -1;
            pick_y_830 = -1;
            SEDCTL(panel_908)->SetRect_5D40F0(-1, -1, -1, -1);
            g_game_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0x1a)
        {
            pick_x_82c = id1;
            pick_y_830 = id2;
            if (trig_target_814)
                SEDPL->SelectRemove_4AD860(trig_target_814);
            trig_target_814 = 0;
            trig_target_id_818 = -1;
            g_game_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0x11)
        {
            SEDCTL(panel_908)->GetRect_5D4190(&x0, &y0, &x1, &y1, 1);
            pick_area_81c = x0;
            pick_area_820 = y0;
            pick_area_824 = x1;
            pick_area_828 = y1;
            pick_x_82c = -1;
            pick_y_830 = -1;
            pick_mode_8d4 = 0;
            g_game_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0 && g_game_6645c4->field_1E0 == 5)
        {
            for (i = 0; i < SEDPL->sel_count_24c; i++)
                pick_ids_838[i] = SEDPL->sels_1a8[i]->id_4;
            if (SEDPL->sel_1a4)
            {
                TSedObj** fp1 = &SEDPL->sel_1a4;
                trig_source_80c = (*fp1);
                trig_source_id_810 = (*fp1)->id_4;
            }
            pick_count_834 = SEDPL->sel_count_24c;
            pick_mode_8d4 = 0;
            g_game_6645c4->slot_004(0, 0);
            return 1;
        }
    }
    if (code == 1)
    {
        for (i = 0; i < 10; i++)
            if (who == field_918[i])
            {
                M_507F10(i + 1);
                return 1;
            }
        if (who == button_940)
        {
            M_50D640();
            return 1;
        }
        if (who == button_944)
        {
            BusyOn_4A61E0();
            return 1;
        }
    }
    else
    {
        for (i = 0; i < 10; i++)
            if (who == field_918[i])
                return 1;
        if (who == button_940)
            return 1;
        if (who == button_944)
            return 1;
    }
    if (SEDCTL(who)->Get_4A2060() && !strcmp(SEDCTL(who)->Get_4A2060(), "OKDialog"))
    {
        if (code == 0)
        {
            g_panel_system_66ea48.DestroyPanel_49F960("OKDialog");
            M_507F10(3);
        }
        return 1;
    }

    switch (tab_8d8)
    {
    case 8:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (code == 3 || code == 4)
        {
            if (who == panel_bc0 || who == panel_bf0)
            {
                buf[0] = 0;
                strcpy(buf, SEDCTL(panel_bf0)->Get_4B32E0());
                if (buf[0])
                {
                    v = sub_5FD067(buf);
                    world_eb4->scn_6c->Set_4CF870(v, field_bf4);
                    SEDCTL(panel_bc0)->Set_4B3160(world_eb4->scn_6c->Text_4CFA00(field_bf4));
                }
            }
        }
        if (code == 1)
        {
            world_eb4->scn_6c->Set_4CF740(SEDCTL(panel_bc0)->Get_4B32E0(), field_bf4);
            buf[0] = 0;
            strcpy(buf, SEDCTL(panel_bf0)->Get_4B32E0());
            if (buf[0] == 0)
                v = -1;
            else
                v = sub_5FD067(buf);
            world_eb4->scn_6c->Set_4CF870(v, field_bf4);
            for (i = 0; i < 5; i++)
                if (who == field_bc4[i])
                {
                    field_bf4 = i;
                    break;
                }
            SEDCTL(panel_bc0)->Set_4B3160(world_eb4->scn_6c->Text_4CFA00(field_bf4));
            v = world_eb4->scn_6c->Val_4CFA60(field_bf4);
            if (v < 0)
                sub_5FCE14(buf, "");
            else
                sub_5FCE14(buf, "%d", v);
            SEDCTL(panel_bf0)->Set_4B3160(buf);
            switch (field_bf4)
            {
            case 0: SEDCTL(panel_bc0)->SetE8_4A21B0(0x7770, -1); break;
            case 1: SEDCTL(panel_bc0)->SetE8_4A21B0(0x7771, -1); break;
            case 2: SEDCTL(panel_bc0)->SetE8_4A21B0(0x7772, -1); break;
            case 3: SEDCTL(panel_bc0)->SetE8_4A21B0(0x7773, -1); break;
            case 4: SEDCTL(panel_bc0)->SetE8_4A21B0(0x7774, -1); break;
            }
        }
        break;

    case 1:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (code == 1)
        {
            for (i = 0; i < 3; i++)
                if (who == field_948[i])
                {
                    M_509060(i + 1, 1);
                    return 1;
                }
            if (who == button_98c)
            {
                int size;
                int cells;
                int type;
                int seed;
                int saved;
                float fhalf;
                panel_990->SetActive_14(1);
                SetRedraw_20(2);
                InvalidateRect(g_game_6645c4->hwnd_28, 0, 0);
                g_game_6645c4->M_41F8A0();
                size = SEDCTL(drop_down_panel_970)->M_4B2710();
                cells = 0;
                type = SEDCTL(drop_down_panel_978)->M_4B2A90();
                if (type == 10 || type == 0x13 || type == 0x15 || type == 0x17 || type == 0x10)
                    size++;
                switch (size)
                {
                case 0: cells = 0x78; g_game_6645c4->M_5BAD80(0); break;
                case 1: cells = 0x90; g_game_6645c4->M_5BAD80(1); break;
                case 2: cells = 0xa8; g_game_6645c4->M_5BAD80(2); break;
                case 3: cells = 0xc8; g_game_6645c4->M_5BAD80(3); break;
                case 4: cells = 0xdc; g_game_6645c4->M_5BAD80(4); break;
                case 5: cells = 0xf0; g_game_6645c4->M_5BAD80(5); break;
                case 6: cells = 0xff; g_game_6645c4->M_5BAD80(5); break;
                }
                seed = SEDCTL(drop_down_panel_a2c)->M_4B29F0() + 1;
                if (gen_mode_8dc == 1)
                {
                    world_eb4->map_34->Gen_47C210(world_eb4->players_4c[0], world_eb4,
                                                  SEDCTL(drop_down_panel_968)->M_4B2A90(), cells, cells);
                }
                else
                {
                    saved = SEDGAME->seed_48;
                    if (gen_mode_8dc == 3)
                        SEDGAME->seed_48 = sub_5FD067(SEDCTL(panel_980)->Get_4B32E0());
                    else
                        SEDGAME->seed_48 = -1;
                    for (i = 0; i < 9; i++)
                        world_eb4->players_4c[i]->ResetSelection_4AD530();
                    g_game_6645c4->M_5BAEC0(SEDCTL(drop_down_panel_978)->M_4B2A90());
                    g_664544 = 1;
                    world_eb4->map_34->Gen_2c(cells, cells, SEDCTL(drop_down_panel_978)->GetSelectedText_4B2A50(), seed + 1);
                    g_664544 = 0;
                    SEDGAME->seed_48 = saved;
                    sub_6087FE(SEDGAME->seed_50, buf, 10);
                    SEDCTL(panel_988)->SetText_FC(buf, 0);
                    sub_5FCA45();
                }
                half = cells / 2;
                fhalf = (float)half;
                for (i = 0; i < 8; i++)
                {
                    world_eb4->players_4c[i]->Set_4ACA10(half, half);
                    world_eb4->players_4c[i]->SetPos_4ACA30(fhalf, fhalf, 0);
                }
                for (i = 0; i < 8; i++)
                {
                    world_eb4->players_4c[i]->sub_ac.Reset_4AF020();
                    world_eb4->players_4c[i]->M_4AE910();
                }
                M_506210();
                panel_990->SetActive_14(0);
                return 1;
            }
        }
        break;

    case 2:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if ((code == 2 || code == 1) && who == list_9f0)
        {
            if (list_mode_8e8 == 1)
            {
                M_509930(SEDCTL(list_9f0)->M_4BD5A0());
                field_998[0]->SetActive_14(1);
                return 1;
            }
            if (list_mode_8e8 == 5)
            {
                int v5 = SEDCTL(list_9f0)->M_4BD5A0();
                g_game_6645c4->slot_004(0x7c, v5);
                return 1;
            }
            if (list_mode_8e8 == 2)
                M_509970(SEDCTL(list_9f0)->M_4BD3E0());
            return 1;
        }
        if (code == 0)
        {
            if (who == drop_down_panel_a14)
            {
                M_516220(SEDCTL(drop_down_panel_a14)->M_4B29F0() + 1);
                return 1;
            }
            if (who == drop_down_panel_a20)
                g_game_6645c4->M_5BAEC0(SEDCTL(drop_down_panel_a20)->M_4B2AB0(SEDCTL(drop_down_panel_a20)->M_4B29F0()));
        }
        else if (code == 1)
        {
            if (mark_unsaved_901)
                unsaved_900 = 1;
            if (who == button_9f8)
            {
                if (g_game_6645c4->field_1DC == 0x11)
                {
                    int ax0, ay0, ax1, ay1;
                    int w, h;
                    SEDCTL(panel_908)->GetRect_5D4190(&ax0, &ay0, &ax1, &ay1, 1);
                    if (ax0 >= 0 && ay0 >= 0 && ax1 >= 0 && ay1 >= 0)
                    {
                        world_eb4->map_34->SetArea_47F3F0(ax0, ay0, ax1, ay1);
                        if (world_eb4->map_34->GetSize_47F770(&w, &h))
                        {
                            button_9fc->SetDisabled_4AF980(0);
                            button_a00->SetDisabled_4AF980(0);
                            button_a04->SetDisabled_4AF980(0);
                            button_a08->SetDisabled_4AF980(0);
                            button_a10->SetDisabled_4AF980(0);
                            SEDCTL(button_a10)->SetState_F4(0);
                            SEDCTL(button_9f8)->SetTextId_4AF720_4AF720(0, 0x29c3);
                            SEDCTL(text_a0c)->SetTextId_F8(0x29c8);
                            SEDGAME->editorBrushSize_42E = (short)(w > h ? w : h);
                            g_game_6645c4->slot_004(0x16, 0);
                        }
                    }
                }
                else
                {
                    button_9fc->SetDisabled_4AF980(1);
                    button_a00->SetDisabled_4AF980(1);
                    button_a04->SetDisabled_4AF980(1);
                    button_a08->SetDisabled_4AF980(1);
                    button_a10->SetDisabled_4AF980(1);
                    SEDCTL(button_a10)->SetState_F4(0);
                    drop_down_panel_a14->SetActive_14(0);
                    panel_a18->SetActive_14(0);
                    SEDCTL(button_9f8)->SetTextId_4AF720_4AF720(0, 0x29c2);
                    SEDCTL(text_a0c)->SetTextId_F8(0x29c9);
                    g_game_6645c4->slot_004(0x11, 0);
                }
            }
            else if (who == button_9fc)
                world_eb4->map_34->Rotate_47F7A0(1);
            else if (who == button_a00)
                world_eb4->map_34->Rotate_47F7A0(0);
            else if (who == button_a04)
                world_eb4->map_34->Flip_47F9F0(1);
            else if (who == button_a08)
                world_eb4->map_34->Flip_47F9F0(0);
            else if (who == button_a10)
            {
                if (!SEDCTL(button_a10)->Get_4AF9F0())
                {
                    drop_down_panel_a14->SetActive_14(0);
                    panel_a18->SetActive_14(0);
                    button_9fc->SetDisabled_4AF980(1);
                    button_a00->SetDisabled_4AF980(1);
                    button_a04->SetDisabled_4AF980(1);
                    button_a08->SetDisabled_4AF980(1);
                    button_a10->SetDisabled_4AF980(1);
                    SEDCTL(button_a10)->SetState_F4(0);
                    drop_down_panel_a14->SetActive_14(0);
                    panel_a18->SetActive_14(0);
                    SEDCTL(button_9f8)->SetTextId_4AF720_4AF720(0, 0x29c2);
                    SEDCTL(text_a0c)->SetTextId_F8(0x29c9);
                    g_game_6645c4->slot_004(0x11, 0);
                }
                else
                {
                    drop_down_panel_a14->SetActive_14(1);
                    panel_a18->SetActive_14(1);
                    M_516220(SEDCTL(drop_down_panel_a14)->M_4B29F0() + 1);
                }
            }
            for (i = 0; i < 5; i++)
                if (who == field_998[i])
                {
                    M_509320(i + 1);
                    return 1;
                }
            for (i = 0; i < 5; i++)
                if (who == field_9c4[i])
                {
                    M_5093F0(i + 1, 1);
                    return 1;
                }
        }
        break;

    case 3:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (who == drop_down_panel_a9c && code == 2)
        {
            SEDPL->SetTab_4ACB40((unsigned char)SEDCTL(drop_down_panel_a9c)->M_4B2A90());
            break;
        }
        if (code == 0)
        {
            if (who == panel_a98)
                SEDCTL(ctl_parent_914)->SetCurrChild_4A1DD0(0);
            else
                for (i = 0; i < 4; i++)
                    if (who == field_a54[i])
                    {
                        SEDCTL(ctl_parent_914)->SetCurrChild_4A1DD0(0);
                        break;
                    }
            if (mark_unsaved_901)
                unsaved_900 = 1;
            if (drop_down_panel_a30 == who)
            {
                int age;
                int p;
                if (mark_unsaved_901)
                    unsaved_900 = 1;
                sel = SEDCTL(drop_down_panel_a28)->M_4B29F0();
                p = sel ? sel - 1 : 8;
                age = SEDCTL(drop_down_panel_a30)->M_4B2710();
                SetAge_514730(sel, SEDCTL(drop_down_panel_a30)->M_4B2AB0(SEDCTL(drop_down_panel_a30)->M_4B2710()));
                world_eb4->scn_6c->M_5C1830(p, age);
            }
            if (who == drop_down_panel_a28)
            {
                PlayersTab_5099A0(SEDCTL(drop_down_panel_a28)->M_4B29F0(), 1, 1);
                field_a54[0]->SetActive_14(1);
            }
            if (who == drop_down_panel_a2c)
            {
                PlayersTab_5099A0(player_sel_8f8, 1, 0);
                M_513790();
                PlayersTab_5099A0(player_sel_8f8, 0, 1);
                break;
            }
            if (who == drop_down_panel_a84[1])
            {
                sel = SEDCTL(drop_down_panel_a28)->M_4B29F0();
                SetCiv_5145C0(sel, SEDCTL(drop_down_panel_a84[1])->M_4B29F0() + 1);
                sel = sel ? sel - 1 : 8;
                world_eb4->scn_6c->Set_4CE570(sel, SEDCTL(drop_down_panel_a84[1])->M_4B29F0() + 1);
            }
        }
        else if (code == 3 || code == 4)
        {
            char text[0x400];
            char name[0x400];
            char cur[0x400];
            int p = player_sel_8f8 - 1;
            if (p < 0)
                p = 0;
            strcpy(text, SEDCTL(panel_a98)->Get_4B32E0());
            if (text[0])
            {
                name[0] = 0;
                sub_5FCB40(name, SEDCTL(panel_a74)->Get_4B32E0(), 0x400);
                world_eb4->scn_6c->SetName_4CE5B0(p, name);
                world_eb4->scn_6c->SetVal_4CE5F0(p, sub_5FD067(text));
                cur[0] = 0;
                sub_5FCB40(cur, world_eb4->scn_6c->Name_4CED60(p), 0x400);
                if (strcmp(cur, ""))
                    SEDCTL(panel_a74)->Set_4B3160(cur);
            }
        }
        break;

    case 4:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (code == 0)
        {
            if (mark_unsaved_901)
                unsaved_900 = 1;
            if (who != drop_down_panel_aa4)
                break;
            M_5152D0();
            M_509F70(SEDCTL(drop_down_panel_aa4)->M_4B29F0());
            g_game_6645c4->slot_004(g_game_6645c4->field_1DC, 4);
            if (g_game_6645c4->field_424 != -1 && g_game_6645c4->CurrentPlayer_41F840())
            {
                short id = g_game_6645c4->field_424;
                unit_panel_b40->Set_523AD0(world_eb4->players_4c[AcID_50A8A0(SEDPL)]->units_74[id], SEDPL);
            }
            else
                unit_panel_b40->Set_523AD0(0, 0);
            unit_panel_b40->SetRedraw_20(1);
            M_509000();
            return 1;
        }
        if (code == 2 || code == 1)
        {
            if (who == list_ad0)
            {
                int st;
                M_50A060(SEDCTL(list_ad0)->GetCurLine_4BCE60());
                st = g_game_6645c4->field_1DC;
                if (st != 8 && st != 0x15)
                    SEDCTL(field_aa8[0])->SelectRadio_4AF870();
                if (g_game_6645c4->field_424 != -1 && g_game_6645c4->CurrentPlayer_41F840())
                {
                    short id = g_game_6645c4->field_424;
                    unit_panel_b40->Set_523AD0(world_eb4->players_4c[SEDPL->id_9c]->units_74[id], SEDPL);
                }
                else
                    unit_panel_b40->Set_523AD0(0, 0);
                M_509000();
                Hide_515210();
                unit_panel_b40->SetActive_14(1);
                unit_panel_b40->SetRedraw_20(2);
                return 1;
            }
            if (code == 1)
            {
                if (who == field_aa8[0])
                {
                    M_509000();
                    Hide_515210();
                    unit_panel_b40->SetActive_14(1);
                    unit_panel_b40->SetRedraw_20(2);
                    panel_908->SetRedraw_20(2);
                }
                else if (who == field_aa8[1])
                {
                    SEDCTL(list_ae0)->Clear_4BD5E0();
                    Hide_515210();
                    unit_panel_b40->SetActive_14(0);
                    panel_908->SetRedraw_20(2);
                    SEDPL->SelectClear_4AD800();
                    g_game_6645c4->slot_004(0xe, 0);
                }
                else if (who == field_aa8[2])
                {
                    SEDCTL(list_ae0)->Clear_4BD5E0();
                    Hide_515210();
                    unit_panel_b40->SetActive_14(0);
                    panel_908->SetRedraw_20(2);
                    g_game_6645c4->slot_004(0xf, 0);
                }
                else if (who == field_aa8[3])
                {
                    SEDCTL(list_ae0)->Clear_4BD5E0();
                    Hide_515210();
                    unit_panel_b40->SetActive_14(0);
                    panel_908->SetRedraw_20(2);
                    g_game_6645c4->slot_004(0x14, 0);
                }
                else if (who == field_aa8[4])
                {
                    Show_515270();
                    unit_panel_b40->SetActive_14(0);
                    panel_908->SetRedraw_20(2);
                    g_game_6645c4->slot_004(6, 0);
                    M_515120();
                    M_515F00();
                }
                else if (who == panel_ae4)
                {
                    if (SEDCTL(list_ae0)->M_4BCE40() > 0)
                    {
                        void* obj = SEDPL->objs_78->Find_49AA90(
                            SEDCTL(list_ae0)->M_4BD5B0(SEDCTL(list_ae0)->GetCurLine_4BCE60()));
                        if (obj && field_b24)
                        {
                            ((TSedB24V*)field_b24)->Add_ec(obj);
                            ((TSedPlV*)SEDPL)->Place_114(obj, 0, 0, 0);
                            sub_5F90B0(obj);
                            M_515120();
                        }
                    }
                }
                else if (who == field_b14[0])
                {
                    rec_filter_8f0 = 1;
                    M_5152D0();
                    panel_908->SetRedraw_20(2);
                }
                else if (who == field_b14[1])
                {
                    rec_filter_8f0 = 2;
                    M_5152D0();
                    panel_908->SetRedraw_20(2);
                }
                else if (who == field_b14[2])
                {
                    rec_filter_8f0 = 4;
                    M_5152D0();
                    panel_908->SetRedraw_20(2);
                }
                else if (who == field_b14[3])
                {
                    rec_filter_8f0 = 3;
                    M_5152D0();
                    panel_908->SetRedraw_20(2);
                }
                else
                {
                    for (i = 0; i < 9; i++)
                        if (who == field_af0[i])
                            M_408650(SEDCTL(field_af0[i])->Type_4AFA00());
                }
            }
        }
        break;

    case 6:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (code == 1)
        {
            for (i = 0; i < 5; i++)
                if (who == field_b9c[i])
                {
                    M_5091B0(i + 1, 1);
                    if (i != 4)
                    {
                        world_eb4->scn_6c->SetFlag_5C1590(1);
                        SEDCTL(button_b48)->SetState_F4(1);
                    }
                    return 1;
                }
        }
        break;

    case 5:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (code == 0 || code == 1)
        {
            if (who == drop_down_panel_cb8)
            {
                field_ccc[player_sel_8f8 - 1][0]->SetActive_14(1);
                field_ccc[player_sel_8f8 - 1][1]->SetActive_14(1);
                field_ccc[player_sel_8f8 - 1][2]->SetActive_14(1);
                field_d2c[player_sel_8f8 - 1]->SetActive_14(0);
                player_sel_8f8 = (short)(SEDCTL(drop_down_panel_cb8)->M_4B29F0() + 1);
                field_ccc[player_sel_8f8 - 1][0]->SetActive_14(0);
                field_ccc[player_sel_8f8 - 1][1]->SetActive_14(0);
                field_ccc[player_sel_8f8 - 1][2]->SetActive_14(0);
                field_d2c[player_sel_8f8 - 1]->SetActive_14(1);
                M_50DC00(SEDCTL(drop_down_panel_cb8)->M_4B29F0());
            }
            if (code == 1)
            {
                M_50DB40(player_sel_8f8 - 1);
                return 1;
            }
        }
        break;

    case 7:
        if (mark_unsaved_901)
            unsaved_900 = 1;
        if (code == 1)
        {
            if (who == button_c1c)
                world_eb4->scn_6c->M_5C1810(2, SEDCTL(button_c1c)->Get_4AF9F0());
            else if (who == button_c70)
            {
                world_eb4->scn_6c->view_x_61f0 = (int)SEDPL->x_168;
                world_eb4->scn_6c->view_y_61f4 = (int)SEDPL->y_16c;
                button_c74->SetDisabled_4AF980(0);
            }
            else if (who == button_c74)
            {
                SEDPL->SetPos_4ACA30((float)world_eb4->scn_6c->view_x_61f0,
                                     (float)AcVY_50A8A0(world_eb4), 0);
                SEDPL->Set_4ACA10(world_eb4->scn_6c->view_x_61f0, world_eb4->scn_6c->view_y_61f4);
            }
            else if (who == field_c2c[0])
            {
                Fill_514FE0(unit_list_kind_8ec, SEDCTL(drop_down_panel_c20)->M_4B29F0());
                SEDCTL(panel_c44)->SetTextId_F8(0x32e5);
                FillUnitLists_514980(1, SEDCTL(drop_down_panel_c20)->M_4B29F0());
                unit_list_kind_8ec = 1;
            }
            else if (who == field_c2c[1])
            {
                Fill_514FE0(unit_list_kind_8ec, SEDCTL(drop_down_panel_c20)->M_4B29F0());
                SEDCTL(panel_c44)->SetTextId_F8(0x32e4);
                FillUnitLists_514980(2, SEDCTL(drop_down_panel_c20)->M_4B29F0());
                unit_list_kind_8ec = 2;
            }
            else if (who == field_c2c[2])
            {
                Fill_514FE0(unit_list_kind_8ec, SEDCTL(drop_down_panel_c20)->M_4B29F0());
                SEDCTL(panel_c44)->SetTextId_F8(0x32d7);
                FillUnitLists_514980(3, SEDCTL(drop_down_panel_c20)->M_4B29F0());
                unit_list_kind_8ec = 3;
            }
            else if (who == button_c60)
            {
                SEDCTL(panel_c50)->Clear_4BD5E0();
                for (i = 0; i < SEDCTL(list_c58)->M_4BCE40(); i++)
                    SEDCTL(panel_c50)->Add_4BCF90(SEDCTL(list_c58)->Text_11C(i),
                                                  SEDCTL(list_c58)->M_4BD5B0(i), 0);
            }
            else if (who == button_c64)
                SEDCTL(panel_c50)->Clear_4BD5E0();
            else if (who == button_c68)
            {
                v = SEDCTL(list_c58)->M_4BD5B0(SEDCTL(list_c58)->GetCurLine_4BCE60());
                for (i = 0; i < SEDCTL(panel_c50)->M_4BCE40(); i++)
                    if (v == SEDCTL(panel_c50)->M_4BD5B0(i))
                        goto done;
                SEDCTL(panel_c50)->Add_4BCF90(
                    SEDCTL(list_c58)->Text_11C(SEDCTL(list_c58)->GetCurLine_4BCE60()),
                    SEDCTL(list_c58)->M_4BD5B0(SEDCTL(list_c58)->GetCurLine_4BCE60()), 0);
            }
            else if (who == button_c6c)
                SEDCTL(panel_c50)->RemoveLine_4BD310(SEDCTL(panel_c50)->GetCurLine_4BCE60());
        }
        else if (code == 2)
        {
            if (who == drop_down_panel_c28)
            {
                g_game_6645c4->Set9BE_421C20(SEDCTL(drop_down_panel_c28)->M_4B2A90());
                if (g_game_6645c4->Get9A9_4217B0())
                    g_game_6645c4->Set_422330(SEDCTL(drop_down_panel_c28)->M_4B2A90());
            }
            if (who == drop_down_panel_c20)
            {
                Fill_514FE0(unit_list_kind_8ec, player_sel_8f8 - 1);
                SEDCTL(field_c2c[0])->SetState_F4(0);
                field_c2c[0]->ForceCancel_4B0E70();
                SEDCTL(field_c2c[1])->SetState_F4(0);
                field_c2c[1]->ForceCancel_4B0E70();
                SEDCTL(field_c2c[2])->SetState_F4(0);
                field_c2c[2]->ForceCancel_4B0E70();
                SEDCTL(panel_c50)->Clear_4BD5E0();
                SEDCTL(list_c58)->Clear_4BD5E0();
                unit_list_kind_8ec = 0;
                player_sel_8f8 = (short)(SEDCTL(drop_down_panel_c20)->M_4B2710() + 1);
            }
        }
        break;

    case 10:
        if (code == 1)
        {
            if (who == button_d58)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                M_518850(t);
                M_519230(t, cond_sel_8a8);
                M_5162E0(t);
                M_5181C0(t, 0, -1);
                ShowTrigger_516600(t);
                trig_sel_8a4 = SEDCTL(list_d4c)->M_4BD3E0();
                cond_sel_8a8 = -1;
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d5c)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                M_518850(t);
                M_519230(t, cond_sel_8a8);
                t = M_518110();
                M_5162E0(t);
                ShowTrigger_516600(t);
                trig_sel_8a4 = SEDCTL(list_d4c)->M_4BD3E0();
                M_5181C0(t, 0, -1);
                cond_sel_8a8 = -1;
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d60)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                TSedTrigList* tl = W50A8A0()->trig_298;
                if (tl)
                {
                    tl->Del_5C06D0(t);
                    t = trig_sel_8a4 - 1;
                    M_5162E0(t >= 0 ? SEDCTL(list_d4c)->M_4BD5B0(t) : -1);
                    t = SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0());
                    trig_sel_8a4 = SEDCTL(list_d4c)->M_4BD3E0();
                    ShowTrigger_516600(t);
                    M_5181C0(t, 0, -1);
                }
                cond_sel_8a8 = -1;
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d64)
            {
                M_519720();
                cond_sel_8a8 = -1;
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d68)
            {
                M_5197D0();
                cond_sel_8a8 = -1;
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d78)
            {
                M_5194A0();
                cond_sel_8a8 = SEDCTL(list_d6c)->M_4BD3E0();
                SEDCTL(list_d6c)->SetInt_4B67D0(1);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d7c)
            {
                M_5195E0();
                cond_sel_8a8 = SEDCTL(list_d6c)->M_4BD3E0();
                SEDCTL(list_d6c)->SetInt_4B67D0(1);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d80)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                TSedTrigList* tl;
                M_518850(t);
                M_519230(t, cond_sel_8a8);
                tl = W50A8A0()->trig_298;
                if (tl && (o = tl->Get_5C06B0(t)) != 0)
                {
                    M_5181C0(t, 2, o->Cond_5BF570(0)->Get_47D9F0());
                    cond_sel_8a8 = SEDCTL(list_d6c)->M_4BD3E0();
                }
                SEDCTL(list_d6c)->SetInt_4B67D0(1);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d84)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                TSedTrigList* tl;
                M_518850(t);
                M_519230(t, cond_sel_8a8);
                tl = W50A8A0()->trig_298;
                if (tl && (o = tl->Get_5C06B0(t)) != 0)
                {
                    M_5181C0(t, 1, o->Eff_5BF830(0)->Get_47D9F0());
                    cond_sel_8a8 = SEDCTL(list_d6c)->M_4BD3E0();
                }
                SEDCTL(list_d6c)->SetInt_4B67D0(1);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_d88)
            {
                M_518730(SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0()), cond_sel_8a8);
                if (SEDCTL(list_d6c)->M_4BCE40())
                {
                    cond_sel_8a8 = SEDCTL(list_d6c)->M_4BD3E0();
                    SEDCTL(list_d6c)->SetInt_4B67D0(1);
                }
                else
                {
                    cond_sel_8a8 = -1;
                    SEDCTL(list_d6c)->SetInt_4B67D0(0);
                }
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == button_df0)
            {
                pick_mode_8d4 = 3;
                g_game_6645c4->slot_004(0x11, 0);
            }
            else if (who == button_df4)
            {
                int cx, cy;
                if (pick_mode_8d4 == 3)
                {
                    SEDCTL(panel_908)->GetRect_5D4190(&x0, &y0, &x1, &y1, 1);
                    pick_area_81c = x0;
                    pick_x_82c = -1;
                    pick_area_824 = x1;
                    pick_area_828 = y1;
                    pick_area_820 = y0;
                    pick_y_830 = -1;
                    pick_mode_8d4 = 0;
                }
                if (pick_area_81c < 0 || pick_area_820 < 0 || pick_area_824 < 0 || pick_area_828 < 0)
                    return 1;
                cx = pick_area_824 - (pick_area_824 - pick_area_81c) / 2;
                cy = pick_area_828 - (pick_area_828 - pick_area_820) / 2;
                SEDCTL(panel_908)->SetRect_5D40F0(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
                SEDPL->SetPos_4ACA30((float)cx, (float)cy, 0);
                SEDPL->Set_4ACA10(cx, cy);
                return 1;
            }
            else if (who == button_df8)
            {
                pick_mode_8d4 = 4;
                g_game_6645c4->slot_004(0x18, 0);
            }
            else if (who == button_dfc)
            {
                pick_mode_8d4 = 0;
                if (pick_x_82c >= 0 && pick_y_830 >= 0)
                {
                    SEDCTL(panel_908)->SetRect_5D40F0(pick_x_82c, pick_y_830, pick_x_82c, pick_y_830);
                    SEDPL->SetPos_4ACA30((float)pick_x_82c, (float)pick_y_830, 0);
                    SEDPL->Set_4ACA10(pick_x_82c, pick_y_830);
                    return 1;
                }
                if (trig_target_814)
                {
                    x0 = (int)trig_target_814->x_38;
                    y0 = (int)trig_target_814->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
            else if (who == button_e00)
            {
                pick_mode_8d4 = 5;
                M_519380();
                g_game_6645c4->slot_004(0x10, 0);
                SEDPL->SelectClear_4AD800();
                if (trig_source_80c)
                    SEDPL->SelectAdd_4AD680(trig_source_80c, 0);
                return 1;
            }
            else if (who == button_e04)
            {
                pick_mode_8d4 = 0;
                if (trig_source_80c)
                {
                    x0 = (int)trig_source_80c->x_38;
                    y0 = (int)trig_source_80c->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
            else if (who == button_e08)
            {
                M_519380();
                pick_mode_8d4 = 7;
                g_game_6645c4->slot_004(0, 5);
                return 1;
            }
            else if (who == button_e0c)
            {
                pick_mode_8d4 = 0;
                if (trig_source_80c)
                {
                    x0 = (int)trig_source_80c->x_38;
                    y0 = (int)trig_source_80c->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
            else if (who == button_e10)
            {
                pick_mode_8d4 = 6;
                g_game_6645c4->slot_004(0x10, 0);
                SEDPL->SelectClear_4AD800();
                if (trig_target_814)
                    SEDPL->SelectAdd_4AD680(trig_target_814, 0);
            }
            else if (who == button_e14)
            {
                pick_mode_8d4 = 0;
                if (trig_target_814)
                {
                    x0 = (int)trig_target_814->x_38;
                    y0 = (int)trig_target_814->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
        }
        if (code == 1 || code == 2)
        {
            if (who == list_d4c)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                int n;
                int c = cond_sel_8a8;
                v = SEDCTL(list_d6c)->M_4BD5B0(cond_sel_8a8);
                if (!SEDCTL(list_d6c)->M_4BCE40() || !SEDCTL(list_d6c)->M_4B67E0())
                    c = -1;
                M_518850(t);
                M_519230(t, c);
                n = SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0());
                M_5162E0(n);
                if (t == n)
                {
                    o = ((T514World*)g_game_6645c4->world_41C)->trig_298->Get_5C06B0(n);
                    if (o)
                        M_5181C0(n, (c < o->Count_460650()) + 1, v);
                }
                else
                    M_5181C0(n, 0, -1);
                trig_sel_8a4 = SEDCTL(list_d4c)->M_4BD3E0();
                ShowTrigger_516600(n);
                SEDCTL(list_d4c)->SetInt_4B67D0(1);
                list_d4c->SetRedraw_20(2);
                cond_sel_8a8 = -1;
                SEDCTL(list_d6c)->SetInt_4B67D0(0);
                list_d6c->SetRedraw_20(2);
                panel_908->SetRedraw_20(2);
            }
            else if (who == list_d6c)
            {
                int t = SEDCTL(list_d4c)->M_4BD5B0(trig_sel_8a4);
                o = W50A8A0()->trig_298->Get_5C06B0(t);
                if (o)
                {
                    int s, c;
                    M_518850(t);
                    if (!SEDCTL(list_d6c)->M_4BCE40())
                    {
                        s = -1;
                        c = -1;
                    }
                    else
                    {
                        if (SEDCTL(list_d6c)->M_4B67E0())
                            M_519230(t, cond_sel_8a8);
                        s = SEDCTL(list_d6c)->M_4BD3E0();
                        c = SEDCTL(list_d6c)->M_4BD5B0(s);
                    }
                    M_5181C0(t, (s < o->Count_460650()) + 1, c);
                    SEDCTL(list_d6c)->SetCurLine_4BCEB0((short)s);
                    cond_sel_8a8 = SEDCTL(list_d6c)->M_4BD3E0();
                    if (SEDCTL(list_d6c)->M_4BCE40())
                        SEDCTL(list_d6c)->SetInt_4B67D0(1);
                    else
                        cond_sel_8a8 = -1;
                    if (SEDCTL(list_d4c)->M_4BCE40())
                        SEDCTL(list_d4c)->SetInt_4B67D0(1);
                    list_d6c->SetRedraw_20(2);
                    list_d4c->SetRedraw_20(2);
                    panel_908->SetRedraw_20(2);
                }
            }
        }
        if (code == 2)
        {
            if (who == drop_down_panel_ddc)
            {
                if (cond_val_8b0 != SEDCTL(drop_down_panel_ddc)->M_4B29F0())
                {
                    T514World* w = W50A8A0();
                    if (w->trig_298 &&
                        (o = w->trig_298->Get_5C06B0(SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0()))) != 0 &&
                        (e = o->Cond_5BF6B0(SEDCTL(list_d6c)->M_4BD5B0(SEDCTL(list_d6c)->M_4BD3E0()))) != 0)
                    {
                        e->Reset_5BDBD0();
                        e->SetType_5BE8D0(SEDCTL(drop_down_panel_ddc)->M_4B2AB0(SEDCTL(drop_down_panel_ddc)->M_4B29F0()));
                        g_game_6645c4->slot_004(0, 0);
                        SEDPL->SelectClear_4AD800();
                        trig_source_80c = 0;
                        trig_source_id_810 = -1;
                        trig_target_814 = 0;
                        trig_target_id_818 = -1;
                        pick_area_81c = -1;
                        pick_area_820 = -1;
                        pick_area_824 = -1;
                        pick_area_828 = -1;
                        pick_x_82c = -1;
                        pick_y_830 = -1;
                        M_516DB0(e->Get_48F970(), e->Get_47D9F0(),
                                 SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0()));
                    }
                }
                cond_val_8b0 = SEDCTL(drop_down_panel_ddc)->M_4B29F0();
            }
            else if (who == drop_down_panel_de4)
            {
                if (effect_val_8ac != SEDCTL(drop_down_panel_de4)->M_4B29F0())
                {
                    T514World* w = W50A8A0();
                    if (w->trig_298 &&
                        (o = w->trig_298->Get_5C06B0(SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0()))) != 0 &&
                        (e = o->Eff_5BF970(SEDCTL(list_d6c)->M_4BD5B0(SEDCTL(list_d6c)->M_4BD3E0()))) != 0)
                    {
                        e->Reset_5BE880();
                        e->SetType_5BE8D0(SEDCTL(drop_down_panel_de4)->M_4B2AB0(SEDCTL(drop_down_panel_de4)->M_4B29F0()));
                        g_game_6645c4->slot_004(0, 0);
                        SEDPL->SelectClear_4AD800();
                        trig_source_80c = 0;
                        trig_source_id_810 = -1;
                        trig_target_814 = 0;
                        trig_target_id_818 = -1;
                        pick_area_81c = -1;
                        pick_area_820 = -1;
                        pick_area_824 = -1;
                        pick_area_828 = -1;
                        pick_x_82c = -1;
                        pick_y_830 = -1;
                        M_516E20(e->Get_48F970(), e->Get_47D9F0(),
                                 SEDCTL(list_d4c)->M_4BD5B0(SEDCTL(list_d4c)->M_4BD3E0()));
                    }
                }
                effect_val_8ac = SEDCTL(drop_down_panel_de4)->M_4B29F0();
            }
            else if (who == drop_down_panel_e1c)
            {
                field_8f4 = SEDCTL(drop_down_panel_e1c)->M_4B2AB0(SEDCTL(drop_down_panel_e1c)->M_4B29F0());
                M_519890();
                SEDCTL(drop_down_panel_e24)->SelectByValue_4B2810(0);
                drop_down_panel_e24->SetRedraw_20(2);
            }
        }
        break;
    }
done:
    if (SEDCTL(who)->Get_4A2060() && !strcmp(SEDCTL(who)->Get_4A2060(), "QuitSaveDialog"))
    {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("QuitSaveDialog");
        if (code == 0)
        {
            M_513EE0(0, 1);
            return 1;
        }
        if (code == 1)
        {
            if (!g_game_6645c4->OpenEditor_5B50D0(1))
                g_game_6645c4->M_41F5F0();
            else
                g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
        }
        return 1;
    }
    if (SEDCTL(who)->Get_4A2060() && !strcmp(SEDCTL(who)->Get_4A2060(), "OpenSaveDialog"))
    {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("OpenSaveDialog");
        if (code == 0)
        {
            M_513EE0(0, 2);
            return 1;
        }
        if (code == 1)
        {
            new T51BB40Dlg;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Open", 0);
        }
        return 1;
    }
    if (!SEDCTL(who)->Get_4A2060() || strcmp(SEDCTL(who)->Get_4A2060(), "NewSaveDialog"))
        return 0;
    g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("NewSaveDialog");
    if (code == 0)
    {
        M_513EE0(0, 3);
        return 1;
    }
    if (code == 1)
        g_game_6645c4->M_5BA080(0, 0);
    return 1;
#else
    return 0;
#endif
}
#pragma function(strcpy)
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50D4C0 — scr_sed::draw: panel_ez draw, then bevel the strips above and
// below the +0x908 map view when it fills the screen's width.
MATCH_FUNC(0x50D4C0)
void TRIBE_Screen_Sed::Draw_50D4C0()
{
    Draw_4A2F40();
    if (draw_fill_320 && panel_908 && rect_l_90 == clip_rect_24[0] && rect_t_94 == clip_rect_24[1]
        && rect_r_98 == clip_rect_24[2] && rect_b_9c == clip_rect_24[3])
    {
        BeginDraw_28(0);
        if (render_area_20->Lock_45FD90("scr_sed::draw", 1))
        {
            TRect r = *(TRect*)&panel_908->rect_l_90;
            render_area_20->Bevel6_461760(0, 0, width_14 - 1, r.top - 1, bevel_colors_328[0],
                                    bevel_colors_328[1], bevel_colors_328[2], bevel_colors_328[3],
                                    bevel_colors_328[4], bevel_colors_328[5]);
            render_area_20->Bevel6_461760(0, r.bottom + 1, width_14 - 1, height_18 - 1,
                                    bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                                    bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
            render_area_20->Unlock_45FE10("scr_sed::draw");
        }
        EndDraw_2C();
    }
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x50D610)
void TRIBE_Screen_Sed::M_50D610()
{
    ((T50D610Player*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
    ((T50D610Player*)g_game_6645c4->CurrentPlayer_41F840())->Reset_4ADF40();
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x50D640)
int TRIBE_Screen_Sed::M_50D640()
{
    T50D640Dlg* d = new T50D640Dlg(this);
    if (d && d->field_dc)
    {
        d->Delete_00(1);
        return 0;
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50D6D0 — "new scenario": with unsaved changes ask through the
// "NewSaveDialog", else start the new scenario directly.
MATCH_FUNC(0x50D6D0)
void TRIBE_Screen_Sed::New_50D6D0()
{
    if (Modified_514400())
        YesNoCancelId_4A6040(0x2447, "NewSaveDialog", 0x1c2, 0x64);
    else
        g_game_6645c4->M_5BA080(0, 0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50D710 — store the victory tab into the scenario (inverse of 0x50D960):
// mode from +0x8E0 and again from the +0xB9C toggles, score/time values, the
// +0xB54 toggle, the check buttons and their (clamped 1..100) edit values.
MATCH_FUNC(0x50D710)
void TRIBE_Screen_Sed::SaveVictory_50D710()
{
    switch (field_8e0)
    {
    case 1:
        world_eb4->scn_6c->SetMode_5C13A0(0);
        break;
    case 2:
        world_eb4->scn_6c->SetMode_5C13A0(1);
        break;
    case 3:
        world_eb4->scn_6c->SetMode_5C13A0(2);
        break;
    case 4:
        world_eb4->scn_6c->SetMode_5C13A0(3);
        break;
    default:
        world_eb4->scn_6c->SetMode_5C13A0(4);
        break;
    }
    world_eb4->scn_6c->SetScore_5C13D0(drop_down_panel_bb4->M_4B2A90());
    world_eb4->scn_6c->SetTime_5C13F0(drop_down_panel_bbc->M_4B2A90());
    if (field_b9c[0]->GetState_4AF9F0())
        world_eb4->scn_6c->SetMode_5C13A0(0);
    else if (field_b9c[1]->GetState_4AF9F0())
        world_eb4->scn_6c->SetMode_5C13A0(1);
    else if (field_b9c[2]->GetState_4AF9F0())
        world_eb4->scn_6c->SetMode_5C13A0(2);
    else if (field_b9c[3]->GetState_4AF9F0())
        world_eb4->scn_6c->SetMode_5C13A0(3);
    else
        world_eb4->scn_6c->SetMode_5C13A0(4);
    world_eb4->scn_6c->SetScore_5C13D0(drop_down_panel_bb4->M_4B2A90());
    world_eb4->scn_6c->SetTime_5C13F0(drop_down_panel_bbc->M_4B2A90());
    if (field_b54[1]->GetState_4AF9F0())
        world_eb4->scn_6c->SetFlag_5C1360(1);
    else
        world_eb4->scn_6c->SetFlag_5C1360(0);
    if (button_b48->GetState_4AF9F0())
        world_eb4->scn_6c->SetFlag_5C1590(1);
    else
        world_eb4->scn_6c->SetFlag_5C1590(0);
    int n = sub_5FD067(SEDCTL(panel_b80)->Get_4B32E0());
    if (button_b4c->GetState_4AF9F0())
    {
        if (n < 1)
            n = 1;
        else if (n > 100)
            n = 100;
        world_eb4->scn_6c->SetVal_5C15F0(n);
    }
    else
        world_eb4->scn_6c->SetVal_5C15F0(0);
    n = sub_5FD067(SEDCTL(panel_b84)->Get_4B32E0());
    if (button_b50->GetState_4AF9F0())
        world_eb4->scn_6c->SetVal_5C15D0(n);
    else
        world_eb4->scn_6c->SetVal_5C15D0(0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50D960 — fill the victory tab from the scenario: victory mode (1..5),
// score/time drop-downs (defaults 900 / 9000), the two toggles and the three
// check buttons with their edit boxes, then refresh the scenario (0x5C1C30).
MATCH_FUNC(0x50D960)
void TRIBE_Screen_Sed::LoadVictory_50D960()
{
    char buf[20];
    switch (world_eb4->scn_6c->Mode_5C13C0())
    {
    case 0:
        field_8e0 = 1;
        break;
    case 1:
        field_8e0 = 2;
        break;
    case 2:
        field_8e0 = 3;
        break;
    case 3:
        field_8e0 = 4;
        break;
    default:
        field_8e0 = 5;
        break;
    }
    int v = world_eb4->scn_6c->Score_5C13E0();
    if (v)
        drop_down_panel_bb4->SelectByValue_4B2810(drop_down_panel_bb4->M_4B2A10(v));
    else
        drop_down_panel_bb4->SelectByValue_4B2810(drop_down_panel_bb4->M_4B2A10(0x384));
    v = world_eb4->scn_6c->Time_5C1400();
    if (v)
        drop_down_panel_bbc->SelectByValue_4B2810(drop_down_panel_bbc->M_4B2A10(v));
    else
        drop_down_panel_bbc->SelectByValue_4B2810(drop_down_panel_bbc->M_4B2A10(0x2328));
    if (world_eb4->scn_6c->Flag_5C1390())
        field_b54[1]->SelectRadio_4AF870();
    else
        field_b54[0]->SelectRadio_4AF870();
    if (world_eb4->scn_6c->Flag_5C19D0())
        button_b48->SetState_F4(1);
    else
        button_b48->SetState_F4(0);
    v = world_eb4->scn_6c->Val_5C19F0();
    if (v)
    {
        button_b4c->SetState_F4(1);
        sub_6087FE(v, buf, 10);
        SEDCTL(panel_b80)->Set_4B3160(buf);
    }
    else
    {
        button_b4c->SetState_F4(0);
        SEDCTL(panel_b80)->Set_4B3160("0");
    }
    v = world_eb4->scn_6c->Val_5C19E0();
    if (v)
    {
        button_b50->SetState_F4(1);
        sub_6087FE(v, buf, 10);
        SEDCTL(panel_b84)->Set_4B3160(buf);
    }
    else
    {
        button_b50->SetState_F4(0);
        SEDCTL(panel_b84)->Set_4B3160("0");
    }
    world_eb4->scn_6c->Refresh_5C1C30(1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x50DB40)
void TRIBE_Screen_Sed::M_50DB40(int player)
{
    if (player >= 0)
    {
        for (int i = 0; i < 8; i++)
        {
            if (SEDCTL(field_ccc[i][0])->Get_4AF9F0() == 1)
                ((T50DB40Scn*)world_eb4->scn_6c)->SetDip_5C14A0(player, i, 0);
            else if (SEDCTL(field_ccc[i][1])->Get_4AF9F0() == 1)
                ((T50DB40Scn*)world_eb4->scn_6c)->SetDip_5C14A0(player, i, 1);
            else if (SEDCTL(field_ccc[i][2])->Get_4AF9F0() == 1)
                ((T50DB40Scn*)world_eb4->scn_6c)->SetDip_5C14A0(player, i, 3);
        }
        int v = SEDCTL(field_d2c[player])->Get_4AF9F0();
        ((T50DB40Scn*)world_eb4->scn_6c)->SetAllied_5C1610(player, v);
        ((RGE_Player*)world_eb4->players_4c[player + 1])->ResetStance_4AD420(v);
    }
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50DC00 — show player's diplomacy row and allied-victory check.
MATCH_FUNC(0x50DC00)
void TRIBE_Screen_Sed::M_50DC00(int player)
{
    if (player >= 0)
    {
        for (int i = 0; i < 8; i++)
        {
            int d = ((T50DB40Scn*)world_eb4->scn_6c)->GetDip_5C14E0(player, i);
            if (d == 0)
                SEDCTL(field_ccc[i][0])->SelectRadio_4AF870();
            else if (d == 1)
                SEDCTL(field_ccc[i][1])->SelectRadio_4AF870();
            else if (d == 3)
                SEDCTL(field_ccc[i][2])->SelectRadio_4AF870();
            SEDCTL(field_d2c[i])->SetState_F4(0);
        }
        SEDCTL(field_d2c[player])->SetState_F4(((T50DB40Scn*)world_eb4->scn_6c)->GetAllied_5C1A20(player));
    }
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50DCA0 — zero the editor control pointers and state (+0x7E8..+0xEB4);
// called by the ctor before the controls are created.
MATCH_FUNC(0x50DCA0)
void TRIBE_Screen_Sed::Zero_50DCA0()
{
    int i;
    field_904 = 0;
    panel_908 = 0;
    panel_90c = 0;
    help_text_910 = 0;
    ctl_parent_914 = 0;
    field_7e8 = 0;
    for (i = 0; i < 10; i++) field_918[i] = 0;
    button_940 = 0;
    button_944 = 0;
    panel_960 = 0;
    for (i = 0; i < 3; i++)
    {
        field_948[i] = 0;
        (&panel_954)[i] = 0;
    }
    drop_down_panel_968 = 0;
    panel_964 = 0;
    drop_down_panel_970 = 0;
    panel_96c = 0;
    drop_down_panel_978 = 0;
    panel_974 = 0;
    panel_990 = 0;
    panel_97c = 0;
    panel_980 = 0;
    panel_984 = 0;
    panel_988 = 0;
    button_98c = 0;
    panel_a1c = 0;
    drop_down_panel_a20 = 0;
    panel_994 = 0;
    panel_9c0 = 0;
    panel_9ec = 0;
    for (i = 0; i < 5; i++)
    {
        field_998[i] = 0;
        (&panel_9ac)[i] = 0;
    }
    for (i = 0; i < 5; i++)
    {
        field_9c4[i] = 0;
        (&panel_9d8)[i] = 0;
    }
    list_9f0 = 0;
    list_scroll_9f4 = 0;
    button_9f8 = 0;
    text_a0c = 0;
    button_9fc = 0;
    button_a00 = 0;
    button_a04 = 0;
    button_a08 = 0;
    button_a10 = 0;
    drop_down_panel_a14 = 0;
    panel_a18 = 0;
    drop_down_panel_a30 = 0;
    panel_a98 = 0;
    panel_a94 = 0;
    panel_a24 = 0;
    panel_a80 = 0;
    drop_down_panel_a28 = 0;
    drop_down_panel_a2c = 0;
    for (i = 0; i < 4; i++)
    {
        field_a38[i] = 0;
        field_a54[i] = 0;
    }
    panel_a70 = 0;
    panel_a74 = 0;
    for (i = 0; i < 2; i++)
    {
        field_a78[i] = 0;
        drop_down_panel_a84[i] = 0;
    }
    drop_down_panel_a8c = 0;
    panel_a90 = 0;
    drop_down_panel_a9c = 0;
    panel_aa0 = 0;
    drop_down_panel_aa4 = 0;
    for (i = 0; i < 5; i++)
    {
        field_aa8[i] = 0;
        (&panel_abc)[i] = 0;
    }
    list_ad0 = 0;
    panel_ad4 = 0;
    list_ae0 = 0;
    panel_aec = 0;
    panel_adc = 0;
    panel_ae4 = 0;
    panel_ae8 = 0;
    for (i = 0; i < 9; i++) field_af0[i] = 0;
    for (i = 0; i < 4; i++) field_b14[i] = 0;
    rec_table_ad8 = 0;
    rec_count_b44 = 0;
    unit_recs_89c = 0;
    unit_rec_count_8a0 = 0;
    unit_btn_shape_b28 = 0;
    for (i = 0; i < 5; i++) bld_icons_b2c[i] = 0;
    unit_panel_b40 = 0;
    for (i = 0; i < 3; i++) (&button_b48)[i] = 0;
    for (i = 0; i < 2; i++)
    {
        field_b54[i] = 0;
        (&panel_b68)[i] = 0;
    }
    panel_b60 = 0;
    panel_b64 = 0;
    panel_b5c = 0;
    panel_b70 = 0;
    panel_b74 = 0;
    panel_b78 = 0;
    panel_b7c = 0;
    panel_b80 = 0;
    panel_b84 = 0;
    for (i = 0; i < 5; i++)
    {
        (&panel_b88)[i] = 0;
        field_b9c[i] = 0;
    }
    panel_bb0 = 0;
    drop_down_panel_bb4 = 0;
    panel_bb8 = 0;
    drop_down_panel_bbc = 0;
    for (i = 0; i < 5; i++)
    {
        field_bc4[i] = 0;
        field_bd8[i] = 0;
    }
    panel_bc0 = 0;
    panel_bf0 = 0;
    panel_bec = 0;
    for (i = 0; i < 4; i++)
    {
        (&field_bf8[0])[i] = 0;    // +0xBF8..+0xC04 (field_bf8[3] + field_c04)
        field_c08[i] = 0;
    }
    panel_c18 = 0;
    button_c1c = 0;
    drop_down_panel_c20 = 0;
    panel_c44 = 0;
    panel_c24 = 0;
    drop_down_panel_c28 = 0;
    for (i = 0; i < 3; i++) field_c2c[i] = 0;
    panel_c48 = 0;
    panel_c4c = 0;
    panel_c50 = 0;
    panel_c54 = 0;
    list_c58 = 0;
    panel_c5c = 0;
    button_c60 = 0;
    button_c64 = 0;
    button_c68 = 0;
    button_c6c = 0;
    button_c70 = 0;
    button_c74 = 0;
    drop_down_panel_cb8 = 0;
    for (i = 0; i < 8; i++)
    {
        field_c98[i] = 0;
        field_ccc[i][0] = 0;
        field_ccc[i][1] = 0;
        field_ccc[i][2] = 0;
        field_d2c[i] = 0;
    }
    panel_cbc = 0;
    panel_cc0 = 0;
    panel_cc4 = 0;
    panel_cc8 = 0;
    list_d4c = 0;
    panel_d50 = 0;
    panel_d54 = 0;
    button_d58 = 0;
    button_d5c = 0;
    button_d60 = 0;
    button_d64 = 0;
    button_d68 = 0;
    list_d6c = 0;
    panel_d70 = 0;
    panel_d74 = 0;
    button_d78 = 0;
    button_d7c = 0;
    button_d80 = 0;
    button_d84 = 0;
    button_d88 = 0;
    panel_d8c = 0;
    drop_down_panel_d90 = 0;
    panel_d94 = 0;
    panel_d98 = 0;
    panel_d9c = 0;
    panel_da0 = 0;
    panel_da4 = 0;
    panel_da8 = 0;
    panel_dac = 0;
    field_db0[0] = 0;
    field_db0[1] = 0;
    panel_db8 = 0;
    field_dbc[0] = 0;
    field_dbc[1] = 0;
    panel_dc4 = 0;
    panel_dc8 = 0;
    panel_dcc = 0;
    field_dd0[0] = 0;
    field_dd0[1] = 0;
    panel_dd8 = 0;
    drop_down_panel_ddc = 0;
    panel_de0 = 0;
    drop_down_panel_de4 = 0;
    panel_de8 = 0;
    panel_dec = 0;
    button_df0 = 0;
    button_df4 = 0;
    button_df8 = 0;
    button_dfc = 0;
    button_e00 = 0;
    button_e04 = 0;
    button_e08 = 0;
    button_e0c = 0;
    button_e10 = 0;
    button_e14 = 0;
    panel_e18 = 0;
    drop_down_panel_e1c = 0;
    panel_e20 = 0;
    drop_down_panel_e24 = 0;
    panel_e48 = 0;
    drop_down_panel_e4c = 0;
    panel_e50 = 0;
    drop_down_panel_e54 = 0;
    panel_e28 = 0;
    panel_e2c = 0;
    panel_e30 = 0;
    panel_e34 = 0;
    panel_e38 = 0;
    drop_down_panel_e3c = 0;
    panel_e40 = 0;
    drop_down_panel_e44 = 0;
    panel_e58 = 0;
    drop_down_panel_e5c = 0;
    panel_e60 = 0;
    drop_down_panel_e64 = 0;
    drop_down_panel_e68 = 0;
    panel_e6c = 0;
    panel_e70 = 0;
    panel_e74 = 0;
    panel_e78 = 0;
    panel_e7c = 0;
    panel_e80 = 0;
    panel_e84 = 0;
    drop_down_panel_e88 = 0;
    panel_e8c = 0;
    drop_down_panel_e90 = 0;
    panel_e94 = 0;
    drop_down_panel_e98 = 0;
    panel_e9c = 0;
    drop_down_panel_ea0 = 0;
    panel_ea4 = 0;
    drop_down_panel_ea8 = 0;
    panel_eac = 0;
    drop_down_panel_eb0 = 0;
    world_eb4 = 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x50E2C0 — build every editor control (map, terrain, players, units,
// diplomacy, victory, triggers ... tabs) on the +0x914 child panel, set their
// help texts and radio groups, the tab rings and the unit-button shapes; any
// failed creation returns early, a failed shape/panel load sets field_dc.
MATCH_FUNC(0x50E2C0)
void TRIBE_Screen_Sed::Setup_50E2C0()
{
#ifndef MATCHED_NATIVE
    TPanel* tab4[4];
    TPanel* tab[12];
    char name[100];
    char num[140];
    int* color;
    int i;
    if (!MakeButton_506290(this, field_918, 0x271a, 1))
        return;
    field_918[0]->SetHelp_4A21B0(0x7724, -1);
    if (!MakeButton_506290(this, &field_918[1], 0x271b, 1))
        return;
    field_918[1]->SetHelp_4A21B0(0x7725, -1);
    if (!MakeButton_506290(this, &field_918[2], 0x271c, 1))
        return;
    field_918[2]->SetHelp_4A21B0(0x7726, -1);
    if (!MakeButton_506290(this, &field_918[3], 0x271d, 1))
        return;
    field_918[3]->SetHelp_4A21B0(0x7727, -1);
    if (!MakeButton_506290(this, &field_918[4], 0x2722, 1))
        return;
    field_918[4]->SetHelp_4A21B0(0x772c, -1);
    if (!MakeButton_506290(this, &field_918[5], 0x2723, 1))
        return;
    field_918[5]->SetHelp_4A21B0(0x772d, -1);
    if (!MakeButton_506290(this, &field_918[6], 0x2721, 1))
        return;
    field_918[6]->SetHelp_4A21B0(0x772b, -1);
    if (!MakeButton_506290(this, &field_918[7], 0x271f, 1))
        return;
    field_918[7]->SetHelp_4A21B0(0x7729, -1);
    if (!MakeButton_506290(this, &field_918[8], 0x2720, 1))
        return;
    field_918[8]->SetHelp_4A21B0(0x772a, -1);
    if (!MakeButton_506290(this, &field_918[9], 0x2725, 1))
        return;
    field_918[9]->SetHelp_4A21B0(0x772e, -1);
    for (i = 0; i < 10; i++)
    {
        ((S4AF400*)field_918[i])->SetRadioGroup_4AF400((int*)field_918, 10);
        field_918[i]->SetActive_14(1);
    }
    if (!MakeButton_506290(this, &button_940, 0x2724, 0))
        return;
    button_940->SetHelp_4A21B0(0x77b0, -1);
    button_940->SetActive_14(1);
    if (!MakeButton_506290(this, &button_944, 0xfa9, 0))
        return;
    button_944->SetActive_14(0);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_960, 0x29a6))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_948))
        return;
    field_948[0]->SetHelp_4A21B0(0x7733, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_948[1]))
        return;
    field_948[1]->SetHelp_4A21B0(0x7734, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_948[2]))
        return;
    field_948[2]->SetHelp_4A21B0(0x7735, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_954, 0x299c))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_958, 0x299d))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_95c, 0x299e))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_964, 0x299f))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_968))
        return;
    drop_down_panel_968->SetHelp_4A21B0(0x773a, -1);
    if (!((S4A4570*)this)->M_4A4570(panel_908, &panel_990, 0x29a5, 0, 0,
                  GetWidth_5C07A0(),
                  GetHeight_5C05A0() - 200, 1, 1, 1, 0))
        return;
    panel_990->SetActive_14(0);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_96c, 0x29a0))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_970))
        return;
    drop_down_panel_970->SetHelp_4A21B0(0x7736, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_974, 0x29a1))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_978))
        return;
    drop_down_panel_978->SetHelp_4A21B0(0x7737, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_97c, 0x29a2))
        return;
    if (!M_506450(ctl_parent_914, &panel_980, "0", 5, 3, 0, 0))
        return;
    panel_980->SetHelp_4A21B0(0x7738, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_984, 0x29a3))
        return;
    if (!MakeText_506400(ctl_parent_914, &panel_988, "0"))
        return;
    if (!MakeButton_506290(ctl_parent_914, &button_98c, 0x29a4, 0))
        return;
    button_98c->SetHelp_4A21B0(0x7739, -1);
    for (i = 0; i < 3; i++)
        ((S4AF400*)field_948[i])->SetRadioGroup_4AF400((int*)field_948, 3);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a1c, 0x29a7))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a20))
        return;
    drop_down_panel_a20->SetHelp_4A21B0(0x773b, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_994, 0x29af))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9ec, 0x29bc))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_998))
        return;
    field_998[0]->SetHelp_4A21B0(0x773d, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_998[1]))
        return;
    field_998[1]->SetHelp_4A21B0(0x773e, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_998[2]))
        return;
    field_998[2]->SetHelp_4A21B0(0x773f, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_998[3]))
        return;
    field_998[3]->SetHelp_4A21B0(0x7740, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_998[4]))
        return;
    field_998[4]->SetHelp_4A21B0(0x7741, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9ac, 0x29b0))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9b0, 0x29b1))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9b4, 0x29b2))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9b8, 0x29b3))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9bc, 0x29b4))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9c0, 0x29b9))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_9c4))
        return;
    field_9c4[0]->SetHelp_4A21B0(0x7742, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_9c4[1]))
        return;
    field_9c4[1]->SetHelp_4A21B0(0x7743, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_9c4[2]))
        return;
    field_9c4[2]->SetHelp_4A21B0(0x7744, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_9c4[3]))
        return;
    field_9c4[3]->SetHelp_4A21B0(0x7747, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_9c4[4]))
        return;
    field_9c4[4]->SetHelp_4A21B0(0x7748, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9d8, 0x271a))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9dc, 0x2987))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9e0, 0x29ba))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9e4, 0x29bd))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_9e8, 0x29be))
        return;
    if (!MakeList_507100(ctl_parent_914, &list_9f0, &list_scroll_9f4))
        return;
    list_9f0->SetHelp_4A21B0(0x7745, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_9f8, 0x29bb, 0))
        return;
    button_9f8->SetHelp_4A21B0(0x77dd, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_9fc, 0x29c4, 0))
        return;
    button_9fc->SetHelp_4A21B0(0x77df, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_a00, 0x29c5, 0))
        return;
    button_a00->SetHelp_4A21B0(0x77de, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_a04, 0x29c6, 0))
        return;
    button_a04->SetHelp_4A21B0(0x77e0, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_a08, 0x29c7, 0))
        return;
    button_a08->SetHelp_4A21B0(0x77e1, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &text_a0c, 0x29c8))
        return;
    if (!MakeButton_506290(ctl_parent_914, &button_a10, 0x29cc, 0))
        return;
    button_a10->SetHelp_4A21B0(0x77e2, -1);
    ((S48SetBulk*)button_a10)->SetHotRectActive_48A850(3);
    button_a10->SetMultiState_4AF490(2);
    button_a10->SetTextId_4AF720(0, 0x29cc);
    button_a10->SetTextId_4AF720(1, 0x29ca);
    button_a10->SetState_F4(0);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a18, 0x29cb))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a14))
        return;
    drop_down_panel_a14->SetHelp_4A21B0(0x77e3, -1);
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_998[i])->SetRadioGroup_4AF400((int*)field_998, 5);
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_9c4[i])->SetRadioGroup_4AF400((int*)field_9c4, 5);
    if (!MakeToggleButton_513A00(ctl_parent_914, field_aa8))
        return;
    field_aa8[0]->SetHelp_4A21B0(0x775c, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_aa8[1]))
        return;
    field_aa8[1]->SetHelp_4A21B0(0x775b, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_aa8[2]))
        return;
    field_aa8[2]->SetHelp_4A21B0(0x775d, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_aa8[3]))
        return;
    field_aa8[3]->SetHelp_4A21B0(0x775e, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_aa8[4]))
        return;
    field_aa8[4]->SetHelp_4A21B0(0x775a, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_abc, 0x2777))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_ac0, 0x2778))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_ac4, 0x2779))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_ac8, 0x277a))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_acc, 0x277c))
        return;
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_aa8[i])->SetRadioGroup_4AF400((int*)field_aa8, 5);
    field_aa8[0]->SelectRadio_4AF870();
    if (!MakeList_507100(this, &list_ad0, &panel_ad4))
        return;
    list_ad0->SetHelp_4A21B0(0x775f, -1);
    ((S4A1E50*)list_ad0)->M_4A1E50(1, 0);
    if (!MakeList_507100(ctl_parent_914, &list_ae0, &panel_aec))
        return;
    list_ae0->SetHelp_4A21B0(0x775f, -1);
    ((S4A1E50*)list_ae0)->M_4A1E50(2, 0);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_adc, 0x277d))
        return;
    if (!MakeButton_506290(ctl_parent_914, &panel_ae4, 0, 1))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_ae8, 0x277e))
        return;
    for (i = 0; i < 9; i++)
    {
        if (!MakeButton_506290(ctl_parent_914, &field_af0[i], 0, 1))
            return;
    }
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_aa4))
        return;
    drop_down_panel_aa4->SetHelp_4A21B0(0x7760, -1);
    color = (int*)g_game_6645c4->Font_41F6A0(10);
    if (!MakeToggleButton_513A00(this, field_b14))
        return;
    field_b14[0]->SetHelp_4A21B0(0x7761, -1);
    field_b14[0]->SetTextId_4AF720(0, 0x277f);
    field_b14[0]->SetInt_5AED50(3);
    field_b14[0]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeToggleButton_513A00(this, &field_b14[1]))
        return;
    field_b14[1]->SetHelp_4A21B0(0x7762, -1);
    field_b14[1]->SetTextId_4AF720(0, 0x2780);
    field_b14[1]->SetInt_5AED50(3);
    field_b14[1]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeToggleButton_513A00(this, &field_b14[2]))
        return;
    field_b14[2]->SetHelp_4A21B0(0x7763, -1);
    field_b14[2]->SetTextId_4AF720(0, 0x2782);
    field_b14[2]->SetInt_5AED50(3);
    field_b14[2]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeToggleButton_513A00(this, &field_b14[3]))
        return;
    field_b14[3]->SetHelp_4A21B0(0x7764, -1);
    field_b14[3]->SetTextId_4AF720(0, 0x2781);
    field_b14[3]->SetInt_5AED50(3);
    field_b14[3]->SetFont_4AF7D0(color[0], color[1], color[2]);
    ((S4AF400*)field_b14[0])->SetRadioGroup_4AF400((int*)field_b14, 4);
    ((S4AF400*)field_b14[1])->SetRadioGroup_4AF400((int*)field_b14, 4);
    ((S4AF400*)field_b14[2])->SetRadioGroup_4AF400((int*)field_b14, 4);
    ((S4AF400*)field_b14[3])->SetRadioGroup_4AF400((int*)field_b14, 4);
    field_b14[0]->SelectRadio_4AF870();
    rec_filter_8f0 = 1;
    unit_btn_shape_b28 = new TShape("btnunit.shp", 0xc62a);
    if (!unit_btn_shape_b28 || !unit_btn_shape_b28->valid_14)
    {
        error_dc = 1;
        return;
    }
    for (i = 1; i <= 4; i++)
    {
        sub_5FCE14(name, "ico_bld%d.shp", i);
        bld_icons_b2c[i] = new TShape(name, i + 0xc610);
        if (!bld_icons_b2c[i] || !bld_icons_b2c[i]->valid_14)
        {
            error_dc = 1;
            return;
        }
    }
    bld_icons_b2c[0] = bld_icons_b2c[1];
    color = (int*)g_game_6645c4->Font_41F6A0(10);
    unit_panel_b40 = new T523A40Panel(render_area_20, ctl_parent_914, color[0], color[1], color[2],
                                 unit_btn_shape_b28, bld_icons_b2c, 0);
    if (!unit_panel_b40 || unit_panel_b40->error_dc)
    {
        error_dc = 1;
        return;
    }
    unit_panel_b40->SetActive_14(0);
    ((S4A1E50*)unit_panel_b40)->M_4A1E50(2, 0);
    ((S4A1E50*)drop_down_panel_aa4)->M_4A1E50(1, 0);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a24, 0x2864))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a80, 0x2815))
        return;
    ((S4A1E50*)panel_a80)->M_4A1E50(1, 0);
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a30))
        return;
    drop_down_panel_a30->SetHelp_4A21B0(0x7756, -1);
    M_513700(0);
    ((S4A1E50*)drop_down_panel_a30)->M_4A1E50(1, 0);
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a28))
        return;
    drop_down_panel_a28->SetHelp_4A21B0(0x774a, -1);
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a2c))
        return;
    drop_down_panel_a2c->SetHelp_4A21B0(0x774b, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, field_a38, 0x280b))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_a38[1], 0x280c))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_a38[2], 0x280d))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_a38[3], 0x280e))
        return;
    for (i = 0; i < 4; i++)
    {
        if (!M_506450(ctl_parent_914, &field_a54[i], "0", 5, 3, 0, 0))
            return;
    }
    field_a54[0]->SetHelp_4A21B0(0x774c, 1);
    field_a54[1]->SetHelp_4A21B0(0x774d, 1);
    field_a54[2]->SetHelp_4A21B0(0x774f, 1);
    field_a54[3]->SetHelp_4A21B0(0x774e, 1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a70, 0x280a))
        return;
    if (!M_506450(ctl_parent_914, &panel_a74, "", 0x1c, 0, 1, 1))
        return;
    panel_a74->SetHelp_4A21B0(0x7750, 1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a94, 0x2a3a))
        return;
    if (!M_506450(ctl_parent_914, &panel_a98, "", 0xa, 3, 0, 0))
        return;
    panel_a98->SetHelp_4A21B0(0x77e6, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, field_a78, 0x2810))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_a78[1], 0x2811))
        return;
    for (i = 0; i < 2; i++)
    {
        if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a84[i]))
            return;
    }
    drop_down_panel_a84[0]->SetHelp_4A21B0(0x7751, -1);
    drop_down_panel_a84[1]->SetHelp_4A21B0(0x7752, -1);
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a8c))
        return;
    drop_down_panel_a8c->SetHelp_4A21B0(0x7755, -1);
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_a9c))
        return;
    drop_down_panel_a9c->SetHelp_4A21B0(0x77e5, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_a90, 0x2812))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_aa0, 0x2818))
        return;
    tab[0] = field_a54[0];
    tab[1] = field_a54[1];
    tab[2] = field_a54[2];
    tab[3] = field_a54[3];
    tab[4] = panel_a74;
    tab[5] = panel_a98;
    slot54_4A1FF0(tab, 6);
    if (!MakeCheckButton_513970(ctl_parent_914, &button_b48))
        return;
    button_b48->SetHelp_4A21B0(0x7768, -1);
    if (!MakeCheckButton_513970(ctl_parent_914, &button_b4c))
        return;
    button_b4c->SetHelp_4A21B0(0x776a, -1);
    if (!MakeCheckButton_513970(ctl_parent_914, &button_b50))
        return;
    button_b50->SetHelp_4A21B0(0x776c, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, field_b54))
        return;
    field_b54[0]->SetHelp_4A21B0(0x7765, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_b54[1]))
        return;
    field_b54[1]->SetHelp_4A21B0(0x7767, -1);
    for (i = 0; i < 2; i++)
        ((S4AF400*)field_b54[i])->SetRadioGroup_4AF400((int*)field_b54, 2);
    field_b54[0]->SelectRadio_4AF870();
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b68, 0x288a))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b6c, 0x288b))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b60, 0x288c))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b64, 0x288d))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b5c, 0x10e0))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b70, 0x10e1))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b74, 0x10e2))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b78, 0x10e7))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b7c, 0x10e4))
        return;
    if (!M_506450(ctl_parent_914, &panel_b80, " ", 3, 3, 0, 0))
        return;
    panel_b80->SetHelp_4A21B0(0x776f, -1);
    if (!M_506450(ctl_parent_914, &panel_b84, " ", 2, 3, 0, 0))
        return;
    panel_b84->SetHelp_4A21B0(0x776e, -1);
    tab[0] = panel_b80;
    tab[1] = panel_b84;
    slot54_4A1FF0(tab, 2);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b88, 0x10ec))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b8c, 0x10e1))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b90, 0x10ea))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b94, 0x10e9))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_b98, 0x10eb))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_b9c))
        return;
    field_b9c[0]->SetHelp_4A21B0(0x77ba, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_b9c[1]))
        return;
    field_b9c[1]->SetHelp_4A21B0(0x77bb, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_b9c[2]))
        return;
    field_b9c[2]->SetHelp_4A21B0(0x77bc, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_b9c[3]))
        return;
    field_b9c[3]->SetHelp_4A21B0(0x77bd, -1);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_b9c[4]))
        return;
    field_b9c[4]->SetHelp_4A21B0(0x77be, -1);
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_b9c[i])->SetRadioGroup_4AF400((int*)field_b9c, 5);
    field_b9c[1]->SelectRadio_4AF870();
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_bb0, 0x10ea))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_bb4))
        return;
    drop_down_panel_bb4->SetHelp_4A21B0(0x77bf, -1);
    drop_down_panel_bb4->Clear_4B2AD0();
    drop_down_panel_bb4->AddText_4B2910("14000", 0x36b0);
    drop_down_panel_bb4->AddText_4B2910("13000", 0x32c8);
    drop_down_panel_bb4->AddText_4B2910("12000", 0x2ee0);
    drop_down_panel_bb4->AddText_4B2910("11000", 0x2af8);
    drop_down_panel_bb4->AddText_4B2910("10000", 0x2710);
    drop_down_panel_bb4->AddText_4B2910("9000", 0x2328);
    drop_down_panel_bb4->AddText_4B2910("8000", 0x1f40);
    drop_down_panel_bb4->AddText_4B2910("7000", 0x1b58);
    drop_down_panel_bb4->AddText_4B2910("6000", 0x1770);
    drop_down_panel_bb4->AddText_4B2910("5000", 0x1388);
    drop_down_panel_bb4->AddText_4B2910("4000", 0xfa0);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_bb8, 0x10e9))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_bbc))
        return;
    drop_down_panel_bbc->SetHelp_4A21B0(0x77c0, -1);
    drop_down_panel_bbc->Clear_4B2AD0();
    drop_down_panel_bbc->AddString_4B2940(0x2634, 0x3a98);
    drop_down_panel_bbc->AddString_4B2940(0x2635, 0x32c8);
    drop_down_panel_bbc->AddString_4B2940(0x2636, 0x2af8);
    drop_down_panel_bbc->AddString_4B2940(0x2637, 0x2328);
    drop_down_panel_bbc->AddString_4B2940(0x2638, 0x1b58);
    drop_down_panel_bbc->AddString_4B2940(0x2639, 0x1388);
    drop_down_panel_bbc->AddString_4B2940(0x263a, 0xbb8);
    for (i = 0; i < 5; i++)
    {
        if (!MakeToggleButton_513A00(ctl_parent_914, &field_bc4[i]))
            return;
    }
    field_bf4 = 0;
    field_bc4[0]->SetHelp_4A21B0(0x7780, -1);
    field_bc4[1]->SetHelp_4A21B0(0x7781, -1);
    field_bc4[2]->SetHelp_4A21B0(0x7782, -1);
    field_bc4[3]->SetHelp_4A21B0(0x7783, -1);
    field_bc4[4]->SetHelp_4A21B0(0x7784, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_bec, 0x2a3a))
        return;
    if (!M_506450(ctl_parent_914, &panel_bf0, "", 6, 3, 0, 0))
        return;
    panel_bf0->SetHelp_4A21B0(0x7786, -1);
    if (!M_506450(ctl_parent_914, &panel_bc0, "", 0xfff, 7, 1, 1))
        return;
    panel_bc0->SetHelp_4A21B0(-1, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bd8[0], 0x2a36))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bd8[1], 0x2a37))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bd8[2], 0x2a38))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bd8[3], 0x2a39))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bd8[4], 0x2a31))
        return;
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_bc4[i])->SetRadioGroup_4AF400((int*)field_bc4, 5);
    tab[0] = panel_bc0;
    tab[1] = panel_bf0;
    slot54_4A1FF0(tab, 2);
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bf8[0], 0x2af9))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bf8[1], 0x2afa))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &field_bf8[2], 0x2afb))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_c04, 0x2afc))
        return;
    for (i = 0; i < 4; i++)
    {
        if (!MakeDropDown_5064B0(ctl_parent_914, &field_c08[i]))
            return;
    }
    field_c08[0]->SetHelp_4A21B0(0x7788, -1);
    field_c08[1]->SetHelp_4A21B0(0x7789, -1);
    field_c08[2]->SetHelp_4A21B0(0x778a, -1);
    field_c08[3]->SetHelp_4A21B0(0x778b, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_c18, 0x2604))
        return;
    if (!MakeCheckButton_513970(ctl_parent_914, &button_c1c))
        return;
    button_c1c->SetHelp_4A21B0(0x778d, -1);
    if (!MakeText_506400(ctl_parent_914, &panel_c44, ""))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_c20))
        return;
    drop_down_panel_c20->SetHelp_4A21B0(0x778f, -1);
    for (i = 0; i < 3; i++)
    {
        if (!MakeToggleButton_513A00(ctl_parent_914, &field_c2c[i]))
            return;
        if (!MakeLabel_5063B0(ctl_parent_914, &field_c38[i], i + 0x32db))
            return;
    }
    for (i = 0; i < 3; i++)
        ((S4AF400*)field_c2c[i])->SetRadioGroup_4AF400((int*)field_c2c, 3);
    field_c2c[0]->SetHelp_4A21B0(0x77f0, -1);
    field_c2c[1]->SetHelp_4A21B0(0x77f1, -1);
    field_c2c[2]->SetHelp_4A21B0(0x77f2, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_c24, 0x32da))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_c28))
        return;
    drop_down_panel_c28->SetHelp_4A21B0(0x77ed, -1);
    drop_down_panel_c28->AddString_4B2940(0x2bd4, 4);
    drop_down_panel_c28->AddString_4B2940(0x2bd3, 3);
    drop_down_panel_c28->AddString_4B2940(0x2bd2, 2);
    drop_down_panel_c28->AddString_4B2940(0x2bd1, 1);
    drop_down_panel_c28->AddString_4B2940(0x2bd0, 0);
    edit_player_8fa = (short)g_game_6645c4->Get9BE_4219E0();
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_c48, 0x32de))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_c4c, 0x32df))
        return;
    if (!MakeList_507100(ctl_parent_914, &panel_c50, &panel_c54))
        return;
    ((S4A2100*)panel_c50)->SetE8_4A21B0(0x77e8, -1);
    if (!MakeList_507100(ctl_parent_914, &list_c58, &panel_c5c))
        return;
    list_c58->SetHelp_4A21B0(0x77e7, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_c60, 0x32e0, 0))
        return;
    button_c60->SetHelp_4A21B0(0x77eb, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_c64, 0x32e1, 0))
        return;
    button_c64->SetHelp_4A21B0(0x77ec, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_c68, 0x32e2, 0))
        return;
    button_c68->SetHelp_4A21B0(0x77e9, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_c6c, 0x32e3, 0))
        return;
    button_c6c->SetHelp_4A21B0(0x77ea, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_c70, 0x32e6, 0))
        return;
    button_c70->SetHelp_4A21B0(0x77ee, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_c74, 0x32e7, 0))
        return;
    button_c74->SetHelp_4A21B0(0x77ef, -1);
    for (i = 0; i < 8; i++)
    {
        sub_5FCE14(num, "%d", i + 1);
        if (!MakeText_506400(ctl_parent_914, &field_c98[i], num))
            return;
    }
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_cb8))
        return;
    drop_down_panel_cb8->SetHelp_4A21B0(0x77a1, -1);
    for (i = 0; i < 8; i++)
    {
        if (!MakeToggleButton_513A00(ctl_parent_914, &field_ccc[i][0]))
            return;
        field_ccc[i][0]->SetHelp_4A21B0(0x77a3, -1);
        if (!MakeToggleButton_513A00(ctl_parent_914, &field_ccc[i][1]))
            return;
        field_ccc[i][1]->SetHelp_4A21B0(0x77a4, -1);
        if (!MakeToggleButton_513A00(ctl_parent_914, &field_ccc[i][2]))
            return;
        field_ccc[i][2]->SetHelp_4A21B0(0x77a5, -1);
        ((S4AF400*)field_ccc[i][0])->SetRadioGroup_4AF400((int*)field_ccc[i], 3);
        ((S4AF400*)field_ccc[i][1])->SetRadioGroup_4AF400((int*)field_ccc[i], 3);
        ((S4AF400*)field_ccc[i][2])->SetRadioGroup_4AF400((int*)field_ccc[i], 3);
        field_ccc[i][1]->SelectRadio_4AF870();
        if (!MakeCheckButton_513970(ctl_parent_914, &field_d2c[i]))
            return;
        field_d2c[i]->SetHelp_4A21B0(0x77a2, -1);
    }
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_cbc, 0x29cd))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_cc0, 0x29ce))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_cc4, 0x29cf))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_cc8, 0x29d0))
        return;
    if (!MakeLabel_5063B0(this, &panel_d54, 0x29db))
        return;
    ((S4BB9E0*)panel_d54)->SetAlign_4BB9E0(0, 0);
    if (!MakeList_507100(this, &list_d4c, &panel_d50))
        return;
    list_d4c->SetHelp_4A21B0(0x77f6, -1);
    ((S4A1E50*)list_d4c)->M_4A1E50(1, 0);
    if (!MakeButton_506290(this, &button_d58, 0x29d5, 0))
        return;
    button_d58->SetHelp_4A21B0(0x77f7, -1);
    if (!MakeButton_506290(this, &button_d5c, 0x29d6, 0))
        return;
    button_d5c->SetHelp_4A21B0(0x77f8, -1);
    if (!MakeButton_506290(this, &button_d60, 0x29d7, 0))
        return;
    button_d60->SetHelp_4A21B0(0x77f9, -1);
    if (!M_5062E0(this, &button_d64, "^", 0, 0, 0))
        return;
    button_d64->SetHelp_4A21B0(0x77fa, -1);
    if (!M_5062E0(this, &button_d68, "v", 0, 0, 0))
        return;
    button_d68->SetHelp_4A21B0(0x77fb, -1);
    if (!MakeLabel_5063B0(this, &panel_d74, 0x29dc))
        return;
    ((S4BB9E0*)panel_d74)->SetAlign_4BB9E0(0, 0);
    ((S4BB9E0*)panel_d74)->SetAlign_4BB9E0(0, 0);
    if (!MakeList_507100(this, &list_d6c, &panel_d70))
        return;
    list_d6c->SetHelp_4A21B0(0x77fc, -1);
    ((S4A1E50*)list_d6c)->M_4A1E50(1, 0);
    if (!M_5062E0(this, &button_d78, "^", 0, 0, 0))
        return;
    button_d78->SetHelp_4A21B0(0x77fd, -1);
    if (!M_5062E0(this, &button_d7c, "v", 0, 0, 0))
        return;
    button_d7c->SetHelp_4A21B0(0x77fe, -1);
    if (!MakeButton_506290(this, &button_d80, 0x29d8, 0))
        return;
    button_d80->SetHelp_4A21B0(0x77ff, -1);
    if (!MakeButton_506290(this, &button_d84, 0x29d9, 0))
        return;
    button_d84->SetHelp_4A21B0(0x7800, -1);
    if (!MakeButton_506290(this, &button_d88, 0x29da, 0))
        return;
    button_d88->SetHelp_4A21B0(0x7801, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_d8c, 0x29f7))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_d90))
        return;
    drop_down_panel_d90->SetHelp_4A21B0(0x7802, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_d94, 0x29df))
        return;
    if (!M_506450(ctl_parent_914, &panel_d98, "", 0xfff, 7, 1, 1))
        return;
    panel_d98->SetHelp_4A21B0(0x7803, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_d9c, 0x29e0))
        return;
    if (!M_506450(ctl_parent_914, &panel_da0, "", 0x14, 3, 0, 0))
        return;
    panel_da0->SetHelp_4A21B0(0x7804, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_da4, 0x29de))
        return;
    if (!M_506450(ctl_parent_914, &panel_da8, "", 0xfff, 0, 1, 1))
        return;
    panel_da8->SetHelp_4A21B0(0x7805, -1);
    color = (int*)g_game_6645c4->Font_41F6A0(10);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_dac, 0x29fe))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_db0))
        return;
    field_db0[0]->SetHelp_4A21B0(0x7806, -1);
    field_db0[0]->SetTextId_4AF720(0, 0x29ff);
    field_db0[0]->SetInt_5AED50(3);
    field_db0[0]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_db0[1]))
        return;
    field_db0[1]->SetHelp_4A21B0(0x7807, -1);
    field_db0[1]->SetTextId_4AF720(0, 0x2a00);
    field_db0[1]->SetInt_5AED50(3);
    field_db0[1]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_db8, 0x2a01))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_dbc))
        return;
    field_dbc[0]->SetHelp_4A21B0(0x7808, -1);
    field_dbc[0]->SetTextId_4AF720(0, 0x2a02);
    field_dbc[0]->SetInt_5AED50(3);
    field_dbc[0]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_dbc[1]))
        return;
    field_dbc[1]->SetHelp_4A21B0(0x7809, -1);
    field_dbc[1]->SetTextId_4AF720(0, 0x2a03);
    field_dbc[1]->SetInt_5AED50(3);
    field_dbc[1]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_dc8, 0x2a12))
        return;
    if (!M_506450(ctl_parent_914, &panel_dc4, "", 0xfff, 3, 0, 0))
        return;
    panel_dc4->SetHelp_4A21B0(0x780a, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_dcc, 0x2a11))
        return;
    if (!MakeToggleButton_513A00(ctl_parent_914, field_dd0))
        return;
    field_dd0[0]->SetHelp_4A21B0(0x780b, -1);
    field_dd0[0]->SetTextId_4AF720(0, 0x2a02);
    field_dd0[0]->SetInt_5AED50(3);
    field_dd0[0]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeToggleButton_513A00(ctl_parent_914, &field_dd0[1]))
        return;
    field_dd0[1]->SetHelp_4A21B0(0x780c, -1);
    field_dd0[1]->SetTextId_4AF720(0, 0x2a03);
    field_dd0[1]->SetInt_5AED50(3);
    field_dd0[1]->SetFont_4AF7D0(color[0], color[1], color[2]);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_dd8, 0x29e1))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_ddc))
        return;
    drop_down_panel_ddc->SetHelp_4A21B0(0x780d, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_de0, 0x29e2))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_de4))
        return;
    drop_down_panel_de4->SetHelp_4A21B0(0x780e, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_de8, 0x29e3))
        return;
    if (!M_506450(ctl_parent_914, &panel_dec, "", 0xa, 3, 0, 0))
        return;
    panel_dec->SetHelp_4A21B0(0x780f, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_df0, 0x29e4, 0))
        return;
    button_df0->SetHelp_4A21B0(0x7810, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_df4, 0x29e5, 0))
        return;
    button_df4->SetHelp_4A21B0(0x7811, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_df8, 0x29fc, 0))
        return;
    button_df8->SetHelp_4A21B0(0x7812, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_dfc, 0x29fd, 0))
        return;
    button_dfc->SetHelp_4A21B0(0x7813, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_e00, 0x29e6, 0))
        return;
    button_e00->SetHelp_4A21B0(0x7814, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_e04, 0x29e7, 0))
        return;
    button_e04->SetHelp_4A21B0(0x7815, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_e08, 0x2a06, 0))
        return;
    button_e08->SetHelp_4A21B0(0x7818, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_e0c, 0x2a07, 0))
        return;
    button_e0c->SetHelp_4A21B0(0x7819, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_e10, 0x29e8, 0))
        return;
    button_e10->SetHelp_4A21B0(0x7816, -1);
    if (!MakeButton_506290(ctl_parent_914, &button_e14, 0x29e9, 0))
        return;
    button_e14->SetHelp_4A21B0(0x7817, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e18, 0x2a0c))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e1c))
        return;
    drop_down_panel_e1c->SetHelp_4A21B0(0x781a, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e20, 0x29ea))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e24))
        return;
    drop_down_panel_e24->SetHelp_4A21B0(0x781b, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e48, 0x29ee))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e4c))
        return;
    drop_down_panel_e4c->SetHelp_4A21B0(0x781f, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e50, 0x29f8))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e54))
        return;
    drop_down_panel_e54->SetHelp_4A21B0(0x7820, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e28, 0x29eb))
        return;
    if (!M_506450(ctl_parent_914, &panel_e2c, "", 0xa, 3, 0, 0))
        return;
    panel_e2c->SetHelp_4A21B0(0x781c, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e30, 0x2a13))
        return;
    if (!M_506450(ctl_parent_914, &panel_e34, "", 1, 3, 0, 0))
        return;
    panel_e34->SetHelp_4A21B0(0x782a, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e38, 0x29ec))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e3c))
        return;
    drop_down_panel_e3c->SetHelp_4A21B0(0x781d, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e40, 0x29ed))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e44))
        return;
    drop_down_panel_e44->SetHelp_4A21B0(0x781e, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e58, 0x29f6))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e5c))
        return;
    drop_down_panel_e5c->SetHelp_4A21B0(0x7821, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e60, 0x29f0))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e64))
        return;
    drop_down_panel_e64->SetHelp_4A21B0(0x7822, -1);
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e68))
        return;
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e6c, 0x29fb))
        return;
    if (!M_506450(ctl_parent_914, &panel_e70, "", 0xa, 3, 0, 0))
        return;
    panel_e70->SetHelp_4A21B0(0x7823, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e74, 0x29f1))
        return;
    if (!M_506450(ctl_parent_914, &panel_e78, "", 0x32, 7, 1, 1))
        return;
    panel_e78->SetHelp_4A21B0(0x7824, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e7c, 0x29e0))
        return;
    if (!M_506450(ctl_parent_914, &panel_e80, "", 0x14, 3, 0, 0))
        return;
    panel_e80->SetHelp_4A21B0(0x7825, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e84, 0x29f2))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e88))
        return;
    drop_down_panel_e88->SetHelp_4A21B0(0x7826, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e8c, 0x29f3))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e90))
        return;
    drop_down_panel_e90->SetHelp_4A21B0(0x7827, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e94, 0x2a14))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_e98))
        return;
    drop_down_panel_e98->SetHelp_4A21B0(0x782b, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_e9c, 0x2a04))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_ea0))
        return;
    drop_down_panel_ea0->SetHelp_4A21B0(0x7828, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_ea4, 0x2a05))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_ea8))
        return;
    drop_down_panel_ea8->SetHelp_4A21B0(0x7829, -1);
    if (!MakeLabel_5063B0(ctl_parent_914, &panel_eac, 0x2a16))
        return;
    if (!MakeDropDown_5064B0(ctl_parent_914, &drop_down_panel_eb0))
        return;
    drop_down_panel_eb0->SetHelp_4A21B0(0x782c, -1);
    drop_down_panel_e64->M_4B27F0(1);
    FillFiles_5135E0(drop_down_panel_e64, (g_game_6645c4->progInfo_24->dir_125d), ".mp3", 1, 0, 0);
    drop_down_panel_e68->M_4B27F0(1);
    FillFiles_5135E0(drop_down_panel_e68, (g_game_6645c4->progInfo_24->dir_125d), ".wav", 0, 0, 0);
    for (i = 0; i < drop_down_panel_e68->M_4B26F0(); i++)
        drop_down_panel_e64->AddText_4B2910((char*)drop_down_panel_e68->M_4B2A70(i), drop_down_panel_e68->M_4B2AB0(i));
    drop_down_panel_e64->SelectByValue_4B2810(0);
    ((S4AF400*)field_db0[0])->SetRadioGroup_4AF400((int*)field_db0, 2);
    ((S4AF400*)field_db0[1])->SetRadioGroup_4AF400((int*)field_db0, 2);
    ((S4AF400*)field_dbc[0])->SetRadioGroup_4AF400((int*)field_dbc, 2);
    ((S4AF400*)field_dbc[1])->SetRadioGroup_4AF400((int*)field_dbc, 2);
    ((S4AF400*)field_dd0[0])->SetRadioGroup_4AF400((int*)field_dd0, 2);
    ((S4AF400*)field_dd0[1])->SetRadioGroup_4AF400((int*)field_dd0, 2);
    tab4[0] = panel_da8;
    tab4[1] = panel_da0;
    tab4[2] = panel_dc4;
    tab4[3] = panel_d98;
    slot54_4A1FF0(tab4, 4);
    panel_e34->SetTabLinks_D4(0, 0);
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x511830 — lay out the editor's controls (called from Resize_50A1C0):
// the ten tab buttons, the per-tab control groups (+0x18 anchored layout,
// +0x1C absolute rects) and, for tabs 4 / 10, the unit lists with their
// scroll bars shown only when the list overflows.
// WIP, 53 diff lines, size exact (7600): (1) tab 10: orig reloads +0xD54 into
// ecx for its own +0x18 call and assigns below = +0xD54 after it; written that
// way (below after the call) VC6 swaps below/half into ebx/edi everywhere
// (73 lines), so below is assigned before the call (ours reuses edi as ecx).
// (2) first x/y loop: orig x=edi, y=ebx, ptr=ebp; ours ptr=edi, x=ebx, y=ebp
// (an index form gets the roles right but adds a per-row base pointer, +16 bytes).
// Local declaration order matters here (permute.py found it).
// Wave 5 (ralog): p prio 462 > x 412 > y 328; p's declaration position, an
// early `p = field_a54`, x assigned before p, and two pointers (a38/a54) don't
// reorder them; `field_a38[i]/field_a54[i]` with a running i gets the roles
// but adds the per-row base pointer.
// blk-near 2026-12-18: 4 tries + guided_search (no improvement), best blk 30 (baseline), no drop.
// wave 4 2026-12-21 (blk 30): with `below = field_d54;` after the d54 call (the original's reload) the
// regs swap because half (420) beats below (406); raforce below >= 421 gives 27, plus `_p$` <= 300 gives 13
// (prioscan on that form: closer 13, pairs only). The p loop as `field_a38[k]/field_a54[k]` with a
// running k gets x/y/ptr right (21) but adds the per-row base IV; p++ forms, `x = 200` before p: 30.
// wave 5 2026-12-21 (blk 30 -> 21): the a38/a54 grid loop as `field_a38[i]/field_a54[i]` with a running i
// (x/y/ptr roles right); left: C2 then rebuilds the row base per outer iteration (`mov eax,[esp+0x14];
// mov ebp,eax; add eax,8`) where the original runs one pointer across both loops. Base pointer inside the
// row/inner loop, `i++` in the for header, `self->`: 21..29.
// Tried scoped d54 local for below/call (30), move below assignment after field_d54 call (67),
// swap half/below decl order (30), move below assignment before GetHeight computation (68); guided_search 30 -> 30.
// wave 6 2026-12-21: block-local k, `field_a54[i++]`, `i++` in the for header, a do-while for either
// loop, `field_a54[i - 7]` for a38, a `q = &field_a54[i]` pointer: 21..25 (the per-row base stays).
WIP_FUNC(0x511830)
void TRIBE_Screen_Sed::Layout_511830()
{
#ifndef MATCHED_NATIVE
    int i;
    int y;
    TPanel* below;
    int x;
    int h;
    int lh;
    int half;
    int vis;

    if (!panel_908)
        return;
    for (i = 0; i < 5; i++)
        field_918[i]->SetPositioning_18(7, 2, 2, 2, 2, 50, 109, 22, 22, i == 0 ? 0 : (int)field_918[i - 1], 0, 0, 0);
    for (i = 5; i < 10; i++)
        field_918[i]->SetPositioning_18(7, 2, 2, 2, 2, 50, 109, 22, 22, i == 5 ? 0 : (int)field_918[i - 1], (int)field_918[i - 5], 0, 0);
    button_940->SetPositioning_18(9, 2, 5, 3, 3, 58, 58, 20, 40, 0, 0, 0, 0);
    button_944->SetPositioning_18(10, 5, 5, 5, 5, 20, 20, 20, 20, 0, 0, 0, 0);
    panel_90c->SetPositioning_18(10, 0, 2, 0, 2, 230, 230, 135, 135, 0, 0, 0, 0);
    ctl_parent_914->SetPositioning_18(8, 2, 2, 2, 2, 0, 0, 150, 150, 0, 0, (int)panel_90c, 0);
    field_b14[0]->SetPositioning_18(8, 1, 1, 0, 1, 113, 113, 23, 23, 0, 0, 0, (int)field_b14[2]);
    field_b14[1]->SetPositioning_18(8, 1, 1, 1, 2, 114, 114, 23, 23, (int)field_b14[0], 0, 0, (int)field_b14[2]);
    field_b14[2]->SetPositioning_18(8, 1, 0, 0, 1, 113, 113, 23, 23, 0, (int)field_b14[0], 0, (int)ctl_parent_914);
    field_b14[3]->SetPositioning_18(8, 1, 0, 1, 2, 114, 114, 23, 23, (int)field_b14[2], (int)field_b14[0], 0, (int)ctl_parent_914);
    button_d88->SetPositioning_18(8, 1, 0, 1, 3, 225, 225, 22, 22, 0, 0, 0, (int)ctl_parent_914);
    button_d80->SetPositioning_18(8, 1, 0, 0, 1, 112, 112, 22, 22, 0, 0, 0, (int)button_d88);
    button_d84->SetPositioning_18(8, 1, 0, 0, 1, 112, 112, 22, 22, (int)button_d80, 0, 0, (int)button_d88);
    below = 0;
    if (tab_8d8 == 4) {
        list_ad0->SetPositioning_18(7, 0, 6, 0, 0, 250, 250, 0, 0, 0, (int)button_940, 0, (int)field_b14[0]);
        below = list_ad0;
        vis = ((S4BCE50*)below)->GetVisibleLines_4BCE50();
        if (list_ad0->GetLineCount_4BCE40() > vis) {
            list_ad0->SetPositioning_18(7, 0, 6, 0, 1, 230, 230, 0, 0, 0, (int)button_940, 0, (int)field_b14[0]);
            panel_ad4->SetPositioning_18(7, 1, 1, 1, 0, 20, 20, 0, 0, (int)list_ad0, (int)button_940, 0, (int)field_b14[0]);
            below = panel_ad4;
        }
    } else if (tab_8d8 == 10) {
        h = GetHeight_5C05A0() - 190;
        below = panel_d54;
        panel_d54->SetPositioning_18(7, 0, 10, 2, 0, 225, 225, 22, 22, 0, (int)button_940, 0, 0);
        lh = (h - 66) / 3;
        list_d4c->SetPositioning_18(7, 0, 0, 0, 1, 200, 200, 100, lh, 0, (int)below, 0, 0);
        half = list_d4c->GetHeight_5C05A0() / 2;
        button_d64->SetPositioning_18(7, 0, 0, 0, 1, 25, 25, half, half, (int)list_d4c, (int)panel_d54, 0, (int)button_d68);
        button_d68->SetPositioning_18(7, 0, 1, 0, 1, 25, 25, half, half, (int)list_d4c, (int)button_d64, 0, (int)button_d5c);
        if (list_d4c->GetLineCount_4BCE40() > ((S4BCE50*)list_d4c)->GetVisibleLines_4BCE50()) {
            list_d4c->SetPositioning_18(7, 0, 0, 0, 1, 200, 200, 100, lh, 0, (int)panel_d54, 0, 0);
            panel_d50->SetPositioning_18(7, 1, 0, 1, 0, 20, 20, 100, lh, (int)list_d4c, (int)panel_d54, 0, 0);
            button_d64->SetPositioning_18(7, 0, 0, 0, 1, 25, 25, half, half, (int)panel_d50, (int)panel_d54, 0, (int)button_d68);
            button_d68->SetPositioning_18(7, 0, 1, 0, 1, 25, 25, half, half, (int)panel_d50, (int)button_d64, 0, (int)button_d5c);
        }
        button_d58->SetPositioning_18(7, 0, 1, 0, 1, 75, 75, 22, 22, 0, (int)list_d4c, 0, 0);
        button_d5c->SetPositioning_18(7, 0, 1, 0, 1, 75, 75, 22, 22, (int)button_d58, (int)list_d4c, 0, 0);
        button_d60->SetPositioning_18(7, 0, 1, 0, 1, 75, 75, 22, 22, (int)button_d5c, (int)list_d4c, 0, 0);
        panel_d74->SetPositioning_18(7, 0, 5, 0, 0, 225, 225, 22, 22, 0, (int)button_d58, 0, 0);
        list_d6c->SetPositioning_18(7, 0, 0, 0, 1, 200, 200, 100, h, 0, (int)panel_d74, 0, (int)button_d80);
        half = list_d6c->GetHeight_5C05A0() / 2;
        button_d78->SetPositioning_18(7, 0, 0, 0, 1, 25, 25, half, half, (int)list_d6c, (int)panel_d74, 0, (int)button_d7c);
        button_d7c->SetPositioning_18(7, 0, 1, 0, 1, 25, 25, half, half, (int)list_d6c, (int)button_d78, 0, (int)button_d80);
        if (list_d6c->GetLineCount_4BCE40() > ((S4BCE50*)list_d6c)->GetVisibleLines_4BCE50()) {
            list_d6c->SetPositioning_18(7, 0, 0, 0, 1, 200, 200, 100, h, 0, (int)panel_d74, 0, (int)button_d80);
            panel_d70->SetPositioning_18(7, 1, 0, 1, 1, 20, 20, 100, h, (int)list_d6c, (int)panel_d74, 0, (int)button_d80);
            button_d78->SetPositioning_18(7, 0, 0, 0, 1, 25, 25, half, half, (int)panel_d70, (int)panel_d74, 0, (int)button_d7c);
            button_d7c->SetPositioning_18(7, 0, 1, 0, 1, 25, 25, half, half, (int)panel_d70, (int)button_d78, 0, (int)button_d80);
        }
    }
    panel_908->SetPositioning_18(7, 1, 6, 0, 3, 0, 0, 0, 0, (int)below, (int)button_940, 0, (int)ctl_parent_914);
    panel_908->SetRedraw_20(2);
    help_text_910->SetPositioning_18(8, 4, 4, 4, 4, 0, 0, 50, 50, 0, 0, 0, 0);
    panel_960->slot_07(4, 4, 120, 22);
    field_948[0]->slot_07(4, 22, 22, 22);
    field_948[1]->slot_07(4, 44, 22, 22);
    field_948[2]->slot_07(4, 66, 22, 22);
    panel_954->slot_07(26, 22, 150, 22);
    panel_958->slot_07(26, 44, 150, 22);
    panel_95c->slot_07(26, 66, 150, 22);
    panel_96c->slot_07(180, 4, 250, 22);
    drop_down_panel_970->slot_07(180, 22, 250, 22);
    panel_974->slot_07(180, 48, 250, 22);
    drop_down_panel_978->slot_07(180, 66, 250, 22);
    panel_964->slot_07(180, 48, 250, 22);
    drop_down_panel_968->slot_07(180, 66, 250, 22);
    panel_97c->slot_07(26, 90, 150, 22);
    panel_980->slot_07(26, 112, 60, 22);
    panel_984->slot_07(26, 90, 150, 22);
    panel_988->slot_07(26, 112, 60, 22);
    button_98c->slot_07(190, 96, 220, 38);
    panel_9c0->slot_07(2, 1, 115, 20);
    field_9c4[0]->slot_07(2, 23, 25, 22);
    field_9c4[1]->slot_07(2, 45, 25, 22);
    field_9c4[2]->slot_07(2, 67, 25, 22);
    field_9c4[3]->slot_07(2, 89, 25, 22);
    field_9c4[4]->slot_07(2, 111, 25, 22);
    panel_9d8->slot_07(27, 23, 130, 22);
    panel_9dc->slot_07(27, 45, 130, 22);
    panel_9e0->slot_07(27, 67, 130, 22);
    panel_9e4->slot_07(27, 89, 130, 22);
    panel_9e8->slot_07(27, 111, 130, 22);
    list_9f0->slot_07(158, 20, 200, 85);
    panel_9ec->slot_07(158, 1, 200, 18);
    panel_994->slot_07(360, 1, 110, 18);
    field_998[0]->slot_07(363, 20, 25, 20);
    field_998[1]->slot_07(363, 40, 25, 20);
    field_998[2]->slot_07(363, 60, 25, 20);
    field_998[3]->slot_07(363, 80, 25, 20);
    field_998[4]->slot_07(363, 100, 25, 20);
    panel_9ac->slot_07(389, 20, 130, 20);
    panel_9b0->slot_07(389, 40, 130, 20);
    panel_9b4->slot_07(389, 60, 130, 20);
    panel_9b8->slot_07(389, 80, 130, 20);
    panel_9bc->slot_07(389, 100, 130, 20);
    text_a0c->slot_07(158, 1, 400, 18);
    ((TTextPanel*)text_a0c)->SetAlign_4BB9E0(0, 3);
    button_9f8->slot_07(158, 20, 400, 20);
    button_9fc->slot_07(158, 40, 200, 20);
    button_a00->slot_07(358, 40, 200, 20);
    button_a04->slot_07(158, 60, 200, 20);
    button_a08->slot_07(358, 60, 200, 20);
    button_a10->slot_07(158, 80, 400, 20);
    panel_a18->slot_07(370, 108, 200, 18);
    drop_down_panel_a14->slot_07(370, 126, 150, 20);
    panel_a1c->slot_07(158, 108, 200, 18);
    drop_down_panel_a20->slot_07(158, 126, 200, 20);
    drop_down_panel_a28->slot_07(4, 2, 150, 20);
    panel_a24->slot_07(4, 30, 150, 20);
    drop_down_panel_a2c->slot_07(4, 52, 150, 22);
    panel_a80->slot_07(4, 78, 170, 22);
    drop_down_panel_a30->slot_07(4, 100, 170, 22);
    i = 0;
    for (x = 200; x < 350; x += 75)
        for (y = 22; y < 110; y += 44) {
            field_a38[i]->slot_07(x, y - 20, 70, 20);
            field_a54[i]->slot_07(x, y, 70, 20);
            i++;
        }
    panel_a70->slot_07(400, 2, 100, 20);
    panel_a74->slot_07(400, 22, 125, 20);
    panel_a94->slot_07(400, 48, 150, 20);
    panel_a98->slot_07(400, 68, 125, 20);
    i = 0;
    for (y = 22; y < 110; y += 44) {
        field_a78[i]->slot_07(640, y - 20, 150, 20);
        drop_down_panel_a84[i]->slot_07(640, y, 150, 20);
        i++;
    }
    panel_a90->slot_07(400, 92, 200, 18);
    drop_down_panel_a8c->slot_07(400, 110, 330, 22);
    panel_aa0->slot_07(200, 92, 150, 20);
    drop_down_panel_a9c->slot_07(200, 110, 150, 20);
    unit_panel_b40->SetPositioning_18(8, 3, 3, 3, 3, 150, 150, 105, 105, 0, 0, 0, 0);
    drop_down_panel_aa4->slot_07(4, 4, 150, 22);
    list_ae0->slot_07(160, 22, 230, 90);
    panel_adc->slot_07(160, 2, 230, 22);
    panel_ae4->slot_07(160, 117, 20, 20);
    panel_ae8->slot_07(180, 117, 210, 22);
    field_af0[0]->slot_07(320, 14, 30, 30);
    field_af0[1]->slot_07(351, 14, 30, 30);
    field_af0[2]->slot_07(382, 14, 30, 30);
    field_af0[3]->slot_07(320, 45, 30, 30);
    field_af0[4]->slot_07(351, 45, 30, 30);
    field_af0[5]->slot_07(382, 45, 30, 30);
    field_af0[6]->slot_07(320, 76, 30, 30);
    field_af0[7]->slot_07(351, 76, 30, 30);
    field_af0[8]->slot_07(382, 76, 30, 30);
    field_aa8[0]->slot_07(400, 4, 25, 25);
    field_aa8[1]->slot_07(400, 29, 25, 25);
    field_aa8[2]->slot_07(400, 54, 25, 25);
    field_aa8[3]->slot_07(400, 79, 25, 25);
    field_aa8[4]->slot_07(400, 104, 25, 25);
    panel_abc->slot_07(425, 4, 150, 22);
    panel_ac0->slot_07(425, 29, 150, 22);
    panel_ac4->slot_07(425, 54, 150, 22);
    panel_ac8->slot_07(425, 79, 150, 22);
    panel_acc->slot_07(425, 104, 150, 22);
    panel_b5c->slot_07(14, 0, 180, 18);
    field_b9c[0]->slot_07(14, 18, 20, 18);
    field_b9c[1]->slot_07(14, 38, 20, 18);
    field_b9c[2]->slot_07(14, 58, 20, 18);
    field_b9c[3]->slot_07(14, 78, 20, 18);
    field_b9c[4]->slot_07(14, 98, 20, 18);
    panel_b88->slot_07(34, 18, 150, 18);
    panel_b8c->slot_07(34, 38, 150, 18);
    panel_b90->slot_07(34, 58, 150, 18);
    panel_b94->slot_07(34, 78, 150, 18);
    panel_b98->slot_07(34, 98, 150, 18);
    panel_bb0->slot_07(190, 18, 130, 18);
    drop_down_panel_bb4->slot_07(190, 40, 130, 22);
    panel_bb8->slot_07(190, 18, 220, 18);
    drop_down_panel_bbc->slot_07(190, 40, 220, 22);
    button_b48->slot_07(190, 18, 20, 18);
    button_b4c->slot_07(190, 38, 20, 18);
    button_b50->slot_07(190, 58, 20, 18);
    panel_b70->slot_07(210, 18, 150, 18);
    panel_b74->slot_07(210, 38, 150, 18);
    panel_b7c->slot_07(210, 58, 150, 18);
    panel_b60->slot_07(370, 0, 120, 18);
    panel_b80->slot_07(370, 38, 50, 18);
    panel_b84->slot_07(370, 58, 50, 18);
    field_b54[0]->slot_07(430, 18, 20, 18);
    field_b54[1]->slot_07(430, 38, 20, 18);
    panel_b68->slot_07(450, 18, 120, 18);
    panel_b6c->slot_07(450, 38, 120, 18);
    i = 0;
    for (y = 8; y < 118; y += 22) {
        field_bc4[i]->slot_07(4, y, 30, 22);
        field_bd8[i]->slot_07(36, y, 200, 22);
        i++;
    }
    panel_bc0->SetPositioning_18(7, 240, 24, 40, 4, 0, 0, 0, 0, 0, 0, 0, 0);
    panel_bec->slot_07(330, 2, 150, 20);
    panel_bf0->slot_07(240, 2, 90, 20);
    i = 0;
    for (y = 22; y < 154; y += 44) {
        field_bf8[i]->slot_07(4, y - 18, 220, 18);
        field_c08[i]->slot_07(4, y, 220, 22);
        i++;
    }
    panel_c04->slot_07(250, 4, 220, 18);
    field_c08[3]->slot_07(250, 22, 220, 22);
    drop_down_panel_c20->slot_07(4, 2, 150, 20);
    button_c1c->slot_07(4, 30, 20, 20);
    panel_c18->slot_07(24, 30, 150, 20);
    panel_c24->slot_07(4, 53, 150, 20);
    drop_down_panel_c28->slot_07(4, 71, 150, 22);
    button_c70->slot_07(4, 103, 150, 22);
    button_c74->slot_07(4, 125, 150, 22);
    field_c2c[0]->slot_07(260, 2, 20, 20);
    field_c38[0]->slot_07(280, 2, 150, 20);
    field_c2c[1]->slot_07(440, 2, 20, 20);
    field_c38[1]->slot_07(460, 2, 150, 20);
    field_c2c[2]->slot_07(610, 2, 20, 20);
    field_c38[2]->slot_07(630, 2, 150, 20);
    panel_c48->slot_07(260, 30, 240, 20);
    panel_c4c->slot_07(550, 30, 240, 20);
    ((TPanel*)panel_c50)->slot_07(260, 50, 240, 98);
    list_c58->slot_07(550, 50, 240, 98);
    button_c68->slot_07(510, 50, 30, 20);
    button_c6c->slot_07(510, 75, 30, 20);
    button_c60->slot_07(510, 100, 30, 20);
    button_c64->slot_07(510, 125, 30, 20);
    drop_down_panel_cb8->slot_07(4, 4, 150, 22);
    i = 0;
    for (x = 300; x < 548; x += 31) {
        field_c98[i]->slot_07(x, 28, 30, 22);
        field_ccc[i][0]->slot_07(x, 52, 26, 18);
        field_ccc[i][1]->slot_07(x, 72, 26, 18);
        field_ccc[i][2]->slot_07(x, 92, 26, 18);
        field_d2c[i]->slot_07(x, 112, 26, 18);
        i++;
    }
    panel_cbc->slot_07(2, 52, 175, 22);
    panel_cc0->slot_07(2, 72, 175, 22);
    panel_cc4->slot_07(2, 92, 175, 22);
    panel_cc8->slot_07(2, 112, 175, 22);
    panel_da4->slot_07(2, 4, 175, 22);
    panel_da8->slot_07(2, 26, 175, 22);
    panel_d9c->slot_07(2, 48, 175, 22);
    panel_da0->slot_07(2, 70, 175, 22);
    panel_dc8->slot_07(2, 92, 175, 22);
    panel_dc4->slot_07(2, 114, 175, 22);
    panel_d94->slot_07(180, 2, 200, 22);
    panel_d98->slot_07(180, 24, 200, 100);
    panel_dcc->slot_07(390, 4, 180, 22);
    field_dd0[0]->slot_07(390, 26, 60, 22);
    field_dd0[1]->slot_07(450, 26, 60, 22);
    panel_dac->slot_07(390, 48, 180, 22);
    field_db0[0]->slot_07(390, 70, 60, 22);
    field_db0[1]->slot_07(450, 70, 60, 22);
    panel_db8->slot_07(390, 92, 180, 22);
    field_dbc[0]->slot_07(390, 114, 60, 22);
    field_dbc[1]->slot_07(450, 114, 60, 22);
    panel_dd8->slot_07(4, 2, 200, 20);
    drop_down_panel_ddc->slot_07(4, 22, 200, 20);
    panel_de0->slot_07(4, 2, 200, 20);
    drop_down_panel_de4->slot_07(4, 22, 200, 20);
    panel_e60->slot_07(4, 60, 200, 20);
    drop_down_panel_e64->slot_07(4, 80, 200, 20);
    drop_down_panel_e68->slot_07(4, 80, 200, 20);
    panel_e9c->slot_07(4, 60, 200, 20);
    drop_down_panel_ea0->slot_07(4, 80, 200, 20);
    panel_e48->slot_07(4, 60, 200, 20);
    drop_down_panel_e4c->slot_07(4, 80, 200, 20);
    panel_e38->slot_07(4, 60, 200, 20);
    drop_down_panel_e3c->slot_07(4, 80, 200, 20);
    panel_e8c->slot_07(4, 60, 200, 20);
    drop_down_panel_e90->slot_07(4, 80, 200, 20);
    panel_e94->slot_07(4, 60, 200, 20);
    drop_down_panel_e98->slot_07(4, 80, 200, 20);
    panel_e58->slot_07(4, 60, 200, 20);
    drop_down_panel_e5c->slot_07(4, 80, 200, 20);
    panel_e50->slot_07(4, 60, 200, 20);
    drop_down_panel_e54->slot_07(4, 80, 200, 20);
    panel_e6c->slot_07(4, 103, 150, 20);
    panel_e70->slot_07(4, 123, 90, 20);
    panel_e20->slot_07(4, 103, 200, 20);
    drop_down_panel_e24->slot_07(4, 123, 200, 20);
    panel_de8->slot_07(230, 2, 150, 20);
    panel_dec->slot_07(230, 22, 90, 20);
    panel_d8c->slot_07(230, 2, 150, 20);
    drop_down_panel_d90->slot_07(230, 22, 150, 20);
    panel_eac->slot_07(230, 2, 150, 20);
    drop_down_panel_eb0->slot_07(230, 22, 150, 20);
    panel_e40->slot_07(230, 45, 150, 20);
    drop_down_panel_e44->slot_07(230, 65, 150, 20);
    panel_e74->slot_07(230, 45, 150, 20);
    panel_e78->slot_07(230, 65, 330, 60);
    panel_e18->slot_07(230, 60, 150, 20);
    drop_down_panel_e1c->slot_07(230, 80, 150, 20);
    panel_ea4->slot_07(230, 103, 150, 20);
    drop_down_panel_ea8->slot_07(230, 123, 150, 20);
    button_e00->slot_07(385, 2, 175, 20);
    button_e04->slot_07(385, 22, 175, 20);
    button_e08->slot_07(385, 2, 175, 20);
    button_e0c->slot_07(385, 22, 175, 20);
    panel_e84->slot_07(385, 2, 150, 20);
    drop_down_panel_e88->slot_07(385, 22, 150, 20);
    panel_e7c->slot_07(385, 2, 120, 20);
    panel_e80->slot_07(385, 22, 120, 20);
    button_e10->slot_07(385, 49, 175, 20);
    button_e14->slot_07(385, 69, 175, 20);
    button_df0->slot_07(385, 49, 175, 20);
    button_df4->slot_07(385, 69, 175, 20);
    button_df8->slot_07(385, 96, 175, 20);
    button_dfc->slot_07(385, 116, 175, 20);
    panel_e28->slot_07(385, 96, 150, 20);
    panel_e2c->slot_07(385, 116, 90, 20);
    panel_e30->slot_07(510, 2, 90, 20);
    panel_e34->slot_07(510, 22, 40, 20);
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x5135E0 — fill a drop-down with the files matching dir*ext (optionally
// prefixed by the "none" rows 0x2775/0x277B); keepExt==1 keeps the extension.
MATCH_FUNC(0x5135E0)
int TRIBE_Screen_Sed::FillFiles_5135E0(TDropDownPanel* list, const char* dir,
                                          const char* ext, char none1,
                                          char none2, char keepExt)
{
#ifndef MATCHED_NATIVE
    int extLen;
    T5135Find fd;
    char name[260];
    char spec[260];
    int count = 0;
    list->Clear_4B2AD0();
    if (none1)
        list->AddString_4B2940(0x2775, -1);
    if (none2)
        list->AddString_4B2940(0x277b, -1);
    sub_5FCE14(spec, "%s*%s", dir, ext);
    long h = sub_5FEB15(spec, &fd);
    extLen = strlen(ext);
    if (h != -1)
    {
        do
        {
            int len;
            count++;
            if (keepExt == 1)
                len = strlen(fd.name);
            else
                len = strlen(fd.name) - extLen;
            sub_5FCB40(name, fd.name, len);
            name[len] = 0;
            list->AddText_4B2910(name, count);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
    return count;
#else
    return 0;
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x513700 — reload the +0xA30 drop-down with the five rows 0x1069..0x106D.
MATCH_FUNC(0x513700)
int TRIBE_Screen_Sed::M_513700(int unused)
{
    drop_down_panel_a30->Clear_4B2AD0();
    drop_down_panel_a30->AddString_4B2940(0x1069, 2);
    drop_down_panel_a30->AddString_4B2940(0x106a, 3);
    drop_down_panel_a30->AddString_4B2940(0x106b, 4);
    drop_down_panel_a30->AddString_4B2940(0x106c, 5);
    drop_down_panel_a30->AddString_4B2940(0x106d, 6);
    drop_down_panel_a30->M_4B2730(0);
    drop_down_panel_a30->SetActive_14(0);
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x513790 — re-seat the per-player controls for the current player count
// (+0xA2C + 1): enable the scenario's player slots, refill the player
// drop-downs ("none" + 0x2865.. rows) and re-select the edited player.
MATCH_FUNC(0x513790)
void TRIBE_Screen_Sed::M_513790()
{
    int n = drop_down_panel_a2c->M_4B29F0() + 1;
    int i;
    for (i = 0; i < world_eb4->player_count_48 - 1; i++)
        ((S4CE590*)world_eb4->scn_6c)->Set_4CE590(i, i < n);
    drop_down_panel_c20->Clear_4B2AD0();
    drop_down_panel_cb8->Clear_4B2AD0();
    drop_down_panel_a28->Clear_4B2AD0();
    drop_down_panel_aa4->Clear_4B2AD0();
    list_ae0->Clear_4BD5E0();
    drop_down_panel_d90->Clear_4B2AD0();
    drop_down_panel_e44->Clear_4B2AD0();
    drop_down_panel_aa4->AddString_4B2940(0x2776, 0);
    drop_down_panel_a28->AddString_4B2940(0x2776, 0);
    for (i = 0; i < n; i++)
    {
        drop_down_panel_aa4->AddString_4B2940(i + 0x2865, i + 1);
        drop_down_panel_c20->AddString_4B2940(i + 0x2865, i + 1);
        drop_down_panel_cb8->AddString_4B2940(i + 0x2865, i + 1);
        drop_down_panel_a28->AddString_4B2940(i + 0x2865, i + 1);
        drop_down_panel_d90->AddString_4B2940(i + 0x2865, i + 1);
        drop_down_panel_e44->AddString_4B2940(i + 0x2865, i + 1);
    }
    if (player_sel_8f8 >= n)
        PlayersTab_5099A0(n, 0, 0);
    drop_down_panel_c20->SelectByValue_4B2810(player_sel_8f8 - 1);
    drop_down_panel_c28->SelectByValue_4B2810(drop_down_panel_c28->M_4B2A10(g_game_6645c4->Get9BE_4219E0()));
    drop_down_panel_cb8->SelectByValue_4B2810(player_sel_8f8 - 1);
    drop_down_panel_a28->SelectByValue_4B2810(player_sel_8f8);
    drop_down_panel_aa4->SelectByValue_4B2810(player_sel_8f8);
    drop_down_panel_d90->SelectByValue_4B2810(player_sel_8f8);
    drop_down_panel_e44->SelectByValue_4B2810(player_sel_8f8);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x513970)
int TRIBE_Screen_Sed::MakeCheckButton_513970(TPanel* parent, void* out)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T513970Ez*)this)->M_4A4010(parent, out, 0, 0, 0, 0, 1, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    if (draw_fill_320)
        (*o)->SetBevel_4AF930(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                       bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x513A00)
int TRIBE_Screen_Sed::MakeToggleButton_513A00(TPanel* parent, void* out)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T513970Ez*)this)->CreateShapeButton_4A4270(parent, out, 0, 0, 0, 0, 1, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->SetActive_14(0);
    if (draw_fill_320)
        (*o)->SetBevel_4AF930(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                       bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x513A90)
int TRIBE_Screen_Sed::Setup_513A90(int load, int unused, int mode, int w, int h, int progress)
{
#ifndef MATCHED_NATIVE
    TSedSetup s;
    int civ;
    int i;
    int ok;
    int useScn;
    unsaved_900 = 0;
    if (g_game_6645c4->world_41C == 0)
    {
        if (progress)
            g_game_6645c4->M_5B44D0(0x44d, 0, -1, 0);
        if (!g_game_6645c4->CreateWorld_5B57F0())
        {
            if (progress)
                g_game_6645c4->M_5B4520();
            return 0;
        }
    }
    world_eb4 = (T514World*)g_game_6645c4->world_41C;
    if (progress)
    {
        if (!load)
            g_game_6645c4->M_5B44D0(0x44e, 0, -1, 0);
        else
            g_game_6645c4->M_5B44D0(0x44f, 0, -1, 0);
    }
    s.load_298 = load;
    s.ptr_29c = &s.f_3b0;
    s.w_2a2 = (short)w;
    s.h_2a4 = (short)h;
    civ = 0;
    s.f_2a6 = 0;
    s.count_294 = 8;
    for (i = 0; i < 8; i++)
    {
        civ++;
        if (civ >= world_eb4->entry_count_50)
            civ = 1;
        M_506270(s.names_0[i], 0x2865 + i, 0x41);
        s.flags_249[i] = 0;
        s.civs_252[i] = (unsigned char)civ;
        s.ids_25c[i] = -1;
        s.index_270[i] = i;
    }
    s.index_270[i] = i;
    s.f_3b0 = 0;
    if (g_game_6645c4->soundSystem_80)
        ((TSedMusic*)g_game_6645c4->soundSystem_80)->busy_5 = 1;
    ok = ((RGE_Game_World*)world_eb4)->Start_0ec(&s, mode);
    if (ok && world_eb4->player_count_48 < 8)
    {
        ok = 0;
        ((RGE_Game_World*)world_eb4)->Shutdown_0cc();
    }
    if (g_game_6645c4->soundSystem_80)
        ((TSedMusic*)g_game_6645c4->soundSystem_80)->busy_5 = 0;
    useScn = 0;
    if (load)
        useScn = 1;
    for (i = 0; i < g_game_6645c4->world_41C->player_count_48; i++)
    {
        if (useScn == 1)
        {
            int k = i == 0 ? 8 : i - 1;
            int c = ((S4CEDA0*)world_eb4->scn_6c)->Get_4CEDA0(k);
            if (c < 0 || c > g_game_6645c4->world_41C->entry_count_50)
                c = 1;
            SetCiv_5145C0(i, c);
            SetAge_514730(i, world_eb4->scn_6c->Age_5C1A40(k));
        }
        else
        {
            SetCiv_5145C0(i, g_game_6645c4->world_41C->players_4c[i]->b155);
            SetAge_514730(i, 3);
        }
    }
    if (ok && drop_down_panel_a2c)
    {
        int j;
        for (j = 0; j < 8; j++)
        {
            if (!((C_cluster_4CED80*)world_eb4->scn_6c)->Get_4CEDC0(j))
                break;
        }
        if (j < 8 && j > 0)
            drop_down_panel_a2c->SelectByValue_4B2810(j - 1);
        M_513790();
    }
    return ok;
#else
    return 0;
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x513DB0)
void TRIBE_Screen_Sed::Open_513DB0()
{
    if (Modified_514400())
    {
        YesNoCancelId_4A6040(0x2447, "OpenSaveDialog", 0x1c2, 0x64);
        return;
    }
    new T513DB0Open;
    g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Open", 0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x513E50 — leave the editor: store the edited player, ask to save when
// dirty, else reopen the editor screen (or fall back to the main menu).
MATCH_FUNC(0x513E50)
void TRIBE_Screen_Sed::Quit_513E50()
{
    g_game_6645c4->Set9BE_421C20(edit_player_8fa);
    if (g_game_6645c4->Get9A9_4217B0())
        g_game_6645c4->Set_422330(edit_player_8fa);
    if (Modified_514400())
    {
        YesNoCancelId_4A6040(0x2447, "QuitSaveDialog", 0x1c2, 100);
        return;
    }
    if (!g_game_6645c4->OpenEditor_5B50D0(1))
    {
        g_game_6645c4->M_41F5F0();
        return;
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x513EE0)
void TRIBE_Screen_Sed::M_513EE0(int close, int mode)
{
    char buf[0x104];
    M_507F10(0xb);
    world_eb4->scn_6c->Refresh_5C1C30(1);
    if (world_eb4->scn_6c->Players_4CF690() < 1) {
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        MessageBoxId_4A5CE0(0x2742, 0, 0x1c2, 0x64, 1);
        return;
    }
    if (world_eb4->scn_6c->Players_4CF6C0() < 1) {
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        MessageBoxId_4A5CE0(0x2743, 0, 0x1c2, 0x64, 1);
        return;
    }
    char* name = world_eb4->scn_6c->Name_4CE680();
    if (!*name) {
        SaveAs_514140(mode);
        return;
    }
    g_game_6645c4->M_5B44D0(0x450, 0, -1, 0);
    if ((char)close)
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
    if (!((RGE_Game_World*)world_eb4)->Save_0fc(name)) {
        g_game_6645c4->M_5B4520();
        MessageBoxId_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
        return;
    }
    g_game_6645c4->M_5B4520();
    ((Sprintf1_513EE0)sub_5FCE14)(buf, "default%d", ((T513EE0Game*)g_game_6645c4)->M_409A10());
    if (strcmp(name, buf))
        unsaved_900 = 0;
    char m = (char)mode;
    if (m == 1) {
        if (!g_game_6645c4->OpenEditor_5B50D0(1)) {
            g_game_6645c4->M_41F5F0();
            return;
        }
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
    } else if (m == 2) {
        new T513EE0Open;
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Open", 0);
    } else if (m == 3) {
        g_game_6645c4->M_5BA080(0, 0);
    }
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x514140)
void TRIBE_Screen_Sed::SaveAs_514140(int mode)
{
    char buf[0xe0];
    M_507F10(0xb);
    world_eb4->scn_6c->Refresh_5C1C30(1);
    if (world_eb4->scn_6c->Players_4CF690() < 1) {
        MessageBoxId_4A5CE0(0x2742, 0, 0x1c2, 0x64, 1);
        return;
    }
    if (world_eb4->scn_6c->Players_4CF6C0() < 1) {
        MessageBoxId_4A5CE0(0x2743, 0, 0x1c2, 0x64, 1);
        return;
    }
    buf[0] = 0;
    new T514140Save(2, buf, (unsigned char)mode, 0);
    g_panel_system_66ea48.SetCurrentPanel_49F770("Save Game Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x514260)
char* TRIBE_Screen_Sed::Name_514260()
{
    char buf[0x104];
    char* n = world_eb4->scn_6c->Name_4CE680();
    if (!n || !*n)
    {
        ((Sprintf1_514260)sub_5FCE14)(buf, "default%d.scn",
                                      ((T514260Game*)g_game_6645c4)->M_409A10());
        ((T514260Scn*)world_eb4->scn_6c)->SetName_4CE380(buf);
    }
    return world_eb4->scn_6c->Name_4CE680();
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x5142D0 — make sure the scenario has a name, then 0x513EE0(0, 0).
MATCH_FUNC(0x5142D0)
void TRIBE_Screen_Sed::M_5142D0()
{
    Name_514260();
    M_513EE0(0, 0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5142F0)
char* TRIBE_Screen_Sed::SaveDefault_5142F0()
{
    M_507F10(0xb);
    world_eb4->scn_6c->Refresh_5C1C30(1);
    if (world_eb4->scn_6c->Players_4CF690() < 1) {
        MessageBoxId_4A5CE0(0x2742, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    if (world_eb4->scn_6c->Players_4CF6C0() < 1) {
        MessageBoxId_4A5CE0(0x2743, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    g_game_6645c4->M_5B44D0(0x450, 0, -1, 0);
    ((Sprintf1_513EE0)sub_5FCE14)(g_740698, "default%d.scn", ((T513EE0Game*)g_game_6645c4)->M_409A10());
    if (!((RGE_Game_World*)world_eb4)->Save_0fc(g_740698)) {
        g_game_6645c4->M_5B4520();
        MessageBoxId_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    ((Sprintf1_513EE0)sub_5FCE14)(g_740698, "default%d", ((T513EE0Game*)g_game_6645c4)->M_409A10());
    return g_740698;
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

MATCH_FUNC(0x514400)
unsigned char C_cluster_4A6040::Get_514400()
{
    return this->field_900;
}

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#define PX_(p) ((C_cluster_47DA00*)(p))->GetX_47DA00()
#define PY_(p) ((TPanelSystem*)(p))->GetCurrentPanel_49F620()
#define PW_(p) ((S5C07A0*)(p))->Get_5C07A0()
#define PH_(p) ((S5C05A0*)(p))->Get_5C05A0()
MATCH_FUNC(0x514410)
void TRIBE_Screen_Game::SetActive_514410(int a)
{
#ifndef MATCHED_NATIVE
    ((TScreenPanel*)this)->SetActive_4B9BB0(a);
    if (have_focus_78)
        g_game_6645c4->M_41F980(0);
    else
        g_game_6645c4->M_41F980(1);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x514450 — show/hide the map-setup controls; on show with the +0xA28
// drop-down at row 0, hide its dependent controls again.
MATCH_FUNC(0x514450)
void TRIBE_Screen_Sed::SetVisible_514450(int on)
{
    int i;
    panel_a24->SetActive_14(on);
    drop_down_panel_a28->SetActive_14(on);
    drop_down_panel_a2c->SetActive_14(on);
    drop_down_panel_a30->SetActive_14(on);
    panel_a80->SetActive_14(on);
    drop_down_panel_a8c->SetActive_14(on);
    panel_a90->SetActive_14(on);
    panel_aa0->SetActive_14(on);
    panel_a94->SetActive_14(on);
    panel_a98->SetActive_14(on);
    for (i = 0; i < 4; i++)
    {
        field_a38[i]->SetActive_14(on);
        field_a54[i]->SetActive_14(on);
    }
    panel_a74->SetActive_14(on);
    panel_a70->SetActive_14(on);
    for (i = 0; i < 2; i++)
    {
        field_a78[i]->SetActive_14(on);
        drop_down_panel_a84[i]->SetActive_14(on);
    }
    if (on && (short)drop_down_panel_a28->M_4B29F0() == 0)
    {
        drop_down_panel_a8c->SetActive_14(0);
        panel_a90->SetActive_14(0);
        panel_a94->SetActive_14(0);
        panel_a98->SetActive_14(0);
        panel_a74->SetActive_14(0);
        panel_a70->SetActive_14(0);
        field_a78[0]->SetActive_14(0);
        drop_down_panel_a84[0]->SetActive_14(0);
    }
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x5145C0 — give player `player` civilisation `civ`: re-seat its master
// object table from the civ's (cloning missing types, copying over existing
// ones but keeping their +0x14/+0x56), re-point every object at its new type,
// then redraw the +0x908 panel.
MATCH_FUNC(0x5145C0)
int TRIBE_Screen_Sed::SetCiv_5145C0(int player, int civ)
{
#ifndef MATCHED_NATIVE
    if (civ >= 0 && civ <= g_game_6645c4->world_41C->entry_count_50 &&
        player >= 0 && player <= g_game_6645c4->world_41C->player_count_48)
    {
        TSedCiv* c = (TSedCiv*)g_game_6645c4->world_41C->entries_54[civ];
        if (c)
        {
            TSedPlayer* p = (TSedPlayer*)g_game_6645c4->world_41C->players_4c[player];
            if (p && p->civ_155 != civ)
            {
                int i;
                int n;
                if (player)
                    p->civ_155 = (unsigned char)civ;
                p->style_a1 = c->style_28;
                n = c->count_18;
                for (i = 0; i < n; i++)
                {
                    TSedMaster* m = c->masters_1c[i];
                    if (m)
                    {
                        if (p->units_74[i] == 0)
                            p->units_74[i] = m->Clone_20();
                        else
                        {
                            short keep56 = m->field_56;
                            short keep14 = m->field_14;
                            p->units_74[i]->CopyFrom_04(m);
                            m->field_56 = (unsigned char)keep56;
                            m->field_14 = keep14;
                        }
                    }
                }
                for (i = 0; i < p->objs_78->count_8; i++)
                {
                    RGE_Static_Object* o = p->objs_78->items_4[i];
                    int id = o->master_08->id_10;
                    int facing;
                    o->master_08 = (RGE_Master_Static_Object*)p->units_74[id];
                    facing = o->facet_35;
                    o->SetGraphic_52A380(p->units_74[id]->graphic_18);
                    o->SetFacing_52C200(facing);
                }
                if (panel_908)
                    panel_908->SetRedraw_20(2);
                return 1;
            }
        }
    }
#endif
    return 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x514730 — set player `player`'s starting age (2..6): re-seat its master
// table from its civ (as 0x5145C0), reset its tech state, research the age
// tech, re-point its objects and redraw. Returns 0 if already at that age.
MATCH_FUNC(0x514730)
int TRIBE_Screen_Sed::SetAge_514730(int player, int age)
{
#ifndef MATCHED_NATIVE
    if (player >= 0 && player <= g_game_6645c4->world_41C->player_count_48)
    {
        TSedPlayer* p = (TSedPlayer*)g_game_6645c4->world_41C->players_4c[player];
        if (p)
        {
            int civ = ((S4CEDA0*)world_eb4->scn_6c)->Get_4CEDA0(player == 0 ? 8 : player - 1);
            TSedCiv* c;
            if (civ < 0 || civ > g_game_6645c4->world_41C->entry_count_50)
                civ = 1;
            c = (TSedCiv*)g_game_6645c4->world_41C->entries_54[civ];
            if (c)
            {
                int i;
                int n;
                switch (age)
                {
                case 2:
                    if ((int)p->attrs_a8->age_18 == 0)
                        return 0;
                    break;
                case 3:
                    if ((int)p->attrs_a8->age_18 == 1)
                        return 0;
                    break;
                case 4:
                    if ((int)p->attrs_a8->age_18 == 2)
                        return 0;
                    break;
                case 5:
                    if ((int)p->attrs_a8->age_18 == 3)
                        return 0;
                    break;
                case 6:
                    if ((int)p->attrs_a8->age_18 == 4)
                        return 0;
                    break;
                }
                n = c->count_18;
                for (i = 0; i < n; i++)
                {
                    TSedMaster* m = c->masters_1c[i];
                    if (m)
                    {
                        if (p->units_74[i] == 0)
                            p->units_74[i] = m->Clone_20();
                        else
                        {
                            short keep56 = m->field_56;
                            short keep14 = m->field_14;
                            p->units_74[i]->CopyFrom_04(m);
                            m->field_56 = (unsigned char)keep56;
                            m->field_14 = keep14;
                        }
                    }
                }
                p->tech_102c->Clear_59049C();
                switch (age)
                {
                case 2: p->Research_59FB00(0x3a); break;
                case 3: p->Research_59FB00(0x19); break;
                case 4: p->Research_59FB00(0x17); break;
                case 5: p->Research_59FB00(0x18); break;
                case 6: p->Research_59FB00(0x27); break;
                }
                for (i = 0; i < p->objs_78->count_8; i++)
                {
                    RGE_Static_Object* o = p->objs_78->items_4[i];
                    int id = o->master_08->id_10;
                    int facing;
                    o->master_08 = (RGE_Master_Static_Object*)p->units_74[id];
                    facing = o->facet_35;
                    o->SetGraphic_52A380(p->units_74[id]->graphic_18);
                    o->SetFacing_52C200(facing);
                }
                if (panel_908)
                    panel_908->SetRedraw_20(2);
                return 1;
            }
        }
    }
#endif
    return 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#define PL514980 ((T514980Pl*)g_game_6645c4->CurrentPlayer_41F840())
#define SCN514980 ((T514980Scn*)world_eb4->scn_6c)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
// MATCH 2026-12-18: blk-near (world pointer local after standalone CurrentPlayer
// call in all four loops; removing tmp2 and inlining name_8 in case 2 second loop;
// replacing fp1/tmp3 form in case 1 second loop fixed last 6 instructions, 27 -> 0).
MATCH_FUNC(0x514980)
int TRIBE_Screen_Sed::FillUnitLists_514980(int kind, int player)
{
    int i;
    int id;
    int sid;
    T514980Civ* civ;
    char buf[50];
    if (!PL514980->lists_16c0)
        return 0;
    SEDCTL(list_c58)->Clear_4BD5E0();
    SEDCTL(panel_c50)->Clear_4BD5E0();
    switch (kind)
    {
    case 3:
        for (i = 0; i < PL514980->lists_16c0->count_18; i++)
        {
            id = PL514980->lists_16c0->recs_1c[i].id;
            sid = PL514980->tech_102c->M_59179E(id);
            Hook_4A2140(sid, buf, 0x32);
            if (!buf[0])
                strcpy(buf, PL514980->tech_102c->Name_591761(id));
            SEDCTL(list_c58)->Add_4BCF90(buf, id, 0);
        }
        for (i = 0; i < SCN514980->count3_5230[player]; i++)
        {
            id = SCN514980->Disabled3_5C1850(player, i);
            if (id >= 0)
            {
                sid = PL514980->tech_102c->M_59179E(id);
            Hook_4A2140(sid, buf, 0x32);
                if (!buf[0])
                    strcpy(buf, PL514980->tech_102c->Name_591761(id));
                SEDCTL(panel_c50)->Add_4BCF90(buf, id, 0);
            }
        }
        break;
    case 2:
        for (i = 0; i < PL514980->lists_16c0->count_10; i++)
        {
            id = PL514980->lists_16c0->recs_14[i].id;
            if (id >= 0)
            {
                g_game_6645c4->CurrentPlayer_41F840();
                RGE_Game_World* world = g_game_6645c4->world_41C;
                civ = ((T514980Civ**)world->entries_54)[PL514980->civ_155];
                if (civ && civ->masters_1c[id])
                {
                    Hook_4A2140(civ->masters_1c[id]->str_c, buf, 0x32);
                    if (!buf[0])
                        strcpy(buf, civ->masters_1c[id]->name_8);
                    SEDCTL(list_c58)->Add_4BCF90(buf, id, 0);
                }
            }
        }
        for (i = 0; i < SCN514980->count2_59f0[player]; i++)
        {
            id = SCN514980->Disabled2_5C1890(player, i);
            if (id >= 0)
            {
                g_game_6645c4->CurrentPlayer_41F840();
                RGE_Game_World* world = g_game_6645c4->world_41C;
                civ = ((T514980Civ**)world->entries_54)[PL514980->civ_155];
                if (civ && civ->masters_1c[id])
                {
                    Hook_4A2140(civ->masters_1c[id]->str_c, buf, 0x32);
                    if (!buf[0] && PL514980->units_74[id])
                        strcpy(buf, civ->masters_1c[id]->name_8);
                    SEDCTL(panel_c50)->Add_4BCF90(buf, id, 0);
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < PL514980->lists_16c0->count_8; i++)
        {
            id = PL514980->lists_16c0->recs_c[i].id;
            if (id >= 0)
            {
                g_game_6645c4->CurrentPlayer_41F840();
                RGE_Game_World* world = g_game_6645c4->world_41C;
                civ = ((T514980Civ**)world->entries_54)[PL514980->civ_155];
                if (civ && civ->masters_1c[id])
                {
                    Hook_4A2140(civ->masters_1c[id]->str_c, buf, 0x32);
                    if (!buf[0])
                        strcpy(buf, civ->masters_1c[id]->name_8);
                    SEDCTL(list_c58)->Add_4BCF90(buf, id, 0);
                }
            }
        }
        for (i = 0; i < SCN514980->count1_61b0[player]; i++)
        {
            id = SCN514980->Disabled1_5C18D0(player, i);
            if (id >= 0)
            {
                g_game_6645c4->CurrentPlayer_41F840();
                RGE_Game_World* world = g_game_6645c4->world_41C;
                civ = ((T514980Civ**)world->entries_54)[PL514980->civ_155];
                if (civ && civ->masters_1c[id])
                {
                    Hook_4A2140(civ->masters_1c[id]->str_c, buf, 0x32);
                    if (!buf[0] && PL514980->units_74[id])
                        strcpy(buf, civ->masters_1c[id]->name_8);
                    SEDCTL(panel_c50)->Add_4BCF90(buf, id, 0);
                }
            }
        }
        break;
    }
    return 1;
}
#pragma function(strcpy)
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef PL514980
#undef SCN514980
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x514FE0 — rebuild one of the scenario's three per-player id sets
// (kind 1..3, at the +0xEB4 world's +0x6C object) from the +0xC50 list rows.
MATCH_FUNC(0x514FE0)
int TRIBE_Screen_Sed::Fill_514FE0(int kind, int player)
{
    int i;
    switch (kind)
    {
    case 3:
        world_eb4->scn_6c->Clear3_5C1720(player);
        for (i = 0; i < ((S4BCE40*)panel_c50)->GetLineCount_4BCE40(); i++)
            world_eb4->scn_6c->Add3_5C1630(player, panel_c50->GetLineValue_4BD5B0(i));
        break;
    case 2:
        world_eb4->scn_6c->Clear2_5C1770(player);
        for (i = 0; i < ((S4BCE40*)panel_c50)->GetLineCount_4BCE40(); i++)
            world_eb4->scn_6c->Add2_5C1680(player, panel_c50->GetLineValue_4BD5B0(i));
        break;
    case 1:
        world_eb4->scn_6c->Clear1_5C17C0(player);
        for (i = 0; i < ((S4BCE40*)panel_c50)->GetLineCount_4BCE40(); i++)
            world_eb4->scn_6c->Add1_5C16D0(player, panel_c50->GetLineValue_4BD5B0(i));
        break;
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x515120)
#pragma intrinsic(strcpy)
void TRIBE_Screen_Sed::M_515120()
{
#ifndef MATCHED_NATIVE
    char text[128];
    int n;
    int i;
    list_ae0->Clear_4BD5E0();
    if (field_b24)
    {
        if (field_b24->list_24 == 0)
            n = 0;
        else
            n = field_b24->list_24->count_4;
        for (i = 0; i < n; i++)
        {
            TSed515Entry* e = field_b24->list_24->items_0[i];
            text[0] = 0;
            g_game_6645c4->GetString_41C920(e->info_8->id_c, text, 0x80);
            if (!text[0])
                strcpy(text, e->info_8->name_8);
            list_ae0->AddLine_4BCF90((int)text, e->value_4, 0);
        }
        list_ae0->SetRedraw_20(1);
    }
#endif
}
#pragma function(strcpy)
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x515210 / 0x515270 — hide / show the nine +0xAF0 buttons and the four
// +0xADC panels (the nine are always hidden).
MATCH_FUNC(0x515210)
void TRIBE_Screen_Sed::Hide_515210()
{
    int i;
    for (i = 0; i < 9; i++)
        field_af0[i]->SetActive_14(0);
    panel_adc->SetActive_14(0);
    list_ae0->SetActive_14(0);
    panel_ae4->SetActive_14(0);
    panel_ae8->SetActive_14(0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x515270)
void TRIBE_Screen_Sed::Show_515270()
{
    int i;
    for (i = 0; i < 9; i++)
        field_af0[i]->SetActive_14(0);
    panel_adc->SetActive_14(1);
    list_ae0->SetActive_14(1);
    panel_ae4->SetActive_14(1);
    panel_ae8->SetActive_14(1);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x5152D0)
#pragma intrinsic(strcpy)
int TRIBE_Screen_Sed::M_5152D0()
{
#ifndef MATCHED_NATIVE
    T41F840Player* p;
    char** rows;
    int sel;
    int i;
    list_ad0->Clear_4BD5E0();
    p = g_game_6645c4->CurrentPlayer_41F840();
    if (p == 0)
        return 0;
    if (p->field_70 < 1)
        return 0;
    if (rec_table_ad8)
    {
        sub_5F90B0(rec_table_ad8);
        rec_table_ad8 = 0;
    }
    rec_count_b44 = (short)(M_5154F0((TSedPlayer*)p, rec_filter_8f0) + 1);
    rec_table_ad8 = 0;
    rec_table_ad8 = (TSedRec*)sub_5F8FF0(rec_count_b44, 0x66);
    if (rec_table_ad8 == 0)
        return 0;
    rec_table_ad8[0].id_64 = -1;
    M_506270(rec_table_ad8[0].name, 0x2775, 0x14);
    if (!M_515780(rec_table_ad8, rec_count_b44, p, rec_filter_8f0))
        return 0;
    rows = (char**)sub_5F8FF0(rec_count_b44, 4);
    if (rows == 0)
        return 0;
    sel = 0;
    for (i = 0; i < rec_count_b44; i++)
    {
        rows[i] = (char*)sub_5F8FF0(0x64, 1);
        if (rows[i] == 0)
            goto done;
        strcpy(rows[i], rec_table_ad8[i].name);
        if (rec_table_ad8[i].id_64 == g_game_6645c4->field_424)
            sel = i;
    }
    ((TSed5152List*)list_ad0)->SetRows_F4(rows, rec_count_b44);
    list_ad0->MoveSelection_4B60B0(1, sel, 1);
done:
    for (i = 0; i < rec_count_b44; i++)
    {
        if (rows[i])
            sub_5F90B0(rows[i]);
    }
    sub_5F90B0(rows);
    return 1;
#else
    return 0;
#endif
}
#pragma function(strcpy)
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x5154F0 — count the player's master object types listed by the record
// filter `mode` (1..4: unit/building groups by type, id and +0x1B1; any
// other mode counts every live type).
MATCH_FUNC(0x5154F0)
int TRIBE_Screen_Sed::M_5154F0(TSedPlayer* p, int mode)
{
    int count;
    int i;
    if (p == 0)
        return 0;
    count = 0;
    for (i = 0; i < p->count_70; i++)
    {
        TSedMaster* m = p->units_74[i];
        if (m == 0 || m->field_56 == 1)
            continue;
        switch (mode)
        {
        case 1:
            if ((m->type_4 == 0x46 && m->field_1b1 == 0 &&
                 m->id_10 != 0x11d && m->id_10 != 0x11f && m->id_10 != 0x120 &&
                 m->id_10 != 0x121 && m->id_10 != 0x122 && m->id_10 != 0x124 &&
                 m->id_10 != 0x126 && m->id_10 != 0x127 && m->id_10 != 0x128 &&
                 m->id_10 != 0x129 && m->id_10 != 0x12a && m->id_10 != 0x2b0))
                count++;
            else if (m->type_4 == 0x50 && (m->id_10 == 0x2a || m->id_10 == 0x14b))
                count++;
            break;
        case 2:
            if (m->type_4 == 0x50 &&
                m->id_10 != 0x2a && m->id_10 != 0x14b && m->id_10 != 0x2aa &&
                m->id_10 != 0x2da && m->id_10 != 0x2ab && m->id_10 != 0x2d9 &&
                m->id_10 != 0x1bd && m->id_10 != 0x28f && m->id_10 != 0x2b8 &&
                m->id_10 != 0x2b2 && m->id_10 != 0x2ac && m->id_10 != 0x2ad &&
                m->id_10 != 0x270 && m->id_10 != 0x272 && m->id_10 != 0x271)
                count++;
            break;
        case 4:
            if (m->type_4 == 0x46 && m->field_1b1 == 1)
                count++;
            else if (m->type_4 == 0x50 &&
                 (m->id_10 == 0x2aa || m->id_10 == 0x2da || m->id_10 == 0x2ab ||
                  m->id_10 == 0x2d9))
                count++;
            break;
        case 3:
            if (m->type_4 != 0x46 && m->type_4 != 0x50)
                count++;
            else if (m->type_4 == 0x46 && (m->id_10 == 0x11d || m->id_10 == 0x2b0))
                count++;
            else if ((m->type_4 == 0x50 &&
                 (m->id_10 == 0x1bd || m->id_10 == 0x28f || m->id_10 == 0x2b8 ||
                  m->id_10 == 0x2b2 || m->id_10 == 0x2ac || m->id_10 == 0x2ad ||
                  m->id_10 == 0x270 || m->id_10 == 0x272 || m->id_10 == 0x271)))
                count++;
            break;
        default:
            count++;
            break;
        }
    }
    return count;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#define PL515780 ((TSedPlayer*)p)
#define UNIT515780 ((T515780Master*)PL515780->units_74[i])
#define FILL515780()                                                        \
    r = &recs[n];                                                           \
    r->id_64 = (short)i;                                                    \
    r->name[0] = 0;                                                         \
    if (UNIT515780->str_c > 0)                                              \
        g_game_6645c4->GetMessage_01C(2, UNIT515780->str_c, r->name, 100);        \
    if (!r->name[0])                                                        \
        strcpy(r->name, UNIT515780->name_8);                                \
    n++;
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x515780)
int TRIBE_Screen_Sed::M_515780(TSedRec* recs, int max, T41F840Player* p, int mode)
{
    int n;
    int i;
    TSedRec* r;
    if (!recs)
        return 0;
    if (!p)
        return 0;
    n = 1;
    for (i = 0; i < PL515780->count_70 && n < max; i++)
    {
        TSedMaster* m = PL515780->units_74[i];
        if (m == 0 || m->field_56 == 1)
            continue;
        switch (mode)
        {
        case 1:
            if ((m->type_4 == 0x46 && m->field_1b1 == 0 &&
                 m->id_10 != 0x11d && m->id_10 != 0x11f && m->id_10 != 0x120 &&
                 m->id_10 != 0x121 && m->id_10 != 0x122 && m->id_10 != 0x124 &&
                 m->id_10 != 0x126 && m->id_10 != 0x127 && m->id_10 != 0x128 &&
                 m->id_10 != 0x129 && m->id_10 != 0x12a && m->id_10 != 0x2b0))
            {
                FILL515780()
            }
            else if (m->type_4 == 0x50 && (m->id_10 == 0x2a || m->id_10 == 0x14b))
            {
                FILL515780()
            }
            break;
        case 2:
            if (m->type_4 == 0x50 &&
                m->id_10 != 0x2a && m->id_10 != 0x14b && m->id_10 != 0x2aa &&
                m->id_10 != 0x2da && m->id_10 != 0x2ab && m->id_10 != 0x2d9 &&
                m->id_10 != 0x1bd && m->id_10 != 0x28f && m->id_10 != 0x2b8 &&
                m->id_10 != 0x2b2 && m->id_10 != 0x2ac && m->id_10 != 0x2ad &&
                m->id_10 != 0x270 && m->id_10 != 0x272 && m->id_10 != 0x271)
            {
                r = &recs[n];
                r->id_64 = (short)i;
                r->name[0] = 0;
                if (UNIT515780->str_c > 0)
                    g_game_6645c4->GetMessage_01C(2, UNIT515780->str_c, r->name, 100);
                if (!rec_table_ad8[n].name[0])
                    strcpy(r->name, UNIT515780->name_8);
                n++;
            }
            break;
        case 4:
            if (m->type_4 == 0x46 && m->field_1b1 == 1)
            {
                FILL515780()
            }
            else if (m->type_4 == 0x50 &&
                 (m->id_10 == 0x2aa || m->id_10 == 0x2da || m->id_10 == 0x2ab ||
                  m->id_10 == 0x2d9))
            {
                FILL515780()
            }
            break;
        case 3:
            if (m->type_4 != 0x46 && m->type_4 != 0x50)
            {
                FILL515780()
            }
            else if (m->type_4 == 0x46 && (m->id_10 == 0x11d || m->id_10 == 0x2b0))
            {
                FILL515780()
            }
            else if ((m->type_4 == 0x50 &&
                 (m->id_10 == 0x1bd || m->id_10 == 0x28f || m->id_10 == 0x2b8 ||
                  m->id_10 == 0x2b2 || m->id_10 == 0x2ac || m->id_10 == 0x2ad ||
                  m->id_10 == 0x270 || m->id_10 == 0x272 || m->id_10 == 0x271)))
            {
                FILL515780()
            }
            break;
        default:
            FILL515780()
            break;
        }
    }
    sub_5FF9BF(recs, max, 0x66, TRIBE_Dialog_Object_List::Cmp_4BDDB0);
    return 1;
}
#pragma function(strcpy)
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef PL515780
#undef UNIT515780
#undef FILL515780
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x515F00 — with a current player whose +0x1A4 is set, label button 0 "wk".
MATCH_FUNC(0x515F00)
void TRIBE_Screen_Sed::M_515F00()
{
    if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4)
    {
        field_af0[0]->SetText_4AF510(0, "wk");
        field_af0[0]->SetNotifyIds_4AF4B0(0, 1, 0);
    }
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x515F40 — fill the +0x9F0 list for the trigger/goal editor `mode`
// (1: resource rows, 2: "%s %d" numbered rows, 4: player rows into +0xA14,
// 5: the two type rows).
MATCH_FUNC(0x515F40)
void TRIBE_Screen_Sed::FillList_515F40(int mode)
{
#ifndef MATCHED_NATIVE
    char name[50];
    char text[60];
    int i;
    list_9f0->Clear_4BD5E0();
    list_9f0->SetHelp_4A21B0(0x7745, -1);
    switch (mode)
    {
    case 1:
        list_9f0->bulkAdd_174 = 1;
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x297d, 0);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x297e, 6);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x297f, 0xa);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2980, 1);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2995, 0x18);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2981, 0xd);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2982, 0x14);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2984, 0x13);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2983, 4);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2985, 0x16);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2994, 0x17);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2990, 0xc);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2991, 9);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2992, 0xb);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2993, 3);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2996, 0x19);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2998, 0xe);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x2999, 0x12);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x299a, 5);
        list_9f0->SetCurLine_4BCEB0(0);
        list_9f0->bulkAdd_174 = 0;
        break;
    case 2:
        M_506270(name, 0x2987, 0x32);
        for (i = 0; i < 7; i++)
        {
            sub_5FCE14(text, "%s %d", name, i + 1);
            list_9f0->AddLine_4BCF90((int)text, 0, 0);
        }
        list_9f0->SetCurLine_4BCEB0(0);
        break;
    case 4:
        drop_down_panel_a14->Clear_4B2AD0();
        for (i = 0; i < drop_down_panel_a2c->M_4B29F0() + 1; i++)
            drop_down_panel_a14->AddString_4B2940(i + 0x2865, 0);
        drop_down_panel_a14->SelectByValue_4B2810(0);
        break;
    case 5:
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x29d1, 0x46);
        ((C_cluster_4BAE20*)list_9f0)->AppendLineId_4BCFE0(0x29d2, 0x50);
        list_9f0->SetCurLine_4BCEB0(0);
        list_9f0->SetHelp_4A21B0(0x7749, -1);
        break;
    }
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x516220 — slot handler: while the editor's units tab (+0xA10 state 1) is
// up, give every placed record whose unit (in the selected player's table) is
// a building (0x50) or living unit (0x46) to player `player`.
MATCH_FUNC(0x516220)
int TRIBE_Screen_Sed::M_516220(int player)
{
    if (g_game_6645c4->field_1DC == 0x16 && button_a10->GetState_4AF9F0() == 1)
    {
        int n = drop_down_panel_a2c->M_4B29F0() + 1;
        if (player >= 1 && player <= n)
        {
            RGE_Game_World* w = g_game_6645c4->world_41C;
            T516RecList* l;
            if (w->map_34 && (l = ((T516RecList*)w->map_34->field_9150)) != 0)
            {
                int i;
                for (i = 0; i < l->count_0; i++)
                {
                    T516Unit* u = ((TSedPlayer*)w->players_4c[player])->units_74[l->recs_c[i].id_0];
                    if (u && (u->type_4 == 0x50 || u->type_4 == 0x46))
                        l->recs_c[i].owner_4 = player;
                    w = g_game_6645c4->world_41C;
                    l = ((T516RecList*)w->map_34->field_9150);
                }
            }
            return 0;
        }
    }
    return 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x5162E0)
int TRIBE_Screen_Sed::M_5162E0(int sel)
{
#ifndef MATCHED_NATIVE
    int last = list_d4c->bottomLine_102;
    int first = list_d4c->topLine_100;
    int n;
    int vis;
    int cnt;
    int idx;
    list_d4c->Clear_4BD5E0();
    if (!W5162E0()->trig_298)
        return 0;
    n = W5162E0()->trig_298->Count_5C05A0();
    if (n < 1)
        ((C_cluster_4BAE20*)list_d4c)->AppendLineId_4BCFE0(0x2775, -1);
    else
    {
        int* ids = (int*)((S5C07A0*)W5162E0()->trig_298)->Get_5C07A0();
        int i;
        if (ids == 0)
            return 0;
        for (i = 0; i < n; i++)
        {
            int id = ids[i];
            S5BFBB0* e = (S5BFBB0*)((S5C06B0*)W5162E0()->trig_298)->Get_5C06B0(id);
            if (e)
            {
                int name;
                e->Get_5BFBB0(&name);
                list_d4c->AddLine_4BCF90(name, id, 0);
                if (((T516Entry*)e)->Check_5BFC40() == 1)
                    list_d4c->SetLineColors_4BD710(i, field_8b4, field_8b8, field_8bc, field_8c0);
                else
                    list_d4c->SetLineColors_4BD710(i, field_8c4, field_8c8, field_8cc, field_8d0);
            }
        }
    }
    vis = ((S4BCE50*)list_d4c)->GetVisibleLines_4BCE50();
    cnt = list_d4c->GetLineCount_4BCE40();
    idx = list_d4c->FindValue_4BD400(sel);
    if (idx >= 0)
    {
        if (cnt > vis)
        {
            if (first <= idx && idx <= last)
            {
                list_d4c->SetCurLine_4BCEB0(idx);
                ((S4BCEA0*)list_d4c)->Set_4BCEA0(first);
                ((S4BCE90*)list_d4c)->Set_4BCE90(last);
                list_d4c->SetRedraw_20(2);
            }
            else
            {
                ((S4BCEA0*)list_d4c)->Set_4BCEA0(0);
                int vm1 = vis - 1;
                ((S4BCE90*)list_d4c)->Set_4BCE90(vm1);
                list_d4c->SetCurLine_4BCEB0(idx);
                if (idx > vm1)
                {
                    ((S4BCEA0*)list_d4c)->Set_4BCEA0(idx - vis + 1);
                    ((S4BCE90*)list_d4c)->Set_4BCE90(idx);
                }
                list_d4c->SetRedraw_20(2);
            }
        }
        else
            list_d4c->SetCurLine_4BCEB0(idx);
    }
    else
        list_d4c->SetCurLine_4BCEB0(0);
    ShowTrigger_516600(list_d4c->GetLineValue_4BD5B0(list_d4c->GetSelection_4BD3E0()));
    return 1;
#else
    return 0;
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x516540 — fill the +0xE5C drop-down with the world's +0x298 entries
// (or the "none" row 0x2775) and select `sel` (0 when negative).
MATCH_FUNC(0x516540)
void TRIBE_Screen_Sed::M_516540(int sel)
{
#ifndef MATCHED_NATIVE
    drop_down_panel_e5c->Clear_4B2AD0();
    TRIBE_World* w = (TRIBE_World*)g_game_6645c4->world_41C;
    if (w->obj_298)
    {
        int n = ((S5C05A0*)w->obj_298)->Get_5C05A0();
        if (n < 1)
            drop_down_panel_e5c->AddString_4B2940(0x2775, -1);
        else
        {
            int i;
            for (i = 0; i < n; i++)
            {
                TRIBE_World* w2 = (TRIBE_World*)g_game_6645c4->world_41C;
                S5BFBB0* e = (S5BFBB0*)((S5C06B0*)w2->obj_298)->Get_5C06B0(i);
                if (e)
                {
                    int name;
                    e->Get_5BFBB0(&name);
                    drop_down_panel_e5c->AddText_4B2910((char*)name, i);
                }
            }
        }
        if (sel >= 0)
            drop_down_panel_e5c->SelectByValue_4B2810(sel);
        else
            drop_down_panel_e5c->SelectByValue_4B2810(0);
    }
#endif
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x516600)
int TRIBE_Screen_Sed::ShowTrigger_516600(int t)
{
    char* name = 0;
    char* desc = 0;
    int num = -1;
    char buf[32];
    buf[0] = 0;
    M_516920();
    if (!W516600()->trig_298)
        return 0;
    TSedTrig* tr = W516600()->trig_298->Get_5C06B0(t);
    if (!tr)
        return 0;
    panel_d94->SetActive_14(1);
    panel_d98->SetActive_14(1);
    if (g_game_6645c4->Get9B4_421850() == 1)
    {
        panel_d9c->SetActive_14(1);
        panel_da0->SetActive_14(1);
    }
    panel_da4->SetActive_14(1);
    panel_da8->SetActive_14(1);
    panel_da8->SetFocus_D0(1);
    panel_dac->SetActive_14(1);
    field_db0[0]->SetActive_14(1);
    field_db0[1]->SetActive_14(1);
    panel_db8->SetActive_14(1);
    field_dbc[0]->SetActive_14(1);
    field_dbc[1]->SetActive_14(1);
    panel_dc8->SetActive_14(1);
    panel_dc4->SetActive_14(1);
    panel_dcc->SetActive_14(1);
    field_dd0[0]->SetActive_14(1);
    field_dd0[1]->SetActive_14(1);
    ctl_parent_914->SetCurrChild_4A1DD0(panel_da8);
    tr->Name_5BFBB0(&name);
    tr->Desc_5BFBD0(&desc, &num);
    SEDCTL(panel_da8)->Set_4B3160(name);
    SEDCTL(panel_d98)->Set_4B3160(desc);
    SEDCTL(panel_da0)->Set_4B3160(g_662be0);
    if (num >= 0)
    {
        sub_6087FE(num, buf, 10);
        SEDCTL(panel_da0)->Set_4B3160(buf);
    }
    SEDCTL(panel_dc4)->Set_4B3160(" ");
    buf[0] = 0;
    int v = tr->Get_47D9F0();
    if (v >= 0)
    {
        sub_6087FE(v, buf, 10);
        SEDCTL(panel_dc4)->Set_4B3160(buf);
    }
    if (tr->State_5BFBC0() == 1)
        field_dd0[0]->SelectRadio_4AF870();
    else
        field_dd0[1]->SelectRadio_4AF870();
    if (tr->Objective_5BFBF0() == 1)
        field_db0[0]->SelectRadio_4AF870();
    else
        field_db0[1]->SelectRadio_4AF870();
    if (tr->Loop_5BFC00() == 1)
        field_dbc[0]->SelectRadio_4AF870();
    else
        field_dbc[1]->SelectRadio_4AF870();
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x5168A0 — fill the +0xDE4 drop-down with the 24 rows 0x2936.. (value = index).
MATCH_FUNC(0x5168A0)
void TRIBE_Screen_Sed::M_5168A0()
{
    int i;
    drop_down_panel_de4->Clear_4B2AD0();
    for (i = 0; i < 24; i++)
        drop_down_panel_de4->AddString_4B2940(i + 0x2936, i);
    drop_down_panel_de4->SelectByValue_4B2810(0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x5168E0 — fill the +0xDDC drop-down with the 20 condition names
// (0x2904..) and select the first.
MATCH_FUNC(0x5168E0)
void TRIBE_Screen_Sed::M_5168E0()
{
    int i;
    drop_down_panel_ddc->Clear_4B2AD0();
    for (i = 0; i < 20; i++)
        drop_down_panel_ddc->AddString_4B2940(i + 0x2904, i);
    drop_down_panel_ddc->SelectByValue_4B2810(0);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x516920 — hide every trigger / condition / effect editor control
// (slot +0x14 off; edit boxes also lose focus through slot +0xD0).
MATCH_FUNC(0x516920)
void TRIBE_Screen_Sed::M_516920()
{
    panel_dd8->SetActive_14(0);
    drop_down_panel_ddc->SetActive_14(0);
    panel_de0->SetActive_14(0);
    drop_down_panel_de4->SetActive_14(0);
    panel_d94->SetActive_14(0);
    panel_d98->SetActive_14(0);
    panel_d98->SetFocus_D0(0);
    panel_d9c->SetActive_14(0);
    panel_da0->SetActive_14(0);
    panel_da0->SetFocus_D0(0);
    panel_da4->SetActive_14(0);
    panel_da8->SetActive_14(0);
    panel_da8->SetFocus_D0(0);
    panel_dac->SetActive_14(0);
    field_db0[0]->SetActive_14(0);
    field_db0[1]->SetActive_14(0);
    panel_db8->SetActive_14(0);
    field_dbc[0]->SetActive_14(0);
    field_dbc[1]->SetActive_14(0);
    panel_dc8->SetActive_14(0);
    panel_dc4->SetActive_14(0);
    panel_dc4->SetFocus_D0(0);
    panel_dcc->SetActive_14(0);
    field_dd0[0]->SetActive_14(0);
    field_dd0[1]->SetActive_14(0);
    panel_de8->SetActive_14(0);
    panel_dec->SetActive_14(0);
    panel_dec->SetFocus_D0(0);
    button_df0->SetActive_14(0);
    button_df4->SetActive_14(0);
    button_df8->SetActive_14(0);
    button_dfc->SetActive_14(0);
    button_e00->SetActive_14(0);
    button_e04->SetActive_14(0);
    button_e08->SetActive_14(0);
    button_e0c->SetActive_14(0);
    button_e10->SetActive_14(0);
    button_e14->SetActive_14(0);
    panel_e18->SetActive_14(0);
    drop_down_panel_e1c->SetActive_14(0);
    panel_e20->SetActive_14(0);
    drop_down_panel_e24->SetActive_14(0);
    panel_e48->SetActive_14(0);
    drop_down_panel_e4c->SetActive_14(0);
    panel_e50->SetActive_14(0);
    drop_down_panel_e54->SetActive_14(0);
    panel_e28->SetActive_14(0);
    panel_e2c->SetActive_14(0);
    panel_e2c->SetFocus_D0(0);
    panel_e30->SetActive_14(0);
    panel_e34->SetActive_14(0);
    panel_e38->SetActive_14(0);
    drop_down_panel_e3c->SetActive_14(0);
    panel_e40->SetActive_14(0);
    drop_down_panel_e44->SetActive_14(0);
    panel_d8c->SetActive_14(0);
    drop_down_panel_d90->SetActive_14(0);
    panel_e58->SetActive_14(0);
    drop_down_panel_e5c->SetActive_14(0);
    panel_e60->SetActive_14(0);
    drop_down_panel_e64->SetActive_14(0);
    drop_down_panel_e68->SetActive_14(0);
    panel_e6c->SetActive_14(0);
    panel_e70->SetActive_14(0);
    panel_e70->SetFocus_D0(0);
    panel_e74->SetActive_14(0);
    panel_e78->SetActive_14(0);
    panel_e78->SetFocus_D0(0);
    panel_e7c->SetActive_14(0);
    panel_e80->SetActive_14(0);
    panel_e80->SetFocus_D0(0);
    panel_e84->SetActive_14(0);
    drop_down_panel_e88->SetActive_14(0);
    panel_e8c->SetActive_14(0);
    drop_down_panel_e90->SetActive_14(0);
    panel_e94->SetActive_14(0);
    drop_down_panel_e98->SetActive_14(0);
    panel_dd8->SetActive_14(0);
    drop_down_panel_ddc->SetActive_14(0);
    panel_de0->SetActive_14(0);
    drop_down_panel_de4->SetActive_14(0);
    panel_e9c->SetActive_14(0);
    drop_down_panel_ea0->SetActive_14(0);
    panel_ea4->SetActive_14(0);
    drop_down_panel_ea8->SetActive_14(0);
    panel_eac->SetActive_14(0);
    drop_down_panel_eb0->SetActive_14(0);

}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x516DB0)
int TRIBE_Screen_Sed::M_516DB0(int a, int b, int c)
{
    M_516920();
    if (!W516DB0()->trig_298)
        return 0;
    TSedTrig* t = W516DB0()->trig_298->Get_5C06B0(c);
    if (!t)
        return 0;
    TSedTrig* e = t->Cond_5BF6B0(b);
    if (e)
    {
        M_516EA0(e);
        drop_down_panel_ddc->M_4B28B0(a);
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x516E20)
int TRIBE_Screen_Sed::M_516E20(int a, int b, int c)
{
    M_516920();
    if (!W516DB0()->trig_298)
        return 0;
    TSedTrig* t = W516DB0()->trig_298->Get_5C06B0(c);
    if (!t)
        return 0;
    TSedTrig* e = t->Eff_5BF970(b);
    if (e)
    {
        M_517440(e);
        drop_down_panel_de4->M_4B28B0(a);
        t->Count_460650();
        t->Count_460650();
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x516EA0)
void TRIBE_Screen_Sed::M_516EA0(TSedTrig* c)
{
    int val;
    int type;
    int i;
    int a0;
    int a1;
    int a2;
    int a3;
    char buf[128];
    a0 = 0;
    a1 = 0;
    a2 = 0;
    a3 = 0;
    panel_dd8->SetActive_14(1);
    drop_down_panel_ddc->SetActive_14(1);
    button_e00->SetTextId_4AF720(0, 0x29e6);
    button_e04->SetTextId_4AF720(0, 0x29e7);
    if (!c)
        return;
    type = c->Get_48F970();
    for (i = 0; i < 16; i++) {
        if (!c->Used_5BEB10(i, &val))
            continue;
        switch (i) {
        case 0:
            if (type == 0x13) {
                panel_eac->SetActive_14(1);
                drop_down_panel_eb0->SetActive_14(1);
                if (val >= 0)
                    drop_down_panel_eb0->M_4B28B0(val);
            } else {
                panel_e28->SetActive_14(1);
                panel_e2c->SetActive_14(1);
                panel_e2c->SetFocus_D0(1);
                SEDCTL(panel_e2c)->Set_4B3160(g_662be0);
                if (val >= 0) {
                    sub_6087FE(val, buf, 10);
                    SEDCTL(panel_e2c)->Set_4B3160(buf);
                }
            }
            break;
        case 1:
            drop_down_panel_e4c->SelectByValue_4B2810(0);
            panel_e48->SetActive_14(1);
            drop_down_panel_e4c->SetActive_14(1);
            drop_down_panel_e4c->M_4B28B0(val);
            break;
        case 2:
            button_e00->SetActive_14(1);
            button_e04->SetActive_14(1);
            trig_source_id_810 = val;
            trig_source_80c = (TSedObj*)W516EA0()->GetObject_5EA420(val);
            if (trig_source_80c)
                SEDPL->SelectAdd_4AD680(trig_source_80c, 0);
            break;
        case 3:
            button_e10->SetActive_14(1);
            button_e14->SetActive_14(1);
            trig_target_id_818 = val;
            trig_target_814 = (TSedObj*)W516EA0()->GetObject_5EA420(val);
            if (trig_target_814)
                SEDPL->SelectAdd_4AD680(trig_target_814, 0);
            break;
        case 4: {
            drop_down_panel_e24->SelectByValue_4B2810(0);
            int m = Mode_5199A0(val);
            panel_e18->SetActive_14(1);
            drop_down_panel_e1c->SetActive_14(1);
            field_8f4 = m;
            drop_down_panel_e1c->M_4B28B0(m);
            M_519890();
            panel_e20->SetActive_14(1);
            drop_down_panel_e24->SetActive_14(1);
            drop_down_panel_e24->M_4B28B0(val);
            break;
        }
        case 5:
            M_5193A0(0);
            drop_down_panel_d90->SelectByValue_4B2810(0);
            panel_d8c->SetActive_14(1);
            drop_down_panel_d90->SetActive_14(1);
            drop_down_panel_d90->M_4B28B0(val);
            break;
        case 6:
            drop_down_panel_e3c->SelectByValue_4B2810(0);
            panel_e38->SetActive_14(1);
            drop_down_panel_e3c->SetActive_14(1);
            drop_down_panel_e3c->M_4B28B0(val);
            break;
        case 7:
            panel_de8->SetActive_14(1);
            panel_dec->SetActive_14(1);
            panel_dec->SetFocus_D0(1);
            SEDCTL(panel_dec)->Set_4B3160(g_662be0);
            if (val >= 0) {
                sub_6087FE(val, buf, 10);
                SEDCTL(panel_dec)->Set_4B3160(buf);
            }
            break;
        case 8:
            M_516540(-1);
            drop_down_panel_e5c->SelectByValue_4B2810(0);
            panel_e58->SetActive_14(1);
            drop_down_panel_e5c->SetActive_14(1);
            drop_down_panel_e5c->M_4B28B0(val);
            break;
        case 9:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            pick_area_81c = val;
            if (val >= 0)
                a0 = 1;
            break;
        case 10:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            pick_area_820 = val;
            if (val >= 0)
                a1 = 1;
            break;
        case 11:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            pick_area_824 = val;
            if (val >= 0)
                a2 = 1;
            break;
        case 12:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            pick_area_828 = val;
            if (val >= 0)
                a3 = 1;
            break;
        case 13:
            drop_down_panel_ea0->SelectByValue_4B2810(0);
            drop_down_panel_ea0->SetActive_14(1);
            panel_e9c->SetActive_14(1);
            drop_down_panel_ea0->M_4B28B0(val);
            break;
        case 14:
            drop_down_panel_ea8->SelectByValue_4B2810(0);
            drop_down_panel_ea8->SetActive_14(1);
            panel_ea4->SetActive_14(1);
            drop_down_panel_ea8->M_4B28B0(val);
            break;
        case 15:
            drop_down_panel_e98->SelectByValue_4B2810(0);
            panel_e94->SetActive_14(1);
            drop_down_panel_e98->SetActive_14(1);
            drop_down_panel_e98->M_4B28B0(val);
            break;
        }
    }
    if (a0 == 1 && a1 == 1 && a2 == 1 && a3 == 1)
        SEDCTL(panel_908)->SetRect_5D40F0(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#ifndef MATCHED_NATIVE
#define SEDW517440 W517440()
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x517440)
void TRIBE_Screen_Sed::M_517440(TSedTrig* e)
{
    int val;
    int type;
    int* units;
    int nunits;
    int i;
    int pt1;
    int a1;
    int a2;
    int num;
    int a3;
    int a0;
    int pt2;
    int snum;
    char* text;
    char* snd;
    char buf[128];
    units = 0;
    a0 = 0;
    a1 = 0;
    a2 = 0;
    a3 = 0;
    pt1 = 0;
    pt2 = 0;
    panel_de0->SetActive_14(1);
    drop_down_panel_de4->SetActive_14(1);
    button_e08->SetTextId_4AF720(0, 0x2a06);
    button_e0c->SetTextId_4AF720(0, 0x2a07);
    if (!e)
        return;
    type = e->Get_48F970();
    for (i = 0; i < 23; i++) {
        if (!e->Used_5BEB10(i, &val))
            continue;
        switch (i) {
        case 0:
            drop_down_panel_e90->SelectByValue_4B2810(0);
            panel_e8c->SetActive_14(1);
            drop_down_panel_e90->SetActive_14(1);
            drop_down_panel_e90->M_4B28B0(val);
            break;
        case 1:
            panel_e28->SetActive_14(1);
            panel_e2c->SetActive_14(1);
            panel_e2c->SetFocus_D0(1);
            SEDCTL(panel_e2c)->Set_4B3160(g_662be0);
            if (val >= 0) {
                sub_6087FE(val, buf, 10);
                SEDCTL(panel_e2c)->Set_4B3160(buf);
            }
            break;
        case 2:
            if (type == 5) {
                drop_down_panel_e54->SelectByValue_4B2810(0);
                panel_e50->SetActive_14(1);
                drop_down_panel_e54->SetActive_14(1);
                drop_down_panel_e54->M_4B28B0(val);
            } else {
                panel_e48->SetActive_14(1);
                drop_down_panel_e4c->SelectByValue_4B2810(0);
                drop_down_panel_e4c->SetActive_14(1);
                drop_down_panel_e4c->M_4B28B0(val);
            }
            break;
        case 3:
            panel_e84->SetActive_14(1);
            drop_down_panel_e88->SelectByValue_4B2810(0);
            drop_down_panel_e88->SetActive_14(1);
            drop_down_panel_e88->M_4B28B0(val);
            break;
        case 22:
            panel_e30->SetActive_14(1);
            panel_e34->SetActive_14(1);
            panel_e34->SetFocus_D0(1);
            if (val >= 0) {
                sub_6087FE(val, buf, 10);
                SEDCTL(panel_e34)->Set_4B3160(buf);
            } else {
                SEDCTL(panel_e34)->Set_4B3160("0");
            }
            break;
        case 4:
            M_519380();
            nunits = 0;
            e->Units_5BEC10(&units, &nunits);
            if (type == 6) {
                button_e00->SetTextId_4AF720(0, 0x29f9);
                button_e04->SetTextId_4AF720(0, 0x29fa);
                button_e00->SetActive_14(1);
                button_e04->SetActive_14(1);
                if (nunits > 0) {
                    trig_source_id_810 = *units;
                    pick_ids_838[pick_count_834] = trig_source_id_810;
                    pick_count_834++;
                } else {
                    trig_source_id_810 = -1;
                    pick_count_834 = 0;
                }
                trig_source_80c = (TSedObj*)SEDW517440->GetObject_5EA420(trig_source_id_810);
                if (trig_source_80c)
                    SEDPL->Show_4AD680(trig_source_80c, 0);
            } else if (type == 7) {
                button_e00->SetTextId_4AF720(0, 0x29f9);
                button_e04->SetTextId_4AF720(0, 0x29fa);
                button_e00->SetActive_14(1);
                button_e04->SetActive_14(1);
                if (nunits > 0) {
                    trig_source_id_810 = *units;
                    pick_ids_838[pick_count_834] = trig_source_id_810;
                    pick_count_834++;
                } else {
                    trig_source_id_810 = -1;
                    pick_count_834 = 0;
                }
                trig_source_80c = (TSedObj*)SEDW517440->GetObject_5EA420(trig_source_id_810);
                if (trig_source_80c)
                    SEDPL->SelectAdd_4AD680(trig_source_80c, 0);
            } else {
                button_e08->SetActive_14(1);
                button_e0c->SetActive_14(1);
                pick_count_834 = 0;
                if (nunits > 0) {
                    for (int j = 0; j < nunits; j++, units++, pick_count_834++) {
                        TSedObj* obj;
                        int id;
                        if (j >= 25)
                            break;
                        if (j == 0) {
                            trig_source_id_810 = *units;
                            trig_source_80c = (TSedObj*)SEDW517440->GetObject_5EA420(trig_source_id_810);
                            id = trig_source_id_810;
                            obj = trig_source_80c;
                            if (trig_source_80c)
                                SEDPL->SelectAdd_4AD680(trig_source_80c, 0);
                        } else {
                            id = *units;
                            obj = (TSedObj*)SEDW517440->GetObject_5EA420(id);
                        }
                        pick_ids_838[pick_count_834] = id;
                        if (obj)
                            SEDPL->SelectAdd_4AD680(obj, 0);
                    }
                }
            }
            break;
        case 5:
            button_e08->SetActive_14(1);
            button_e0c->SetActive_14(1);
            trig_target_id_818 = val;
            trig_target_814 = (TSedObj*)SEDW517440->GetObject_5EA420(val);
            if (trig_target_814)
                SEDPL->SelectAdd_4AD680(trig_target_814, 0);
            break;
        case 6:
            drop_down_panel_e24->SelectByValue_4B2810(0);
            if (type == 0x12) {
                panel_e18->SetActive_14(0);
                drop_down_panel_e1c->SetActive_14(0);
                field_8f4 = 0;
            } else {
                int m = Mode_5199A0(val);
                panel_e18->SetActive_14(1);
                drop_down_panel_e1c->SetActive_14(1);
                drop_down_panel_e1c->M_4B28B0(m);
                field_8f4 = m;
            }
            M_519890();
            panel_e20->SetActive_14(1);
            drop_down_panel_e24->SetActive_14(1);
            drop_down_panel_e24->M_4B28B0(val);
            break;
        case 7:
            if (type == 1 || type == 0x10 || type == 2)
                M_5193A0(0);
            else
                M_5193A0(1);
            drop_down_panel_d90->SelectByValue_4B2810(0);
            panel_d8c->SetActive_14(1);
            drop_down_panel_d90->SetActive_14(1);
            drop_down_panel_d90->M_4B28B0(val);
            break;
        case 8:
            if (type == 1)
                M_519420(0);
            else
                M_519420(1);
            drop_down_panel_e44->SelectByValue_4B2810(0);
            panel_e40->SetActive_14(1);
            drop_down_panel_e44->SetActive_14(1);
            drop_down_panel_e44->M_4B28B0(val);
            break;
        case 9:
            drop_down_panel_e3c->SelectByValue_4B2810(0);
            panel_e38->SetActive_14(1);
            drop_down_panel_e3c->SetActive_14(1);
            drop_down_panel_e3c->M_4B28B0(val);
            break;
        case 10:
            if (type == 3)
                SEDCTL(panel_e78)->SetCapacity_4B36D0(0x40);
            else
                SEDCTL(panel_e78)->SetCapacity_4B36D0(0x100);
            SEDCTL(panel_e78)->Set_4B3160(g_662be0);
            SEDCTL(panel_e80)->Set_4B3160(g_662be0);
            panel_e74->SetActive_14(1);
            panel_e78->SetActive_14(1);
            panel_e78->SetFocus_D0(1);
            if (g_game_6645c4->Get9B4_421850() == 1) {
                panel_e7c->SetActive_14(1);
                panel_e80->SetActive_14(1);
                panel_e80->SetFocus_D0(1);
            }
            if (e->Text_5BEBB0(&text, &num) == 1) {
                if (num >= 0 && g_game_6645c4->Get9B4_421850() == 1) {
                    sub_6087FE(num, buf, 10);
                    SEDCTL(panel_e80)->Set_4B3160(buf);
                }
                if (text)
                    SEDCTL(panel_e78)->Set_4B3160(text);
            }
            break;
        case 11:
            drop_down_panel_e64->SelectByValue_4B2810(0);
            panel_e60->SetActive_14(1);
            drop_down_panel_e64->SetActive_14(1);
            if (g_game_6645c4->Get9B4_421850() == 1) {
                panel_e6c->SetActive_14(1);
                panel_e70->SetActive_14(1);
                panel_e70->SetFocus_D0(1);
                SEDCTL(panel_e70)->Set_4B3160(g_662be0);
            }
            if (e->Sound_5BEBE0(&snd, &snum) == 1) {
                if (snum >= 0) {
                    if (g_game_6645c4->Get9B4_421850() == 1) {
                        sub_6087FE(snum, buf, 10);
                        SEDCTL(panel_e70)->Set_4B3160(buf);
                    }
                    drop_down_panel_e64->SelectByValue_4B2810(0);
                }
                if (snd)
                    drop_down_panel_e64->SelectByText_4B2860(snd);
            }
            break;
        case 12:
            panel_de8->SetActive_14(1);
            panel_dec->SetActive_14(1);
            panel_dec->SetFocus_D0(1);
            SEDCTL(panel_dec)->Set_4B3160(g_662be0);
            if (type == 0x14 && val < 0) {
                sub_6087FE(10, buf, 10);
                SEDCTL(panel_dec)->Set_4B3160(buf);
            }
            if (val >= 0) {
                sub_6087FE(val, buf, 10);
                SEDCTL(panel_dec)->Set_4B3160(buf);
            }
            break;
        case 13:
            drop_down_panel_e5c->SelectByValue_4B2810(0);
            M_516540(val);
            panel_e58->SetActive_14(1);
            drop_down_panel_e5c->SetActive_14(1);
            break;
        case 14:
            button_df8->SetActive_14(1);
            button_dfc->SetActive_14(1);
            e->Point_5BEB40(&pick_x_82c, &pick_y_830);
            if (pick_x_82c >= 0)
                pt1 = 1;
            break;
        case 15:
            button_df8->SetActive_14(1);
            button_dfc->SetActive_14(1);
            e->Point_5BEB40(&pick_x_82c, &pick_y_830);
            if (pick_y_830 >= 0)
                pt2 = 1;
            break;
        case 20:
            drop_down_panel_ea0->SelectByValue_4B2810(0);
            panel_e9c->SetActive_14(1);
            drop_down_panel_ea0->SetActive_14(1);
            drop_down_panel_ea0->M_4B28B0(val);
            break;
        case 21:
            drop_down_panel_ea8->SelectByValue_4B2810(0);
            panel_ea4->SetActive_14(1);
            drop_down_panel_ea8->SetActive_14(1);
            drop_down_panel_ea8->M_4B28B0(val);
            break;
        case 16:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            e->Area_5BEB70(&pick_area_81c, &pick_area_820, &pick_area_824, &pick_area_828);
            if (pick_area_81c >= 0)
                a0 = 1;
            break;
        case 17:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            e->Area_5BEB70(&pick_area_81c, &pick_area_820, &pick_area_824, &pick_area_828);
            if (pick_area_820 >= 0)
                a1 = 1;
            break;
        case 18:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            e->Area_5BEB70(&pick_area_81c, &pick_area_820, &pick_area_824, &pick_area_828);
            if (pick_area_824 >= 0)
                a2 = 1;
            break;
        case 19:
            button_df0->SetActive_14(1);
            button_df4->SetActive_14(1);
            e->Area_5BEB70(&pick_area_81c, &pick_area_820, &pick_area_824, &pick_area_828);
            if (pick_area_828 >= 0)
                a3 = 1;
            break;
        }
    }
    if (pt1 == 1 && pt2 == 1)
        SEDCTL(panel_908)->SetRect_5D40F0(pick_x_82c, pick_y_830, pick_x_82c, pick_y_830);
    if (a0 == 1 && a1 == 1 && a2 == 1 && a3 == 1)
        SEDCTL(panel_908)->SetRect_5D40F0(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef SEDW517440
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x518110)
int TRIBE_Screen_Sed::M_518110()
{
    char num[16];
    char fmt[128];
    char name[256];
    if (!W518110()->trig_298)
        return -1;
    T518110Trig* t = ((T518110Trigs*)W518110()->trig_298)->Add_5C05B0();
    int n = W518110()->trig_298->Count_5C05A0() - 1;
    Hook_4A2140(0x29ef, fmt, 0x80);
    sub_6087FE(n, num, 10);
    ((Sprintf2_518110)sub_5FCE14)(name, "%s %s", fmt, num);
    t->SetName_5BFAF0(name);
    return n;
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#ifndef MATCHED_NATIVE
#define L5181C0 ((T5181C0List*)list_d6c)
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// Same scroll code as 0x5162E0: `first - 1` is a named local defined after
// the first call and slot_08(2) is written in both arms (VC6 merges them).
MATCH_FUNC(0x5181C0)
int TRIBE_Screen_Sed::M_5181C0(int t, int kind, int v)
{
    char num[16];
    char fmt[128];
    char name[256];
    int added = 0;
    int top = L5181C0->top_102;
    int bot = L5181C0->bot_100;
    L5181C0->Clear_4BD5E0();
    if (!W518110()->trig_298)
    {
        L5181C0->AppendLineId_4BCFE0(0x2775, -1);
        L5181C0->SetCurLine_4BCEB0(0);
        M_516920();
        return 0;
    }
    T5181C0Trig* tr = ((T5181C0Trigs*)W518110()->trig_298)->Get_5C06B0(t);
    if (!tr)
    {
        L5181C0->AppendLineId_4BCFE0(0x2775, -1);
        L5181C0->SetCurLine_4BCEB0(0);
        M_516920();
        return 0;
    }
    int nc = tr->Count_460650();
    int ne = tr->Count_5BF820();
    if (nc + ne <= 0)
    {
        L5181C0->AppendLineId_4BCFE0(0x2775, -1);
        L5181C0->SetCurLine_4BCEB0(0);
        M_516920();
        return 1;
    }
    int i;
    int* ids = tr->Conds_4A2060();
    if (ids && nc > 0)
    {
        for (i = 0; i < nc; i++)
        {
            int id = ids[i];
            T5181C0Item* c = tr->Cond_5BF6B0(id);
            if (c)
            {
                Hook_4A2140(0x29f4, fmt, 0x80);
                sub_6087FE(id, num, 10);
                ((Sprintf2_518110)sub_5FCE14)(name, "%s %s", fmt, num);
                L5181C0->Add_4BCF90(name, id, 0);
                if (c->Valid_5BDC20(W518110(), 0, 0, 0) == 1)
                    L5181C0->SetColors_4BD710(added, field_8b4, field_8b8, field_8bc, field_8c0);
                else
                    L5181C0->SetColors_4BD710(added, field_8c4, field_8c8, field_8cc, field_8d0);
                added++;
            }
        }
    }
    ids = tr->Effs_5BFA50();
    if (ids && ne > 0)
    {
        for (i = 0; i < ne; i++)
        {
            int id = ids[i];
            T5181C0Item* e = tr->Eff_5BF970(id);
            if (e)
            {
                Hook_4A2140(0x29f5, fmt, 0x80);
                sub_6087FE(id, num, 10);
                ((Sprintf2_518110)sub_5FCE14)(name, "%s %s", fmt, num);
                L5181C0->Add_4BCF90(name, id, 0);
                if (e->Valid_5BEC70(W518110(), 0, 0, 0, 0, 0) == 1)
                    L5181C0->SetColors_4BD710(added, field_8b4, field_8b8, field_8bc, field_8c0);
                else
                    L5181C0->SetColors_4BD710(added, field_8c4, field_8c8, field_8cc, field_8d0);
                added++;
            }
        }
    }
    int first = L5181C0->GetVisibleLines_4BCE50();
    int cnt = L5181C0->M_4BCE40();
    if (v < 0)
        goto hide;
    {
        int sel;
        if (kind == 2 && nc > 0)
        {
            sel = L5181C0->FindValue_4BD400(v);
            if (sel >= nc)
                sel = 0;
        }
        else if (kind == 1 && ne > 0)
        {
            sel = nc;
            for (i = nc; i < L5181C0->M_4BCE40(); i++)
                if (L5181C0->M_4BD5B0(i) == v)
                {
                    sel = i;
                    break;
                }
        }
        else
            sel = 0;
        if (cnt > first)
        {
            if (bot > sel || sel > top)
            {
                L5181C0->M_4BCEA0(0);
                int fm1 = first - 1;
                L5181C0->M_4BCE90(fm1);
                L5181C0->SetCurLine_4BCEB0(sel);
                if (sel > fm1)
                {
                    L5181C0->M_4BCEA0(sel - first + 1);
                    L5181C0->M_4BCE90(sel);
                }
                L5181C0->SetRedraw_20(2);
            }
            else
            {
                L5181C0->SetCurLine_4BCEB0(sel);
                L5181C0->M_4BCEA0(bot);
                L5181C0->M_4BCE90(top);
                L5181C0->SetRedraw_20(2);
            }
        }
        else
            L5181C0->SetCurLine_4BCEB0(sel);
        int idx = L5181C0->M_4BD3E0();
        int id = L5181C0->M_4BD5B0(idx);
        if (idx < 0)
            goto hide;
        {
            if (idx < nc && nc)
            {
                T5181C0Item* c = tr->Cond_5BF6B0(id);
                if (c)
                    M_516DB0(c->Get_48F970(), id, t);
                return 1;
            }
            T5181C0Item* e = tr->Eff_5BF970(id);
            if (e)
                M_516E20(e->Get_48F970(), id, t);
            return 1;
        }
    }
hide:
    M_516920();
    return 1;
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef L5181C0
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
MATCH_FUNC(0x518730)
int TRIBE_Screen_Sed::M_518730(int t, int sel)
{
    if (!W518110()->trig_298)
        return 0;
    if (W518110()->trig_298->Count_5C05A0() > 0)
    {
        T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
        if (!tr)
            return 0;
        if (sel < 0)
            return 0;
        int nc = tr->Count_460650();
        tr->Count_5BF820();
        int v = SEDCTL(list_d6c)->M_4BD5B0(sel);
        if (v < 0)
            return 0;
        if (sel <= nc - 1)
        {
            if (tr->DelCond_5BF6D0(v) == 1)
            {
                int k;
                if (sel > 0)
                    k = SEDCTL(list_d6c)->M_4BD5B0(--sel);
                else
                    k = SEDCTL(list_d6c)->M_4BD5B0(0);
                M_5181C0(t, 2, k);
                return 1;
            }
        }
        else if (tr->DelEff_5BF990(v) == 1)
        {
            int k;
            if (sel > nc)
                k = SEDCTL(list_d6c)->M_4BD5B0(--sel);
            else
                k = SEDCTL(list_d6c)->M_4BD5B0(nc);
            M_5181C0(t, 1, k);
        }
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x518850 — store the trigger controls into trigger t (name, description
// edit boxes, state/loop/objective toggles); 0 without the trigger.
MATCH_FUNC(0x518850)
int TRIBE_Screen_Sed::M_518850(int t)
{
    if (!W518110()->trig_298)
        return 0;
    T518110Trig* tr = ((T518110Trigs*)W518110()->trig_298)->Get_5C06B0(t);
    if (!tr)
        return 0;
    tr->SetText_5BFB30(SEDCTL(panel_d98)->Get_4B32E0(), sub_5FD067(SEDCTL(panel_da0)->Get_4B32E0()));
    tr->SetName_5BFAF0(SEDCTL(panel_da8)->Get_4B32E0());
    tr->SetInt_5BFB20(sub_5FD067(SEDCTL(panel_dc4)->Get_4B32E0()));
    if (!SEDCTL(field_db0[0])->Get_4AF9F0())
        tr->SetState_5BFB50(0);
    else
        tr->SetState_5BFB50(1);
    if (!SEDCTL(field_dbc[0])->Get_4AF9F0())
        tr->SetByte_5BFBA0(0);
    else
        tr->SetByte_5BFBA0(1);
    if (!SEDCTL(field_dd0[0])->Get_4AF9F0())
        tr->SetByte_5BFB10(0);
    else
        tr->SetByte_5BFB10(1);
    return 1;
}
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x518950 — store the condition editor controls into condition c: for each
// of the 16 fields the condition type uses (0x5BEB10), the drop-down value,
// edit-box number or picked unit/area into field i (0x5BDBF0).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x518950)
int TRIBE_Screen_Sed::ReadCondition_518950(TSedTrig* c)
{
    int i;
    int type;
    int used;
    char buf[128];
    if (!c)
        return 0;
    type = c->Get_48F970();
    for (i = 0; i < 16; i++)
    {
        if (!c->Used_5BEB10(i, &used))
            continue;
        switch (i)
        {
        case 0:
            if (type == 0x13)
                c->Set_5BDBF0(0, SEDCTL(drop_down_panel_eb0)->M_4B2AB0(SEDCTL(drop_down_panel_eb0)->M_4B29F0()));
            else
            {
                buf[0] = 0;
                strcpy(buf, SEDCTL(panel_e2c)->Get_4B32E0());
                c->Set_5BDBF0(0, sub_5FD067(buf));
            }
            break;
        case 1:
            c->Set_5BDBF0(1, SEDCTL(drop_down_panel_e4c)->M_4B2AB0(SEDCTL(drop_down_panel_e4c)->M_4B29F0()));
            break;
        case 2:
            c->Set_5BDBF0(2, trig_source_id_810);
            break;
        case 3:
            c->Set_5BDBF0(3, trig_target_id_818);
            break;
        case 4:
            c->Set_5BDBF0(4, SEDCTL(drop_down_panel_e24)->M_4B2AB0(SEDCTL(drop_down_panel_e24)->M_4B29F0()));
            break;
        case 5:
            c->Set_5BDBF0(5, SEDCTL(drop_down_panel_d90)->M_4B2AB0(SEDCTL(drop_down_panel_d90)->M_4B29F0()));
            break;
        case 6:
            c->Set_5BDBF0(6, SEDCTL(drop_down_panel_e3c)->M_4B2AB0(SEDCTL(drop_down_panel_e3c)->M_4B29F0()));
            break;
        case 7:
            buf[0] = 0;
            strcpy(buf, SEDCTL(panel_dec)->Get_4B32E0());
            c->Set_5BDBF0(7, sub_5FD067(SEDCTL(panel_dec)->Get_4B32E0()));
            break;
        case 8:
            c->Set_5BDBF0(8, SEDCTL(drop_down_panel_e5c)->M_4B2AB0(SEDCTL(drop_down_panel_e5c)->M_4B29F0()));
            break;
        case 9:
            c->Set_5BDBF0(9, pick_area_81c);
            break;
        case 10:
            c->Set_5BDBF0(10, pick_area_820);
            break;
        case 11:
            c->Set_5BDBF0(11, pick_area_824);
            break;
        case 12:
            c->Set_5BDBF0(12, pick_area_828);
            break;
        case 13:
            c->Set_5BDBF0(13, SEDCTL(drop_down_panel_ea0)->M_4B2AB0(SEDCTL(drop_down_panel_ea0)->M_4B29F0()));
            break;
        case 14:
            c->Set_5BDBF0(14, SEDCTL(drop_down_panel_ea8)->M_4B2AB0(SEDCTL(drop_down_panel_ea8)->M_4B29F0()));
            break;
        case 15:
            c->Set_5BDBF0(15, SEDCTL(drop_down_panel_e98)->M_4B2AB0(SEDCTL(drop_down_panel_e98)->M_4B29F0()));
            break;
        }
    }
    return 1;
}
#pragma function(strcpy)
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcpy)
// 0x518C20 — store the effect editor controls into effect e: for each of
// the 23 fields the effect type uses (0x5BEB10), the drop-down value,
// edit-box number/text, picked units, point or area.
// WIP: everything matches except the two inline strcmp(buf, "") expansions
// (cases 10/11): the original loads both bytes (mov cl,[esi]; mov dl,[edi];
// mov al,cl; cmp cl,dl) with buf in esi; ours compares dl against memory with
// buf in eax. Tried literal "", swapped args, inline helper.
#pragma intrinsic(strcpy, strcmp)
// W7-6: ours expands strcmp with buf in eax (cmp dl,[esi]); the original's
// template has buf in esi and g in edi. Swapped args, !strcmp, &buf[0]: same.
// WIP: 30 instructions differ (was 48; permute: duplicated merged case 16 body, parenthesised SEDCTL(field_e44)->M_4B29F0() call). Left: earlier register/template diff below.
// 2026-12-17 prio hits: e (86) must rise over the four strcmp temps (108); a t = e copy per iteration or
// before the loop coalesces (86); guided_search --prio: no move.
// wave 2 2026-12-21 (blk 33 -> MATCH): every drop-down case names its value (`v = ...M_4B2AB0(..);
// e->SetE_5BE8E0(k, v);`): each named value adds one range to its case block, which raises every range
// referenced there (e +4 per block); six or more such cases lift e over the strcmp temps.
MATCH_FUNC(0x518C20)
int TRIBE_Screen_Sed::ReadEffect_518C20(TSedTrig* e)
{
    int n;
    int i;
    int type;
    int used;
    int j;
    int v;
    char buf[128];
    char name[128];
    char text[512];
    if (!e)
        return 0;
    type = e->Get_48F970();
    for (i = 0; i < 23; i++)
    {
        if (!e->Used_5BEB10(i, &used))
            continue;
        switch (i)
        {
        case 0:
            v = SEDCTL(drop_down_panel_e90)->M_4B2AB0(SEDCTL(drop_down_panel_e90)->M_4B29F0());
            e->SetE_5BE8E0(0, v);
            break;
        case 1:
            buf[0] = 0;
            strcpy(buf, SEDCTL(panel_e2c)->Get_4B32E0());
            e->SetE_5BE8E0(1, sub_5FD067(SEDCTL(panel_e2c)->Get_4B32E0()));
            break;
        case 2:
            if (type == 5)
            {
                v = SEDCTL(drop_down_panel_e54)->M_4B2AB0(SEDCTL(drop_down_panel_e54)->M_4B29F0());
                e->SetE_5BE8E0(2, v);
            }
            else
            {
                v = SEDCTL(drop_down_panel_e4c)->M_4B2AB0(SEDCTL(drop_down_panel_e4c)->M_4B29F0());
                e->SetE_5BE8E0(2, v);
            }
            break;
        case 3:
            v = SEDCTL(drop_down_panel_e88)->M_4B2AB0(SEDCTL(drop_down_panel_e88)->M_4B29F0());
            e->SetE_5BE8E0(3, v);
            break;
        case 22:
            buf[0] = 0;
            strcpy(buf, SEDCTL(panel_e34)->Get_4B32E0());
            e->SetE_5BE8E0(22, sub_5FD067(buf));
            break;
        case 4:
            e->ClearUnits_5BEA30();
            for (j = 0; j < pick_count_834; j++)
            {
                if (j >= 25)
                    break;
                if (pick_ids_838[j] >= 0)
                    e->AddUnit_5BEA60(pick_ids_838[j]);
            }
            break;
        case 5:
            e->SetE_5BE8E0(5, trig_target_id_818);
            break;
        case 6:
            v = SEDCTL(drop_down_panel_e24)->M_4B2AB0(SEDCTL(drop_down_panel_e24)->M_4B29F0());
            e->SetE_5BE8E0(6, v);
            break;
        case 7:
            v = SEDCTL(drop_down_panel_d90)->M_4B2AB0(SEDCTL(drop_down_panel_d90)->M_4B29F0());
            e->SetE_5BE8E0(7, v);
            break;
        case 8:
            v = SEDCTL(drop_down_panel_e44)->M_4B2AB0(SEDCTL(drop_down_panel_e44)->M_4B29F0());
            e->SetE_5BE8E0(8, v);
            break;
        case 9:
            v = SEDCTL(drop_down_panel_e3c)->M_4B2AB0(SEDCTL(drop_down_panel_e3c)->M_4B29F0());
            e->SetE_5BE8E0(9, v);
            break;
        case 10:
            buf[0] = 0;
            strcpy(buf, SEDCTL(panel_e80)->Get_4B32E0());
            if (strcmp(buf, g_662be0) == 0 || (n = sub_5FD067(buf)) <= 0)
                n = -1;
            text[0] = 0;
            strcpy(text, SEDCTL(panel_e78)->Get_4B32E0());
            e->SetText_5BE9B0(text, n);
            break;
        case 11:
            buf[0] = 0;
            strcpy(buf, SEDCTL(panel_e70)->Get_4B32E0());
            if (strcmp(buf, g_662be0) == 0 || (n = sub_5FD067(buf)) <= 0)
                n = -1;
            name[0] = 0;
            if (SEDCTL(drop_down_panel_e64)->M_4B29F0() >= 1)
                strcpy(name, SEDCTL(drop_down_panel_e64)->GetSelectedText_4B2A50());
            e->SetName_5BE9F0(name, n);
            break;
        case 12:
            buf[0] = 0;
            e->SetE_5BE8E0(12, sub_5FD067(SEDCTL(panel_dec)->Get_4B32E0()));
            break;
        case 13:
            v = SEDCTL(drop_down_panel_e5c)->M_4B2AB0(SEDCTL(drop_down_panel_e5c)->M_4B29F0());
            e->SetE_5BE8E0(13, v);
            break;
        case 14:
            e->SetPoint_5BE940(pick_x_82c, pick_y_830);
            break;
        case 15:
            e->SetPoint_5BE940(pick_x_82c, pick_y_830);
            break;
        case 20:
            v = SEDCTL(drop_down_panel_ea0)->M_4B2AB0(SEDCTL(drop_down_panel_ea0)->M_4B29F0());
            e->SetE_5BE8E0(20, v);
            break;
        case 21:
            v = SEDCTL(drop_down_panel_ea8)->M_4B2AB0(SEDCTL(drop_down_panel_ea8)->M_4B29F0());
            e->SetE_5BE8E0(21, v);
            break;
        case 17:
            e->SetArea_5BE970(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
            break;
        case 18:
            e->SetArea_5BE970(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
            break;
        case 16:
            e->SetArea_5BE970(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
            break;
        case 19:
            e->SetArea_5BE970(pick_area_81c, pick_area_820, pick_area_824, pick_area_828);
            break;
        }
    }
    return 1;
}
#pragma function(strcpy, strcmp)
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// 0x519230 — show line sel (condition or effect) of trigger t in the editor
// controls; a pending area pick (+0x8D4 == 3) is stored first.
MATCH_FUNC(0x519230)
int TRIBE_Screen_Sed::M_519230(int t, int sel)
{
    int x0, y0, x1, y1;
    if (!W518110()->trig_298)
        return 0;
    T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
    if (!tr)
        return 0;
    if (sel < 0)
        return 0;
    if (pick_mode_8d4 == 3)
    {
        SEDCTL(panel_908)->GetRect_5D4190(&x0, &y0, &x1, &y1, 1);
        pick_area_81c = x0;
        pick_area_820 = y0;
        pick_area_824 = x1;
        pick_area_828 = y1;
        pick_mode_8d4 = 0;
    }
    int nc = tr->Count_460650();
    int ne = tr->Count_5BF820();
    int v = SEDCTL(list_d6c)->M_4BD5B0(sel);
    if (v < 0)
        return 0;
    if (ne + nc <= 0)
        return 0;
    if (sel < nc)
        ReadCondition_518950(((TSedTrig*)tr)->Cond_5BF6B0(v));
    else
        ReadEffect_518C20(((TSedTrig*)tr)->Eff_5BF970(v));
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// 0x519380 — clear the picked units (+0x838[25] = -1, count 0).
MATCH_FUNC(0x519380)
void TRIBE_Screen_Sed::M_519380()
{
    for (int i = 0; i < 25; i++)
        pick_ids_838[i] = -1;
    pick_count_834 = 0;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// 0x5193A0 / 0x519420 — fill the +0xD90 (+0xE44) player drop-down: optional
// "none" (0x2776), one line per player of the +0xA2C count (0x2865..), then
// select the current player.
MATCH_FUNC(0x5193A0)
void TRIBE_Screen_Sed::M_5193A0(int none)
{
    drop_down_panel_d90->Clear_4B2AD0();
    if (none == 1)
        drop_down_panel_d90->AddString_4B2940(0x2776, 0);
    int n = drop_down_panel_a2c->M_4B29F0() + 1;
    for (int i = 0; i < n; i++)
        drop_down_panel_d90->AddString_4B2940(i + 0x2865, i + 1);
    drop_down_panel_d90->SelectByValue_4B2810(player_sel_8f8);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
MATCH_FUNC(0x519420)
void TRIBE_Screen_Sed::M_519420(int none)
{
    drop_down_panel_e44->Clear_4B2AD0();
    if (none == 1)
        drop_down_panel_e44->AddString_4B2940(0x2776, 0);
    int n = drop_down_panel_a2c->M_4B29F0() + 1;
    for (int i = 0; i < n; i++)
        drop_down_panel_e44->AddString_4B2940(i + 0x2865, i + 1);
    drop_down_panel_e44->SelectByValue_4B2810(player_sel_8f8);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// 0x5194A0 / 0x5195E0 — move the selected condition/effect line of the
// selected trigger up (down) one place and refresh the list.
MATCH_FUNC(0x5194A0)
int TRIBE_Screen_Sed::M_5194A0()
{
    int t;
    if (!W518110()->trig_298)
        return 0;
    if (W518110()->trig_298->Count_5C05A0() > 0)
    {
        t = SEDCTL(list_d4c)->M_4BD5B0(list_d4c->GetSelection_4BD3E0());
        T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
        if (!tr)
            return 0;
        int sel = list_d6c->GetSelection_4BD3E0();
        if (sel < 0)
            return 0;
        int nc = tr->Count_460650();
        if (tr->Count_5BF820() + nc <= 0)
            return 0;
        if (sel <= nc - 1)
        {
            if (sel == 0)
                return 1;
            if (!tr->MoveCond_5BF790(sel, sel - 1))
                return 0;
        }
        else
        {
            int e = sel - nc;
            if (e == 0)
                return 1;
            if (!tr->MoveEff_5BFA60(e, e - 1))
                return 0;
        }
        sel--;
        M_5181C0(t, sel, -1);
        list_d6c->SetCurLine_4BCEB0(sel);
        cond_sel_8a8 = list_d6c->GetSelection_4BD3E0();
        list_d6c->SetRedraw_20(2);
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// 0x5195E0: the new index as its own local (`int n = sel + 1`) lowers sel's
// weight below this's (this=esi, sel=edi).
MATCH_FUNC(0x5195E0)
int TRIBE_Screen_Sed::M_5195E0()
{
    int t;
    if (!W518110()->trig_298)
        return 0;
    if (W518110()->trig_298->Count_5C05A0() > 0)
    {
        t = SEDCTL(list_d4c)->M_4BD5B0(list_d4c->GetSelection_4BD3E0());
        T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
        if (!tr)
            return 0;
        int sel = list_d6c->GetSelection_4BD3E0();
        if (sel < 0)
            return 0;
        int nc = tr->Count_460650();
        int ne = tr->Count_5BF820();
        if (ne + nc <= 0)
            return 0;
        if (sel <= nc - 1)
        {
            if (sel == nc - 1)
                return 1;
            if (!tr->MoveCond_5BF790(sel, sel + 1))
                return 0;
        }
        else
        {
            if (sel - nc == ne - 1)
                return 1;
            if (!tr->MoveEff_5BFA60(sel - nc, sel - nc + 1))
                return 0;
        }
        int n = sel + 1;
        M_5181C0(t, n, -1);
        list_d6c->SetCurLine_4BCEB0(n);
        cond_sel_8a8 = list_d6c->GetSelection_4BD3E0();
        list_d6c->SetRedraw_20(2);
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
MATCH_FUNC(0x519720)
int TRIBE_Screen_Sed::M_519720()
{
    if (!W519720()->trig_298)
        return 0;
    if (W519720()->trig_298->Count_5C05A0() > 0)
    {
        int sel = list_d4c->GetSelection_4BD3E0();
        if (sel < 0)
            return 0;
        if (sel != 0)
        {
            int v = SEDCTL(list_d4c)->M_4BD5B0(sel);
            if (!((T519720Trigs*)W519720()->trig_298)->Move_5C07B0(sel, sel - 1))
                return 0;
            M_518850(v);
            M_5162E0(v);
            ShowTrigger_516600(v);
            trig_sel_8a4 = list_d4c->GetSelection_4BD3E0();
        }
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
MATCH_FUNC(0x5197D0)
int TRIBE_Screen_Sed::M_5197D0()
{
    if (!W519720()->trig_298)
        return 0;
    int n = W519720()->trig_298->Count_5C05A0();
    if (n > 0)
    {
        int sel = list_d4c->GetSelection_4BD3E0();
        if (sel < 0)
            return 0;
        if (sel != n - 1)
        {
            int v = SEDCTL(list_d4c)->M_4BD5B0(sel);
            if (!((T519720Trigs*)W519720()->trig_298)->Move_5C07B0(sel, sel + 1))
                return 0;
            M_518850(v);
            M_5162E0(v);
            ShowTrigger_516600(v);
            trig_sel_8a4 = list_d4c->GetSelection_4BD3E0();
        }
    }
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// 0x519890 — fill the +0xE24 unit drop-down: rebuild the +0x89C record
// table for the current player (line 0 = string 0x2775, id -1) and add
// every record.
MATCH_FUNC(0x519890)
int TRIBE_Screen_Sed::M_519890()
{
    drop_down_panel_e24->Clear_4B2AD0();
    T41F840Player* p = g_game_6645c4->CurrentPlayer_41F840();
    if (!p)
        return 0;
    if (p->field_70 < 1)
        return 0;
    if (unit_recs_89c)
    {
        sub_5F90B0(unit_recs_89c);
        unit_recs_89c = 0;
    }
    unit_rec_count_8a0 = M_5154F0((TSedPlayer*)p, field_8f4) + 1;
    unit_recs_89c = 0;
    unit_recs_89c = (TSedRec*)sub_5F8FF0(unit_rec_count_8a0, 0x66);
    if (!unit_recs_89c)
        return 0;
    unit_recs_89c->id_64 = -1;
    M_506270(unit_recs_89c->name, 0x2775, 0x14);
    if (!M_515780(unit_recs_89c, unit_rec_count_8a0, p, field_8f4))
        return 0;
    for (int i = 0; i < unit_rec_count_8a0; i++)
        drop_down_panel_e24->AddText_4B2910(unit_recs_89c[i].name, unit_recs_89c[i].id_64);
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// W7-6: SymPad scan 0..63: no change.
// W10: `mode += 2; return mode;` also folds to mov eax,3; an `!=`/&& last arm
// or a ternary loses the return-in-arm layout (448 bytes). Park candidate.
WIP_FUNC(0x5199A0)
int TRIBE_Screen_Sed::Mode_5199A0(int id)
{
    int mode = 1;
    TSedPlayer* p = SEDPL;
    if (!p)
        return 0;
    if (p->count_70 < 1)
        return 0;
    return Mode5199A0(p, id, mode);
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#define TRIGS519B40 ((T519B40Trigs*)W519B40()->trig_298)
#pragma function(strcmp)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcmp)
MATCH_FUNC(0x519B40)
int TRIBE_Screen_Sed::DumpTriggers_519B40()
{
    char* name = 0;
    int num;
    void* f;
    T519B40Trig* t;
    int j;
    int i;
    char text[256];
    char buf2[256];
    char buf3[256];
    if (!W519B40()->trig_298)
        return 0;
    char* scn = world_eb4->scn_6c->Name_4CE680();
    text[0] = 0;
    ((Sprintf0_519B40)sub_5FCE14)(text, "trigger_text.txt");
    if (*scn)
    {
        char* dot = sub_5FEE50(scn, '.');
        if (dot)
        {
            text[0] = 0;
            sub_5FED10(text, scn, dot - scn + 1);
            sub_5FED10(text, "txt", 3);
        }
    }
    f = sub_5FCE01(text, "w");
    if (!f)
        return 0;
    ((Fprintf_519B40)sub_5FD58E)(f, text);
    ((Fprintf_519B40)sub_5FD58E)(f, "\n");
    for (i = 0; i < TRIGS519B40->Count_5C05A0(); i++)
    {
        t = TRIGS519B40->Get_5C06B0(i);
        if (!t)
            continue;
        text[0] = 0;
        name = 0;
        t->Name_5BFBB0(&name);
        if (name)
        {
            if (strcmp(name, g_662be0))
                ((SprintfIS_519B40)sub_5FCE14)(text, "\n\ntrigger #%d  trigger name :%s\n", i, name);
            else
                ((Sprintf0_519B40)sub_5FCE14)(text, " unknown trigger \n");
        }
        else
            ((Sprintf0_519B40)sub_5FCE14)(text, " unknown trigger \n");
        ((Fprintf_519B40)sub_5FD58E)(f, text);
        for (j = 0; j < t->Count_460650(); j++)
            t->Cond_5BF6B0(j);
        for (j = 0; j < t->Effs_5BF820(); j++)
        {
            T519B40Eff* e = t->Eff_5BF970(j);
            if (!e)
                continue;
            if (e->Get_48F970() != 3 && e->Get_48F970() != 0x14)
                continue;
            text[0] = 0;
            buf2[0] = 0;
            if (e->Get_48F970() == 3)
                ((Sprintf0_519B40)sub_5FCE14)(buf2, "is chat type");
            else
                ((Sprintf0_519B40)sub_5FCE14)(buf2, "is instructional type");
            if (e->Valid_5BEC70(W519B40(), 0, 0, 0, 0, 0) == 1)
                ((SprintfIS_519B40)sub_5FCE14)(text, "\n  effect #%d %s and is valid \n", j, buf2);
            else
                ((SprintfIS_519B40)sub_5FCE14)(text, "\n  effect #%d %s is not valid \n", j, buf2);
            ((Fprintf_519B40)sub_5FD58E)(f, text);
            if (e->Get_48F970() == 3 && e->Used_5BEB10(7, &num) == 1)
            {
                text[0] = 0;
                if (num == 0)
                    Hook_4A2140(0x2776, text, 0x100);
                else if (num > 0)
                    Hook_4A2140(num + 0x2864, text, 0x100);
                buf2[0] = 0;
                if (num >= 0)
                    Hook_4A2140(W519B40()->players_4c[num]->civ_155 + 0x27f6, buf2, 0x100);
                buf3[0] = 0;
                ((SprintfSS_519B40)sub_5FCE14)(buf3, "    %s culture %s \n", text, buf2);
                ((Fprintf_519B40)sub_5FD58E)(f, buf3);
            }
            name = 0;
            if (e->Text_5BEBB0(&name, &num) == 1)
            {
                text[0] = 0;
                if (num >= 0)
                    ((Sprintf1_519B40)sub_5FCE14)(text, "    *string table id :%d \n", num);
                else
                    ((Sprintf0_519B40)sub_5FCE14)(text, "    *string table id : not used \n");
                ((Fprintf_519B40)sub_5FD58E)(f, text);
                if (name)
                {
                    if (strcmp(name, g_662be0))
                        ((SprintfS_519B40)sub_5FCE14)(text, "    *message : %s \n", name);
                    else
                        ((Sprintf0_519B40)sub_5FCE14)(text, "    *message : is not there");
                }
                else
                    ((Sprintf0_519B40)sub_5FCE14)(text, "    *message : is not there");
                ((Fprintf_519B40)sub_5FD58E)(f, text);
            }
            name = 0;
            if (e->Sound_5BEBE0(&name, &num) == 1)
            {
                text[0] = 0;
                if (num >= 0)
                    ((Sprintf1_519B40)sub_5FCE14)(text, "    *sound resource id :%d \n", num);
                else
                    ((Sprintf0_519B40)sub_5FCE14)(text, "    *sound resource id : not used \n");
                ((Fprintf_519B40)sub_5FD58E)(f, text);
                if (name)
                {
                    if (strcmp(name, g_662be0))
                        ((SprintfS_519B40)sub_5FCE14)(text, "    *sound file : %s \n", name);
                    else
                        ((Sprintf0_519B40)sub_5FCE14)(text, "    *sound file : is not there\n");
                }
                else
                    ((Sprintf0_519B40)sub_5FCE14)(text, "    *sound file : is not there\n");
                ((Fprintf_519B40)sub_5FD58E)(f, text);
            }
        }
    }
    sub_5FCD00(f);
    return 1;
}
#pragma function(strcmp)
#endif
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef TRIGS519B40
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#pragma function(strcmp)
#pragma function(strcpy)
// logic-check 2026-12-16: imms 0x108 vs 0x104 = codegen: frame size (f spilled in the original); push-count flags = alignment noise, every call has the same args
// WIP: blk 65 -> 57 via blk-near: removed fp1 local (direct field_eb4->scn_6c,
// keeping this in esi) and dropped the initial name=0 before the loop;
// guided_search --force on blk 57 no gain.
// WIP: 64 instructions differ (blk 57; was blk 65; permute: cleaned pad1). Left: register/scheduling differences.
// cleaned-types wave 2026-12-20: logic fix, the arm test is `*Name_4CE680() == 0` (an empty scenario
// name; the original reads the first byte, `cmp cl,bl`), blk 57 -> 56; `name = 0` at the top is in the
// original too (`mov [esp+0x10],ebx` before the first call) and is kept although it scores 62: it
// brings the zero constant into a register early like the original (ours ebp, the original ebx for
// the whole body with f in edi + its spill slot, i in ebp pushed late; ralog: our #0 web is split,
// prio -13, f -12, i -4). guided_search on it: no gain.
// wave 3 2026-12-21: MATCH with the shape of the matched sibling 0x519B40: t/j/i declared at function
// scope, W519B40() for the world, `if (!t) continue;` (the plain `else` fopen arm needs no alias).
MATCH_FUNC(0x51A120)
int TRIBE_Screen_Sed::DumpTriggers_51A120()
{
    void* f;
    char* name = 0;
    TSedTrig* t;
    int j;
    int i;
    char text[256];
    if (g_game_6645c4->Get9B4_421850() != 1)
        return 0;
    if (!W519B40()->trig_298)
        return 0;
    if (*world_eb4->scn_6c->Name_4CE680() == 0)
    {
        f = sub_5FCE01("trigger_info.txt", "w");
        if (!f)
            return 0;
    }
    else
    {
        f = sub_5FCE01("trigger_info.txt", "w");
        if (!f)
            return 0;
    }
    for (i = 0; i < W519B40()->trig_298->Count_5C05A0(); i++)
    {
        t = (TSedTrig*)W519B40()->trig_298->Get_5C06B0(i);
        if (!t)
            continue;
        text[0] = 0;
        name = 0;
        t->Name_5BFBB0(&name);
        if (name)
            ((Sprintf51A120)sub_5FCE14)(text, "\n\ntrigger #%d  trigger name :%s\n", i, name);
        else
            ((Sprintf51A120b)sub_5FCE14)(text, " unknown trigger \n");
        ((Fprintf51A120)sub_5FD58E)(f, text);
        for (j = 0; j < t->Count_460650(); j++)
            t->Cond_5BF6B0(j);
        for (j = 0; j < t->Effs_5BF820(); j++)
            t->Eff_5BF970(j);
    }
    sub_5FCD00(f);
    return 1;
}
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)

#define SEDCTL(p) ((TSedCtl*)(p))
#define SEDGAME ((TRIBE_Game*)g_game_6645c4)
#define SEDPL ((TSedPlayer*)g_game_6645c4->CurrentPlayer_41F840())
#define SED_ESCAPE()                                                     \
        out[0] = 0;                                                      \
        len = strlen(buf);                                               \
        for (j = 0, o = 0; j < len && o < 0x401; j++)                    \
        {                                                                \
            char* s = &buf[j];                                           \
            if (sub_5FF7F0(s, "\n", 1))                                  \
            {                                                            \
                sub_5FED10(out, s, 1);                                   \
                o++;                                                     \
            }                                                            \
            if (!sub_5FF7F0(s, "\"", 1) && o < 0x400)                    \
            {                                                            \
                sub_5FED10(out, "\"", 1);                                \
                o++;                                                     \
            }                                                            \
            if (!sub_5FF7F0(s, "\n", 1) && o < 0x3ff)                    \
            {                                                            \
                sub_5FED10(out, "\\", 1);                                \
                sub_5FED10(out, "n", 1);                                 \
                o += 2;                                                  \
            }                                                            \
        }
#pragma function(strcmp)
#pragma function(strcpy)
#pragma intrinsic(strcmp, strlen, strcat)
// WIP: 99 instructions differ (was 115; permute: negated/swap Wallace_scn1 strcmp arms, reordered out/text declarations; formatted pads). Left: register/scheduling differences.
// WIP: 99 instructions differ (was 101; permute: added dead pad locals pad4/pad5/pad6 and pad1 kept for gain; restored neutral comm swap *name==0 and decl reorder buf2/id). Left: register/scheduling differences.
// guided search 2026-12-17: blk 102 -> 90 via L9281 goto fail_1 -> `return 0;`
// wave 3 2026-12-21 (blk 90 -> 4): the trigger part reads the world through 0x519B40's inline
// W519B40() accessor (the scratch round-robin of (2) falls into step). Left: the Wallace_scn1 arm is
// laid out after the chain (orig: `jne; mov ebx,0xabe0; jmp` first); the natural if/else-if chain
// with SymPad re-scanned is 11, `else return 0` 8. SymPad 0..48 re-scanned: 5 is in the best run.
// wave 4 2026-12-21 (blk 4 -> 4): the three dead `int padN = 0;` locals in the strcmp arm removed (SymPad
// 7 -> 5 keeps blk 4). With the Wallace_scn1 arm first (natural chain 11, `goto found` 11) both
// `return 0` epilogues become one `je` target at the end instead of the original's inline copies;
// the chain's else-arm shape keeps them inline but lays the abe0 arm last. Return/goto spellings of
// the three exits (12 combinations): no change.
// wave 6 2026-12-21: the natural chain (abe0 arm first) with all 2^3 return/goto spellings of the three
// exits and SymPad +0..23 extra enumerators: best 11 (the two inline `return 0` epilogues merge).
enum { kSymPad51A2E0_0, kSymPad51A2E0_1, kSymPad51A2E0_2, kSymPad51A2E0_3, kSymPad51A2E0_4, kSymPad51A2E0_5, kSymPad51A2E0_6, kSymPad51A2E0_7, kSymPad51A2E0_8, kSymPad51A2E0_9, kSymPad51A2E0_10, kSymPad51A2E0_11, kSymPad51A2E0_12, kSymPad51A2E0_13, kSymPad51A2E0_14, kSymPad51A2E0_15, kSymPad51A2E0_16, kSymPad51A2E0_17, kSymPad51A2E0_18, kSymPad51A2E0_19, kSymPad51A2E0_20, kSymPad51A2E0_21, kSymPad51A2E0_22, kSymPad51A2E0_23, kSymPad51A2E0_24, kSymPad51A2E0_25, kSymPad51A2E0_26, kSymPad51A2E0_27, kSymPad51A2E0_28, kSymPad51A2E0_29, kSymPad51A2E0_30, kSymPad51A2E0_31, kSymPad51A2E0_32, kSymPad51A2E0_33, kSymPad51A2E0_34, kSymPad51A2E0_35, kSymPad51A2E0_36, kSymPad51A2E0_37, kSymPad51A2E0_38, kSymPad51A2E0_39, kSymPad51A2E0_40, kSymPad51A2E0_41, kSymPad51A2E0_42, kSymPad51A2E0_43, kSymPad51A2E0_44, kSymPad51A2E0_45 };   // keeps 0x51A2E0 at its best C1 symbol numbering (structure pass 4: 46 after globals.hpp entered the TU, runs 3, 11-12, 24, 27, 45-47, 56; wave 6 2026-12-21: 10 after 0x50A8A0's `v5` local; 91 instructions; wave 5 2026-12-21: 11 (also 19) after 0x511830's index loop and 0x50A8A0's two accessors; wave 4 2026-12-21: 5 (also 0, 14, 16, 17) without the pad1..pad3 locals; wave 3 2026-12-21: 7 (also 6, 13, 14, 18, 21, 22) after W5064B0(), 8 after W50A8A0(), before that 5 (also 4, 11, 12, 14, 15, 20, 23, 25, 32, 36, 37, 40) after 0x51A120's function-scope t/j/i; wave 2 2026-12-21: 21 after the named call results of 0x518C20/0x507F10 added ten names, also 2/3/9/10/12/13/18/23/30) after the type-cleanup header edits (batch 9: 25, 26, 29, 30 give 91; batch 7: 20, 24, 25 or 32 enumerators give 91; batch 4: 9/10 or 26..29; docs/type_consolidation.md)
WIP_FUNC(0x51A2E0)
int TRIBE_Screen_Sed::ExportStrings_51A2E0()
{
    char out[1025];
    char* text = 0;
    char buf[1025];
    char buf2[1025];
    int id;
    void* f;
    int i;
    int n;
    int len;
    int j;
    int o;
    int num;
    int t;
    int e;
    int printed;
    TSedTrig* trig;
    TSedTrig* eff;
    char* name = world_eb4->scn_6c->Name_4CE680();
    if (*name == 0)
        return 0;
    if (strcmp(name, "Wallace_scn1.scn")) {
        if (!strcmp(name, "Wallace_scn2.scn"))
        id = 0xac44;
    else if (!strcmp(name, "Wallace_scn3.scn"))
        id = 0xaca8;
    else if (!strcmp(name, "Wallace_scn4.scn"))
        id = 0xad0c;
    else if (!strcmp(name, "Wallace_scn5.scn"))
        id = 0xad70;
    else if (!strcmp(name, "Wallace_scn6.scn"))
        id = 0xadd4;
    else if (!strcmp(name, "Wallace_scn7.scn"))
        id = 0xae38;
    else if (!strcmp(name, "Joan_scn1.scn"))
        id = 0xae9c;
    else if (!strcmp(name, "Joan_scn2.scn"))
        id = 0xaf00;
    else if (!strcmp(name, "Joan_scn3.scn"))
        id = 0xaf64;
    else if (!strcmp(name, "Joan_scn4.scn"))
        id = 0xafc8;
    else if (!strcmp(name, "Joan_scn5.scn"))
        id = 0xb02c;
    else if (!strcmp(name, "Joan_scn6.scn"))
        id = 0xb090;
    else if (!strcmp(name, "Barbarossa_scn1.scn"))
        id = 0xb0f4;
    else if (!strcmp(name, "Barbarossa_scn2.scn"))
        id = 0xb158;
    else if (!strcmp(name, "Barbarossa_scn3.scn"))
        id = 0xb1bc;
    else if (!strcmp(name, "Barbarossa_scn4.scn"))
        id = 0xb220;
    else if (!strcmp(name, "Barbarossa_scn5.scn"))
        id = 0xb284;
    else if (!strcmp(name, "Barbarossa_scn6.scn"))
        id = 0xb2e8;
    else if (!strcmp(name, "Saladin_scn1.scn"))
        id = 0xb34c;
    else if (!strcmp(name, "Saladin_scn2.scn"))
        id = 0xb3b0;
    else if (!strcmp(name, "Saladin_scn3.scn"))
        id = 0xb414;
    else if (!strcmp(name, "Saladin_scn4.scn"))
        id = 0xb478;
    else if (!strcmp(name, "Saladin_scn5.scn"))
        id = 0xb4dc;
    else if (!strcmp(name, "Saladin_scn6.scn"))
        id = 0xb540;
    else if (!strcmp(name, "Mongols_scn1.scn"))
        id = 0xb5a4;
    else if (!strcmp(name, "Mongols_scn2.scn"))
        id = 0xb608;
    else if (!strcmp(name, "Mongols_scn3.scn"))
        id = 0xb66c;
    else if (!strcmp(name, "Mongols_scn4.scn"))
        id = 0xb6d0;
    else if (!strcmp(name, "Mongols_scn5.scn"))
        id = 0xb734;
    else if (!strcmp(name, "Mongols_scn6.scn"))
        id = 0xb798;
    else
        goto fail_2;
    } else
        id = 0xabe0;
    buf[0] = 0;
    out[0] = 0;
    sub_5FCE14(buf, "ScnStrTbl.txt");
    if (*name)
    {
        char* dot = sub_5FEE50(name, '.');
        if (dot)
        {
            buf[0] = 0;
            sub_5FCB40(buf, name, dot - name + 1);
            sub_5FED10(buf, "txt", 3);
            ((Sprintf51A2E0)sub_5FCE14)(out, "StrTbl_%s", buf);
        }
    }
    f = sub_5FCE01(out, "wb");
    if (!f)
        goto fail_3;
    ((Fprintf51A2E0a)sub_5FD58E)(f, "   ////////////////////////////////////////// \n");
    ((Fprintf51A2E0b)sub_5FD58E)(f, "   //  scenario name: %s \n", name);
    ((Fprintf51A2E0b)sub_5FD58E)(f, "   ////////////////////////////////////////// \n", name);
    ((Fprintf51A2E0a)sub_5FD58E)(f, "   //player names\n");
    n = SEDCTL(drop_down_panel_a2c)->M_4B29F0() + 1;
    for (i = 0; i < n; i++)
    {
        buf[0] = 0;
        buf2[0] = 0;
        sub_5FCB40(buf2, world_eb4->scn_6c->Name_4CED60(i), 0x400);
        world_eb4->scn_6c->SetVal_4CE5F0(i, id);
        sub_5FCB40(buf, world_eb4->scn_6c->Name_4CED60(i), 0x400);
        ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d \"%s\" \n", id, buf);
        id++;
    }
    buf[0] = 0;
    if (world_eb4->scn_6c->Text_4CFA00(0))
        sub_5FCB40(buf, world_eb4->scn_6c->Text_4CFA00(0), 0x400);
    if (sub_5FF7F0(buf, g_662be0, 0x400))
    {
        SED_ESCAPE()
        strcat(out, g_662be0);
        ((Fprintf51A2E0a)sub_5FD58E)(f, "   //scenario instructions \n");
        world_eb4->scn_6c->Set_4CF870(id, 0);
        ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d \"%s\" \n", id, out);
        id++;
    }
    buf[0] = 0;
    if (world_eb4->scn_6c->Text_4CFA00(1))
        sub_5FCB40(buf, world_eb4->scn_6c->Text_4CFA00(1), 0x400);
    if (sub_5FF7F0(buf, g_662be0, 0x400))
    {
        ((Fprintf51A2E0a)sub_5FD58E)(f, "   //scenario hints\n");
        world_eb4->scn_6c->Set_4CF870(id, 1);
        SED_ESCAPE()
        strcat(out, g_662be0);
        ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d \"%s\" \n", id, out);
        id++;
    }
    buf[0] = 0;
    if (world_eb4->scn_6c->Text_4CFA00(2))
        sub_5FCB40(buf, world_eb4->scn_6c->Text_4CFA00(2), 0x400);
    if (sub_5FF7F0(buf, g_662be0, 0x400))
    {
        ((Fprintf51A2E0a)sub_5FD58E)(f, "   //scenario victory\n");
        world_eb4->scn_6c->Set_4CF870(id, 2);
        SED_ESCAPE()
        strcat(out, g_662be0);
        ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d \"%s\" \n", id, out);
        id++;
    }
    buf[0] = 0;
    if (world_eb4->scn_6c->Text_4CFA00(3))
        sub_5FCB40(buf, world_eb4->scn_6c->Text_4CFA00(3), 0x400);
    if (sub_5FF7F0(buf, g_662be0, 0x400))
    {
        ((Fprintf51A2E0a)sub_5FD58E)(f, "   //scenario loss\n");
        world_eb4->scn_6c->Set_4CF870(id, 3);
        SED_ESCAPE()
        strcat(out, g_662be0);
        ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d \"%s\" \n", id, out);
        id++;
    }
    buf[0] = 0;
    if (world_eb4->scn_6c->Text_4CFA00(4))
        sub_5FCB40(buf, world_eb4->scn_6c->Text_4CFA00(4), 0x400);
    if (sub_5FF7F0(buf, g_662be0, 0x400))
    {
        ((Fprintf51A2E0a)sub_5FD58E)(f, "   //scenario history\n");
        world_eb4->scn_6c->Set_4CF870(id, 4);
        SED_ESCAPE()
        strcat(out, g_662be0);
        ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d \"%s\" \n", id, out);
        id++;
    }
    ((Fprintf51A2E0a)sub_5FD58E)(f, "   /////////////////////////////////////////////  \n");
    ((Fprintf51A2E0a)sub_5FD58E)(f, "   //scenario trigger text\n");
    ((Fprintf51A2E0a)sub_5FD58E)(f, "   /////////////////////////////////////////////  \n");
    if (W519B40()->trig_298)
    {
        int pad4 = 0;
        int pad5 = 0;
        int pad6 = 0;
        for (t = 0; t < W519B40()->trig_298->Count_5C05A0(); t++)
        {
            trig = W519B40()->trig_298->Get_5C06B0(t);
            if (trig)
            {
                if (trig->State_5BFBC0() == 1)
                {
                    ((Fprintf51A2E0d)sub_5FD58E)(f, "   //Trigger%d Description \n", t);
                    text = 0;
                    buf[0] = 0;
                    num = -1;
                    trig->Desc_5BFBD0(&text, &num);
                    sub_5FCB40(buf, text, 0x400);
                    trig->SetDesc_5BFB30(buf, id);
                    SED_ESCAPE()
                    strcat(out, g_662be0);
                    ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d   \"%s\" \n", id, out);
                    id++;
                }
                printed = 0;
                for (e = 0; e < trig->Effs_5BF820(); e++)
                {
                    eff = trig->Eff_5BF970(e);
                    if (eff)
                    {
                        if (eff->Get_48F970() == 3 || eff->Get_48F970() == 0x14)
                        {
                            if (!printed)
                            {
                                ((Fprintf51A2E0d)sub_5FD58E)(f, "   //Trigger%d Effect Text \n", t);
                                printed = 1;
                            }
                            text = 0;
                            buf[0] = 0;
                            num = -1;
                            eff->Text_5BEBB0(&text, &num);
                            sub_5FCB40(buf, text, 0x400);
                            eff->SetText_5BE9B0(buf, id);
                            SED_ESCAPE()
                            strcat(out, g_662be0);
                            ((Fprintf51A2E0c)sub_5FD58E)(f, "   %d   \"%s\" \n", id, out);
                            id++;
                        }
                    }
                }
            }
        }
    }
    if (player_sel_8f8 >= 1 && player_sel_8f8 <= 8)
        i = player_sel_8f8;
    else
        i = 1;
    i--;
    buf[0] = 0;
    sub_5FCB40(buf, world_eb4->scn_6c->Name_4CED60(i), 0x400);
    SEDCTL(panel_a74)->Set_4B3160(buf);
    panel_a74->SetRedraw_20(2);
    n = world_eb4->scn_6c->Val_4CED70(i);
    buf2[0] = 0;
    if (n < 0)
        sub_5FCE14(buf2, g_662be0);
    else
        sub_5FCE14(buf2, "%d", n);
    SEDCTL(panel_a98)->Set_4B3160(buf2);
    panel_a98->SetRedraw_20(2);
    SEDCTL(panel_bc0)->Set_4B3160(world_eb4->scn_6c->Text_4CFA00(field_bf4));
    panel_bc0->SetRedraw_20(2);
    n = world_eb4->scn_6c->Val_4CFA60(field_bf4);
    buf2[0] = 0;
    if (n < 0)
        sub_5FCE14(buf2, g_662be0);
    else
        sub_5FCE14(buf2, "%d", n);
    SEDCTL(panel_bf0)->Set_4B3160(buf2);
    panel_bf0->SetRedraw_20(2);
    sub_5FCD00(f);
    return 1;
fail_1: fail_2: fail_3:
    return 0;
}
#pragma function(strcmp, strlen, strcat)
#undef SEDCTL
#undef SEDGAME
#undef SEDPL
#undef SED_ESCAPE
#pragma intrinsic(strcat)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
