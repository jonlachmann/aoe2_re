#include "C_scr_game.hpp"
#include "globals.hpp"
#include "game/C_cluster_422A40.hpp"
#include "crt/crt_callees.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "C_pnl_lst.hpp"
#include "sim/C_vt62AAE0.hpp"

#include "crt/win32_imports.hpp"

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

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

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

static inline void Link4D70(G4D70Msg* a, G4D70Msg* b, G4D70Msg* c) { a->f_390 = b; a->f_394 = c; }
#pragma intrinsic(memset)
// 0x4D70C0 — the game screen constructor ("Game Screen", vtable 0x624914, base
// screen ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0). Written as the ctor of an
// address-suffixed view over a local screen base, like 0x4EB4B0/0x4F4920. Loads
// the interface shapes, creates the main view (+0x1064), the diamond map
// (+0x1068), the unit/command buttons (+0x1074[29], +0x10E8..+0x1104), the
// message/score/timer panels and the unit info panel, then lays the screen out.
// Failed creations set +0xDC and return: `goto fail` is the shared const
// block at the end; the f_1068 null/dc and Setup_443B00 checks are separate
// inline copies (one `||` merged the second into the Setup_5D2410 one); the
// six message-panel null/dc checks are inline copies (Rule 1: they make the
// constant 1 an ebp range, orig `mov [esi+0xdc],ebp`) cross-jumped into the
// `||` block of the six Setup_04 calls, which lands at the end.
// The f_1200/f_1814 double stores are deliberate: the original's
// `mov eax,[g]; mov eax,[eax+off]` reuse only appears for a value with two uses;
// VC6 drops the repeated store. The t/hk/v/vv locals and Link4D70 (loads
// before both stores) fix round-robin picks and load order.
// The ovl1/ovl2 valid tests read the byte through a volatile pointer: a
// FORCING spelling (record it): the original loads it with `mov al,[edi+0x14];
// cmp al,bl` (two eax picks that keep the scratch round-robin in step) and
// every plain spelling (!x, ==0, ternary, char locals, inline getters) folds
// to `cmp byte [edi+0x14],bl`; replace it when a natural form turns up.
// WIP: 686 instructions differ (was 1160; real ~208 after masking relocs,
// was 267; 10752 vs 10799 bytes). Left: the scratch round-robin is one step
// off again from the G4D70P68 creation (+0xA6C) through the button blocks
// (the t/hk/v/vv locals realign it up to there); orig keeps the
// f_116c->f_dc register re-tests (`cmp edx,ebx; jne` x2, our VC6 threads
// them away); the 0x42D580 dead-store loop (orig `mov [esp+0x10],eax`) is
// dropped.
// WIP: 188 instructions differ (was 200; permute: swapped name/pal decls, comm swap i+22, temp tmp1 Entry 0x13, field ptr fp1=&f_1068->f_154, swapped f_1750/f_1754 stores; cleaned tmp1 and brace formatting; kept fp1 for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 368/367 = codegen: the 0x1021 arm's GetString vcall +0x20 cross-jumps into the 0x1020 arm's call in ours (args pushed before the jmp)
// big-WIP 2026-12-17: 188 -> 25. pickdiff -a showed the rr breaks at every
// `f_1074[N]->f_2e4 = 100` / `->f_2e8 = 0` store: the original loads the button
// into eax each time (a pointer local: first free register, no rr pick), so the
// stores go through `{ G4D70Btn* b = f_1074[N]; ... }`; f_1750/f_1754 back in
// field order. Left: the fp1 store at 0x4D7AE1, the f_116c->f_dc re-tests, the
// dropped 0x42D580 dead store and two late rr picks.
// blk-near 2026-12-18: 7 tries + cached guided_search (no improvement), best blk 23 (baseline), no drop.
// Tried replace fp1/vv with direct assignment (44), swap vv/fp1 decl order (25), keep vv remove fp1 direct store (39),
// split vv decl/assign (25), split fp1 decl/assign (25), direct store with split vv (39), keep fp1 remove vv (43);
// guided_search 23 -> 23.
// cleaned-types wave 2026-12-20 (blk 23 -> 15): the f_154 store as `vv = f_1064; m = f_1068;
// m->f_154 = vv` (the original loads the map into ecx, the view into eax; the fp1 pointer form is
// gone), `v = APP4D70->f_b48; if (v)` (the original loads +0xB48 into eax before the compare) and
// `m = f_1128; w = f_1064; w->f_364 = m` (rr pick). Left: the f_1134 Show_14 load (original reuses
// edi, the dying &f_1134), the f_113c loop pointer through eax (`lea eax; mov ebp,eax`; a p walk
// and p[i] compile the same), the f_116c->f_dc re-tests (ours threads them; one || chain is the
// same code), the dropped 0x42D580 dead store (a block-scoped int and hk: still dropped).
// wave 5 2026-12-21 (blk 15 -> 8): the first f_116c->f_dc test through an inline accessor
// (accg sweep; all three sites also 8, the second or third alone 15).
static inline int Dc116c_4D70C0(C_scr_game_4D70C0* t) { return t->f_116c->f_dc; }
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

// 0x4DB790 — show (or hide) the paused line in the chat panel: "<paused>
// (<who>)" when the game is paused, else text 0x2330.
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf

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
#ifndef MATCHED_NATIVE
// copy-through getter: the soundSystem arg then reuses the base register (W11)
static inline int SndSys_4DB890() { int s = (int)g_game_6645c4->soundSystem_80; return s; }
#endif

// 0x4DC440 — slot +0x80 WM_MOUSEWHEEL: a wheel turn bound as hotkey 2/3/0/1
// (key 0xFF up / 0xFE down with matching ctrl/shift) runs that view command;
// otherwise it becomes the 0xFF / 0xFE key (key handler, WM_KEYDOWN + WM_KEYUP).
#include "ui/C_cluster_472E50.hpp"
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)

// 0x4DCB10 — play sound a1 (volume a2) through the comm sound service.

// 0x4DC860 — a new chat line `idx` arrived: before the window has scrolled to
// the end, clear the eight lines and fill them from idx down; afterwards
// shift every line up one (keeping its timer) and show idx in the last one.
extern char g_662be0[];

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
#include "globals.hpp"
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
static inline int KeyDigit(int k) { return k >= '0' && k <= '9'; }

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
extern "C" void __cdecl sub_4D6FC0(int v, int* color, int* shade);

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
// WIP: 140 instructions differ (was 175; permute: decl reorders, expanded id -= 0x14, temp tmp1, ++i, paren remove sel condition, comm swap 10==f17c4, swapped flag declaration/List call; cleaned pads, tmp1, paren around 0x14). Left: register/scheduling differences.
// WIP: 138 instructions differ (was 140; permute: moved int n decl before bt->overrideId2_144 and field pointer fp1 for f121c->f0 kept for gain; cleaned neutral tmp1). Left: register/scheduling differences.
// wave 6 2026-12-21 (blk 139 -> 131): the three block-scoped `short k = SlotIndex..` locals as one
// function-scope `short k` (scratchpad B6/tools/hoistdecl.py; any single one alone: no change).
// wave 6 2026-12-21 (blk 131 -> 117): the age-research button reads f121c->f6/idx_4 after the SlotIndex
// call (no `SRec1224* r = f121c` snapshot): the original reloads +0x121C there (C5 unname.py).
// Then the permuter's `int* fp1 = &f121c->f0` slot pointer (kept for gain before) is removed: 111.
// wave 6 2026-12-21 (blk 111 -> 110): the train button shape through an inline accessor (accx5 this-member).
static inline int TrainShape_4E6C30(TRIBE_Screen_Game* p) { return p->train_shape_1024; }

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

static inline int IsMilitary_4E7930(SGUnit_4E7A80* u)
{
    int t = u->master_8->cls_16;
    if (u->b48 == 2 && (t == 0 || t == 6 || t == 0xc || t == 0xd || t == 0x12 || t == 0x16
                        || t == 0x17 || t == 0x18 || t == 0x1a || t == 0x1c || t == 0x23
                        || t == 0x24 || t == 0x2c || t == 0x2d || t == 0x2e || t == 0x2f
                        || t == 0x32 || t == 0x33 || t == 0x36 || t == 0x14 || t == 0x3b
                        || t == 0x37))
        return 1;
    return 0;
}

// 0x4E7930 — next idle military unit (+0x48 == 2, 22 unit classes) after the
// selection (else after +0x17F0): select it and centre the view.
// WIP: register swap only: the original holds the selection in ecx and the
// class in eax (ours eax/ecx). Tried inline class test, static inline helper.
// W8 ralog: s (prio 3) carries an own eax-1 hint from `[eax+0x1A4]`, so the
// class t (prio 50, coloured first) avoids eax; every later rr pick rotates.
// Also tried an inline type accessor (short return): no change.
// WIP: blk 58 -> 41 via blk-near: split the inner ternary into if/else and
// inline the class test (both register-swap only, selection ecx/class eax vs
// ours eax/ecx; guided_search --force on blk 41 no gain).
// WIP: 108 flat instructions differ (blk 41; was blk 58; permute: named temps for id and result; cleaned pad). Left: register/scheduling differences.
static inline T41F840Player* Player_4E7930() { return g_game_6645c4->CurrentPlayer_41F840(); }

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

extern "C" int __cdecl abs(int);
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
extern "C" int __cdecl rand(void);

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
int __cdecl sub_4654F0(RGE_Static_Object** units, int n);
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

// 0x4B28B0 — validate the requested row against the +0x100 owner's chain, then
// (when the +0xF8 child exists) dispatch owner slot +0x11C with the +0x104 row
// word and hand the pointer plus 0 to the child's +0xFC slot.
MATCH_FUNC(0x4B28B0)
int SGPnl::M_4B28B0(int a)
{
    if (field_100->HasValue_4B6840(a))
    {
        if (field_f8 != 0)
            ((TListPanel*)field_f8)->SetTextLines_FC(
                (int)field_100->GetLineText_11C(
                    field_100->GetCurLine_4BCE60()), 0);
        return 1;
    }
    return 0;
}

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
// wave 6 2026-12-21: the first-region diff is the f_11a8 block (the f_1134 block already matches: the
// original loads [edi] into edi and copies it to ecx); slot pointer / `G4D70Pnl* p` forms there: 8..13.
WIP_FUNC(0x4D70C0)
C_scr_game_4D70C0::C_scr_game_4D70C0() : TScr4D70("Game Screen")
{
    int* pal;
    int col[4];
    G4D70Btn* grp[4];
    char name[0x200];
    int hk;
    int i;
    int v;
    RGE_Game_World* world;
    int mode;

    f_12e4 = 0;
    *(void**)this = &g_vt_624914;
    f_17e8 = 0x7fffffff;
    f_17ec = 0x7fffffff;
    f_17f0 = 0x7fffffff;
    f_17f4 = 0x7fffffff;
    f_17f8 = 0;
    f_17d8 = 0;
    f_17dc = 0;
    f_17e0 = 0;
    f_17e4 = 1;
    f_17d4 = 0;
    f_17f9 = 0;
    f_17fc = 0;
    f_1008 = 0;
    f_100c = 0;
    f_1010 = 0;
    f_1014 = 0;
    f_1018 = 0;
    f_101c = 0;
    f_1020 = 0;
    f_1024 = 0;
    f_1040 = 0;
    f_1048 = 0;
    f_104c = 0;
    f_1050 = 0;
    f_1054 = 0;
    f_1058 = 0;
    f_105c = 0;
    f_1060 = 0;
    f_110c = 0;
    f_1110 = 0;
    f_1064 = 0;
    f_1068 = 0;
    f_106c = 0;
    f_1070 = 0;
    f_11a4 = 0;
    f_11ac = 0;
    f_1108 = 0;
    f_1118 = 0;
    f_111c = 0;
    f_1120 = 0;
    f_1124 = 0;
    f_10ec = 0;
    f_10f0 = 0;
    f_10f4 = 0;
    f_10f8 = 0;
    f_10e8 = 0;
    f_10fc = 0;
    f_1100 = 0;
    f_1104 = 0;
    f_1128 = 0;
    memset(f_11f4, 0, sizeof(f_11f4));
    f_1130 = 0;
    f_1134 = 0;
    f_1138 = 0;
    f_1164 = 0;
    f_1168 = 0;
    f_116c = 0;
    f_1170 = 0;
    f_1174 = 0;
    f_1178 = 0;
    f_11a0 = 0;
    f_470 = 0;
    f_175c = 0;
    f_1760 = 0;
    f_1214 = 0;
    f_121c = 0;
    f_1220 = 0;
    f_1224 = 0;
    f_1228 = 0;
    f_1738 = 0;
    f_1740 = 0;
    f_1744 = 0;
    f_1748 = 0;
    f_174c = 0;
    f_1750 = 0;
    f_1754 = 0;
    f_1758 = 0;
    f_173c = 1;
    HistoryReset_4E7C60(0);
    HistoryReset_4E7C60(1);
    f_7e4 = 0;
    f_7e8 = 0;
    f_7ec = 0;
    f_17c4 = 0;
    f_17c8 = 1;
    f_17cc = 0;
    f_17d0 = 0;
    f_1804 = 0;
    f_82c = 0;
    f_1734 = 0;
    for (i = 0; i < 5; i++)
    {
        f_804[i] = 0;
        f_7f0[i] = 0;
    }
    memset(f_1028, 0, sizeof(f_1028));
    for (i = 0; i < 15; i++)
        f_11b0[i] = 0;
    for (i = 0; i < 29; i++)
        f_1074[i] = 0;
    f_11a8 = 0;
    for (i = 0; i < 10; i++)
        f_113c[i] = 0;
    for (i = 0; i < 8; i++)
        f_117c[i] = 0;
    f_119c = 8;
    world = APP4D70->f_41c;
    f_1200 = world;
    f_1200 = world;
    { int t = *(int*)(APP4D70->f_24 + 0x888); f_1204 = t; }
    f_1210 = f_1800 = f_1208 = timeGetTime();
    f_120c = 0x14d;
    f_122c = 0;
    f_122e = 0;
    f_1230 = 0;
    f_1232 = 0;
    f_1234 = -1;
    f_12c8 = 0;
    f_12cc = 0;
    f_12d0 = 0;
    f_12d4 = 0;
    f_12d8 = -1;
    f_12dc = -1;
    f_12e0 = 0;
    f_12e8 = 0;
    f_12ec = 0;
    f_12f0 = 0;
    f_12f4 = 0;
    f_12f8 = 0;
    f_12fc = 0;
    f_1300 = -1;
    f_1304 = -1;
    f_1308[0] = 0;
    g_740678 = 0;
    g_740674 = 0;
    f_1708 = 0;
    f_170c = -1;
    f_1710 = 0;
    f_1714 = 0;
    f_1718 = 0;
    f_171c = 0;
    f_1720 = 100;
    f_1724 = timeGetTime();
    f_1728 = 1000;
    f_172c = timeGetTime();
    f_1730 = 0;
    f_1794 = 1;
    f_1798 = 1000;
    f_179c = timeGetTime();
    f_17a0 = 0;
    f_17a4 = 0;
    f_17a8 = 0;
    f_17ac = 0;
    f_17b0 = 0;
    f_17b4 = 0;
    f_17b8 = 0;
    f_17bc = 0;
    f_17c0 = 0;
    f_17fa = 0;
    f_1808 = 0;
    mode = APP4D70->f_1c8c;
    f_1814 = mode;
    f_1814 = mode;
    f_1818 = 1;
    hk = (int)APP4D70->f_6c;
    if (!M_4B9B60(hk, "game.sin", 0xc388, 1))
        goto fail;

    f_1024 = new TShape("btn_civ.shp", 0xc62a);
    if (!f_1024 || !f_1024->valid_14)
        goto fail;
    f_1020 = new TShape("btn_res.shp", 0xc629);
    if (!f_1020 || !f_1020->valid_14)
        goto fail;
    f_101c = new TShape("btn_frm.shp", 0xc621);
    if (!f_101c || !f_101c->valid_14)
        goto fail;
    for (i = 1; i <= 4; i++)
    {
        sprintf(name, "ico_bld%d.shp", i);
        f_1028[i] = new TShape(name, i + 0xc610);
        if (!f_1028[i] || !f_1028[i]->valid_14)
            goto fail;
    }
    f_1028[0] = f_1028[1];
    f_1040 = new TShape("btnunit.shp", 0xc63f);
    if (!f_1040 || !f_1040->valid_14)
        goto fail;
    f_1044 = new TShape("btngame.shp", 0xc641);
    if (!f_1044 || !f_1044->valid_14)
        goto fail;
    f_1048 = new TShape("btnmisc.shp", 0xc640);
    if (!f_1048 || !f_1048->valid_14)
        goto fail;
    f_104c = new TShape("btnwrk.shp", 0xc738);
    if (!f_104c || !f_104c->valid_14)
        goto fail;
    f_1050 = new TShape("ovl1.shp", 0xcf12);
    if (f_1050 && !*(volatile unsigned char*)&f_1050->valid_14)
    {
        delete f_1050;
        f_1050 = 0;
    }
    f_1054 = new TShape("ovl2.shp", 0xcf13);
    if (f_1054 && !*(volatile unsigned char*)&f_1054->valid_14)
    {
        delete f_1054;
        f_1054 = 0;
    }
    f_1058 = new TShape("a1.shp", 0xc664);
    if (!f_1058 || !f_1058->valid_14)
        goto fail;
    f_105c = new TShape("a2.shp", 0xc665);
    if (!f_105c || !f_105c->valid_14)
        goto fail;
    f_1060 = new TShape("a3.shp", 0xc666);
    if (!f_1060 || !f_1060->valid_14)
        goto fail;
    f_1064 = new G4D70View();
    if (!f_1064 || f_1064->f_dc)
        goto fail;
    if (!f_1064->Setup_5D2410(f_20, this, 0, 0, 0, 0, 0, 1, "Main View"))
    {
        f_dc = 1;
        return;
    }
    f_1064->SetTable_5D4000(f_1200);
    f_1064->SetWorld_5D40C0(APP4D70->CurrentPlayer_41F840());
    f_1068 = new G4D70Map();
    if (!f_1068 || f_1068->f_dc)
    {
        f_dc = 1;
        return;
    }
    v = APP4D70->f_10a0;
    if (!f_1068->Setup_443B00(f_20, this, 0, 0, 0, 0, 0, 0, v))
    {
        f_dc = 1;
        return;
    }
    f_1068->SetWorld_443D90(f_1200);
    f_1068->SetPlayer_4441C0(APP4D70->CurrentPlayer_41F840());
    { G4D70View* vv = f_1064; G4D70Map* m = f_1068; m->f_154 = vv; }
    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    f_106c = new G4D70P68(f_20, this, pal[0], APP4D70->CurrentPlayer_41F840());
    if (!f_106c || f_106c->f_dc)
        goto fail;
    pal = (int*)APP4D70->Entry_41F6A0(7);
    f_1070 = new G4D70P74(f_20, this, pal[0], pal[1], pal[2], f_1040, f_1024, f_1028,
                          APP4D70->CurrentPlayer_41F840());
    if (!f_1070 || f_1070->f_dc)
        goto fail;
    pal = (int*)APP4D70->Entry_41F6A0(6);
    hk = APP4D70->Sound_41F6E0(1);
    for (i = 0; i < 29; i++)
    {
        f_1074[i] = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
        if (!f_1074[i] || f_1074[i]->f_dc)
            goto fail;
        f_1074[i]->SetTextColors_4AF800(0, 0xffffff, 0);
        f_1074[i]->M_4B0EA0(1);
    }

    f_1074[27]->Set_4AF4B0(0, 0xa8, 0);
    f_1074[27]->SetTextId_5A5D90(0x1031);
    f_1074[27]->SetE8_4A21B0(0x1351, -1);
    { G4D70Btn* b = f_1074[27]; b->f_2e4 = 100; }
    f_1074[27]->SetInt_5AED50(6);
    { G4D70Btn* b = f_1074[27]; b->f_2e8 = 0; }
    f_1074[27]->M_4AF360((int)f_1044, 8, 0, 0, 1, 0);
    f_1074[27]->Set_4AF930(3, 0x85, 0x83, 0x83, 0x80, 0x80, 0xce);
    SetButton_4DFDB0(f_1074[27], 0, 0xa8, 0, APP4D70->GetString_20(0x1031), 0);

    f_1074[15]->Set_4AF4B0(0, 0xd, 0);
    f_1074[15]->SetTextId_5A5D90(0x1011);
    f_1074[15]->SetE8_4A21B0(0x1331, -1);
    { G4D70Btn* b = f_1074[15]; b->f_2e4 = 100; }
    f_1074[15]->SetInt_5AED50(6);
    { G4D70Btn* b = f_1074[15]; b->f_2e8 = 0; }
    f_1074[15]->M_4AF360((int)f_1044, 2, 0, 0, 1, 0);
    f_1074[15]->Set_4AF930(3, 0x85, 0x83, 0x83, 0x80, 0x80, 0xce);
    SetButton_4DFDB0(f_1074[15], 0, 0xd, 0, APP4D70->GetString_20(0x1011), 0);

    f_1074[16]->Set_4AF4B0(0, 0xe, 0);
    f_1074[16]->SetTextId_5A5D90(0x1012);
    f_1074[16]->SetE8_4A21B0(0x1332, -1);
    { G4D70Btn* b = f_1074[16]; b->f_2e4 = 100; }
    f_1074[16]->SetInt_5AED50(6);
    { G4D70Btn* b = f_1074[16]; b->f_2e8 = 0; }
    f_1074[16]->M_4AF360((int)f_1044, 6, 0, 0, 1, 0);
    f_1074[16]->Set_4AF930(3, 0x85, 0x83, 0x83, 0x80, 0x80, 0xce);
    SetButton_4DFDB0(f_1074[16], 0, 0xe, 0, APP4D70->GetString_20(0x1012), 0);

    f_1074[17]->Set_4AF4B0(0, 0xf, 0);
    f_1074[17]->SetTextId_5A5D90(0x1013);
    f_1074[17]->SetE8_4A21B0(0x1333, -1);
    { G4D70Btn* b = f_1074[17]; b->f_2e4 = 100; }
    f_1074[17]->SetInt_5AED50(6);
    { G4D70Btn* b = f_1074[17]; b->f_2e8 = 0; }
    f_1074[17]->M_4AF360((int)f_1044, 0, 0, 0, 1, 0);
    f_1074[17]->Set_4AF930(3, 0x85, 0x83, 0x83, 0x80, 0x80, 0xce);
    SetButton_4DFDB0(f_1074[17], 0, 0xf, 0, APP4D70->GetString_20(0x1013), 0);

    f_1074[20]->Set_4AF4B0(0, 0x95, 0);
    f_1074[20]->SetTextId_5A5D90(0x9ca5);
    f_1074[20]->SetE8_4A21B0(0xa08d, -1);
    { G4D70Btn* b = f_1074[20]; b->f_2e4 = 100; }
    f_1074[20]->SetInt_5AED50(6);
    { G4D70Btn* b = f_1074[20]; b->f_2e8 = 0; }
    f_1074[20]->M_4AF360((int)f_1044, 4, 0, 0, 1, 0);
    f_1074[20]->Set_4AF930(3, 0x85, 0x83, 0x83, 0x80, 0x80, 0xce);
    SetButton_4DFDB0(f_1074[20], 0, 0x95, 0, APP4D70->GetString_20(0x9ca5), 0);

    f_1074[19]->Set_4AF4B0(0, 0x18, 0);
    { G4D70Btn* b = f_1074[19]; b->f_2e4 = 100; }
    f_1074[19]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[19]; b->f_2e8 = 0; }
    f_1074[19]->Set_5A6790();
    f_1074[19]->SetShape_4AF4D0(0, (int)f_1048, 6);
    if (!((TRIBE_World*)f_1200)->field_214)
    {
        SetButton_4DFDB0(f_1074[19], 0, 0x18, 0, APP4D70->GetString_20(0x1014), 0);
        f_1074[19]->SetE8_4A21B0(0x1334, -1);
    }
    else
    {
        SetButton_4DFDB0(f_1074[19], 0, 0x18, 0, APP4D70->GetString_20(0x1015), 0);
        f_1074[19]->SetE8_4A21B0(0x1335, -1);
    }

    f_1074[22]->Set_4AF4B0(0, 0x28, 0);
    f_1074[22]->Set_4AF4B0(1, 0x28, 0);
    f_1074[22]->SetTextId_5A5D90(0x9c72);
    f_1074[22]->SetE8_4A21B0(0xa05a, -1);
    { G4D70Btn* b = f_1074[22]; b->f_2e4 = 100; }
    f_1074[22]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[22]; b->f_2e8 = 0; }
    f_1074[22]->Set_5A6790();
    f_1074[22]->SetShape_4AF4D0(0, (int)f_1048, 8);
    f_1074[22]->SetShape_4AF4D0(1, (int)f_1048, 8);
    SetButton_4DFDB0(f_1074[22], 0, 0x28, 0, APP4D70->GetString_20(0x9c72), 0);

    f_1074[23]->Set_4AF4B0(0, 0x29, 0);
    f_1074[23]->Set_4AF4B0(1, 0x29, 0);
    f_1074[23]->SetTextId_5A5D90(0x9c73);
    f_1074[23]->SetE8_4A21B0(0xa05b, -1);
    { G4D70Btn* b = f_1074[23]; b->f_2e4 = 100; }
    f_1074[23]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[23]; b->f_2e8 = 0; }
    f_1074[23]->Set_5A6790();
    f_1074[23]->SetShape_4AF4D0(0, (int)f_1048, 4);
    f_1074[23]->SetShape_4AF4D0(1, (int)f_1048, 4);
    SetButton_4DFDB0(f_1074[23], 0, 0x29, 0, APP4D70->GetString_20(0x9c73), 0);

    f_1074[24]->Set_4AF4B0(0, 0x2a, 0);
    f_1074[24]->Set_4AF4B0(1, 0x2a, 0);
    f_1074[24]->SetTextId_5A5D90(0x9c75);
    f_1074[24]->SetE8_4A21B0(0xa05d, -1);
    { G4D70Btn* b = f_1074[24]; b->f_2e4 = 100; }
    f_1074[24]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[24]; b->f_2e8 = 0; }
    f_1074[24]->Set_5A6790();
    f_1074[24]->SetShape_4AF4D0(0, (int)f_1048, 10);
    f_1074[24]->SetShape_4AF4D0(1, (int)f_1048, 10);
    SetButton_4DFDB0(f_1074[24], 0, 0x2a, 0, APP4D70->GetString_20(0x9c75), 0);

    for (i = 0; i < 3; i++)
        f_1074[i + 22]->SetRadioGroup_4AF400((int*)&f_1074[22], 3);
    f_1074[22]->SelectRadio_4AF870();
    f_1074[21]->Show_14(0);

    f_1074[25]->Set_4AF4B0(0, 0xa1, 0);
    f_1074[25]->SetTextId_5A5D90(0x9cac);
    f_1074[25]->SetE8_4A21B0(0xa094, -1);
    { G4D70Btn* b = f_1074[25]; b->f_2e4 = 100; }
    f_1074[25]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[25]; b->f_2e8 = 0; }
    f_1074[25]->Set_5A6790();
    f_1074[25]->SetShape_4AF4D0(0, (int)f_1048, 12);
    SetButton_4DFDB0(f_1074[25], 0, 0xa1, 0, APP4D70->GetString_20(0x9cac), 0);

    f_1074[26]->Set_4AF4B0(0, 0x32, 0);
    f_1074[26]->SetTextId_5A5D90(0x102c);
    f_1074[26]->SetE8_4A21B0(0x134c, -1);
    { G4D70Btn* b = f_1074[26]; b->f_2e4 = 100; }
    f_1074[26]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[26]; b->f_2e8 = 0; }
    f_1074[26]->Set_5A6790();
    f_1074[26]->SetShape_4AF4D0(0, (int)f_1048, 14);
    SetButton_4DFDB0(f_1074[26], 0, 0x32, 0, APP4D70->GetString_20(0x102c), 0);

    v = APP4D70->f_b48;
    if (v)
    {
        f_1074[18]->Set_4AF4B0(0, 0xa2, 0);
        f_1074[18]->SetTextId_5A5D90(0x9cae);
        f_1074[18]->SetE8_4A21B0(0xa096, -1);
        SetButton_4DFDB0(f_1074[18], 0, 0xa2, 0, APP4D70->GetString_20(0x9cae), 0);
    }
    else
    {
        f_1074[18]->Set_4AF4B0(0, 0x15, 0);
        f_1074[18]->SetTextId_5A5D90(0x9cad);
        f_1074[18]->SetE8_4A21B0(0xa095, -1);
        SetButton_4DFDB0(f_1074[18], 0, 0x15, 0, APP4D70->GetString_20(0x9cad), 0);
    }
    { G4D70Btn* b = f_1074[18]; b->f_2e4 = 100; }
    f_1074[18]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[18]; b->f_2e8 = 0; }
    f_1074[18]->Set_5A6790();
    f_1074[18]->SetShape_4AF4D0(0, (int)f_1048, 0);

    if (APP4D70->f_1c8c)
    {
        f_1074[28]->Set_4AF4B0(0, 0xa9, 0);
        f_1074[28]->SetTextId_5A5D90(0x1021);
        f_1074[28]->SetE8_4A21B0(0x1341, -1);
        SetButton_4DFDB0(f_1074[28], 0, 0xa6, 0, APP4D70->GetString_20(0x1021), 0);
    }
    else
    {
        f_1074[28]->Set_4AF4B0(0, 0xa6, 0);
        f_1074[28]->SetTextId_5A5D90(0x1020);
        f_1074[28]->SetE8_4A21B0(0x1340, -1);
        SetButton_4DFDB0(f_1074[28], 0, 0xa6, 0, APP4D70->GetString_20(0x1020), 0);
    }
    { G4D70Btn* b = f_1074[28]; b->f_2e4 = 100; }
    f_1074[28]->SetInt_5AED50(7);
    { G4D70Btn* b = f_1074[28]; b->f_2e8 = 0; }
    f_1074[28]->Set_5A6790();
    f_1074[28]->SetShape_4AF4D0(0, (int)f_1048, 16);

    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    f_1128 = new G4D70Msg(pal[0], pal[1], pal[2]);
    if (!f_1128 || f_1128->f_dc)
        goto fail;
    if (!f_1128->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0))
        goto fail;
    f_1128->M_4B6C30(2, 1, 1);
    { G4D70Msg* m = f_1128; G4D70View* w = f_1064; w->f_364 = m; }
    pal = (int*)APP4D70->Entry_41F6A0(0x16);
    for (i = 0; i < 3; i++)
    {
        f_11f4[i] = new G4D70Msg(pal[0], pal[1], pal[2]);
        if (!f_11f4[i] || f_11f4[i]->f_dc)
            goto fail;
        if (!f_11f4[i]->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0))
            goto fail;
        f_11f4[i]->M_4B6C30(2, 0, 1);
    }
    Link4D70(f_11f4[0], f_11f4[1], f_11f4[2]);
    Link4D70(f_11f4[1], f_11f4[0], f_11f4[2]);
    Link4D70(f_11f4[2], f_11f4[0], f_11f4[1]);

    M_4A4830(f_1064, &f_1130, "", 0, 0, 0, 0, 0xb, 0, 0, 1);
    if (f_1130)
    {
        f_1130->SetTextColors_4BBA80(0xffffff, 0);
        f_1130->SetBackground_4BBAC0(3, 0);
        f_1130->SetBackgroundShape_4BBAE0("timeline.shp", 0xc3e6);
        col[0] = *(int*)APP4D70->Entry_41F6A0(0xa);
        col[1] = *(int*)APP4D70->Entry_41F6A0(0x11);
        col[2] = *(int*)APP4D70->Entry_41F6A0(0x12);
        pal = (int*)APP4D70->Entry_41F6A0(0x13);
        col[3] = pal[0];
        f_1130->SetFont_4BB990(col, pal[1], pal[2]);
        f_1130->Show_14(0);
    }
    M_4A4570(f_1064, &f_1134, 0x232e, 0, 0, 0x258, 0x3c, 0xb, 1, 1, 0);
    if (f_1134)
    {
        f_1134->SetTextColors_4BBA80(0xffffff, 0);
        f_1134->Show_14(0);
    }
    M_4A4570(f_1064, &f_11a8, 0x2329, 0, 0, 0x258, 0x3c, 1, 1, 1, 0);
    if (f_11a8)
    {
        f_11a8->SetTextColors_4BBA80(0xffffff, 0);
        f_11a8->Show_14(0);
    }
    f_1138 = new G4D70Tim(f_20, f_1064);
    if (!f_1138 || f_1138->f_dc)
        goto fail;
    f_1138->Show_14(0);
    for (i = 0; i < 10; i++)
    {
        f_113c[i] = new G4D70Tim(f_20, f_1064);
        if (!f_113c[i] || f_113c[i]->f_dc)
            goto fail;
        f_113c[i]->Show_14(0);
    }
    APP4D70->Sound_41F6E0(1);
    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    f_1164 = new G4D70Msg(pal[0], pal[1], pal[2]);
    f_1168 = new G4D70Msg(pal[0], pal[1], pal[2]);
    f_116c = new G4D70Msg(pal[0], pal[1], pal[2]);
    f_1170 = new G4D70Msg(pal[0], pal[1], pal[2]);
    f_1174 = new G4D70Msg(pal[0], pal[1], pal[2]);
    f_1178 = new G4D70Msg(pal[0], pal[1], pal[2]);
    if (!f_1164 || f_1164->f_dc)
    {
        f_dc = 1;
        return;
    }
    if (!f_1168 || f_1168->f_dc)
    {
        f_dc = 1;
        return;
    }
    if (!f_116c || Dc116c_4D70C0(this))
    {
        f_dc = 1;
        return;
    }
    if (!f_1170 || f_116c->f_dc)
    {
        f_dc = 1;
        return;
    }
    if (!f_1174 || f_116c->f_dc)
    {
        f_dc = 1;
        return;
    }
    if (!f_1178 || f_1170->f_dc)
    {
        f_dc = 1;
        return;
    }
    if (!f_1164->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0)
        || !f_1168->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0)
        || !f_116c->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0)
        || !f_1170->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0)
        || !f_1174->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0)
        || !f_1178->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0))
    {
        f_dc = 1;
        return;
    }
    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    for (i = 0; i < 8; i++)
    {
        f_117c[i] = new G4D70Msg(pal[0], pal[1], pal[2]);
        if (!f_117c[i] || f_117c[i]->f_dc)
            goto fail;
        if (!f_117c[i]->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0))
            goto fail;
    }
    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    f_11a4 = new G4D70Txt();
    if (!f_11a4 || f_11a4->f_dc)
        goto fail;
    if (!f_11a4->M_4BA310(f_20, this, 0, 0, 0, 0, pal[0], pal[1], pal[2], 0, 0, 0, 0, 0, 0, 0))
        goto fail;
    f_11a4->SetAlign_4BB9E0(0, 0);
    if (g_6645d8)
        f_11a4->Show_14(0);
    pal = (int*)APP4D70->Entry_41F6A0(0xa);
    f_11ac = new G4D70Txt();
    if (!f_11ac || f_11ac->f_dc)
        goto fail;
    if (!f_11ac->M_4BA310(f_20, this, 0, 0, 0, 0, pal[0], pal[1], pal[2], 0, 1, 0, 0, 0, 0, 0))
        goto fail;
    f_11ac->SetAlign_4BB9E0(0, 1);
    if (APP4D70->f_914)
    {
        f_11ac->Show_14(1);
        f_106c->Show_14(0);
        if (!g_6645d8)
            f_11a4->Show_14(0);
    }
    else
    {
        f_11ac->Show_14(0);
        f_106c->Show_14(1);
        if (!g_6645d8)
            f_11a4->Show_14(1);
    }
    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    for (i = 1; i < 9; i++)
        v = g_comm_handler_664520->PlayerState_42D580(i);
    for (i = 0; i < 15; i++)
    {
        f_11b0[i] = new G4D70Msg(pal[0], pal[1], pal[2]);
        if (!f_11b0[i]->Setup_04(f_20, f_1064, 0, 0, 0, 0, 0))
            goto fail;
        if (!f_11b0[i] || f_11b0[i]->f_dc)
            goto fail;
    }
    pal = (int*)APP4D70->Entry_41F6A0(7);
    hk = APP4D70->Sound_41F6E0(1);
    f_11a0 = new G4D70Unit(f_20, this, 0, 0, 0, 0, pal[0], pal[1], pal[2], hk, this, f_1064,
                           f_1068);
    if (!f_11a0 || f_11a0->f_dc)
        goto fail;
    f_11a0->Show_14(0);
    for (i = 0; i < 29; i++)
        f_1074[i]->M_4A1E50(1, 0);
    f_110c = new TShape("btnmenu.shp", 0xcf10);
    pal = (int*)APP4D70->Entry_41F6A0(0xb);
    hk = APP4D70->Sound_41F6E0(0);
    f_10e8 = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_10ec = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_10f0 = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_10f4 = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_10f8 = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_10fc = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_1100 = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);
    f_1104 = new G4D70Btn(f_20, this, hk, pal[0], pal[1], pal[2], f_1040);

    f_10e8->SetTextId_5A5D90(0x15f90);
    f_10e8->SetE8_4A21B0(0x15ff4, -1);
    f_10e8->f_2e4 = 100;
    f_10e8->f_2e8 = 0;
    f_10e8->SetInt_5AED50(6);

    f_10ec->SetTextId_5A5D90(0x15f91);
    f_10ec->SetE8_4A21B0(0x15ff5, -1);
    f_10ec->f_2e4 = 100;
    f_10ec->f_2e8 = 0;
    f_10ec->SetInt_5AED50(6);
    f_10ec->SetMultiState_4AF490(2);
    f_10ec->SetShape_4AF4D0(0, f_45c, 0);
    f_10ec->SetShape_4AF4D0(1, f_45c, 2);
    f_10ec->Set_4AF930(4, f_328[0], f_328[1], f_328[2], f_328[3], f_328[4], f_328[5]);

    f_10f0->SetTextId_5A5D90(0x15f92);
    f_10f0->SetE8_4A21B0(0x15ff6, -1);
    f_10f0->f_2e4 = 100;
    f_10f0->f_2e8 = 0;
    f_10f0->SetInt_5AED50(6);
    f_10f0->SetMultiState_4AF490(2);
    f_10f0->SetShape_4AF4D0(0, f_45c, 0);
    f_10f0->SetShape_4AF4D0(1, f_45c, 2);
    f_10f0->Set_4AF930(4, f_328[0], f_328[1], f_328[2], f_328[3], f_328[4], f_328[5]);

    f_10f4->SetTextId_5A5D90(0x15f93);
    f_10f4->SetE8_4A21B0(0x15ff7, -1);
    f_10f4->f_2e4 = 100;
    f_10f4->f_2e8 = 0;
    f_10f4->SetInt_5AED50(6);
    f_10f4->SetMultiState_4AF490(2);
    f_10f4->SetShape_4AF4D0(0, f_45c, 0);
    f_10f4->SetShape_4AF4D0(1, f_45c, 2);
    f_10f4->Set_4AF930(4, f_328[0], f_328[1], f_328[2], f_328[3], f_328[4], f_328[5]);

    f_10f8->SetTextId_5A5D90(0x15f94);
    f_10f8->SetE8_4A21B0(0x15ff8, -1);
    f_10f8->f_2e4 = 100;
    f_10f8->f_2e8 = 0;
    f_10f8->SetInt_5AED50(6);

    f_10fc->SetTextId_5A5D90(0x15f95);
    f_10fc->SetE8_4A21B0(0x15ff9, -1);
    f_10fc->f_2e4 = 100;
    f_10fc->f_2e8 = 0;
    f_10fc->SetInt_5AED50(6);

    f_1100->SetTextId_5A5D90(0x15f96);
    f_1100->SetE8_4A21B0(0x15ffa, -1);
    f_1100->f_2e4 = 100;
    f_1100->f_2e8 = 0;
    f_1100->SetInt_5AED50(6);

    f_1104->SetTextId_5A5D90(0x15f97);
    f_1104->SetE8_4A21B0(0x15ffb, -1);
    f_1104->f_2e4 = 100;
    f_1104->f_2e8 = 0;
    f_1104->SetInt_5AED50(6);

    M_4A4570(this, &f_1118, 0x2f48, 100, 100, 100, 0x1e, 0xb, 0, 0, 1);
    M_4A4570(this, &f_111c, 0x2f46, 100, 100, 100, 0x1e, 0xb, 0, 0, 1);
    M_4A4570(this, &f_1120, 0x2f47, 100, 100, 100, 0x1e, 0xb, 0, 0, 1);
    M_4A4ED0(this, &f_1124, 0x9e, 100, 0x20, 0x1e, 0x8a, 0x18, 0xb);
    ((G4D70Drop*)f_1124)->f_100->SetBackground_4BBAC0(1, 0x3d);
    grp[0] = f_10f8;
    grp[1] = f_10fc;
    grp[2] = f_1100;
    grp[3] = f_1104;
    for (i = 0; i < 4; i++)
        grp[i]->SetRadioGroup_4AF400((int*)grp, 4);
    f_1104->SelectRadio_4AF870();
    f_10e8->SetShape_4AF4D0(0, (int)f_110c, 0);
    f_10e8->SetInt_5AED50(2);
    f_10f8->SetShape_4AF4D0(0, (int)f_110c, 2);
    f_10f8->SetShape_4AF4D0(1, (int)f_110c, 2);
    f_10f8->SetInt_5AED50(2);
    f_1100->SetShape_4AF4D0(0, (int)f_110c, 4);
    f_1100->SetShape_4AF4D0(1, (int)f_110c, 4);
    f_1100->SetInt_5AED50(2);
    f_1104->SetShape_4AF4D0(0, (int)f_110c, 6);
    f_1104->SetShape_4AF4D0(1, (int)f_110c, 6);
    f_1104->SetInt_5AED50(2);
    f_10fc->SetShape_4AF4D0(0, (int)f_110c, 8);
    f_10fc->SetShape_4AF4D0(1, (int)f_110c, 8);
    f_10fc->SetInt_5AED50(2);
    f_1118->M_4BBA40(3);
    f_111c->M_4BBA40(3);
    f_1120->M_4BBA40(3);
    Layout_4E45C0(0, 0, 0);
    M_4DA600(f_14, f_18);
    SetCurrChild_4A1DD0(f_1064);
    SetPlayer_4DF230(PLAYER4D70->f_9c, PLAYER4D70->f_9c);
    f_12c8 = 20000;
    f_12cc = timeGetTime();
    f_1138->Refresh_5AC630();
    f_1138->SetPlayer_5AC660(0, 0);
    for (i = 0; i < 10; i++)
    {
        f_113c[i]->Refresh_5AC630();
        f_113c[i]->SetPlayer_5AC660(0, 0);
    }
    FillScores_4E0110();
    if (((TRIBE_World*)f_1200)->field_215)
        SetPanelMode_4E84C0(1);
    f_180c = 0;
    f_180d = 0;
    f_180e = 0;
    for (i = 1; i < 9; i++)
    {
        v = g_comm_handler_664520->PlayerState_42D580(i);
        switch (v)
        {
        case 4:
            f_180c++;
            break;
        case 2:
            f_180d++;
            break;
        }
    }
    f_180e = f_180d + f_180c;
    APP4D70->Set9D0_421B60(0);
    g_740680 = ((G4D70Snd*)f_1200->obj_70)->AddId_524690(0xb92, 0, 0, 0, 0, 0x13, 0);
    M_4E8570();
    return;
fail:
    f_dc = 1;
}
#pragma function(memset)
#endif
#undef APP4D70
#undef PLAYER4D70
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
MATCH_FUNC(0x4D9AF0)
TRIBE_Screen_Game* TRIBE_Screen_Game::D_4D9AF0(int flags)
{
    ((Td4d9b10*)this)->Other_4d9b10();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D9B10)
C_scr_game_4D9B10::~C_scr_game_4D9B10()
{
    int i;

    if (g_740680) {
        game_1200->cmd_70->Remove_5246F0(g_740680);
        g_740680 = 0;
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Config Dialog");
    if (sound_17ac) {
        if (sound_17ac->IsPlaying_520C40())
            sound_17ac->Stop_520BA0();
        delete (SGSound*)sound_17ac;
        sound_17ac = 0;
    }
    if (shape_1008[0]) { delete shape_1008[0]; shape_1008[0] = 0; }
    if (shape_1008[1]) { delete shape_1008[1]; shape_1008[1] = 0; }
    if (shape_1008[2]) { delete shape_1008[2]; shape_1008[2] = 0; }
    if (shape_1008[3]) { delete shape_1008[3]; shape_1008[3] = 0; }
    if (shape_1008[4]) { delete shape_1008[4]; shape_1008[4] = 0; }
    if (shape_1008[5]) { delete shape_1008[5]; shape_1008[5] = 0; }
    if (shape_1008[6]) { delete shape_1008[6]; shape_1008[6] = 0; }
    if (shape_1008[7]) { delete shape_1008[7]; shape_1008[7] = 0; }
    if (shape_1040[0]) { delete shape_1040[0]; shape_1040[0] = 0; }
    if (shape_1040[1]) { delete shape_1040[1]; shape_1040[1] = 0; }
    if (shape_1040[2]) { delete shape_1040[2]; shape_1040[2] = 0; }
    if (shape_1040[3]) { delete shape_1040[3]; shape_1040[3] = 0; }
    if (shape_1040[4]) { delete shape_1040[4]; shape_1040[4] = 0; }
    if (shape_1040[5]) { delete shape_1040[5]; shape_1040[5] = 0; }
    if (shape_1040[6]) { delete shape_1040[6]; shape_1040[6] = 0; }
    if (shape_1040[7]) { delete shape_1040[7]; shape_1040[7] = 0; }
    if (shape_1040[8]) { delete shape_1040[8]; shape_1040[8] = 0; }
    for (i = 1; i < 5; i++) {
        if (shape_1028[i]) {
            delete shape_1028[i];
            shape_1028[i] = 0;
        }
    }
    if (rec_121c) { free_5F90B0(rec_121c); rec_121c = 0; }
    if (rec_1220) { free_5F90B0(rec_1220); rec_1220 = 0; }
    if (rec_1224) { free_5F90B0(rec_1224); rec_1224 = 0; }
    if (rec_1228) { free_5F90B0(rec_1228); rec_1228 = 0; }
    for (i = 0; i < 8; i++) {
        if (chat_117c[i]) { delete chat_117c[i]; chat_117c[i] = 0; }
    }
    for (i = 0; i < 29; i++) {
        if (btn_1074[i]) { delete btn_1074[i]; btn_1074[i] = 0; }
    }
    if (pnl_11ac) { delete pnl_11ac; pnl_11ac = 0; }
    if (pnl_11a4) { delete pnl_11a4; pnl_11a4 = 0; }
    for (i = 0; i < 15; i++) {
        if (rows_11b0[i]) { delete rows_11b0[i]; rows_11b0[i] = 0; }
    }
    if (pnl_106c) { delete pnl_106c; pnl_106c = 0; }
    if (pnl_1070) { delete pnl_1070; pnl_1070 = 0; }
    if (pnl_1134) { delete pnl_1134; pnl_1134 = 0; }
    if (pnl_1130) { delete pnl_1130; pnl_1130 = 0; }
    if (pnl_1128) { delete pnl_1128; pnl_1128 = 0; }
    for (i = 0; i < 3; i++) {
        if (pnl_11f4[i]) { delete pnl_11f4[i]; pnl_11f4[i] = 0; }
    }
    if (pnl_1138) { delete pnl_1138; pnl_1138 = 0; }
    for (i = 0; i < 10; i++) {
        if (pnl_113c[i]) { delete pnl_113c[i]; pnl_113c[i] = 0; }
    }
    if (pnl_1178) { delete pnl_1178; pnl_1178 = 0; }
    if (pnl_1174) { delete pnl_1174; pnl_1174 = 0; }
    if (pnl_1170) { delete pnl_1170; pnl_1170 = 0; }
    if (pnl_116c) { delete pnl_116c; pnl_116c = 0; }
    if (pnl_1168) { delete pnl_1168; pnl_1168 = 0; }
    if (pnl_1164) { delete pnl_1164; pnl_1164 = 0; }
    if (ovl_11a0) { delete ovl_11a0; ovl_11a0 = 0; }
    if (pnl_11a8) { delete pnl_11a8; pnl_11a8 = 0; }
    if (pnl_1108) Destroy_4A2120(&pnl_1108);
    delete shape_110c;
    if (pnl_1118) Destroy_4A2120(&pnl_1118);
    if (pnl_111c) Destroy_4A2120(&pnl_111c);
    if (pnl_1120) Destroy_4A2120(&pnl_1120);
    if (pnl_1124) Destroy_4A2120(&pnl_1124);
    if (pnl_10ec) Destroy_4A2120(&pnl_10ec);
    if (pnl_10f0) Destroy_4A2120(&pnl_10f0);
    if (pnl_10f4) Destroy_4A2120(&pnl_10f4);
    if (pnl_10f8) Destroy_4A2120(&pnl_10f8);
    if (pnl_10e8) Destroy_4A2120(&pnl_10e8);
    if (pnl_10fc) Destroy_4A2120(&pnl_10fc);
    if (pnl_1100) Destroy_4A2120(&pnl_1100);
    if (pnl_1104) Destroy_4A2120(&pnl_1104);
    if (view_1064) { delete view_1064; view_1064 = 0; }
    if (map_1068) { delete map_1068; map_1068 = 0; }
}
#endif
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DA260 — re-apply the command buttons' help strings (after a language or
// mode change): help-mode and +0x1C8C toggles pick the alternative texts.
MATCH_FUNC(0x4DA260)
void TRIBE_Screen_Game::RefreshHelp_4DA260()
{
    SetButton_4DFDB0(btn_1074[27], 0, 0xa8, 0, g_game_6645c4->GetStringStatic_020(0x1031), 0);
    SetButton_4DFDB0(btn_1074[15], 0, 0xd, 0, g_game_6645c4->GetStringStatic_020(0x1011), 0);
    SetButton_4DFDB0(btn_1074[16], 0, 0xe, 0, g_game_6645c4->GetStringStatic_020(0x1012), 0);
    SetButton_4DFDB0(btn_1074[17], 0, 0xf, 0, g_game_6645c4->GetStringStatic_020(0x1013), 0);
    SetButton_4DFDB0(btn_1074[20], 0, 0x95, 0, g_game_6645c4->GetStringStatic_020(0x9ca5), 0);
    SetButton_4DFDB0(btn_1074[19], 0, 0x18, 0, g_game_6645c4->GetStringStatic_020(0x1024), 0);
    SetButton_4DFDB0(btn_1074[22], 0, 0x28, 0, g_game_6645c4->GetStringStatic_020(0x9c72), 0);
    SetButton_4DFDB0(btn_1074[23], 0, 0x29, 0, g_game_6645c4->GetStringStatic_020(0x9c73), 0);
    SetButton_4DFDB0(btn_1074[24], 0, 0x2a, 0, g_game_6645c4->GetStringStatic_020(0x9c75), 0);
    SetButton_4DFDB0(btn_1074[25], 0, 0xa1, 0, g_game_6645c4->GetStringStatic_020(0x9cac), 0);
    SetButton_4DFDB0(btn_1074[26], 0, 0x32, 0, g_game_6645c4->GetStringStatic_020(0x102c), 0);
    if (g_game_6645c4->helpMode_B48)
        SetButton_4DFDB0(btn_1074[18], 0, 0xa2, 0, g_game_6645c4->GetStringStatic_020(0x9cae), 0);
    else
        SetButton_4DFDB0(btn_1074[18], 0, 0x15, 0, g_game_6645c4->GetStringStatic_020(0x9cad), 0);
    if (g_game_6645c4->field_1C8C)
        SetButton_4DFDB0(btn_1074[28], 0, 0xa6, 0, g_game_6645c4->GetStringStatic_020(0x1021), 0);
    else
        SetButton_4DFDB0(btn_1074[28], 0, 0xa6, 0, g_game_6645c4->GetStringStatic_020(0x1020), 0);
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
MATCH_FUNC(0x4DA4A0)
void TRIBE_Screen_Game::Hook_4DA4A0(int a1)
{
    this->Hook_4A08C0(a1);
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
MATCH_FUNC(0x4DA4B0)
void TRIBE_Screen_Game::Overlap_4DA4B0(SGOvPanel_4DA4B0* p, int unused, int arg)
{
    SGOvPanel_4DA4B0* cur = (SGOvPanel_4DA4B0*)g_panel_system_66ea48.GetFocusPanel_47DA00();
    (void)unused;
    if (cur != 0) {
        TRect a = p->rect_24;
        TRect b = cur->rect_24;
        if ((((b.left >= a.left && b.left <= a.right)
              || (b.right >= a.left && b.right <= a.right)
              || (b.left < a.left && b.right > a.right))
             && ((b.top >= a.top && b.top <= a.bottom)
                 || (b.bottom >= a.top && b.bottom <= a.bottom)
                 || (b.top < a.top && b.bottom > a.bottom)))
            || (((a.left >= b.left && a.left <= b.right)
                 || (a.right >= b.left && a.right <= b.right)
                 || (a.left < b.left && a.right > b.right))
                && ((a.top >= b.top && a.top <= b.bottom)
                    || (a.bottom >= b.top && a.bottom <= b.bottom)
                    || (a.top < b.top && a.bottom > b.bottom))))
            cur->Redraw_20(arg);
    }
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DA590 - show/hide the eight unit-command buttons +0x10C0/+0x10CC..+0x10DC,
// +0x10BC and +0x10E4 (panel slot 8, +0x20).
MATCH_FUNC(0x4DA590)
void TRIBE_Screen_Game::ShowGroup_4DA590(int v)
{
    btn_1074[19]->SetRedraw_20(v);
    btn_1074[22]->SetRedraw_20(v);
    btn_1074[23]->SetRedraw_20(v);
    btn_1074[24]->SetRedraw_20(v);
    btn_1074[25]->SetRedraw_20(v);
    btn_1074[26]->SetRedraw_20(v);
    btn_1074[18]->SetRedraw_20(v);
    btn_1074[28]->SetRedraw_20(v);
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DA600 - game-screen resize (slot +0x50): base resize 0x4A11F0, then (with
// the view present) lay every panel out for 1280/1024/800 wide screens. The
// hidden panels are shown for the layout pass and their active flags restored
// afterwards; the chat line count follows the view height.
MATCH_FUNC(0x4DA600)
int TRIBE_Screen_Game::M_4DA600(int w, int h)
{
#ifndef MATCHED_NATIVE
    int act[3];
    int rows[15];
    TRIBE_Panel_Button** p;
    SGPnl** pp;
    int x, y, i;
    Resize_4A11F0(w, h);
    if (view_1064 == 0)
        return 0;
    pnl_1128->V_14(1);
    for (i = 0; i < 3; i++) {
        act[i] = pnl_11f4[i]->f6c;
        pnl_11f4[i]->V_14(1);
    }
    pnl_1164->V_14(1);
    pnl_1168->V_14(1);
    pnl_116c->V_14(1);
    pnl_1170->V_14(1);
    pnl_1174->V_14(1);
    pnl_1178->V_14(1);
    pnl_1130->V_14(1);
    for (i = 0; i < 15; i++) {
        if (rows_11b0[i]) {
            rows[i] = rows_11b0[i]->f6c;
            rows_11b0[i]->V_14(1);
        }
    }
    if (width_14 == 0x500) {
        if (((SGPnl*)ovl_11a0)->f6c) {
            ((SGPnl*)ovl_11a0)->V_1C(0, 0x20, 0x500, 0x1e);
            view_1064->V_1C(0, 0x3e, width_14, 0x2e8);
        } else
            view_1064->V_1C(0, 0x20, 0x500, 0x306);
        pnl_106c->V_1C(0, 0, 0x190, 0x20);
        map_1068->V_1C(0x364, 0x331, 0x18a, 0xc6);
        map_1068->LoadMask_443B50("map1280.bmp", 0xc4e9);
        pnl_11a4->V_1C(0x209, 3, 0x142, 0x14);
        pnl_11ac->V_1C(2, 2, 0x1a4, 0x10);
        pnl_1070->V_1C(0x153, 0x33b, 0x177, 0x96);
        for (y = 0x34d, p = btn_1074; y < 0x3c8; y += 0x29)
            for (x = 0x2c; x < 0xf9; x += 0x29) {
                (*p)->slot_007(x, y, 0x28, 0x28);
                (*p)->SetFrame_5A6870(0x24);
                p++;
            }
        btn_1074[18]->SetShape_4AF4D0(0, (int)shape_1060, 0);
        btn_1074[26]->SetShape_4AF4D0(0, (int)shape_1060, 2);
        btn_1074[23]->SetShape_4AF4D0(0, (int)shape_1060, 4);
        btn_1074[19]->SetShape_4AF4D0(0, (int)shape_1060, 6);
        btn_1074[22]->SetShape_4AF4D0(0, (int)shape_1060, 8);
        btn_1074[24]->SetShape_4AF4D0(0, (int)shape_1060, 0xa);
        btn_1074[25]->SetShape_4AF4D0(0, (int)shape_1060, 0xc);
        btn_1074[28]->SetShape_4AF4D0(0, (int)shape_1060, 0xe);
        btn_1074[24]->SetShape_4AF4D0(1, (int)shape_1060, 0xa);
        btn_1074[22]->SetShape_4AF4D0(1, (int)shape_1060, 8);
        btn_1074[23]->SetShape_4AF4D0(1, (int)shape_1060, 4);
        btn_1074[27]->slot_007(0x3d2, 6, 0x32, 0x11);
        btn_1074[20]->slot_007(0x40e, 6, 0x32, 0x11);
        btn_1074[15]->slot_007(0x44a, 6, 0x32, 0x11);
        btn_1074[16]->slot_007(0x486, 6, 0x32, 0x11);
        btn_1074[17]->slot_007(0x4c1, 6, 0x32, 0x11);
        btn_1074[26]->slot_007(0x377, 0x33d, 0x35, 0x35);
        btn_1074[25]->slot_007(0x376, 0x3bc, 0x35, 0x35);
        btn_1074[19]->slot_007(0x47c, 0x33a, 0x21, 0x21);
        btn_1074[18]->slot_007(0x4a3, 0x33a, 0x21, 0x21);
        btn_1074[28]->slot_007(0x4ba, 0x358, 0x21, 0x21);
        btn_1074[22]->slot_007(0x4bb, 0x3b2, 0x21, 0x21);
        btn_1074[23]->slot_007(0x4a2, 0x3cf, 0x21, 0x21);
        btn_1074[24]->slot_007(0x479, 0x3d3, 0x21, 0x21);
    } else if (width_14 == 0x400) {
        if (((SGPnl*)ovl_11a0)->f6c) {
            ((SGPnl*)ovl_11a0)->V_1C(0, 0x19, 0x400, 0x1e);
            view_1064->V_1C(0, 0x37, width_14, 0x21a);
        } else
            view_1064->V_1C(0, 0x19, 0x400, 0x238);
        pnl_106c->V_1C(0, 0, 0x190, 0x18);
        map_1068->V_1C(0x2b0, 0x257, 0x146, 0xa4);
        map_1068->LoadMask_443B50("map1024.bmp", 0xc4e8);
        pnl_11a4->V_1C(0x190, 3, 0x136, 0x14);
        pnl_11ac->V_1C(2, 2, 0x1a4, 0x10);
        pnl_1070->V_1C(0x11e, 0x268, 0x177, 0x96);
        for (y = 0x270, p = btn_1074; y < 0x2eb; y += 0x29)
            for (x = 0x25; x < 0xf2; x += 0x29) {
                (*p)->slot_007(x, y, 0x28, 0x28);
                (*p)->SetFrame_5A6870(0x24);
                p++;
            }
        btn_1074[18]->SetShape_4AF4D0(0, (int)shape_105c, 0);
        btn_1074[26]->SetShape_4AF4D0(0, (int)shape_105c, 2);
        btn_1074[23]->SetShape_4AF4D0(0, (int)shape_105c, 4);
        btn_1074[19]->SetShape_4AF4D0(0, (int)shape_105c, 6);
        btn_1074[22]->SetShape_4AF4D0(0, (int)shape_105c, 8);
        btn_1074[24]->SetShape_4AF4D0(0, (int)shape_105c, 0xa);
        btn_1074[25]->SetShape_4AF4D0(0, (int)shape_105c, 0xc);
        btn_1074[28]->SetShape_4AF4D0(0, (int)shape_105c, 0xe);
        btn_1074[24]->SetShape_4AF4D0(1, (int)shape_105c, 0xa);
        btn_1074[22]->SetShape_4AF4D0(1, (int)shape_105c, 8);
        btn_1074[23]->SetShape_4AF4D0(1, (int)shape_105c, 4);
        btn_1074[27]->slot_007(0x2d1, 4, 0x32, 0x11);
        btn_1074[20]->slot_007(0x30d, 4, 0x32, 0x11);
        btn_1074[15]->slot_007(0x349, 4, 0x32, 0x11);
        btn_1074[16]->slot_007(0x385, 4, 0x32, 0x11);
        btn_1074[17]->slot_007(0x3c0, 4, 0x32, 0x11);
        btn_1074[26]->slot_007(0x2cc, 0x266, 0x23, 0x23);
        btn_1074[25]->slot_007(0x2cb, 0x2cf, 0x23, 0x23);
        btn_1074[19]->slot_007(0x3a0, 0x264, 0x19, 0x19);
        btn_1074[18]->slot_007(0x3bb, 0x25e, 0x19, 0x19);
        btn_1074[28]->slot_007(0x3c4, 0x277, 0x19, 0x19);
        btn_1074[22]->slot_007(0x3c3, 0x2c5, 0x19, 0x19);
        btn_1074[23]->slot_007(0x3b6, 0x2dd, 0x19, 0x19);
        btn_1074[24]->slot_007(0x39a, 0x2d9, 0x19, 0x19);
    } else if (width_14 == 0x320) {
        if (((SGPnl*)ovl_11a0)->f6c) {
            ((SGPnl*)ovl_11a0)->V_1C(0, 0x19, 0x320, 0x1e);
            view_1064->V_1C(0, 0x37, width_14, 0x190);
        } else
            view_1064->V_1C(0, 0x19, 0x320, 0x1ae);
        pnl_106c->V_1C(0, 0, 0x182, 0x18);
        map_1068->V_1C(0x1ff, 0x1d1, 0x10a, 0x86);
        map_1068->LoadMask_443B50("map800.bmp", 0xc4eb);
        pnl_11a4->V_1C(0x182, 3, 0x76, 0x14);
        pnl_11ac->V_1C(2, 2, 0x1a4, 0x10);
        pnl_1070->V_1C(0xd2, 0x1d3, 0x12a, 0x84);
        for (y = 0x1d1, p = btn_1074; y < 0x24c; y += 0x29)
            for (x = 5; x < 0xd2; x += 0x29) {
                (*p)->slot_007(x, y, 0x28, 0x28);
                (*p)->SetFrame_5A6870(0x24);
                p++;
            }
        btn_1074[18]->SetShape_4AF4D0(0, (int)shape_1058, 0);
        btn_1074[26]->SetShape_4AF4D0(0, (int)shape_1058, 2);
        btn_1074[23]->SetShape_4AF4D0(0, (int)shape_1058, 4);
        btn_1074[19]->SetShape_4AF4D0(0, (int)shape_1058, 6);
        btn_1074[22]->SetShape_4AF4D0(0, (int)shape_1058, 8);
        btn_1074[24]->SetShape_4AF4D0(0, (int)shape_1058, 0xa);
        btn_1074[25]->SetShape_4AF4D0(0, (int)shape_1058, 0xc);
        btn_1074[28]->SetShape_4AF4D0(0, (int)shape_1058, 0xe);
        btn_1074[24]->SetShape_4AF4D0(1, (int)shape_1058, 0xa);
        btn_1074[22]->SetShape_4AF4D0(1, (int)shape_1058, 8);
        btn_1074[23]->SetShape_4AF4D0(1, (int)shape_1058, 4);
        btn_1074[27]->slot_007(0x1fa, 3, 0x32, 0x11);
        btn_1074[20]->slot_007(0x236, 3, 0x32, 0x11);
        btn_1074[15]->slot_007(0x272, 3, 0x32, 0x11);
        btn_1074[16]->slot_007(0x2ae, 3, 0x32, 0x11);
        btn_1074[17]->slot_007(0x2e9, 3, 0x32, 0x11);
        btn_1074[26]->slot_007(0x204, 0x1dd, 0x23, 0x23);
        btn_1074[25]->slot_007(0x204, 0x22a, 0x23, 0x23);
        btn_1074[19]->slot_007(0x2cf, 0x1dd, 0x19, 0x19);
        btn_1074[18]->slot_007(0x2ed, 0x1dd, 0x19, 0x19);
        btn_1074[28]->slot_007(0x300, 0x1f3, 0x19, 0x19);
        btn_1074[22]->slot_007(0x300, 0x21e, 0x19, 0x19);
        btn_1074[23]->slot_007(0x2ec, 0x233, 0x19, 0x19);
        btn_1074[24]->slot_007(0x2cf, 0x235, 0x19, 0x19);
    }
    pnl_11a8->V_18(2, 4, 4, 4, 4, 0x258, 0x258, 0x3c, 0x3c, 0, 0, 0, 0);
    pnl_1138->V_18(7, 4, 4, 4, 4, 0x12c, 0x12c, 0x14, 0x14, 0, 0, 0, 0);
    y = 0x18;
    pp = pnl_113c;
    for (i = 0; i < 10; i++) {
        (*pp)->V_18(9, 4, y, 4, 4, 0xaa, 0xaa, 0x14, 0x14, 0, 0, 0, 0);
        pp++;
        y += 0x14;
    }
    pnl_1128->V_18(8, 4, 0, 0xb8, 2, 0x21c, 0x21c, 0x28, 0x28, 0, 0, 0, 0);
    x = 0x22;
    pp = pnl_11f4;
    for (i = 0; i < 3; i++) {
        (*pp)->V_1C(4, x, 0x26e, 0x33);
        pp++;
        x += 0x3c;
    }
    pnl_1130->V_18(8, 4, 0, 0xb8, 3, 0x21c, 0x21c, 0x73, 0x73, 0, 0, 0, 0);
    x = (view_1064->M_5C07A0() - 500) / 2;
    pnl_1134->V_18(7, x, 8, x, 8, 0, 0, 0x14, 0x14, 0, 0, 0, 0);
    pnl_1164->V_18(8, 4, 0, 4, 0, 0, 0, 0x14, 0x14, 0, 0, 0, pnl_1128);
    pnl_1168->V_18(8, 4, 0, 4, 0, 0, 0, 0x14, 0x14, 0, 0, 0, pnl_1164);
    pnl_116c->V_18(8, 4, 0, 4, 0, 0, 0, 0x14, 0x14, 0, 0, 0, pnl_1168);
    pnl_1170->V_18(8, 4, 0, 4, 0, 0, 0, 0x14, 0x14, 0, 0, 0, pnl_116c);
    pnl_1174->V_18(8, 4, 0, 4, 0, 0, 0, 0x14, 0x14, 0, 0, 0, pnl_1170);
    pnl_1178->V_18(8, 4, 0, 4, 0, 0, 0, 0x14, 0x14, 0, 0, 0, pnl_1174);
    int off = 0;
    if (g_game_6645c4->Get928_421760() && g_game_6645c4->Get9A9_4217B0())
        off = 0xd6;
    for (i = 0; i < 8; i++)
        chat_117c[i]->V_1C(4, off + 0x14 + i * 0x14, 0x26c, 0x14);
    chat_n_119c = (view_1064->M_5C05A0() - 0x72 - off) / 20 > 8
        ? 8 : (view_1064->M_5C05A0() - 0x72 - off) / 20;
    for (short r = 14; r >= 0; r--) {
        if (rows_11b0[r])
            rows_11b0[r]->V_18(10, 4, 0, 4, r == 14 ? 4 : 0, 0xfb, 0xfb, 0x14, 0x14, 0, 0, 0,
                               r == 14 ? 0 : rows_11b0[r + 1]);
    }
    pnl_1128->V_14(0);
    for (i = 0; i < 3; i++) {
        if (act[i] == 0)
            pnl_11f4[i]->V_14(0);
    }
    pnl_1164->V_14(0);
    pnl_1168->V_14(0);
    pnl_116c->V_14(0);
    pnl_1170->V_14(0);
    pnl_1174->V_14(0);
    pnl_1178->V_14(0);
    pnl_1130->V_14(0);
    for (i = 0; i < 15; i++) {
        if (rows_11b0[i])
            rows_11b0[i]->V_14(rows[i]);
    }
    if (g_game_6645c4->CurrentPlayer_41F840())
        SetPlayer_4DF230(((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->f9c,
                         ((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->f9c);
    else {
        if (view_1064)
            view_1064->SetWorld_5D40C0(0);
        if (map_1068)
            map_1068->SetPlayer_4441C0(0);
        player_1214 = 0;
    }
    if (g_comm_handler_664520)
        Layout_4E45C0(g_comm_handler_664520->cmdLog_1610->playing_4 > 0, width_14, height_18);
#endif
    return 0;
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DB5A0 - game-screen draw: on a pending redraw (+0x38) re-flag the
// children (all of them only when a full redraw is due: +0x38 == 2, the view
// has 0x40B630 set, or the quick-message / help dialog has focus), then draw
// every child (or just the focused one) and report the non-view/map draw time
// to the app timing slot 0x15.
MATCH_FUNC(0x4DB5A0)
int TRIBE_Screen_Game::Draw_4DB5A0()
{
#ifndef MATCHED_NATIVE
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0 || g_game_6645c4->appActive_30 == 0
        || IsIconic(render_area_20->Wnd_4))
        return 0;
    unsigned start = timeGetTime();
    int all;
    if (need_redraw_38 == 2 || view_1064->M_40B630()
        || curr_child_3c == g_panel_system_66ea48.FindPanel_49F630("Send Quick Message Dialog")
        || curr_child_3c == g_panel_system_66ea48.FindPanel_49F630("Help Dialog"))
        all = 1;
    else
        all = 0;
    if (need_redraw_38) {
        if (all) {
            for (T4A2280Node* n = first_child_58; n; n = n->field_8)
                n->field_0->SetRedraw_20(need_redraw_38);
            if (parent_40 && parent_40->overlap_children_7c)
                parent_40->RedrawOverlaps_24(this, this, need_redraw_38);
            this->Draw_30();
        }
        need_redraw_38 = 0;
        just_drawn_84 = 1;
    }
    unsigned total = timeGetTime() - start;
    for (T4A2280Node* n = first_child_58; n; n = n->field_8) {
        unsigned t0 = timeGetTime();
        TPanel* p = n->field_0;
        if (all || p == curr_child_3c)
            p->slot_21();
        unsigned dt = timeGetTime() - t0;
        if (p != (TPanel*)view_1064 && p != (TPanel*)map_1068)
            total += dt;
    }
    g_game_6645c4->Add_41C800(0x15, total);
    just_drawn_84 = 0;
    return 0;
#else
    return 0;
#endif
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DB730 - game-screen slot 19 (+0x4C) idle update: run the app's 0x421EC0
// hook when app+0x200 is clear, terrain music + tooltip in game modes 4/6,
// 0x4E6430 when +0x17B8 is set, the button flash, then the panel-base tick.
MATCH_FUNC(0x4DB730)
int TRIBE_Screen_Game::Update_4DB730()
{
#ifndef MATCHED_NATIVE
    if (g_game_6645c4->field_200 == 0)
        g_game_6645c4->Hook_421EC0();
    if (g_game_6645c4->gameMode_1D8 == 4 || g_game_6645c4->gameMode_1D8 == 6) {
        TerrainMusic_4E1E10();
        UpdateTip_4E1FD0();
    }
    if (f17b8)
        ToggleButton_4E6430();
    Flash_4E6480();
    return this->M_4A1160();
#else
    return 0;
#endif
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
MATCH_FUNC(0x4DB790)
void TRIBE_Screen_Game::ShowPause_4DB790(int show, char* who)
{
    char buf[0x200];

    if (show)
    {
        if (g_game_6645c4->Get9AA_4217C0())
        {
            if (who)
                sub_5FCE14(buf, "%s (%s)", GetString_4A2180(0x232f), who);
            else
                sub_5FCE14(buf, "%s", GetString_4A2180(0x232f));
            pnl_11a8->V_FC(buf, 0);
        }
        else
            pnl_11a8->V_F8(0x2330);
        pnl_11a8->V_14(1);
        pnl_11a8->V_20(1);
        view_1064->V_20(1);
    }
    else
    {
        pnl_11a8->V_14(0);
        pnl_11a8->V_20(1);
        view_1064->V_20(1);
    }
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
MATCH_FUNC(0x4DB890)
void TRIBE_Screen_Game::Tick_4DB890()
{
#ifndef MATCHED_NATIVE
    unsigned total = 0;
    if (timeGetTime() - last_1208 < interval_1204)
        return;
    int mode = g_game_6645c4->gameMode_1D8;
    if ((char)mode != 6) {
        int count;
        if (g_game_6645c4->Get9AA_4217C0()) {
            unsigned a = g_game_6645c4->M_41C8A0(3);
            a += g_game_6645c4->M_41C8A0(2);
            unsigned b;
            if (!g_game_6645c4->Get_41C8E0() || (b = g_game_6645c4->M_41C880(1) / g_game_6645c4->Get_41C8E0()) == 0)
                b = 1;
            unsigned v = g_comm_handler_664520->turnTiming_15f8->playerFrame_1bc[g_comm_handler_664520->GetMe_42D470()];
            if (g_6542C4 != 0 && v >= 0x43 && v <= 0x7d && (float)b / (float)a <= 2.0f)
                count = 2;
            else
                count = 1;
            g_game_6645c4->M_41C860(2, 0);
            g_game_6645c4->M_41C860(3, 0);
        } else {
            count = 1;
        }
        for (int i = 0; i < count; i++) {
            unsigned t0 = timeGetTime();
            char st;
            if (g_740684) {
                st = 0;
                g_game_6645c4->SetGameMode_00C(6);
            } else if (over_17a4 == 0) {
                st = game_1200->V_D0();
                if (won_17a8 || st == 4) {
                    TCommandLog* log = g_comm_handler_664520->cmdLog_1610;
                    if (log->field_52c)
                        g_comm_handler_664520->PostNotify_428460(0x17cb);
                }
                if (won_17a8)
                    st = 4;
                if (g_6645B4)
                    return;
                if (st == 1 || st == 4) {
                    over_17a4 = 1;
                    if (st == 4)
                        won_17a8 = 1;
                    view_1064->V_104();
                    view_1064->SetRect_5D40F0(-1, -1, -1, -1);
                    g_game_6645c4->slot_004(0, 0);
                    M_4E4080();
                    if (g_game_6645c4->Get9AA_4217C0())
                        game_1200->SendZoneScore_5CD6B0();
                }
            } else {
                st = won_17a8 ? 4 : 1;
                if (g_game_6645c4->soundManager_90)
                    ((SGRpt*)g_game_6645c4->soundManager_90)->StopAll_520F10();
            }
            if (g_6645B4)
                return;
            {
            unsigned now = timeGetTime();
            last_1208 = now;
            if (game_1200->f18 > 0) {
                g_game_6645c4->Add_41C800(1, now - t0);
                g_game_6645c4->Inc_41C840();
            }
            }
            if (f1794) {
                FillScores_4E0110();
                f1794 = 0;
            }
            if (f17a0)
                CenterOnSelected_4E40D0();
            if (player_1214 != g_game_6645c4->CurrentPlayer_41F840()->field_1a4
                || val_1218 != ((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->val_24c) {
                pnl_1070->SetObj_5A78A0(g_game_6645c4->CurrentPlayer_41F840()->field_1a4);
                TrackSelected_4DF6B0();
            }
            if (g_740684 == 0) {
                if (st == 1 || st == 4
                    || (!HelpActive_4E85F0() && game_1200->objs_4c[game_1200->cur_94]->state_a2 == 2)
                    || f1730 == 1) {
                    if (g_game_6645c4->soundManager_90)
                        ((SGRpt*)g_game_6645c4->soundManager_90)->StopAll_520F10();
                    if ((char)mode != 5) {
                        MenuKey_4E2C00();
                        M_4E4080();
                        pnl_1128->Hide_4B70F0();
                        for (int k = 0; k < 3; k++)
                            pnl_11f4[k]->Hide_4B70F0();
                        pnl_1164->Hide_4B70F0();
                        pnl_1168->Hide_4B70F0();
                        pnl_116c->Hide_4B70F0();
                        pnl_1170->Hide_4B70F0();
                        pnl_1174->Hide_4B70F0();
                        pnl_1178->Hide_4B70F0();
                        g_game_6645c4->SetGameMode_00C(5);
                        if (g_panel_system_66ea48.GetCapturePanel_48F970())
                            ((SGPnl*)g_panel_system_66ea48.GetCapturePanel_48F970())->M_4A1CD0();
                        g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                        SetCurrChild_4A1DD0(view_1064);
                        g_game_6645c4->UnregisterPanels_5B1560(0);
                        pnl_11a8->V_14(1);
                        if (st == 4) {
                            pnl_11a8->V_F8(0x2338);
                            view_1064->V_20(1);
                        } else {
                            if (g_game_6645c4->Get9AA_4217C0() && f1818 == 0)
                                pnl_11a8->V_F8(0x2339);
                            else if (((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->type_a2 == 1)
                                pnl_11a8->V_F8(0x232c);
                            else
                                pnl_11a8->V_F8(0x232d);
                            view_1064->V_20(1);
                            if (g_game_6645c4->progInfo_24->field_8a8 && g_game_6645c4->soundSystem_80) {
                                if (sound_17ac)
                                    delete sound_17ac;
                                if (g_game_6645c4->Get9AA_4217C0() && f1818 == 0)
                                    sound_17ac = new SGSound(SndSys_4DB890(), "lost.wav", 0xc491);
                                else if (((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->type_a2 == 1)
                                    sound_17ac = new SGSound(SndSys_4DB890(), "won.wav", 0xc490);
                                else
                                    sound_17ac = new SGSound(SndSys_4DB890(), g_6543C4, 0xc491);
                                if (sound_17ac) {
                                    sound_17ac->Play_5207B0(0, -1, 0);
                                    sound_17ac->Set_520A80(1);
                                }
                            }
                        }
                        time_1714 = timeGetTime();
                        pending_1718 = 1;
                    } else {
                        if (pending_1718 && timeGetTime() - time_1714 > 5000) {
                            pending_1718 = 0;
                            if (!f1818 || (!g_game_6645c4->Get9AA_4217C0() && !won_17a8)) {
                                view_1064->V_104();
                                view_1064->SetRect_5D40F0(-1, -1, -1, -1);
                                g_game_6645c4->slot_004(0, 0);
                                M_4E4080();
                                g_game_6645c4->QuitGame_5B8800();
                                return;
                            }
                            if (!g_game_6645c4->Hook_41F660(0))
                                pnl_11a8->V_14(0);
                            if (st == 1 || st == 4) {
                                g_game_6645c4->M_421C70(1);
                                g_game_6645c4->M_421C90(0);
                                view_1064->V_20(2);
                                map_1068->V_20(2);
                            }
                            pnl_1134->V_F8(0x232e);
                            pnl_1134->V_14(1);
                            if (won_17a8 && pnl_10ec) {
                                g_comm_handler_664520->cmdLog_1610->field_528 = 0;
                                pnl_10ec->V_F4(0);
                                pnl_10ec->SetDisabled_4AF980(1);
                            }
                            won_17a8 = 0;
                        }
                    }
                }
            }
            total += game_1200->f18;
        }
    }
    if (g_panel_system_66ea48.GetCurrentPanel_49F620() != (int)this)
        return;
    unsigned now = timeGetTime();
    if (total > 0) {
        if ((int)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->attr_a8->f18 != f1708)
            CacheAge_4DF830();
        if (f11e8 && now - last_179c >= interval_1798) {
            RedrawMapOverlay_4E1800();
            last_179c = timeGetTime();
        }
    }
    if (!view_1064->M_40B630()) {
        if (curr_child_3c != g_panel_system_66ea48.FindPanel_49F630("Send Quick Message Dialog")
            && curr_child_3c != g_panel_system_66ea48.FindPanel_49F630("Help Dialog"))
            return;
    }
    if (total > 0 || now - last_1724 >= interval_1720) {
        view_1064->V_20(1);
        last_1724 = now;
    }
    if ((total > 0 || g_game_6645c4->Hook_41F660(1)) && now - last_1210 >= interval_120c) {
        map_1068->V_20(1);
        last_1210 = now;
    }
    if (view_1064->f38)
        g_game_6645c4->M_41F8A0();
#endif
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DC1E0 - game-screen input hook in front of the shared dispatcher
// 0x4A0CD0: F10 (WM_SYSKEYDOWN) opens the menu, Pause key-up (no modifiers)
// toggles pause, and the first WM_CLOSE in-game opens the close-program
// dialog instead of quitting.
MATCH_FUNC(0x4DC1E0)
int TRIBE_Screen_Game::HandleInput_4DC1E0(int hwnd, unsigned msg, unsigned wp, int lp)
{
#ifndef MATCHED_NATIVE
    if (msg == 0x104) {
        if (wp == 0x79 && have_focus_78 && curr_child_3c == (TPanel*)view_1064) {
            M_4E36B0();
            return 1;
        }
    } else if (msg == 0x101) {
        if (have_focus_78 && view_1064->M_40B630() && wp == 0x13) {
            int alt = GetKeyState(0x12) < 0;
            int ctrl = GetKeyState(0x11) < 0;
            int shift = GetKeyState(0x10) < 0;
            if (!alt && !ctrl && !shift)
                TogglePause_4E3850();
        }
    } else if (msg == 0x10 && !g_74067C) {
        g_74067C = 1;
        int mode = g_game_6645c4->gameMode_1D8;
        if ((mode == 5 || mode == 4 || mode == 6 || mode == 7) && !IsIconic(render_area_20->Wnd_4)) {
            YesNoBoxId_4A5E50(0xc1d, "CloseProgramDialog", 0x1c2, 100);
            return 1;
        }
    }
    return TPanel::M_4A0CD0(hwnd, msg, wp, lp);
#else
    return 0;
#endif
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DC330 — slot +0x48 input hook: a right click (kind 3) becomes the 0xFD
// hotkey (key handler, then a WM_KEYUP 0xFD through the dispatcher).
MATCH_FUNC(0x4DC330)
int TRIBE_Screen_Game::Mouse_4DC330(char a1, int a2, int a3, int a4, int a5)
{
    if (a1 == 3)
    {
        this->Key_58(0xfd, 0, 0, a4, a5);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x101, 0xfd, 0);
        return 1;
    }
    return M_4A3370(a1, a2, a3, a4, a5);
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DC3A0 — slot +0x78 mouse up: the panel base handler.
MATCH_FUNC(0x4DC3A0)
int TRIBE_Screen_Game::MouseUp_4DC3A0(int button, int x, int y, int ctrl, int shift)
{
    return this->MouseUp_4A19E0(button, x, y, ctrl, shift);
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
// 0x4DC3D0 — slot +0x80 wheel: up / down become the 0xFC / 0xFB hotkeys.
MATCH_FUNC(0x4DC3D0)
int TRIBE_Screen_Game::Wheel_4DC3D0(int a1, int a2, int a3)
{
    if ((short)a2 == 0x20)
    {
        this->Key_58(0xfc, 0, 0, 0, 0);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x101, 0xfc, 0);
        return 1;
    }
    if ((short)a2 == 0x40)
    {
        this->Key_58(0xfb, 0, 0, 0, 0);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x101, 0xfb, 0);
        return 1;
    }
    return 0;
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4DC440)
int TRIBE_Screen_Game::MouseWheel_4DC440(unsigned msg, unsigned wp, int lp)
{
    unsigned char shiftOut, ctrlOut, altOut;
    short delta = (short)(wp >> 16);
    unsigned char ctrl = (unsigned char)wp & 8;
    unsigned char shift = (unsigned char)wp & 4;
    int k2 = KEYS472->GetKey_472E50(2, 2, &ctrlOut, &altOut, &shiftOut);
    int k3 = KEYS472->GetKey_472E50(2, 3, &ctrlOut, &altOut, &shiftOut);
    int k0 = KEYS472->GetKey_472E50(2, 0, &ctrlOut, &altOut, &shiftOut);
    int k1 = KEYS472->GetKey_472E50(2, 1, &ctrlOut, &altOut, &shiftOut);
    if ((k2 & 0xff) == 0xff)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta > 0)
        {
            view_1064->Scroll_5C81F0(2);
            return 1;
        }
    }
    else if ((k2 & 0xff) == 0xfe)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta < 0)
        {
            view_1064->Scroll_5C81F0(2);
            return 1;
        }
    }
    if ((k3 & 0xff) == 0xff)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta > 0)
        {
            view_1064->Scroll_5C81F0(3);
            return 1;
        }
    }
    else if ((k3 & 0xff) == 0xfe)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta < 0)
        {
            view_1064->Scroll_5C81F0(3);
            return 1;
        }
    }
    if ((k0 & 0xff) == 0xff)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta > 0)
        {
            view_1064->Scroll_5C81F0(0);
            return 1;
        }
    }
    else if ((k0 & 0xff) == 0xfe)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta < 0)
        {
            view_1064->Scroll_5C81F0(0);
            return 1;
        }
    }
    if ((k1 & 0xff) == 0xff)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta > 0)
        {
            view_1064->Scroll_5C81F0(1);
            return 1;
        }
    }
    else if ((k1 & 0xff) == 0xfe)
    {
        if (ctrl == ctrlOut && shiftOut == shift && delta < 0)
        {
            view_1064->Scroll_5C81F0(1);
            return 1;
        }
    }
    if (delta > 0)
    {
        this->OwnKey_BC(0xff, 0, 0, (short)wp & 8, (short)wp & 4);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x100, 0xff, 0);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x101, 0xff, 0);
        return 1;
    }
    if (delta < 0)
    {
        this->OwnKey_BC(0xfe, 0, 0, (short)wp & 8, (short)wp & 4);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x100, 0xfe, 0);
        TPanel::M_4A0CD0((int)render_area_20->Wnd_4, 0x101, 0xfe, 0);
        return 1;
    }
    return 0;
}
#endif
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
MATCH_FUNC(0x4DC7B0)
void TRIBE_Screen_Game::M_4DC7B0(int a1, int a2)
{
    ((T4364F0*)this)->Other_4364F0(a1, a2);
}
#undef APP4D70
#undef PLAYER4D70

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DC7D0 — show the chat line (+0x11A8) with text 0x2329 and redraw.
MATCH_FUNC(0x4DC7D0)
void TRIBE_Screen_Game::ShowChat_4DC7D0()
{
    pnl_11a8->V_F8(0x2329);
    if (!pnl_11a8->f6c)
    {
        pnl_11a8->V_14(1);
        pnl_11a8->V_20(1);
    }
    view_1064->V_20(1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DC820 — hide the chat line and redraw.
MATCH_FUNC(0x4DC820)
void TRIBE_Screen_Game::HideChat_4DC820()
{
    if (pnl_11a8->f6c)
    {
        pnl_11a8->V_14(0);
        pnl_11a8->V_20(1);
        view_1064->V_20(1);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4DC860)
void TRIBE_Screen_Game::AddChat_4DC860(int idx)
{
    char buf[256];
    int i;
    g_chat_log_664524->LineIndex_438680();
    chat_last_17d4 = idx;
    chat_reset_17cc = 1;
    if (!chat_end_17c8)
    {
        for (i = 0; i < chat_n_119c; i++)
        {
            sprintf(buf, g_662be0);
            chat_117c[chat_n_119c - 1 - i]->M_4B6C60(3, buf, 0xff, 0, 0, 0, 0, -1, 0, -1);
            chat_117c[chat_n_119c - 1 - i]->SetInt_4B7840(0);
        }
        for (int j = 0; j < chat_n_119c; j++)
        {
            char* s = g_chat_log_664524->GetLine_422CE0(idx - j);
            if (s)
            {
                strcpy(buf, s);
                chat_117c[chat_n_119c - 1 - j]->M_4B6C60(3, buf, 0xff, 0, 0, 0, 0, -1, 0, -1);
            }
        }
        chat_end_17c8 = 1;
        chat_pos_17e0 = idx - 7;
        return;
    }
    for (i = 0; i < chat_n_119c - 1; i++)
    {
        int t = chat_117c[i + 1]->M_4B7830();
        if (t > 0)
        {
            char* s = g_chat_log_664524->GetLine_422CE0(i - chat_n_119c + idx + 1);
            if (s)
            {
                strcpy(buf, s);
                chat_117c[i]->M_4B6C60(3, buf, 0xff, 0, 0, 0, 0, -1, 0, -1);
                chat_117c[i]->SetInt_4B7840(t);
            }
        }
    }
    char* s = g_chat_log_664524->GetLine_422CE0(idx);
    if (s)
    {
        strcpy(buf, s);
        chat_117c[chat_n_119c - 1]->M_4B6C60(3, buf, 0xff, 0, 0, 0, 0, -1, 0, -1);
    }
    if (++chat_shown_171c >= chat_n_119c)
        chat_shown_171c = chat_n_119c - 1;
}
#endif
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// (0x4DCB10, the sound helper declared above)
MATCH_FUNC(0x4DCB10)
void TRIBE_Screen_Game::Sound_4DCB10(char* a1, int a2)
{
    g_chat_log_664524->AddLine_422A80(0, a1, -1, a2);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DCB30 — show `text` in message line idx (0..2), timed for `secs`
// seconds when positive; an empty text clears the line.
MATCH_FUNC(0x4DCB30)
void TRIBE_Screen_Game::SetMessage_4DCB30(char* text, int a2, int secs, int idx)
{
    if (idx < 0 || idx > 2)
        return;
    if (text && *text)
    {
        if (secs > 0)
            pnl_11f4[idx]->M_4B6C60(3, text, 0xff, 0, 0, 0, 0, secs * 1000, a2, 2);
        else
            pnl_11f4[idx]->M_4B6C60(0, text, 0xff, 0, 0, 0, 0, -1, a2, 2);
    }
    else
        pnl_11f4[idx]->Hide_4B70F0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DCBD0 — clear message line idx (0..2).
MATCH_FUNC(0x4DCBD0)
void TRIBE_Screen_Game::ClearMessage_4DCBD0(int idx)
{
    if (idx >= 0 && idx <= 2)
        pnl_11f4[idx]->Hide_4B70F0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4DCBF0)
int TRIBE_Screen_Game::KeyDown_4DCBF0(int key, int count, int alt, int ctrl, int shift)
{
#ifndef MATCHED_NATIVE
    if (g_panel_system_66ea48.GetFocusPanel_47DA00())
        return 0;
    if (((SGKeyPanel*)ovl_11a0)->active_6c &&
        ((SGKeyPanel*)ovl_11a0)->KeyDown_BC(key, count, alt, ctrl, shift))
        return 1;
    int mode = g_game_6645c4->gameMode_1D8;
    int mp = mode == 5;
    if (ctrl && shift && alt) {
        if (!mp) {
            if (key <= 'z' && key >= 'a')
                key -= 0x20;
            else if (!(key <= 'Z' && key >= 'A') && (key < '0' || key > '9'))
                key = 0;
            if (key) {
                if (cheat_len_175c == 50) {
                    char tmp[51];
                    cheat_1760[50] = (char)key;
                    memcpy(tmp, &cheat_1760[1], 51);
                    memcpy(cheat_1760, tmp, 51);
                } else {
                    cheat_1760[cheat_len_175c] = (char)key;
                    cheat_len_175c++;
                    cheat_1760[cheat_len_175c] = 0;
                }
                if (g_game_6645c4->slot_023(game_1200->cur_94, cheat_1760)) {
                    cheat_len_175c = 0;
                    cheat_1760[0] = 0;
                }
            }
        }
        return 1;
    }
    switch (((THotkeyTable*)g_game_6645c4->Get_5BC9B0())->Find_472FB0(1, key, ctrl, alt, shift)) {
    case 0x3d: TogglePause_4E3850(); return 1;
    case 0x30: M_4E42B0(); return 1;
    case 0x31: M_4E3AB0(8); return 1;
    case 0x32: M_4E3AB0(0xd); return 1;
    case 0x33: M_4E3AB0(0xe); return 1;
    case 0x22: M_4E3AB0(1); return 1;
    case 0x23: M_4E3AB0(0xc); return 1;
    case 0x24: M_4E3AB0(5); return 1;
    case 0x25: M_4E3AB0(4); return 1;
    case 0x26: M_4E3AB0(2); return 1;
    case 0x27: M_4E3AB0(6); return 1;
    case 0x28: M_4E3AB0(9); return 1;
    case 0x29: M_4E3AB0(0xa); return 1;
    case 0x2a: M_4E3AB0(0xb); return 1;
    case 0x1c:
    case 0x1d: M_4E3AB0(0); return 1;
    case 0x1e: M_4E3AB0(3); return 1;
    case 0x34: Map_4E34C0((unsigned char)game_1200->f214, 2); return 1;
    case 0x35: Map_4E34C0((unsigned char)game_1200->f214, 3); return 1;
    case 0x36: Map_4E34C0((unsigned char)game_1200->f214, 0); return 1;
    case 0x14: M_4E2E60(); return 1;
    case 0x15: StepSpeed_4E3140(1); return 1;
    case 0x16: StepSpeed_4E3140(0); return 1;
    case 0x17:
    case 0x18: NextIdleVillager_4E7840(); return 1;
    case 0x2e:
    case 0x2f: NextIdleMilitary_4E7930(); return 1;
    case 0x19:
    case 0x1a: map_1068->JumpPing_5C3660(); return 1;
    case 0x1b:
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            ((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(
                (short)((SGKeyUnit*)g_game_6645c4->CurrentPlayer_41F840()->field_1a4)->x_38,
                (short)((SGKeyUnit*)g_game_6645c4->CurrentPlayer_41F840()->field_1a4)->y_3c, 0);
            ((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10(
                (unsigned short)((SGKeyUnit*)g_game_6645c4->CurrentPlayer_41F840()->field_1a4)->x_38,
                (unsigned short)((SGKeyUnit*)g_game_6645c4->CurrentPlayer_41F840()->field_1a4)->y_3c);
        }
        return 1;
    case 0x1f: ScrollChat_4E82B0(-1); return 1;
    case 0x20: ScrollChat_4E82B0(1); return 1;
    case 0x21: Map_4E34C0(game_1200->f214 == 0, mode_82c); return 1;
    case 0x2d:
        if (!pnl_1138->Get_5AC760()) {
            SetPanelMode_4E84C0(1);
            return 1;
        }
        SetPanelMode_4E84C0(0);
        return 1;
    case 0x2b:
        if (!g_664544) {
            TechTree_4E80B0();
            return 1;
        }
        return 1;
    case 0x3e:
        if (!ctrl && g_comm_handler_664520->M_432040()) {
            SGKeySave* scr;
            if (g_comm_handler_664520->validSave_26c8) {
                char name[260];
                strcpy(name, g_comm_handler_664520->text_26cc);
                int len = strlen(name);
                name[len - 4] = 0;
                scr = new SGKeySave(name, 0);
            } else
                scr = new SGKeySave(0, 0);
            if (scr) {
                g_panel_system_66ea48.SetCurrentPanel_49F770("Multiplayer Save Game Screen", 0);
                return 1;
            }
        } else {
            if (g_game_6645c4->Get9A9_4217B0() == 1)
                g_game_6645c4->Hook_41F730(1, 1);
            new SGKeySave2(0, 0, 0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Save Game Screen", 0);
        }
        return 1;
    case 0x2c:
        return 1;
    }
    if (player_1214 &&
        ((THotkeyTable*)g_game_6645c4->Get_5BC9B0())->Find_472FB0(0, key, ctrl, alt, shift) == 0xc) {
        if (!mp && g_6542c0)
            M_4E2CD0();
        return 1;
    }
    if (!ctrl && !shift && !alt && KeyDigit(key)) {
        M_4E3650(key - '0', 1);
        return 1;
    }
    if (ctrl && KeyDigit(key)) {
        M_4E3310(key - '0');
        return 1;
    }
    if (shift && KeyDigit(key)) {
        M_4E3650(key - '0', 0);
        return 1;
    }
    if (alt) {
        switch (key) {
        case 't':
            M_4E30C0();
            return 1;
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            M_4E3650(key - '0', 1);
            CenterOnSelected_4E40D0();
            return 1;
        }
        return 0;
    }
    SEntry68A0* obj;
    if (!g_game_6645c4->Hook_41F660(0) && (f17c4 == 3 || f17c4 == 4) && g_game_6645c4->hotkeys_10A4) {
        for (int i = 0; i < count_122c; i++) {
            obj = ((SEntry68A0**)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->objs_74)[f1224[i].idx_4];
            if ((obj->type_97 == 2 && f17c4 == 4) || (obj->type_97 == 0xa && f17c4 == 3)) {
                T473390Key* k = g_game_6645c4->hotkeys_10A4->Key_473390(
                    g_game_6645c4->hotkeys_10A4->Map_53A960(obj->f_ac));
                if (k->value == key && k->f8 == ctrl && !k->f9 && (k->fa == shift || shift)) {
                    SGSound* snd = (SGSound*)g_game_6645c4->Sound_41F6E0(1);
                    if (snd)
                        snd->Set_520A80(1);
                    M_4E2A50(obj->id_10);
                    return 1;
                }
            }
        }
    }
    if (!g_game_6645c4->Hook_41F660(0) && player_1214 && btn_1074[14]->active_6c &&
        btn_1074[14]->Type_4AFA00() == 0xaa && g_game_6645c4->hotkeys_10A4) {
        for (int i = 0; i < count_122e; i++) {
            obj = ((SEntry68A0**)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->objs_74)[f1220[i].idx_4];
            int id = obj->id_182;
            if (id > -1 && id < 0xe6 && ((f17c4 == 10 && id < 0x14) || (f17c4 == 1 && id > 0x14))) {
                T473390Key* k = g_game_6645c4->hotkeys_10A4->Key_473390(
                    g_game_6645c4->hotkeys_10A4->Map_53B3D0(obj->f_ac));
                if (k->value == key && k->f8 == ctrl && !k->f9 && (k->fa == shift || shift)) {
                    SGSound* snd = (SGSound*)g_game_6645c4->Sound_41F6E0(1);
                    if (snd)
                        snd->Set_520A80(1);
                    M_4E3D00(obj->id_10, 1);
                    return 1;
                }
            }
        }
    }
    if (ctrl) {
        if (key == 0x7b)
            ((SGKeySnd*)g_game_6645c4->slot_011())->V_E8();
        return 0;
    }
    switch (key) {
    case 0x70:
        if (!g_game_6645c4->helpMode_B48)
            Command_4DE050(0x15, 0, 0);
        return 1;
    case 0x1b:
        HideMessage_4E8560();
        MenuKey_4E2C00();
        break;
    }
    return 0;
#else
    return 0;
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
WIP_FUNC(0x4DD780)
int TRIBE_Screen_Game::Action_4DD780(SGPnl* who, int code, int a, int b)
{
#ifndef MATCHED_NATIVE
    if (!who)
        return M_4A6360(who, code, a, b);
    if (who != (SGPnl*)ovl_11a0 && ((SGKeyPanel*)ovl_11a0)->active_6c &&
        ((SGKeyPanel*)ovl_11a0)->Action_C4(who, code, a, b))
        return 1;
    if (who == (SGPnl*)pnl_1124) {
        TCommandLog* s = g_comm_handler_664520->cmdLog_1610;
        s->field_528 = pnl_10ec->M_4AF9F0();
        M_4E3960(((SGPnl*)pnl_1124)->M_4B2A90());
    }
    if (code == 1 && g_comm_handler_664520) {
        TCommandLog* s = g_comm_handler_664520->cmdLog_1610;
        if (s->playing_4 > 0) {
            if (who == pnl_10ec)
                s->field_528 = pnl_10ec->M_4AF9F0();
            if (who == (SGPnl*)pnl_10f0) {
                int team = 0;
                int lock = 0;
                if (!((SGPnl*)pnl_10f0)->M_4AF9F0()) {
                    if (game_1200 && game_1200->data_34)
                        team = 1;
                } else if (game_1200 && game_1200->data_34) {
                    int* mode = &g_comm_handler_664520->cmdLog_1610->field_540;
                    if (*mode == 0) { lock = 1; team = 0; }
                    if (*mode == 1) { lock = 0; team = 0; }
                    if (*mode == 2) { lock = 1; team = 1; }
                    if (*mode == 3) { lock = 0; team = 1; }
                }
                SGGameData* d = game_1200->data_34;
                int old_lock = d->b8ece;
                int old_team = d->b8ecd;
                int did_lock = 0;
                int did_team = 0;
                if (old_lock != lock) {
                    did_lock = 1;
                    ToggleExplored_4E3020();
                }
                if (game_1200->data_34->b8ecd != team) {
                    did_team = 1;
                    ToggleAllVisible_4E4140();
                }
                if ((did_lock && old_lock == game_1200->data_34->b8ece) ||
                    (did_team && old_team == game_1200->data_34->b8ecd)) {
                    ((SGPnl*)pnl_10f0)->V_F4(((SGPnl*)pnl_10f0)->M_4AF9F0() == 0);
                } else {
                    TCommandLog* q = g_comm_handler_664520->cmdLog_1610;
                    int v = ((SGPnl*)pnl_10f0)->M_4AF9F0();
                    if (v) {
                        if (q->field_540 != 3)
                            q->field_530 = v;
                    } else {
                        q->field_530 = 0;
                    }
                }
            }
            if (who == (SGPnl*)pnl_10f4) {
                TCommandLog* q = g_comm_handler_664520->cmdLog_1610;
                q->field_52c = ((SGPnl*)pnl_10f4)->M_4AF9F0();
                if (GM_4DD780() == 5)
                    g_comm_handler_664520->PostNotify_428460(0x17cb);
            }
            if (who == (SGPnl*)pnl_10f8 && !g_comm_handler_664520->IsPaused_42D210())
                TogglePause_4E3850();
            if (who == (SGPnl*)pnl_10e8) {
                if (GM_4DD780() == 5) {
                    g_comm_handler_664520->PostNotify_428460(0x17cb);
                } else {
                    if (g_game_6645c4->Get9A9_4217B0() == 1)
                        g_game_6645c4->Hook_41F730(1, 1);
                    YesNoBoxId_4A5E50(0x2f44, "RestartReplayDlg", 0x1c2, 0x64);
                }
            }
            if (who == (SGPnl*)pnl_10fc) {
                { TCommandLog* gp = g_comm_handler_664520->cmdLog_1610; gp->field_53c = 2; }
                if (g_comm_handler_664520->IsPaused_42D210())
                    TogglePause_4E3850();
            }
            if (who == (SGPnl*)pnl_1100) {
                { TCommandLog* gp = g_comm_handler_664520->cmdLog_1610; gp->field_53c = 0; }
                if (g_comm_handler_664520->IsPaused_42D210())
                    TogglePause_4E3850();
            }
            if (who == (SGPnl*)pnl_1104) {
                CL_4DD780()->field_53c = 1;
                if (g_comm_handler_664520->IsPaused_42D210())
                    TogglePause_4E3850();
            }
        }
    }
    if (who->Get_4A2060() && !strcmp(who->Get_4A2060(), "RestartReplayDlg")) {
        if (g_game_6645c4->soundManager_90)
            g_game_6645c4->soundManager_90->StopAll_520F10();
        g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("RestartReplayDlg");
        if (!code) {
            g_comm_handler_664520->PostNotify_428460(0x17cb);
            return 1;
        }
        if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
            g_game_6645c4->Hook_41F730(0, 0);
        return 1;
    }
    if (code == 1 || code == 4) {
        for (int i = 0; i < 29; i++) {
            if (who == (SGPnl*)btn_1074[i]) {
                Command_4DE050(a, b, code == 4);
                return 1;
            }
        }
    }
    if (who == pnl_1070) {
        if (code == 1) {
            TrackSelected_4DF6B0();
            return 1;
        }
        if (code == 2)
            Command_4DE050(a, b, 1);
        return 1;
    }
    if (who->Get_4A2060()) {
        if (!strcmp(who->Get_4A2060(), "RestartDialog")) {
            if (g_game_6645c4->soundManager_90)
                g_game_6645c4->soundManager_90->StopAll_520F10();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("RestartDialog");
            if (!code) {
                g_game_6645c4->Restart_5B55A0();
                return 1;
            }
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            return 1;
        }
        if (!strcmp(who->Get_4A2060(), "QuitGameDialog")) {
            if (g_game_6645c4->soundManager_90)
                g_game_6645c4->soundManager_90->StopAll_520F10();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("QuitGameDialog");
            if (!code) {
                g_game_6645c4->QuitGame_5B8800();
                return 1;
            }
            g_74067C = 0;
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            return 1;
        }
        if (!strcmp(who->Get_4A2060(), "CloseProgramDialog")) {
            if (g_game_6645c4->soundManager_90)
                g_game_6645c4->soundManager_90->StopAll_520F10();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("CloseProgramDialog");
            if (!code) {
                g_game_6645c4->M_41F5F0();
                return 1;
            }
            g_74067C = 0;
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            return 1;
        }
        if (!strcmp(who->Get_4A2060(), "ResignDialog")) {
            if (g_game_6645c4->soundManager_90)
                g_game_6645c4->soundManager_90->StopAll_520F10();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("ResignDialog");
            if (!code) {
                f1730 = 1;
                ((C_vt622368_VT*)g_game_6645c4->CurrentPlayer_41F840())->Order_D8(g_comm_handler_664520->GetMe_42D470(), 0);
                return 1;
            }
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            return 1;
        }
        if (!strcmp(who->Get_4A2060(), "QuitAndLoadDialog")) {
            if (g_game_6645c4->soundManager_90)
                g_game_6645c4->soundManager_90->StopAll_520F10();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("QuitAndLoadDialog");
            if (!code) {
                new SGLoadScr();
                g_panel_system_66ea48.SetCurrentPanel_49F770("Load Saved Game Screen", 0);
                return 1;
            }
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            return 1;
        }
        if (!strcmp(who->Get_4A2060(), "Config Dialog") && code == 1) {
            M_4E8570();
            return 1;
        }
    }
    return M_4A6360(who, code, a, b);
#else
    return 0;
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
WIP_FUNC(0x4DE050)
void TRIBE_Screen_Game::Command_4DE050(int cmd, int a, int b)
{
#ifndef MATCHED_NATIVE
    if (g_6542C0) {
        switch (cmd) {
        case 1: M_4E41A0(); return;
        case 2: M_4E3760(); return;
        case 3: M_4E2A30(); return;
        case 4: M_4378C0(); return;
        case 5: M_4E3CD0(); return;
        case 7: M_4E4030(); return;
        case 8: M_4E32D0(); return;
        case 9: M_4E3F10(); return;
        case 11: HideMessage_4E8560(); MenuKey_4E2C00(); return;
        case 12: M_4E3740(); return;
        case 13: M_4E2D80(); return;
        case 14: M_4E2F90(); return;
        case 15: M_4E36B0(); return;
        case 16: M_408650(a); return;
        case 17: M_4E39D0(a); return;
        case 18: M_4E3D00(a, b ? -1 : 1); return;
        case 113: M_4E3D00(a, b ? -5 : 5); return;
        case 19: M_4E2A50(a); return;
        case 20: M_4E2CD0(); return;
        case 21:
            g_game_6645c4->helpMode_B48 = 1;
            btn_1074[18]->SetNotifyIds_4AF4B0(0, 0xa2, 0);
            btn_1074[18]->SetTextId_5A5D90(0x9cae);
            btn_1074[18]->SetHelp_4A21B0(0xa096, -1);
            SetButton_4DFDB0(btn_1074[18], 0, 0xa2, 0, g_game_6645c4->GetStringStatic_020(0x9cae), 0);
            ResetTooltip_4E00D0();
            return;
        case 162:
            g_game_6645c4->helpMode_B48 = 0;
            btn_1074[18]->SetNotifyIds_4AF4B0(0, 0x15, 0);
            btn_1074[18]->SetTextId_5A5D90(0x9cad);
            btn_1074[18]->SetHelp_4A21B0(0xa095, -1);
            SetButton_4DFDB0(btn_1074[18], 0, 0x15, 0, g_game_6645c4->GetStringStatic_020(0x9cad), 0);
            ResetTooltip_4E00D0();
            return;
        case 161: NextIdleVillager_4E7840(); return;
        case 24: Map_4E34C0(game_1200->f214 == 0, mode_82c); return;
        case 149: TechTree_4E80B0(); return;
        case 23: M_4E4230(); return;
        case 33: SetMode_4E3F50(0); return;
        case 34: SetMode_4E3F50(1); return;
        case 22: SetMode_4E3F50(2); return;
        case 35: SetMode_4E3F50(3); return;
        case 36: M_4E3360(); return;
        case 37: M_4E3070(); return;
        case 38: M_4E37F0(); return;
        case 39: M_4E35D0(); return;
        case 25: M_4E4280(0); return;
        case 26: M_4E4280(1); return;
        case 27: M_4E4280(2); return;
        case 150: M_4E4280(-1); return;
        case 28: M_4E33B0(); return;
        case 159: M_4E3400(); return;
        case 160: M_4E3440(); return;
        case 29: M_4E2F40(); return;
        case 30: M_4E29E0(); return;
        case 31: M_4E3470(); return;
        case 50: M_4E42B0(); return;
        case 77:
        case 78: M_4E5E40(cmd, a); return;
        case 40: Map_4E34C0((unsigned char)game_1200->f214, 0); return;
        case 41: Map_4E34C0((unsigned char)game_1200->f214, 2); return;
        case 42: Map_4E34C0((unsigned char)game_1200->f214, 3); return;
        case 59: M_4E5F60(1); return;
        case 80: M_4E61F0(); return;
        case 81: M_4E6160(-0x2d); return;
        case 82: M_4E6160(0x2d); return;
        case 83: M_4E6070(0); return;
        case 84: M_4E6070(4); return;
        case 85: M_4E6070(2); return;
        case 86: M_4E6070(7); return;
        case 87: M_4E6070(8); return;
        case 88: M_4E5F60(0); return;
        case 110: M_4E6280(); return;
        case 111: M_4E6340(); return;
        case 49: M_4E6BA0(); return;
        case 167: M_4E2CD0(); MenuKey_4E2C00(); return;
        case 79: M_4E4330(); return;
        case 51: M_4E43A0(); return;
        case 152: {
            view_1064->FreeAnims_5DB200();
            view_1064->V_20(1);
            if (g_740680)
                game_1200->cmd_70->M_5247E0(g_740680, 0);
            T62AAE0XObj** objs;
            int n;
            if (((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->V_A8((int*)&objs, &n, 3, -1, -1, -1, 0, 0)) {
                ((TRIBE_Command*)game_1200->mgr_68)->Send120_58E7D0(objs, (short)n, -1,
                    (int)0xBF800000, (int)0xBF800000);   // -1.0f, -1.0f
                view_1064->FreeAnims_5DB200();
                view_1064->V_20(1);
                g_game_6645c4->slot_004(0, 0);
                return;
            }
            break;
        }
        case 52: M_4E4490(); return;
        case 47: M_4E6520(); return;
        case 48: M_4E65D0(); return;
        case 10: M_4E6A90(); return;
        case 116: M_4E6680(); return;
        case 115: M_4E68A0(); return;
        case 123:
            if (g_game_6645c4->Hook_41F660(0) == 0) {
                pnl_1164->M_4B6C60(1, GetString_4A2180(0xc14), 0xf3, 0, 0, 0, 0, -1, 0, -1);
                g_game_6645c4->slot_004(0x71, 0);
                return;
            }
            break;
        case 126: M_4E7EC0(); return;
        case 125: M_4E7F70(); return;
        case 137: MenuKey_4E2C00(); M_4E4CE0(); return;
        case 127: case 128: case 129: case 130:
        case 131: case 132: case 133: case 134:
            M_4E7E40(cmd);
            return;
        case 151:
            ((TRIBE_Command*)game_1200->mgr_68)->SendUnitOrder_58E4A0(
                (T62AAE0XObj**)&g_game_6645c4->CurrentPlayer_41F840()->field_1a4, 1, 4, (char)a, 0, 0, 0, -1);
            return;
        case 155:
            btn_1074[21]->SetText_5A5DD0(GetString_4A2180(0x9ca7));
            ((SGPnl*)btn_1074[21])->V_F4(1);
            ResetTooltip_4E00D0();
            ((TRIBE_Command*)game_1200->mgr_68)->Send103Sub9_58DF00(
                (short)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->f9c, 0);
            return;
        case 156:
            btn_1074[21]->SetText_5A5DD0(GetString_4A2180(0x9ca6));
            ((SGPnl*)btn_1074[21])->V_F4(0);
            ResetTooltip_4E00D0();
            ((TRIBE_Command*)game_1200->mgr_68)->Send103Sub9_58DF00(
                (short)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->f9c, 1);
            return;
        case 157:
        case 158:
            if (g_game_6645c4->Hook_41F660(0) == 0 && player_1214) {
                ((SGSelObj*)player_1214)->master_8->V_30(0);
                ((TRIBE_Command*)game_1200->mgr_68)->Send114_58E6A0(((SGSelObj*)player_1214)->f4);
                return;
            }
            break;
        case 163:
            if (g_game_6645c4->Hook_41F660(0) == 0 && player_1214) {
                ((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->M_5A3EE0();
                return;
            }
            break;
        case 171:
            if (g_game_6645c4->Hook_41F660(0) == 0 && player_1214) {
                ((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->M_5A3E00();
                return;
            }
            break;
        case 164:
            if (g_game_6645c4->Hook_41F660(0) == 0 && player_1214) {
                ((TRIBE_Command*)game_1200->mgr_68)->Send103Sub10_58DFD0(
                    (short)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->f9c);
                return;
            }
            break;
        case 166:
            g_game_6645c4->field_1C8C = 1;
            btn_1074[28]->SetNotifyIds_4AF4B0(0, 0xa9, 0);
            btn_1074[28]->SetTextId_5A5D90(0x1021);
            btn_1074[28]->SetHelp_4A21B0(0x1341, -1);
            M_4E8570();
            M_4E4CE0();
            SetButton_4DFDB0(btn_1074[28], 0, 0xa9, 0, g_game_6645c4->GetStringStatic_020(0x1021), 0);
            ResetTooltip_4E00D0();
            return;
        case 169:
            g_game_6645c4->field_1C8C = 0;
            btn_1074[28]->SetNotifyIds_4AF4B0(0, 0xa6, 0);
            btn_1074[28]->SetTextId_5A5D90(0x1020);
            btn_1074[28]->SetHelp_4A21B0(0x1340, -1);
            M_4E8570();
            M_4E4CE0();
            SetButton_4DFDB0(btn_1074[28], 0, 0xa6, 0, g_game_6645c4->GetStringStatic_020(0x1020), 0);
            ResetTooltip_4E00D0();
            return;
        case 168:
            if (g_game_6645c4->Get9A9_4217B0() == 1)
                g_game_6645c4->Hook_41F730(1, 1);
            new SGRec820(this);
            break;
        case 170:
            f17c4 = (f17c4 == 1) ? 10 : 1;
        case 121:
            M_4E6C30();
            return;
        case 6: M_4E4080(); return;
        }
    } else {
        switch (cmd) {
        case 6: M_4E4080(); return;
        case 8: M_4E32D0(); return;
        case 9: M_4E3F10(); return;
        case 11: HideMessage_4E8560(); MenuKey_4E2C00(); return;
        case 12: M_4E3740(); return;
        case 13: M_4E2D80(); return;
        case 14: M_4E2F90(); return;
        case 15: M_4E36B0(); return;
        case 24: Map_4E34C0(game_1200->f214 == 0, mode_82c); return;
        case 32: SetMapMode_4E3620(0); return;
        case 149: TechTree_4E80B0(); return;
        case 168:
            if (g_game_6645c4->Get9A9_4217B0() == 1)
                g_game_6645c4->Hook_41F730(1, 1);
            new SGRec820(this);
            break;
        }
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DF1A0 — mode change (a = old, b = new): reset the tooltip state, clear
// through 0x4E8560 when b is 0, forward to the +0x11A0 overlay; with the
// command buttons built, drop a pending 3/4 sub-mode when leaving modes 7 or
// 0x15, then rebuild through 0x4E8020 for modes 7/0x15/0x6F or 0x4DF990.
MATCH_FUNC(0x4DF1A0)
void TRIBE_Screen_Game::SetMode_4DF1A0(int a, int b)
{
    ResetTooltip_4E00D0();
    if (!b)
        HideMessage_4E8560();
    if (ovl_11a0)
        ovl_11a0->SelectTool_4CD0F0(a, b);
    if (btn_1074[0])
    {
        if ((a == 7 || a == 0x15) && (f17c4 == 3 || f17c4 == 4))
            f17c4 = 1;
        if (b != 7 && b != 0x15 && b != 0x6f)
            M_4DF990();
        else
            FreeButtons_4E8020();
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4DF230)
void TRIBE_Screen_Game::SetPlayer_4DF230(int unused, int id)
{
#ifndef MATCHED_NATIVE
    char name[0x200];
    SGPlayer* p;
    f17c4 = 0;
    if (id == -1)
        p = 0;
    else
        p = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    view_1064->SetWorld_5D40C0(p);
    map_1068->SetPlayer_4441C0(p);
    pnl_106c->SetPlayer_5A70E0(p);
    pnl_1070->M_5A7870(p);
    if (p)
    {
        SetMode_4DF1A0(g_game_6645c4->field_1DC, g_game_6645c4->field_1DC);
        TrackSelected_4DF6B0();
        CacheAge_4DF830();
        if (p->f9c)
        {
            int civ = p->civ_a1;
            if (civ != civ_170c || width_14 != width_1710)
            {
                civ_170c = civ;
                width_1710 = width_14;
                if (civ >= 4 || civ < 1)
                    civ = 1;
                switch (civ)
                {
                case 1:
                    Set_4A3920(0x7b, 0x5b, 0x49, 0x49, 0x48, 0x3a);
                    break;
                case 2:
                    Set_4A3920(0x9e, 0x9b, 0x97, 0x97, 0x94, 0x90);
                    break;
                case 3:
                    Set_4A3920(0x49, 0x3a, 0x2a, 0x2a, 0x1e, 0x1a);
                    break;
                default:
                    Set_4A3920(0x4d, 0x3e, 0x2d, 0x2d, 0x1c, 0x90);
                    break;
                }
                if (shape_100c)
                    delete shape_100c;
                ((Sprintf1_4DF230)sub_5FCE14)(name, g_654448, 2);
                shape_100c = new TShape(name, 0xc61b);
                if (shape_1014)
                    delete shape_1014;
                ((Sprintf1_4DF230)sub_5FCE14)(name, g_654438, 2);
                shape_1014 = new TShape(name, 0xc61f);
                if (shape_1018)
                    delete shape_1018;
                ((Sprintf1_4DF230)sub_5FCE14)(name, g_654428, 2);
                shape_1018 = new TShape(name, 0xc63d);
                if (shape_1008)
                    delete shape_1008;
                int res = civ_170c;
                if (width_14 >= 0x640 && height_18 >= 0x4b0)
                {
                    ((Sprintf1_4DF230)sub_5FCE14)(name, g_654418, res);
                    res += 0xc7ce;
                }
                else if (width_14 >= 0x500 && height_18 >= 0x400)
                {
                    ((Sprintf1_4DF230)sub_5FCE14)(name, g_654408, p->b155);
                    res = p->b155 + 0xc7c4;
                }
                else if (width_14 >= 0x400 && height_18 >= 0x300)
                {
                    ((Sprintf1_4DF230)sub_5FCE14)(name, g_6543f8, p->b155);
                    res = p->b155 + 0xc7b0;
                }
                else
                {
                    ((Sprintf1_4DF230)sub_5FCE14)(name, g_6543e8, p->b155);
                    res = p->b155 + 0xc79c;
                }
                shape_1008 = new TShape(name, res);
                pnl_106c->M_5A6AA0(0xffffff, 0);
                pnl_11a4->SetTextColors_4BBA80(0xffffff, 0);
                ((SGPnl*)btn_1074[15])->SetTextColors_4AF800(0, 0xffffff, 0);
                ((SGPnl*)btn_1074[16])->SetTextColors_4AF800(0, 0xffffff, 0);
                ((SGPnl*)btn_1074[17])->SetTextColors_4AF800(0, 0xffffff, 0);
                ((SGPnl*)btn_1074[20])->SetTextColors_4AF800(0, 0xffffff, 0);
                ((SGPnl*)btn_1074[21])->SetTextColors_4AF800(0, 0xffffff, 0);
            }
        }
        M_4E4CE0();
        ((SGPnl*)this)->V_20(1);
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// wave 6 2026-12-21: no change (3) from a `int* pp = &player_1214` / `SGSelObj**` slot pointer, an
// `int sel` copy, inline Own()/Sel() helpers taking o, `if (player_1214) { o = ..; if (..) {..; return;} }`
// with the else tail after it, `o != 0`, swapped compares and zero-test spellings (swapcmp/zsweep).
WIP_FUNC(0x4DF6B0)
void TRIBE_Screen_Game::TrackSelected_4DF6B0()
{
#ifndef MATCHED_NATIVE
    int changed = player_1214 != g_game_6645c4->CurrentPlayer_41F840()->field_1a4;
    player_1214 = g_game_6645c4->CurrentPlayer_41F840()->field_1a4;
    val_1218 = (short)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->val_24c;
    ResetTooltip_4E00D0();
    if (changed)
    {
        if (g_game_6645c4->field_1DC == 0x15)
        {
            view_1064->V_104();
            view_1064->SetRect_5D40F0(-1, -1, -1, -1);
        }
        char st = (char)g_game_6645c4->field_1DC;
        if (st != 1 && st != 0x12 && st != 0xe && st != 2 && st != 3 && st != 8 &&
            st != 9 && st != 0xa && st != 0x14)
            g_game_6645c4->slot_004(0, 0);
        SGSelObj* o = (SGSelObj*)player_1214;
        if (o && o->owner_c == g_game_6645c4->CurrentPlayer_41F840() && o->master_8->type_4 == 0x50 &&
            o->f1fc && o->f20c != o->f4)
        {
            game_1200->cmd_70->Move_5247B0(g_740680, o->f200, o->f204, o->f208);
            game_1200->cmd_70->M_5247E0(g_740680, 1);
            M_4E4CE0();
        }
        else
        {
            game_1200->cmd_70->M_5247E0(g_740680, 0);
            M_4E4CE0();
        }
    }
    else
        M_4E8180();
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DF830 — cache the current player's attribute +0x18 (the age, as int) in
// +0x1708 and set the +0x11A4 label to string 0x1069 + age (0..3).
MATCH_FUNC(0x4DF830)
void TRIBE_Screen_Game::CacheAge_4DF830()
{
#ifndef MATCHED_NATIVE
    f1708 = (int)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->attr_a8->f18;
    switch (f1708) {
    case 0:
        pnl_11a4->V_F8(0x1069);
        break;
    case 1:
        pnl_11a4->V_F8(0x106a);
        break;
    case 2:
        pnl_11a4->V_F8(0x106b);
        break;
    case 3:
        pnl_11a4->V_F8(0x106c);
        break;
    }
    pnl_11a4->V_20(1);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DF8F0 — set the +0x11AC text panel unless it already shows `text`.
MATCH_FUNC(0x4DF8F0)
void TRIBE_Screen_Game::SetChatText_4DF8F0(int a1, char* text)
{
    char* cur = pnl_11ac->GetCurLineValue_4BD490();
    if (!cur || strcmp(cur, text))
        pnl_11ac->V_FC(text, 0);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DF960 — set the +0x1164 status panel text (no timer).
MATCH_FUNC(0x4DF960)
void TRIBE_Screen_Game::SetStatusText_4DF960(int a1, char* a2, int a3, int a4)
{
    pnl_1164->M_4B6C60(a1, a2, a3, a4, 0, 0, 0, -1, 0, -1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DF990 — clear the word at +0x1232 and forward to 0x4E8180.
MATCH_FUNC(0x4DF990)
void TRIBE_Screen_Game::M_4DF990()
{
    f_1232 = 0;
    M_4E8180();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DF9A0 — reset the 15 command buttons: free the slot (+0x3F4), enable,
// clear the picture/name, background shape = +0x1040, state 0.
MATCH_FUNC(0x4DF9A0)
void TRIBE_Screen_Game::ResetButtons_4DF9A0()
{
    for (int i = 0; i < 15; i++)
    {
        btn_1074[i]->field_3f4 = 0;
        btn_1074[i]->SetDisabled_4AF980(0);
        btn_1074[i]->rightEnable_2d0 = 0;
        btn_1074[i]->Set_48A850(1);
        btn_1074[i]->field_2e4 = 0;
        btn_1074[i]->bg_shape_2e8 = (TPNL_BTN_PTR(C_tpnl_btn_shape))btn_bg_shape_1040;
        btn_1074[i]->SetName_5A5E10(0);
        btn_1074[i]->Sound_4B0EA0(1);
        ((SGPnl*)btn_1074[i])->V_F4(0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DFA20 — show the used command buttons; hide the free ones and clear
// their notify ids and help ids.
MATCH_FUNC(0x4DFA20)
void TRIBE_Screen_Game::ShowButtons_4DFA20()
{
    for (int i = 0; i < 15; i++)
    {
        if (btn_1074[i]->field_3f4 == 0)
        {
            ((SGPnl*)btn_1074[i])->V_14(0);
            btn_1074[i]->SetNotifyIds_4AF4B0(0, 0, -1);
            btn_1074[i]->SetHelp_4A21B0(-1, -1);
        }
        else
            ((SGPnl*)btn_1074[i])->V_14(1);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4DFA70)
char* TRIBE_Screen_Game::M_4DFA70(char* out, void* rec, int type, int id)
{
    char tmp[0x200];
    char s2[0x200];
    char s1[0x200];
    char cost[0x200];
    char s3[0x200];
    char name[0x200];
    g_game_6645c4->GetString_41C920(id, name, 0x200);
    cost[0] = 0;
    if (rec)
    {
        SGCost3* r = (SGCost3*)rec;
        if (r->c[0].type != -1 && r->c[0].type <= 3)
        {
            g_game_6645c4->GetMessageText_028(100, r->c[0].type, 0, (int)tmp, 0x200);
            sprintf(s1, "%s: %d", tmp, (int)r->c[0].amount);
        }
        else
            s1[0] = 0;
        if (r->c[1].type != -1 && r->c[1].type <= 3)
        {
            g_game_6645c4->GetMessageText_028(100, r->c[1].type, 0, (int)tmp, 0x200);
            sprintf(s2, "  %s: %d", tmp, (int)r->c[1].amount);
        }
        else
            s2[0] = 0;
        if (r->c[2].type != -1 && r->c[2].type <= 3)
        {
            g_game_6645c4->GetMessageText_028(100, r->c[2].type, 0, (int)tmp, 0x200);
            sprintf(s3, "  %s: %d", tmp, (int)r->c[2].amount);
        }
        else
            s3[0] = 0;
        if (s1[0] || s2[0] || s3[0])
            sprintf(cost, "(%s%s%s)", s1, s2, s3);
    }
    if (name[0])
    {
        if (cost[0])
            sprintf(out, "%s %s", name, cost);
        else
            sprintf(out, "%s", name);
        return out;
    }
    out[0] = 0;
    return out;
}
#endif
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DFC90 — index of a 1-based slot value within its 14-entry bank.
MATCH_FUNC(0x4DFC90)
short TRIBE_Screen_Game::SlotIndex_4DFC90(unsigned char c)
{
    if (c >= 1 && c <= 14)
        return c - 1;
    if (c >= 15 && c <= 28)
        return c - 15;
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DFCC0 - type/name text for a command id: with the +0x10A4 table loaded,
// map the id (type 0x12 -> 0x53B3D0, 0x13 -> 0x53A960, else 0x53AE30(type));
// split off the 0x40000000/0x20000000/0x10000000 flags, copy the 0x5BCAD0
// name into out and return the mapped id (flags included).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4DFCC0)
int TRIBE_Screen_Game::TypeName_4DFCC0(int id, int type, char* out)
{
#ifndef MATCHED_NATIVE
    unsigned char c;
    unsigned char b;
    unsigned char a;
    int v;
    a = 0;
    c = 0;
    b = 0;
    if (g_game_6645c4->hotkeys_10A4)
    {
        switch (type)
        {
        case 0x12:
            v = g_game_6645c4->hotkeys_10A4->Map_53B3D0(id);
            break;
        case 0x13:
            v = g_game_6645c4->hotkeys_10A4->Map_53A960(id);
            break;
        default:
            v = g_game_6645c4->hotkeys_10A4->Map_53AE30(type);
            break;
        }
    }
    else
        v = id;
    int n = v;
    if (n & 0x40000000)
    {
        a = 1;
        n &= ~0x40000000;
    }
    if (n & 0x20000000)
    {
        b = 1;
        n &= ~0x20000000;
    }
    if (n & 0x10000000)
    {
        c = 1;
        n &= ~0x10000000;
    }
    strcpy(out, g_game_6645c4->Name_5BCAD0(n, a, b, c));
    return v;
#else
    return id;
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4DFDB0)
int TRIBE_Screen_Game::SetButton_4DFDB0(TRIBE_Panel_Button* btn, int a2, int type, int a4, char* text, int id)
{
#ifndef MATCHED_NATIVE
    unsigned char c;
    unsigned char a;
    TRIBE_Screen_Game* self;
    unsigned char b;
    char name[0x100];
    char extra[0x100];
    char fmt[0x100];
    char tmp[0x200];
    char full[0x200];
    self = this;
    a = 0;
    c = 0;
    b = 0;
    btn->field_614 = id;
    if (text && *text)
        strcpy(name, text);
    else
        g_game_6645c4->GetMessageText_028(a2, type, a4, (int)name, 0x100);
    int v = self->TypeName_4DFCC0(id, type, extra);
    if (v & 0x40000000)
        a = 1;
    if (v & 0x20000000)
        b = 1;
    if (v & 0x10000000)
        c = 1;
    v &= 0xff;
    if (extra[0] == 0)
        btn->SetText_5A5DD0(name);
    else
    {
        self->GetString_4A2140(0x4d13, fmt, 0x100);
        ((Sprintf3_4DFDB0)sub_5FCE14)(tmp, fmt, extra);
        ((Sprintf4_4DFDB0)sub_5FCE14)(full, g_64e428, name, tmp);
        btn->SetText_5A5DD0(full);
    }
    btn->hotkey_2a8 = v;
    btn->hotkeyShift_2ac = c;
    btn->hotkeyCtrl_2b0 = a;
    btn->hotkeyAlt_2b4 = b;
#endif
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4DFF50 — (re)configure command button idx: reset its state, apply the
// +0x3F8/+0x2C8 value, and when type / id / frame changed rebuild it (shape
// set by type range, SetButton_4DFDB0 text, frames, colour, help, redraw).
MATCH_FUNC(0x4DFF50)
short TRIBE_Screen_Game::Button_4DFF50(int a1, short idx, int frame, int type, int id, int a6, int a7,
                                int a8, int color, char* text, char* text2, int a12)
{
    TRIBE_Panel_Button* b = btn_1074[idx];
    b->overrideId1_140 = 0;
    b->overrideId2_144 = 0;
    b->field_3f4 = 1;
    if (b->field_3f8 != a12)
        b->field_3f8 = a12;
    if (b->disabled_2c8 != a12)
        b->SetDisabled_4AF980(a12);
    b->Set_48A850(1);
    if (b->Type_4AFA00() != type || b->Id_4AFA10() != id || b->shapeFrames_17c[0] != (short)frame)
    {
        if (type >= 0x7f && type <= 0x82)
            b->SetCountMode_5A6700(1);
        else if (type >= 0x83 && type <= 0x86)
            b->SetCountMode_5A6700(3);
        else if (type >= 0x19 && type <= 0x1b)
            b->SetCountMode_5A6700(1);
        else
            b->SetCountMode_5A6700(0);
        b->Cancel_4B0E30();
        if (text2 == 0)
            SetButton_4DFDB0(b, 0x66, type, id, text, a8);
        else
            SetButton_4DFDB0(b, 0x66, type, id, text2, a8);
        b->SetShape_4AF4D0(0, a1, frame);
        b->SetNotifyIds_4AF4B0(0, type, id);
        b->SetNotifyIds_4AF4B0(1, type, id);
        b->player_color_2ec = color;
        b->SetHelp_4A21B0(a6, a7);
        if (type == 0x11)
            b->SetFrame_5A6870(0x24);
        else
            b->SetFrame_5A6870(0x24);
        ((TPanel*)b)->SetActive_14(1);
        if (b->HitTest_CC(tip_x_12d8, tip_y_12dc))
            ResetTooltip_4E00D0();
    }
    return idx;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E00D0)
void TRIBE_Screen_Game::ResetTooltip_4E00D0()
{
    tip_x_12d8 = -1;
    tip_y_12dc = -1;
    tip_time_12e0 = 0;
    help_obj_12e8 = 0;
    g_740678 = 1;
    g_6542c8 = -1;
    g_6542cc = -1;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E0110 — fill the ten +0x113C score rows: mode 2 shows row kind 3 only;
// mode 0 walks the players (1..count) adding a kind-4 row for each player
// with a 0x422290 bound, a kind-5 / kind-6 row when the +0x1670 / +0x166C
// value is set (unless an earlier un-allied player of the same team has it),
// up to ten rows; the rest are cleared.
MATCH_FUNC(0x4E0110)
void TRIBE_Screen_Game::FillScores_4E0110()
{
    int mode = game_1200->f200;
    if (mode == 2) {
        pnl_113c[0]->SetPlayer_5AC660(3, 0);
        return;
    }
    if (mode != 0)
        return;
    int count = 0;
    int i;
    int j;
    SGPnl** slot;
    int n;
    i = 1;
    if (i < game_1200->count_48) {
    slot = pnl_113c;
    do {
        g_game_6645c4->GetBounds_422290(i, &n);
        if (n > 0) {
            count++;
            (*slot++)->SetPlayer_5AC660(4, i);
            if (count > 9)
                break;
        }
        if (game_1200->objs_4c[i]->f1670 != -1.0f) {
            if (game_1200->objs_4c[i]->b154) {
                for (j = 1; j < i; j++) {
                    if (!game_1200->objs_4c[i]->M_4AD440(j) &&
                        !game_1200->objs_4c[j]->M_4AD440(i) &&
                        game_1200->objs_4c[j]->b154)
                        goto skip5;
                }
            }
            count++;
            (*slot++)->SetPlayer_5AC660(5, i);
            if (count > 9)
                break;
        }
    skip5:
        if (game_1200->objs_4c[i]->f166c != -1.0f) {
            if (game_1200->objs_4c[i]->b154) {
                for (j = 1; j < i; j++) {
                    if (!game_1200->objs_4c[i]->M_4AD440(j) &&
                        !game_1200->objs_4c[j]->M_4AD440(i) &&
                        game_1200->objs_4c[j]->b154)
                        goto skip6;
                }
            }
            count++;
            (*slot++)->SetPlayer_5AC660(6, i);
            if (count > 9)
                break;
        }
    skip6:;
    } while (++i < game_1200->count_48);
    }
    while (count < 10)
        pnl_113c[count++]->SetPlayer_5AC660(0, 0);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E0330)
int __cdecl Compare_4E0330(const void* a, const void* b)
{
    g_740670 = (void*)b;
    g_74066C = (void*)a;
    const SGSortRec_4E0330* pa = (const SGSortRec_4E0330*)a;
    const SGSortRec_4E0330* pb = (const SGSortRec_4E0330*)b;
    if (pb->f10 > pa->f10) return 1;
    if (pb->f10 < pa->f10) return -1;
    if (pb->f8 > pa->f8) return 1;
    if (pb->f8 < pa->f8) return -1;
    if (pb->fc > pa->fc) return 1;
    if (pb->fc < pa->fc) return -1;
    if (pb->f4 > pa->f4) return 1;
    if (pb->f4 < pa->f4) return -1;
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// WIP (full logic; frame and size close: 1680 vs 1669 B): register/slot
// allocation differs throughout. The original splits `this` (ebx in the
// first loop, reloaded from [esp+0x14] mid row loop, ebx then = lag frame),
// keeps count in ebp between the loops (`xor ebp,ebp` init, `mov ebp,[count]`
// after each loop), the best-timing value in ebx with an ebp 8-countdown, and
// the zero constant in edi; ours keeps `this` in ebx throughout. Writing the
// lag frame as `f = 0x14; if (lag <= 1100) f = 0x13;` gives the original's
// branchy select and moves `this` to memory, but shifts the rest (worse score).
// Also open: k = 1 is stored after the loop guard in the original.
// logic-check 2026-12-16: imms 0x340 vs 0x344 = codegen: frame size, ours one dword slot more
// 2026-12-18 slot wave 2 (blk 199 -> 22): the extra dword was a CSE of
// &rows_11b0[first] shared by `out` and the last hide loop; an index
// (`rows_11b0[row]`, row = first) drops it (frame 0x340). Together with the
// branchy `lagFrame = 0x14; if (lag <= 1100) lagFrame = 0x13;` the rest of
// the frame and registers fall into place (alone each barely moves); `team = 0`
// after `count = 0`; the font size as a ternary argument. Left: k = 1 is stored
// after the loop guard in the original; the font pick is `push 8 / push 0xb`
// (ours: mov eax, imm; push eax; if/else and goto shapes put push 0xb first);
// lagIcon/lagFrame in edi/ebx are swapped (ralog: lagFrame prio 62 > lagIcon
// 50); the original loads `this` once before `slot == slowest` for both
// shape_1054 reads.
// blk-near 2026-12-18 W13: guided swap slowFrame=0 before lagFrame=0 -> blk 22 -> 19 (19 -> 16 instr differ);
// guided on 19 no gain. Tried k=1 comma init (22), k decl initializer (23), while form (19), k order (20/19), k=1 in body rejected.
// wave 4 2026-12-21: the font pick is a call per arm (`push 8 / push 0xb`, cross-jumped): written as
// `if (state == 2) goto big; if (Get9AA()) { if (st != 2 && st != 4) goto big; if (array_1095[..]) goto
// big; } font = Font(0xb); goto fdone; big: font = Font(8); fdone:` the push layout is the original's,
// but the sub_4D6FC0 args take one rr pick less and array_1095's SIB flips (23); plain if/else 29.
// wave 6 2026-12-21: `self`/slot pointer/`TShape* sh` for the two shape_1054 reads: 19..65.
WIP_FUNC(0x4E03B0)
void TRIBE_Screen_Game::ShowScores_4E03B0()
{
#ifndef MATCHED_NATIVE
    SGScoreRec_4E03B0 recs[9];
    char text[0x200];
    char name[0x20];
    char ally[0x20];
    char enemy[0x20];
    int color;
    int shade;
    int i;
    int j;
    int k;
    int n;
    int id;
    int other;
    int team;
    int count;
    int slowest;
    int first;
    int* font;
    int lagIcon;
    int lagFrame;
    int slowIcon;
    int slowFrame;
    int row;
    for (i = 0; i < 9; i++) {
        recs[i].slot_0 = 0;
        recs[i].player_4 = 0;
        recs[i].team_8 = 0;
        recs[i].score_c = 0;
        recs[i].team_score_10 = 0;
    }
    count = 0;
    team = 0;
    k = 1;
    for (i = 1; i <= g_game_6645c4->Get9B3_4219F0(); i++) {
        id = g_game_6645c4->Get_422210(k);
        if (id > 0 && id < game_1200->count_48) {
            count++;
            if (recs[k - 1].team_8 == 0) {
                team++;
                recs[k - 1].team_8 = team;
            }
            recs[k - 1].slot_0 = i;
            recs[k - 1].player_4 = id;
            recs[k - 1].team_score_10 = recs[k - 1].score_c =
                game_1200->objs_4c[id]->score_84->Get_4A2060();
            n = 1;
            if (game_1200->objs_4c[id]->b154) {
                for (j = 1; j < game_1200->count_48; j++) {
                    if (j != id && !game_1200->objs_4c[id]->M_4AD440(j)
                        && !game_1200->objs_4c[j]->M_4AD440(id) && game_1200->objs_4c[j]->b154) {
                        recs[k - 1].team_score_10 += game_1200->objs_4c[j]->score_84->Get_4A2060();
                        n++;
                    }
                }
                for (j = 1; j <= g_game_6645c4->Get9B3_4219F0(); j++) {
                    if (j != i) {
                        other = g_game_6645c4->Get_422210(j);
                        if (other > 0 && other < game_1200->count_48
                            && !game_1200->objs_4c[id]->M_4AD440(other)
                            && !game_1200->objs_4c[other]->M_4AD440(id)
                            && game_1200->objs_4c[other]->b154 && recs[j - 1].team_8 == 0)
                            recs[j - 1].team_8 = recs[k - 1].team_8;
                    }
                }
            }
            recs[k - 1].team_score_10 /= n;
            k++;
        }
    }
    qsort_5FF9BF(recs, count, sizeof(SGScoreRec_4E03B0), Compare_4E0330);
    slowest = 0;
    if (g_game_6645c4->Get9AA_4217C0()) {
        unsigned best = 11;
        for (i = 0; i < 8; i++) {
            if (recs[i].player_4 && recs[i].slot_0
                && g_comm_handler_664520->PlayerState_42D580(recs[i].slot_0) == 2) {
                int s = recs[i].slot_0;
                unsigned t = g_comm_handler_664520->turnTiming_15f8->playerFrame_1bc[s];
                unsigned v;
                if (t > 999)
                    v = 1;
                else if (t < 10)
                    v = 100;
                else
                    v = 1000 / t;
                if (v < best) {
                    slowest = s;
                    best = v;
                }
            }
        }
    }
    first = 15 - count;
    row = first;
    for (i = 0; i < count; i++) {
        if (!rows_11b0[i])
            break;
        if (!recs[i].player_4) {
            rows_11b0[i]->V_14(0);
            continue;
        }
        name[0] = 0;
        if (g_comm_handler_664520->PlayerName_42DB70(recs[i].slot_0))
            strcpy(name, g_comm_handler_664520->PlayerName_42DB70(recs[i].slot_0));
        if (!name[0])
            strcpy(name, (char*)game_1200->objs_4c[recs[i].player_4]->f98);
        GetString_4A2140(0xc22, ally, 0x1e);
        GetString_4A2140(0xc23, enemy, 0x1e);
        if (Check_4E8230(recs[i].player_4)) {
            if (Get_4E8270(recs[i].player_4))
                sub_5FCE14(text, "%s%s %s: %d/%d", ally, enemy, name, recs[i].score_c,
                           recs[i].team_score_10);
            else
                sub_5FCE14(text, "%s %s: %d/%d", enemy, name, recs[i].score_c,
                           recs[i].team_score_10);
        } else if (Get_4E8270(recs[i].player_4))
            sub_5FCE14(text, "%s %s: %d/%d", ally, name, recs[i].score_c, recs[i].team_score_10);
        else
            sub_5FCE14(text, "%s: %d/%d", name, recs[i].score_c, recs[i].team_score_10);
        sub_4D6FC0(game_1200->objs_4c[recs[i].player_4]->color_158->id_4, &color, &shade);
        int st;
        font = (int*)g_game_6645c4->Font_41F6A0(
            game_1200->objs_4c[recs[i].player_4]->state_a2 == 2
            || (g_game_6645c4->Get9AA_4217C0()
                && (((st = g_comm_handler_664520->PlayerState_42D580(recs[i].slot_0)) != 2 && st != 4)
                    || g_game_6645c4->array_1095[recs[i].slot_0])) ? 8 : 0xb);
        slowIcon = 0;
        lagIcon = 0;
        slowFrame = 0;
        lagFrame = 0;
        if (g_game_6645c4->Get9AA_4217C0() && g_comm_handler_664520->PlayerState_42D580(recs[i].slot_0) == 2) {
            unsigned lag = g_comm_handler_664520->M_42D690(recs[i].slot_0);
            if (recs[i].slot_0 == slowest) {
                slowIcon = (int)shape_1054;
                slowFrame = 0x11;
            }
            if (lag > 500) {
                lagIcon = (int)shape_1054;
                lagFrame = 0x14;
                if (lag <= 1100)
                    lagFrame = 0x13;
            }
        }
        rows_11b0[row]->ShowMessage_4B6F80(5, text, color, shade, font[0], font[1], font[2], lagIcon, lagFrame,
                         slowIcon, slowFrame);
        row++;
    }
    for (i = 0; i < first; i++)
        if (rows_11b0[i])
            rows_11b0[i]->V_14(0);
    for (i = first; i < 15; i++)
        if (rows_11b0[i])
            rows_11b0[i]->V_14(1);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E0A40)
void TRIBE_Screen_Game::M_4E0A40()
{
#ifndef MATCHED_NATIVE
    char* fmt;
    int rows;
    int counts[13];
    char buf[0x200];
    int k;
    int a, b;
    for (k = 0; k < 13; k++)
        counts[k] = 0;
    fmt = 0;
    rows = 0;
    SGPlayer* player = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    int* color = (int*)g_game_6645c4->Font_41F6A0(0xb);
    SGUnit_4E0A40** pp = player->list_78->objs_4;
    int n = player->list_78->count_8;
    for (int i = 0; i < n; i++) {
        SGUnit_4E0A40* u = pp[i];
        switch (u->master_8->cls_16) {
        case 4:
            if (u->V_164()) {
                counts[9]++;
                break;
            }
            switch (u->master_8->id_10) {
            case 0x76: case 0xd4:
                counts[8]++;
                break;
            case 0x38: case 0x39:
                counts[10]++;
                break;
            case 0x7a: case 0xd8:
                counts[4]++;
                break;
            case 0x9c: case 0xde:
                counts[7]++;
                break;
            case 0xd6: case 0x103:
                counts[6]++;
                break;
            case 0x7b: case 0xda:
                counts[3]++;
                break;
            case 0x78: case 0x162:
                counts[5]++;
                break;
            case 0x7c: case 0xdc: case 0x243: case 0x245:
                counts[2]++;
                break;
            case 0x24e: case 0x250:
                counts[11]++;
                break;
            }
            break;
        case 0x15:
            if (u->V_164())
                counts[0]++;
            break;
        case 2: case 0x13:
            counts[12]++;
            break;
        }
    }
    if (game_1200->objs_4c[game_1200->cur_94]->sa1c > 0) {
        a = player->Count_5A4E00(1, 1);
        b = player->Count_5A4E00(1, 2);
        ((Sprintf4_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5014), a, b);
        rows_11b0[14]->ShowMessage_4B6F80(5, buf, 0x4aef, 0xf1000, color[0], color[1], color[2], 0, 0, 0, 0);
        rows_11b0[14]->V_14(1);
        a = player->Count_5A4E00(0, 1);
        b = player->Count_5A4E00(0, 2);
        ((Sprintf4_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5015), a, b);
        rows_11b0[13]->ShowMessage_4B6F80(5, buf, 0x4aef, 0xf1000, color[0], color[1], color[2], 0, 0, 0, 0);
        rows_11b0[13]->V_14(1);
        a = player->Count_5A4E00(2, 1);
        b = player->Count_5A4E00(2, 2);
        rows = 3;
        ((Sprintf4_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5016), a, b);
        rows_11b0[12]->ShowMessage_4B6F80(5, buf, 0x4aef, 0xf1000, color[0], color[1], color[2], 0, 0, 0, 0);
        rows_11b0[12]->V_14(1);
    }
    for (k = 0; k < 13; k++) {
        if (counts[k] < 1)
            continue;
        switch (k) {
        case 0: fmt = g_game_6645c4->GetStringStatic_020(0x5017); break;
        case 1: fmt = g_game_6645c4->GetStringStatic_020(0x5018); break;
        case 2: fmt = g_game_6645c4->GetStringStatic_020(0x5019); break;
        case 3: fmt = g_game_6645c4->GetStringStatic_020(0x501a); break;
        case 4: fmt = g_game_6645c4->GetStringStatic_020(0x501b); break;
        case 5: fmt = g_game_6645c4->GetStringStatic_020(0x501c); break;
        case 6: fmt = g_game_6645c4->GetStringStatic_020(0x501d); break;
        case 7: fmt = g_game_6645c4->GetStringStatic_020(0x501e); break;
        case 8: fmt = g_game_6645c4->GetStringStatic_020(0x501f); break;
        case 9: fmt = g_game_6645c4->GetStringStatic_020(0x5020); break;
        case 10: fmt = g_game_6645c4->GetStringStatic_020(0x5021); break;
        case 11: fmt = g_game_6645c4->GetStringStatic_020(0x5022); break;
        case 12: fmt = g_game_6645c4->GetStringStatic_020(0x502b); break;
        }
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, fmt, counts[k]);
        rows++;
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, 0x4aef, 0xf1000, color[0], color[1], color[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    for (k = 0; k < 15 - rows; k++)
        rows_11b0[k]->V_14(0);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#define CNT_4E1060(id) (((RGE_Player*)game_1200->objs_4c[game_1200->cur_94])->type_count2_974[id])
MATCH_FUNC(0x4E1060)
void TRIBE_Screen_Game::M_4E1060()
{
#ifndef MATCHED_NATIVE
    int shade;
    int color;
    char buf[0x200];
    int k;
    int n;
    int rows = 0;
    SGPlayer* player = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    int* pal = (int*)g_game_6645c4->Font_41F6A0(0xb);
    for (k = 0; k < 15; k++)
        rows_11b0[k]->V_14(0);
    sub_4D6FC0(player->color_158->id_4, &color, &shade);
    n = CNT_4E1060(706) + CNT_4E1060(704) + CNT_4E1060(700) + CNT_4E1060(694) + CNT_4E1060(692) + CNT_4E1060(640) + CNT_4E1060(567) + CNT_4E1060(560) + CNT_4E1060(555) + CNT_4E1060(554) + CNT_4E1060(534) + CNT_4E1060(531) + CNT_4E1060(473) + CNT_4E1060(432) + CNT_4E1060(430) + CNT_4E1060(428) + CNT_4E1060(358) + CNT_4E1060(299) + CNT_4E1060(291) + CNT_4E1060(281) + CNT_4E1060(232) + CNT_4E1060(94) + CNT_4E1060(93) + CNT_4E1060(77) + CNT_4E1060(76) + CNT_4E1060(75) + CNT_4E1060(74) + CNT_4E1060(41) + CNT_4E1060(25);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5023), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    n = CNT_4E1060(686) + CNT_4E1060(642) + CNT_4E1060(559) + CNT_4E1060(557) + CNT_4E1060(530) + CNT_4E1060(493) + CNT_4E1060(492) + CNT_4E1060(73) + CNT_4E1060(46) + CNT_4E1060(24) + CNT_4E1060(8) + CNT_4E1060(7) + CNT_4E1060(6) + CNT_4E1060(5) + CNT_4E1060(4);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5024), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    n = CNT_4E1060(683) + CNT_4E1060(682) + CNT_4E1060(650) + CNT_4E1060(644) + CNT_4E1060(588) + CNT_4E1060(550) + CNT_4E1060(548) + CNT_4E1060(542) + CNT_4E1060(479) + CNT_4E1060(422) + CNT_4E1060(331) + CNT_4E1060(280) + CNT_4E1060(279) + CNT_4E1060(42) + CNT_4E1060(36) + CNT_4E1060(35);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5025), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    n = CNT_4E1060(691) + CNT_4E1060(545) + CNT_4E1060(539) + CNT_4E1060(533) + CNT_4E1060(532) + CNT_4E1060(529) + CNT_4E1060(528) + CNT_4E1060(527) + CNT_4E1060(442) + CNT_4E1060(420) + CNT_4E1060(250) + CNT_4E1060(21);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5026), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    n = CNT_4E1060(698) + CNT_4E1060(561) + CNT_4E1060(474) + CNT_4E1060(39) + CNT_4E1060(11);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5028), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    n = CNT_4E1060(702) + CNT_4E1060(680) + CNT_4E1060(678) + CNT_4E1060(652) + CNT_4E1060(648) + CNT_4E1060(646) + CNT_4E1060(638) + CNT_4E1060(636) + CNT_4E1060(634) + CNT_4E1060(632) + CNT_4E1060(629) + CNT_4E1060(569) + CNT_4E1060(558) + CNT_4E1060(556) + CNT_4E1060(553) + CNT_4E1060(546) + CNT_4E1060(448) + CNT_4E1060(424) + CNT_4E1060(330) + CNT_4E1060(329) + CNT_4E1060(283) + CNT_4E1060(282) + CNT_4E1060(239) + CNT_4E1060(40) + CNT_4E1060(38) + CNT_4E1060(37);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x5029), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    n = CNT_4E1060(286) + CNT_4E1060(125);
    if (n > 0) {
        rows++;
        ((Sprintf3_4E0A40)sub_5FCE14)(buf, g_game_6645c4->GetStringStatic_020(0x502a), n);
        rows_11b0[15 - rows]->ShowMessage_4B6F80(5, buf, color, shade, pal[0], pal[1], pal[2], 0, 0, 0, 0);
        rows_11b0[15 - rows]->V_14(1);
    }
    for (k = 0; k < 15 - rows; k++)
        rows_11b0[k]->V_14(0);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef CNT_4E1060

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E1800 - when the map is shown (game +0x214) redraw the map overlay for
// the minimap mode (0x5C47D0): 0 -> 0x4E03B0, 1 -> 0x4E1060, 2 -> 0x4E0A40.
MATCH_FUNC(0x4E1800)
void TRIBE_Screen_Game::RedrawMapOverlay_4E1800()
{
    if (game_1200->f214)
    {
        switch (map_1068->Mode_5C47D0())
        {
        case 0:
            ShowScores_4E03B0();
            break;
        case 1:
            M_4E1060();
            break;
        case 2:
            M_4E0A40();
            break;
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E1850)
void TRIBE_Screen_Game::RefreshResource_4E1850(int res)
{
    TRIBE_Panel_Button* pnl;
    int n;
    char tip[200];
    char help[0x200];
    if (!player_1214 || res == 0x38)
        return;
    SGSelMaster* m = ((SGSelObj*)player_1214)->master_8;
    if (m->type_97 == 5)
    {
        M_4DF990();
        return;
    }
    if (m->id_10 != 0x54)
        return;
    switch (res)
    {
    case 0: pnl = btn_1074[7]; n = 2; break;
    case 1: pnl = btn_1074[6]; n = 1; break;
    case 2: pnl = btn_1074[8]; n = 3; break;
    default: return;
    }
    SGPlayer* pl = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    int v = pl->Count_5A4E00(res, 2);
    pnl->SetCount_5A6720(v, 0);
    pnl->SetDisabled_4AF980(!pl->Has_5A4D40(res, 0, 0));
    pnl->SetText_5A5DD0(g_game_6645c4->GetMessageText_028(0x66, n + 0x7e, v, (int)tip, 0xc8));
    sprintf(help, GetString_4A2180(n + 0xa06f), v);
    pnl->SetName_5A5E10(help);
    if (pnl->HitTest_CC(tip_x_12d8, tip_y_12dc))
        ResetTooltip_4E00D0();
    int shape = 0;
    switch (res)
    {
    case 0: pnl = btn_1074[12]; shape = 0x13; break;
    case 1: pnl = btn_1074[11]; shape = 0x12; break;
    case 2: pnl = btn_1074[13]; shape = 0x15; break;
    }
    int out = 0;
    int r = pl->M_5A4D90(res, &out, 0, 0);
    int price = pl->Count_5A4E00(res, 1);
    pnl->SetCount_5A6720(price, game_1200->GetLimit_5CE640(res));
    pnl->SetDisabled_4AF980(r == 0);
    pnl->SetText_5A5DD0(g_game_6645c4->GetMessageText_028(0x66, n + 0x82, price, (int)tip, 0xc8));
    pnl->SetShape_4AF4D0(0, f101c, shape);
    sprintf(help, GetString_4A2180(n + 0xa073), price);
    pnl->SetName_5A5E10(help);
    ResetTooltip_4E00D0();
}
#endif
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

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
MATCH_FUNC(0x4E1AC0)
void TRIBE_Screen_Game::Draw_4E1AC0()
{
#ifndef MATCHED_NATIVE
    TPanel* self = this;
    if (g_6645D8) {
        TRect saved = *(TRect*)self->clip_rect_24;
        self->BeginDraw_28(0);
        if (pnl_106c && self->render_area_20->Lock_45FD90("scr_game::draw", 1)) {
            TRect r = *(TRect*)((char*)pnl_106c + 0x90);
            self->render_area_20->FillRect_461490(r.left, r.top, r.right, r.bottom, 0x74);
            self->render_area_20->Unlock_45FE10("scr_game::draw");
            if (self->clip_rect_24[1] < r.bottom)
                self->clip_rect_24[1] = r.bottom;
            self->render_area_20->SetClipRect_460660(self->clip_rect_24);
        }
        if (shape_1008 && self->render_area_20->Lock_45FD90("scr_game::draw2", 1)) {
            shape_1008->Draw_51EFF0(self->render_area_20, 0, 0, 0, 0);
            self->render_area_20->Unlock_45FE10("scr_game::draw2");
        }
        self->EndDraw_2C();
        *(TRect*)self->clip_rect_24 = saved;
        self->render_area_20->SetClipRect_460660(self->clip_rect_24);
        return;
    }
    int full;
    if (self->need_redraw_38 == 2)
        full = 1;
    else
        full = 0;
    self->BeginDraw_28(full);
    if (shape_1008 && shape_1008->valid_14) {
        if (self->render_area_20->Lock_45FD90("scr_game::draw3", 1)) {
            shape_1008->Draw_51EFF0(self->render_area_20, 0, 0, 0, 0);
            if (shape_1050) {
                if (width_14 == 0x500)
                    shape_1050->Draw_51EFF0(self->render_area_20, 0x56, 10, 0, 0);
                else
                    shape_1050->Draw_51EFF0(self->render_area_20, 0x56, 4, 0, 0);
            }
            self->render_area_20->Unlock_45FE10("scr_game::draw3");
        }
    } else if (self->render_area_20->Lock_45FD90("scr_game::draw4", 1)) {
        self->render_area_20->FillRect_461490(0, 0, width_14 - 1, PY_(view_1064) - 1, 0x89);
        self->render_area_20->FillRect_461490(0, PH_(view_1064) + PY_(view_1064), width_14 - 1, height_18 - 1, 0x89);
        self->render_area_20->FillRect_461490(PX_(pnl_1070) - 3, PY_(pnl_1070) - 3,
            PW_(pnl_1070) + PX_(pnl_1070) + 2, PH_(pnl_1070) + PY_(pnl_1070) + 2, 0x84);
        self->render_area_20->FillRect_461490(PX_(btn_1074[0]) - 3, PY_(btn_1074[0]) - 3,
            PX_(btn_1074[14]) + 0x2a, PY_(btn_1074[14]) + 0x2a, 0x84);
#undef PX_
#undef PY_
#undef PW_
#undef PH_
        self->render_area_20->FillRect_461490(7, 8, 0x4c, 0x14, 0);
        self->render_area_20->FillRect_461490(0x55, 8, 0x9a, 0x14, 0);
        self->render_area_20->FillRect_461490(0xa4, 8, 0xe9, 0x14, 0);
        self->render_area_20->FillRect_461490(0xf3, 8, 0x138, 0x14, 0);
        self->render_area_20->FillRect_461490(0x142, 8, 0x187, 0x14, 0);
        self->render_area_20->Unlock_45FE10("scr_game::draw4");
    }
    self->EndDraw_2C();
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E1E10 - terrain music: every +0x12C8 ms pick the active player record
// with the highest terrain byte (+0xD9) and start "terrain\<civ name>" on the
// music system (app+0x90); once playing, stop it after 6 s (checked each 1 s).
MATCH_FUNC(0x4E1E10)
void TRIBE_Screen_Game::TerrainMusic_4E1E10()
{
#ifndef MATCHED_NATIVE
    if (g_game_6645c4->progInfo_24->field_8a8 == 0 || g_game_6645c4->soundSystem_80 == 0 || g_75FF18 != 0)
        return;
    unsigned now = timeGetTime();
    if (playing_12d0) {
        if (now - last_12cc < 1000)
            return;
        last_12cc = now;
        if (now - start_12d4 < 6000)
            return;
        SGRpt* m = (SGRpt*)g_game_6645c4->soundManager_90;
        if (m) {
            m->Stop_521720(track_1804);
            m->Release_521470(track_1804);
        }
        playing_12d0 = 0;
        return;
    }
    if (now - last_12cc < interval_12c8)
        return;
    last_12cc = now;
    short best = 0;
    short idx = -1;
    SGGameData* d = game_1200->data_34;
    short n = d->count_8ea8;
    SGPlyRec* ply = (SGPlyRec*)d;
    for (short i = 0; i < n; i++) {
        if (ply[i].active_8c && (short)ply[i].terr_d9 > best && ply[i].civ_b0) {
            idx = i;
            best = ply[i].terr_d9;
        }
    }
    if (idx == -1)
        return;
    char* name = ply[idx].civ_b0->Name_520030();
    if (!name || !*name)
        return;
    timeGetTime();
    SGRpt* m = (SGRpt*)g_game_6645c4->soundManager_90;
    if (m) {
        char buf[32];
        ((Sprintf3_4E1E10)sub_5FCE14)(buf, "terrain\\%s", name);
        track_1804 = m->LoadEx_521090(buf, 0, 0, 6);
        m->Play_5215F0(track_1804);
    }
    playing_12d0 = 1;
    start_12d4 = timeGetTime();
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E1FD0 - rollover help / tooltip update for the game screen.
// Matching notes: the lone `nop` at the start of the panel branch is an
// `__asm nop` (it also forces the ebp frame). The `inpanel` flag with the
// `!inpanel && changed / else if (inpanel) / else` chain is what gives the
// original block order (unchanged-target block after the text lookup); every
// plain if/else-if/goto spelling puts that block straight after its test.
// The two `->V_14(1)` calls are per-branch (cross-jumped), not via a pointer.
MATCH_FUNC(0x4E1FD0)
void TRIBE_Screen_Game::UpdateTip_4E1FD0()
{
#ifndef MATCHED_NATIVE
    int force = g_740678;
    g_740678 = 0;
    void* hwnd = g_game_6645c4->hwnd_28;
    if (GetForegroundWindow() != hwnd)
        return;
    if (!view_1064->M_40B630())
        return;
    if (g_panel_system_66ea48.GetFocusPanel_47DA00())
        return;
    SGPoint pt;
    g_game_6645c4->M_41F7F0((TMousePt41F780*)&pt);
    void* old_obj = help_obj_12e8;
    int old_ec = help_12ec;
    int old_f0 = help_12f0;
    GetHelpInfo_4E2370(pt.x, pt.y);
    if (help_obj_12e8 == 0) {
        pnl_1128->Hide_4B70F0();
        pnl_1130->V_14(0);
        return;
    }
    unsigned now = timeGetTime();
    int inpanel = help_obj_12e8 == pnl_10e8 || help_obj_12e8 == pnl_10ec || help_obj_12e8 == pnl_10f0 ||
        help_obj_12e8 == pnl_10f4 || help_obj_12e8 == pnl_10f8 || help_obj_12e8 == pnl_10fc ||
        help_obj_12e8 == pnl_1100 || help_obj_12e8 == pnl_1104;
    if (!inpanel && (help_obj_12e8 != old_obj || help_12ec != old_ec || help_12f0 != old_f0)) {
        pnl_1128->Hide_4B70F0();
        pnl_1130->V_14(0);
        if (!force && (old_obj == 0 || old_obj == view_1064 || old_obj == map_1068 || !tip_shown_12e4) &&
            now - g_740674 > 0x7d) {
            tip_time_12e0 = now;
            tip_x_12d8 = pt.x;
            tip_y_12dc = pt.y;
            tip_shown_12e4 = 0;
            return;
        }
    } else if (inpanel) {
        __asm nop
        tip_time_12e0 = now;
        tip_x_12d8 = pt.x;
        tip_y_12dc = pt.y;
    } else {
        if (!force) {
            if (tip_shown_12e4)
                return;
            if (abs(pt.x - tip_x_12d8) >= 20 || abs(pt.y - tip_y_12dc) >= 20) {
                tip_x_12d8 = pt.x;
                tip_y_12dc = pt.y;
                tip_time_12e0 = now;
                return;
            }
            if (now - tip_time_12e0 < 0x7d)
                return;
        }
    }
    if (help_page_1300 != -1) {
        if (help_1304 != -1) {
            char fmt[100];
            GetString_4A2140(help_1304, fmt, 100);
            if (fmt[0])
                ((Sprintf3_4E1FD0)sub_5FCE14)(help_text_1308, GetString_4A2180(help_page_1300), fmt);
            else
                GetString_4A2140(help_page_1300, help_text_1308, 0x400);
        } else {
            GetString_4A2140(help_page_1300, help_text_1308, 0x400);
        }
    }
    if (help_text_1308[0] == 0) {
        pnl_1128->V_14(0);
        pnl_1130->V_14(0);
        return;
    }
    g_740674 = timeGetTime();
    if (help_mode_12f4) {
        pnl_1128->V_14(0);
        pnl_1130->V_108(help_text_1308, help_id_12f8, help_12fc);
        pnl_1130->V_14(1);
    } else {
        pnl_1130->V_14(0);
        pnl_1128->M_4B6C60(0, help_text_1308, 0xff, 0, 0, 0, 0, -1, 0, -1);
        pnl_1128->V_14(1);
    }
    tip_shown_12e4 = 1;
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2370 - help/rollover lookup for screen point (x, y): clears the help
// state (+0x12E8..+0x1308), then asks in order the map view (+0x1068), the
// panels +0x1064/+0x1070/+0x106C, the +0x1124 panel, the 29 command buttons
// (+0x1074) and the eight panels +0x10E8..+0x1104 which object is under the
// cursor, and fills the help page id / mode / text for it.
// Matching notes: the 0x11 and "no extra text" exits must be two separate
// strcpy statements (one shared strcpy flips the frame slots of the cached
// &help_mode/&help_text temporaries and rotates registers around 0x4DFCC0);
// the fail paths are written out twice, not goto-shared, so VC6 cross-jumps
// them the way the original does.
MATCH_FUNC(0x4E2370)
void TRIBE_Screen_Game::GetHelpInfo_4E2370(int x, int y)
{
    char* s;
    TRIBE_Panel_Button* p;
    int id;
    int i;
    short col, row;
    int tile;
    char extra[256];
    char fmt[256];
    char tmp[512];

    help_mode_12f4 = 0;
    help_obj_12e8 = 0;
    help_12ec = 0;
    help_12f0 = 0;
    help_id_12f8 = 0;
    help_12fc = 0;
    help_page_1300 = -1;
    help_text_1308[0] = 0;
    if (x < 0 || x >= width_14 || y < 0 || y > height_18)
        return;

    if (((SGHelpMap*)map_1068)->Hit_445560(x, y, &col, &row, &tile)) {
        help_obj_12e8 = map_1068;
        if (g_game_6645c4->helpMode_B48) {
            help_page_1300 = 0xa7f8;
            help_mode_12f4 = 1;
        } else {
            help_page_1300 = 0xa410;
            help_mode_12f4 = 0;
        }
        return;
    }
    if (((TRIBE_Panel_Button*)view_1064)->HelpAt_F0(x, y, &help_12ec, &help_12f0, &help_mode_12f4, &help_page_1300, help_text_1308, 0x400)) {
        help_obj_12e8 = view_1064;
        return;
    }
    if (((TRIBE_Panel_Button*)pnl_1070)->HelpAt_F4(x, y, &help_12ec, &help_12f0, &help_mode_12f4, &help_page_1300, &help_1304, help_text_1308, 0x400)) {
        help_obj_12e8 = pnl_1070;
        return;
    }
    if (((TRIBE_Panel_Button*)pnl_106c)->HelpAt_F0(x, y, &help_12ec, &help_12f0, &help_mode_12f4, &help_page_1300, help_text_1308, 0x400)) {
        help_obj_12e8 = pnl_106c;
        return;
    }
    if (pnl_1124 && pnl_1124->active_6c && pnl_1124->HitTest_CC(x, y)) {
        help_obj_12e8 = pnl_1124;
        if (g_game_6645c4->helpMode_B48) {
            help_page_1300 = 0x15ffc;
            help_mode_12f4 = 1;
        } else {
            help_page_1300 = 0x15f98;
            help_mode_12f4 = 0;
        }
        return;
    }

    int found = -1;
    for (i = 0; i < 29; i++) {
        if (btn_1074[i]->active_6c && btn_1074[i]->Type_4AFA00() != -1 &&
            btn_1074[i]->HitTest_F8(x, y)) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        help_obj_12e8 = btn_1074[found];
        help_mode_12f4 = g_game_6645c4->helpMode_B48;
        if (help_mode_12f4 == 0) {
            strcpy(help_text_1308, btn_1074[found]->text_2f4);
            return;
        }
        id = btn_1074[found]->HelpId_4A21A0();
        if (id == -1) {
            help_mode_12f4 = 0;
            strcpy(help_text_1308, btn_1074[found]->text_2f4);
            return;
        }
        s = btn_1074[found]->name_3fc;
        if (s == 0 || *s == 0) {
            s = GetString_4A2180(id);
            if (s == 0 || *s == 0) {
                help_mode_12f4 = 0;
                strcpy(help_text_1308, btn_1074[found]->text_2f4);
                return;
            }
        }
        switch (btn_1074[found]->Type_4AFA00()) {
        case 0x12:
        case 0x13:
            help_id_12f8 = btn_1074[found]->Id_4AFA10();
            break;
        case 0x11:
            help_id_12f8 = btn_1074[found]->Id_4AFA10();
            help_12fc = 1;
            break;
        }
        if (btn_1074[found]->Type_4AFA00() == 0x11) {
            strcpy(help_text_1308, s);
            return;
        }
        if (btn_1074[found]->Type_4AFA00() == 0x12) {
            TypeName_4DFCC0(btn_1074[found]->field_614, 0x12, extra);
        } else if (btn_1074[found]->Type_4AFA00() == 0x13) {
            TypeName_4DFCC0(btn_1074[found]->field_614, 0x13, extra);
        } else {
            p = btn_1074[found];
            id = p->hotkey_2a8;
            TypeName_4DFCC0(id, p->Type_4AFA00(), extra);
        }
        if (extra[0] == 0) {
            strcpy(help_text_1308, s);
            return;
        }
        GetString_4A2140(0x4d14, fmt, 256);
        ((Sprintf3_4E2370)sub_5FCE14)(tmp, fmt, extra);
        ((Sprintf4_4E2370)sub_5FCE14)(help_text_1308, g_64e428, s, tmp);
        return;
    }
    help_mode_12f4 = g_game_6645c4->helpMode_B48;
    if (pnl_10e8->HitTest_F8(x, y) && pnl_10e8->active_6c) help_obj_12e8 = pnl_10e8;
    else if (((TRIBE_Panel_Button*)pnl_10ec)->HitTest_F8(x, y) && pnl_10ec->f6c) help_obj_12e8 = pnl_10ec;
    else if (pnl_10f0->HitTest_F8(x, y) && pnl_10f0->active_6c) help_obj_12e8 = pnl_10f0;
    else if (pnl_10f4->HitTest_F8(x, y) && pnl_10f4->active_6c) help_obj_12e8 = pnl_10f4;
    else if (pnl_10f8->HitTest_F8(x, y) && pnl_10f8->active_6c) help_obj_12e8 = pnl_10f8;
    else if (pnl_10fc->HitTest_F8(x, y) && pnl_10fc->active_6c) help_obj_12e8 = pnl_10fc;
    else if (pnl_1100->HitTest_F8(x, y) && pnl_1100->active_6c) help_obj_12e8 = pnl_1100;
    else if (pnl_1104->HitTest_F8(x, y) && pnl_1104->active_6c) help_obj_12e8 = pnl_1104;
    else return;
    if (help_mode_12f4 == 0) {
        strcpy(help_text_1308, ((TRIBE_Panel_Button*)help_obj_12e8)->text_2f4);
        return;
    }
    id = ((TRIBE_Panel_Button*)help_obj_12e8)->HelpId_4A21A0();
    if (id == -1) {
        help_mode_12f4 = 0;
        strcpy(help_text_1308, ((TRIBE_Panel_Button*)help_obj_12e8)->text_2f4);
        return;
    }
    s = ((TRIBE_Panel_Button*)help_obj_12e8)->name_3fc;
    if (s != 0 && *s != 0)
        return;
    s = GetString_4A2180(id);
    if (s == 0 || *s == 0) {
        help_mode_12f4 = 0;
        strcpy(help_text_1308, ((TRIBE_Panel_Button*)help_obj_12e8)->text_2f4);
        return;
    }
    strcpy(help_text_1308, s);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E29E0 — game-screen button: unless the game object's 0x41F660 hook
// vetoes it, post string 0xBE2 to the +0x1164 message panel and send the game
// object command 0x67 (slot +0x10).
MATCH_FUNC(0x4E29E0)
void TRIBE_Screen_Game::M_4E29E0()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe2), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x67, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2A30 — unless the 0x41F660 hook vetoes it, run 0x4E4CE0.
MATCH_FUNC(0x4E2A30)
void TRIBE_Screen_Game::M_4E2A30()
{
    if (!g_game_6645c4->Hook_41F660(0))
        M_4E4CE0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E2A50)
void TRIBE_Screen_Game::M_4E2A50(int id)
{
#ifndef MATCHED_NATIVE
    short need;
    char buf[0x200];
    if (g_game_6645c4->Hook_41F660(0) != 0)
        return;
    if (((SGPly_4E2A50*)g_game_6645c4->CurrentPlayer_41F840())->CanAfford_59F7F0(id, &need, 1.0f, 0, 0, 0)) {
        SGTech_4E2A50* t = ((SGPly_4E2A50*)g_game_6645c4->CurrentPlayer_41F840())->tech_74[id];
        short v = 0;
        if (t->info_18->flags_70 & 4) {
            v = (short)(rand() * t->info_18->n_5e / 32767);
            if (v >= t->info_18->n_5e)
                v = t->info_18->n_5e - 1;
        }
        TRIBE_Game* g = g_game_6645c4;
        g->field_424 = (short)id;
        g->field_428 = 0;
        g->field_426 = v;
        if (t->type_16 == 0x1b) {
            pnl_1164->M_4B6C60(1, GetString_4A2180(0xc18), 0xf3, 0, 0, 0, 0, -1, 0, -1);
            g_game_6645c4->slot_004(0x15, 0);
        } else {
            pnl_1164->M_4B6C60(1, GetString_4A2180(0xc17), 0xf3, 0, 0, 0, 0, -1, 0, -1);
            g_game_6645c4->slot_004(7, 0);
        }
        f17c4 = 1;
        return;
    }
    g_game_6645c4->PlaySound_4222C0(3, 0, 0);
    g_game_6645c4->GetMessageText_028(0x67, 1, need, (int)buf, 0x200);
    pnl_1164->M_4B6C60(1, buf, 0x24, 0, 0, 0, 0, -1, 0, -1);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2C00 — the menu / escape key: a modal screen closes through 0x4A6240;
// otherwise (unless vetoed) leave the current game sub-screen, or toggle the
// in-game menu state +0x17C4.
MATCH_FUNC(0x4E2C00)
void TRIBE_Screen_Game::MenuKey_4E2C00()
{
    if (modal_470)
    {
        BusyOff_4A6240();
        return;
    }
    if (g_game_6645c4->Hook_41F660(0))
        return;
    int m = g_game_6645c4->field_1DC;
    if (m)
    {
        view_1064->ClearMarks_5E2850();
        if (m != 0x6f && m == 0x15)
        {
            view_1064->V_104();
            view_1064->SetRect_5D40F0(-1, -1, -1, -1);
        }
        g_game_6645c4->slot_004(0, 0);
        return;
    }
    int s = f17c4;
    if (s != 3 && s != 4 && s != 5 && s != 0x11)
    {
        M_4E4080();
        return;
    }
    f17c4 = 1;
    pnl_1070->SetMode_5A7920(1);
    M_4E4CE0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E2CD0)
void TRIBE_Screen_Game::M_4E2CD0()
{
    SGPly_4E2CD0* p = (SGPly_4E2CD0*)g_game_6645c4->CurrentPlayer_41F840();
    for (int i = 0; i < 40; i++) {
        if (p->count_24c <= 0)
            return;
        SGSel_4E2CD0* o = p->sel_1a8[i];
        if (o == 0)
            continue;
        if (o->owner_c != p) {
            if (o->owner_c->type_a2 != 2)
                continue;
            if (!o->owner_c->Ally_1C(p->id_9c))
                continue;
            if (!p->Ally_1C(o->owner_c->id_9c))
                continue;
        }
        short t = o->master_8->cls_16;
        if (t == 0x3a || t == 0x2a || t == 1)
            continue;
        game_1200->mgr_68->Select_58E080(o);
        return;
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2D80 — open the 0x44D7E0 dialog unless the game is not over and the
// player may not use it (then post string 0xBFE).
MATCH_FUNC(0x4E2D80)
void TRIBE_Screen_Game::M_4E2D80()
{
    if (over_17a4 == 0 && (g_game_6645c4->CurrentPlayer_41F840()->field_a2 != 0 || f1730 != 0)) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbfe), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        return;
    }
    if (g_game_6645c4->Get9A9_4217B0() == 1)
        g_game_6645c4->Hook_41F730(1, 1);
    new SGDlg_44D7E0(this);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2E60 — same gate, opens the 0x44EE00 dialog.
MATCH_FUNC(0x4E2E60)
void TRIBE_Screen_Game::M_4E2E60()
{
    if (over_17a4 == 0 && (g_game_6645c4->CurrentPlayer_41F840()->field_a2 != 0 || f1730 != 0)) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbfe), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        return;
    }
    if (g_game_6645c4->Get9A9_4217B0() == 1)
        g_game_6645c4->Hook_41F730(1, 1);
    new SGDlg_44EE00(this, 0);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2F40 — like 0x4E29E0: string 0xBE4, command 0x65.
MATCH_FUNC(0x4E2F40)
void TRIBE_Screen_Game::M_4E2F40()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe4), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x65, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E2F90 — open the 0x449290 dialog, then 0x4E63F0(0).
MATCH_FUNC(0x4E2F90)
void TRIBE_Screen_Game::M_4E2F90()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (g_game_6645c4->Get9A9_4217B0() == 1)
            g_game_6645c4->Hook_41F730(1, 1);
        new SGDlg_449290(this);
        M_4E63F0(0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3020)
void TRIBE_Screen_Game::ToggleExplored_4E3020()
{
    if (!g_game_6645c4->Get9AA_4217C0() && g_game_6645c4->Get9AE_421800())
    {
        ((T4E3020App*)g_game_6645c4)->M_421C90(game_1200->data_34->b8ece == 0);
        view_1064->V_20(2);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3070 — like 0x4E29E0: string 0xC00, command 0x6A.
MATCH_FUNC(0x4E3070)
void TRIBE_Screen_Game::M_4E3070()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xc00), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x6a, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E30C0)
void TRIBE_Screen_Game::M_4E30C0()
{
#ifndef MATCHED_NATIVE
    TRIBE_Game* g = g_game_6645c4;
    if (g->field_914 != 0) {
        if (g_75FF48 == 0) {
            g_75FF48 = 1;
            return;
        }
        g->field_914 = 0;
        pnl_11ac->V_14(0);
        pnl_106c->V_14(1);
    } else {
        g_75FF48 = 0;
        g->field_914 = 1;
        pnl_11ac->V_14(1);
        pnl_106c->V_14(0);
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3140 — step the game speed up (faster != 0: 1.0 -> 1.5 -> 2.0) or down
// (16 -> 8, 8 -> 4, 4 -> 2, 2 -> 1.5, 1.5 -> 1.0), at most once a second
// unless 0x4217B0; announce it (string 0xBF3) when 0x4217C0 and apply it.
MATCH_FUNC(0x4E3140)
void TRIBE_Screen_Game::StepSpeed_4E3140(int faster)
{
#ifndef MATCHED_NATIVE
    float speed;
    char buf[0x100];
    if (g_game_6645c4->GetC9_421D50())
        return;
    unsigned now = timeGetTime();
    if (now - time_17b0 < 1000 && g_game_6645c4->Get9A9_4217B0() == 0)
        return;
    time_17b0 = now;
    if (g_game_6645c4->gameMode_1D8 == 5)
        return;
    speed = game_1200->speed_24;
    if (faster) {
        if (speed == 1.0f) speed = 1.5f;
        else if (speed == 1.5f) speed = 2.0f;
        else return;
    } else {
        if (speed == 16.0f) speed = 8.0f;
        else if (speed == 8.0f) speed = 4.0f;
        else if (speed == 4.0f) speed = 2.0f;
        else if (speed == 2.0f) speed = 1.5f;
        else if (speed == 1.5f) speed = 1.0f;
        else return;
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        sub_5FCE14(buf, GetString_4A2180(0xbf3));
        g_comm_handler_664520->ChatToAll_42A6A0(buf);
    }
    game_1200->mgr_68->SetSpeed_58DF50(speed);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E32D0 — current player 0x4AD970(-1), then refresh (0x4E4CE0).
MATCH_FUNC(0x4E32D0)
void TRIBE_Screen_Game::M_4E32D0()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->Select_4AD970(-1);
        M_4E4CE0();
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3310 — id 0: 0x4E3F10; else current player 0x4AD970(id) + refresh.
MATCH_FUNC(0x4E3310)
void TRIBE_Screen_Game::M_4E3310(int id)
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (id == 0) {
            M_4E3F10();
            return;
        }
        ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->Select_4AD970(id);
        M_4E4CE0();
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3360 — like 0x4E29E0: string 0xBFF, command 0x6B.
MATCH_FUNC(0x4E3360)
void TRIBE_Screen_Game::M_4E3360()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbff), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x6b, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E33B0 — like 0x4E29E0: string 0xBE3, command 0x66.
MATCH_FUNC(0x4E33B0)
void TRIBE_Screen_Game::M_4E33B0()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe3), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x66, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3400 — hand the current player's +0x1A4 object to the world's +0x68
// manager (0x58E990).
MATCH_FUNC(0x4E3400)
void TRIBE_Screen_Game::M_4E3400()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        SGGame* w = (SGGame*)g_game_6645c4->world_41C;
        w->mgr_68->M_58E990(g_game_6645c4->CurrentPlayer_41F840()->field_1a4);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3440)
void TRIBE_Screen_Game::M_4E3440()
{
    if (!g_game_6645c4->Hook_41F660(0))
        ((T4E3440Player*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F0A0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3470 — like 0x4E29E0: string 0xBEC, command 0x68.
MATCH_FUNC(0x4E3470)
void TRIBE_Screen_Game::M_4E3470()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbec), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x68, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E34C0 — show/hide the map (+0x214 of the world): retitle the +0x10C0
// button (strings 0x1014/0x1015, help 0x1334/0x1335), store the map mode
// (+0x82C, +0x1734 = 2 -> 1, 3 -> 2, else 0) and apply it, toggle the 15
// unit-count rows, refresh.
MATCH_FUNC(0x4E34C0)
void TRIBE_Screen_Game::Map_4E34C0(int show, int mode)
{
    if (show != (unsigned char)game_1200->f214) {
        if (show == 0) {
            SetButton_4DFDB0(btn_1074[19], 0, 0x18, 0, g_game_6645c4->GetStringStatic_020(0x1014), 0);
            btn_1074[19]->SetHelp_4A21B0(0x1334, -1);
        } else {
            SetButton_4DFDB0(btn_1074[19], 0, 0x18, 0, g_game_6645c4->GetStringStatic_020(0x1015), 0);
            btn_1074[19]->SetHelp_4A21B0(0x1335, -1);
        }
        ResetTooltip_4E00D0();
    }
    game_1200->f214 = (char)show;
    mode_82c = mode;
    switch (mode) {
    case 2: mapmode_1734 = 1; break;
    case 3: mapmode_1734 = 2; break;
    default: mapmode_1734 = 0; break;
    }
    SetMapMode_4E3620(mapmode_1734);
    for (int i = 0; i < 15; i++) {
        if (rows_11b0[i] != 0)
            rows_11b0[i]->V_14(show);
    }
    if (show)
        RedrawMapOverlay_4E1800();
    view_1064->V_20(1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E35D0 — like 0x4E29E0: string 0xC02, command 0x6C.
MATCH_FUNC(0x4E35D0)
void TRIBE_Screen_Game::M_4E35D0()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xc02), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x6c, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3620 — set the map panel's mode (0x5C47C0) and redraw it.
MATCH_FUNC(0x4E3620)
void TRIBE_Screen_Game::SetMapMode_4E3620(int mode)
{
    map_1068->SetInt_5C47C0(mode);
    map_1068->V_20(2);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3650)
void TRIBE_Screen_Game::M_4E3650(int a, int b)
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (b)
            ((SGPly_4E3650*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
        if (a == 0)
            a = 10;
        ((SGPly_4E3650*)g_game_6645c4->CurrentPlayer_41F840())->SelectGroupId_4ADAD0(a);
        view_1064->V_20(1);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E36B0)
void TRIBE_Screen_Game::M_4E36B0()
{
    if (g_game_6645c4->gameMode_1D8 == 6)
        game_1200->mgr_68->Poll_43A720();
    if (g_game_6645c4->Get9A9_4217B0() == 1)
        g_game_6645c4->Hook_41F730(1, 1);
    new SGDlg_44BD30(this);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3740 — +0x17C4 == 3: 0x4E68A0, == 4: 0x4E6680.
MATCH_FUNC(0x4E3740)
void TRIBE_Screen_Game::M_4E3740()
{
    if (f17c4 == 3) {
        M_4E68A0();
        return;
    }
    if (f17c4 == 4)
        M_4E6680();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3760)
void TRIBE_Screen_Game::M_4E3760()
{
    void* obj;
    short s;
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (((SGPly_4E3760*)g_game_6645c4->CurrentPlayer_41F840())->V_A8(&obj, &s, -1, -1, -1, -1, 0, 0)) {
            pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe0), 0xf3, 0, 0, 0, 0, -1, 0, -1);
            g_game_6645c4->slot_004(4, 0);
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E37F0 — like 0x4E29E0: string 0xC01, command 0x6D; then view 0x5C53B0.
MATCH_FUNC(0x4E37F0)
void TRIBE_Screen_Game::M_4E37F0()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xc01), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x6d, 0);
        view_1064->Reset_5C53B0();
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3850 — pause toggle (at most once a second unless 0x4217B0; string
// 0xBF4 when 0x4217C0), then flash the pause button: +0x10F8 when the comm
// object is paused (0x42D210), else by the player-settings +0x53C state
// (0: +0x1100, 1: +0x1104, else +0x10FC).
MATCH_FUNC(0x4E3850)
void TRIBE_Screen_Game::TogglePause_4E3850()
{
#ifndef MATCHED_NATIVE
    char buf[0x100];
    unsigned now = timeGetTime();
    if (now - time_17b4 >= 1000 || g_game_6645c4->Get9A9_4217B0() != 0) {
        time_17b4 = now;
        if (g_game_6645c4->gameMode_1D8 != 5) {
            if (g_game_6645c4->Get9AA_4217C0()) {
                sub_5FCE14(buf, GetString_4A2180(0xbf4));
                g_comm_handler_664520->ChatToAll_42A6A0(buf);
            }
            g_game_6645c4->M_41F710();
        }
    }
    if (pnl_10f8->active_6c != 0) {
        if (g_comm_handler_664520->IsPaused_42D210()) {
            ((SGPnl*)pnl_10f8)->SelectRadio_4AF870();
            return;
        }
        int v = g_comm_handler_664520->cmdLog_1610->field_53c;
        if (v == 0) {
            ((SGPnl*)pnl_1100)->SelectRadio_4AF870();
            return;
        }
        if (v == 1) {
            ((SGPnl*)pnl_1104)->SelectRadio_4AF870();
            return;
        }
        ((SGPnl*)pnl_10fc)->SelectRadio_4AF870();
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3960)
void TRIBE_Screen_Game::M_4E3960(int a)
{
    if (g_game_6645c4->Get9AE_421800()) {
        ((SGPly_4E3650*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
        view_1064->V_20(1);
        if (g_game_6645c4->field_1DC == 6 && g_game_6645c4->field_1E0 == 1)
            g_game_6645c4->slot_004(0, 0);
        g_game_6645c4->SelectPlayer_014(a);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E39D0)
void TRIBE_Screen_Game::M_4E39D0(int id)
{
#ifndef MATCHED_NATIVE
    short need;
    char buf[0x200];
    if (g_game_6645c4->Hook_41F660(0) != 0)
        return;
    if (pnl_1070->Get_5A7940() == 3)
        pnl_1070->SetMode_5A7920(1);
    if (((SGPly_4E39D0*)g_game_6645c4->CurrentPlayer_41F840())->M_59FA60(id, &need, 0, 0) == 0) {
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        g_game_6645c4->GetMessageText_028(0x67, 1, need, (int)buf, 0x200);
        pnl_1164->M_4B6C60(1, buf, 0x24, 0, 0, 0, 0, -1, 0, -1);
        return;
    }
    ((SGPly_4E39D0*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59EF10(id);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3AB0)
void TRIBE_Screen_Game::M_4E3AB0(int idx)
{
#ifndef MATCHED_NATIVE
    int id;
    SGObj_4E3AB0* obj;
    if (g_game_6645c4->Hook_41F660(0) != 0)
        return;
    switch (idx) {
    case 0: id = 0x6d; break;
    case 1: id = 0xc; break;
    case 2: id = 0x2d; break;
    case 3: id = 0x54; break;
    case 4: id = 0x31; break;
    case 5: id = 0x65; break;
    case 6: id = 0x68; break;
    case 7: id = 0x6e; break;
    case 8: id = 0x52; break;
    case 9: id = 0x67; break;
    case 10: id = 0x44; break;
    case 11: id = 0xd1; break;
    case 12: id = 0x57; break;
    case 13: id = 0x248; break;
    case 14: id = 0x232; break;
    default: return;
    }
    if (((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4 != 0
        && ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->master_8->id_10 == id)
        obj = ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->NextOfType_59E570(id, ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4);
    else
        obj = ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->NextOfType_59E570(id, 0);
    if (obj == 0) {
        if (id != 0x6d)
            return;
        if (((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4 != 0
            && ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->master_8->id_10 == 0x1bc)
            obj = ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->NextOfType_59E570(0x1bc, ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4);
        else
            obj = ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->NextOfType_59E570(0x1bc, 0);
        if (obj == 0)
            return;
    }
    ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
    ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->SelectGroup_4AD5A0(obj, 1);
    ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(obj->x_38, obj->y_3c, 0);
    ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10((unsigned short)(long)obj->x_38,
                                                      (unsigned short)(long)obj->y_3c);
    view_1064->V_20(1);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E3CD0)
void TRIBE_Screen_Game::M_4E3CD0()
{
    if (!g_game_6645c4->Hook_41F660(0))
        ((T4E3CD0Player*)g_game_6645c4->CurrentPlayer_41F840())->V_C4();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// `need` block-scoped inside `if (n > 0)`: its slot then starts at the first
// call, so the first (float)n temp packs on top of it like the original.
MATCH_FUNC(0x4E3D00)
void TRIBE_Screen_Game::M_4E3D00(int id, short n)
{
#ifndef MATCHED_NATIVE
    char buf[0x200];
    if (g_game_6645c4->Hook_41F660(0) != 0)
        return;
    if (pnl_1070->Get_5A7940() == 3)
        pnl_1070->SetMode_5A7920(1);
    SGObj_4E3D00* obj = (SGObj_4E3D00*)player_1214;
    if (obj == 0 || obj->master_8->type != 0x50)
        return;
    short q = obj->queue_1e4;
    if (q >= 15) {
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        g_game_6645c4->GetString_41C920(0xc10, buf, 0x200);
        SetStatusText_4DF960(1, buf, 0x24, 0);
        return;
    }
    if (q + n > 15)
        n = 15 - q;
    if (n > 0) {
        short need;
        if (!((SGPly_4E3D00*)g_game_6645c4->CurrentPlayer_41F840())->CanAfford_59F7F0(id, &need, (float)n, 1, 0, 0)) {
        int ok = 0;
        while (n > 1) {
            n--;
            if (((SGPly_4E3D00*)g_game_6645c4->CurrentPlayer_41F840())->CanAfford_59F7F0(id, &need, (float)n, 1, 0, 0) == 1) {
                ok = 1;
                break;
            }
        }
        if (need == 0xbbd || need == 0xbe6)
            g_game_6645c4->PlaySound_4222C0(0x24, 0, 0);
        else
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        g_game_6645c4->GetMessageText_028(0x67, 1, need, (int)buf, 0x200);
        pnl_1164->M_4B6C60(1, buf, 0x24, 0, 0, 0, 0, -1, 0, -1);
        if (!ok)
            return;
        }
    }
    TRIBE_Game* g = g_game_6645c4;
    g->field_424 = (short)id;
    g->field_428 = 0;
    g->field_426 = 0;
    game_1200->mgr_68->M_58E590((void*)player_1214, id, n);
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3F10 — player 0x4ADF60, refresh view and panels (0x4E4CE0).
MATCH_FUNC(0x4E3F10)
void TRIBE_Screen_Game::M_4E3F10()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        ((SGPly_4E3650*)g_game_6645c4->CurrentPlayer_41F840())->ClearSelGroup_4ADF60();
        view_1064->V_20(1);
        M_4E4CE0();
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E3F50 — set the current player's mode (slot +0xE0) and light the
// matching one of the four mode buttons (btn_1074[5..8]).
MATCH_FUNC(0x4E3F50)
void TRIBE_Screen_Game::SetMode_4E3F50(char mode)
{
    if (g_game_6645c4->Hook_41F660(0))
        return;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->V_E0(mode);
    ((SGPnl*)btn_1074[5])->V_F4(0);
    ((SGPnl*)btn_1074[6])->V_F4(0);
    ((SGPnl*)btn_1074[7])->V_F4(0);
    ((SGPnl*)btn_1074[8])->V_F4(0);
    if (mode == 0)
        ((SGPnl*)btn_1074[5])->V_F4(1);
    else if (mode == 1)
        ((SGPnl*)btn_1074[6])->V_F4(1);
    else if (mode == 2)
        ((SGPnl*)btn_1074[7])->V_F4(1);
    else if (mode == 3)
        ((SGPnl*)btn_1074[8])->V_F4(1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E4030 — like 0x4E29E0: string 0xBED, command 0x69.
MATCH_FUNC(0x4E4030)
void TRIBE_Screen_Game::M_4E4030()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbed), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x69, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E4080 — player 0x4AD800 + 0x4ADF40, refresh.
MATCH_FUNC(0x4E4080)
void TRIBE_Screen_Game::M_4E4080()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        ((SGPly_4E3650*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
        ((SGPly_4E3650*)g_game_6645c4->CurrentPlayer_41F840())->Reset_4ADF40();
        view_1064->V_20(1);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E40D0 — centre the view on the player's +0x1A4 object.
MATCH_FUNC(0x4E40D0)
void TRIBE_Screen_Game::CenterOnSelected_4E40D0()
{
#ifndef MATCHED_NATIVE
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        SGObj_4E3AB0* obj = ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4;
        if (obj != 0) {
            ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(obj->x_38, obj->y_3c, 0);
            ((SGPly_4E3AB0*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10((unsigned short)(long)obj->x_38,
                                                              (unsigned short)(long)obj->y_3c);
        }
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E4140 — toggle the all-visible view (world +0x8ECD) when allowed and
// redraw the view and the map.
MATCH_FUNC(0x4E4140)
void TRIBE_Screen_Game::ToggleAllVisible_4E4140()
{
    if (!g_game_6645c4->Get9AA_4217C0() && g_game_6645c4->Get9AE_421800())
    {
        ((T4E3020App*)g_game_6645c4)->M_421C70(game_1200->data_34->b8ecd == 0);
        view_1064->V_20(2);
        map_1068->V_20(2);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E41A0 — like 0x4E3760: string 0xBE1, command 5.
MATCH_FUNC(0x4E41A0)
void TRIBE_Screen_Game::M_4E41A0()
{
    void* obj;
    short s;
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (((SGPly_4E3760*)g_game_6645c4->CurrentPlayer_41F840())->V_A8(&obj, &s, -1, -1, -1, -1, 0, 0)) {
            pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe1), 0xf3, 0, 0, 0, 0, -1, 0, -1);
            g_game_6645c4->slot_004(5, 0);
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E4230 — like 0x4E4030: string 0xBE5, command 0x64.
MATCH_FUNC(0x4E4230)
void TRIBE_Screen_Game::M_4E4230()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe5), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x64, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E4280)
void TRIBE_Screen_Game::M_4E4280(int a)
{
    if (g_game_6645c4->Hook_41F660(0) == 0)
        ((SGPly_4E4280*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59EF90(a);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E42B0 — unless (not over, player +0xA2 set or +0x1730 set): string
// 0xC19, command 0x88.
MATCH_FUNC(0x4E42B0)
void TRIBE_Screen_Game::M_4E42B0()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (over_17a4 == 0) {
            if (g_game_6645c4->CurrentPlayer_41F840()->field_a2)
                return;
            if (f1730)
                return;
        }
        pnl_1164->M_4B6C60(1, GetString_4A2180(0xc19), 0xf3, 0, 0, 0, 0, -1, 0, -1);
        g_game_6645c4->slot_004(0x88, 0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E4330 — with a player +0x1A4 selection: string 0xBE2, command 0x6E.
MATCH_FUNC(0x4E4330)
void TRIBE_Screen_Game::M_4E4330()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            pnl_1164->M_4B6C60(1, GetString_4A2180(0xbe2), 0xf3, 0, 0, 0, 0, -1, 0, -1);
            g_game_6645c4->slot_004(0x6e, 0);
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E43A0)
void TRIBE_Screen_Game::M_4E43A0()
{
#ifndef MATCHED_NATIVE
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            view_1064->FreeAnims_5DB200();
            view_1064->V_20(1);
            int t = (unsigned char)((SGPly_4E43A0*)g_game_6645c4->CurrentPlayer_41F840())->CommonClass_4ADCB0();
            if (t == 10 || t == 2) {
                SGSelObj* s = (SGSelObj*)player_1214;
                if (s->f1fc && s->f20c != -1) {
                    RGE_Action_Object* h = ((RGE_Game_World*)game_1200)->GetObject_5EA420(s->f20c);
                    if (h)
                        ((SGView_4E43A0*)view_1064)->Flash_5D3AA0(h->id_04, 0x5dc, 2, 2);
                }
            }
            pnl_1164->M_4B6C60(1, GetString_4A2180(0xc0c), 0xf3, 0, 0, 0, 0, -1, 0, -1);
            g_game_6645c4->slot_004(0x6f, 0);
        }
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E4490)
void TRIBE_Screen_Game::M_4E4490()
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            ((SGView_4E43A0*)view_1064)->Flash_5D3AA0(((SGPly_4E4490*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->id_4, 0x5dc, 2, 2);
            ((SGMgr_4E4490*)game_1200->mgr_68)->Send121_58E8B0(((SGPly_4E4490*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->id_4);
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E4510)
int TRIBE_Screen_Game::M_4E4510()
{
    T4E4510Player* p = (T4E4510Player*)g_game_6645c4->CurrentPlayer_41F840();
    int i = 0;
    int n = 0;
    while (1)
    {
        if (n >= p->count_24c)
            break;
        T4E4510Obj* o = p->obj_1a8[i];
        if (o)
        {
            unsigned char t = o->master_8->type_04;
            if (t >= 0x28 && t <= 0x50 && !o->V_164())
                return 1;
            n++;
        }
        if (++i >= 40)
            break;
    }
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E4570)
void TRIBE_Screen_Game::M_4E4570()
{
    if (sound_17ac)
    {
        delete sound_17ac;
        sound_17ac = 0;
    }
    this->M_4A2280();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E45B0)
void TRIBE_Screen_Game::AllOk_4E45B0()
{
    this->AllOk_4A22A0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E45C0 - show/hide the game-screen side panels and lay them out for the
// screen width (1280 / 1024 / other), then refresh their state from the
// current player (+0x1610 of the world) and the game object (+0x1200).
MATCH_FUNC(0x4E45C0)
void TRIBE_Screen_Game::Layout_4E45C0(int show, int width, int height)
{
#ifndef MATCHED_NATIVE
    pnl_1118->V_14(show);
    pnl_111c->V_14(show);
    pnl_1120->V_14(show);
    ((SGPnl*)pnl_1124)->V_14(show);
    pnl_10ec->V_14(show);
    ((SGPnl*)pnl_10f0)->V_14(show);
    ((SGPnl*)pnl_10f4)->V_14(show);
    ((SGPnl*)pnl_10f8)->V_14(show);
    ((SGPnl*)pnl_10e8)->V_14(show);
    ((SGPnl*)pnl_10fc)->V_14(show);
    ((SGPnl*)pnl_1100)->V_14(show);
    ((SGPnl*)pnl_1104)->V_14(show);
    if (!show)
        return;
    pnl_1118->M_4A1E50(1, 0);
    pnl_111c->M_4A1E50(1, 0);
    pnl_1120->M_4A1E50(1, 0);
    ((SGPnl*)pnl_1124)->M_4A1E50(1, 0);
    pnl_10ec->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10f0)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10f4)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10f8)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10e8)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_10fc)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_1100)->M_4A1E50(1, 0);
    ((SGPnl*)pnl_1104)->M_4A1E50(1, 0);
    if (width == 0x500) {
        pnl_1124->slot_007(0x53, 0x354, 0xb7, 0x14);
        pnl_1118->V_1C(0x74, 0x375, 0x64, 0x14);
        pnl_111c->V_1C(0x74, 0x389, 0x64, 0x14);
        pnl_1120->V_1C(0x74, 0x39d, 0x64, 0x14);
        pnl_10ec->V_1C(0x53, 0x375, 0x19, 0x14);
        pnl_10f0->slot_007(0x53, 0x389, 0x19, 0x14);
        pnl_10f4->slot_007(0x53, 0x39d, 0x19, 0x14);
        pnl_10e8->slot_007(0x53, 0x3c4, 0x1e, 0x1e);
        pnl_10f8->slot_007(0x7f, 0x3c4, 0x1e, 0x1e);
        pnl_1100->slot_007(0xae, 0x3c4, 0x1e, 0x1e);
        pnl_1104->slot_007(0xcd, 0x3c4, 0x1e, 0x1e);
        pnl_10fc->slot_007(0xec, 0x3c4, 0x1e, 0x1e);
    } else if (width == 0x400) {
        pnl_1124->slot_007(0x2f, 0x270, 0xb7, 0x14);
        pnl_1118->V_1C(0x53, 0x28a, 0x64, 0x14);
        pnl_111c->V_1C(0x53, 0x29e, 0x64, 0x14);
        pnl_1120->V_1C(0x53, 0x2b2, 0x64, 0x14);
        pnl_10ec->V_1C(0x2f, 0x28a, 0x19, 0x14);
        pnl_10f0->slot_007(0x2f, 0x29e, 0x19, 0x14);
        pnl_10f4->slot_007(0x2f, 0x2b2, 0x19, 0x14);
        pnl_10e8->slot_007(0x2f, 0x2ca, 0x1e, 0x1e);
        pnl_10f8->slot_007(0x5b, 0x2ca, 0x1e, 0x1e);
        pnl_1100->slot_007(0x8a, 0x2ca, 0x1e, 0x1e);
        pnl_1104->slot_007(0xa9, 0x2ca, 0x1e, 0x1e);
        pnl_10fc->slot_007(0xc8, 0x2ca, 0x1e, 0x1e);
    } else {
        pnl_1124->slot_007(0xf, 0x1d2, 0xb7, 0x14);
        pnl_1118->V_1C(0x32, 0x1ea, 0x64, 0x14);
        pnl_111c->V_1C(0x32, 0x1fe, 0x64, 0x14);
        pnl_1120->V_1C(0x32, 0x212, 0x64, 0x14);
        pnl_10ec->V_1C(0xf, 0x1ea, 0x19, 0x14);
        pnl_10f0->slot_007(0xf, 0x1fe, 0x19, 0x14);
        pnl_10f4->slot_007(0xf, 0x212, 0x19, 0x14);
        pnl_10e8->slot_007(0xf, 0x22c, 0x1e, 0x1e);
        pnl_10f8->slot_007(0x3b, 0x22c, 0x1e, 0x1e);
        pnl_1100->slot_007(0x6a, 0x22c, 0x1e, 0x1e);
        pnl_1104->slot_007(0x89, 0x22c, 0x1e, 0x1e);
        pnl_10fc->slot_007(0xa8, 0x22c, 0x1e, 0x1e);
    }
    ((SGPnl*)pnl_10f0)->V_F4(g_comm_handler_664520->cmdLog_1610->field_530);
    int a = 0;
    int b = 0;
    if (((SGPnl*)pnl_10f0)->M_4AF9F0() == 0) {
        if (game_1200 && game_1200->data_34) {
            a = 0;
            b = 1;
        }
    } else if (game_1200 && game_1200->data_34) {
        if (g_comm_handler_664520->cmdLog_1610->field_540 == 0) { a = 1; b = 0; }
        if (g_comm_handler_664520->cmdLog_1610->field_540 == 1) { a = 0; b = 0; }
        if (g_comm_handler_664520->cmdLog_1610->field_540 == 2) { a = 1; b = 1; }
        if (g_comm_handler_664520->cmdLog_1610->field_540 == 3) { a = 0; b = 1; }
    }
    int x = game_1200->data_34->b8ece;
    int y = game_1200->data_34->b8ecd;
    int f1 = 0;
    int f2 = 0;
    if (x != a) {
        f1 = 1;
        ToggleExplored_4E3020();
    }
    if (game_1200->data_34->b8ecd != b) {
        f2 = 1;
        ToggleAllVisible_4E4140();
    }
    if ((f1 && x == game_1200->data_34->b8ece) || (f2 && y == game_1200->data_34->b8ecd)) {
        ((SGPnl*)pnl_10f0)->V_F4(((SGPnl*)pnl_10f0)->M_4AF9F0() == 0);
    } else {
        TCommandLog* p = g_comm_handler_664520->cmdLog_1610;
        int v = ((SGPnl*)pnl_10f0)->M_4AF9F0();
        if (v) {
            if (p->field_540 != 3)
                p->field_530 = v;
        } else
            p->field_530 = 0;
    }
    ((SGPnl*)pnl_1124)->Clear_4B2AD0();
    for (int i = 1; i < game_1200->count_48; i++) {
        SGObj* o = game_1200->objs_4c[i];
        if (o)
            ((SGPnl*)pnl_1124)->AddText_4B2910(o->f98, i);
    }
    ((SGPnl*)pnl_1124)->M_4B28B0(g_comm_handler_664520->cmdLog_1610->field_534);
    ((SGPnl*)pnl_10f4)->V_F4(g_comm_handler_664520->cmdLog_1610->field_52c);
    pnl_10ec->V_F4(g_comm_handler_664520->cmdLog_1610->field_528);
    int s = g_comm_handler_664520->cmdLog_1610->field_53c;
    if (s == 0)
        ((SGPnl*)pnl_1100)->SelectRadio_4AF870();
    else if (s == 1)
        ((SGPnl*)pnl_1104)->SelectRadio_4AF870();
    else
        ((SGPnl*)pnl_10fc)->SelectRadio_4AF870();
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// WIP: 324 instructions differ (was 333; permute: ++i, duplicated merged case 0/1/2 body, decl reorder has36/has33 ok33/ok36, pads; rejected candidate 320 with break->return skipping remaining function, restored break; cleaned tmp1/pads and case formatting). Left: register/scheduling differences.
// big-WIP 2026-12-17 (no change, 324): the original stores the four btn_1074[3]
// hotkey fields through one eax load (a pointer local, like 0x4D70C0's buttons), but
// `TRIBE_Panel_Button* b = btn_1074[3];` makes VC6 move the zero register to ebx (346).
// 2026-12-18 slot wave 2 (blk 240 -> 175): `TRIBE_Panel_Button* b = btn_1074[3]` for
// the four hotkey stores now helps (with i = 0 moved after the 0x4E4510
// button; either alone: 261 / 233), plus a guarded do/while for the first
// group loop (the original's latch reloads val_24c each turn). Left: the
// frame is still one dword larger: `i` is spilled ([esp+0x28]) where the
// original keeps it in edi (and uses that edi as the zero for the pushes of
// the 0x4E4510/0x52C040/0x134D buttons; ralog: our const #0 web takes edi,
// i stays in memory). Tried: i = 0 at five positions, block-scoped i, i
// reused by every later loop (16 combos), while/latch/goto loop shapes, a
// grp_1a8[i] pointer local: frame unchanged. The 12 short locals of
// 0x59E300/V_36C pack into other slots than the original's (v10/v12 at 0,
// v1a at 0xA, v22 at 0x12, v2c/v2e at 0x1C).
// logic-check 2026-12-16: imms 0x478 vs 0x47c = codegen: frame size; calls 99/100 = codegen: the byte switch (ours: jump table) keeps a separate case-3 `[esi+0x108C]->vcall +0xF4(1)` copy, the original's compare chain loads ecx and jumps into the shared call
// wave 6 2026-12-21 (blk 175 -> 164): the two `switch (cur)` button selections are compare chains
// in the original (`test al,al; cmp al,1; ..` on the byte, no jump table: jtcmp showed two tables
// too many): `if (cur == 0 || cur == 1 || cur == 2) .. else if (cur == 3) ..` and a 4-arm else-if
// chain. The frame is now the original's 0x478; left: the #0 constant web starts at the entry and
// takes ebx for the whole function (original: ebx = 1, edi = 0 from the 0x4E4510 test on).
WIP_FUNC(0x4E4CE0)
void TRIBE_Screen_Game::M_4E4CE0()
{
#ifndef MATCHED_NATIVE
    char text2[0x200];
    char text[0x200];
    SRec1224 rec;
    SGPlayer* player = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    ResetButtons_4DF9A0();
    if (!player || !player_1214) {
        f17c4 = 0;
        goto done;
    }
    if (g_comm_handler_664520 && g_comm_handler_664520->cmdLog_1610->playing_4 > 0)
        return;
    f17c4 = 1;
    if (g_game_6645c4->gameMode_1D8 == 5)
        goto done;
    if (g_game_6645c4->field_1DC) {
        Button_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
        ShowButtons_4DFA20();
        return;
    }
    unsigned char kind;
    kind = player->CommonClass_4ADCB0();
    if (((SGSelObj*)player_1214)->owner_c != player) {
        if (kind != 10 && kind != 2)
            goto done;
        if (((SGSelObj*)player_1214)->master_8->b200 && ((SGSelObj*)player_1214)->V_218() > 0
            && ((SGSelObj*)player_1214)->list_24) {
            for (int j = 0; j < ((SGSelObj*)player_1214)->list_24->count; j++) {
                if (((SGSelObj*)player_1214)->list_24->items[j]->owner_c == player) {
                    Button_4DFF50(f101c, 9, 2, 0x4d, player->f9c, 0xa036, -1, 0, 0, 0, 0, 0);
                    break;
                }
            }
        }
        if (((SGSelObj*)player_1214)->master_8->id_16 != 0x27
            || ((SGPlayer*)((SGSelObj*)player_1214)->owner_c)->f9c != player->f9c)
            goto done;
        if (((SGSelObj*)player_1214)->V_2D8() == 0) {
            Button_4DFF50(f101c, 0, 0x2f, 0x9d, 0, 0xa090, -1, 0, 0, 0, 0, 0);
            ShowButtons_4DFA20();
            return;
        }
        Button_4DFF50(f101c, 0, 0x30, 0x9e, 0, 0xa091, -1, 0, 0, 0, 0, 0);
        ShowButtons_4DFA20();
        return;
    }
    int nb;
    nb = 0;
    switch (kind) {
    case 2:
    case 10:
        M_4E6C30();
        return;
    case 6:
        if (((SGSelObj*)player_1214)->master_8->id_16 != 0x35) {
            if (player->attr_a8->f10c > 0.0f)
                Button_4DFF50(f101c, nb++, 0xe, 0x1d, 0, 0x133d, -1, 0, 0, 0, 0, 0);
            Button_4DFF50(f101c, nb++, 0xf, 0x1c, 0, 0x133c, -1, 0, 0, 0, 0, 0);
        }
        break;
    case 8:
        if (((SGSelObj*)player_1214)->master_8->id_16 == 0x2b)
            Button_4DFF50(f101c, nb++, 0x10, 0x9f, 0, 0xa092, -1, 0, 0, 0, 0, 0);
        break;
    }
    int i;
    if (M_4E4510())
        Button_4DFF50(f101c, 9, 3, 5, 0, 0x1329, -1, 0, 0, 0, 0, 0);
    i = 0;
    if (((SGSelObj*)player_1214)->M_52C040())
        Button_4DFF50(f101c, 0xe, 0x27, 0x3b, 0, 0xa02e, -1, 0, 0, 0, 0, 0);
    if (f1814 && kind != 1) {
        Button_4DFF50(f101c, 3, 0x3b, 0x31, 0, 0x134d, -1, 0, 0, 0, 0, 0);
        TRIBE_Panel_Button* b = btn_1074[3];
        b->hotkey_2a8 = 0;
        b->hotkeyShift_2ac = 0;
        b->hotkeyCtrl_2b0 = 0;
        b->hotkeyAlt_2b4 = 0;
    }
        if (i < player->val_24c) {
            do {
                if (player->grp_1a8[i]) {
                    switch (player->grp_1a8[i]->master_8->id_16) {
                    case 0: case 4: case 6: case 12: case 18: case 36: case 43: case 44: case 45:
                    case 46: case 47: case 50: case 56: case 57: case 59:
                        if (player->grp_1a8[i]->master_8->id_10 != 0x2bc) {
                            Button_4DFF50(f104c, 4, 0xe, 0x7b, 0, 0xa06c, -1, 0, 0, 0, 0, 0);
                            goto built;
                        }
                    }
                }
            } while (++i < player->val_24c);
        }
built:
    int f3;
    f3 = 0;
    int f9;
    f9 = player->M_4ADC10(9);
    int f7;
    f7 = player->M_4ADC10(7);
    int f16;
    f16 = player->HasId16_4ADBC0(0x16);
    int f11;
    f11 = player->HasId_4ADB70(0x11);
    if (((SGSelObj*)player_1214)->M_52C040() == 0) {
        f3 = player->M_4ADC10(3);
        if (f3) {
            Button_4DFF50(f101c, 0, 0x1e, 0x74, 0, 0xa065, -1, 0, 0, 0, 0, 0);
            if (!(player->attr_a8->f148 > 0.0f))
                Button_4DFF50(f101c, 1, 0x1f, 0x73, 0, 0xa066, -1, 0, 0, 0, 0, 0);
            Button_4DFF50(f101c, 2, 0x1c, 0x1f, 0, 0x133f, -1, 0, 0, 0, 0, 0);
        post:
            if (f9)
                goto done;
            if (!f3 && f7) {
                for (int j = 0; j < player->val_24c; j++) {
                    SGSelObj* o = player->grp_1a8[j];
                    if (o && o->master_8->type_97 == 7 && o->V_218() > 0) {
                        Button_4DFF50(f101c, nb, 0x11, 7, 0, 0x132b, -1, 0, 0, 0, 0, 0);
                        ShowButtons_4DFA20();
                        return;
                    }
                }
            }
        } else {
            if (f9) {
                SEntry68A0* p = ((SEntry68A0**)player->objs_74)[0xc7];
                if (p && p->b5a) {
                    short v12, v10, v2c, v2e, v1a, v22;
                    player->GetCost_59E300(p->id_10, 0, &v12, &v10, &v2c, &v2e, &v1a, &v22, 1.0f);
                    rec.idx_4 = p->id_10;
                    rec.f8 = v12;
                    rec.fc = v10;
                    rec.f10 = v2c;
                    rec.f14 = v2e;
                    rec.f18 = v1a;
                    rec.f1c = v22;
                    rec.f0 = 0;
                    rec.f6 = -1;
                    rec.f20 = -1;
                    rec.f24 = -1;
                    g_game_6645c4->GetString_41C920(p->f_c, text, 0x200);
                    M_4DFA70(text2, &rec, 0x13, p->f_e);
                    Button_4DFF50(f101c, nb++, 0x21, 0x13, p->id_10, p->f_e + 20000, 0, p->f_ac, 0,
                                  text, text2, 0);
                }
            }
            if (!f3 && f9) {
                ShowButtons_4DFA20();
                return;
            }
            goto post;
        }
    }
    if (player->M_4ADC10(4)) {
        int has33 = 0;
        int has36 = 0;
        int ok33 = 0;
        int ok36 = 0;
        int special = 0;
        int allMil = 1;
        int king = ((SGSelObj*)player_1214)->master_8->id_10 == 0x1b2;
        for (int n = 0; n < player->val_24c; n++) {
            SGSelObj* o = player->grp_1a8[n];
            if (o) {
                short c = o->master_8->id_16;
                if (c == 0x36) {
                    has36 = 1;
                    if (!ok36) {
                        short a1, a2, a3;
                        o->V_36C(&a1, &a2, &a3, 0, 0);
                        if (a1 != 0x7c && a1 != 0x7d)
                            ok36 = 1;
                    }
                } else if (c == 0x33) {
                    has33 = 1;
                    if (!ok33) {
                        short b1, b2, b3;
                        o->V_36C(&b1, &b2, &b3, 0, 0);
                        if (b1 != 0x7c && b1 != 0x7d)
                            ok33 = 1;
                    }
                } else
                    allMil = 0;
                switch (o->master_8->id_10) {
                case 36: case 236: case 280: case 420: case 550: case 588:
                    special = 1;
                }
            }
        }
        if (f1814 && !king) {
            unsigned char cur = 0;
            unsigned char ok = 0;
            int flag = 0;
            if (((SGSelObj*)player_1214)->M_52BDA0()) {
                cur = 0xff;
                ok = 1;
                for (int k = 0; k < player->val_24c; k++) {
                    SGSelObj* o = player->grp_1a8[k];
                    if (o && o->M_52BDA0() && o->master_8->type_97 == 4) {
                        unsigned char st = o->M_52BDA0()->stance_169;
                        int f = 0;
                        short c = o->master_8->id_16;
                        if (c == 0x36 || c == 0x33)
                            f = 1;
                        if (cur == 0xff) {
                            cur = st;
                            flag = f;
                        } else if (st != cur) {
                            if (flag && st != 3 && cur != 3) {
                                cur = st;
                                flag = 0;
                            } else if (!f || st == 3 || cur == 3) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                }
            }
            if (allMil && (has36 || has33)) {
                Button_4DFF50(f101c, 5, (ok && cur == 0) ? 0x35 : 9, 0x21, 0, 0x1345, -1, 0, 0, 0, 0, 0);
                Button_4DFF50(f101c, 6, (ok && cur == 3) ? 0x36 : 0x32, 0x23, 0, 0x1347, -1, 0, 0, 0, 0, 0);
                for (int m = 0; m < 2; m++) {
                    btn_1074[5 + m]->field_2e4 = 100;
                    btn_1074[5 + m]->SetInt_5AED50(8);
                    btn_1074[5 + m]->bg_shape_2e8 = 0;
                }
                btn_1074[5]->SetShape_4AF4D0(0, f101c, 9);
                btn_1074[5]->SetShape_4AF4D0(1, f101c, 0x35);
                btn_1074[6]->SetShape_4AF4D0(0, f101c, 0x32);
                btn_1074[6]->SetShape_4AF4D0(1, f101c, 0x36);
                if (ok) {
                    if (cur == 0 || cur == 1 || cur == 2) ((SGPnl*)btn_1074[5])->V_F4(1);
                    else if (cur == 3) ((SGPnl*)btn_1074[6])->V_F4(1);
                }
            } else {
                Button_4DFF50(f101c, 5, (ok && cur == 0) ? 0x35 : 9, 0x21, 0, 0x1345, -1, 0, 0, 0, 0, 0);
                Button_4DFF50(f101c, 6, (ok && cur == 1) ? 0x34 : 0xa, 0x22, 0, 0x1346, -1, 0, 0, 0, 0, 0);
                Button_4DFF50(f101c, 7, (ok && cur == 2) ? 0x33 : 0xb, 0x16, 0, 0x133a, -1, 0, 0, 0, 0, 0);
                Button_4DFF50(f101c, 8, (ok && cur == 3) ? 0x36 : 0x32, 0x23, 0, 0x1347, -1, 0, 0, 0, 0, 0);
                for (int m = 0; m < 4; m++) {
                    btn_1074[5 + m]->field_2e4 = 100;
                    btn_1074[5 + m]->SetInt_5AED50(8);
                    btn_1074[5 + m]->bg_shape_2e8 = 0;
                }
                btn_1074[5]->SetShape_4AF4D0(0, f101c, 9);
                btn_1074[5]->SetShape_4AF4D0(1, f101c, 0x35);
                btn_1074[6]->SetShape_4AF4D0(0, f101c, 0xa);
                btn_1074[6]->SetShape_4AF4D0(1, f101c, 0x34);
                btn_1074[7]->SetShape_4AF4D0(0, f101c, 0xb);
                btn_1074[7]->SetShape_4AF4D0(1, f101c, 0x33);
                btn_1074[8]->SetShape_4AF4D0(0, f101c, 0x32);
                btn_1074[8]->SetShape_4AF4D0(1, f101c, 0x36);
                if (ok) {
                    if (cur == 0) ((SGPnl*)btn_1074[5])->V_F4(1);
                    else if (cur == 1) ((SGPnl*)btn_1074[6])->V_F4(1);
                    else if (cur == 2) ((SGPnl*)btn_1074[7])->V_F4(1);
                    else if (cur == 3) ((SGPnl*)btn_1074[8])->V_F4(1);
                }
            }
        }
        if (!f3) {
            if (has36 || has33) {
                if (ok36) {
                    Button_4DFF50(f101c, 2, 0x3c, 0x17, 0, 0x133b, -1, 0, 0, 0, 0, 0);
                    Button_4DFF50(f101c, 1, 0xc, 0x6e, 0, 0xa05f, -1, 0, 0, 0, 0, 0);
                }
                if (ok33)
                    Button_4DFF50(f101c, 0, 0xd, 0x6f, 0, 0xa060, -1, 0, 0, 0, 0, 0);
            } else if (special) {
                Button_4DFF50(f101c, nb, 0x3c, 0x17, 0, 0x133b, -1, 0, 0, 0, 0, 0);
            } else {
                if (!f1814)
                    goto done;
                if (!king) {
                    Button_4DFF50(f101c, 0, 6, 0x26, 0, 0x134a, -1, 0, 0, 0, 0, 0);
                    if (((SGSelObj*)player_1214)->M_52C040() == 0) {
                        Button_4DFF50(f101c, 1, 7, 0x24, 0, 0x1348, -1, 0, 0, 0, 0, 0);
                        Button_4DFF50(f101c, 2, 8, 0x25, 0, 0x1349, -1, 0, 0, 0, 0, 0);
                    }
                }
            }
        }
    } else if (player->M_4ADC10(6) == 0)
        goto done;
    if (f1814 && player->val_24c > 1 && !f16 && !f9 && !f7 && !f11) {
        Button_4DFF50(f101c, 0xa, 0x28, 0x55, 0, 0xa03d, -1, 0, 0, 0, 0, 0);
        Button_4DFF50(f101c, 0xb, 0x2b, 0x54, 0, 0xa03c, -1, 0, 0, 0, 0, 0);
        Button_4DFF50(f101c, 0xc, 0x3f, 0x56, 0, 0xa03e, -1, 0, 0, 0, 0, 0);
        Button_4DFF50(f101c, 0xd, 0x3e, 0x57, 0, 0xa03f, -1, 0, 0, 0, 0, 0);
        btn_1074[10]->SetShape_4AF4D0(0, f101c, 0x28);
        btn_1074[10]->SetShape_4AF4D0(1, f101c, 0x41);
        btn_1074[11]->SetShape_4AF4D0(0, f101c, 0x2b);
        btn_1074[11]->SetShape_4AF4D0(1, f101c, 0x42);
        btn_1074[12]->SetShape_4AF4D0(0, f101c, 0x3f);
        btn_1074[12]->SetShape_4AF4D0(1, f101c, 0x44);
        btn_1074[13]->SetShape_4AF4D0(0, f101c, 0x3e);
        btn_1074[13]->SetShape_4AF4D0(1, f101c, 0x43);
        int form = sub_4654F0((RGE_Static_Object**)player->grp_1a8, player->val_24c);
        if (form == 4) {
            ((SGPnl*)btn_1074[11])->V_F4(1);
            ShowButtons_4DFA20();
            return;
        }
        if (form == 7) {
            ((SGPnl*)btn_1074[12])->V_F4(1);
            ShowButtons_4DFA20();
            return;
        }
        if (form == 8) {
            ((SGPnl*)btn_1074[13])->V_F4(1);
            ShowButtons_4DFA20();
            return;
        }
        ((SGPnl*)btn_1074[10])->V_F4(1);
        ShowButtons_4DFA20();
        return;
    }
done:
    ShowButtons_4DFA20();
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E5E40 — commands 0x4D/0x4E on a selected type-0x50 object with
// slot +0x218 > 0: pick a target and hand it to the object manager 0x58E5E0.
MATCH_FUNC(0x4E5E40)
void TRIBE_Screen_Game::M_4E5E40(int cmd, int arg)
{
    int obj;
    int id;
    if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4 == 0)
        return;
    if (((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->Get_52C6A0() <= 0)
        return;
    if (((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->master_08->type != 0x50)
        return;
    if (g_game_6645c4->Hook_41F660(0) != 0)
        return;
    if (((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->V_A8(&obj, &id, -1, -1, -1, -1, cmd == 0x4d, 0)) {
        switch (cmd) {
        case 0x4d:
            ((SGMgr_4E5E40*)game_1200->mgr_68)->Send111_58E5E0(obj, id, -1.0f, -1.0f, 1, arg);
            break;
        case 0x4e:
            ((SGMgr_4E5E40*)game_1200->mgr_68)->Send111_58E5E0(obj, id, -1.0f, -1.0f, 0, -1);
            break;
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E5F60 — selection slot +0xB8, reselect its +0x78; unless a: select the
// first group table entry with a nonzero +0x37 id, then 0x4E2C00.
// The `s` local for the -1 test makes that load a copy-hint pick, so the
// round-robin gives the +0x78 arg's selection eax like the original.
MATCH_FUNC(0x4E5F60)
void TRIBE_Screen_Game::M_4E5F60(int a)
{
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        int id;
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->Wrap_408660();
            RGE_Static_Object* s = ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4;
            if (s->group_id_78 != -1) {
                int f = ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4->group_id_78;
                ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->V_F8(f);
            }
        }
        id = -1;
        if (a == 0) {
            for (int i = 0; i < ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->ngrp_24c; i++) {
                SGGrp_4E5F60* g = ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->grp_1a8[i];
                if (g && g->id_37 > 0) {
                    id = g->id_37;
                    break;
                }
            }
            ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->Select_4AD970(id);
            MenuKey_4E2C00();
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E6070 — unless vetoed: without a selected unit fall back to 0x4E2C00;
// else set the player's stance (slot +0xF4) and light the matching one of
// the four stance buttons (btn_1074[10..13]).
MATCH_FUNC(0x4E6070)
void TRIBE_Screen_Game::M_4E6070(int mode)
{
    if (g_game_6645c4->Hook_41F660(0))
        return;
    if (!player_1214)
    {
        MenuKey_4E2C00();
        return;
    }
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->V_F4(mode);
    ((SGPnl*)btn_1074[10])->V_F4(0);
    ((SGPnl*)btn_1074[11])->V_F4(0);
    ((SGPnl*)btn_1074[12])->V_F4(0);
    ((SGPnl*)btn_1074[13])->V_F4(0);
    if (mode == 4)
        ((SGPnl*)btn_1074[11])->V_F4(1);
    else if (mode == 7)
        ((SGPnl*)btn_1074[12])->V_F4(1);
    else if (mode == 8)
        ((SGPnl*)btn_1074[13])->V_F4(1);
    else
        ((SGPnl*)btn_1074[10])->V_F4(1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E6160 / 0x4E61F0 — unless vetoed, stop the current player's selected
// object (slot +0xB8) and send its id through player slot +0xFC / +0x100.
// Written with direct casts: an inline player getter changes the register
// choice for the +0xB8 call.
MATCH_FUNC(0x4E6160)
void TRIBE_Screen_Game::M_4E6160(int a1)
{
    if (g_game_6645c4->Hook_41F660(0))
        return;
    if (!((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4)
        return;
    if (((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4->field_78 == -1)
        return;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4->V_B8();
    int id = ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4->field_78;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->V_FC(id, a1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E61F0)
void TRIBE_Screen_Game::M_4E61F0()
{
    if (g_game_6645c4->Hook_41F660(0))
        return;
    if (!((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4)
        return;
    if (((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4->field_78 == -1)
        return;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4->V_B8();
    int id = ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4->field_78;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->V_100(id);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E6280 — with a selection: pick a 0x36 (else 0x6D) target, order 0x58E4A0
// mode 1.
MATCH_FUNC(0x4E6280)
void TRIBE_Screen_Game::M_4E6280()
{
    int obj;
    int id;
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            if (((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->V_A8(&obj, &id, -1, 0x36, -1, -1, 0, 0)
                || ((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->V_A8(&obj, &id, -1, -1, 0x6d, -1, 0, 0))
                ((SGMgr_4E5E40*)game_1200->mgr_68)->SendUnitOrder_58E4A0(obj, id, 1, 0, 0, 0, 0, -1);
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E6340 — with a selection: pick a 0x33 target, order 0x58E4A0 mode 2.
MATCH_FUNC(0x4E6340)
void TRIBE_Screen_Game::M_4E6340()
{
    int obj;
    int id;
    if (g_game_6645c4->Hook_41F660(0) == 0) {
        if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
            if (g_game_6645c4->CurrentPlayer_41F840()->field_1a4) {
                if (((SGPly_4E5E40*)g_game_6645c4->CurrentPlayer_41F840())->V_A8(&obj, &id, -1, 0x33, -1, -1, 0, 0))
                    ((SGMgr_4E5E40*)game_1200->mgr_68)->SendUnitOrder_58E4A0(obj, id, 2, 0, 0, -1.0f, -1.0f, -1);
            }
        }
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E63F0)
void TRIBE_Screen_Game::M_4E63F0(char a)
{
    if (f17b8 != a) {
        f17b8 = a;
        f17bc = 0;
        if (!a)
            btn_1074[16]->SetFrame_5A6870(0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E6430 — once a second toggle the +0x10B4 button.
MATCH_FUNC(0x4E6430)
void TRIBE_Screen_Game::ToggleButton_4E6430()
{
    unsigned now = timeGetTime();
    if (now - f17bc >= 1000) {
        TRIBE_Panel_Button* b = btn_1074[16];
        f17bc = now;
        if (b->running_total_2f0 == 0)
            b->SetFrame_5A6870(1);
        else
            b->SetFrame_5A6870(0);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E6480)
void TRIBE_Screen_Game::Flash_4E6480()
{
#ifndef MATCHED_NATIVE
    C_cluster_4AF360* b;
    if (((TRIBE_World*)g_game_6645c4->world_41C)->obj_298->flag_4) {
        unsigned now = timeGetTime();
        if (now - flash_17c0 >= 1000) {
            flash_17c0 = now;
            b = (C_cluster_4AF360*)btn_1074[27];
            if (b->shapeFrames_17c[0] != 8)
                b->M_4AF360(f1044, 8, 0, 0, 1, 0);
            else
                b->M_4AF360(f1044, 10, 0, 0, 1, 0);
        }
    } else {
        b = (C_cluster_4AF360*)btn_1074[27];
        if (b->shapeFrames_17c[0] != 8)
            b->SetShape_4AF4D0(0, f1044, 8);
    }
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
// 0x4E6520 / 0x4E65D0 — unless vetoed, with a selection, send the player's
// pending move (+0x1BE0/+0x1BE4, resp. +0x1BF0/+0x1BF4) through slot +0xB4.
MATCH_FUNC(0x4E6520)
void TRIBE_Screen_Game::M_4E6520()
{
    if (g_game_6645c4->Hook_41F660(0))
        return;
    if (!((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4)
        return;
    int x = (int)((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be0;
    int y = (int)((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be4;
    if (x == 0 && y == 0)
        return;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->V_B4(0, ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be0,
        ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be4);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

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
MATCH_FUNC(0x4E65D0)
void TRIBE_Screen_Game::M_4E65D0()
{
    if (g_game_6645c4->Hook_41F660(0))
        return;
    if (!((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->obj_1a4)
        return;
    int x = (int)((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf0;
    int y = (int)((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf4;
    if (x == 0 && y == 0)
        return;
    ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->V_B4(0, ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf0,
        ((T4E6160Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf4);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E6680)
void TRIBE_Screen_Game::M_4E6680()
{
    f17c4 = 3;
    SGPlayer* player = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    int id;
    int pad0_4E6680 = 0;          // dead: shifts plist's C2 symbol id (SIB/add order)
    SRec1224** plist = &f1224;
    short* pcnt = &count_122c;
    int limit;
    int i;
    char row[0x200];
    char buf[0x200];
    player->List_59E910(plist, pcnt, 0x76);
    limit = player->civ_a1;
    if (limit > 4)
        limit = 2;
    ResetButtons_4DF9A0();
    i = 0;
    if (*pcnt > 0)
    {
        for (; i < count_122c; i++)
        {
            SEntry68A0* obj = ((SEntry68A0**)player->objs_74)[(*plist)[i].idx_4];
            id = obj->id_182;
            if (id <= -1)
                continue;
            if (id >= 0xe6)
                continue;
            if (obj->type_97 != 2 && !(((SGAttr_4E6680*)player->attr_a8)->f148 > 0.0f))
                continue;
            g_game_6645c4->GetString_41C920(obj->f_c, buf, 0x200);
            M_4DFA70(row, &(*plist)[i], 0x13, obj->f_e);
            short sel = SlotIndex_4DFC90(id);
            short h = (*plist)[i].f6 + obj->f1c2;
            SetupButton_4DFF50(arr_1028[limit], sel, h, 0x13, (*plist)[i].idx_4,
                     obj->f_e + 0x4e20, 0, obj->f_ac, 0, (int)buf, (int)row, 0);
            int v = (*plist)[i].idx_4;
            TRIBE_Panel_Button* b = btn_1074[sel];
            b->overrideId1_140 = 0x13;
            b->overrideId2_144 = v;
        }
    }
    if (!(((SGAttr_4E6680*)player->attr_a8)->f148 > 0.0f))
        SetupButton_4DFF50(f101c, 0xd, 0x20, 0xc, 0, 0x1330, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E68A0 — kind-4 arm: refresh the +0x1224/+0x122C record list, reset the
// command buttons, then walk each record that maps to a selectable object
// (id in 0..0xE5, type 0xA) and configure its button row. The original re-reads
// f1224, count_122c and the button table through their addresses each pass.
// The cost label (0x4DFA70) gets the record, not the object (fixed W8); `i`
// is zeroed before the count test, and the button pointer and record id are
// read into locals (id first) before the two override stores.
MATCH_FUNC(0x4E68A0)
void TRIBE_Screen_Game::M_4E68A0()
{
    f17c4 = 4;
    SGPlayer* player = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    int id;
    SRec1224** plist = &f1224;
    short* pcnt = &count_122c;
    int limit;
    int i;
    char row[0x200];
    char buf[0x200];
    player->List_59E910(plist, pcnt, 0x76);
    limit = player->civ_a1;
    if (limit > 4)
        limit = 2;
    ResetButtons_4DF9A0();
    i = 0;
    if (*pcnt > 0)
    {
        for (; i < count_122c; i++)
        {
            SEntry68A0* obj = ((SEntry68A0**)player->objs_74)[(*plist)[i].idx_4];
            id = obj->id_182;
            if (id <= -1)
                continue;
            if (id >= 0xe6)
                continue;
            if (obj->type_97 != 0xa)
                continue;
            g_game_6645c4->GetString_41C920(obj->f_c, buf, 0x200);
            M_4DFA70(row, &(*plist)[i], 0x13, obj->f_e);
            short sel = SlotIndex_4DFC90(id);
            short h = (*plist)[i].f6 + obj->f1c2;
            SetupButton_4DFF50(arr_1028[limit], sel, h, 0x13, (*plist)[i].idx_4,
                     obj->f_e + 0x4e20, 0, obj->f_ac, 0, (int)buf, (int)row, 0);
            int v = (*plist)[i].idx_4;
            TRIBE_Panel_Button* b = btn_1074[sel];
            b->overrideId1_140 = 0x13;
            b->overrideId2_144 = v;
        }
    }
    SetupButton_4DFF50(f101c, 0xd, 0x20, 0xc, 0, 0x1330, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E6A90 — kind-5 arm: set the dispatch word to 5, reset the command buttons,
// then configure buttons 0..4 plus 0xE through M_4DFF50 (the +0x101C option word
// is re-read before each push) and show them.
MATCH_FUNC(0x4E6A90)
void TRIBE_Screen_Game::M_4E6A90()
{
    f17c4 = 5;
    ResetButtons_4DF9A0();
    SetupButton_4DFF50(f101c, 0, 0x2c, 0x53, 0, 0xa03b, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 1, 0x2b, 0x54, 0, 0xa03c, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 2, 0x28, 0x55, 0, 0xa03d, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 3, 0x3f, 0x56, 0, 0xa03e, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 4, 0x3e, 0x57, 0, 0xa03f, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E6BA0 — set the current dispatch word to 0x11, reset the command buttons,
// then configure buttons 0 and 0xE through M_4DFF50 with the +0x101C option
// word and show them. Arguments are pushed reversed in the original.
MATCH_FUNC(0x4E6BA0)
void TRIBE_Screen_Game::M_4E6BA0()
{
    f17c4 = 0x11;
    ResetButtons_4DF9A0();
    SetupButton_4DFF50(f101c, 0, 0x3b, 0xa7, 0, 0x1342, -1, 0, 0, 0, 0, 0);
    SetupButton_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E6C10 — kind-0 arm: reset the command buttons then show them.
MATCH_FUNC(0x4E6C10)
void TRIBE_Screen_Game::ResetButtons_4E6C10()
{
    ResetButtons_4DF9A0();
    ShowButtons_4DFA20();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
WIP_FUNC(0x4E6C30)
void TRIBE_Screen_Game::M_4E6C30()
{
#ifndef MATCHED_NATIVE
    short k;
    ResetButtons_4DF9A0();
    SGPlayer* player = (SGPlayer*)g_game_6645c4->CurrentPlayer_41F840();
    SGSelObj* sel;
    if (player && (sel = (SGSelObj*)player_1214) != 0 && sel->owner_c == player &&
        sel->master_8->type_4 == 0x50) {
        short cmd;
        short b;
        short c;
        int i;
        int id;
        char row[0x200];
        char buf[0x200];
        sel->V_36C(&cmd, &b, &c, 0, 0);
        if (c == 100)
            cmd = 0;
        if (cmd != 0x67 && cmd != 0x66 && cmd != 0x7b && cmd != 0x7c && cmd != 0x7d &&
            sel->b48 >= 2 && sel->b48 == 2) {
            int queue = 0;
            if (cmd == 0x67 || cmd == 0x66)
                queue = 1;
            count_122e = 0;
            player->List_59E910(&f1220, &count_122e, ((SGSelObj*)player_1214)->master_8->id_10);
            for (i = 0; i < count_122e; ++i) {
                SEntry68A0* obj = ((SEntry68A0**)player->objs_74)[f1220[i].idx_4];
                id = obj->id_182;
                if (id > -1 && id < 0xe6 &&
                    ((f17c4 == 1 && id < 0x14) || (f17c4 == 10 && id > 0x14))) {
                    if (f17c4 == 10)
                        id = id - 0x14;
                    g_game_6645c4->GetString_41C920(obj->f_c, buf, 0x200);
                    M_4DFA70(row, &f1220[i], 0x12, obj->f_e);
                    k = SlotIndex_4DFC90(id);
                    k = SetupButton_4DFF50(TrainShape_4E6C30(this), k, f1220[i].f6, 0x12, f1220[i].idx_4,
                                            obj->f_e + 0x4e20, 0, obj->f_ac, 0, (int)buf, (int)row, queue);
                    TRIBE_Panel_Button* bt = btn_1074[k];
                    bt->overrideId1_140 = 0x71;
                    int n = 0;
                    bt->overrideId2_144 = f1220[i].idx_4;
                    for (int q = 0; q < sel->queue_n_1e2; q++)
                        if (sel->queue_1dc[q].type == obj->id_10)
                            n += sel->queue_1dc[q].count;
                }
            }
            if (sel->queue_n_1e2 <= 0) {
                count_1230 = 0;
                int flag = 0;
                player->List_59E740(&f121c, &count_1230, ((SGSelObj*)player_1214)->master_8->id_10);
                if (cmd == 0x67 || cmd == 0x66 || sel->queue_n_1e2 > 0)
                    flag = 1;
                for (i = 0; i < count_1230; i++) {
                    id = (unsigned char)player->tech_102c->M_59181A(f121c[i].idx_4);
                    if (id > -1 && id < 0xe6 &&
                        ((f17c4 == 1 && id < 0x14) || (10 == f17c4 && id > 0x14))) {
                        if (f17c4 == 10)
                            id -= 0x14;
                        g_game_6645c4->GetString_41C920(player->tech_102c->M_59179E(f121c[i].idx_4), buf,
                                                0x200);
                        int pic = player->tech_102c->M_5917DC(f121c[i].idx_4);
                        int pic2 = pic + 0x4e20;
                        if (f121c[i].idx_4 == 0x198) {
                            pic = 0x9cb1;
                            pic2 = 0xa099;
                        }
                        M_4DFA70(row, &f121c[i], 0x11, pic);
                        k = SlotIndex_4DFC90(id);
                        SRec1224* r = &f121c[i];
                        SetupButton_4DFF50(research_shape_1020, k, r->f6, 0x11, r->idx_4, pic2, 0,
                                      player->tech_102c->M_591B47(f121c[i].idx_4), 0, (int)buf, (int)row,
                                      flag);
                    }
                }
                if (sel->master_8->id_10 == 0x6d &&
                    (int)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->attr_a8->f18 < 3) {
                    short t = (short)(int)((SGPlayer*)g_game_6645c4->CurrentPlayer_41F840())->attr_a8->f18 + 0x65;
                    if (player->tech_102c->M_5903AB(t) != -1 &&
                        player->tech_102c->M_5903AB(t) != 1) {
                        if (f121c)
                            free_5F90B0(f121c);
                        f121c = (SRec1224*)calloc_5F8FF0(1, 0x28);
                        if (f121c) {
                            short k0, a0, k1, a1, k2, a2;
                            count_1230 = 1;
                            player->tech_102c->Costs_59088F(t, &k0, &a0, &k1, &a1, &k2, &a2);
                            f121c->idx_4 = t;
                            f121c->f0 = game_1200->tech_1f4->recs[t].f0;
                            f121c->f6 = game_1200->tech_1f4->recs[t].w2c;
                            f121c->f8 = k0;
                            f121c->fc = a0;
                            f121c->f10 = k1;
                            f121c->f14 = a1;
                            f121c->f18 = k2;
                            f121c->f1c = a2;
                            f121c->f20 = player->tech_102c->M_591AD5(t);
                            f121c->f24 = player->tech_102c->M_591B0E(t);
                            g_game_6645c4->GetString_41C920(player->tech_102c->M_59179E(f121c->idx_4), buf,
                                                    0x200);
                            M_4DFA70(row, f121c, 0x11, player->tech_102c->M_5917DC(f121c->idx_4));
                            k = SlotIndex_4DFC90(player->tech_102c->M_59181A(f121c->idx_4));
                            SetupButton_4DFF50(research_shape_1020, k, f121c->f6, 0x11, f121c->idx_4,
                                          player->tech_102c->M_5917DC(f121c->idx_4) + 0x4e20, 0,
                                          player->tech_102c->M_591B47(f121c->idx_4), 0, (int)buf, (int)row, 1);
                        }
                    }
                }
            }
            if (sel->master_8->id_10 == 0x2d && ((SGPlayer*)sel->owner_c)->attr_a8->f18 > 0.0f)
                SetupButton_4DFF50(f101c, 0xe, 0x20, 0xaa, 0, 0x1336, -1, 0, 0, 0, 0, 0);
            if (sel->queue_n_1e2 == 0 && player->attr_a8->f17c == 1.0f) {
                short t = ((SGSelObj*)player_1214)->master_8->id_10;
                if (t == 0x6d)
                    SetupButton_4DFF50(f101c, 0xd, 0xc, 0x6e, 0, 0xa05f, -1, 0, 0, 0, 0, 0);
                else if (t == 0x1bc) {
                    SetupButton_4DFF50(f101c, 0, 0xd, 0x6f, 0, 0xa060, -1, 0, 0, 0, 0, 0);
                    if (M_4E4510())
                        SetupButton_4DFF50(f101c, 9, 3, 5, 0, 0x1329, -1, 0, 0, 0, 0, 0);
                }
            }
        }
        if (sel->b48 == 2) {
            if (count_122e == 0)
                player->List_59E910(&f1220, &count_122e,
                                 ((SGSelObj*)player_1214)->master_8->id_10);
            if (count_122e > 0 || sel->master_8->b30 > 0 && sel->master_8->b200)
                SetupButton_4DFF50(f101c, 4, 0x2d, 0x33, 0, 0x1350, -1, 0, 0, 0, 0, 0);
            if (sel->V_218() > 0)
                SetupButton_4DFF50(f101c, 9, 2, 0x4e, 0, 0xa036, -1, 0, 0, 0, 0, 0);
            if (sel->V_218() > 0 &&
                (sel->master_8->id_10 == 0x6d || sel->master_8->id_10 == 0x52 ||
                 sel->master_8->id_16 == 0x34) &&
                sel->list_24 &&
                ((T49AD80List*)sel->list_24)->Collect_49AEB0(-1, 4, -1, -1, -1, -1, -1, -1, 0) > 0)
                SetupButton_4DFF50(f101c, 8, 0x40, 0xab, 0, 0xa037, -1, 0, 0, 0, 0, 0);
            if (sel->master_8->id_10 == 0x54) {
                SetupButton_4DFF50(0, 5, -1, -1, -1, -1, -1, 0, 0, 0, 0, 0);
                btn_1074[5]->SetTextIds_4AF760(0, 0x50aa, 0x50ab);
                btn_1074[5]->SetDisabled_4AF980(1);
                btn_1074[5]->bg_shape_2e8 = 0;
                SetupButton_4DFF50(f101c, 6, 0x12, 0x7f, 0, 0xa070, -1, 0, 0, 0, 0, 0);
                SetupButton_4DFF50(f101c, 7, 0x13, 0x80, 0, 0xa071, -1, 0, 0, 0, 0, 0);
                SetupButton_4DFF50(f101c, 8, 0x15, 0x81, 0, 0xa072, -1, 0, 0, 0, 0, 0);
                btn_1074[6]->Sound_4B0EA0(0x2a);
                btn_1074[7]->Sound_4B0EA0(0x2a);
                btn_1074[8]->Sound_4B0EA0(0x2a);
                SetupButton_4DFF50(0, 0xa, -1, -1, -1, -1, -1, 0, 0, 0, 0, 0);
                btn_1074[10]->SetTextIds_4AF760(0, 0x50ac, 0x50ad);
                btn_1074[10]->SetDisabled_4AF980(1);
                btn_1074[10]->bg_shape_2e8 = 0;
                SetupButton_4DFF50(f101c, 0xb, 0x12, 0x83, 0, 0xa074, -1, 0, 0, 0, 0, 0);
                SetupButton_4DFF50(f101c, 0xc, 0x13, 0x84, 0, 0xa075, -1, 0, 0, 0, 0, 0);
                SetupButton_4DFF50(f101c, 0xd, 0x15, 0x85, 0, 0xa076, -1, 0, 0, 0, 0, 0);
                btn_1074[11]->Sound_4B0EA0(0x29);
                btn_1074[12]->Sound_4B0EA0(0x29);
                btn_1074[13]->Sound_4B0EA0(0x29);
                RefreshResource_4E1850(1);
                RefreshResource_4E1850(0);
                RefreshResource_4E1850(2);
            }
            if (sel->master_8->id_16 == 0x27 &&
                ((SGPlayer*)sel->owner_c)->f9c == player->f9c) {
                if (!sel->V_2D8())
                    SetupButton_4DFF50(f101c, 0, 0x2f, 0x9d, 0, 0xa090, -1, 0, 0, 0, 0, 0);
                else
                    SetupButton_4DFF50(f101c, 0, 0x30, 0x9e, 0, 0xa091, -1, 0, 0, 0, 0, 0);
            }
            if (sel->master_8->id_10 == 0x6d) {
                if (sel->b184)
                    SetupButton_4DFF50(f101c, 0xe, 0x3d, 0xa3, 0, 0xa097, -1, 0, 0, 0, 0, 0);
                else
                    SetupButton_4DFF50(f101c, 0xe, 0x31, 0xa3, 0, 0xa097, -1, 0, 0, 0, 0, 0);
            }
            if (sel->master_8->id_10 == 0x52 && g_game_6645c4->Get_5BB150())
                SetupButton_4DFF50(f101c, 0xe, 0x3a, 0xa4, 0, 0xa098, 0, 0, 0, 0, 0,
                              player->attr_a8->fc < 400.0f ? 1 : 0);
        }
    } else
        f17c4 = 0;
    ShowButtons_4DFA20();
#endif
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E7840 — next idle villager (types 4/0x15/0x13/2) after the selection
// (else after +0x17EC): select it and centre the view; none: sound 3.
MATCH_FUNC(0x4E7840)
void TRIBE_Screen_Game::NextIdleVillager_4E7840()
{
    SGUnit_4E7A80* o;
    SGUnit_4E7A80* s = ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->sel_1a4;
    if (s) {
        int t = s->master_8->cls_16;
        if (t == 4 || t == 0x15 || t == 0x13 || t == 2)
            o = FindIdleVillager_4E7A80(s->id_4);
        else
            o = FindIdleVillager_4E7A80(last_idle_vill_17ec);
    } else
        o = FindIdleVillager_4E7A80(last_idle_vill_17ec);
    if (o) {
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->SelectGroup_4AD5A0(o, 1);
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(o->x_38, o->y_3c, 0);
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10((unsigned short)(long)o->x_38,
                                                          (unsigned short)(long)o->y_3c);
        view_1064->V_20(1);
    } else
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// wave 3 2026-12-21: MATCH: the selection is read through an inline player accessor (the inline
// boundary gives the original's s/ecx, t/eax roles); the later player calls stay direct, as in
// 0x4E7840 (accessor at every site: 26; 2^5 scan, only the first-site forms match).
MATCH_FUNC(0x4E7930)
void TRIBE_Screen_Game::NextIdleMilitary_4E7930()
{
    SGUnit_4E7A80* o;
    SGUnit_4E7A80* s = ((SGPly_4E7840*)Player_4E7930())->sel_1a4;
    if (s) {
        int t = s->master_8->cls_16;
        if (s->b48 == 2 && (t == 0 || t == 6 || t == 0xc || t == 0xd || t == 0x12 || t == 0x16
                            || t == 0x17 || t == 0x18 || t == 0x1a || t == 0x1c || t == 0x23
                            || t == 0x24 || t == 0x2c || t == 0x2d || t == 0x2e || t == 0x2f
                            || t == 0x32 || t == 0x33 || t == 0x36 || t == 0x14 || t == 0x3b
                            || t == 0x37))
            o = FindIdleMilitary_4E7CA0(s->id_4);
        else
            o = FindIdleMilitary_4E7CA0(last_idle_mil_17f0);
    } else
        o = FindIdleMilitary_4E7CA0(last_idle_mil_17f0);
    if (o) {
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->SelectGroup_4AD5A0(o, 1);
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(o->x_38, o->y_3c, 0);
        ((SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10((unsigned short)(long)o->x_38,
                                                          (unsigned short)(long)o->y_3c);
        view_1064->V_20(1);
    } else
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// Matched with Scripts/permute (Rule 2 split reassigned idx in loop into idx_s1).
MATCH_FUNC(0x4E7A80)
SGUnit_4E7A80* TRIBE_Screen_Game::FindIdleVillager_4E7A80(int id)
{
    int idx = 0;
    SGPly_4E7840* p = (SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840();
    void* hit = ((RGE_Game_World*)game_1200)->GetObject_5EA420(id);
    SGUnit_4E7A80** objs = p->list_78->objs_4;
    int n = p->list_78->count_8;
    int i;
    if (hit) {
        for (i = 0; i < n; i++) {
            if (objs[i] && objs[i]->id_4 == id) {
                idx = i;
                break;
            }
        }
    }
    int idx_s1 = idx;
    for (i = 0; i < n; i++) {
        idx_s1++;
        if (idx_s1 == n) {
            idx_s1 = 0;
            HistoryReset_4E7C60(0);
        }
        SGUnit_4E7A80* o = objs[idx_s1];
        int t = o->master_8->cls_16;
        if ((t == 4 || t == 0x15 || t == 0x13 || t == 2) && o->V_164()) {
            if (o->owner_20) {
                if (!HistoryHas_4E7C10(o->owner_20->id_4, 0)) {
                    HistoryAdd_4E7B90(o->owner_20->id_4, 0);
                    last_idle_vill_17ec = o->id_4;
                    return o->owner_20;
                }
            } else {
                last_idle_vill_17ec = o->id_4;
                return o;
            }
        }
    }
    idx = idx_s1;
    HistoryReset_4E7C60(0);
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E7B90 — append v to history table `which` (+0x830 / +0xC1C, 250-entry
// ring).
MATCH_FUNC(0x4E7B90)
void TRIBE_Screen_Game::HistoryAdd_4E7B90(int v, int which)
{
    if (which == 0) {
        arr_830[field_c18] = v;
        if (++field_c18 >= 250)
            field_c18 = 0;
    } else if (which == 1) {
        arr_c1c[field_1004] = v;
        if (++field_1004 >= 250)
            field_1004 = 0;
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E7C10 — is v in history table `which`?
MATCH_FUNC(0x4E7C10)
char TRIBE_Screen_Game::HistoryHas_4E7C10(int v, int which)
{
    int i;
    if (which == 0) {
        for (i = 0; i < 250; i++)
            if (arr_830[i] == v)
                return 1;
    } else if (which == 1) {
        for (i = 0; i < 250; i++)
            if (arr_c1c[i] == v)
                return 1;
    }
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E7C60 — mode 0 clears the +0x830 250-dword table and +0xC18; mode 1
// clears the +0xC1C table and +0x1004. The original expands memset to the
// `rep stosd` intrinsic, so a local intrinsic pair is required (mode 0 reuses
// the already-zero eax, mode 1 zeroes it explicitly).
#pragma intrinsic(memset)
MATCH_FUNC(0x4E7C60)
void TRIBE_Screen_Game::HistoryReset_4E7C60(int mode)
{
    if (mode == 0)
    {
        memset(arr_830, 0, 250 * 4);
        field_c18 = 0;
    }
    else if (mode == 1)
    {
        memset(arr_c1c, 0, 250 * 4);
        field_1004 = 0;
    }
}
#pragma function(memset)
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E7CA0 — 0x4E7A80 for idle military units (history table 1, +0x17F0).
// Matched (wave 3, 2026-12-21) with 0x4E7A80's shape: the second loop steps its
// own copy `idx_s1` of the found index (a separate web, so idx no longer lives
// through the type chain and id falls under it).
MATCH_FUNC(0x4E7CA0)
SGUnit_4E7A80* TRIBE_Screen_Game::FindIdleMilitary_4E7CA0(int id)
{
    int idx = 0;
    SGPly_4E7840* p = (SGPly_4E7840*)g_game_6645c4->CurrentPlayer_41F840();
    void* hit = ((RGE_Game_World*)game_1200)->GetObject_5EA420(id);
    SGUnit_4E7A80** objs = p->list_78->objs_4;
    int n = p->list_78->count_8;
    int i;
    if (hit) {
        for (i = 0; i < n; i++) {
            if (objs[i] && objs[i]->id_4 == id) {
                idx = i;
                break;
            }
        }
    }
    int idx_s1 = idx;
    for (i = 0; i < n; i++) {
        idx_s1++;
        if (idx_s1 == n) {
            idx_s1 = 0;
            HistoryReset_4E7C60(1);
        }
        SGUnit_4E7A80* o = objs[idx_s1];
        int t = o->master_8->cls_16;
        if (o->b48 == 2 && (t == 0 || t == 6 || t == 0xc || t == 0xd || t == 0x12 || t == 0x16
                            || t == 0x17 || t == 0x18 || t == 0x1a || t == 0x1c || t == 0x23
                            || t == 0x24 || t == 0x2c || t == 0x2d || t == 0x2e || t == 0x2f
                            || t == 0x32 || t == 0x33 || t == 0x36 || t == 0x14 || t == 0x3b
                            || t == 0x37) && o->V_164()) {
            if (o->owner_20) {
                if (!HistoryHas_4E7C10(o->owner_20->id_4, 1)) {
                    HistoryAdd_4E7B90(o->owner_20->id_4, 1);
                    last_idle_mil_17f0 = o->id_4;
                    return o->owner_20;
                }
            } else {
                last_idle_mil_17f0 = o->id_4;
                return o;
            }
        }
    }
    HistoryReset_4E7C60(1);
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E7E40)
void TRIBE_Screen_Game::M_4E7E40(int cmd)
{
    switch (cmd) {
    case 0x7f: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F6B0(1); break;
    case 0x80: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F6B0(0); break;
    case 0x81: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F6B0(2); break;
    case 0x82: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F6B0(0x38); break;
    case 0x83: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F750(1); break;
    case 0x84: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F750(0); break;
    case 0x85: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F750(2); break;
    case 0x86: ((SGPly_4E7E40*)g_game_6645c4->CurrentPlayer_41F840())->Cmd_59F750(0x38); break;
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E7EC0)
void TRIBE_Screen_Game::M_4E7EC0()
{
    if (((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bec)
    {
        ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(
            ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf0,
            ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf4, 0);
        ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10(
            (unsigned short)(long)((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf0,
            (unsigned short)(long)((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bf4);
        view_1064->V_20(1);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E7F70 — the same for the second stored view target (+0x1BDC/+0x1BE0/+0x1BE4).
MATCH_FUNC(0x4E7F70)
void TRIBE_Screen_Game::M_4E7F70()
{
    if (((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1bdc)
    {
        ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(
            ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be0,
            ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be4, 0);
        ((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->Set_4ACA10(
            (unsigned short)(long)((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be0,
            (unsigned short)(long)((T4E7EC0Player*)g_game_6645c4->CurrentPlayer_41F840())->f1be4);
        view_1064->V_20(1);
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E8020 — free the 15 command buttons and show the base set (the extra
// 0x1355 button in game state 0x6F).
MATCH_FUNC(0x4E8020)
void TRIBE_Screen_Game::FreeButtons_4E8020()
{
    int i;
    for (i = 0; i < 15; i++)
        btn_1074[i]->field_3f4 = 0;
    if (g_game_6645c4->field_1DC == 0x6f)
        Button_4DFF50(f101c, 0, 0x2e, 0x98, 0, 0x1355, -1, 0, 0, 0, 0, 0);
    Button_4DFF50(f101c, 0xe, 0, 0x89, 0, 0x132f, -1, 0, 0, 0, 0, 0);
    ShowButtons_4DFA20();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E80B0)
void TRIBE_Screen_Game::TechTree_4E80B0()
{
    int r = g_game_6645c4->Get9A9_4217B0();
    if (r == 1)
        g_game_6645c4->Hook_41F730(r, r);
    T4E80B0Tree* t = new T4E80B0Tree(this, g_game_6645c4->CurrentPlayer_41F840(), -1);
    if (t)
    {
        if (!t->field_dc)
        {
            g_panel_system_66ea48.SetCurrentPanel_49F770("One Button Tech Tree Screen", 0);
            return;
        }
        g_game_6645c4->Hook_41F730(0, 0);
        t->Destroy_00(1);
    }
}
#endif
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E8180 — tie the current player id into +0x1214, clear +0x17C4 when it is
// zero, then dispatch on that current-id word. Byte table 0x4E821C maps kinds
// 3/4/5/17/10/0; the other kinds fall to the shared default. Case bodies must
// be in body-address order (3,4,5,17,10,0) and each ends with its own ret.
MATCH_FUNC(0x4E8180)
void TRIBE_Screen_Game::M_4E8180()
{
    int v = g_game_6645c4->CurrentPlayer_41F840()->field_1a4;
    player_1214 = v;
    if (!v)
        f17c4 = v;
    switch (f17c4)
    {
    case 3: M_4E6680(); return;
    case 4: M_4E68A0(); return;
    case 5: M_4E6A90(); return;
    case 17: M_4E6BA0(); return;
    case 10: M_4E6C30(); return;
    case 0: ResetButtons_4E6C10(); return;
    default: M_4E4CE0(); return;
    }
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8230)
char TRIBE_Screen_Game::Check_4E8230(int a2)
{
    int* v2 = (*(int **)&this->game_1200);
    int* v3 = *(int**)((char*)v2 + 76);
    int* v4 = *(int**)((char*)v3 + 4 * a2);
    int* v5 = *(int**)((char*)v4 + 168);
    if (*(unsigned char*)((char*)v2 + 650) &&
        *(float*)((char*)v5 + 28) > 0.0f)
        return (char)1;
    return (char)0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8270)
int TRIBE_Screen_Game::Get_4E8270(int index)
{
    int* p = ((int *)game_1200->objs_4c);
    return *(short*)((char*)p[index] + 0x4f8);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8290)
void TRIBE_Screen_Game::Set_4E8290(unsigned char a, unsigned char b)
{
    field_17fa = a;
    field_17f9 = b;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E82B0)
void TRIBE_Screen_Game::ScrollChat_4E82B0(int dir)
{
    int i = 0;
    int step = 0;
    int total = g_chat_log_664524->LineIndex_438680();
    int ring = g_chat_log_664524->LineCount_422E00();
    char buf[256];
    if (dir < 0)
        step = -6;
    else if (dir > 0)
        step = 6;
    if (chat_reset_17cc)
    {
        chat_reset_17cc = 0;
        chat_pos_17e0 = chat_last_17d4;
        for (; i < chat_n_119c; i++)
            chat_117c[chat_n_119c - 1 - i]->M_4B7830();
    }
    if (chat_jump_17e4)
    {
        chat_jump_17e4 = 0;
        chat_pos_17e0 = chat_last_17d4;
    }
    int wrapped = g_chat_log_664524->Wrapped_422E10();
    int pos = chat_pos_17e0;
    if (wrapped)
    {
        pos += step;
        if (pos < 0)
            pos += ring;
        else if (pos > ring)
            pos -= ring;
        if (step > 0)
        {
            int d = pos - chat_last_17d4;
            if (d < 8 && d > -8)
            {
                pos = chat_last_17d4;
                chat_end_17c8 = 1;
            }
        }
    }
    else
    {
        pos += step;
        if (pos < 0)
            pos = 0;
        else if (pos + 7 >= total)
        {
            pos = total - 7;
            chat_end_17c8 = 1;
        }
    }
    for (i = 0; i < chat_n_119c; i++)
    {
        sprintf(buf, g_662be0);
        chat_117c[chat_n_119c - 1 - i]->M_4B6C60(3, buf, 0xff, 0, 0, 0, 0, -1, 0, -1);
        chat_117c[chat_n_119c - 1 - i]->SetInt_4B7840(0);
    }
    for (i = 0; i < chat_n_119c; i++)
    {
        if (g_chat_log_664524->Wrapped_422E10())
        {
            if (i + pos > ring)
                pos -= ring;
        }
        char* s = g_chat_log_664524->GetLine_422CE0(i + pos);
        if (s)
        {
            sprintf(buf, "%s", s);
            chat_117c[i]->M_4B6C60(3, buf, 0xff, 0, 0, 0, 0, -1, 0, -1);
        }
    }
    chat_pos_17e0 = pos;
}
#endif
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E84C0 — set the +0x1138 panel mode and the game's +0x215 flag, refresh
// the score rows and redraw.
MATCH_FUNC(0x4E84C0)
void TRIBE_Screen_Game::SetPanelMode_4E84C0(char on)
{
    if (on)
        pnl_1138->SetPlayer_5AC660(2, 0);
    else
        pnl_1138->SetPlayer_5AC660(0, 0);
    game_1200->f215 = on;
    FillScores_4E0110();
    view_1064->V_20(1);
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8510)
int TRIBE_Screen_Game::M_4E8510()
{
    return arr_1028[((T4E8510Player*)g_game_6645c4->CurrentPlayer_41F840())->field_a1];
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8530)
int TRIBE_Screen_Game::Get_4E8530()
{
    return this->research_shape_1020;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8540)
int TRIBE_Screen_Game::Get_4E8540()
{
    return this->train_shape_1024;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
MATCH_FUNC(0x4E8550)
int TRIBE_Screen_Game::Get_4E8550()
{
    return this->f101c;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E8560 — tail-call through the member pointer at +0x1164 (the message panel).
MATCH_FUNC(0x4E8560)
void TRIBE_Screen_Game::HideMessage_4E8560()
{
    pnl_1164->Hide_4B70F0();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E8570 — propagate the current interface-set value (g_game_6645c4+0x1C8C) into
// +0x1814 and the five interface button panels (btn_1074[26],[19],[22],[23],
// [24], each V slot +0x14 = TRIBE_Panel_Button::slot_005), then refresh the dispatch.
MATCH_FUNC(0x4E8570)
void TRIBE_Screen_Game::M_4E8570()
{
    f1814 = g_game_6645c4->field_1C8C;
    ((SGPnl*)btn_1074[26])->V_14(f1814);
    ((SGPnl*)btn_1074[19])->V_14(f1814);
    ((SGPnl*)btn_1074[22])->V_14(f1814);
    ((SGPnl*)btn_1074[23])->V_14(f1814);
    ((SGPnl*)btn_1074[24])->V_14(f1814);
    M_4E8180();
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

#ifndef MATCHED_NATIVE
#define APP4D70 ((A4D70*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define PLAYER4D70 (APP4D70->CurrentPlayer_41F840())
#endif
#define KEYS472 ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)
// 0x4E85F0 — true when the help panel pointer exists and its +0x6C active
// flag is set.
MATCH_FUNC(0x4E85F0)
int TRIBE_Screen_Game::HelpActive_4E85F0()
{
    if (pnl_10e8 != 0 && pnl_10e8->active_6c != 0)
        return 1;
    return 0;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472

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
MATCH_FUNC(0x4E8610)
void TRIBE_Screen_Game::SetInt_4E8610(int v)
{
    this->f1818 = v;
}
#undef APP4D70
#undef PLAYER4D70
#undef KEYS472
#undef PX_
#undef PY_
#undef PW_
#undef PH_
