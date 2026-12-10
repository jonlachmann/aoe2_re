#include "C_scr_sed.hpp"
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
class T516Entry { public: char M_5BFC40(); };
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
struct TSedObjList { void* Find_49AA90(int id); char pad_00[4]; C_vt627094** items_4; int count_8; };
// Unit picked on the editor map (+0x7EC/+0x80C/+0x814 slots, player +0x1A4/+0x1A8).
struct TSedObj { int pad_0; int id_4; char pad_08[0x38 - 8]; float x_38; float y_3c; };
class TSedAc { public: void Reset_4AF020(); char pad_00[4]; };
struct T516Rec { int id_0; int owner_4; char pad_08[0x14 - 8]; };
struct T516RecList { int count_0; char pad_04[0xc - 4]; T516Rec* recs_c; };
#include "engine-late/T5E5CF0Map.hpp"
struct TSedAttrs { char pad_00[0x18]; float age_18; };
class T514Tech { public: void Reset_59049C(); };
// Player object (ui/C_vt622368.hpp; also what 0x41F840 returns).
class T5E5CF0Player {
public:
    void Research_59FB00(int tech);
    void Set_4ACA10(unsigned short x, unsigned short y);
    void SetPos_4ACA30(float x, float y, int force);
    void SetTab_4ACB40(unsigned char i);
    void M_4AD530();
    void M_4AD680(TSedObj* o, int a);
    void M_4AD800();
    void M_4AD860(TSedObj* o);
    void M_4AE910();
    char pad_00[0x70]; int count_70; T516Unit** units_74; TSedObjList* objs_78;
    char pad_7c[0x9c - 0x7c]; int id_9c; char pad_a0;
    unsigned char style_a1; char pad_a2[0xa8 - 0xa2]; TSedAttrs* attrs_a8;
    TSedAc sub_ac; char pad_b0[0x155 - 0xb0]; unsigned char civ_155;
    char pad_156[0x168 - 0x156]; float x_168; float y_16c;
    char pad_170[0x1a4 - 0x170]; TSedObj* sel_1a4; TSedObj* sels_1a8[41]; int sel_count_24c;
    char pad_250[0x102c - 0x250]; T514Tech* tech_102c;
};
#include "sim/S5BFCC0.hpp"   // S5C05A0 / S5C06B0 / S5BFBB0 (trigger system views)

class Td507160 {
public:
    void Other_507160();
};
MATCH_FUNC(0x5061F0)
C_scr_sed* C_scr_sed::D_5061F0(int flags)
{
    ((Td507160*)this)->Other_507160();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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
MATCH_FUNC(0x506210)
void C_scr_sed::M_506210()
{
    ((T506210Map*)field_908)->SetWorld_5D4000(field_eb4);
    ((T506210Map*)field_908)->SetPlayer_5D40C0(g_6645c4->M_41F840());
    ((T506210Mini*)field_90c)->SetWorld_443D90(field_eb4);
    ((T506210Mini*)field_90c)->SetPlayer_4441C0(g_6645c4->M_41F840());
}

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
    void Set_4CF740(char* text, int i);
    void Set_4CF870(int v, int i);
    char* Text_4CFA00(int i);
    int Val_4CFA60(int i);
    void M_5C1590(int a);
    void M_5C1810(int a, int b);
    void M_5C1830(int player, int age);
    void M_5C1C30(int a);         // 0x5C1C30 refresh before saving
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
    void Gen_47C210(T5E5CF0Player* p, T514World* w, int type, int cw, int ch);
    void SetArea_47F3F0(int x0, int y0, int x1, int y1);
    char GetSize_47F770(int* w, int* h);
    void M_47F7A0(int dir);
    void M_47F9F0(int dir);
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
    void SetName_5BE9F0(char* name, int n);
    void ClearUnits_5BEA30();
    void AddUnit_5BEA60(int id);
    int Effs_5BF820();             // 0x5BF820 effect count
};
class TSedTrigList { public: TSedTrig* Get_5C06B0(int i); void Del_5C06D0(int i); int Count_5C05A0(); };
struct T514World { char pad_00[0x34]; TSedMap* map_34; char pad_38[0x48 - 0x38]; short player_count_48; char pad_4a[2]; class T5E5CF0Player** players_4c; short entry_count_50; char pad_52[0x6c - 0x52]; T514Scn* scn_6c;
                   char pad_70[0x298 - 0x70]; TSedTrigList* trig_298; };
// 0x506270 — fetch display string `id` into `dst` (`len` bytes); forwards to
// the panel string lookup 0x4A2140 (thiscall, this passes through).
MATCH_FUNC(0x506270)
void C_scr_sed::M_506270(char* dst, int id, int len)
{
    Hook_4A2140(id, dst, len);
}

// Control helpers used by 0x50E2C0 (bodies elsewhere): radio grouping and
// state text of buttons (0x4AF400/0x4AF720), bulk int setter (0x48A850),
// panel mode (0x4A1E50), text panel colours (0x4BB9E0), and the
// panel_ez text creator 0x4A4570 (returns the slot +0x128 result).
#include "ui/C_cluster_4AF360.hpp"
class S4AF720 { public: int M_4AF720(short state, int text); };          // ui/C_pnl_pic.cpp
#include "ui/C_mouseptr.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/C_pnl_txt.hpp"
class S4A4570 {
public:
    int M_4A4570(C_vt621F6C* parent, void* out, int text, int x, int y, int w,
                 int h, int font, int a9, int a10, int a11);
};
// 0x970-byte panel built from the unit button shapes (vtable 0x626E04,
// ctor 0x523A40 over the 0x5A7420 base).
class T523A40Panel : public C_vt621F6C {
public:
    T523A40Panel(TField20Obj* area, C_vt621F6C* parent, int c0, int c1, int c2,
                 T51E7F0Entry* shape, T51E7F0Entry** icons, int a8);
    void Set_523AD0(T516Unit* unit, T5E5CF0Player* p);
    char pad_f8[0x970 - 0xf8];
};

// 0x506290..0x507100 — control factories: create one control on `parent`
// into *out through the panel_ez creators, set it up (mode 1, hidden);
// 0 on failure.
class T506290Ez {
public:
    int M_4A4570(C_vt621F6C* parent, void* out, int text, int x, int y, int w,
                 int h, int font, int a9, int a10, int a11);
    int M_4A4830(C_vt621F6C* parent, void* out, const char* text, int x, int y,
                 int w, int h, int font, int a9, int a10, int a11);
    int M_4A4CE0(C_vt621F6C* parent, void* out, const char* text, int max,
                 int a5, int x, int y, int w, int h, int font, int a11,
                 int a12, int a13);
    int M_4A5230(C_vt621F6C* parent, void* out, int x, int y, int w, int h,
                 int font);
    int M_4A55F0(void* scroll, C_vt621F6C* list, int a3);
    int CreateButton_4A3DE0(C_vt621F6C* parent, void* out, const char* text,
                            int text2, int x, int y, int w, int h, int style,
                            int font, int id);
};
class T506290Ctl : public C_vt621F6C {
public:
    void M_4A1E50(int a1, short a2);
    void M_4AF510(int a1, int text2);
    void M_4AF930(int n, int c0, int c1, int c2, int c3, int c4, int c5);
    void M_4BD5E0();
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x506290)
int C_scr_sed::M_506290(C_vt621F6C* parent, void* out, int text, int a4)
{
    char buf[0x78];
    Hook_4A2140(text, buf, 0x78);
    return M_5062E0(parent, out, buf, 0, 0, 0);
}
#endif

MATCH_FUNC(0x5062E0)
int C_scr_sed::M_5062E0(C_vt621F6C* parent, void* out, const char* text,
                         int a4, int a5, int a6)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->CreateButton_4A3DE0(parent, out, text, a4, 0, 0, 0, 0, 0xa, 1, 0))
        return 0;
    if (a5)
        (*o)->M_4AF510(2, a5);
    if (a6)
        (*o)->M_4AF510(3, a6);
    (*o)->M_4A1E50(1, 0);
    (*o)->slot_05(0);
    if (field_320)
        (*o)->M_4AF930(3, field_328[0], field_328[1], field_328[2],
                       field_328[3], field_328[4], field_328[5]);
    return 1;
}

MATCH_FUNC(0x5063B0)
int C_scr_sed::M_5063B0(C_vt621F6C* parent, void* out, int text)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A4570(parent, out, text, 0, 0, 0, 0, 0xa, 0, 0, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->slot_05(0);
    return 1;
}

MATCH_FUNC(0x506400)
int C_scr_sed::M_506400(C_vt621F6C* parent, void* out, const char* text)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A4830(parent, out, text, 0, 0, 0, 0, 0xa, 0, 0, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->slot_05(0);
    return 1;
}

MATCH_FUNC(0x506450)
int C_scr_sed::M_506450(C_vt621F6C* parent, void* out, const char* text,
                         int max, int a5, int a6, int a7)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A4CE0(parent, out, text, max, a5, 0, 0, 0, 0, 0xa, a6, a7, 1))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->slot_05(0);
    return 1;
}

// 0x507100 — list factory: create the list, hide and clear it, attach the
// scroll bar (0x4A55F0, 0x14).
MATCH_FUNC(0x507100)
int C_scr_sed::M_507100(C_vt621F6C* parent, void* out, void* scroll)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T506290Ez*)this)->M_4A5230(parent, out, 0, 0, 0, 0, 0xa))
        return 0;
    (*o)->slot_05(0);
    (*o)->M_4BD5E0();
    return ((T506290Ez*)this)->M_4A55F0(scroll, *o, 0x14) != 0;
}

// Control view used by slot_49: the panel_ez control methods the editor
// calls on its buttons, labels, edit boxes, drop-downs and lists.
class TSedCtl : public C_vt621F6C {
public:
    virtual void SetState_F4(int v);          // +0xF4 (pnl_btn)
    virtual void SetTextId_F8(int id);        // +0xF8 (label)
    virtual void SetText_FC(char* t, int a);  // +0xFC (text)
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69(); virtual void s70();
    virtual char* Text_11C(int i);            // +0x11C (list)
    char* Get_4A2060();
    void M_5D40F0(int x0, int y0, int x1, int y1);
    int GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int sort);
    void M_4A1DD0(int a);
    void M_4A21B0(int id, int a);
    void M_4AF720(short state, int id);
    void M_4AF870();
    void M_4AF980(int disabled);
    int Get_4AF9F0();
    int Type_4AFA00();
    void M_4B0E70();
    int M_4B2710();
    void M_4B2810(int v);
    int M_4B29F0();
    char* M_4B2A50();
    int M_4B2A90();
    int M_4B2AB0(int a);
    void Set_4B3160(char* t);
    char* Get_4B32E0();
    void M_4B67D0(int a);
    int M_4B67E0();
    int M_4BCE40();
    int M_4BCE60();
    void M_4BCEB0(short v);
    void Add_4BCF90(char* t, int v, int a);
    void M_4BD310(int a);
    int M_4BD3E0();
    int M_4BD5A0();
    int M_4BD5B0(int i);
    void Clear_4BD5E0();
};
#define SEDCTL(p) ((TSedCtl*)(p))
// Game object fields read here (app/C_vt61DF78.hpp pads).
struct TSedGame { char pad_00[0x48]; int field_48; int pad_4c; int field_50; char pad_54[0x42e - 0x54]; short field_42e; };
#define SEDGAME ((TSedGame*)g_6645c4)
#define SEDPL ((T5E5CF0Player*)g_6645c4->M_41F840())
class T51BB40Dlg { public: T51BB40Dlg(); char pad_00[0x800]; };   // "Scenario Editor Open" (ctor 0x51BB40)
extern unsigned char g_664544;
extern "C" int __cdecl sub_5FD067(const char* s);                // atoi
extern "C" char* __cdecl sub_6087FE(int v, char* buf, int radix); // _itoa
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const void* rect, int erase);
extern int __cdecl sub_5FCA45();                                  // rand
#endif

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
MATCH_FUNC(0x509000)
void C_scr_sed::M_509000()
{
    int t = g_6645c4->field_424;
    if (t != -1)
    {
        T509000Obj* o = ((T509000Player*)field_eb4->players_4c[field_8f8])->objs_74[t];
        if (o && o->type_4 == 0x50 && o->id_16 == 0x1b)
        {
            g_6645c4->slot_004(0x15, 0);
            return;
        }
    }
    g_6645c4->slot_004(8, g_6645c4->field_1E0);
}

// 0x509060 — switch the map-generation mode (1..3): hide the old mode's
// controls, show the new one's (when `show`), mark its button, redraw.
MATCH_FUNC(0x509060)
void C_scr_sed::M_509060(int mode, int show)
{
    for (int pass = 0; pass < 2; pass++)
    {
        int m;
        int on;
        if (pass == 0)
        {
            m = field_8dc;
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
            field_96c->slot_05(on);
            field_970->slot_05(on);
            field_974->slot_05(on);
            field_978->slot_05(on);
            field_97c->slot_05(on);
            field_980->slot_05(on);
            if (on)
                field_914->SetCurrChild_4A1DD0(field_980);
            break;
        case 2:
            field_96c->slot_05(on);
            field_970->slot_05(on);
            field_974->slot_05(on);
            field_978->slot_05(on);
            field_984->slot_05(on);
            field_988->slot_05(on);
            break;
        case 1:
            field_96c->slot_05(on);
            field_970->slot_05(on);
            field_964->slot_05(on);
            field_968->slot_05(on);
            break;
        }
    }
    field_8dc = mode;
    field_948[mode - 1]->M_4AF870();
    field_914->slot_08(1);
}

// 0x5091B0 — switch the "units" tab sub-mode (3..5): hide the old mode's
// controls, show the new one's (when `show`), mark its button, redraw.
MATCH_FUNC(0x5091B0)
void C_scr_sed::M_5091B0(int mode, int show)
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
                (&field_b48)[i]->slot_05(on);
            for (i = 0; i < 2; i++)
            {
                field_b54[i]->slot_05(on);
                (&field_b68)[i]->slot_05(on);
            }
            field_90c->slot_05(on);
            field_b60->slot_05(on);
            field_b70->slot_05(on);
            field_b74->slot_05(on);
            field_b7c->slot_05(on);
            field_b80->slot_05(on);
            field_b84->slot_05(on);
            if (on == 1)
                field_914->SetCurrChild_4A1DD0(field_b80);
            break;
        case 4:
            field_bb8->slot_05(on);
            field_bbc->slot_05(on);
            break;
        case 3:
            field_bb0->slot_05(on);
            field_bb4->slot_05(on);
            break;
        }
    }
    field_8e0 = mode;
    field_b9c[mode - 1]->M_4AF870();
    field_908->slot_08(2);
    field_914->slot_08(1);
}

// 0x509320 — brush size button i (1..5): mark it and set the game's brush
// size 1/3/5/7/9 (2 otherwise).
MATCH_FUNC(0x509320)
void C_scr_sed::M_509320(int i)
{
    if (i)
    {
        field_8e4 = i;
        field_998[i - 1]->M_4AF870();
        int sz;
        switch (field_8e4)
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
        g_6645c4->field_42E = sz;
    }
}

// 0x509930 — select terrain v: store it in the game (+0x42A) and select its
// line in the +0x9F0 list.
MATCH_FUNC(0x509930)
void C_scr_sed::M_509930(short v)
{
    g_6645c4->field_42A = v;
    field_9f0->Hook_4B60B0(1, field_9f0->M_4BD400(v), 1);
}

// 0x509970 — select elevation line v: store it in the game (+0x42C), select
// it in the +0x9F0 list.
MATCH_FUNC(0x509970)
void C_scr_sed::M_509970(int v)
{
    g_6645c4->field_42C = v;
    field_9f0->Hook_4B60B0(1, v, 1);
}

// 0x509F50 — forward (player, v) to the scenario's 0x4CE590 setter.
class T509F50Scn {
public:
    void M_4CE590(int player, int v);
};
MATCH_FUNC(0x509F50)
void C_scr_sed::M_509F50(short player, int v)
{
    ((T509F50Scn*)field_eb4->scn_6c)->M_4CE590(player, v);
}

// 0x509F70 — switch the edited player: keep the view position (+0x168..)
// of the old current player, make `player` current (game slot +0x14), give
// it that view, point the map views at it, select it in +0xAA4 and rebuild
// the unit list.
class T509F70Game {
public:
    virtual void s00(); virtual void s04(); virtual void s08();
    virtual void s0c(); virtual void s10();
    virtual void SetPlayer_14(int player);
};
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
MATCH_FUNC(0x509F70)
void C_scr_sed::M_509F70(int player)
{
    T509F70Player* p = (T509F70Player*)g_6645c4->M_41F840();
    float x = p->x_168;
    float y = p->y_16c;
    short a = p->a_170;
    short b = p->b_172;
    ((T509F70Game*)g_6645c4)->SetPlayer_14(player);
    field_8f8 = player;
    T509F70Player* np = (T509F70Player*)g_6645c4->M_41F840();
    np->SetPos_4ACA30(x, y, 0);
    np->Set_4ACA10(a, b);
    ((T506210Map*)field_908)->SetPlayer_5D40C0((T41F840Player*)np);
    ((T506210Mini*)field_90c)->SetPlayer_4441C0((T41F840Player*)np);
    field_aa4->M_4B2730((short)player);
    field_ad0->M_4BD5E0();
    if (field_ad8)
    {
        sub_5F90B0(field_ad8);
        field_ad8 = 0;
    }
    if (np)
        M_5152D0();
}

// 0x50A060 — pick unit record `sel` of the +0xAD8 table as the brush unit
// (game +0x424) with a random frame (+0x426) of its master's frame count;
// -1 clears it. Selects the line in +0xAD0.
// WIP: record load SIB order [esi+eax] (ours [eax+esi]); the master pointer
// stays in ecx with a `mov edx,ecx` copy and +0x60 is compared in memory
// (ours loads it into di once); rand()*n operand order. Tried (sel + tbl),
// n * rand(), re-reading u->master_18.
struct T50A060Master {
    char pad_00[0x5e];
    short frames_5e;              // +0x5E
    short frames_60;              // +0x60
    char pad_62[0x70 - 0x62];
    unsigned char flags_70;       // +0x70
};
struct T50A060Unit { char pad_00[0x18]; T50A060Master* master_18; };
struct T50A060Player { char pad_00[0x70]; int count_70; T50A060Unit** units_74; };
struct T50A060World {
    char pad_00[0x4c];
    T50A060Player** players_4c;   // +0x4C
    char pad_50[0x94 - 0x50];
    short cur_94;                 // +0x94
};
#ifndef MATCHED_NATIVE
WIP_FUNC(0x50A060)
void C_scr_sed::M_50A060(short sel)
{
    if (sel == -1)
    {
        C_vt62C1E0* g = g_6645c4;
        g->field_424 = sel;
        g->field_428 = 0;
        g->field_426 = 0;
    }
    else
    {
        short v = 0;
        short id = (sel + field_ad8)->id_64;
        if (id >= 0)
        {
            T50A060World* w = (T50A060World*)field_eb4;
            T50A060Player* p = w->players_4c[w->cur_94];
            if (id < p->count_70)
            {
                T50A060Unit* u = p->units_74[id];
                if (u && u->master_18 && (u->master_18->flags_70 & 4))
                {
                    T50A060Master* m = u->master_18;
                    short n;
                    if (m->frames_60 == 1)
                    {
                        n = m->frames_5e;
                        v = n * sub_5FCA45() / 0x7fff;
                        if (v >= n)
                            v = n - 1;
                    }
                    else
                    {
                        n = m->frames_60;
                        v = n * sub_5FCA45() / 0x7fff;
                        if (v >= n)
                            v = n - 1;
                    }
                }
            }
        }
        C_vt62C1E0* g = g_6645c4;
        g->field_428 = 0;
        g->field_424 = (sel + field_ad8)->id_64;
        g->field_426 = v;
    }
    field_ad0->Hook_4B60B0(1, sel, 1);
}
#endif

extern unsigned (__cdecl *g_61C3C8)();   // timeGetTime
// 0x50A190 — show/hide the +0xBC0 edit box, redraw the editor panel.
MATCH_FUNC(0x50A190)
void C_scr_sed::M_50A190(int a1, int on)
{
    field_bc0->slot_05(on);
    field_914->slot_08(1);
}

// 0x50A1C0 — slot +0x50 (resize): base resize, re-layout (0x511830), base
// resize again.
MATCH_FUNC(0x50A1C0)
int C_scr_sed::Resize_50A1C0(int w, int h)
{
    Resize_4A11F0(w, h);
    Layout_511830();
    Resize_4A11F0(w, h);
    return 0;
}

// 0x50A1F0 — slot +0x4C (tick): in the editor (mode 7) follow the current
// player's +0x1A4 object, periodically redraw +0x908/+0x90C; base tick.
MATCH_FUNC(0x50A1F0)
int C_scr_sed::Tick_50A1F0()
{
    if (g_6645c4->field_1D8 == 7)
    {
        int obj = g_6645c4->M_41F840()->field_1a4;
        if (obj != (int)field_b24)
        {
            field_b24 = (struct TSed515120*)obj;
            M_515120();
            M_515F00();
        }
        unsigned now = g_61C3C8();
        if (field_ebc - now >= field_eb8 && !g_66EA48.Get_47DA00())
        {
            field_908->slot_08(1);
            if (field_ec4 - now >= field_ec0)
            {
                field_90c->slot_08(1);
                field_ec4 = now;
            }
        }
    }
    return M_4A1160();
}

// 0x50A2A0 — mouse move: show the help string of the active child under the
// cursor (editor screen children first, then the +0x914 panel's) in +0x910.
class T50A2A0Panel : public C_vt621F6C {
public:
    int GetId_4A21A0();
};
class T50A2A0Txt : public C_vt621F6C {
public:
    void M_4B6C60(int a, char* text, int c, int d, int e, int f, int g, int h, int i, int j);
};
MATCH_FUNC(0x50A2A0)
int C_scr_sed::Mouse_50A2A0(int x, int y, int a3, int a4)
{
    int found = 0;
    field_910->slot_05(0);
    T4A2280Node* n = field_58;
    if (n)
    {
        for (; n; n = n->field_8)
        {
            if (n->field_0->field_6c == 1 && n->field_0->slot_51(x, y) == 1)
            {
                int id = ((T50A2A0Panel*)n->field_0)->GetId_4A21A0();
                if (id >= 0)
                {
                    char* text = GetString_4A2180(id);
                    if (text)
                    {
                        found = 1;
                        ((T50A2A0Txt*)field_910)->M_4B6C60(0, text, 0xff, 0, 0, 0, 0, -1, 0, -1);
                        field_910->slot_05(1);
                    }
                }
            }
        }
        if (found == 1)
            goto done;
    }
    for (n = field_914->field_58; n; n = n->field_8)
    {
        if (n->field_0->field_6c == 1 && n->field_0->slot_51(x, y) == 1)
        {
            int id = ((T50A2A0Panel*)n->field_0)->GetId_4A21A0();
            if (id >= 0)
            {
                char* text = GetString_4A2180(id);
                if (text)
                {
                    ((T50A2A0Txt*)field_910)->M_4B6C60(0, text, 0xff, 0, 0, 0, 0, -1, 0, -1);
                    field_910->slot_05(1);
                }
            }
        }
    }
done:
    field_910->slot_08(2);
    return M_4A6570(x, y, a3, a4);
}

// 0x50A3E0 — key handler (slot +0x58): ignored while a panel slot is open
// or with Alt; Ctrl+letter switches tabs (M..R, A toggles the game mode
// 0/3, B cycles g_772208, X/Y/Z run the editor-only tools); digits pick the
// player / list row of the current tab, Tab focuses +0xA54, Esc resets the view.
extern int g_772208;
MATCH_FUNC(0x50A3E0)
int C_scr_sed::Key_50A3E0(unsigned key, int a5, int alt, int ctrl, int shift)
{
    if (g_66EA48.Get_47DA00())
        return 0;
    if (alt)
        return 0;
    if (ctrl)
    {
        switch (key)
        {
        case 'A':
            g_6645c4->field_70 = g_6645c4->field_70 != 3 ? 3 : 0;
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
            if (g_6645c4->Get9B4_421850())
            {
                if (g_772208 > 8)
                    g_772208 = 0;
            }
            else if (g_772208 > 1)
                g_772208 = 0;
            field_908->slot_08(2);
            return 0;
        case 'X':
        case 'x':
            if (g_6645c4->Get9B4_421850() == 1)
            {
                M_51A2E0();
                return 0;
            }
            break;
        case 'Z':
        case 'z':
            if (g_6645c4->Get9B4_421850() == 1)
            {
                M_519B40();
                return 0;
            }
            break;
        case 'Y':
        case 'y':
            if (g_6645c4->Get9B4_421850() == 1)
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
        if (field_8d8 == 7 && d > 0)
        {
            Fill_514FE0(field_8ec, field_c20->M_4B29F0());
            field_c20->M_4B2730(d - 1);
            slot_49(field_c20, 3, 0, 0);
            M_5099A0(d, 0, 0);
            field_8f8 = d;
            M_514980(field_8ec, field_c20->M_4B29F0());
            return 0;
        }
        if (field_8d8 == 3 && d > 0)
        {
            if (field_914->field_3c)
                return 0;
            field_a28->M_4B2730(d);
            slot_49(field_a28, 0, 0, 0);
            return 0;
        }
        if (field_8d8 == 4)
        {
            field_aa4->M_4B2730(d);
            slot_49(field_aa4, 0, 0, 0);
            return 0;
        }
        if (field_8d8 == 5)
        {
            if (d <= 0)
                return 0;
            field_cb8->M_4B2730(d - 1);
            slot_49(field_cb8, 1, 0, 0);
            return 0;
        }
        if (d > 0)
        {
            M_5099A0(d, 0, 0);
            field_8f8 = d;
        }
        return 0;
    }
    case 9:
        if (field_8d8 == 3 && !field_914->field_3c)
            field_914->SetCurrChild_4A1DD0(field_a54[0]);
        return 0;
    case 0x1b:
        M_50D610();
        return 0;
    }
    return 0;
}

// 0x50A8A0 — child notify of the editor screen (vtable +0xC4): map-view picks
// (codes 0x10, 0x11, 0x19, 0x1A, 0), the tab buttons, then the controls of the
// current tab (+0x8D8 switch), then the Quit/Open/New save dialogs.
// WIP: all paths decoded; ~1050 filtered diff lines (ours 11472 vs 11296 bytes).
// Remaining: (1) return layout - the original puts the exit right after the
// code-0x10 path, every `return 1` jumps to one shared `mov eax,1` and the
// trailing `return 0`s jump up to the top `xor eax,eax`; VC6 here emits each
// `return 1` separately with the exit at the end (tried goto ret0/ret1 labels,
// if(who){...} wrapper, ending in `return 1` - gotos wreck register allocation);
// (2) case 3: the a98/a54 edit-box loop and the `sel ? sel-1 : 8` arms are laid
// out of line in the original; (3) stack slots of the block-local temps
// (original s18/s1c/s24/s28 shared by different temps); (4) case 1 size in ebx
// (ours edi), state-5 loop bound `mov ecx,[+0x24c]; test ecx,ecx`.
WIP_FUNC(0x50A8A0)
int C_scr_sed::Notify_50A8A0(C_vt621F6C* who, int code, int id1, int id2)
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
    if (who != field_908)
    {
        if (field_7ec)
            SEDPL->M_4AD680(field_7ec, 0);
        if (field_7f0)
            SEDPL->M_4AD680(field_7f0, 0);
        if (field_80c)
            SEDPL->M_4AD680(field_80c, 0);
        if (field_814)
            SEDPL->M_4AD680(field_814, 0);
    }
    if (code == 0)
    {
        if (who == field_980 || who == field_a54[0] || who == field_a54[1] ||
            who == field_a54[2] || who == field_a54[3] || who == field_a74 ||
            who == field_b80 || who == field_b84 || who == field_bc0)
            field_900 = 1;
    }
    if (who == field_908)
    {
        if (code == 0x10)
        {
            SEDPL->M_4AD800();
            if (field_8d4 == 1)
                field_7ec = (TSedObj*)id1;
            if (field_8d4 == 2)
                field_7f0 = (TSedObj*)id1;
            if (field_7ec)
                SEDPL->M_4AD680(field_7ec, 0);
            if (field_7f0)
                SEDPL->M_4AD680(field_7f0, 0);
            if (field_8d4 == 5)
            {
                field_80c = (TSedObj*)id1;
                field_810 = ((TSedObj*)id1)->id_4;
                field_838[field_834] = field_810;
                field_834++;
            }
            if (field_8d4 == 6)
            {
                field_814 = (TSedObj*)id1;
                field_818 = ((TSedObj*)id1)->id_4;
            }
            if (field_80c)
                SEDPL->M_4AD680(field_80c, 0);
            if (field_814)
                SEDPL->M_4AD680(field_814, 0);
            g_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0x19)
        {
            field_814 = (TSedObj*)id2;
            if (id2)
            {
                field_818 = ((TSedObj*)id2)->id_4;
                if (field_814)
                    SEDPL->M_4AD680(field_814, 0);
            }
            field_82c = -1;
            field_830 = -1;
            SEDCTL(field_908)->M_5D40F0(-1, -1, -1, -1);
            g_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0x1a)
        {
            field_82c = id1;
            field_830 = id2;
            if (field_814)
                SEDPL->M_4AD860(field_814);
            field_814 = 0;
            field_818 = -1;
            g_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0x11)
        {
            SEDCTL(field_908)->GetRect_5D4190(&x0, &y0, &x1, &y1, 1);
            field_81c = x0;
            field_820 = y0;
            field_824 = x1;
            field_828 = y1;
            field_82c = -1;
            field_830 = -1;
            field_8d4 = 0;
            g_6645c4->slot_004(0, 0);
            return 1;
        }
        if (code == 0 && g_6645c4->field_1DC == 5)
        {
            for (i = 0; i < SEDPL->sel_count_24c; i++)
                field_838[i] = SEDPL->sels_1a8[i]->id_4;
            if (SEDPL->sel_1a4)
            {
                field_80c = SEDPL->sel_1a4;
                field_810 = SEDPL->sel_1a4->id_4;
            }
            field_834 = SEDPL->sel_count_24c;
            field_8d4 = 0;
            g_6645c4->slot_004(0, 0);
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
        if (who == field_940)
        {
            M_50D640();
            return 1;
        }
        if (who == field_944)
        {
            M_4A61E0();
            return 1;
        }
    }
    else
    {
        for (i = 0; i < 10; i++)
            if (who == field_918[i])
                return 1;
        if (who == field_940)
            return 1;
        if (who == field_944)
            return 1;
    }
    if (SEDCTL(who)->Get_4A2060() && !strcmp(SEDCTL(who)->Get_4A2060(), "OKDialog"))
    {
        if (code == 0)
        {
            g_66EA48.M_49F960("OKDialog");
            M_507F10(3);
        }
        return 1;
    }

    switch (field_8d8)
    {
    case 8:
        if (field_901)
            field_900 = 1;
        if (code == 3 || code == 4)
        {
            if (who == field_bc0 || who == field_bf0)
            {
                buf[0] = 0;
                strcpy(buf, SEDCTL(field_bf0)->Get_4B32E0());
                if (buf[0])
                {
                    v = sub_5FD067(buf);
                    field_eb4->scn_6c->Set_4CF870(v, field_bf4);
                    SEDCTL(field_bc0)->Set_4B3160(field_eb4->scn_6c->Text_4CFA00(field_bf4));
                }
            }
        }
        if (code == 1)
        {
            field_eb4->scn_6c->Set_4CF740(SEDCTL(field_bc0)->Get_4B32E0(), field_bf4);
            buf[0] = 0;
            strcpy(buf, SEDCTL(field_bf0)->Get_4B32E0());
            if (buf[0] == 0)
                v = -1;
            else
                v = sub_5FD067(buf);
            field_eb4->scn_6c->Set_4CF870(v, field_bf4);
            for (i = 0; i < 5; i++)
                if (who == field_bc4[i])
                {
                    field_bf4 = i;
                    break;
                }
            SEDCTL(field_bc0)->Set_4B3160(field_eb4->scn_6c->Text_4CFA00(field_bf4));
            v = field_eb4->scn_6c->Val_4CFA60(field_bf4);
            if (v < 0)
                sub_5FCE14(buf, "");
            else
                sub_5FCE14(buf, "%d", v);
            SEDCTL(field_bf0)->Set_4B3160(buf);
            switch (field_bf4)
            {
            case 0: SEDCTL(field_bc0)->M_4A21B0(0x7770, -1); break;
            case 1: SEDCTL(field_bc0)->M_4A21B0(0x7771, -1); break;
            case 2: SEDCTL(field_bc0)->M_4A21B0(0x7772, -1); break;
            case 3: SEDCTL(field_bc0)->M_4A21B0(0x7773, -1); break;
            case 4: SEDCTL(field_bc0)->M_4A21B0(0x7774, -1); break;
            }
        }
        break;

    case 1:
        if (field_901)
            field_900 = 1;
        if (code == 1)
        {
            for (i = 0; i < 3; i++)
                if (who == field_948[i])
                {
                    M_509060(i + 1, 1);
                    return 1;
                }
            if (who == field_98c)
            {
                int size;
                int cells;
                int type;
                int seed;
                int saved;
                float fhalf;
                field_990->slot_05(1);
                slot_08(2);
                InvalidateRect(g_6645c4->field_28, 0, 0);
                g_6645c4->M_41F8A0();
                size = SEDCTL(field_970)->M_4B2710();
                cells = 0;
                type = SEDCTL(field_978)->M_4B2A90();
                if (type == 10 || type == 0x13 || type == 0x15 || type == 0x17 || type == 0x10)
                    size++;
                switch (size)
                {
                case 0: cells = 0x78; g_6645c4->M_5BAD80(0); break;
                case 1: cells = 0x90; g_6645c4->M_5BAD80(1); break;
                case 2: cells = 0xa8; g_6645c4->M_5BAD80(2); break;
                case 3: cells = 0xc8; g_6645c4->M_5BAD80(3); break;
                case 4: cells = 0xdc; g_6645c4->M_5BAD80(4); break;
                case 5: cells = 0xf0; g_6645c4->M_5BAD80(5); break;
                case 6: cells = 0xff; g_6645c4->M_5BAD80(5); break;
                }
                seed = SEDCTL(field_a2c)->M_4B29F0() + 1;
                if (field_8dc == 1)
                {
                    field_eb4->map_34->Gen_47C210(field_eb4->players_4c[0], field_eb4,
                                                  SEDCTL(field_968)->M_4B2A90(), cells, cells);
                }
                else
                {
                    saved = SEDGAME->field_48;
                    if (field_8dc == 3)
                        SEDGAME->field_48 = sub_5FD067(SEDCTL(field_980)->Get_4B32E0());
                    else
                        SEDGAME->field_48 = -1;
                    for (i = 0; i < 9; i++)
                        field_eb4->players_4c[i]->M_4AD530();
                    g_6645c4->M_5BAEC0(SEDCTL(field_978)->M_4B2A90());
                    g_664544 = 1;
                    field_eb4->map_34->Gen_2c(cells, cells, SEDCTL(field_978)->M_4B2A50(), seed + 1);
                    g_664544 = 0;
                    SEDGAME->field_48 = saved;
                    sub_6087FE(SEDGAME->field_50, buf, 10);
                    SEDCTL(field_988)->SetText_FC(buf, 0);
                    sub_5FCA45();
                }
                half = cells / 2;
                fhalf = (float)half;
                for (i = 0; i < 8; i++)
                {
                    field_eb4->players_4c[i]->Set_4ACA10(half, half);
                    field_eb4->players_4c[i]->SetPos_4ACA30(fhalf, fhalf, 0);
                }
                for (i = 0; i < 8; i++)
                {
                    field_eb4->players_4c[i]->sub_ac.Reset_4AF020();
                    field_eb4->players_4c[i]->M_4AE910();
                }
                M_506210();
                field_990->slot_05(0);
                return 1;
            }
        }
        break;

    case 2:
        if (field_901)
            field_900 = 1;
        if ((code == 2 || code == 1) && who == field_9f0)
        {
            if (field_8e8 == 1)
            {
                M_509930(SEDCTL(field_9f0)->M_4BD5A0());
                field_998[0]->slot_05(1);
                return 1;
            }
            if (field_8e8 == 5)
            {
                g_6645c4->slot_004(0x7c, SEDCTL(field_9f0)->M_4BD5A0());
                return 1;
            }
            if (field_8e8 == 2)
                M_509970(SEDCTL(field_9f0)->M_4BD3E0());
            return 1;
        }
        if (code == 0)
        {
            if (who == field_a14)
            {
                M_516220(SEDCTL(field_a14)->M_4B29F0() + 1);
                return 1;
            }
            if (who == field_a20)
                g_6645c4->M_5BAEC0(SEDCTL(field_a20)->M_4B2AB0(SEDCTL(field_a20)->M_4B29F0()));
        }
        else if (code == 1)
        {
            if (field_901)
                field_900 = 1;
            if (who == field_9f8)
            {
                if (g_6645c4->field_1DC == 0x11)
                {
                    int ax0, ay0, ax1, ay1;
                    int w, h;
                    SEDCTL(field_908)->GetRect_5D4190(&ax0, &ay0, &ax1, &ay1, 1);
                    if (ax0 >= 0 && ay0 >= 0 && ax1 >= 0 && ay1 >= 0)
                    {
                        field_eb4->map_34->SetArea_47F3F0(ax0, ay0, ax1, ay1);
                        if (field_eb4->map_34->GetSize_47F770(&w, &h))
                        {
                            field_9fc->M_4AF980(0);
                            field_a00->M_4AF980(0);
                            field_a04->M_4AF980(0);
                            field_a08->M_4AF980(0);
                            field_a10->M_4AF980(0);
                            SEDCTL(field_a10)->SetState_F4(0);
                            SEDCTL(field_9f8)->M_4AF720(0, 0x29c3);
                            SEDCTL(field_a0c)->SetTextId_F8(0x29c8);
                            SEDGAME->field_42e = (short)(w > h ? w : h);
                            g_6645c4->slot_004(0x16, 0);
                        }
                    }
                }
                else
                {
                    field_9fc->M_4AF980(1);
                    field_a00->M_4AF980(1);
                    field_a04->M_4AF980(1);
                    field_a08->M_4AF980(1);
                    field_a10->M_4AF980(1);
                    SEDCTL(field_a10)->SetState_F4(0);
                    field_a14->slot_05(0);
                    field_a18->slot_05(0);
                    SEDCTL(field_9f8)->M_4AF720(0, 0x29c2);
                    SEDCTL(field_a0c)->SetTextId_F8(0x29c9);
                    g_6645c4->slot_004(0x11, 0);
                }
            }
            else if (who == field_9fc)
                field_eb4->map_34->M_47F7A0(1);
            else if (who == field_a00)
                field_eb4->map_34->M_47F7A0(0);
            else if (who == field_a04)
                field_eb4->map_34->M_47F9F0(1);
            else if (who == field_a08)
                field_eb4->map_34->M_47F9F0(0);
            else if (who == field_a10)
            {
                if (!SEDCTL(field_a10)->Get_4AF9F0())
                {
                    field_a14->slot_05(0);
                    field_a18->slot_05(0);
                    field_9fc->M_4AF980(1);
                    field_a00->M_4AF980(1);
                    field_a04->M_4AF980(1);
                    field_a08->M_4AF980(1);
                    field_a10->M_4AF980(1);
                    SEDCTL(field_a10)->SetState_F4(0);
                    field_a14->slot_05(0);
                    field_a18->slot_05(0);
                    SEDCTL(field_9f8)->M_4AF720(0, 0x29c2);
                    SEDCTL(field_a0c)->SetTextId_F8(0x29c9);
                    g_6645c4->slot_004(0x11, 0);
                }
                else
                {
                    field_a14->slot_05(1);
                    field_a18->slot_05(1);
                    M_516220(SEDCTL(field_a14)->M_4B29F0() + 1);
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
        if (field_901)
            field_900 = 1;
        if (who == field_a9c && code == 2)
        {
            SEDPL->SetTab_4ACB40((unsigned char)SEDCTL(field_a9c)->M_4B2A90());
            break;
        }
        if (code == 0)
        {
            if (who == field_a98)
                SEDCTL(field_914)->M_4A1DD0(0);
            else
                for (i = 0; i < 4; i++)
                    if (who == field_a54[i])
                    {
                        SEDCTL(field_914)->M_4A1DD0(0);
                        break;
                    }
            if (field_901)
                field_900 = 1;
            if (who == field_a30)
            {
                int age;
                int p;
                if (field_901)
                    field_900 = 1;
                sel = SEDCTL(field_a28)->M_4B29F0();
                p = sel ? sel - 1 : 8;
                age = SEDCTL(field_a30)->M_4B2710();
                SetAge_514730(sel, SEDCTL(field_a30)->M_4B2AB0(SEDCTL(field_a30)->M_4B2710()));
                field_eb4->scn_6c->M_5C1830(p, age);
            }
            if (who == field_a28)
            {
                M_5099A0(SEDCTL(field_a28)->M_4B29F0(), 1, 1);
                field_a54[0]->slot_05(1);
            }
            if (who == field_a2c)
            {
                M_5099A0(field_8f8, 1, 0);
                M_513790();
                M_5099A0(field_8f8, 0, 1);
                break;
            }
            if (who == field_a84[1])
            {
                sel = SEDCTL(field_a28)->M_4B29F0();
                SetCiv_5145C0(sel, SEDCTL(field_a84[1])->M_4B29F0() + 1);
                sel = sel ? sel - 1 : 8;
                field_eb4->scn_6c->Set_4CE570(sel, SEDCTL(field_a84[1])->M_4B29F0() + 1);
            }
        }
        else if (code == 3 || code == 4)
        {
            char text[0x400];
            char name[0x400];
            char cur[0x400];
            int p = field_8f8 - 1;
            if (p < 0)
                p = 0;
            strcpy(text, SEDCTL(field_a98)->Get_4B32E0());
            if (text[0])
            {
                name[0] = 0;
                sub_5FCB40(name, SEDCTL(field_a74)->Get_4B32E0(), 0x400);
                field_eb4->scn_6c->SetName_4CE5B0(p, name);
                field_eb4->scn_6c->SetVal_4CE5F0(p, sub_5FD067(text));
                cur[0] = 0;
                sub_5FCB40(cur, field_eb4->scn_6c->Name_4CED60(p), 0x400);
                if (strcmp(cur, ""))
                    SEDCTL(field_a74)->Set_4B3160(cur);
            }
        }
        break;

    case 4:
        if (field_901)
            field_900 = 1;
        if (code == 0)
        {
            if (field_901)
                field_900 = 1;
            if (who != field_aa4)
                break;
            M_5152D0();
            M_509F70(SEDCTL(field_aa4)->M_4B29F0());
            g_6645c4->slot_004(g_6645c4->field_1DC, 4);
            if (g_6645c4->field_424 != -1 && g_6645c4->M_41F840())
            {
                short id = g_6645c4->field_424;
                field_b40->Set_523AD0(field_eb4->players_4c[SEDPL->id_9c]->units_74[id], SEDPL);
            }
            else
                field_b40->Set_523AD0(0, 0);
            field_b40->slot_08(1);
            M_509000();
            return 1;
        }
        if (code == 2 || code == 1)
        {
            if (who == field_ad0)
            {
                int st;
                M_50A060(SEDCTL(field_ad0)->M_4BCE60());
                st = g_6645c4->field_1DC;
                if (st != 8 && st != 0x15)
                    SEDCTL(field_aa8[0])->M_4AF870();
                if (g_6645c4->field_424 != -1 && g_6645c4->M_41F840())
                {
                    short id = g_6645c4->field_424;
                    field_b40->Set_523AD0(field_eb4->players_4c[SEDPL->id_9c]->units_74[id], SEDPL);
                }
                else
                    field_b40->Set_523AD0(0, 0);
                M_509000();
                Hide_515210();
                field_b40->slot_05(1);
                field_b40->slot_08(2);
                return 1;
            }
            if (code == 1)
            {
                if (who == field_aa8[0])
                {
                    M_509000();
                    Hide_515210();
                    field_b40->slot_05(1);
                    field_b40->slot_08(2);
                    field_908->slot_08(2);
                }
                else if (who == field_aa8[1])
                {
                    SEDCTL(field_ae0)->Clear_4BD5E0();
                    Hide_515210();
                    field_b40->slot_05(0);
                    field_908->slot_08(2);
                    SEDPL->M_4AD800();
                    g_6645c4->slot_004(0xe, 0);
                }
                else if (who == field_aa8[2])
                {
                    SEDCTL(field_ae0)->Clear_4BD5E0();
                    Hide_515210();
                    field_b40->slot_05(0);
                    field_908->slot_08(2);
                    g_6645c4->slot_004(0xf, 0);
                }
                else if (who == field_aa8[3])
                {
                    SEDCTL(field_ae0)->Clear_4BD5E0();
                    Hide_515210();
                    field_b40->slot_05(0);
                    field_908->slot_08(2);
                    g_6645c4->slot_004(0x14, 0);
                }
                else if (who == field_aa8[4])
                {
                    Show_515270();
                    field_b40->slot_05(0);
                    field_908->slot_08(2);
                    g_6645c4->slot_004(6, 0);
                    M_515120();
                    M_515F00();
                }
                else if (who == field_ae4)
                {
                    if (SEDCTL(field_ae0)->M_4BCE40() > 0)
                    {
                        void* obj = SEDPL->objs_78->Find_49AA90(
                            SEDCTL(field_ae0)->M_4BD5B0(SEDCTL(field_ae0)->M_4BCE60()));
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
                    field_8f0 = 1;
                    M_5152D0();
                    field_908->slot_08(2);
                }
                else if (who == field_b14[1])
                {
                    field_8f0 = 2;
                    M_5152D0();
                    field_908->slot_08(2);
                }
                else if (who == field_b14[2])
                {
                    field_8f0 = 4;
                    M_5152D0();
                    field_908->slot_08(2);
                }
                else if (who == field_b14[3])
                {
                    field_8f0 = 3;
                    M_5152D0();
                    field_908->slot_08(2);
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
        if (field_901)
            field_900 = 1;
        if (code == 1)
        {
            for (i = 0; i < 5; i++)
                if (who == field_b9c[i])
                {
                    M_5091B0(i + 1, 1);
                    if (i != 4)
                    {
                        field_eb4->scn_6c->M_5C1590(1);
                        SEDCTL(field_b48)->SetState_F4(1);
                    }
                    return 1;
                }
        }
        break;

    case 5:
        if (field_901)
            field_900 = 1;
        if (code == 0 || code == 1)
        {
            if (who == field_cb8)
            {
                field_ccc[field_8f8 - 1][0]->slot_05(1);
                field_ccc[field_8f8 - 1][1]->slot_05(1);
                field_ccc[field_8f8 - 1][2]->slot_05(1);
                field_d2c[field_8f8 - 1]->slot_05(0);
                field_8f8 = (short)(SEDCTL(field_cb8)->M_4B29F0() + 1);
                field_ccc[field_8f8 - 1][0]->slot_05(0);
                field_ccc[field_8f8 - 1][1]->slot_05(0);
                field_ccc[field_8f8 - 1][2]->slot_05(0);
                field_d2c[field_8f8 - 1]->slot_05(1);
                M_50DC00(SEDCTL(field_cb8)->M_4B29F0());
            }
            if (code == 1)
            {
                M_50DB40(field_8f8 - 1);
                return 1;
            }
        }
        break;

    case 7:
        if (field_901)
            field_900 = 1;
        if (code == 1)
        {
            if (who == field_c1c)
                field_eb4->scn_6c->M_5C1810(2, SEDCTL(field_c1c)->Get_4AF9F0());
            else if (who == field_c70)
            {
                field_eb4->scn_6c->view_x_61f0 = (int)SEDPL->x_168;
                field_eb4->scn_6c->view_y_61f4 = (int)SEDPL->y_16c;
                field_c74->M_4AF980(0);
            }
            else if (who == field_c74)
            {
                SEDPL->SetPos_4ACA30((float)field_eb4->scn_6c->view_x_61f0,
                                     (float)field_eb4->scn_6c->view_y_61f4, 0);
                SEDPL->Set_4ACA10(field_eb4->scn_6c->view_x_61f0, field_eb4->scn_6c->view_y_61f4);
            }
            else if (who == field_c2c[0])
            {
                Fill_514FE0(field_8ec, SEDCTL(field_c20)->M_4B29F0());
                SEDCTL(field_c44)->SetTextId_F8(0x32e5);
                M_514980(1, SEDCTL(field_c20)->M_4B29F0());
                field_8ec = 1;
            }
            else if (who == field_c2c[1])
            {
                Fill_514FE0(field_8ec, SEDCTL(field_c20)->M_4B29F0());
                SEDCTL(field_c44)->SetTextId_F8(0x32e4);
                M_514980(2, SEDCTL(field_c20)->M_4B29F0());
                field_8ec = 2;
            }
            else if (who == field_c2c[2])
            {
                Fill_514FE0(field_8ec, SEDCTL(field_c20)->M_4B29F0());
                SEDCTL(field_c44)->SetTextId_F8(0x32d7);
                M_514980(3, SEDCTL(field_c20)->M_4B29F0());
                field_8ec = 3;
            }
            else if (who == field_c60)
            {
                SEDCTL(field_c50)->Clear_4BD5E0();
                for (i = 0; i < SEDCTL(field_c58)->M_4BCE40(); i++)
                    SEDCTL(field_c50)->Add_4BCF90(SEDCTL(field_c58)->Text_11C(i),
                                                  SEDCTL(field_c58)->M_4BD5B0(i), 0);
            }
            else if (who == field_c64)
                SEDCTL(field_c50)->Clear_4BD5E0();
            else if (who == field_c68)
            {
                v = SEDCTL(field_c58)->M_4BD5B0(SEDCTL(field_c58)->M_4BCE60());
                for (i = 0; i < SEDCTL(field_c50)->M_4BCE40(); i++)
                    if (v == SEDCTL(field_c50)->M_4BD5B0(i))
                        goto done;
                SEDCTL(field_c50)->Add_4BCF90(
                    SEDCTL(field_c58)->Text_11C(SEDCTL(field_c58)->M_4BCE60()),
                    SEDCTL(field_c58)->M_4BD5B0(SEDCTL(field_c58)->M_4BCE60()), 0);
            }
            else if (who == field_c6c)
                SEDCTL(field_c50)->M_4BD310(SEDCTL(field_c50)->M_4BCE60());
        }
        else if (code == 2)
        {
            if (who == field_c28)
            {
                g_6645c4->Set9BE_421C20(SEDCTL(field_c28)->M_4B2A90());
                if (g_6645c4->Get9A9_4217B0())
                    g_6645c4->Set_422330(SEDCTL(field_c28)->M_4B2A90());
            }
            if (who == field_c20)
            {
                Fill_514FE0(field_8ec, field_8f8 - 1);
                SEDCTL(field_c2c[0])->SetState_F4(0);
                field_c2c[0]->M_4B0E70();
                SEDCTL(field_c2c[1])->SetState_F4(0);
                field_c2c[1]->M_4B0E70();
                SEDCTL(field_c2c[2])->SetState_F4(0);
                field_c2c[2]->M_4B0E70();
                SEDCTL(field_c50)->Clear_4BD5E0();
                SEDCTL(field_c58)->Clear_4BD5E0();
                field_8ec = 0;
                field_8f8 = (short)(SEDCTL(field_c20)->M_4B2710() + 1);
            }
        }
        break;

    case 10:
        if (code == 1)
        {
            if (who == field_d58)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                M_518850(t);
                M_519230(t, field_8a8);
                M_5162E0(t);
                M_5181C0(t, 0, -1);
                M_516600(t);
                field_8a4 = SEDCTL(field_d4c)->M_4BD3E0();
                field_8a8 = -1;
                SEDCTL(field_d6c)->M_4B67D0(0);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d5c)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                M_518850(t);
                M_519230(t, field_8a8);
                t = M_518110();
                M_5162E0(t);
                M_516600(t);
                field_8a4 = SEDCTL(field_d4c)->M_4BD3E0();
                M_5181C0(t, 0, -1);
                field_8a8 = -1;
                SEDCTL(field_d6c)->M_4B67D0(0);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d60)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                TSedTrigList* tl = ((T514World*)g_6645c4->field_41c)->trig_298;
                if (tl)
                {
                    tl->Del_5C06D0(t);
                    t = field_8a4 - 1;
                    M_5162E0(t >= 0 ? SEDCTL(field_d4c)->M_4BD5B0(t) : -1);
                    t = SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0());
                    field_8a4 = SEDCTL(field_d4c)->M_4BD3E0();
                    M_516600(t);
                    M_5181C0(t, 0, -1);
                }
                field_8a8 = -1;
                SEDCTL(field_d6c)->M_4B67D0(0);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d64)
            {
                M_519720();
                field_8a8 = -1;
                SEDCTL(field_d6c)->M_4B67D0(0);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d68)
            {
                M_5197D0();
                field_8a8 = -1;
                SEDCTL(field_d6c)->M_4B67D0(0);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d78)
            {
                M_5194A0();
                field_8a8 = SEDCTL(field_d6c)->M_4BD3E0();
                SEDCTL(field_d6c)->M_4B67D0(1);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d7c)
            {
                M_5195E0();
                field_8a8 = SEDCTL(field_d6c)->M_4BD3E0();
                SEDCTL(field_d6c)->M_4B67D0(1);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d80)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                TSedTrigList* tl;
                M_518850(t);
                M_519230(t, field_8a8);
                tl = ((T514World*)g_6645c4->field_41c)->trig_298;
                if (tl && (o = tl->Get_5C06B0(t)) != 0)
                {
                    M_5181C0(t, 2, o->Cond_5BF570(0)->Get_47D9F0());
                    field_8a8 = SEDCTL(field_d6c)->M_4BD3E0();
                }
                SEDCTL(field_d6c)->M_4B67D0(1);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d84)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                TSedTrigList* tl;
                M_518850(t);
                M_519230(t, field_8a8);
                tl = ((T514World*)g_6645c4->field_41c)->trig_298;
                if (tl && (o = tl->Get_5C06B0(t)) != 0)
                {
                    M_5181C0(t, 1, o->Eff_5BF830(0)->Get_47D9F0());
                    field_8a8 = SEDCTL(field_d6c)->M_4BD3E0();
                }
                SEDCTL(field_d6c)->M_4B67D0(1);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d88)
            {
                M_518730(SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0()), field_8a8);
                if (SEDCTL(field_d6c)->M_4BCE40())
                {
                    field_8a8 = SEDCTL(field_d6c)->M_4BD3E0();
                    SEDCTL(field_d6c)->M_4B67D0(1);
                }
                else
                {
                    field_8a8 = -1;
                    SEDCTL(field_d6c)->M_4B67D0(0);
                }
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_df0)
            {
                field_8d4 = 3;
                g_6645c4->slot_004(0x11, 0);
            }
            else if (who == field_df4)
            {
                int cx, cy;
                if (field_8d4 == 3)
                {
                    SEDCTL(field_908)->GetRect_5D4190(&x0, &y0, &x1, &y1, 1);
                    field_81c = x0;
                    field_820 = y0;
                    field_824 = x1;
                    field_828 = y1;
                    field_82c = -1;
                    field_830 = -1;
                    field_8d4 = 0;
                }
                if (field_81c < 0 || field_820 < 0 || field_824 < 0 || field_828 < 0)
                    return 1;
                cx = field_824 - (field_824 - field_81c) / 2;
                cy = field_828 - (field_828 - field_820) / 2;
                SEDCTL(field_908)->M_5D40F0(field_81c, field_820, field_824, field_828);
                SEDPL->SetPos_4ACA30((float)cx, (float)cy, 0);
                SEDPL->Set_4ACA10(cx, cy);
                return 1;
            }
            else if (who == field_df8)
            {
                field_8d4 = 4;
                g_6645c4->slot_004(0x18, 0);
            }
            else if (who == field_dfc)
            {
                field_8d4 = 0;
                if (field_82c >= 0 && field_830 >= 0)
                {
                    SEDCTL(field_908)->M_5D40F0(field_82c, field_830, field_82c, field_830);
                    SEDPL->SetPos_4ACA30((float)field_82c, (float)field_830, 0);
                    SEDPL->Set_4ACA10(field_82c, field_830);
                    return 1;
                }
                if (field_814)
                {
                    x0 = (int)field_814->x_38;
                    y0 = (int)field_814->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
            else if (who == field_e00)
            {
                field_8d4 = 5;
                M_519380();
                g_6645c4->slot_004(0x10, 0);
                SEDPL->M_4AD800();
                if (field_80c)
                    SEDPL->M_4AD680(field_80c, 0);
                return 1;
            }
            else if (who == field_e04)
            {
                field_8d4 = 0;
                if (field_80c)
                {
                    x0 = (int)field_80c->x_38;
                    y0 = (int)field_80c->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
            else if (who == field_e08)
            {
                M_519380();
                field_8d4 = 7;
                g_6645c4->slot_004(0, 5);
                return 1;
            }
            else if (who == field_e0c)
            {
                field_8d4 = 0;
                if (field_80c)
                {
                    x0 = (int)field_80c->x_38;
                    y0 = (int)field_80c->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
            else if (who == field_e10)
            {
                field_8d4 = 6;
                g_6645c4->slot_004(0x10, 0);
                SEDPL->M_4AD800();
                if (field_814)
                    SEDPL->M_4AD680(field_814, 0);
            }
            else if (who == field_e14)
            {
                field_8d4 = 0;
                if (field_814)
                {
                    x0 = (int)field_814->x_38;
                    y0 = (int)field_814->y_3c;
                    SEDPL->SetPos_4ACA30((float)x0, (float)y0, 0);
                    SEDPL->Set_4ACA10(x0, y0);
                }
                return 1;
            }
        }
        if (code == 1 || code == 2)
        {
            if (who == field_d4c)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                int c = field_8a8;
                int n;
                v = SEDCTL(field_d6c)->M_4BD5B0(field_8a8);
                if (!SEDCTL(field_d6c)->M_4BCE40() || !SEDCTL(field_d6c)->M_4B67E0())
                    c = -1;
                M_518850(t);
                M_519230(t, c);
                n = SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0());
                M_5162E0(n);
                if (t == n)
                {
                    o = ((T514World*)g_6645c4->field_41c)->trig_298->Get_5C06B0(n);
                    if (o)
                        M_5181C0(n, (c < o->Count_460650()) + 1, v);
                }
                else
                    M_5181C0(n, 0, -1);
                field_8a4 = SEDCTL(field_d4c)->M_4BD3E0();
                M_516600(n);
                SEDCTL(field_d4c)->M_4B67D0(1);
                field_d4c->slot_08(2);
                field_8a8 = -1;
                SEDCTL(field_d6c)->M_4B67D0(0);
                field_d6c->slot_08(2);
                field_908->slot_08(2);
            }
            else if (who == field_d6c)
            {
                int t = SEDCTL(field_d4c)->M_4BD5B0(field_8a4);
                o = ((T514World*)g_6645c4->field_41c)->trig_298->Get_5C06B0(t);
                if (o)
                {
                    int s, c;
                    M_518850(t);
                    if (!SEDCTL(field_d6c)->M_4BCE40())
                    {
                        s = -1;
                        c = -1;
                    }
                    else
                    {
                        if (SEDCTL(field_d6c)->M_4B67E0())
                            M_519230(t, field_8a8);
                        s = SEDCTL(field_d6c)->M_4BD3E0();
                        c = SEDCTL(field_d6c)->M_4BD5B0(s);
                    }
                    M_5181C0(t, (s < o->Count_460650()) + 1, c);
                    SEDCTL(field_d6c)->M_4BCEB0((short)s);
                    field_8a8 = SEDCTL(field_d6c)->M_4BD3E0();
                    if (SEDCTL(field_d6c)->M_4BCE40())
                        SEDCTL(field_d6c)->M_4B67D0(1);
                    else
                        field_8a8 = -1;
                    if (SEDCTL(field_d4c)->M_4BCE40())
                        SEDCTL(field_d4c)->M_4B67D0(1);
                    field_d6c->slot_08(2);
                    field_d4c->slot_08(2);
                    field_908->slot_08(2);
                }
            }
        }
        if (code == 2)
        {
            if (who == field_ddc)
            {
                if (field_8b0 != SEDCTL(field_ddc)->M_4B29F0())
                {
                    T514World* w = (T514World*)g_6645c4->field_41c;
                    if (w->trig_298 &&
                        (o = w->trig_298->Get_5C06B0(SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0()))) != 0 &&
                        (e = o->Cond_5BF6B0(SEDCTL(field_d6c)->M_4BD5B0(SEDCTL(field_d6c)->M_4BD3E0()))) != 0)
                    {
                        e->Reset_5BDBD0();
                        e->SetType_5BE8D0(SEDCTL(field_ddc)->M_4B2AB0(SEDCTL(field_ddc)->M_4B29F0()));
                        g_6645c4->slot_004(0, 0);
                        SEDPL->M_4AD800();
                        field_80c = 0;
                        field_810 = -1;
                        field_814 = 0;
                        field_818 = -1;
                        field_81c = -1;
                        field_820 = -1;
                        field_824 = -1;
                        field_828 = -1;
                        field_82c = -1;
                        field_830 = -1;
                        M_516DB0(e->Get_48F970(), e->Get_47D9F0(),
                                 SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0()));
                    }
                }
                field_8b0 = SEDCTL(field_ddc)->M_4B29F0();
            }
            else if (who == field_de4)
            {
                if (field_8ac != SEDCTL(field_de4)->M_4B29F0())
                {
                    T514World* w = (T514World*)g_6645c4->field_41c;
                    if (w->trig_298 &&
                        (o = w->trig_298->Get_5C06B0(SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0()))) != 0 &&
                        (e = o->Eff_5BF970(SEDCTL(field_d6c)->M_4BD5B0(SEDCTL(field_d6c)->M_4BD3E0()))) != 0)
                    {
                        e->Reset_5BE880();
                        e->SetType_5BE8D0(SEDCTL(field_de4)->M_4B2AB0(SEDCTL(field_de4)->M_4B29F0()));
                        g_6645c4->slot_004(0, 0);
                        SEDPL->M_4AD800();
                        field_80c = 0;
                        field_810 = -1;
                        field_814 = 0;
                        field_818 = -1;
                        field_81c = -1;
                        field_820 = -1;
                        field_824 = -1;
                        field_828 = -1;
                        field_82c = -1;
                        field_830 = -1;
                        M_516E20(e->Get_48F970(), e->Get_47D9F0(),
                                 SEDCTL(field_d4c)->M_4BD5B0(SEDCTL(field_d4c)->M_4BD3E0()));
                    }
                }
                field_8ac = SEDCTL(field_de4)->M_4B29F0();
            }
            else if (who == field_e1c)
            {
                field_8f4 = SEDCTL(field_e1c)->M_4B2AB0(SEDCTL(field_e1c)->M_4B29F0());
                M_519890();
                SEDCTL(field_e24)->M_4B2810(0);
                field_e24->slot_08(2);
            }
        }
        break;
    }
done:
    if (SEDCTL(who)->Get_4A2060() && !strcmp(SEDCTL(who)->Get_4A2060(), "QuitSaveDialog"))
    {
        g_66EA48.M_49F770("Scenario Editor Screen", 0);
        g_66EA48.M_49F960("QuitSaveDialog");
        if (code == 0)
        {
            M_513EE0(0, 1);
            return 1;
        }
        if (code == 1)
        {
            if (!g_6645c4->M_5B50D0(1))
                g_6645c4->M_41F5F0();
            else
                g_66EA48.M_49F960("Scenario Editor Screen");
        }
        return 1;
    }
    if (SEDCTL(who)->Get_4A2060() && !strcmp(SEDCTL(who)->Get_4A2060(), "OpenSaveDialog"))
    {
        g_66EA48.M_49F770("Scenario Editor Screen", 0);
        g_66EA48.M_49F960("OpenSaveDialog");
        if (code == 0)
        {
            M_513EE0(0, 2);
            return 1;
        }
        if (code == 1)
        {
            new T51BB40Dlg;
            g_66EA48.M_49F770("Scenario Editor Open", 0);
        }
        return 1;
    }
    if (!SEDCTL(who)->Get_4A2060() || strcmp(SEDCTL(who)->Get_4A2060(), "NewSaveDialog"))
        return 0;
    g_66EA48.M_49F770("Scenario Editor Screen", 0);
    g_66EA48.M_49F960("NewSaveDialog");
    if (code == 0)
    {
        M_513EE0(0, 3);
        return 1;
    }
    if (code == 1)
        g_6645c4->M_5BA080(0, 0);
    return 1;
#else
    return 0;
#endif
}

// 0x50D4C0 — scr_sed::draw: panel_ez draw, then bevel the strips above and
// below the +0x908 map view when it fills the screen's width.
MATCH_FUNC(0x50D4C0)
void C_scr_sed::Draw_50D4C0()
{
    Draw_4A2F40();
    if (field_320 && field_908 && field_90 == field_24[0] && field_94 == field_24[1]
        && field_98 == field_24[2] && field_9c == field_24[3])
    {
        slot_10(0);
        if (field_20->Lock_45FD90("scr_sed::draw", 1))
        {
            TPanelRect r = *(TPanelRect*)&field_908->field_90;
            field_20->Bevel6_461760(0, 0, field_14 - 1, r.top - 1, field_328[0],
                                    field_328[1], field_328[2], field_328[3],
                                    field_328[4], field_328[5]);
            field_20->Bevel6_461760(0, r.bottom + 1, field_14 - 1, field_18 - 1,
                                    field_328[0], field_328[1], field_328[2],
                                    field_328[3], field_328[4], field_328[5]);
            field_20->Unlock_45FE10("scr_sed::draw");
        }
        slot_11();
    }
}

// 0x50D610 — reset the current player's view state (0x4AD800, 0x4ADF40).
class T50D610Player {
public:
    void M_4AD800();
    void M_4ADF40();
};
MATCH_FUNC(0x50D610)
void C_scr_sed::M_50D610()
{
    ((T50D610Player*)g_6645c4->M_41F840())->M_4AD800();
    ((T50D610Player*)g_6645c4->M_41F840())->M_4ADF40();
}

// 0x50D640 — open the 0x824-byte dialog (ctor 0x44D1B0 on this screen);
// one that failed to build (+0xDC) is deleted again: returns 0, else 1.
class T50D640Dlg {
public:
    T50D640Dlg(C_scr_sed* parent);    // 0x44D1B0
    virtual void Delete_00(int flags);
    char pad_04[0xdc - 4];
    int field_dc;                     // +0xDC error
    char pad_e0[0x824 - 0xe0];
};
MATCH_FUNC(0x50D640)
int C_scr_sed::M_50D640()
{
    T50D640Dlg* d = new T50D640Dlg(this);
    if (d && d->field_dc)
    {
        d->Delete_00(1);
        return 0;
    }
    return 1;
}

// 0x50D6D0 — "new scenario": with unsaved changes ask through the
// "NewSaveDialog", else start the new scenario directly.
MATCH_FUNC(0x50D6D0)
void C_scr_sed::New_50D6D0()
{
    if (Modified_514400())
        M_4A6040(0x2447, "NewSaveDialog", 0x1c2, 0x64);
    else
        g_6645c4->M_5BA080(0, 0);
}

// 0x50D710 — store the victory tab into the scenario (inverse of 0x50D960):
// mode from +0x8E0 and again from the +0xB9C toggles, score/time values, the
// +0xB54 toggle, the check buttons and their (clamped 1..100) edit values.
MATCH_FUNC(0x50D710)
void C_scr_sed::SaveVictory_50D710()
{
    switch (field_8e0)
    {
    case 1:
        field_eb4->scn_6c->SetMode_5C13A0(0);
        break;
    case 2:
        field_eb4->scn_6c->SetMode_5C13A0(1);
        break;
    case 3:
        field_eb4->scn_6c->SetMode_5C13A0(2);
        break;
    case 4:
        field_eb4->scn_6c->SetMode_5C13A0(3);
        break;
    default:
        field_eb4->scn_6c->SetMode_5C13A0(4);
        break;
    }
    field_eb4->scn_6c->SetScore_5C13D0(field_bb4->M_4B2A90());
    field_eb4->scn_6c->SetTime_5C13F0(field_bbc->M_4B2A90());
    if (field_b9c[0]->Get_4AF9F0())
        field_eb4->scn_6c->SetMode_5C13A0(0);
    else if (field_b9c[1]->Get_4AF9F0())
        field_eb4->scn_6c->SetMode_5C13A0(1);
    else if (field_b9c[2]->Get_4AF9F0())
        field_eb4->scn_6c->SetMode_5C13A0(2);
    else if (field_b9c[3]->Get_4AF9F0())
        field_eb4->scn_6c->SetMode_5C13A0(3);
    else
        field_eb4->scn_6c->SetMode_5C13A0(4);
    field_eb4->scn_6c->SetScore_5C13D0(field_bb4->M_4B2A90());
    field_eb4->scn_6c->SetTime_5C13F0(field_bbc->M_4B2A90());
    if (field_b54[1]->Get_4AF9F0())
        field_eb4->scn_6c->SetFlag_5C1360(1);
    else
        field_eb4->scn_6c->SetFlag_5C1360(0);
    if (field_b48->Get_4AF9F0())
        field_eb4->scn_6c->M_5C1590(1);
    else
        field_eb4->scn_6c->M_5C1590(0);
    int n = sub_5FD067(SEDCTL(field_b80)->Get_4B32E0());
    if (field_b4c->Get_4AF9F0())
    {
        if (n < 1)
            n = 1;
        else if (n > 100)
            n = 100;
        field_eb4->scn_6c->SetVal_5C15F0(n);
    }
    else
        field_eb4->scn_6c->SetVal_5C15F0(0);
    n = sub_5FD067(SEDCTL(field_b84)->Get_4B32E0());
    if (field_b50->Get_4AF9F0())
        field_eb4->scn_6c->SetVal_5C15D0(n);
    else
        field_eb4->scn_6c->SetVal_5C15D0(0);
}

// 0x50D960 — fill the victory tab from the scenario: victory mode (1..5),
// score/time drop-downs (defaults 900 / 9000), the two toggles and the three
// check buttons with their edit boxes, then refresh the scenario (0x5C1C30).
MATCH_FUNC(0x50D960)
void C_scr_sed::LoadVictory_50D960()
{
    char buf[20];
    switch (field_eb4->scn_6c->Mode_5C13C0())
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
    int v = field_eb4->scn_6c->Score_5C13E0();
    if (v)
        field_bb4->M_4B2810(field_bb4->M_4B2A10(v));
    else
        field_bb4->M_4B2810(field_bb4->M_4B2A10(0x384));
    v = field_eb4->scn_6c->Time_5C1400();
    if (v)
        field_bbc->M_4B2810(field_bbc->M_4B2A10(v));
    else
        field_bbc->M_4B2810(field_bbc->M_4B2A10(0x2328));
    if (field_eb4->scn_6c->Flag_5C1390())
        field_b54[1]->M_4AF870();
    else
        field_b54[0]->M_4AF870();
    if (field_eb4->scn_6c->Flag_5C19D0())
        field_b48->SetState_F4(1);
    else
        field_b48->SetState_F4(0);
    v = field_eb4->scn_6c->Val_5C19F0();
    if (v)
    {
        field_b4c->SetState_F4(1);
        sub_6087FE(v, buf, 10);
        SEDCTL(field_b80)->Set_4B3160(buf);
    }
    else
    {
        field_b4c->SetState_F4(0);
        SEDCTL(field_b80)->Set_4B3160("0");
    }
    v = field_eb4->scn_6c->Val_5C19E0();
    if (v)
    {
        field_b50->SetState_F4(1);
        sub_6087FE(v, buf, 10);
        SEDCTL(field_b84)->Set_4B3160(buf);
    }
    else
    {
        field_b50->SetState_F4(0);
        SEDCTL(field_b84)->Set_4B3160("0");
    }
    field_eb4->scn_6c->M_5C1C30(1);
}

// 0x50DB40 — store player's diplomacy row (ally / neutral / enemy toggles
// -> 0/1/3) and the allied-victory check into the scenario and the player.
class T50DB40Scn {
public:
    void SetDip_5C14A0(int player, int other, int state);
    int GetDip_5C14E0(int player, int other);
    void SetAllied_5C1610(int player, int v);
    int GetAllied_5C1A20(int player);
};
class T50DB40Player {
public:
    void SetAllied_4AD420(int v);
};
MATCH_FUNC(0x50DB40)
void C_scr_sed::M_50DB40(int player)
{
    if (player >= 0)
    {
        for (int i = 0; i < 8; i++)
        {
            if (SEDCTL(field_ccc[i][0])->Get_4AF9F0() == 1)
                ((T50DB40Scn*)field_eb4->scn_6c)->SetDip_5C14A0(player, i, 0);
            else if (SEDCTL(field_ccc[i][1])->Get_4AF9F0() == 1)
                ((T50DB40Scn*)field_eb4->scn_6c)->SetDip_5C14A0(player, i, 1);
            else if (SEDCTL(field_ccc[i][2])->Get_4AF9F0() == 1)
                ((T50DB40Scn*)field_eb4->scn_6c)->SetDip_5C14A0(player, i, 3);
        }
        int v = SEDCTL(field_d2c[player])->Get_4AF9F0();
        ((T50DB40Scn*)field_eb4->scn_6c)->SetAllied_5C1610(player, v);
        ((T50DB40Player*)field_eb4->players_4c[player + 1])->SetAllied_4AD420(v);
    }
}

// 0x50DC00 — show player's diplomacy row and allied-victory check.
MATCH_FUNC(0x50DC00)
void C_scr_sed::M_50DC00(int player)
{
    if (player >= 0)
    {
        for (int i = 0; i < 8; i++)
        {
            int d = ((T50DB40Scn*)field_eb4->scn_6c)->GetDip_5C14E0(player, i);
            if (d == 0)
                SEDCTL(field_ccc[i][0])->M_4AF870();
            else if (d == 1)
                SEDCTL(field_ccc[i][1])->M_4AF870();
            else if (d == 3)
                SEDCTL(field_ccc[i][2])->M_4AF870();
            SEDCTL(field_d2c[i])->SetState_F4(0);
        }
        SEDCTL(field_d2c[player])->SetState_F4(((T50DB40Scn*)field_eb4->scn_6c)->GetAllied_5C1A20(player));
    }
}

// 0x50E2C0 — build every editor control (map, terrain, players, units,
// diplomacy, victory, triggers ... tabs) on the +0x914 child panel, set their
// help texts and radio groups, the tab rings and the unit-button shapes; any
// failed creation returns early, a failed shape/panel load sets field_dc.
MATCH_FUNC(0x50E2C0)
void C_scr_sed::Setup_50E2C0()
{
#ifndef MATCHED_NATIVE
    C_vt621F6C* tab4[4];
    C_vt621F6C* tab[12];
    char name[100];
    char num[140];
    int* color;
    int i;
    if (!M_506290(this, field_918, 0x271a, 1))
        return;
    ((S4A2100*)field_918[0])->SetE8_4A21B0(0x7724, -1);
    if (!M_506290(this, &field_918[1], 0x271b, 1))
        return;
    ((S4A2100*)field_918[1])->SetE8_4A21B0(0x7725, -1);
    if (!M_506290(this, &field_918[2], 0x271c, 1))
        return;
    ((S4A2100*)field_918[2])->SetE8_4A21B0(0x7726, -1);
    if (!M_506290(this, &field_918[3], 0x271d, 1))
        return;
    ((S4A2100*)field_918[3])->SetE8_4A21B0(0x7727, -1);
    if (!M_506290(this, &field_918[4], 0x2722, 1))
        return;
    ((S4A2100*)field_918[4])->SetE8_4A21B0(0x772c, -1);
    if (!M_506290(this, &field_918[5], 0x2723, 1))
        return;
    ((S4A2100*)field_918[5])->SetE8_4A21B0(0x772d, -1);
    if (!M_506290(this, &field_918[6], 0x2721, 1))
        return;
    ((S4A2100*)field_918[6])->SetE8_4A21B0(0x772b, -1);
    if (!M_506290(this, &field_918[7], 0x271f, 1))
        return;
    ((S4A2100*)field_918[7])->SetE8_4A21B0(0x7729, -1);
    if (!M_506290(this, &field_918[8], 0x2720, 1))
        return;
    ((S4A2100*)field_918[8])->SetE8_4A21B0(0x772a, -1);
    if (!M_506290(this, &field_918[9], 0x2725, 1))
        return;
    ((S4A2100*)field_918[9])->SetE8_4A21B0(0x772e, -1);
    for (i = 0; i < 10; i++)
    {
        ((S4AF400*)field_918[i])->M_4AF400((int*)field_918, 10);
        field_918[i]->slot_05(1);
    }
    if (!M_506290(this, &field_940, 0x2724, 0))
        return;
    ((S4A2100*)field_940)->SetE8_4A21B0(0x77b0, -1);
    field_940->slot_05(1);
    if (!M_506290(this, &field_944, 0xfa9, 0))
        return;
    field_944->slot_05(0);
    if (!M_5063B0(field_914, &field_960, 0x29a6))
        return;
    if (!M_513A00(field_914, field_948))
        return;
    ((S4A2100*)field_948[0])->SetE8_4A21B0(0x7733, -1);
    if (!M_513A00(field_914, &field_948[1]))
        return;
    ((S4A2100*)field_948[1])->SetE8_4A21B0(0x7734, -1);
    if (!M_513A00(field_914, &field_948[2]))
        return;
    ((S4A2100*)field_948[2])->SetE8_4A21B0(0x7735, -1);
    if (!M_5063B0(field_914, &field_954, 0x299c))
        return;
    if (!M_5063B0(field_914, &field_958, 0x299d))
        return;
    if (!M_5063B0(field_914, &field_95c, 0x299e))
        return;
    if (!M_5063B0(field_914, &field_964, 0x299f))
        return;
    if (!M_5064B0(field_914, &field_968))
        return;
    ((S4A2100*)field_968)->SetE8_4A21B0(0x773a, -1);
    if (!((S4A4570*)this)->M_4A4570(field_908, &field_990, 0x29a5, 0, 0,
                  ((S5C07A0*)this)->Get_5C07A0(),
                  ((S5C05A0*)this)->Get_5C05A0() - 200, 1, 1, 1, 0))
        return;
    field_990->slot_05(0);
    if (!M_5063B0(field_914, &field_96c, 0x29a0))
        return;
    if (!M_5064B0(field_914, &field_970))
        return;
    ((S4A2100*)field_970)->SetE8_4A21B0(0x7736, -1);
    if (!M_5063B0(field_914, &field_974, 0x29a1))
        return;
    if (!M_5064B0(field_914, &field_978))
        return;
    ((S4A2100*)field_978)->SetE8_4A21B0(0x7737, -1);
    if (!M_5063B0(field_914, &field_97c, 0x29a2))
        return;
    if (!M_506450(field_914, &field_980, "0", 5, 3, 0, 0))
        return;
    ((S4A2100*)field_980)->SetE8_4A21B0(0x7738, -1);
    if (!M_5063B0(field_914, &field_984, 0x29a3))
        return;
    if (!M_506400(field_914, &field_988, "0"))
        return;
    if (!M_506290(field_914, &field_98c, 0x29a4, 0))
        return;
    ((S4A2100*)field_98c)->SetE8_4A21B0(0x7739, -1);
    for (i = 0; i < 3; i++)
        ((S4AF400*)field_948[i])->M_4AF400((int*)field_948, 3);
    if (!M_5063B0(field_914, &field_a1c, 0x29a7))
        return;
    if (!M_5064B0(field_914, &field_a20))
        return;
    ((S4A2100*)field_a20)->SetE8_4A21B0(0x773b, -1);
    if (!M_5063B0(field_914, &field_994, 0x29af))
        return;
    if (!M_5063B0(field_914, &field_9ec, 0x29bc))
        return;
    if (!M_513A00(field_914, field_998))
        return;
    ((S4A2100*)field_998[0])->SetE8_4A21B0(0x773d, -1);
    if (!M_513A00(field_914, &field_998[1]))
        return;
    ((S4A2100*)field_998[1])->SetE8_4A21B0(0x773e, -1);
    if (!M_513A00(field_914, &field_998[2]))
        return;
    ((S4A2100*)field_998[2])->SetE8_4A21B0(0x773f, -1);
    if (!M_513A00(field_914, &field_998[3]))
        return;
    ((S4A2100*)field_998[3])->SetE8_4A21B0(0x7740, -1);
    if (!M_513A00(field_914, &field_998[4]))
        return;
    ((S4A2100*)field_998[4])->SetE8_4A21B0(0x7741, -1);
    if (!M_5063B0(field_914, &field_9ac, 0x29b0))
        return;
    if (!M_5063B0(field_914, &field_9b0, 0x29b1))
        return;
    if (!M_5063B0(field_914, &field_9b4, 0x29b2))
        return;
    if (!M_5063B0(field_914, &field_9b8, 0x29b3))
        return;
    if (!M_5063B0(field_914, &field_9bc, 0x29b4))
        return;
    if (!M_5063B0(field_914, &field_9c0, 0x29b9))
        return;
    if (!M_513A00(field_914, field_9c4))
        return;
    ((S4A2100*)field_9c4[0])->SetE8_4A21B0(0x7742, -1);
    if (!M_513A00(field_914, &field_9c4[1]))
        return;
    ((S4A2100*)field_9c4[1])->SetE8_4A21B0(0x7743, -1);
    if (!M_513A00(field_914, &field_9c4[2]))
        return;
    ((S4A2100*)field_9c4[2])->SetE8_4A21B0(0x7744, -1);
    if (!M_513A00(field_914, &field_9c4[3]))
        return;
    ((S4A2100*)field_9c4[3])->SetE8_4A21B0(0x7747, -1);
    if (!M_513A00(field_914, &field_9c4[4]))
        return;
    ((S4A2100*)field_9c4[4])->SetE8_4A21B0(0x7748, -1);
    if (!M_5063B0(field_914, &field_9d8, 0x271a))
        return;
    if (!M_5063B0(field_914, &field_9dc, 0x2987))
        return;
    if (!M_5063B0(field_914, &field_9e0, 0x29ba))
        return;
    if (!M_5063B0(field_914, &field_9e4, 0x29bd))
        return;
    if (!M_5063B0(field_914, &field_9e8, 0x29be))
        return;
    if (!M_507100(field_914, &field_9f0, &field_9f4))
        return;
    ((S4A2100*)field_9f0)->SetE8_4A21B0(0x7745, -1);
    if (!M_506290(field_914, &field_9f8, 0x29bb, 0))
        return;
    ((S4A2100*)field_9f8)->SetE8_4A21B0(0x77dd, -1);
    if (!M_506290(field_914, &field_9fc, 0x29c4, 0))
        return;
    ((S4A2100*)field_9fc)->SetE8_4A21B0(0x77df, -1);
    if (!M_506290(field_914, &field_a00, 0x29c5, 0))
        return;
    ((S4A2100*)field_a00)->SetE8_4A21B0(0x77de, -1);
    if (!M_506290(field_914, &field_a04, 0x29c6, 0))
        return;
    ((S4A2100*)field_a04)->SetE8_4A21B0(0x77e0, -1);
    if (!M_506290(field_914, &field_a08, 0x29c7, 0))
        return;
    ((S4A2100*)field_a08)->SetE8_4A21B0(0x77e1, -1);
    if (!M_5063B0(field_914, &field_a0c, 0x29c8))
        return;
    if (!M_506290(field_914, &field_a10, 0x29cc, 0))
        return;
    ((S4A2100*)field_a10)->SetE8_4A21B0(0x77e2, -1);
    ((S48SetBulk*)field_a10)->SetInt_48A850(3);
    field_a10->M_4AF490(2);
    ((S4AF720*)field_a10)->M_4AF720(0, 0x29cc);
    ((S4AF720*)field_a10)->M_4AF720(1, 0x29ca);
    field_a10->SetState_F4(0);
    if (!M_5063B0(field_914, &field_a18, 0x29cb))
        return;
    if (!M_5064B0(field_914, &field_a14))
        return;
    ((S4A2100*)field_a14)->SetE8_4A21B0(0x77e3, -1);
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_998[i])->M_4AF400((int*)field_998, 5);
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_9c4[i])->M_4AF400((int*)field_9c4, 5);
    if (!M_513A00(field_914, field_aa8))
        return;
    ((S4A2100*)field_aa8[0])->SetE8_4A21B0(0x775c, -1);
    if (!M_513A00(field_914, &field_aa8[1]))
        return;
    ((S4A2100*)field_aa8[1])->SetE8_4A21B0(0x775b, -1);
    if (!M_513A00(field_914, &field_aa8[2]))
        return;
    ((S4A2100*)field_aa8[2])->SetE8_4A21B0(0x775d, -1);
    if (!M_513A00(field_914, &field_aa8[3]))
        return;
    ((S4A2100*)field_aa8[3])->SetE8_4A21B0(0x775e, -1);
    if (!M_513A00(field_914, &field_aa8[4]))
        return;
    ((S4A2100*)field_aa8[4])->SetE8_4A21B0(0x775a, -1);
    if (!M_5063B0(field_914, &field_abc, 0x2777))
        return;
    if (!M_5063B0(field_914, &field_ac0, 0x2778))
        return;
    if (!M_5063B0(field_914, &field_ac4, 0x2779))
        return;
    if (!M_5063B0(field_914, &field_ac8, 0x277a))
        return;
    if (!M_5063B0(field_914, &field_acc, 0x277c))
        return;
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_aa8[i])->M_4AF400((int*)field_aa8, 5);
    field_aa8[0]->M_4AF870();
    if (!M_507100(this, &field_ad0, &field_ad4))
        return;
    ((S4A2100*)field_ad0)->SetE8_4A21B0(0x775f, -1);
    ((S4A1E50*)field_ad0)->M_4A1E50(1, 0);
    if (!M_507100(field_914, &field_ae0, &field_aec))
        return;
    ((S4A2100*)field_ae0)->SetE8_4A21B0(0x775f, -1);
    ((S4A1E50*)field_ae0)->M_4A1E50(2, 0);
    if (!M_5063B0(field_914, &field_adc, 0x277d))
        return;
    if (!M_506290(field_914, &field_ae4, 0, 1))
        return;
    if (!M_5063B0(field_914, &field_ae8, 0x277e))
        return;
    for (i = 0; i < 9; i++)
    {
        if (!M_506290(field_914, &field_af0[i], 0, 1))
            return;
    }
    if (!M_5064B0(field_914, &field_aa4))
        return;
    ((S4A2100*)field_aa4)->SetE8_4A21B0(0x7760, -1);
    color = (int*)g_6645c4->Entry_41F6A0(10);
    if (!M_513A00(this, field_b14))
        return;
    ((S4A2100*)field_b14[0])->SetE8_4A21B0(0x7761, -1);
    ((S4AF720*)field_b14[0])->M_4AF720(0, 0x277f);
    field_b14[0]->M_5AED50(3);
    field_b14[0]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_513A00(this, &field_b14[1]))
        return;
    ((S4A2100*)field_b14[1])->SetE8_4A21B0(0x7762, -1);
    ((S4AF720*)field_b14[1])->M_4AF720(0, 0x2780);
    field_b14[1]->M_5AED50(3);
    field_b14[1]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_513A00(this, &field_b14[2]))
        return;
    ((S4A2100*)field_b14[2])->SetE8_4A21B0(0x7763, -1);
    ((S4AF720*)field_b14[2])->M_4AF720(0, 0x2782);
    field_b14[2]->M_5AED50(3);
    field_b14[2]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_513A00(this, &field_b14[3]))
        return;
    ((S4A2100*)field_b14[3])->SetE8_4A21B0(0x7764, -1);
    ((S4AF720*)field_b14[3])->M_4AF720(0, 0x2781);
    field_b14[3]->M_5AED50(3);
    field_b14[3]->M_4AF7D0(color[0], color[1], color[2]);
    ((S4AF400*)field_b14[0])->M_4AF400((int*)field_b14, 4);
    ((S4AF400*)field_b14[1])->M_4AF400((int*)field_b14, 4);
    ((S4AF400*)field_b14[2])->M_4AF400((int*)field_b14, 4);
    ((S4AF400*)field_b14[3])->M_4AF400((int*)field_b14, 4);
    field_b14[0]->M_4AF870();
    field_8f0 = 1;
    field_b28 = new T51E7F0Entry("btnunit.shp", 0xc62a);
    if (!field_b28 || !field_b28->valid_14)
    {
        field_dc = 1;
        return;
    }
    for (i = 1; i <= 4; i++)
    {
        sub_5FCE14(name, "ico_bld%d.shp", i);
        field_b2c[i] = new T51E7F0Entry(name, i + 0xc610);
        if (!field_b2c[i] || !field_b2c[i]->valid_14)
        {
            field_dc = 1;
            return;
        }
    }
    field_b2c[0] = field_b2c[1];
    color = (int*)g_6645c4->Entry_41F6A0(10);
    field_b40 = new T523A40Panel(field_20, field_914, color[0], color[1], color[2],
                                 field_b28, field_b2c, 0);
    if (!field_b40 || field_b40->field_dc)
    {
        field_dc = 1;
        return;
    }
    field_b40->slot_05(0);
    ((S4A1E50*)field_b40)->M_4A1E50(2, 0);
    ((S4A1E50*)field_aa4)->M_4A1E50(1, 0);
    if (!M_5063B0(field_914, &field_a24, 0x2864))
        return;
    if (!M_5063B0(field_914, &field_a80, 0x2815))
        return;
    ((S4A1E50*)field_a80)->M_4A1E50(1, 0);
    if (!M_5064B0(field_914, &field_a30))
        return;
    ((S4A2100*)field_a30)->SetE8_4A21B0(0x7756, -1);
    M_513700(0);
    ((S4A1E50*)field_a30)->M_4A1E50(1, 0);
    if (!M_5064B0(field_914, &field_a28))
        return;
    ((S4A2100*)field_a28)->SetE8_4A21B0(0x774a, -1);
    if (!M_5064B0(field_914, &field_a2c))
        return;
    ((S4A2100*)field_a2c)->SetE8_4A21B0(0x774b, -1);
    if (!M_5063B0(field_914, field_a38, 0x280b))
        return;
    if (!M_5063B0(field_914, &field_a38[1], 0x280c))
        return;
    if (!M_5063B0(field_914, &field_a38[2], 0x280d))
        return;
    if (!M_5063B0(field_914, &field_a38[3], 0x280e))
        return;
    for (i = 0; i < 4; i++)
    {
        if (!M_506450(field_914, &field_a54[i], "0", 5, 3, 0, 0))
            return;
    }
    ((S4A2100*)field_a54[0])->SetE8_4A21B0(0x774c, 1);
    ((S4A2100*)field_a54[1])->SetE8_4A21B0(0x774d, 1);
    ((S4A2100*)field_a54[2])->SetE8_4A21B0(0x774f, 1);
    ((S4A2100*)field_a54[3])->SetE8_4A21B0(0x774e, 1);
    if (!M_5063B0(field_914, &field_a70, 0x280a))
        return;
    if (!M_506450(field_914, &field_a74, "", 0x1c, 0, 1, 1))
        return;
    ((S4A2100*)field_a74)->SetE8_4A21B0(0x7750, 1);
    if (!M_5063B0(field_914, &field_a94, 0x2a3a))
        return;
    if (!M_506450(field_914, &field_a98, "", 0xa, 3, 0, 0))
        return;
    ((S4A2100*)field_a98)->SetE8_4A21B0(0x77e6, -1);
    if (!M_5063B0(field_914, field_a78, 0x2810))
        return;
    if (!M_5063B0(field_914, &field_a78[1], 0x2811))
        return;
    for (i = 0; i < 2; i++)
    {
        if (!M_5064B0(field_914, &field_a84[i]))
            return;
    }
    ((S4A2100*)field_a84[0])->SetE8_4A21B0(0x7751, -1);
    ((S4A2100*)field_a84[1])->SetE8_4A21B0(0x7752, -1);
    if (!M_5064B0(field_914, &field_a8c))
        return;
    ((S4A2100*)field_a8c)->SetE8_4A21B0(0x7755, -1);
    if (!M_5064B0(field_914, &field_a9c))
        return;
    ((S4A2100*)field_a9c)->SetE8_4A21B0(0x77e5, -1);
    if (!M_5063B0(field_914, &field_a90, 0x2812))
        return;
    if (!M_5063B0(field_914, &field_aa0, 0x2818))
        return;
    tab[0] = field_a54[0];
    tab[1] = field_a54[1];
    tab[2] = field_a54[2];
    tab[3] = field_a54[3];
    tab[4] = field_a74;
    tab[5] = field_a98;
    slot54_4A1FF0(tab, 6);
    if (!M_513970(field_914, &field_b48))
        return;
    ((S4A2100*)field_b48)->SetE8_4A21B0(0x7768, -1);
    if (!M_513970(field_914, &field_b4c))
        return;
    ((S4A2100*)field_b4c)->SetE8_4A21B0(0x776a, -1);
    if (!M_513970(field_914, &field_b50))
        return;
    ((S4A2100*)field_b50)->SetE8_4A21B0(0x776c, -1);
    if (!M_513A00(field_914, field_b54))
        return;
    ((S4A2100*)field_b54[0])->SetE8_4A21B0(0x7765, -1);
    if (!M_513A00(field_914, &field_b54[1]))
        return;
    ((S4A2100*)field_b54[1])->SetE8_4A21B0(0x7767, -1);
    for (i = 0; i < 2; i++)
        ((S4AF400*)field_b54[i])->M_4AF400((int*)field_b54, 2);
    field_b54[0]->M_4AF870();
    if (!M_5063B0(field_914, &field_b68, 0x288a))
        return;
    if (!M_5063B0(field_914, &field_b6c, 0x288b))
        return;
    if (!M_5063B0(field_914, &field_b60, 0x288c))
        return;
    if (!M_5063B0(field_914, &field_b64, 0x288d))
        return;
    if (!M_5063B0(field_914, &field_b5c, 0x10e0))
        return;
    if (!M_5063B0(field_914, &field_b70, 0x10e1))
        return;
    if (!M_5063B0(field_914, &field_b74, 0x10e2))
        return;
    if (!M_5063B0(field_914, &field_b78, 0x10e7))
        return;
    if (!M_5063B0(field_914, &field_b7c, 0x10e4))
        return;
    if (!M_506450(field_914, &field_b80, " ", 3, 3, 0, 0))
        return;
    ((S4A2100*)field_b80)->SetE8_4A21B0(0x776f, -1);
    if (!M_506450(field_914, &field_b84, " ", 2, 3, 0, 0))
        return;
    ((S4A2100*)field_b84)->SetE8_4A21B0(0x776e, -1);
    tab[0] = field_b80;
    tab[1] = field_b84;
    slot54_4A1FF0(tab, 2);
    if (!M_5063B0(field_914, &field_b88, 0x10ec))
        return;
    if (!M_5063B0(field_914, &field_b8c, 0x10e1))
        return;
    if (!M_5063B0(field_914, &field_b90, 0x10ea))
        return;
    if (!M_5063B0(field_914, &field_b94, 0x10e9))
        return;
    if (!M_5063B0(field_914, &field_b98, 0x10eb))
        return;
    if (!M_513A00(field_914, field_b9c))
        return;
    ((S4A2100*)field_b9c[0])->SetE8_4A21B0(0x77ba, -1);
    if (!M_513A00(field_914, &field_b9c[1]))
        return;
    ((S4A2100*)field_b9c[1])->SetE8_4A21B0(0x77bb, -1);
    if (!M_513A00(field_914, &field_b9c[2]))
        return;
    ((S4A2100*)field_b9c[2])->SetE8_4A21B0(0x77bc, -1);
    if (!M_513A00(field_914, &field_b9c[3]))
        return;
    ((S4A2100*)field_b9c[3])->SetE8_4A21B0(0x77bd, -1);
    if (!M_513A00(field_914, &field_b9c[4]))
        return;
    ((S4A2100*)field_b9c[4])->SetE8_4A21B0(0x77be, -1);
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_b9c[i])->M_4AF400((int*)field_b9c, 5);
    field_b9c[1]->M_4AF870();
    if (!M_5063B0(field_914, &field_bb0, 0x10ea))
        return;
    if (!M_5064B0(field_914, &field_bb4))
        return;
    ((S4A2100*)field_bb4)->SetE8_4A21B0(0x77bf, -1);
    field_bb4->M_4B2AD0();
    field_bb4->M_4B2910("14000", 0x36b0);
    field_bb4->M_4B2910("13000", 0x32c8);
    field_bb4->M_4B2910("12000", 0x2ee0);
    field_bb4->M_4B2910("11000", 0x2af8);
    field_bb4->M_4B2910("10000", 0x2710);
    field_bb4->M_4B2910("9000", 0x2328);
    field_bb4->M_4B2910("8000", 0x1f40);
    field_bb4->M_4B2910("7000", 0x1b58);
    field_bb4->M_4B2910("6000", 0x1770);
    field_bb4->M_4B2910("5000", 0x1388);
    field_bb4->M_4B2910("4000", 0xfa0);
    if (!M_5063B0(field_914, &field_bb8, 0x10e9))
        return;
    if (!M_5064B0(field_914, &field_bbc))
        return;
    ((S4A2100*)field_bbc)->SetE8_4A21B0(0x77c0, -1);
    field_bbc->M_4B2AD0();
    field_bbc->M_4B2940(0x2634, 0x3a98);
    field_bbc->M_4B2940(0x2635, 0x32c8);
    field_bbc->M_4B2940(0x2636, 0x2af8);
    field_bbc->M_4B2940(0x2637, 0x2328);
    field_bbc->M_4B2940(0x2638, 0x1b58);
    field_bbc->M_4B2940(0x2639, 0x1388);
    field_bbc->M_4B2940(0x263a, 0xbb8);
    for (i = 0; i < 5; i++)
    {
        if (!M_513A00(field_914, &field_bc4[i]))
            return;
    }
    field_bf4 = 0;
    ((S4A2100*)field_bc4[0])->SetE8_4A21B0(0x7780, -1);
    ((S4A2100*)field_bc4[1])->SetE8_4A21B0(0x7781, -1);
    ((S4A2100*)field_bc4[2])->SetE8_4A21B0(0x7782, -1);
    ((S4A2100*)field_bc4[3])->SetE8_4A21B0(0x7783, -1);
    ((S4A2100*)field_bc4[4])->SetE8_4A21B0(0x7784, -1);
    if (!M_5063B0(field_914, &field_bec, 0x2a3a))
        return;
    if (!M_506450(field_914, &field_bf0, "", 6, 3, 0, 0))
        return;
    ((S4A2100*)field_bf0)->SetE8_4A21B0(0x7786, -1);
    if (!M_506450(field_914, &field_bc0, "", 0xfff, 7, 1, 1))
        return;
    ((S4A2100*)field_bc0)->SetE8_4A21B0(-1, -1);
    if (!M_5063B0(field_914, &field_bd8[0], 0x2a36))
        return;
    if (!M_5063B0(field_914, &field_bd8[1], 0x2a37))
        return;
    if (!M_5063B0(field_914, &field_bd8[2], 0x2a38))
        return;
    if (!M_5063B0(field_914, &field_bd8[3], 0x2a39))
        return;
    if (!M_5063B0(field_914, &field_bd8[4], 0x2a31))
        return;
    for (i = 0; i < 5; i++)
        ((S4AF400*)field_bc4[i])->M_4AF400((int*)field_bc4, 5);
    tab[0] = field_bc0;
    tab[1] = field_bf0;
    slot54_4A1FF0(tab, 2);
    if (!M_5063B0(field_914, &field_bf8[0], 0x2af9))
        return;
    if (!M_5063B0(field_914, &field_bf8[1], 0x2afa))
        return;
    if (!M_5063B0(field_914, &field_bf8[2], 0x2afb))
        return;
    if (!M_5063B0(field_914, &field_c04, 0x2afc))
        return;
    for (i = 0; i < 4; i++)
    {
        if (!M_5064B0(field_914, &field_c08[i]))
            return;
    }
    ((S4A2100*)field_c08[0])->SetE8_4A21B0(0x7788, -1);
    ((S4A2100*)field_c08[1])->SetE8_4A21B0(0x7789, -1);
    ((S4A2100*)field_c08[2])->SetE8_4A21B0(0x778a, -1);
    ((S4A2100*)field_c08[3])->SetE8_4A21B0(0x778b, -1);
    if (!M_5063B0(field_914, &field_c18, 0x2604))
        return;
    if (!M_513970(field_914, &field_c1c))
        return;
    ((S4A2100*)field_c1c)->SetE8_4A21B0(0x778d, -1);
    if (!M_506400(field_914, &field_c44, ""))
        return;
    if (!M_5064B0(field_914, &field_c20))
        return;
    ((S4A2100*)field_c20)->SetE8_4A21B0(0x778f, -1);
    for (i = 0; i < 3; i++)
    {
        if (!M_513A00(field_914, &field_c2c[i]))
            return;
        if (!M_5063B0(field_914, &field_c38[i], i + 0x32db))
            return;
    }
    for (i = 0; i < 3; i++)
        ((S4AF400*)field_c2c[i])->M_4AF400((int*)field_c2c, 3);
    ((S4A2100*)field_c2c[0])->SetE8_4A21B0(0x77f0, -1);
    ((S4A2100*)field_c2c[1])->SetE8_4A21B0(0x77f1, -1);
    ((S4A2100*)field_c2c[2])->SetE8_4A21B0(0x77f2, -1);
    if (!M_5063B0(field_914, &field_c24, 0x32da))
        return;
    if (!M_5064B0(field_914, &field_c28))
        return;
    ((S4A2100*)field_c28)->SetE8_4A21B0(0x77ed, -1);
    field_c28->M_4B2940(0x2bd4, 4);
    field_c28->M_4B2940(0x2bd3, 3);
    field_c28->M_4B2940(0x2bd2, 2);
    field_c28->M_4B2940(0x2bd1, 1);
    field_c28->M_4B2940(0x2bd0, 0);
    field_8fa = (short)g_6645c4->Get9BE_4219E0();
    if (!M_5063B0(field_914, &field_c48, 0x32de))
        return;
    if (!M_5063B0(field_914, &field_c4c, 0x32df))
        return;
    if (!M_507100(field_914, &field_c50, &field_c54))
        return;
    ((S4A2100*)field_c50)->SetE8_4A21B0(0x77e8, -1);
    if (!M_507100(field_914, &field_c58, &field_c5c))
        return;
    ((S4A2100*)field_c58)->SetE8_4A21B0(0x77e7, -1);
    if (!M_506290(field_914, &field_c60, 0x32e0, 0))
        return;
    ((S4A2100*)field_c60)->SetE8_4A21B0(0x77eb, -1);
    if (!M_506290(field_914, &field_c64, 0x32e1, 0))
        return;
    ((S4A2100*)field_c64)->SetE8_4A21B0(0x77ec, -1);
    if (!M_506290(field_914, &field_c68, 0x32e2, 0))
        return;
    ((S4A2100*)field_c68)->SetE8_4A21B0(0x77e9, -1);
    if (!M_506290(field_914, &field_c6c, 0x32e3, 0))
        return;
    ((S4A2100*)field_c6c)->SetE8_4A21B0(0x77ea, -1);
    if (!M_506290(field_914, &field_c70, 0x32e6, 0))
        return;
    ((S4A2100*)field_c70)->SetE8_4A21B0(0x77ee, -1);
    if (!M_506290(field_914, &field_c74, 0x32e7, 0))
        return;
    ((S4A2100*)field_c74)->SetE8_4A21B0(0x77ef, -1);
    for (i = 0; i < 8; i++)
    {
        sub_5FCE14(num, "%d", i + 1);
        if (!M_506400(field_914, &field_c98[i], num))
            return;
    }
    if (!M_5064B0(field_914, &field_cb8))
        return;
    ((S4A2100*)field_cb8)->SetE8_4A21B0(0x77a1, -1);
    for (i = 0; i < 8; i++)
    {
        if (!M_513A00(field_914, &field_ccc[i][0]))
            return;
        ((S4A2100*)field_ccc[i][0])->SetE8_4A21B0(0x77a3, -1);
        if (!M_513A00(field_914, &field_ccc[i][1]))
            return;
        ((S4A2100*)field_ccc[i][1])->SetE8_4A21B0(0x77a4, -1);
        if (!M_513A00(field_914, &field_ccc[i][2]))
            return;
        ((S4A2100*)field_ccc[i][2])->SetE8_4A21B0(0x77a5, -1);
        ((S4AF400*)field_ccc[i][0])->M_4AF400((int*)field_ccc[i], 3);
        ((S4AF400*)field_ccc[i][1])->M_4AF400((int*)field_ccc[i], 3);
        ((S4AF400*)field_ccc[i][2])->M_4AF400((int*)field_ccc[i], 3);
        field_ccc[i][1]->M_4AF870();
        if (!M_513970(field_914, &field_d2c[i]))
            return;
        ((S4A2100*)field_d2c[i])->SetE8_4A21B0(0x77a2, -1);
    }
    if (!M_5063B0(field_914, &field_cbc, 0x29cd))
        return;
    if (!M_5063B0(field_914, &field_cc0, 0x29ce))
        return;
    if (!M_5063B0(field_914, &field_cc4, 0x29cf))
        return;
    if (!M_5063B0(field_914, &field_cc8, 0x29d0))
        return;
    if (!M_5063B0(this, &field_d54, 0x29db))
        return;
    ((S4BB9E0*)field_d54)->M_4BB9E0(0, 0);
    if (!M_507100(this, &field_d4c, &field_d50))
        return;
    ((S4A2100*)field_d4c)->SetE8_4A21B0(0x77f6, -1);
    ((S4A1E50*)field_d4c)->M_4A1E50(1, 0);
    if (!M_506290(this, &field_d58, 0x29d5, 0))
        return;
    ((S4A2100*)field_d58)->SetE8_4A21B0(0x77f7, -1);
    if (!M_506290(this, &field_d5c, 0x29d6, 0))
        return;
    ((S4A2100*)field_d5c)->SetE8_4A21B0(0x77f8, -1);
    if (!M_506290(this, &field_d60, 0x29d7, 0))
        return;
    ((S4A2100*)field_d60)->SetE8_4A21B0(0x77f9, -1);
    if (!M_5062E0(this, &field_d64, "^", 0, 0, 0))
        return;
    ((S4A2100*)field_d64)->SetE8_4A21B0(0x77fa, -1);
    if (!M_5062E0(this, &field_d68, "v", 0, 0, 0))
        return;
    ((S4A2100*)field_d68)->SetE8_4A21B0(0x77fb, -1);
    if (!M_5063B0(this, &field_d74, 0x29dc))
        return;
    ((S4BB9E0*)field_d74)->M_4BB9E0(0, 0);
    ((S4BB9E0*)field_d74)->M_4BB9E0(0, 0);
    if (!M_507100(this, &field_d6c, &field_d70))
        return;
    ((S4A2100*)field_d6c)->SetE8_4A21B0(0x77fc, -1);
    ((S4A1E50*)field_d6c)->M_4A1E50(1, 0);
    if (!M_5062E0(this, &field_d78, "^", 0, 0, 0))
        return;
    ((S4A2100*)field_d78)->SetE8_4A21B0(0x77fd, -1);
    if (!M_5062E0(this, &field_d7c, "v", 0, 0, 0))
        return;
    ((S4A2100*)field_d7c)->SetE8_4A21B0(0x77fe, -1);
    if (!M_506290(this, &field_d80, 0x29d8, 0))
        return;
    ((S4A2100*)field_d80)->SetE8_4A21B0(0x77ff, -1);
    if (!M_506290(this, &field_d84, 0x29d9, 0))
        return;
    ((S4A2100*)field_d84)->SetE8_4A21B0(0x7800, -1);
    if (!M_506290(this, &field_d88, 0x29da, 0))
        return;
    ((S4A2100*)field_d88)->SetE8_4A21B0(0x7801, -1);
    if (!M_5063B0(field_914, &field_d8c, 0x29f7))
        return;
    if (!M_5064B0(field_914, &field_d90))
        return;
    ((S4A2100*)field_d90)->SetE8_4A21B0(0x7802, -1);
    if (!M_5063B0(field_914, &field_d94, 0x29df))
        return;
    if (!M_506450(field_914, &field_d98, "", 0xfff, 7, 1, 1))
        return;
    ((S4A2100*)field_d98)->SetE8_4A21B0(0x7803, -1);
    if (!M_5063B0(field_914, &field_d9c, 0x29e0))
        return;
    if (!M_506450(field_914, &field_da0, "", 0x14, 3, 0, 0))
        return;
    ((S4A2100*)field_da0)->SetE8_4A21B0(0x7804, -1);
    if (!M_5063B0(field_914, &field_da4, 0x29de))
        return;
    if (!M_506450(field_914, &field_da8, "", 0xfff, 0, 1, 1))
        return;
    ((S4A2100*)field_da8)->SetE8_4A21B0(0x7805, -1);
    color = (int*)g_6645c4->Entry_41F6A0(10);
    if (!M_5063B0(field_914, &field_dac, 0x29fe))
        return;
    if (!M_513A00(field_914, field_db0))
        return;
    ((S4A2100*)field_db0[0])->SetE8_4A21B0(0x7806, -1);
    ((S4AF720*)field_db0[0])->M_4AF720(0, 0x29ff);
    field_db0[0]->M_5AED50(3);
    field_db0[0]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_513A00(field_914, &field_db0[1]))
        return;
    ((S4A2100*)field_db0[1])->SetE8_4A21B0(0x7807, -1);
    ((S4AF720*)field_db0[1])->M_4AF720(0, 0x2a00);
    field_db0[1]->M_5AED50(3);
    field_db0[1]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_5063B0(field_914, &field_db8, 0x2a01))
        return;
    if (!M_513A00(field_914, field_dbc))
        return;
    ((S4A2100*)field_dbc[0])->SetE8_4A21B0(0x7808, -1);
    ((S4AF720*)field_dbc[0])->M_4AF720(0, 0x2a02);
    field_dbc[0]->M_5AED50(3);
    field_dbc[0]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_513A00(field_914, &field_dbc[1]))
        return;
    ((S4A2100*)field_dbc[1])->SetE8_4A21B0(0x7809, -1);
    ((S4AF720*)field_dbc[1])->M_4AF720(0, 0x2a03);
    field_dbc[1]->M_5AED50(3);
    field_dbc[1]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_5063B0(field_914, &field_dc8, 0x2a12))
        return;
    if (!M_506450(field_914, &field_dc4, "", 0xfff, 3, 0, 0))
        return;
    ((S4A2100*)field_dc4)->SetE8_4A21B0(0x780a, -1);
    if (!M_5063B0(field_914, &field_dcc, 0x2a11))
        return;
    if (!M_513A00(field_914, field_dd0))
        return;
    ((S4A2100*)field_dd0[0])->SetE8_4A21B0(0x780b, -1);
    ((S4AF720*)field_dd0[0])->M_4AF720(0, 0x2a02);
    field_dd0[0]->M_5AED50(3);
    field_dd0[0]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_513A00(field_914, &field_dd0[1]))
        return;
    ((S4A2100*)field_dd0[1])->SetE8_4A21B0(0x780c, -1);
    ((S4AF720*)field_dd0[1])->M_4AF720(0, 0x2a03);
    field_dd0[1]->M_5AED50(3);
    field_dd0[1]->M_4AF7D0(color[0], color[1], color[2]);
    if (!M_5063B0(field_914, &field_dd8, 0x29e1))
        return;
    if (!M_5064B0(field_914, &field_ddc))
        return;
    ((S4A2100*)field_ddc)->SetE8_4A21B0(0x780d, -1);
    if (!M_5063B0(field_914, &field_de0, 0x29e2))
        return;
    if (!M_5064B0(field_914, &field_de4))
        return;
    ((S4A2100*)field_de4)->SetE8_4A21B0(0x780e, -1);
    if (!M_5063B0(field_914, &field_de8, 0x29e3))
        return;
    if (!M_506450(field_914, &field_dec, "", 0xa, 3, 0, 0))
        return;
    ((S4A2100*)field_dec)->SetE8_4A21B0(0x780f, -1);
    if (!M_506290(field_914, &field_df0, 0x29e4, 0))
        return;
    ((S4A2100*)field_df0)->SetE8_4A21B0(0x7810, -1);
    if (!M_506290(field_914, &field_df4, 0x29e5, 0))
        return;
    ((S4A2100*)field_df4)->SetE8_4A21B0(0x7811, -1);
    if (!M_506290(field_914, &field_df8, 0x29fc, 0))
        return;
    ((S4A2100*)field_df8)->SetE8_4A21B0(0x7812, -1);
    if (!M_506290(field_914, &field_dfc, 0x29fd, 0))
        return;
    ((S4A2100*)field_dfc)->SetE8_4A21B0(0x7813, -1);
    if (!M_506290(field_914, &field_e00, 0x29e6, 0))
        return;
    ((S4A2100*)field_e00)->SetE8_4A21B0(0x7814, -1);
    if (!M_506290(field_914, &field_e04, 0x29e7, 0))
        return;
    ((S4A2100*)field_e04)->SetE8_4A21B0(0x7815, -1);
    if (!M_506290(field_914, &field_e08, 0x2a06, 0))
        return;
    ((S4A2100*)field_e08)->SetE8_4A21B0(0x7818, -1);
    if (!M_506290(field_914, &field_e0c, 0x2a07, 0))
        return;
    ((S4A2100*)field_e0c)->SetE8_4A21B0(0x7819, -1);
    if (!M_506290(field_914, &field_e10, 0x29e8, 0))
        return;
    ((S4A2100*)field_e10)->SetE8_4A21B0(0x7816, -1);
    if (!M_506290(field_914, &field_e14, 0x29e9, 0))
        return;
    ((S4A2100*)field_e14)->SetE8_4A21B0(0x7817, -1);
    if (!M_5063B0(field_914, &field_e18, 0x2a0c))
        return;
    if (!M_5064B0(field_914, &field_e1c))
        return;
    ((S4A2100*)field_e1c)->SetE8_4A21B0(0x781a, -1);
    if (!M_5063B0(field_914, &field_e20, 0x29ea))
        return;
    if (!M_5064B0(field_914, &field_e24))
        return;
    ((S4A2100*)field_e24)->SetE8_4A21B0(0x781b, -1);
    if (!M_5063B0(field_914, &field_e48, 0x29ee))
        return;
    if (!M_5064B0(field_914, &field_e4c))
        return;
    ((S4A2100*)field_e4c)->SetE8_4A21B0(0x781f, -1);
    if (!M_5063B0(field_914, &field_e50, 0x29f8))
        return;
    if (!M_5064B0(field_914, &field_e54))
        return;
    ((S4A2100*)field_e54)->SetE8_4A21B0(0x7820, -1);
    if (!M_5063B0(field_914, &field_e28, 0x29eb))
        return;
    if (!M_506450(field_914, &field_e2c, "", 0xa, 3, 0, 0))
        return;
    ((S4A2100*)field_e2c)->SetE8_4A21B0(0x781c, -1);
    if (!M_5063B0(field_914, &field_e30, 0x2a13))
        return;
    if (!M_506450(field_914, &field_e34, "", 1, 3, 0, 0))
        return;
    ((S4A2100*)field_e34)->SetE8_4A21B0(0x782a, -1);
    if (!M_5063B0(field_914, &field_e38, 0x29ec))
        return;
    if (!M_5064B0(field_914, &field_e3c))
        return;
    ((S4A2100*)field_e3c)->SetE8_4A21B0(0x781d, -1);
    if (!M_5063B0(field_914, &field_e40, 0x29ed))
        return;
    if (!M_5064B0(field_914, &field_e44))
        return;
    ((S4A2100*)field_e44)->SetE8_4A21B0(0x781e, -1);
    if (!M_5063B0(field_914, &field_e58, 0x29f6))
        return;
    if (!M_5064B0(field_914, &field_e5c))
        return;
    ((S4A2100*)field_e5c)->SetE8_4A21B0(0x7821, -1);
    if (!M_5063B0(field_914, &field_e60, 0x29f0))
        return;
    if (!M_5064B0(field_914, &field_e64))
        return;
    ((S4A2100*)field_e64)->SetE8_4A21B0(0x7822, -1);
    if (!M_5064B0(field_914, &field_e68))
        return;
    if (!M_5063B0(field_914, &field_e6c, 0x29fb))
        return;
    if (!M_506450(field_914, &field_e70, "", 0xa, 3, 0, 0))
        return;
    ((S4A2100*)field_e70)->SetE8_4A21B0(0x7823, -1);
    if (!M_5063B0(field_914, &field_e74, 0x29f1))
        return;
    if (!M_506450(field_914, &field_e78, "", 0x32, 7, 1, 1))
        return;
    ((S4A2100*)field_e78)->SetE8_4A21B0(0x7824, -1);
    if (!M_5063B0(field_914, &field_e7c, 0x29e0))
        return;
    if (!M_506450(field_914, &field_e80, "", 0x14, 3, 0, 0))
        return;
    ((S4A2100*)field_e80)->SetE8_4A21B0(0x7825, -1);
    if (!M_5063B0(field_914, &field_e84, 0x29f2))
        return;
    if (!M_5064B0(field_914, &field_e88))
        return;
    ((S4A2100*)field_e88)->SetE8_4A21B0(0x7826, -1);
    if (!M_5063B0(field_914, &field_e8c, 0x29f3))
        return;
    if (!M_5064B0(field_914, &field_e90))
        return;
    ((S4A2100*)field_e90)->SetE8_4A21B0(0x7827, -1);
    if (!M_5063B0(field_914, &field_e94, 0x2a14))
        return;
    if (!M_5064B0(field_914, &field_e98))
        return;
    ((S4A2100*)field_e98)->SetE8_4A21B0(0x782b, -1);
    if (!M_5063B0(field_914, &field_e9c, 0x2a04))
        return;
    if (!M_5064B0(field_914, &field_ea0))
        return;
    ((S4A2100*)field_ea0)->SetE8_4A21B0(0x7828, -1);
    if (!M_5063B0(field_914, &field_ea4, 0x2a05))
        return;
    if (!M_5064B0(field_914, &field_ea8))
        return;
    ((S4A2100*)field_ea8)->SetE8_4A21B0(0x7829, -1);
    if (!M_5063B0(field_914, &field_eac, 0x2a16))
        return;
    if (!M_5064B0(field_914, &field_eb0))
        return;
    ((S4A2100*)field_eb0)->SetE8_4A21B0(0x782c, -1);
    field_e64->M_4B27F0(1);
    FillFiles_5135E0(field_e64, (char*)(g_6645c4->field_24 + 0x125d), ".mp3", 1, 0, 0);
    field_e68->M_4B27F0(1);
    FillFiles_5135E0(field_e68, (char*)(g_6645c4->field_24 + 0x125d), ".wav", 0, 0, 0);
    for (i = 0; i < field_e68->M_4B26F0(); i++)
        field_e64->M_4B2910((char*)field_e68->M_4B2A70(i), field_e68->M_4B2AB0(i));
    field_e64->M_4B2810(0);
    ((S4AF400*)field_db0[0])->M_4AF400((int*)field_db0, 2);
    ((S4AF400*)field_db0[1])->M_4AF400((int*)field_db0, 2);
    ((S4AF400*)field_dbc[0])->M_4AF400((int*)field_dbc, 2);
    ((S4AF400*)field_dbc[1])->M_4AF400((int*)field_dbc, 2);
    ((S4AF400*)field_dd0[0])->M_4AF400((int*)field_dd0, 2);
    ((S4AF400*)field_dd0[1])->M_4AF400((int*)field_dd0, 2);
    tab4[0] = field_da8;
    tab4[1] = field_da0;
    tab4[2] = field_dc4;
    tab4[3] = field_d98;
    slot54_4A1FF0(tab4, 4);
    field_e34->slot_53(0, 0);
#endif
}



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
WIP_FUNC(0x511830)
void C_scr_sed::Layout_511830()
{
#ifndef MATCHED_NATIVE
    int i;
    int y;
    C_vt621F6C* below;
    int x;
    int h;
    int lh;
    int half;
    int vis;

    if (!field_908)
        return;
    for (i = 0; i < 5; i++)
        field_918[i]->slot_06(7, 2, 2, 2, 2, 50, 109, 22, 22, i == 0 ? 0 : (int)field_918[i - 1], 0, 0, 0);
    for (i = 5; i < 10; i++)
        field_918[i]->slot_06(7, 2, 2, 2, 2, 50, 109, 22, 22, i == 5 ? 0 : (int)field_918[i - 1], (int)field_918[i - 5], 0, 0);
    field_940->slot_06(9, 2, 5, 3, 3, 58, 58, 20, 40, 0, 0, 0, 0);
    field_944->slot_06(10, 5, 5, 5, 5, 20, 20, 20, 20, 0, 0, 0, 0);
    field_90c->slot_06(10, 0, 2, 0, 2, 230, 230, 135, 135, 0, 0, 0, 0);
    field_914->slot_06(8, 2, 2, 2, 2, 0, 0, 150, 150, 0, 0, (int)field_90c, 0);
    field_b14[0]->slot_06(8, 1, 1, 0, 1, 113, 113, 23, 23, 0, 0, 0, (int)field_b14[2]);
    field_b14[1]->slot_06(8, 1, 1, 1, 2, 114, 114, 23, 23, (int)field_b14[0], 0, 0, (int)field_b14[2]);
    field_b14[2]->slot_06(8, 1, 0, 0, 1, 113, 113, 23, 23, 0, (int)field_b14[0], 0, (int)field_914);
    field_b14[3]->slot_06(8, 1, 0, 1, 2, 114, 114, 23, 23, (int)field_b14[2], (int)field_b14[0], 0, (int)field_914);
    field_d88->slot_06(8, 1, 0, 1, 3, 225, 225, 22, 22, 0, 0, 0, (int)field_914);
    field_d80->slot_06(8, 1, 0, 0, 1, 112, 112, 22, 22, 0, 0, 0, (int)field_d88);
    field_d84->slot_06(8, 1, 0, 0, 1, 112, 112, 22, 22, (int)field_d80, 0, 0, (int)field_d88);
    below = 0;
    if (field_8d8 == 4) {
        field_ad0->slot_06(7, 0, 6, 0, 0, 250, 250, 0, 0, 0, (int)field_940, 0, (int)field_b14[0]);
        below = field_ad0;
        vis = ((S4BCE50*)below)->Get_4BCE50();
        if (field_ad0->M_4BCE40() > vis) {
            field_ad0->slot_06(7, 0, 6, 0, 1, 230, 230, 0, 0, 0, (int)field_940, 0, (int)field_b14[0]);
            field_ad4->slot_06(7, 1, 1, 1, 0, 20, 20, 0, 0, (int)field_ad0, (int)field_940, 0, (int)field_b14[0]);
            below = field_ad4;
        }
    } else if (field_8d8 == 10) {
        h = M_5C05A0() - 190;
        below = field_d54;
        field_d54->slot_06(7, 0, 10, 2, 0, 225, 225, 22, 22, 0, (int)field_940, 0, 0);
        lh = (h - 66) / 3;
        field_d4c->slot_06(7, 0, 0, 0, 1, 200, 200, 100, lh, 0, (int)below, 0, 0);
        half = field_d4c->M_5C05A0() / 2;
        field_d64->slot_06(7, 0, 0, 0, 1, 25, 25, half, half, (int)field_d4c, (int)field_d54, 0, (int)field_d68);
        field_d68->slot_06(7, 0, 1, 0, 1, 25, 25, half, half, (int)field_d4c, (int)field_d64, 0, (int)field_d5c);
        if (field_d4c->M_4BCE40() > ((S4BCE50*)field_d4c)->Get_4BCE50()) {
            field_d4c->slot_06(7, 0, 0, 0, 1, 200, 200, 100, lh, 0, (int)field_d54, 0, 0);
            field_d50->slot_06(7, 1, 0, 1, 0, 20, 20, 100, lh, (int)field_d4c, (int)field_d54, 0, 0);
            field_d64->slot_06(7, 0, 0, 0, 1, 25, 25, half, half, (int)field_d50, (int)field_d54, 0, (int)field_d68);
            field_d68->slot_06(7, 0, 1, 0, 1, 25, 25, half, half, (int)field_d50, (int)field_d64, 0, (int)field_d5c);
        }
        field_d58->slot_06(7, 0, 1, 0, 1, 75, 75, 22, 22, 0, (int)field_d4c, 0, 0);
        field_d5c->slot_06(7, 0, 1, 0, 1, 75, 75, 22, 22, (int)field_d58, (int)field_d4c, 0, 0);
        field_d60->slot_06(7, 0, 1, 0, 1, 75, 75, 22, 22, (int)field_d5c, (int)field_d4c, 0, 0);
        field_d74->slot_06(7, 0, 5, 0, 0, 225, 225, 22, 22, 0, (int)field_d58, 0, 0);
        field_d6c->slot_06(7, 0, 0, 0, 1, 200, 200, 100, h, 0, (int)field_d74, 0, (int)field_d80);
        half = field_d6c->M_5C05A0() / 2;
        field_d78->slot_06(7, 0, 0, 0, 1, 25, 25, half, half, (int)field_d6c, (int)field_d74, 0, (int)field_d7c);
        field_d7c->slot_06(7, 0, 1, 0, 1, 25, 25, half, half, (int)field_d6c, (int)field_d78, 0, (int)field_d80);
        if (field_d6c->M_4BCE40() > ((S4BCE50*)field_d6c)->Get_4BCE50()) {
            field_d6c->slot_06(7, 0, 0, 0, 1, 200, 200, 100, h, 0, (int)field_d74, 0, (int)field_d80);
            field_d70->slot_06(7, 1, 0, 1, 1, 20, 20, 100, h, (int)field_d6c, (int)field_d74, 0, (int)field_d80);
            field_d78->slot_06(7, 0, 0, 0, 1, 25, 25, half, half, (int)field_d70, (int)field_d74, 0, (int)field_d7c);
            field_d7c->slot_06(7, 0, 1, 0, 1, 25, 25, half, half, (int)field_d70, (int)field_d78, 0, (int)field_d80);
        }
    }
    field_908->slot_06(7, 1, 6, 0, 3, 0, 0, 0, 0, (int)below, (int)field_940, 0, (int)field_914);
    field_908->slot_08(2);
    field_910->slot_06(8, 4, 4, 4, 4, 0, 0, 50, 50, 0, 0, 0, 0);
    field_960->slot_07(4, 4, 120, 22);
    field_948[0]->slot_07(4, 22, 22, 22);
    field_948[1]->slot_07(4, 44, 22, 22);
    field_948[2]->slot_07(4, 66, 22, 22);
    field_954->slot_07(26, 22, 150, 22);
    field_958->slot_07(26, 44, 150, 22);
    field_95c->slot_07(26, 66, 150, 22);
    field_96c->slot_07(180, 4, 250, 22);
    field_970->slot_07(180, 22, 250, 22);
    field_974->slot_07(180, 48, 250, 22);
    field_978->slot_07(180, 66, 250, 22);
    field_964->slot_07(180, 48, 250, 22);
    field_968->slot_07(180, 66, 250, 22);
    field_97c->slot_07(26, 90, 150, 22);
    field_980->slot_07(26, 112, 60, 22);
    field_984->slot_07(26, 90, 150, 22);
    field_988->slot_07(26, 112, 60, 22);
    field_98c->slot_07(190, 96, 220, 38);
    field_9c0->slot_07(2, 1, 115, 20);
    field_9c4[0]->slot_07(2, 23, 25, 22);
    field_9c4[1]->slot_07(2, 45, 25, 22);
    field_9c4[2]->slot_07(2, 67, 25, 22);
    field_9c4[3]->slot_07(2, 89, 25, 22);
    field_9c4[4]->slot_07(2, 111, 25, 22);
    field_9d8->slot_07(27, 23, 130, 22);
    field_9dc->slot_07(27, 45, 130, 22);
    field_9e0->slot_07(27, 67, 130, 22);
    field_9e4->slot_07(27, 89, 130, 22);
    field_9e8->slot_07(27, 111, 130, 22);
    field_9f0->slot_07(158, 20, 200, 85);
    field_9ec->slot_07(158, 1, 200, 18);
    field_994->slot_07(360, 1, 110, 18);
    field_998[0]->slot_07(363, 20, 25, 20);
    field_998[1]->slot_07(363, 40, 25, 20);
    field_998[2]->slot_07(363, 60, 25, 20);
    field_998[3]->slot_07(363, 80, 25, 20);
    field_998[4]->slot_07(363, 100, 25, 20);
    field_9ac->slot_07(389, 20, 130, 20);
    field_9b0->slot_07(389, 40, 130, 20);
    field_9b4->slot_07(389, 60, 130, 20);
    field_9b8->slot_07(389, 80, 130, 20);
    field_9bc->slot_07(389, 100, 130, 20);
    field_a0c->slot_07(158, 1, 400, 18);
    ((C_pnl_txt*)field_a0c)->M_4BB9E0(0, 3);
    field_9f8->slot_07(158, 20, 400, 20);
    field_9fc->slot_07(158, 40, 200, 20);
    field_a00->slot_07(358, 40, 200, 20);
    field_a04->slot_07(158, 60, 200, 20);
    field_a08->slot_07(358, 60, 200, 20);
    field_a10->slot_07(158, 80, 400, 20);
    field_a18->slot_07(370, 108, 200, 18);
    field_a14->slot_07(370, 126, 150, 20);
    field_a1c->slot_07(158, 108, 200, 18);
    field_a20->slot_07(158, 126, 200, 20);
    field_a28->slot_07(4, 2, 150, 20);
    field_a24->slot_07(4, 30, 150, 20);
    field_a2c->slot_07(4, 52, 150, 22);
    field_a80->slot_07(4, 78, 170, 22);
    field_a30->slot_07(4, 100, 170, 22);
    C_vt621F6C** p = field_a54;
    for (x = 200; x < 350; x += 75)
        for (y = 22; y < 110; y += 44) {
            p[-7]->slot_07(x, y - 20, 70, 20);
            (*p)->slot_07(x, y, 70, 20);
            p++;
        }
    field_a70->slot_07(400, 2, 100, 20);
    field_a74->slot_07(400, 22, 125, 20);
    field_a94->slot_07(400, 48, 150, 20);
    field_a98->slot_07(400, 68, 125, 20);
    i = 0;
    for (y = 22; y < 110; y += 44) {
        field_a78[i]->slot_07(640, y - 20, 150, 20);
        field_a84[i]->slot_07(640, y, 150, 20);
        i++;
    }
    field_a90->slot_07(400, 92, 200, 18);
    field_a8c->slot_07(400, 110, 330, 22);
    field_aa0->slot_07(200, 92, 150, 20);
    field_a9c->slot_07(200, 110, 150, 20);
    field_b40->slot_06(8, 3, 3, 3, 3, 150, 150, 105, 105, 0, 0, 0, 0);
    field_aa4->slot_07(4, 4, 150, 22);
    field_ae0->slot_07(160, 22, 230, 90);
    field_adc->slot_07(160, 2, 230, 22);
    field_ae4->slot_07(160, 117, 20, 20);
    field_ae8->slot_07(180, 117, 210, 22);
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
    field_abc->slot_07(425, 4, 150, 22);
    field_ac0->slot_07(425, 29, 150, 22);
    field_ac4->slot_07(425, 54, 150, 22);
    field_ac8->slot_07(425, 79, 150, 22);
    field_acc->slot_07(425, 104, 150, 22);
    field_b5c->slot_07(14, 0, 180, 18);
    field_b9c[0]->slot_07(14, 18, 20, 18);
    field_b9c[1]->slot_07(14, 38, 20, 18);
    field_b9c[2]->slot_07(14, 58, 20, 18);
    field_b9c[3]->slot_07(14, 78, 20, 18);
    field_b9c[4]->slot_07(14, 98, 20, 18);
    field_b88->slot_07(34, 18, 150, 18);
    field_b8c->slot_07(34, 38, 150, 18);
    field_b90->slot_07(34, 58, 150, 18);
    field_b94->slot_07(34, 78, 150, 18);
    field_b98->slot_07(34, 98, 150, 18);
    field_bb0->slot_07(190, 18, 130, 18);
    field_bb4->slot_07(190, 40, 130, 22);
    field_bb8->slot_07(190, 18, 220, 18);
    field_bbc->slot_07(190, 40, 220, 22);
    field_b48->slot_07(190, 18, 20, 18);
    field_b4c->slot_07(190, 38, 20, 18);
    field_b50->slot_07(190, 58, 20, 18);
    field_b70->slot_07(210, 18, 150, 18);
    field_b74->slot_07(210, 38, 150, 18);
    field_b7c->slot_07(210, 58, 150, 18);
    field_b60->slot_07(370, 0, 120, 18);
    field_b80->slot_07(370, 38, 50, 18);
    field_b84->slot_07(370, 58, 50, 18);
    field_b54[0]->slot_07(430, 18, 20, 18);
    field_b54[1]->slot_07(430, 38, 20, 18);
    field_b68->slot_07(450, 18, 120, 18);
    field_b6c->slot_07(450, 38, 120, 18);
    i = 0;
    for (y = 8; y < 118; y += 22) {
        field_bc4[i]->slot_07(4, y, 30, 22);
        field_bd8[i]->slot_07(36, y, 200, 22);
        i++;
    }
    field_bc0->slot_06(7, 240, 24, 40, 4, 0, 0, 0, 0, 0, 0, 0, 0);
    field_bec->slot_07(330, 2, 150, 20);
    field_bf0->slot_07(240, 2, 90, 20);
    i = 0;
    for (y = 22; y < 154; y += 44) {
        field_bf8[i]->slot_07(4, y - 18, 220, 18);
        field_c08[i]->slot_07(4, y, 220, 22);
        i++;
    }
    field_c04->slot_07(250, 4, 220, 18);
    field_c08[3]->slot_07(250, 22, 220, 22);
    field_c20->slot_07(4, 2, 150, 20);
    field_c1c->slot_07(4, 30, 20, 20);
    field_c18->slot_07(24, 30, 150, 20);
    field_c24->slot_07(4, 53, 150, 20);
    field_c28->slot_07(4, 71, 150, 22);
    field_c70->slot_07(4, 103, 150, 22);
    field_c74->slot_07(4, 125, 150, 22);
    field_c2c[0]->slot_07(260, 2, 20, 20);
    field_c38[0]->slot_07(280, 2, 150, 20);
    field_c2c[1]->slot_07(440, 2, 20, 20);
    field_c38[1]->slot_07(460, 2, 150, 20);
    field_c2c[2]->slot_07(610, 2, 20, 20);
    field_c38[2]->slot_07(630, 2, 150, 20);
    field_c48->slot_07(260, 30, 240, 20);
    field_c4c->slot_07(550, 30, 240, 20);
    ((C_vt621F6C*)field_c50)->slot_07(260, 50, 240, 98);
    field_c58->slot_07(550, 50, 240, 98);
    field_c68->slot_07(510, 50, 30, 20);
    field_c6c->slot_07(510, 75, 30, 20);
    field_c60->slot_07(510, 100, 30, 20);
    field_c64->slot_07(510, 125, 30, 20);
    field_cb8->slot_07(4, 4, 150, 22);
    i = 0;
    for (x = 300; x < 548; x += 31) {
        field_c98[i]->slot_07(x, 28, 30, 22);
        field_ccc[i][0]->slot_07(x, 52, 26, 18);
        field_ccc[i][1]->slot_07(x, 72, 26, 18);
        field_ccc[i][2]->slot_07(x, 92, 26, 18);
        field_d2c[i]->slot_07(x, 112, 26, 18);
        i++;
    }
    field_cbc->slot_07(2, 52, 175, 22);
    field_cc0->slot_07(2, 72, 175, 22);
    field_cc4->slot_07(2, 92, 175, 22);
    field_cc8->slot_07(2, 112, 175, 22);
    field_da4->slot_07(2, 4, 175, 22);
    field_da8->slot_07(2, 26, 175, 22);
    field_d9c->slot_07(2, 48, 175, 22);
    field_da0->slot_07(2, 70, 175, 22);
    field_dc8->slot_07(2, 92, 175, 22);
    field_dc4->slot_07(2, 114, 175, 22);
    field_d94->slot_07(180, 2, 200, 22);
    field_d98->slot_07(180, 24, 200, 100);
    field_dcc->slot_07(390, 4, 180, 22);
    field_dd0[0]->slot_07(390, 26, 60, 22);
    field_dd0[1]->slot_07(450, 26, 60, 22);
    field_dac->slot_07(390, 48, 180, 22);
    field_db0[0]->slot_07(390, 70, 60, 22);
    field_db0[1]->slot_07(450, 70, 60, 22);
    field_db8->slot_07(390, 92, 180, 22);
    field_dbc[0]->slot_07(390, 114, 60, 22);
    field_dbc[1]->slot_07(450, 114, 60, 22);
    field_dd8->slot_07(4, 2, 200, 20);
    field_ddc->slot_07(4, 22, 200, 20);
    field_de0->slot_07(4, 2, 200, 20);
    field_de4->slot_07(4, 22, 200, 20);
    field_e60->slot_07(4, 60, 200, 20);
    field_e64->slot_07(4, 80, 200, 20);
    field_e68->slot_07(4, 80, 200, 20);
    field_e9c->slot_07(4, 60, 200, 20);
    field_ea0->slot_07(4, 80, 200, 20);
    field_e48->slot_07(4, 60, 200, 20);
    field_e4c->slot_07(4, 80, 200, 20);
    field_e38->slot_07(4, 60, 200, 20);
    field_e3c->slot_07(4, 80, 200, 20);
    field_e8c->slot_07(4, 60, 200, 20);
    field_e90->slot_07(4, 80, 200, 20);
    field_e94->slot_07(4, 60, 200, 20);
    field_e98->slot_07(4, 80, 200, 20);
    field_e58->slot_07(4, 60, 200, 20);
    field_e5c->slot_07(4, 80, 200, 20);
    field_e50->slot_07(4, 60, 200, 20);
    field_e54->slot_07(4, 80, 200, 20);
    field_e6c->slot_07(4, 103, 150, 20);
    field_e70->slot_07(4, 123, 90, 20);
    field_e20->slot_07(4, 103, 200, 20);
    field_e24->slot_07(4, 123, 200, 20);
    field_de8->slot_07(230, 2, 150, 20);
    field_dec->slot_07(230, 22, 90, 20);
    field_d8c->slot_07(230, 2, 150, 20);
    field_d90->slot_07(230, 22, 150, 20);
    field_eac->slot_07(230, 2, 150, 20);
    field_eb0->slot_07(230, 22, 150, 20);
    field_e40->slot_07(230, 45, 150, 20);
    field_e44->slot_07(230, 65, 150, 20);
    field_e74->slot_07(230, 45, 150, 20);
    field_e78->slot_07(230, 65, 330, 60);
    field_e18->slot_07(230, 60, 150, 20);
    field_e1c->slot_07(230, 80, 150, 20);
    field_ea4->slot_07(230, 103, 150, 20);
    field_ea8->slot_07(230, 123, 150, 20);
    field_e00->slot_07(385, 2, 175, 20);
    field_e04->slot_07(385, 22, 175, 20);
    field_e08->slot_07(385, 2, 175, 20);
    field_e0c->slot_07(385, 22, 175, 20);
    field_e84->slot_07(385, 2, 150, 20);
    field_e88->slot_07(385, 22, 150, 20);
    field_e7c->slot_07(385, 2, 120, 20);
    field_e80->slot_07(385, 22, 120, 20);
    field_e10->slot_07(385, 49, 175, 20);
    field_e14->slot_07(385, 69, 175, 20);
    field_df0->slot_07(385, 49, 175, 20);
    field_df4->slot_07(385, 69, 175, 20);
    field_df8->slot_07(385, 96, 175, 20);
    field_dfc->slot_07(385, 116, 175, 20);
    field_e28->slot_07(385, 96, 150, 20);
    field_e2c->slot_07(385, 116, 90, 20);
    field_e30->slot_07(510, 2, 90, 20);
    field_e34->slot_07(510, 22, 40, 20);
#endif
}
// 0x5135E0 — fill a drop-down with the files matching dir*ext (optionally
// prefixed by the "none" rows 0x2775/0x277B); keepExt==1 keeps the extension.
MATCH_FUNC(0x5135E0)
int C_scr_sed::FillFiles_5135E0(C_vt622744* list, const char* dir,
                                          const char* ext, char none1,
                                          char none2, char keepExt)
{
#ifndef MATCHED_NATIVE
    int extLen;
    T5135Find fd;
    char name[260];
    char spec[260];
    int count = 0;
    list->M_4B2AD0();
    if (none1)
        list->M_4B2940(0x2775, -1);
    if (none2)
        list->M_4B2940(0x277b, -1);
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
            list->M_4B2910(name, count);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
    return count;
#else
    return 0;
#endif
}

// 0x513700 — reload the +0xA30 drop-down with the five rows 0x1069..0x106D.
MATCH_FUNC(0x513700)
int C_scr_sed::M_513700(int unused)
{
    field_a30->M_4B2AD0();
    field_a30->M_4B2940(0x1069, 2);
    field_a30->M_4B2940(0x106a, 3);
    field_a30->M_4B2940(0x106b, 4);
    field_a30->M_4B2940(0x106c, 5);
    field_a30->M_4B2940(0x106d, 6);
    field_a30->M_4B2730(0);
    field_a30->slot_05(0);
    return 1;
}

// 0x513790 — re-seat the per-player controls for the current player count
// (+0xA2C + 1): enable the scenario's player slots, refill the player
// drop-downs ("none" + 0x2865.. rows) and re-select the edited player.
MATCH_FUNC(0x513790)
void C_scr_sed::M_513790()
{
    int n = field_a2c->M_4B29F0() + 1;
    int i;
    for (i = 0; i < field_eb4->player_count_48 - 1; i++)
        ((S4CE590*)field_eb4->scn_6c)->Set_4CE590(i, i < n);
    field_c20->M_4B2AD0();
    field_cb8->M_4B2AD0();
    field_a28->M_4B2AD0();
    field_aa4->M_4B2AD0();
    ((S4BD5E0*)field_ae0)->M_4BD5E0();
    field_d90->M_4B2AD0();
    field_e44->M_4B2AD0();
    field_aa4->M_4B2940(0x2776, 0);
    field_a28->M_4B2940(0x2776, 0);
    for (i = 0; i < n; i++)
    {
        field_aa4->M_4B2940(i + 0x2865, i + 1);
        field_c20->M_4B2940(i + 0x2865, i + 1);
        field_cb8->M_4B2940(i + 0x2865, i + 1);
        field_a28->M_4B2940(i + 0x2865, i + 1);
        field_d90->M_4B2940(i + 0x2865, i + 1);
        field_e44->M_4B2940(i + 0x2865, i + 1);
    }
    if (field_8f8 >= n)
        M_5099A0(n, 0, 0);
    field_c20->M_4B2810(field_8f8 - 1);
    field_c28->M_4B2810(field_c28->M_4B2A10(g_6645c4->Get9BE_4219E0()));
    field_cb8->M_4B2810(field_8f8 - 1);
    field_a28->M_4B2810(field_8f8);
    field_aa4->M_4B2810(field_8f8);
    field_d90->M_4B2810(field_8f8);
    field_e44->M_4B2810(field_8f8);
}

// 0x513970 / 0x513A00 — check / toggle button factories (0x4A4010 /
// 0x4A4270, font 1): mode 1, hidden, bevel colours when enabled.
class T513970Ez {
public:
    int M_4A4010(C_vt621F6C* parent, void* out, int x, int y, int w, int h,
                 int font, int id);
    int M_4A4270(C_vt621F6C* parent, void* out, int x, int y, int w, int h,
                 int font, int id);
};
MATCH_FUNC(0x513970)
int C_scr_sed::M_513970(C_vt621F6C* parent, void* out)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T513970Ez*)this)->M_4A4010(parent, out, 0, 0, 0, 0, 1, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->slot_05(0);
    if (field_320)
        (*o)->M_4AF930(3, field_328[0], field_328[1], field_328[2],
                       field_328[3], field_328[4], field_328[5]);
    return 1;
}

MATCH_FUNC(0x513A00)
int C_scr_sed::M_513A00(C_vt621F6C* parent, void* out)
{
    T506290Ctl** o = (T506290Ctl**)out;
    if (!((T513970Ez*)this)->M_4A4270(parent, out, 0, 0, 0, 0, 1, 0))
        return 0;
    (*o)->M_4A1E50(1, 0);
    (*o)->slot_05(0);
    if (field_320)
        (*o)->M_4AF930(3, field_328[0], field_328[1], field_328[2],
                       field_328[3], field_328[4], field_328[5]);
    return 1;
}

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
MATCH_FUNC(0x513A90)
int C_scr_sed::Setup_513A90(int load, int unused, int mode, int w, int h, int progress)
{
#ifndef MATCHED_NATIVE
    TSedSetup s;
    int civ;
    int i;
    int ok;
    int useScn;
    field_900 = 0;
    if (g_6645c4->field_41c == 0)
    {
        if (progress)
            g_6645c4->M_5B44D0(0x44d, 0, -1, 0);
        if (!g_6645c4->M_5B57F0())
        {
            if (progress)
                g_6645c4->M_5B4520();
            return 0;
        }
    }
    field_eb4 = (T514World*)g_6645c4->field_41c;
    if (progress)
    {
        if (!load)
            g_6645c4->M_5B44D0(0x44e, 0, -1, 0);
        else
            g_6645c4->M_5B44D0(0x44f, 0, -1, 0);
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
        if (civ >= field_eb4->entry_count_50)
            civ = 1;
        M_506270(s.names_0[i], 0x2865 + i, 0x41);
        s.flags_249[i] = 0;
        s.civs_252[i] = (unsigned char)civ;
        s.ids_25c[i] = -1;
        s.index_270[i] = i;
    }
    s.index_270[i] = i;
    s.f_3b0 = 0;
    if (g_6645c4->field_80)
        ((TSedMusic*)g_6645c4->field_80)->busy_5 = 1;
    ok = ((C_vt62D238*)field_eb4)->Start_0ec(&s, mode);
    if (ok && field_eb4->player_count_48 < 8)
    {
        ok = 0;
        ((C_vt62D238*)field_eb4)->slot_0cc();
    }
    if (g_6645c4->field_80)
        ((TSedMusic*)g_6645c4->field_80)->busy_5 = 0;
    useScn = 0;
    if (load)
        useScn = 1;
    for (i = 0; i < g_6645c4->field_41c->player_count_48; i++)
    {
        if (useScn == 1)
        {
            int k = i == 0 ? 8 : i - 1;
            int c = ((S4CEDA0*)field_eb4->scn_6c)->Get_4CEDA0(k);
            if (c < 0 || c > g_6645c4->field_41c->entry_count_50)
                c = 1;
            SetCiv_5145C0(i, c);
            SetAge_514730(i, field_eb4->scn_6c->Age_5C1A40(k));
        }
        else
        {
            SetCiv_5145C0(i, g_6645c4->field_41c->players_4c[i]->civ_155);
            SetAge_514730(i, 3);
        }
    }
    if (ok && field_a2c)
    {
        int j;
        for (j = 0; j < 8; j++)
        {
            if (!((C_cluster_4CED80*)field_eb4->scn_6c)->Get_4CEDC0(j))
                break;
        }
        if (j < 8 && j > 0)
            field_a2c->M_4B2810(j - 1);
        M_513790();
    }
    return ok;
#else
    return 0;
#endif
}

// 0x513DB0 — "open scenario": with unsaved changes ask through the
// "OpenSaveDialog", else build the open dialog (0x800 bytes, ctor 0x51BB40)
// and show "Scenario Editor Open".
class T513DB0Open {
public:
    T513DB0Open();                // 0x51BB40
    char pad_00[0x800];
};
MATCH_FUNC(0x513DB0)
void C_scr_sed::Open_513DB0()
{
    if (Modified_514400())
    {
        M_4A6040(0x2447, "OpenSaveDialog", 0x1c2, 0x64);
        return;
    }
    new T513DB0Open;
    g_66EA48.M_49F770("Scenario Editor Open", 0);
}

// 0x513E50 — leave the editor: store the edited player, ask to save when
// dirty, else reopen the editor screen (or fall back to the main menu).
MATCH_FUNC(0x513E50)
void C_scr_sed::Quit_513E50()
{
    g_6645c4->Set9BE_421C20(field_8fa);
    if (g_6645c4->Get9A9_4217B0())
        g_6645c4->Set_422330(field_8fa);
    if (((C_cluster_4A6040*)this)->Get_514400())
    {
        M_4A6040(0x2447, "QuitSaveDialog", 0x1c2, 100);
        return;
    }
    if (!g_6645c4->M_5B50D0(1))
    {
        g_6645c4->M_41F5F0();
        return;
    }
    g_66EA48.M_49F960("Scenario Editor Screen");
}

// 0x513EE0 — save the scenario under its name (a nameless one goes to
// "Save As" 0x514140), optionally closing the scenario menu first; then by
// `mode`: 1 reopen the editor, 2 the "Scenario Editor Open" screen, 3 load.
#ifndef MATCHED_NATIVE
class T513EE0World {              // local view kept: the editor world's slot +0xFC (save)
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e();
    virtual char Save_0fc(char* name);                              // +0xFC
};
class T513EE0Open {               // local view kept: real ctor (0x51BB40) for the new-expression EH state
public:
    T513EE0Open();                // 0x51BB40 (C_vt626614)
    char pad_00[0x800];
};
typedef int (__cdecl *Sprintf1_513EE0)(char* dst, const char* fmt, int a);
class T513EE0Game { public: int M_409A10(); };
MATCH_FUNC(0x513EE0)
void C_scr_sed::M_513EE0(int close, int mode)
{
    char buf[0x104];
    M_507F10(0xb);
    field_eb4->scn_6c->M_5C1C30(1);
    if (field_eb4->scn_6c->Players_4CF690() < 1) {
        g_66EA48.M_49F960("Scenario Menu Dialog");
        M_4A5CE0(0x2742, 0, 0x1c2, 0x64, 1);
        return;
    }
    if (field_eb4->scn_6c->Players_4CF6C0() < 1) {
        g_66EA48.M_49F960("Scenario Menu Dialog");
        M_4A5CE0(0x2743, 0, 0x1c2, 0x64, 1);
        return;
    }
    char* name = field_eb4->scn_6c->Name_4CE680();
    if (!*name) {
        SaveAs_514140(mode);
        return;
    }
    g_6645c4->M_5B44D0(0x450, 0, -1, 0);
    if ((char)close)
        g_66EA48.M_49F960("Scenario Menu Dialog");
    if (!((T513EE0World*)field_eb4)->Save_0fc(name)) {
        g_6645c4->M_5B4520();
        M_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
        return;
    }
    g_6645c4->M_5B4520();
    ((Sprintf1_513EE0)sub_5FCE14)(buf, "default%d", ((T513EE0Game*)g_6645c4)->M_409A10());
    if (strcmp(name, buf))
        field_900 = 0;
    char m = (char)mode;
    if (m == 1) {
        if (!g_6645c4->M_5B50D0(1)) {
            g_6645c4->M_41F5F0();
            return;
        }
        g_66EA48.M_49F960("Scenario Editor Screen");
    } else if (m == 2) {
        new T513EE0Open;
        g_66EA48.M_49F770("Scenario Editor Open", 0);
    } else if (m == 3) {
        g_6645c4->M_5BA080(0, 0);
    }
}

// 0x514140 — "Save As": check the scenario like 0x513EE0, then open the
// save screen (0x504EB0, scenario mode 2) and close the scenario menu.
class T514140Save {               // local view kept: real ctor (0x504EB0) for the new-expression EH state
public:
    T514140Save(int kind, char* name, int mode, int a4);   // 0x504EB0 (C_vt62615C)
    char pad_00[0xa18];
};
MATCH_FUNC(0x514140)
void C_scr_sed::SaveAs_514140(int mode)
{
    char buf[0xe0];
    M_507F10(0xb);
    field_eb4->scn_6c->M_5C1C30(1);
    if (field_eb4->scn_6c->Players_4CF690() < 1) {
        M_4A5CE0(0x2742, 0, 0x1c2, 0x64, 1);
        return;
    }
    if (field_eb4->scn_6c->Players_4CF6C0() < 1) {
        M_4A5CE0(0x2743, 0, 0x1c2, 0x64, 1);
        return;
    }
    buf[0] = 0;
    new T514140Save(2, buf, (unsigned char)mode, 0);
    g_66EA48.M_49F770("Save Game Screen", 0);
    g_66EA48.M_49F960("Scenario Menu Dialog");
}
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
MATCH_FUNC(0x514260)
char* C_scr_sed::Name_514260()
{
    char buf[0x104];
    char* n = ((T514260Scn*)field_eb4->scn_6c)->Name_4CE680();
    if (!n || !*n)
    {
        ((Sprintf1_514260)sub_5FCE14)(buf, "default%d.scn",
                                      ((T514260Game*)g_6645c4)->M_409A10());
        ((T514260Scn*)field_eb4->scn_6c)->SetName_4CE380(buf);
    }
    return ((T514260Scn*)field_eb4->scn_6c)->Name_4CE680();
}
#endif

// 0x5142D0 — make sure the scenario has a name, then 0x513EE0(0, 0).
MATCH_FUNC(0x5142D0)
void C_scr_sed::M_5142D0()
{
    Name_514260();
    M_513EE0(0, 0);
}

// 0x5142F0 — save the scenario as "default%d.scn" (the game counter) and
// return its "default%d" name in the shared 0x740698 buffer; 0 on failure.
#ifndef MATCHED_NATIVE
extern char g_740698[];
MATCH_FUNC(0x5142F0)
char* C_scr_sed::SaveDefault_5142F0()
{
    M_507F10(0xb);
    field_eb4->scn_6c->M_5C1C30(1);
    if (field_eb4->scn_6c->Players_4CF690() < 1) {
        M_4A5CE0(0x2742, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    if (field_eb4->scn_6c->Players_4CF6C0() < 1) {
        M_4A5CE0(0x2743, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    g_6645c4->M_5B44D0(0x450, 0, -1, 0);
    ((Sprintf1_513EE0)sub_5FCE14)(g_740698, "default%d.scn", ((T513EE0Game*)g_6645c4)->M_409A10());
    if (!((T513EE0World*)field_eb4)->Save_0fc(g_740698)) {
        g_6645c4->M_5B4520();
        M_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
        return 0;
    }
    ((Sprintf1_513EE0)sub_5FCE14)(g_740698, "default%d", ((T513EE0Game*)g_6645c4)->M_409A10());
    return g_740698;
}
#endif

// 0x514450 — show/hide the map-setup controls; on show with the +0xA28
// drop-down at row 0, hide its dependent controls again.
MATCH_FUNC(0x514450)
void C_scr_sed::SetVisible_514450(int on)
{
    int i;
    field_a24->slot_05(on);
    field_a28->slot_05(on);
    field_a2c->slot_05(on);
    field_a30->slot_05(on);
    field_a80->slot_05(on);
    field_a8c->slot_05(on);
    field_a90->slot_05(on);
    field_aa0->slot_05(on);
    field_a94->slot_05(on);
    field_a98->slot_05(on);
    for (i = 0; i < 4; i++)
    {
        field_a38[i]->slot_05(on);
        field_a54[i]->slot_05(on);
    }
    field_a74->slot_05(on);
    field_a70->slot_05(on);
    for (i = 0; i < 2; i++)
    {
        field_a78[i]->slot_05(on);
        field_a84[i]->slot_05(on);
    }
    if (on && (short)field_a28->M_4B29F0() == 0)
    {
        field_a8c->slot_05(0);
        field_a90->slot_05(0);
        field_a94->slot_05(0);
        field_a98->slot_05(0);
        field_a74->slot_05(0);
        field_a70->slot_05(0);
        field_a78[0]->slot_05(0);
        field_a84[0]->slot_05(0);
    }
}

// 0x5145C0 — give player `player` civilisation `civ`: re-seat its master
// object table from the civ's (cloning missing types, copying over existing
// ones but keeping their +0x14/+0x56), re-point every object at its new type,
// then redraw the +0x908 panel.
MATCH_FUNC(0x5145C0)
int C_scr_sed::SetCiv_5145C0(int player, int civ)
{
#ifndef MATCHED_NATIVE
    if (civ >= 0 && civ <= g_6645c4->field_41c->entry_count_50 &&
        player >= 0 && player <= g_6645c4->field_41c->player_count_48)
    {
        TSedCiv* c = (TSedCiv*)g_6645c4->field_41c->entries_54[civ];
        if (c)
        {
            T5E5CF0Player* p = g_6645c4->field_41c->players_4c[player];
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
                    C_vt627094* o = p->objs_78->items_4[i];
                    int id = o->field_08->field_10;
                    int facing;
                    o->field_08 = (T627094Unit*)p->units_74[id];
                    facing = o->field_35;
                    o->SetGraphic_52A380(p->units_74[id]->graphic_18);
                    o->SetFacing_52C200(facing);
                }
                if (field_908)
                    field_908->slot_08(2);
                return 1;
            }
        }
    }
#endif
    return 0;
}

// 0x514730 — set player `player`'s starting age (2..6): re-seat its master
// table from its civ (as 0x5145C0), reset its tech state, research the age
// tech, re-point its objects and redraw. Returns 0 if already at that age.
MATCH_FUNC(0x514730)
int C_scr_sed::SetAge_514730(int player, int age)
{
#ifndef MATCHED_NATIVE
    if (player >= 0 && player <= g_6645c4->field_41c->player_count_48)
    {
        T5E5CF0Player* p = g_6645c4->field_41c->players_4c[player];
        if (p)
        {
            int civ = ((S4CEDA0*)field_eb4->scn_6c)->Get_4CEDA0(player == 0 ? 8 : player - 1);
            TSedCiv* c;
            if (civ < 0 || civ > g_6645c4->field_41c->entry_count_50)
                civ = 1;
            c = (TSedCiv*)g_6645c4->field_41c->entries_54[civ];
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
                p->tech_102c->Reset_59049C();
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
                    C_vt627094* o = p->objs_78->items_4[i];
                    int id = o->field_08->field_10;
                    int facing;
                    o->field_08 = (T627094Unit*)p->units_74[id];
                    facing = o->field_35;
                    o->SetGraphic_52A380(p->units_74[id]->graphic_18);
                    o->SetFacing_52C200(facing);
                }
                if (field_908)
                    field_908->slot_08(2);
                return 1;
            }
        }
    }
#endif
    return 0;
}

// 0x514FE0 — rebuild one of the scenario's three per-player id sets
// (kind 1..3, at the +0xEB4 world's +0x6C object) from the +0xC50 list rows.
MATCH_FUNC(0x514FE0)
int C_scr_sed::Fill_514FE0(int kind, int player)
{
    int i;
    switch (kind)
    {
    case 3:
        field_eb4->scn_6c->Clear3_5C1720(player);
        for (i = 0; i < ((S4BCE40*)field_c50)->Get_4BCE40(); i++)
            field_eb4->scn_6c->Add3_5C1630(player, field_c50->M_4BD5B0(i));
        break;
    case 2:
        field_eb4->scn_6c->Clear2_5C1770(player);
        for (i = 0; i < ((S4BCE40*)field_c50)->Get_4BCE40(); i++)
            field_eb4->scn_6c->Add2_5C1680(player, field_c50->M_4BD5B0(i));
        break;
    case 1:
        field_eb4->scn_6c->Clear1_5C17C0(player);
        for (i = 0; i < ((S4BCE40*)field_c50)->Get_4BCE40(); i++)
            field_eb4->scn_6c->Add1_5C16D0(player, field_c50->M_4BD5B0(i));
        break;
    }
    return 1;
}

// 0x515120 — refill the +0xAE0 list from the +0xB24 entry table: each row is
// the entry's string-table name (falling back to its own name) with its value.
struct TSed515Info { char pad_00[8]; char* name_8; short id_c; };
struct TSed515Entry { int pad_0; int value_4; TSed515Info* info_8; };
struct TSed515List { TSed515Entry** items_0; int count_4; };
struct TSed515120 { char pad_00[0x24]; TSed515List* list_24; };
MATCH_FUNC(0x515120)
#pragma intrinsic(strcpy)
void C_scr_sed::M_515120()
{
#ifndef MATCHED_NATIVE
    char text[128];
    int n;
    int i;
    ((S4BD5E0*)field_ae0)->M_4BD5E0();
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
            g_6645c4->slot09_41C920(e->info_8->id_c, text, 0x80);
            if (!text[0])
                strcpy(text, e->info_8->name_8);
            field_ae0->Other_4BCF90((int)text, e->value_4, 0);
        }
        field_ae0->slot_08(1);
    }
#endif
}
#pragma function(strcpy)

// 0x515210 / 0x515270 — hide / show the nine +0xAF0 buttons and the four
// +0xADC panels (the nine are always hidden).
MATCH_FUNC(0x515210)
void C_scr_sed::Hide_515210()
{
    int i;
    for (i = 0; i < 9; i++)
        field_af0[i]->slot_05(0);
    field_adc->slot_05(0);
    field_ae0->slot_05(0);
    field_ae4->slot_05(0);
    field_ae8->slot_05(0);
}

MATCH_FUNC(0x515270)
void C_scr_sed::Show_515270()
{
    int i;
    for (i = 0; i < 9; i++)
        field_af0[i]->slot_05(0);
    field_adc->slot_05(1);
    field_ae0->slot_05(1);
    field_ae4->slot_05(1);
    field_ae8->slot_05(1);
}

// 0x5152D0 — rebuild the +0xAD8 record table for the current player
// (0x5154F0 counts, 0x515780 fills; row 0 is the "none" entry) and load
// its names into the +0xAD0 list, selecting the row whose id is the app's
// +0x424.
class TSed5152List : public C_vt621F6C {
public:
    virtual void SetRows_F4(char** rows, short count);   // +0xF4
};
MATCH_FUNC(0x5152D0)
#pragma intrinsic(strcpy)
int C_scr_sed::M_5152D0()
{
#ifndef MATCHED_NATIVE
    T41F840Player* p;
    char** rows;
    int sel;
    int i;
    ((S4BD5E0*)field_ad0)->M_4BD5E0();
    p = g_6645c4->M_41F840();
    if (p == 0)
        return 0;
    if (p->field_70 < 1)
        return 0;
    if (field_ad8)
    {
        sub_5F90B0(field_ad8);
        field_ad8 = 0;
    }
    field_b44 = (short)(M_5154F0((T5E5CF0Player*)p, field_8f0) + 1);
    field_ad8 = 0;
    field_ad8 = (TSedRec*)sub_5F8FF0(field_b44, 0x66);
    if (field_ad8 == 0)
        return 0;
    field_ad8[0].id_64 = -1;
    M_506270(field_ad8[0].name, 0x2775, 0x14);
    if (!M_515780(field_ad8, field_b44, p, field_8f0))
        return 0;
    rows = (char**)sub_5F8FF0(field_b44, 4);
    if (rows == 0)
        return 0;
    sel = 0;
    for (i = 0; i < field_b44; i++)
    {
        rows[i] = (char*)sub_5F8FF0(0x64, 1);
        if (rows[i] == 0)
            goto done;
        strcpy(rows[i], field_ad8[i].name);
        if (field_ad8[i].id_64 == g_6645c4->field_424)
            sel = i;
    }
    ((TSed5152List*)field_ad0)->SetRows_F4(rows, field_b44);
    ((C_pnl_lst*)field_ad0)->Hook_4B60B0(1, sel, 1);
done:
    for (i = 0; i < field_b44; i++)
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

// 0x5154F0 — count the player's master object types listed by the record
// filter `mode` (1..4: unit/building groups by type, id and +0x1B1; any
// other mode counts every live type).
MATCH_FUNC(0x5154F0)
int C_scr_sed::M_5154F0(T5E5CF0Player* p, int mode)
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

// 0x515F00 — with a current player whose +0x1A4 is set, label button 0 "wk".
MATCH_FUNC(0x515F00)
void C_scr_sed::M_515F00()
{
    if (g_6645c4->M_41F840()->field_1a4)
    {
        field_af0[0]->M_4AF510(0, "wk");
        field_af0[0]->M_4AF4B0(0, 1, 0);
    }
}

// 0x515F40 — fill the +0x9F0 list for the trigger/goal editor `mode`
// (1: resource rows, 2: "%s %d" numbered rows, 4: player rows into +0xA14,
// 5: the two type rows).
MATCH_FUNC(0x515F40)
void C_scr_sed::FillList_515F40(int mode)
{
#ifndef MATCHED_NATIVE
    char name[50];
    char text[60];
    int i;
    ((S4BD5E0*)field_9f0)->M_4BD5E0();
    ((S4A2100*)field_9f0)->SetE8_4A21B0(0x7745, -1);
    switch (mode)
    {
    case 1:
        field_9f0->field_174 = 1;
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x297d, 0);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x297e, 6);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x297f, 0xa);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2980, 1);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2995, 0x18);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2981, 0xd);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2982, 0x14);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2984, 0x13);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2983, 4);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2985, 0x16);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2994, 0x17);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2990, 0xc);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2991, 9);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2992, 0xb);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2993, 3);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2996, 0x19);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2998, 0xe);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x2999, 0x12);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x299a, 5);
        field_9f0->M_4BCEB0(0);
        field_9f0->field_174 = 0;
        break;
    case 2:
        M_506270(name, 0x2987, 0x32);
        for (i = 0; i < 7; i++)
        {
            sub_5FCE14(text, "%s %d", name, i + 1);
            field_9f0->Other_4BCF90((int)text, 0, 0);
        }
        field_9f0->M_4BCEB0(0);
        break;
    case 4:
        field_a14->M_4B2AD0();
        for (i = 0; i < field_a2c->M_4B29F0() + 1; i++)
            field_a14->M_4B2940(i + 0x2865, 0);
        field_a14->M_4B2810(0);
        break;
    case 5:
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x29d1, 0x46);
        ((C_cluster_4BAE20*)field_9f0)->M_4BCFE0(0x29d2, 0x50);
        field_9f0->M_4BCEB0(0);
        ((S4A2100*)field_9f0)->SetE8_4A21B0(0x7749, -1);
        break;
    }
#endif
}

// 0x516220 — slot handler: while the editor's units tab (+0xA10 state 1) is
// up, give every placed record whose unit (in the selected player's table) is
// a building (0x50) or living unit (0x46) to player `player`.
MATCH_FUNC(0x516220)
int C_scr_sed::M_516220(int player)
{
    if (g_6645c4->field_1DC == 0x16 && field_a10->Get_4AF9F0() == 1)
    {
        int n = field_a2c->M_4B29F0() + 1;
        if (player >= 1 && player <= n)
        {
            C_vt62D238* w = g_6645c4->field_41c;
            T516RecList* l;
            if (w->map_34 && (l = w->map_34->list_8ef8) != 0)
            {
                int i;
                for (i = 0; i < l->count_0; i++)
                {
                    T516Unit* u = w->players_4c[player]->units_74[l->recs_c[i].id_0];
                    if (u && (u->type_4 == 0x50 || u->type_4 == 0x46))
                        l->recs_c[i].owner_4 = player;
                    w = g_6645c4->field_41c;
                    l = w->map_34->list_8ef8;
                }
            }
            return 0;
        }
    }
    return 0;
}

// 0x5162E0 — refill the +0xD4C list with the world's +0x298 entries
// (coloured by 0x5BFC40), keep the old scroll window when `sel` is still
// inside it, and hand the selected row's value to 0x516600.
// WIP: VC6 reloads +0x298 after the null-check return (ours CSEs it: +6 bytes),
// then scratch registers differ (eax/ecx/edx) through the loop; tried world
// locals per statement, a differently-typed view, g-> re-reads.
WIP_FUNC(0x5162E0)
int C_scr_sed::M_5162E0(int sel)
{
#ifndef MATCHED_NATIVE
    int last = field_d4c->field_102;
    int first = field_d4c->field_100;
    int n;
    int vis;
    int cnt;
    int idx;
    C_vt62D238* w;
    ((S4BD5E0*)field_d4c)->M_4BD5E0();
    w = g_6645c4->field_41c;
    if (w->obj_298 == 0)
        return 0;
    n = ((S5C05A0*)w->obj_298)->Get_5C05A0();
    if (n < 1)
        ((C_cluster_4BAE20*)field_d4c)->M_4BCFE0(0x2775, -1);
    else
    {
        C_vt62D238* w1 = g_6645c4->field_41c;
        int* ids = (int*)((S5C07A0*)w1->obj_298)->Get_5C07A0();
        int i;
        if (ids == 0)
            return 0;
        for (i = 0; i < n; i++)
        {
            C_vt62D238* w2 = g_6645c4->field_41c;
            int id = ids[i];
            S5BFBB0* e = (S5BFBB0*)((S5C06B0*)w2->obj_298)->Get_5C06B0(id);
            if (e)
            {
                int name;
                e->Get_5BFBB0(&name);
                field_d4c->Other_4BCF90(name, id, 0);
                if (((T516Entry*)e)->M_5BFC40() == 1)
                    ((T516List*)field_d4c)->SetColors_4BD710(i, field_8b4, field_8b8, field_8bc, field_8c0);
                else
                    ((T516List*)field_d4c)->SetColors_4BD710(i, field_8c4, field_8c8, field_8cc, field_8d0);
            }
        }
    }
    vis = ((S4BCE50*)field_d4c)->Get_4BCE50();
    cnt = ((S4BCE40*)field_d4c)->Get_4BCE40();
    idx = ((S4BD400*)field_d4c)->M_4BD400(sel);
    if (idx >= 0)
    {
        if (cnt > vis)
        {
            if (first <= idx && idx <= last)
            {
                field_d4c->M_4BCEB0(idx);
                ((S4BCEA0*)field_d4c)->Set_4BCEA0(first);
                ((S4BCE90*)field_d4c)->Set_4BCE90(last);
            }
            else
            {
                ((S4BCEA0*)field_d4c)->Set_4BCEA0(0);
                ((S4BCE90*)field_d4c)->Set_4BCE90(vis - 1);
                field_d4c->M_4BCEB0(idx);
                if (idx > vis - 1)
                {
                    ((S4BCEA0*)field_d4c)->Set_4BCEA0(idx - vis + 1);
                    ((S4BCE90*)field_d4c)->Set_4BCE90(idx);
                }
            }
            field_d4c->slot_08(2);
        }
        else
            field_d4c->M_4BCEB0(idx);
    }
    else
        field_d4c->M_4BCEB0(0);
    M_516600(((C_cluster_4BD5A0*)field_d4c)->M_4BD5B0(field_d4c->M_4BD3E0()));
    return 1;
#else
    return 0;
#endif
}

// 0x516540 — fill the +0xE5C drop-down with the world's +0x298 entries
// (or the "none" row 0x2775) and select `sel` (0 when negative).
MATCH_FUNC(0x516540)
void C_scr_sed::M_516540(int sel)
{
#ifndef MATCHED_NATIVE
    field_e5c->M_4B2AD0();
    C_vt62D238* w = g_6645c4->field_41c;
    if (w->obj_298)
    {
        int n = ((S5C05A0*)w->obj_298)->Get_5C05A0();
        if (n < 1)
            field_e5c->M_4B2940(0x2775, -1);
        else
        {
            int i;
            for (i = 0; i < n; i++)
            {
                C_vt62D238* w2 = g_6645c4->field_41c;
                S5BFBB0* e = (S5BFBB0*)((S5C06B0*)w2->obj_298)->Get_5C06B0(i);
                if (e)
                {
                    int name;
                    e->Get_5BFBB0(&name);
                    field_e5c->M_4B2910((char*)name, i);
                }
            }
        }
        if (sel >= 0)
            field_e5c->M_4B2810(sel);
        else
            field_e5c->M_4B2810(0);
    }
#endif
}

// 0x516600 — show trigger t in the editor: clear the line controls
// (0x516920), activate the trigger controls and fill name, description,
// its number, the order value and the state/objective/loop toggles.
static inline T514World* W516600() { return (T514World*)g_6645c4->field_41c; }
MATCH_FUNC(0x516600)
int C_scr_sed::M_516600(int t)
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
    field_d94->slot_05(1);
    field_d98->slot_05(1);
    if (g_6645c4->Get9B4_421850() == 1)
    {
        field_d9c->slot_05(1);
        field_da0->slot_05(1);
    }
    field_da4->slot_05(1);
    field_da8->slot_05(1);
    field_da8->slot_52(1);
    field_dac->slot_05(1);
    field_db0[0]->slot_05(1);
    field_db0[1]->slot_05(1);
    field_db8->slot_05(1);
    field_dbc[0]->slot_05(1);
    field_dbc[1]->slot_05(1);
    field_dc8->slot_05(1);
    field_dc4->slot_05(1);
    field_dcc->slot_05(1);
    field_dd0[0]->slot_05(1);
    field_dd0[1]->slot_05(1);
    field_914->SetCurrChild_4A1DD0(field_da8);
    tr->Name_5BFBB0(&name);
    tr->Desc_5BFBD0(&desc, &num);
    SEDCTL(field_da8)->Set_4B3160(name);
    SEDCTL(field_d98)->Set_4B3160(desc);
    SEDCTL(field_da0)->Set_4B3160(g_662be0);
    if (num >= 0)
    {
        sub_6087FE(num, buf, 10);
        SEDCTL(field_da0)->Set_4B3160(buf);
    }
    SEDCTL(field_dc4)->Set_4B3160(" ");
    buf[0] = 0;
    int v = tr->Get_47D9F0();
    if (v >= 0)
    {
        sub_6087FE(v, buf, 10);
        SEDCTL(field_dc4)->Set_4B3160(buf);
    }
    if (tr->State_5BFBC0() == 1)
        field_dd0[0]->M_4AF870();
    else
        field_dd0[1]->M_4AF870();
    if (tr->Objective_5BFBF0() == 1)
        field_db0[0]->M_4AF870();
    else
        field_db0[1]->M_4AF870();
    if (tr->Loop_5BFC00() == 1)
        field_dbc[0]->M_4AF870();
    else
        field_dbc[1]->M_4AF870();
    return 1;
}

// 0x5168A0 — fill the +0xDE4 drop-down with the 24 rows 0x2936.. (value = index).
MATCH_FUNC(0x5168A0)
void C_scr_sed::M_5168A0()
{
    int i;
    field_de4->M_4B2AD0();
    for (i = 0; i < 24; i++)
        field_de4->M_4B2940(i + 0x2936, i);
    field_de4->M_4B2810(0);
}

// 0x5168E0 — fill the +0xDDC drop-down with the 20 condition names
// (0x2904..) and select the first.
MATCH_FUNC(0x5168E0)
void C_scr_sed::M_5168E0()
{
    int i;
    field_ddc->M_4B2AD0();
    for (i = 0; i < 20; i++)
        field_ddc->M_4B2940(i + 0x2904, i);
    field_ddc->M_4B2810(0);
}

// 0x516920 — hide every trigger / condition / effect editor control
// (slot +0x14 off; edit boxes also lose focus through slot +0xD0).
MATCH_FUNC(0x516920)
void C_scr_sed::M_516920()
{
    field_dd8->slot_05(0);
    field_ddc->slot_05(0);
    field_de0->slot_05(0);
    field_de4->slot_05(0);
    field_d94->slot_05(0);
    field_d98->slot_05(0);
    field_d98->slot_52(0);
    field_d9c->slot_05(0);
    field_da0->slot_05(0);
    field_da0->slot_52(0);
    field_da4->slot_05(0);
    field_da8->slot_05(0);
    field_da8->slot_52(0);
    field_dac->slot_05(0);
    field_db0[0]->slot_05(0);
    field_db0[1]->slot_05(0);
    field_db8->slot_05(0);
    field_dbc[0]->slot_05(0);
    field_dbc[1]->slot_05(0);
    field_dc8->slot_05(0);
    field_dc4->slot_05(0);
    field_dc4->slot_52(0);
    field_dcc->slot_05(0);
    field_dd0[0]->slot_05(0);
    field_dd0[1]->slot_05(0);
    field_de8->slot_05(0);
    field_dec->slot_05(0);
    field_dec->slot_52(0);
    field_df0->slot_05(0);
    field_df4->slot_05(0);
    field_df8->slot_05(0);
    field_dfc->slot_05(0);
    field_e00->slot_05(0);
    field_e04->slot_05(0);
    field_e08->slot_05(0);
    field_e0c->slot_05(0);
    field_e10->slot_05(0);
    field_e14->slot_05(0);
    field_e18->slot_05(0);
    field_e1c->slot_05(0);
    field_e20->slot_05(0);
    field_e24->slot_05(0);
    field_e48->slot_05(0);
    field_e4c->slot_05(0);
    field_e50->slot_05(0);
    field_e54->slot_05(0);
    field_e28->slot_05(0);
    field_e2c->slot_05(0);
    field_e2c->slot_52(0);
    field_e30->slot_05(0);
    field_e34->slot_05(0);
    field_e38->slot_05(0);
    field_e3c->slot_05(0);
    field_e40->slot_05(0);
    field_e44->slot_05(0);
    field_d8c->slot_05(0);
    field_d90->slot_05(0);
    field_e58->slot_05(0);
    field_e5c->slot_05(0);
    field_e60->slot_05(0);
    field_e64->slot_05(0);
    field_e68->slot_05(0);
    field_e6c->slot_05(0);
    field_e70->slot_05(0);
    field_e70->slot_52(0);
    field_e74->slot_05(0);
    field_e78->slot_05(0);
    field_e78->slot_52(0);
    field_e7c->slot_05(0);
    field_e80->slot_05(0);
    field_e80->slot_52(0);
    field_e84->slot_05(0);
    field_e88->slot_05(0);
    field_e8c->slot_05(0);
    field_e90->slot_05(0);
    field_e94->slot_05(0);
    field_e98->slot_05(0);
    field_dd8->slot_05(0);
    field_ddc->slot_05(0);
    field_de0->slot_05(0);
    field_de4->slot_05(0);
    field_e9c->slot_05(0);
    field_ea0->slot_05(0);
    field_ea4->slot_05(0);
    field_ea8->slot_05(0);
    field_eac->slot_05(0);
    field_eb0->slot_05(0);

}

// 0x516DB0 / 0x516E20 — show trigger c's condition (effect) b in the editor
// controls and select a in the +0xDDC (+0xDE4) drop-down; 0 without the
// trigger list or the trigger.
static inline T514World* W516DB0() { return (T514World*)g_6645c4->field_41c; }
MATCH_FUNC(0x516DB0)
int C_scr_sed::M_516DB0(int a, int b, int c)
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
        field_ddc->M_4B28B0(a);
    }
    return 1;
}

MATCH_FUNC(0x516E20)
int C_scr_sed::M_516E20(int a, int b, int c)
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
        field_de4->M_4B28B0(a);
        t->Count_460650();
        t->Count_460650();
    }
    return 1;
}

// 0x518110 — add a trigger named "<Trigger> <n>" (string 0x29EF); returns
// its index, -1 without the trigger list.
class T518110Trig {
public:
    void SetName_5BFAF0(char* name);
    void M_5BFB10(int v);
    void M_5BFB20(int v);
    void M_5BFB30(char* text, int v);
    void M_5BFB50(int v);
    void M_5BFBA0(int v);
};
class T518110Trigs {
public:
    T518110Trig* Add_5C05B0();
    int Count_5C05A0();
    T518110Trig* Get_5C06B0(int i);
};
static inline T514World* W518110() { return (T514World*)g_6645c4->field_41c; }
#ifndef MATCHED_NATIVE
typedef int (__cdecl *Sprintf2_518110)(char* dst, const char* fmt, char* a, char* b);
MATCH_FUNC(0x518110)
int C_scr_sed::M_518110()
{
    char num[16];
    char fmt[128];
    char name[256];
    if (!W518110()->trig_298)
        return -1;
    T518110Trig* t = ((T518110Trigs*)W518110()->trig_298)->Add_5C05B0();
    int n = ((T518110Trigs*)W518110()->trig_298)->Count_5C05A0() - 1;
    Hook_4A2140(0x29ef, fmt, 0x80);
    sub_6087FE(n, num, 10);
    ((Sprintf2_518110)sub_5FCE14)(name, "%s %s", fmt, num);
    t->SetName_5BFAF0(name);
    return n;
}

// 0x518850 — store the trigger controls into trigger t (name, description
// edit boxes, state/loop/objective toggles); 0 without the trigger.
MATCH_FUNC(0x518850)
int C_scr_sed::M_518850(int t)
{
    if (!W518110()->trig_298)
        return 0;
    T518110Trig* tr = ((T518110Trigs*)W518110()->trig_298)->Get_5C06B0(t);
    if (!tr)
        return 0;
    tr->M_5BFB30(SEDCTL(field_d98)->Get_4B32E0(), sub_5FD067(SEDCTL(field_da0)->Get_4B32E0()));
    tr->SetName_5BFAF0(SEDCTL(field_da8)->Get_4B32E0());
    tr->M_5BFB20(sub_5FD067(SEDCTL(field_dc4)->Get_4B32E0()));
    if (!SEDCTL(field_db0[0])->Get_4AF9F0())
        tr->M_5BFB50(0);
    else
        tr->M_5BFB50(1);
    if (!SEDCTL(field_dbc[0])->Get_4AF9F0())
        tr->M_5BFBA0(0);
    else
        tr->M_5BFBA0(1);
    if (!SEDCTL(field_dd0[0])->Get_4AF9F0())
        tr->M_5BFB10(0);
    else
        tr->M_5BFB10(1);
    return 1;
}
#endif

// 0x518730 — delete line sel (condition or effect) of trigger t and refresh
// the +0xD6C list around it; 0 on a bad trigger/line.
// WIP: the original pushes the `sel > 0 ? sel - 1 : 0` / `sel > nc ? sel - 1
// : nc` index in each arm (dec ebx; push ebx | push 0) before loading +0xD6C;
// ours computes it into eax (lea/xor). if/else with two calls is not merged;
// that variant also swaps this/tr (esi/edi).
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
WIP_FUNC(0x518730)
int C_scr_sed::M_518730(int t, int sel)
{
    if (!W518110()->trig_298)
        return 0;
    if (((T518730Trigs*)W518110()->trig_298)->Count_5C05A0() > 0)
    {
        T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
        if (!tr)
            return 0;
        if (sel < 0)
            return 0;
        int nc = tr->Count_460650();
        tr->Count_5BF820();
        int v = SEDCTL(field_d6c)->M_4BD5B0(sel);
        if (v < 0)
            return 0;
        if (sel <= nc - 1)
        {
            if (tr->DelCond_5BF6D0(v) == 1)
            {
                M_5181C0(t, 2, SEDCTL(field_d6c)->M_4BD5B0(sel > 0 ? --sel : 0));
                return 1;
            }
        }
        else if (tr->DelEff_5BF990(v) == 1)
        {
            M_5181C0(t, 1, SEDCTL(field_d6c)->M_4BD5B0(sel > nc ? --sel : nc));
        }
    }
    return 1;
}

// 0x518950 — store the condition editor controls into condition c: for each
// of the 16 fields the condition type uses (0x5BEB10), the drop-down value,
// edit-box number or picked unit/area into field i (0x5BDBF0).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x518950)
int C_scr_sed::M_518950(TSedTrig* c)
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
                c->Set_5BDBF0(0, SEDCTL(field_eb0)->M_4B2AB0(SEDCTL(field_eb0)->M_4B29F0()));
            else
            {
                buf[0] = 0;
                strcpy(buf, SEDCTL(field_e2c)->Get_4B32E0());
                c->Set_5BDBF0(0, sub_5FD067(buf));
            }
            break;
        case 1:
            c->Set_5BDBF0(1, SEDCTL(field_e4c)->M_4B2AB0(SEDCTL(field_e4c)->M_4B29F0()));
            break;
        case 2:
            c->Set_5BDBF0(2, field_810);
            break;
        case 3:
            c->Set_5BDBF0(3, field_818);
            break;
        case 4:
            c->Set_5BDBF0(4, SEDCTL(field_e24)->M_4B2AB0(SEDCTL(field_e24)->M_4B29F0()));
            break;
        case 5:
            c->Set_5BDBF0(5, SEDCTL(field_d90)->M_4B2AB0(SEDCTL(field_d90)->M_4B29F0()));
            break;
        case 6:
            c->Set_5BDBF0(6, SEDCTL(field_e3c)->M_4B2AB0(SEDCTL(field_e3c)->M_4B29F0()));
            break;
        case 7:
            buf[0] = 0;
            strcpy(buf, SEDCTL(field_dec)->Get_4B32E0());
            c->Set_5BDBF0(7, sub_5FD067(SEDCTL(field_dec)->Get_4B32E0()));
            break;
        case 8:
            c->Set_5BDBF0(8, SEDCTL(field_e5c)->M_4B2AB0(SEDCTL(field_e5c)->M_4B29F0()));
            break;
        case 9:
            c->Set_5BDBF0(9, field_81c);
            break;
        case 10:
            c->Set_5BDBF0(10, field_820);
            break;
        case 11:
            c->Set_5BDBF0(11, field_824);
            break;
        case 12:
            c->Set_5BDBF0(12, field_828);
            break;
        case 13:
            c->Set_5BDBF0(13, SEDCTL(field_ea0)->M_4B2AB0(SEDCTL(field_ea0)->M_4B29F0()));
            break;
        case 14:
            c->Set_5BDBF0(14, SEDCTL(field_ea8)->M_4B2AB0(SEDCTL(field_ea8)->M_4B29F0()));
            break;
        case 15:
            c->Set_5BDBF0(15, SEDCTL(field_e98)->M_4B2AB0(SEDCTL(field_e98)->M_4B29F0()));
            break;
        }
    }
    return 1;
}
#pragma function(strcpy)

// 0x518C20 — store the effect editor controls into effect e: for each of
// the 23 fields the effect type uses (0x5BEB10), the drop-down value,
// edit-box number/text, picked units, point or area.
// WIP: everything matches except the two inline strcmp(buf, "") expansions
// (cases 10/11): the original loads both bytes (mov cl,[esi]; mov dl,[edi];
// mov al,cl; cmp cl,dl) with buf in esi; ours compares dl against memory with
// buf in eax. Tried literal "", swapped args, inline helper.
#pragma intrinsic(strcpy, strcmp)
WIP_FUNC(0x518C20)
int C_scr_sed::M_518C20(TSedTrig* e)
{
    int n;
    int i;
    int type;
    int used;
    int j;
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
            e->SetE_5BE8E0(0, SEDCTL(field_e90)->M_4B2AB0(SEDCTL(field_e90)->M_4B29F0()));
            break;
        case 1:
            buf[0] = 0;
            strcpy(buf, SEDCTL(field_e2c)->Get_4B32E0());
            e->SetE_5BE8E0(1, sub_5FD067(SEDCTL(field_e2c)->Get_4B32E0()));
            break;
        case 2:
            if (type == 5)
                e->SetE_5BE8E0(2, SEDCTL(field_e54)->M_4B2AB0(SEDCTL(field_e54)->M_4B29F0()));
            else
                e->SetE_5BE8E0(2, SEDCTL(field_e4c)->M_4B2AB0(SEDCTL(field_e4c)->M_4B29F0()));
            break;
        case 3:
            e->SetE_5BE8E0(3, SEDCTL(field_e88)->M_4B2AB0(SEDCTL(field_e88)->M_4B29F0()));
            break;
        case 22:
            buf[0] = 0;
            strcpy(buf, SEDCTL(field_e34)->Get_4B32E0());
            e->SetE_5BE8E0(22, sub_5FD067(buf));
            break;
        case 4:
            e->ClearUnits_5BEA30();
            for (j = 0; j < field_834; j++)
            {
                if (j >= 25)
                    break;
                if (field_838[j] >= 0)
                    e->AddUnit_5BEA60(field_838[j]);
            }
            break;
        case 5:
            e->SetE_5BE8E0(5, field_818);
            break;
        case 6:
            e->SetE_5BE8E0(6, SEDCTL(field_e24)->M_4B2AB0(SEDCTL(field_e24)->M_4B29F0()));
            break;
        case 7:
            e->SetE_5BE8E0(7, SEDCTL(field_d90)->M_4B2AB0(SEDCTL(field_d90)->M_4B29F0()));
            break;
        case 8:
            e->SetE_5BE8E0(8, SEDCTL(field_e44)->M_4B2AB0(SEDCTL(field_e44)->M_4B29F0()));
            break;
        case 9:
            e->SetE_5BE8E0(9, SEDCTL(field_e3c)->M_4B2AB0(SEDCTL(field_e3c)->M_4B29F0()));
            break;
        case 10:
            buf[0] = 0;
            strcpy(buf, SEDCTL(field_e80)->Get_4B32E0());
            if (strcmp(buf, g_662be0) == 0 || (n = sub_5FD067(buf)) <= 0)
                n = -1;
            text[0] = 0;
            strcpy(text, SEDCTL(field_e78)->Get_4B32E0());
            e->SetText_5BE9B0(text, n);
            break;
        case 11:
            buf[0] = 0;
            strcpy(buf, SEDCTL(field_e70)->Get_4B32E0());
            if (strcmp(buf, g_662be0) == 0 || (n = sub_5FD067(buf)) <= 0)
                n = -1;
            name[0] = 0;
            if (SEDCTL(field_e64)->M_4B29F0() >= 1)
                strcpy(name, SEDCTL(field_e64)->M_4B2A50());
            e->SetName_5BE9F0(name, n);
            break;
        case 12:
            buf[0] = 0;
            e->SetE_5BE8E0(12, sub_5FD067(SEDCTL(field_dec)->Get_4B32E0()));
            break;
        case 13:
            e->SetE_5BE8E0(13, SEDCTL(field_e5c)->M_4B2AB0(SEDCTL(field_e5c)->M_4B29F0()));
            break;
        case 14:
            e->SetPoint_5BE940(field_82c, field_830);
            break;
        case 15:
            e->SetPoint_5BE940(field_82c, field_830);
            break;
        case 20:
            e->SetE_5BE8E0(20, SEDCTL(field_ea0)->M_4B2AB0(SEDCTL(field_ea0)->M_4B29F0()));
            break;
        case 21:
            e->SetE_5BE8E0(21, SEDCTL(field_ea8)->M_4B2AB0(SEDCTL(field_ea8)->M_4B29F0()));
            break;
        case 17:
            e->SetArea_5BE970(field_81c, field_820, field_824, field_828);
            break;
        case 18:
            e->SetArea_5BE970(field_81c, field_820, field_824, field_828);
            break;
        case 16:
        case 19:
            e->SetArea_5BE970(field_81c, field_820, field_824, field_828);
            break;
        }
    }
    return 1;
}
#pragma function(strcpy, strcmp)

// 0x519230 — show line sel (condition or effect) of trigger t in the editor
// controls; a pending area pick (+0x8D4 == 3) is stored first.
MATCH_FUNC(0x519230)
int C_scr_sed::M_519230(int t, int sel)
{
    int x0, y0, x1, y1;
    if (!W518110()->trig_298)
        return 0;
    T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
    if (!tr)
        return 0;
    if (sel < 0)
        return 0;
    if (field_8d4 == 3)
    {
        SEDCTL(field_908)->GetRect_5D4190(&x0, &y0, &x1, &y1, 1);
        field_81c = x0;
        field_820 = y0;
        field_824 = x1;
        field_828 = y1;
        field_8d4 = 0;
    }
    int nc = tr->Count_460650();
    int ne = tr->Count_5BF820();
    int v = SEDCTL(field_d6c)->M_4BD5B0(sel);
    if (v < 0)
        return 0;
    if (ne + nc <= 0)
        return 0;
    if (sel < nc)
        M_518950(((TSedTrig*)tr)->Cond_5BF6B0(v));
    else
        M_518C20(((TSedTrig*)tr)->Eff_5BF970(v));
    return 1;
}

// 0x519380 — clear the picked units (+0x838[25] = -1, count 0).
MATCH_FUNC(0x519380)
void C_scr_sed::M_519380()
{
    for (int i = 0; i < 25; i++)
        field_838[i] = -1;
    field_834 = 0;
}

// 0x5193A0 / 0x519420 — fill the +0xD90 (+0xE44) player drop-down: optional
// "none" (0x2776), one line per player of the +0xA2C count (0x2865..), then
// select the current player.
MATCH_FUNC(0x5193A0)
void C_scr_sed::M_5193A0(int none)
{
    field_d90->M_4B2AD0();
    if (none == 1)
        field_d90->M_4B2940(0x2776, 0);
    int n = field_a2c->M_4B29F0() + 1;
    for (int i = 0; i < n; i++)
        field_d90->M_4B2940(i + 0x2865, i + 1);
    field_d90->M_4B2810(field_8f8);
}

MATCH_FUNC(0x519420)
void C_scr_sed::M_519420(int none)
{
    field_e44->M_4B2AD0();
    if (none == 1)
        field_e44->M_4B2940(0x2776, 0);
    int n = field_a2c->M_4B29F0() + 1;
    for (int i = 0; i < n; i++)
        field_e44->M_4B2940(i + 0x2865, i + 1);
    field_e44->M_4B2810(field_8f8);
}

// 0x5194A0 / 0x5195E0 — move the selected condition/effect line of the
// selected trigger up (down) one place and refresh the list.
MATCH_FUNC(0x5194A0)
int C_scr_sed::M_5194A0()
{
    int t;
    if (!W518110()->trig_298)
        return 0;
    if (((T518730Trigs*)W518110()->trig_298)->Count_5C05A0() > 0)
    {
        t = SEDCTL(field_d4c)->M_4BD5B0(field_d4c->M_4BD3E0());
        T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
        if (!tr)
            return 0;
        int sel = field_d6c->M_4BD3E0();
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
        field_d6c->M_4BCEB0(sel);
        field_8a8 = field_d6c->M_4BD3E0();
        field_d6c->slot_08(2);
    }
    return 1;
}

// WIP (0x5195E0): only esi/edi swapped - original sel=esi, this=edi; ours
// the reverse (tried inlining e, permute.py).
WIP_FUNC(0x5195E0)
int C_scr_sed::M_5195E0()
{
    int t;
    if (!W518110()->trig_298)
        return 0;
    if (((T518730Trigs*)W518110()->trig_298)->Count_5C05A0() > 0)
    {
        t = SEDCTL(field_d4c)->M_4BD5B0(field_d4c->M_4BD3E0());
        T518730Trig* tr = ((T518730Trigs*)W518110()->trig_298)->Get_5C06B0(t);
        if (!tr)
            return 0;
        int sel = field_d6c->M_4BD3E0();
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
        sel++;
        M_5181C0(t, sel, -1);
        field_d6c->M_4BCEB0(sel);
        field_8a8 = field_d6c->M_4BD3E0();
        field_d6c->slot_08(2);
    }
    return 1;
}

// 0x519720 / 0x5197D0 — move the selected trigger up (down) one place and
// refresh the trigger controls; 0 without the trigger list or on failure.
class T519720Trigs {
public:
    int Count_5C05A0();
    int Move_5C07B0(int from, int to);
};
static inline T514World* W519720() { return (T514World*)g_6645c4->field_41c; }
MATCH_FUNC(0x519720)
int C_scr_sed::M_519720()
{
    if (!W519720()->trig_298)
        return 0;
    if (((T519720Trigs*)W519720()->trig_298)->Count_5C05A0() > 0)
    {
        int sel = field_d4c->M_4BD3E0();
        if (sel < 0)
            return 0;
        if (sel != 0)
        {
            int v = SEDCTL(field_d4c)->M_4BD5B0(sel);
            if (!((T519720Trigs*)W519720()->trig_298)->Move_5C07B0(sel, sel - 1))
                return 0;
            M_518850(v);
            M_5162E0(v);
            M_516600(v);
            field_8a4 = field_d4c->M_4BD3E0();
        }
    }
    return 1;
}

MATCH_FUNC(0x5197D0)
int C_scr_sed::M_5197D0()
{
    if (!W519720()->trig_298)
        return 0;
    int n = ((T519720Trigs*)W519720()->trig_298)->Count_5C05A0();
    if (n > 0)
    {
        int sel = field_d4c->M_4BD3E0();
        if (sel < 0)
            return 0;
        if (sel != n - 1)
        {
            int v = SEDCTL(field_d4c)->M_4BD5B0(sel);
            if (!((T519720Trigs*)W519720()->trig_298)->Move_5C07B0(sel, sel + 1))
                return 0;
            M_518850(v);
            M_5162E0(v);
            M_516600(v);
            field_8a4 = field_d4c->M_4BD3E0();
        }
    }
    return 1;
}

// 0x519890 — fill the +0xE24 unit drop-down: rebuild the +0x89C record
// table for the current player (line 0 = string 0x2775, id -1) and add
// every record.
MATCH_FUNC(0x519890)
int C_scr_sed::M_519890()
{
    field_e24->M_4B2AD0();
    T41F840Player* p = g_6645c4->M_41F840();
    if (!p)
        return 0;
    if (p->field_70 < 1)
        return 0;
    if (field_89c)
    {
        sub_5F90B0(field_89c);
        field_89c = 0;
    }
    field_8a0 = M_5154F0((T5E5CF0Player*)p, field_8f4) + 1;
    field_89c = 0;
    field_89c = (TSedRec*)sub_5F8FF0(field_8a0, 0x66);
    if (!field_89c)
        return 0;
    field_89c->id_64 = -1;
    M_506270(field_89c->name, 0x2775, 0x14);
    if (!M_515780(field_89c, field_8a0, p, field_8f4))
        return 0;
    for (int i = 0; i < field_8a0; i++)
        field_e24->M_4B2910(field_89c[i].name, field_89c[i].id_64);
    return 1;
}

// 0x5199A0 — record-filter mode (1..4, see 0x5154F0) of the current player's
// live master object type `id`; 1 when it isn't found, 0 without a player.
// WIP: only the tail differs: the original's last test (type 0x46, id 0x11D/0x2B0)
// has its own `mode = 3` copy and its fail path jumps back to the first `mode = 1`
// block; every else-if/nested spelling tried here merges the 3s instead.
static inline int Mode5199A0(T5E5CF0Player* p, int id, int& mode)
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
            else if (m->type_4 == 0x46 && m->id_10 != 0x11d && m->id_10 != 0x2b0)
                mode = 1;
            else
                mode = 3;
            break;
        }
    }
    return mode;
}
WIP_FUNC(0x5199A0)
int C_scr_sed::Mode_5199A0(int id)
{
    int mode = 1;
    T5E5CF0Player* p = SEDPL;
    if (!p)
        return 0;
    if (p->count_70 < 1)
        return 0;
    return Mode5199A0(p, id, mode);
}

// 0x51A120 — debug dump: in the editor (0x421850 == 1) with triggers, write
// "trigger_info.txt" with a "trigger #n  trigger name" line per trigger
// (the condition/effect walks are leftovers of stripped debug output).
// WIP: VC6 merges our two identical fopen arms into one; the original keeps
// both (only the two pushes hoisted, the arms differ in f's register/slot).
// Rest of the body (zero in ebx, f spilled to its slot) not yet verified.
extern void* __cdecl sub_5FCE01(const char* name, const char* mode);   // fopen
extern int __cdecl sub_5FD58E(void* f, const char* fmt, ...);          // fprintf
extern int __cdecl sub_5FCD00(void* f);                                 // fclose
typedef int (__cdecl *Sprintf51A120)(char* dst, const char* fmt, int n, char* name);
typedef int (__cdecl *Sprintf51A120b)(char* dst, const char* fmt);
typedef int (__cdecl *Fprintf51A120)(void* f, const char* text);
WIP_FUNC(0x51A120)
int C_scr_sed::DumpTriggers_51A120()
{
    void* f;
    char* name = 0;
    char text[256];
    if (g_6645c4->Get9B4_421850() != 1)
        return 0;
    if (!((T514World*)g_6645c4->field_41c)->trig_298)
        return 0;
    if (*field_eb4->scn_6c->Name_4CE680() == 0)
    {
        f = sub_5FCE01("trigger_info.txt", "w");
        if (!f)
            return 0;
    }
    else if ((f = sub_5FCE01("trigger_info.txt", "w")) == 0)
        return 0;
    for (int i = 0; i < ((T514World*)g_6645c4->field_41c)->trig_298->Count_5C05A0(); i++)
    {
        TSedTrig* t = ((T514World*)g_6645c4->field_41c)->trig_298->Get_5C06B0(i);
        if (t)
        {
            text[0] = 0;
            name = 0;
            t->Name_5BFBB0(&name);
            if (name)
                ((Sprintf51A120)sub_5FCE14)(text, "\n\ntrigger #%d  trigger name :%s\n", i, name);
            else
                ((Sprintf51A120b)sub_5FCE14)(text, " unknown trigger \n");
            ((Fprintf51A120)sub_5FD58E)(f, text);
            int j;
            for (j = 0; j < t->Count_460650(); j++)
                t->Cond_5BF6B0(j);
            for (j = 0; j < t->Effs_5BF820(); j++)
                t->Eff_5BF970(j);
        }
    }
    sub_5FCD00(f);
    return 1;
}
