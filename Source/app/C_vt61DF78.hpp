// C_vt61DF78 — vtable class 0x61DF78 ("basegame" application object; global
// 0x6645C4). Authoritative declaration: the TRIBE game object C_vt62C1E0
// (sim/C_vt62C1E0.hpp) derives from it. All 87 vtable slots are listed in
// order (+0x000..+0x158); placeholder names stay where no view gives a
// signature. Several slots also have a non-virtual alias (SetInt_41BC00,
// M_41C900, ...) so the matched bodies and the native host build can call
// them directly. Data: base size 0x10A4 (the 0x41B760 constructor's highest
// store is +0x10A0; the derived constructor starts at +0x10A4).
#pragma once

#include "Function.hpp"

// Subobject at [this+0x1b0] used by 0x4213D0.
class T42FAE0 {
public:
    void M_42FAE0(char* buf, int size);
};

// Subobject at [this+0x1b0]: its thiscall at 0x42D210 reports whether the
// screen/menu subobject is still alive.
class T41B0 {
public:
    int M_42D210();
};

// Record returned by 0x41CB00 (defined where it is used, sim/C_vt62C1E0.cpp).
class T41CB00Saved;
// Object returned by 0x41F840 (current player); +0xA2 is its type byte.
class T41F840Player { public: char pad_00[0xa2]; unsigned char field_a2; };

// Mouse point unpacked from a WM_* lParam by 0x41F780.
struct TMousePt41F780 { int x; int y; };

class C_vt61DF78 {
public:
    virtual void slot_000();
    virtual int slot01_41CF70();
    virtual void slot_002();
    virtual void slot03_41BC00(int v);      // +0x0C (alias SetInt_41BC00)
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual char* slot08_41C900(int id);    // +0x20 string by id (alias M_41C900)
    virtual char* slot09_41C920(int id, char* buf, int len);  // +0x24
    virtual void slot_010(int a, int b, int e, int c, int d);
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot22_421FC0(int w, int h);
    virtual void slot_023();
    virtual int slot24_41E2D0();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual int slot29_41BC80();
    virtual int slot30_41D070();
    virtual int slot31_41D5D0();
    virtual int slot32_41D6A0();
    virtual int slot33_41D7F0();
    virtual int slot34_41DA70();
    virtual int slot35_41DAA0();
    virtual int slot36_41DC10();
    virtual int slot37_41DC80();
    virtual int slot38_41DBA0();
    virtual int slot39_41DE50();
    virtual int slot40_41E070();
    virtual int slot41_41E760();
    virtual int slot42_41E5D0();
    virtual int slot43_41E4A0();
    virtual int slot44_41EA60();
    int M_41F3A0();
    int M_420450();
    int M_41F200();
    int M_41F0C0(int a1);
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual int slot_051(void* msg);
    virtual int slot_052();
    virtual int slot53_4205E0(int hwnd, int msg, int wParam, int lParam);
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061();
    virtual void slot_062();
    virtual int slot63_420D10(int a1, int a2, int a3, int a4);
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual void slot_067();
    virtual void slot_068();
    virtual void slot_069(int x, int y, int left, int right, int ctrl, int shift);
    virtual void slot_070();
    virtual void slot_071();
    virtual int slot_072(int a, int b);
    virtual int Vat_124();
    virtual void slot_074();
    virtual void slot_075();
    virtual int Vat_130();
    virtual int Vat_134();
    virtual void slot_078();
    virtual void slot_079();
    virtual void slot_080();
    virtual void slot_081();
    virtual void slot_082();
    virtual void slot_083();
    virtual void slot_084();
    virtual int slot85_422340();
    virtual void slot86_4378C0();           // +0x158 (derived: 0x5BC500)

    // +0x00 vtable pointer
    char pad_04[0x24 - 4];
    int field_24;                 // +0x24 parent/config object (a char*; kept int so the
                                  //       host build's field offsets stay put)
    void* field_28;               // +0x28 window handle (HWND)
    char pad_2C[0x30 - 0x2C];
    int field_30;                 // +0x30
    int field_34;                 // +0x34, result of the 0x49FB60 build
    char pad_38[0x60 - 0x38];
    int field_60;                 // +0x60 bring-up error code
    char pad_64[0x6C - 0x64];
    int field_6c;                 // +0x6C DirectDraw object
    char pad_70[0x74 - 0x70];
    int field_74;                 // +0x74
    char pad_78[0x88 - 0x78];
    short field_88;               // +0x88 sound-table count
    char pad_8a[0x8C - 0x8A];
    int field_8c;                 // +0x8C sound table (int* of entries)
    char pad_90[0x1B0 - 0x90];
    void* field_1B0;              // +0x1B0 screen/menu subobject (0x4213D0)
    char pad_1B4[0x1D8 - 0x1B4];
    int field_1D8;                // +0x1D8 game mode
    int field_1DC;                // +0x1DC
    int field_1E0;                // +0x1E0
    char pad_1E4[0x1F4 - 0x1E4];
    int field_1f4;                // +0x1F4 cursor enable
    int field_1f8;                // +0x1F8
    int field_1fc;                // +0x1FC current cursor
    int field_200;                // +0x200 active flag
    int field_204;                // +0x204 early-exit flag
    char pad_208[0x41C - 0x208];
    int field_41c;                // +0x41C world/scene object
    char pad_420[0x430 - 0x420];
    char text_430[0x100];         // +0x430
    char pad_530[0x924 - 0x530];
    // +0x924..+0x9D4: the 0xB0-byte options block (memset by 0x41B760, handed
    // to the +0x1B0 subobject by 0x4213D0).
    float field_924;              // +0x924
    unsigned char field_928;      // +0x928
    char text_929[0x80];          // +0x929 (0x421A80: 0x80 bytes, NUL at +0x9A8)
    unsigned char field_9A9;      // +0x9A9
    unsigned char field_9AA;      // +0x9AA
    unsigned char field_9AB;      // +0x9AB
    unsigned char field_9AC;      // +0x9AC
    unsigned char field_9AD;      // +0x9AD
    unsigned char field_9AE;      // +0x9AE
    char pad_9AF[0x9B1 - 0x9AF];
    unsigned char field_9B1;      // +0x9B1
    char pad_9B2[0x9BE - 0x9B2];
    unsigned char field_9BE;      // +0x9BE
    char pad_9BF[0x9C9 - 0x9BF];
    unsigned char field_9C9;      // +0x9C9
    unsigned char field_9CA;      // +0x9CA
    char pad_9CB[0x9D4 - 0x9CB];
    int field_9D4;                // +0x9D4
    int field_9D8;                // +0x9D8
    char pad_9DC[0x1090 - 0x9DC];
    int field_1090;               // +0x1090
    char pad_1094[0x10A4 - 0x1094];
    // sizeof == 0x10A4 (guest)

    // Base methods matched in sim/C_vt62C1E0.cpp / game/free_game.cpp.
    C_vt61DF78* M_41B760(void* parent, int flag);  // base constructor body 0x41B760
    void M_41FA40(int a1);        // 0x41FA40 set cursor
    float Get924_421750();
    int Get928_421760();
    int Get9D4_421780();
    char* Ptr9A9_4217A0();
    int Get9A9_4217B0();
    int Get9AA_4217C0();
    void Set928_421A60(unsigned char v);
    void M_421A80(char* src);     // 0x80-byte copy into +0x929, terminator +0x9A8
    void Set9D4_421AB0(int v);
    void Set9D8_421AC0(int v);
    void M_421AD0(int v);
    void M_421B10(unsigned char a, unsigned char b, unsigned char c);
    void Set9AE_421B40(unsigned char v);
    void Set9B1_421B70(unsigned char v);
    void Set9BE_421C20(unsigned char v);
    void SetC9_421CF0();
    void SetCA_421D00();
    void ClearC9_421D30();
    void ClearCA_421D40();
    void ConditionC9_421D70(unsigned char v);
    void ConditionCA_421D90(unsigned char v);
    void Hook_421E60();
    void Hook_421EC0();
    int Get_422320();
    // Base methods the matched bodies call that are still lifted only.
    T41CB00Saved* M_41CB00(char* name, int a2);
    T41F840Player* M_41F840();
    int Get9B1_421830();
    int Get9AB_4217D0();
    int Get9AC_4217E0();
    int IsZero928_421770();
    int Get9B3_4219F0();
    int GetIndexed9C0_421A00(int index);
    unsigned char Get1094_421A20();
    unsigned char Get9AF_421A30();
    void M_421C70(int a1);
    void M_421C90(int a1);
    void Set108C_421CE0(int v);
    void M_421F40();
    int Get_422210(int index);
    void Set_422220(int index, int v);
    void Clear_422240(int index);
    void M_422420();

    bool M_4208B0(int a, int b, int c, int d);
    char* M_41C900(int id);
    void M_41C950(int a, int b, int c, int d);
    void SetInt_41BC00(int v);
    void M_41BC10(int a, int b, int c, int d, int e);
    int M_41BC20();
    int M_41BC30(int a, int b, int c, int d, int e, int f);
    int M_41BC40(int a, int b, int c, int d, int e);
    int M_41BC50(int a, int b);
    int Get_41C8F0();
    int M_420BE0(int a1, int a2, int a3, int a4);
    int Hook_41F660(int a1);
    void Hook_41F730(int a1, int a2);
    void Init_41EB30();
    void Set_41F610(int a, int b);
    bool M_4208D0(int a, int b, int c, int d);
    int M_4208F0(int a1, int a2, int a3, int a4);
    void M_420FA0();
    bool M_420CD0(int a, int b, int c, int d);
    bool M_420CF0(int a, int b, int c, int d);
    void SetText_4213B0();
    void Wrap_4213D0();
    char* ClearGlobal_421A40();
    void M_5E2CC0(int a, int b);
    void M_41F780(int keys, int lParam, TMousePt41F780* pt, int* left, int* right,
                  int* ctrl, int* shift);
    int M_4222C0(int id, int a2, int a3);
};
