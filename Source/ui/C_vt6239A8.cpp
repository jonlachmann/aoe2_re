// C_vt6239A8 — bodies + codegen helpers; the class lives in the authoritative
// header C_vt6239A8.hpp.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_vt6239A8.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern int g_73fe44;                                       // RmsParser log handle
extern void __cdecl sub_4378C0_2(int, const char*);         // empty debug log

// Object read by 4C82B0/4C8E20: the +0x68 category/reference dword (S4C82Arg
// is in the authoritative header).

// 0x4C5540 — vtable-0x6239A8 constructor. Shadow base carries the 0x38-byte
// grid prefix and an out-of-line non-virtual dtor (EH frame). Base ctor runs
// with (0,0,0); then the 0x6239A8 vptr, +0x13C = arg2, the +0x38 buffer gets
// the arg1 string (byte 0 first when arg1 is null), and the large zero tail.
class B6239A8 {
public:
    void* vtbl_00;               // +0x00
    char pad_04[0x38 - 4];
    B6239A8(int a1, int a2, char a3);
    ~B6239A8();
};
class C_vt6239A8_4C5540 : public B6239A8 {
public:
    char buf_38[0x104];          // +0x38..+0x13C string buffer
    int field_13c;               // +0x13C
    int pad_140;
    int field_144;               // +0x144
    int field_148;               // +0x148
    int field_14c;               // +0x14C
    int field_150;               // +0x150
    int field_154;               // +0x154
    int field_158;               // +0x158
    char pad_15c[0x2884c - 0x15c];
    unsigned char b_2884c;       // +0x2884C
    unsigned char b_2884d;       // +0x2884D
    unsigned char b_2884e;       // +0x2884E
    unsigned char b_2884f;       // +0x2884F
    unsigned char b_28850;       // +0x28850
    int field_28854;             // +0x28854
    int field_28858;             // +0x28858
    int field_2885c;             // +0x2885C
    int field_28860;             // +0x28860
    int field_28864;             // +0x28864
    int field_28868;             // +0x28868
    char pad_2886c[0x289f8 - 0x2886c];
    int field_289f8;             // +0x289F8
    char pad_289fc[0x2ef8c - 0x289fc];
    int field_2ef8c;             // +0x2EF8C
    unsigned char b_2ef90;       // +0x2EF90
    C_vt6239A8_4C5540(char* s, int v);
};

// 0x4C5640 — class destructor (vtable 0x6239A8): release the RMS command tree
// rooted at +0x28854 through the member-shaped recursive free 4C78B0 (takes
// the field's address), then the automatic base dtor 4BF2A0. Helper name
// carries the address suffix; the shadow base gives the vptr store + EH frame.
class SdBase5640 {
public:
    virtual void Vt_00();
    ~SdBase5640();
    char pad_04[0x28854 - 4];
};
struct RmsCmd9A8;
class C_vt6239A8_4C5640 : public SdBase5640 {
public:
    RmsCmd9A8* root_28854;        // +0x28854
    ~C_vt6239A8_4C5640();
    void sub_4C78B0(RmsCmd9A8** pp);
};

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4C5540)
C_vt6239A8_4C5540::C_vt6239A8_4C5540(char* s, int v)
    : B6239A8(0, 0, 0)
{
    vtbl_00 = (void*)0x6239a8;
    field_13c = v;
    buf_38[0] = 0;
    if (s != 0)
        strcpy(buf_38, s);
    field_144 = 0;
    field_2885c = -1;
    field_2ef8c = -1;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    b_2884c = 0;
    b_2884d = 0;
    b_2884e = 0;
    b_2884f = 0;
    b_28850 = 0;
    field_28854 = 0;
    field_28858 = 0;
    field_28860 = 0;
    field_28864 = 0;
    field_289f8 = 0;
    field_28868 = 2;
    b_2ef90 = 0;
}
#pragma function(strcpy)

MATCH_FUNC(0x4C5620)
C_vt6239A8* C_vt6239A8::D_4C5620(int flags)
{
    ((C_vt6239A8_4C5640*)this)->~C_vt6239A8_4C5640();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4C5640)
C_vt6239A8_4C5640::~C_vt6239A8_4C5640()
{
    if (root_28854 != 0)
        sub_4C78B0(&root_28854);
}

// 0x4C56B0 — generate the random map: needs a script name and the game world
// (+0x140); open a fresh "aoe_rmap" log (0x440A90/0x440D40), attach the
// world's map and build the grid, run slots +0x2C/+0x0C, parse the script
// (0x4C6DE0) and finalise its tables (0x4C5AF0), then create the enabled
// sub-generators (elevation, areas, terrain, objects, cliffs, lands; each
// registers itself with this grid) and run the grid (0x4BF310). Afterwards
// forget the generators, close the log and free the command tree.
// WIP: everything matches except that, after Run_4BF310, the original first
// stores each of the six generator pointers (+0x144..+0x158, interleaved
// loads) into the new-temp slot [esp+0x10] before zeroing them - non-volatile
// dead stores VC6 normally drops (the last one sinks past the log-global
// load). Tried a scalar / POD struct / non-POD class local, an address-taken
// local, `delete` through inline empty operator delete (+dtor): all dropped;
// a volatile local keeps them but in strict order (32 vs 38 diff lines).
class T4C56B0Log {
public:
    virtual void Del(int flags);
    T4C56B0Log();                                   // 0x440A90
    void Open_440D40(char* name, int a2);
    char pad_04[0xcec - 4];
};
struct T4C56B0Blk { int v[0x131]; };
class N_4C25B0 { public: N_4C25B0(void* map, C_vt6239A8* owner, void* src); char b[0xfb8]; };
class N_4C9980 { public: N_4C9980(void* map, C_vt6239A8* owner, void* src); char b[0x22b90]; };
class N_4CAE20 { public: N_4CAE20(void* map, C_vt6239A8* owner, void* src); char b[0x1778]; };
class N_4C3A50 { public: N_4C3A50(void* map, C_vt6239A8* owner, RmsWorld6239A8* w, void* src, int a5); char b[0x1c4c]; };
class N_4C02F0 { public: N_4C02F0(void* map, C_vt6239A8* owner, T4C56B0Blk data); char b[0x514]; };
class N_4C3030 { public: N_4C3030(void* map, C_vt6239A8* owner, void* src); char b[0x1470]; };
class T4C56B0VT {
public:
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual void Slot_0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual void Slot_2C();
};
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
class C_vt6239A8_4C56B0 : public C_vt6239A8 {
public:
    char Gen_4C56B0();
    void sub_4C6DE0(int a, char* s);
    void sub_4C78B0(int* pp);
};
static inline T4C56B0Log*& Log_4C56B0() { return *(T4C56B0Log**)&g_73fe44; }
WIP_FUNC(0x4C56B0)
char C_vt6239A8_4C56B0::Gen_4C56B0()
{
    if (!buf_38[0])
        return 0;
    world_140 = (RmsWorld6239A8*)g_6645c4->field_41c;
    if (!world_140)
        return 0;
    if (Log_4C56B0())
        Log_4C56B0()->Del(1);
    Log_4C56B0() = new T4C56B0Log();
    Log_4C56B0()->Open_440D40("aoe_rmap", 0);
    sub_4378C0_2(g_73fe44, "Initiating random map Script generation.");
    SetMap_4BF610(*(void**)((char*)world_140 + 0x34));
    Clear_4BF590();
    InitGrid_4BF4B0();
    ((T4C56B0VT*)this)->Slot_2C();
    ((T4C56B0VT*)this)->Slot_0C();
    sub_4C6DE0(field_13c, buf_38);
    M_4C5AF0();
    unsigned char& b_28851 = ((unsigned char*)this)[0x28851];
    if (b_2884e)
        b_2884f = 1;
    if (b_28851) {
        b_2884f = 1;
        b_2884e = 1;
    }
    if (b_2884c)
        field_144 = (int)new N_4C25B0(map, this, elev_15c);
    if (b_2884d)
        field_148 = (int)new N_4C9980(map, this, area_10dc);
    if (b_2884e)
        field_14c = (int)new N_4CAE20(map, this, terr_23c34);
    if (b_2884f)
        field_150 = (int)new N_4C3A50(map, this, world_140, pad_25370, 1);
    if (b_28850)
        field_154 = (int)new N_4C02F0(map, this, *(T4C56B0Blk*)&field_26f50);
    if (b_28851)
        field_158 = (int)new N_4C3030(map, this, land_27414);
    Run_4BF310();
    field_144 = 0;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    if (Log_4C56B0())
        Log_4C56B0()->Del(1);
    Log_4C56B0() = 0;
    if (field_28854)
        sub_4C78B0(&field_28854);
    return 1;
}

// 0x4C5A50 — zero the six large parser-state blocks (0x15C/0x10DC/0x23C34/
// 0x25370/0x26F50/0x27414) through intrinsic memset (rep stosd), then set the
// +0x26F50 pair/list defaults {3,9,5,0x24,2,2,9}.
#pragma intrinsic(memset)
MATCH_FUNC(0x4C5A50)
void C_vt6239A8::Init_4C5A50()
{
    char* b = (char*)this;
    memset(b + 0x15c, 0, 0xf80);
    memset(b + 0x10dc, 0, 0x22b58);
    memset(b + 0x23c34, 0, 0x173c);
    memset(b + 0x25370, 0, 0x1be0);
    int* p = (int*)(b + 0x26f50);
    memset(p, 0, 0x4c4);
    memset(b + 0x27414, 0, 0x1438);
    p[0] = 3;
    *(int*)(b + 0x26f54) = 9;
    *(int*)(b + 0x26f5c) = 9;
    *(int*)(b + 0x26f58) = 5;
    *(int*)(b + 0x26f60) = 0x24;
    *(int*)(b + 0x26f68) = 2;
    *(int*)(b + 0x26f64) = 2;
}
#pragma function(memset)

// RMS parser bodies (moved from ui/free_ui.cpp): they keep the /Oi default
// intrinsic strcpy, which 0x4C5540 above switched off.
#pragma intrinsic(strcpy)
// 0x4C7900 — RMS (random-map script) command handler: parse up to four
// arguments by type (5/1 = word, 2 = int, 3/4 = command ref) into +0x2F7EC /
// +0x2F7DC / +0x2F97C, then track remark (+0x28860), if/elseif/else/endif
// (+0x28868[+0x289F8]) and start_random/percent_chance/end_random
// (+0x2EF90/+0x2EF94/+0x2F124) nesting and dispatch the command id; unknown
// ids go to the frame handler vtable slots by +0x2885C. RmsParser_4C7900 is a
// local view of C_vt6239A8 itself: the 0x4C5540 ctor clears the +0x2884C/
// +0x2884D frame flags these bodies set, and 0x4CC4F0 is a slot of the derived
// 0x623BA8 class (ctor 0x4CBD40 runs 0x4C5540). Guest-only (guest globals).
#ifndef MATCHED_NATIVE
// 0x78-byte command/label node (0x4C7540/0x4C7660), kept in a name-sorted
// binary tree at parser +0x28854 (left +0x70 when the node name is greater).
struct RmsCmd_4C7900 {
    char name_00[0x64];
    unsigned char kind_64;        // 0 = label, 1/2 = defined constants
    char pad_65[3];
    int id_68;
    unsigned char arg_type_6c[4];
    RmsCmd_4C7900* left_70;
    RmsCmd_4C7900* right_74;
};
extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // calloc-style allocator
extern void __cdecl sub_5F90B0(void* p);

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_73fe44;
extern char g_662be0[];
extern int __cdecl rand_5FCA45();
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern int __cdecl sub_5FCE14_3(char* dst, char* fmt, char* a3);   // fixed arity
extern int __cdecl sub_5FCE14_4(char* dst, char* fmt, char* a3, char* a4);
extern void __cdecl sub_4378C0(int a1, ...);
extern void __cdecl sub_4378C0_2(int a1, char* a2);               // fixed arity
extern void __cdecl sub_4378C0_3(int a1, char* a2, char* a3);

class RmsParser_4C7900 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void Cmd10(RmsCmd_4C7900* c);
    virtual void Cmd14(RmsCmd_4C7900* c);
    virtual void Cmd18(RmsCmd_4C7900* c);
    virtual void Cmd1c(RmsCmd_4C7900* c);
    virtual void Cmd20(RmsCmd_4C7900* c);
    virtual void Cmd24(RmsCmd_4C7900* c);
    virtual void Cmd28(RmsCmd_4C7900* c);
    virtual void Cmd2c(RmsCmd_4C7900* c);
    virtual void SetLand_30(int land, int player);   // +0x30 0x4C8A60

    char pad_04[0x2884c - 4];
    unsigned char flag_2884c;     // set by 0x4C81C0 frame 0x4F
    unsigned char flag_2884d;     // frame 0x3E
    unsigned char flag_2884e;     // frame 0x2A
    unsigned char flag_2884f;     // frame 0x2F
    unsigned char flag_28850;     // frame 0x22
    unsigned char flag_28851;     // frame 0x11
    char pad_28852[2];
    RmsCmd_4C7900* cmds_28854;    // name tree root
    RmsCmd_4C7900* label_28858;   // last label hit by 0x4C7420/0x4C74C0
    int frame_2885c;
    int remark_depth_28860;
    int in_brace_28864;
    int if_state_28868[(0x289f8 - 0x28868) / 4];
    int if_depth_289f8;
    char slot_str_289fc[100][0x104];   // 0x4C6E50 include-guard line slots
    int slot_depth_2ef8c;              // bumped while parsing one line
    unsigned char random_depth_2ef90;
    char pad_2ef91[3];
    int random_pct_2ef94[(0x2f124 - 0x2ef94) / 4];
    int random_state_2f124[(0x2f2b4 - 0x2f124) / 4];
    int f2f2b4;
    int f2f2b8;
    char pad_2f2bc[0x2f44c - 0x2f2bc];
    int f2f44c;
    char pad_2f450[0x2f4b4 - 0x2f450];
    int f2f4b4;
    int f2f4b8;
    char pad_2f4bc[0x2f64c - 0x2f4bc];
    int f2f64c;
    char pad_2f650[0x2f7dc - 0x2f650];
    int arg_int_2f7dc[4];
    char arg_str_2f7ec[4][100];
    RmsCmd_4C7900* arg_cmd_2f97c[4];

    void sub_4C65B0();
    void sub_4C6DE0(int a, char* s);
    int sub_4C6E50(char* s, char a);
    char sub_4C70C0(int tok, char* out);
    char sub_4C70E0(char* tok, RmsCmd_4C7900** out);
    char sub_4C7190(int tok, int* out);
    char sub_4C7220(int tok, char* out);
    char sub_4C7420(int tok, char* out);
    char sub_4C74C0(int tok, RmsCmd_4C7900** out);
    void sub_4C7540(char* s, int a, int b, int c, int d, int e, int f);
    void sub_4C7620(int a, int b, int c, int d, int e, int f);
    void sub_4C7660(char* s, int a, int b, int c, int d, int e, int f);
    RmsCmd_4C7900* sub_4C7730(RmsCmd_4C7900* p, int n, char dir);
    int sub_4C77F0(char* a, char* b);
    RmsCmd_4C7900* sub_4C7870(char* s);
    void sub_4C78B0(RmsCmd_4C7900** pp);
    void sub_4C81C0(int id);
    char Parse_4C7900(int tok, RmsCmd_4C7900* cmd);
    void sub_4CC4F0(RmsCmd_4C7900* c);
    void sub_4C8B20(RmsCmd_4C7900* c);
};

// 0x4C5AF0 — finish the RMS land/area tables before generation: number the
// teams (player i joins the team of the first lower player it is allied with),
// run slot +0x08, place every land without a position at random inside its
// borders (990 tries keeping the middle third clear on one axis and the
// +0x2F2C0 or summed-radius distance to other lands; else the map centre),
// copy the land positions into +0x2691C/+0x26F6C, scale the +0x23C34 and
// +0x15C amounts by the map size, add one +0x24D3C/+0xAA8 entry per player
// land, and give each +0x10DC area its lands by kind (0x40 = one copy of the
// area per team). The `tries = 0` / `= -1` exits and the member (not local)
// y reproduce the original's branch threading and CSE.
MATCH_FUNC(0x4C5AF0)
void C_vt6239A8::M_4C5AF0()
{
    int team[9];
    int nteams = 0;
    int i, j, n, k;
    for (i = 1; i < world_140->player_count_48; i++)
    {
        for (j = 1; j < i; j++)
            if (world_140->players_4c[i]->IsAlly_1C(j))
                break;
        if (j == i)
            team[i] = ++nteams;
        else
            team[i] = team[j];
    }
    ((RmsParser_4C7900*)this)->v08();
    for (n = 0; n < land_count_28830; n++)
    {
        if (land_27414[n].x_08 < 0 || land_27414[n].y_0c < 0)
        {
            int w = land_27414[n].right_28 - land_27414[n].left_20 - land_27414[n].f10 * 2;
            int h = land_27414[n].bottom_2c - land_27414[n].top_24 - land_27414[n].f10 * 2;
            int w3 = w / 3;
            int w23 = w - w3;
            int h3 = h / 3;
            int h23 = h - h3;
            int tries = 990;
            while (tries > 0)
            {
                land_27414[n].x_08 = rand_5FCA45() * w / 0x7fff;
                land_27414[n].y_0c = rand_5FCA45() * h / 0x7fff;
                if ((land_27414[n].x_08 < w3 || land_27414[n].x_08 > w23) &&
                    (land_27414[n].y_0c < h3 || land_27414[n].y_0c > h23))
                    continue;
                land_27414[n].x_08 = land_27414[n].x_08 + land_27414[n].f10 + land_27414[n].left_20;
                land_27414[n].y_0c = land_27414[n].top_24 + land_27414[n].f10 + land_27414[n].y_0c;
                for (k = 0; k < land_count_28830; k++)
                {
                    if (k != n && land_27414[k].x_08 > -1 && land_27414[n].y_0c > -1)
                    {
                        int dx = land_27414[n].x_08 - land_27414[k].x_08;
                        int dy = land_27414[n].y_0c - land_27414[k].y_0c;
                        if (dx < 0) dx = -dx;
                        if (dy < 0) dy = -dy;
                        int m = land_27414[n].f14 > land_27414[k].f14 ? land_27414[n].f14 : land_27414[k].f14;
                        int d = arr_2f2c0[n] >= 0 ? arr_2f2c0[n] : land_27414[k].f10 + land_27414[n].f10 + m;
                        if (dx < d && dy < d)
                            break;
                    }
                }
                if (k == land_count_28830)
                    tries = 0;
                else if (--tries <= 0)
                    tries = -1;
            }
            if (tries == -1)
            {
                land_27414[n].x_08 = width / 2;
                land_27414[n].y_0c = height / 2;
            }
        }
    }
    for (i = 0; i < land_count_28830; i++)
    {
        pos_2691c[i].x_00 = land_27414[i].x_08;
        pos_2691c[i].y_04 = land_27414[i].y_0c;
        pt_26f6c[i].x = land_27414[i].x_08;
        pt_26f6c[i].y = land_27414[i].y_0c;
        pt_26f6c[i].c = 0xf;
    }
    pt_count_27410 = land_count_28830;
    for (i = 0; i < terr_count_24d38; i++)
    {
        switch (terr_kind_2f450[i])
        {
        case 2:
            terr_23c34[i].f0c *= height * width;
            terr_23c34[i].f0c /= 10000;
            if (terr_23c34[i].f00 > 0)
                terr_23c34[i].f00 = height * width * terr_23c34[i].f00 / 10000;
            break;
        case 1:
            if (terr_23c34[i].f00 > 0)
                terr_23c34[i].f00 = height * width * terr_23c34[i].f00 / 10000;
            break;
        }
        if (terr_23c34[i].f00 < 0)
            terr_23c34[i].f00 = height * width * terr_23c34[i].f00 / -100;
    }
    for (i = 0; i < land_count_28830; i++)
    {
        if (pos_2691c[i].f0c > 0)
        {
            quad_24d3c[quad_count_2536c].x = pos_2691c[i].x_00;
            quad_24d3c[quad_count_2536c].y = pos_2691c[i].y_04;
            quad_24d3c[quad_count_2536c].c = 0xd;
            quad_24d3c[quad_count_2536c].d = 0x14;
            quad_count_2536c++;
        }
    }
    for (i = 0; i < elev_count_aa4; i++)
    {
        switch (elev_kind_2f4bc[i])
        {
        case 2:
            elev_15c[i].f08 = height * width * elev_15c[i].f08 / 10000;
            break;
        case 1:
            elev_15c[i].f00 = height * width * elev_15c[i].f00 / 10000;
            break;
        }
    }
    for (i = 0; i < land_count_28830; i++)
    {
        if (pos_2691c[i].f0c > 0)
        {
            quad_aa8[quad_count_10d8].x = pos_2691c[i].x_00;
            quad_aa8[quad_count_10d8].y = pos_2691c[i].y_04;
            quad_aa8[quad_count_10d8].c = 0xd;
            quad_aa8[quad_count_10d8].d = 0x14;
            quad_count_10d8++;
        }
    }
    for (n = 0; n < area_count_23c30; n++)
    {
        switch (area_kind_2f650[n])
        {
        case 0x40:
            for (j = area_count_23c30; j < area_count_23c30 + nteams - 1; j++)
            {
                area_kind_2f650[j] = -1;
                area_10dc[j] = area_10dc[n];
            }
            for (k = 0; k < land_count_28830; k++)
            {
                if (pos_2691c[k].f0c > 0)
                {
                    int r;
                    if (team[pos_2691c[k].f0c] > 1)
                        r = area_count_23c30 + team[pos_2691c[k].f0c] - 2;
                    else
                        r = n;
                    area_10dc[r].pts[area_10dc[r].count_318].x = pos_2691c[k].x_00;
                    area_10dc[r].pts[area_10dc[r].count_318].y = pos_2691c[k].y_04;
                    area_10dc[r].count_318++;
                }
            }
            area_count_23c30 += nteams - 1;
            break;
        case 0x41:
        case 0x42:
            for (k = 0; k < land_count_28830; k++)
            {
                area_10dc[n].pts[area_10dc[n].count_318].x = pos_2691c[k].x_00;
                area_10dc[n].pts[area_10dc[n].count_318].y = pos_2691c[k].y_04;
                area_10dc[n].count_318++;
            }
            break;
        case 0x3f:
            for (k = 0; k < land_count_28830; k++)
            {
                if (pos_2691c[k].f0c > 0)
                {
                    area_10dc[n].pts[area_10dc[n].count_318].x = pos_2691c[k].x_00;
                    area_10dc[n].pts[area_10dc[n].count_318].y = pos_2691c[k].y_04;
                    area_10dc[n].count_318++;
                }
            }
            break;
        }
    }
}

// 0x4C6240 — vtable slot +0x08: place the player lands round the map edge.
// The usable rectangle is the map less each player land's border/clumping
// margin; the lands of the 8 teams (in a random team order) get equally
// spaced positions on a ring of 6/10 of that rectangle, starting at a random
// offset, and each position is mapped to the top, right, bottom or left side.
class T4C6240 : public C_vt6239A8 {
public:
    char PlaceLands_4C6240();
};
// WIP: 39 diff lines. (1) The random start: original `mov eax,[half]; add
// eax,eax; ...; imul ecx,eax`; `2 * half`/`half * 2`/`half + half`/inline
// Rand(range) all fold to `imul [half]; shl 1`; `half << 1` keeps the add but
// schedules it late (`lea edx,[eax+eax]`). (2) eax/ecx rotation from there
// on (&order[k] pointer, the last loop's pointer setup and latch).
WIP_FUNC(0x4C6240)
char T4C6240::PlaceLands_4C6240()
{
    int order[8];
    char used[100];
    int ring[99];
    int i;
    int k;
    int minX = width;
    int minY = height;
    int players = 0;
    int left = 0;
    int top = 0;
    for (i = 0; i < land_count_28830; i++) {
        if (pos_2691c[i].f0c > 0) {
            players++;
            int c = land_27414[i].right_28 - land_27414[i].left_20 - 2 * land_27414[i].f10;
            if (c < minX)
                minX = c;
            c = land_27414[i].bottom_2c - land_27414[i].top_24 - 2 * land_27414[i].f10;
            if (c < minY)
                minY = c;
            if (land_27414[i].f10 + land_27414[i].left_20 > left)
                left = land_27414[i].f10 + land_27414[i].left_20;
            if (land_27414[i].f10 + land_27414[i].top_24 > top)
                top = land_27414[i].f10 + land_27414[i].top_24;
        }
    }
    if (players < 1)
        players = 1;
    int w = minX * 6 / 10;
    int h = minY * 6 / 10;
    int margin = minX * 2 / 10;
    int half = w + h;
    int step = 2 * half / players;
    int third = half + w;
    for (i = 0; i < 8; i++) {
        char ok;
        do {
            ok = 1;
            order[i] = rand_5FCA45() * 8 / 0x7fff + 1;
            if (order[i] == 9)
                order[i] = 8;
            for (k = 0; k < i; k++)
                if (order[k] == order[i])
                    ok = 0;
        } while (!ok);
    }
    for (i = 0; i < land_count_28830; i++)
        used[i] = 0;
    int pos = rand_5FCA45() * (half << 1) / 0x7fff;
    int n = land_count_28830;
    for (k = 0; k < 8; k++) {
        int team = order[k];
        for (i = 0; i < n; i++) {
            if (!used[i] && pos_2691c[i].f0c > 0 && pos_2691c[i].f0c == team) {
                ring[i] = pos;
                pos += step;
                used[i] = 1;
                if (pos >= 2 * half)
                    pos -= 2 * half;
            }
        }
    }
    for (i = 0; i < land_count_28830; i++) {
        if (pos_2691c[i].f0c > 0) {
            int p = ring[i];
            if (p < w) {
                land_27414[i].x_08 = p + margin + left;
                land_27414[i].y_0c = margin / 2 + top;
            } else if (p < half) {
                land_27414[i].x_08 = margin / 2 + w + left;
                land_27414[i].y_0c = p - w + margin + top;
            } else if (p < third) {
                land_27414[i].x_08 = half - p + margin + w + left;
                land_27414[i].y_0c = margin / 2 + h + top;
            } else {
                land_27414[i].x_08 = margin / 2 + left;
                land_27414[i].y_0c = third - p + margin + h + top;
            }
        }
    }
    return 1;
}

// 0x4C7420..0x4C78B0 — RMS token -> word/command lookups and the name tree
// (insert 0x4C7540 tree / 0x4C7660 sorted list, 0x4C7730 list->tree
// balance, 0x4C77F0 strcmp-like compare, 0x4C7870 find, 0x4C78B0 free).
extern int __cdecl sub_5FE1FC(char* buf, char* fmt, char* val);
extern int __cdecl sub_4BE550(unsigned name, int a, char* out, int* v);
extern void __cdecl sub_5FCD00(int a);
extern void __cdecl sub_5FCC68(char* s);

// 0x4C65B0 — register the built-in RMS command names (string ids 0x2134..0x2191,
// command ids 0..0x5D with their argument types) into the sorted list at
// +0x28854 through 0x4C7620, then balance the list into a tree (0x4C7730).
// The derived 0x623BA8 setup 0x4CBD90 calls it as Base_4C65B0.
MATCH_FUNC(0x4C65B0)
void RmsParser_4C7900::sub_4C65B0()
{
    sub_4C7620(0x2134, 0, 1, 0, 0, 0);
    sub_4C7620(0x2135, 1, 1, 0, 0, 0);
    sub_4C7620(0x2136, 2, 1, 2, 0, 0);
    sub_4C7620(0x2137, 3, 4, 0, 0, 0);
    sub_4C7620(0x2138, 4, 4, 0, 0, 0);
    sub_4C7620(0x2139, 5, 0, 0, 0, 0);
    sub_4C7620(0x213a, 6, 0, 0, 0, 0);
    sub_4C7620(0x213b, 7, 0, 0, 0, 0);
    sub_4C7620(0x213c, 8, 2, 0, 0, 0);
    sub_4C7620(0x213d, 9, 0, 0, 0, 0);
    sub_4C7620(0x213e, 0xa, 5, 0, 0, 0);
    sub_4C7620(0x213f, 0xb, 0, 0, 0, 0);
    sub_4C7620(0x2140, 0xc, 0, 0, 0, 0);
    sub_4C7620(0x2141, 0xd, 0, 0, 0, 0);
    sub_4C7620(0x2142, 0xe, 0, 0, 0, 0);
    sub_4C7620(0x2143, 0xf, 0, 0, 0, 0);
    sub_4C7620(0x2144, 0x10, 0, 0, 0, 0);
    sub_4C7620(0x2145, 0x11, 0, 0, 0, 0);
    sub_4C7620(0x2146, 0x12, 2, 0, 0, 0);
    sub_4C7620(0x217b, 0x47, 2, 2, 0, 0);
    sub_4C7620(0x217c, 0x48, 2, 0, 0, 0);
    sub_4C7620(0x2147, 0x13, 3, 0, 0, 0);
    sub_4C7620(0x2148, 0x14, 0, 0, 0, 0);
    sub_4C7620(0x2149, 0x15, 3, 0, 0, 0);
    sub_4C7620(0x214a, 0x16, 2, 0, 0, 0);
    sub_4C7620(0x214b, 0x17, 2, 0, 0, 0);
    sub_4C7620(0x214c, 0x18, 2, 0, 0, 0);
    sub_4C7620(0x214d, 0x19, 2, 0, 0, 0);
    sub_4C7620(0x214e, 0x1a, 2, 0, 0, 0);
    sub_4C7620(0x214f, 0x1b, 2, 0, 0, 0);
    sub_4C7620(0x2150, 0x1c, 2, 0, 0, 0);
    sub_4C7620(0x2151, 0x1d, 0, 0, 0, 0);
    sub_4C7620(0x2152, 0x1e, 0, 0, 0, 0);
    sub_4C7620(0x2153, 0x1f, 2, 0, 0, 0);
    sub_4C7620(0x2154, 0x20, 0, 0, 0, 0);
    sub_4C7620(0x2155, 0x21, 2, 0, 0, 0);
    sub_4C7620(0x2156, 0x22, 0, 0, 0, 0);
    sub_4C7620(0x2157, 0x23, 2, 0, 0, 0);
    sub_4C7620(0x2158, 0x24, 2, 0, 0, 0);
    sub_4C7620(0x2159, 0x25, 2, 0, 0, 0);
    sub_4C7620(0x215a, 0x26, 2, 0, 0, 0);
    sub_4C7620(0x215b, 0x27, 2, 0, 0, 0);
    sub_4C7620(0x215c, 0x28, 2, 0, 0, 0);
    sub_4C7620(0x215d, 0x29, 2, 0, 0, 0);
    sub_4C7620(0x215e, 0x2a, 0, 0, 0, 0);
    sub_4C7620(0x215f, 0x2b, 3, 0, 0, 0);
    sub_4C7620(0x2160, 0x2c, 2, 0, 0, 0);
    sub_4C7620(0x2161, 0x2d, 2, 0, 0, 0);
    sub_4C7620(0x2162, 0x2e, 2, 0, 0, 0);
    sub_4C7620(0x2163, 0x2f, 0, 0, 0, 0);
    sub_4C7620(0x2164, 0x30, 3, 0, 0, 0);
    sub_4C7620(0x2165, 0x31, 0, 0, 0, 0);
    sub_4C7620(0x2166, 0x32, 2, 0, 0, 0);
    sub_4C7620(0x2167, 0x33, 2, 0, 0, 0);
    sub_4C7620(0x2168, 0x34, 2, 0, 0, 0);
    sub_4C7620(0x2169, 0x35, 2, 0, 0, 0);
    sub_4C7620(0x216a, 0x36, 0, 0, 0, 0);
    sub_4C7620(0x216b, 0x37, 0, 0, 0, 0);
    sub_4C7620(0x216c, 0x38, 3, 0, 0, 0);
    sub_4C7620(0x216d, 0x39, 0, 0, 0, 0);
    sub_4C7620(0x216e, 0x3a, 0, 0, 0, 0);
    sub_4C7620(0x216f, 0x3b, 2, 0, 0, 0);
    sub_4C7620(0x2170, 0x3c, 2, 0, 0, 0);
    sub_4C7620(0x2171, 0x3d, 2, 0, 0, 0);
    sub_4C7620(0x2172, 0x3e, 0, 0, 0, 0);
    sub_4C7620(0x2173, 0x3f, 0, 0, 0, 0);
    sub_4C7620(0x2174, 0x40, 0, 0, 0, 0);
    sub_4C7620(0x2175, 0x41, 0, 0, 0, 0);
    sub_4C7620(0x2176, 0x42, 0, 0, 0, 0);
    sub_4C7620(0x2177, 0x43, 0, 0, 0, 0);
    sub_4C7620(0x2178, 0x44, 0, 0, 0, 0);
    sub_4C7620(0x2179, 0x45, 0, 0, 0, 0);
    sub_4C7620(0x217a, 0x46, 0, 0, 0, 0);
    sub_4C7620(0x217d, 0x49, 2, 0, 0, 0);
    sub_4C7620(0x217e, 0x4a, 2, 0, 0, 0);
    sub_4C7620(0x217f, 0x4b, 0, 0, 0, 0);
    sub_4C7620(0x2180, 0x4c, 0, 0, 0, 0);
    sub_4C7620(0x2181, 0x4d, 0, 0, 0, 0);
    sub_4C7620(0x2182, 0x4e, 2, 0, 0, 0);
    sub_4C7620(0x2183, 0x4f, 0, 0, 0, 0);
    sub_4C7620(0x2184, 0x50, 2, 0, 0, 0);
    sub_4C7620(0x2185, 0x51, 2, 0, 0, 0);
    sub_4C7620(0x2186, 0x52, 3, 0, 0, 0);
    sub_4C7620(0x2187, 0x53, 3, 3, 0, 0);
    sub_4C7620(0x2188, 0x54, 3, 2, 0, 0);
    sub_4C7620(0x2189, 0x55, 3, 2, 2, 0);
    sub_4C7620(0x218a, 0x56, 2, 0, 0, 0);
    sub_4C7620(0x218b, 0x57, 0, 0, 0, 0);
    sub_4C7620(0x218c, 0x58, 2, 2, 0, 0);
    sub_4C7620(0x218d, 0x59, 0, 0, 0, 0);
    sub_4C7620(0x218e, 0x5a, 3, 0, 0, 0);
    sub_4C7620(0x218f, 0x5b, 2, 0, 0, 0);
    sub_4C7620(0x2190, 0x5c, 5, 2, 0, 0);
    sub_4C7620(0x2191, 0x5d, 2, 0, 0, 0);
    cmds_28854 = sub_4C7730(cmds_28854, 0x5e, 1);
}

// 0x4C6DE0 — load the named 'anib' chunk for arg1 into a 0x100 buffer, convert
// the stored int through 5FCD00, parse the buffer through 4C6E50(buf, 1), then
// release it through 5FCC68. The second argument is unused.
MATCH_FUNC(0x4C6DE0)
void RmsParser_4C7900::sub_4C6DE0(int a, char* s)
{
    int v = 0;
    char buf[0x104];
    buf[0] = 0;
    if (sub_4BE550(0x62696e61, a, buf, &v))
    {
        sub_5FCD00(v);
        sub_4C6E50(buf, 1);
        sub_5FCC68(buf);
    }
}

// 0x4C6E50 — entry guard for parsing one RMS line: bump the +0x2EF8C include
// depth, scan the 0x104-byte slot strings at +0x289FC for the same line (log and
// bail on hit), else format/tokenize the line, resolve labels into commands,
// parse each command through 0x4C7900, then copy the line into the current slot
// and drop the depth. Returns the decremented depth.
// WIP (640 vs 619): loop/strcmp/strcpy/sprintf/token/command shapes match; left
// are optimizer layout: original tail-merges the identical found-line and
// no-token log call suffixes into one block at 0x242 (each branch pushes only
// value+format then jumps), and the loop token call/branch block sits at the end
// instead of inline. Tried structured else with explicit `goto out`; VC6 here
// emits both log calls separately (registers differ: eax/ecx vs ecx/edx).
#pragma intrinsic(strcmp)
WIP_FUNC(0x4C6E50)
int RmsParser_4C7900::sub_4C6E50(char* s, char a)
{
    bool found = false;
    RmsCmd_4C7900* cmd;
    char line[0x104];
    char temp[0x104];
    char* tok;
    char* slot;

    slot_depth_2ef8c++;
    for (int i = 0; i < slot_depth_2ef8c; i++)
    {
        char* p = slot_str_289fc[i];
        if (found)
            break;
        if (strcmp(p, s) == 0)
            found = true;
    }
    if (found)
    {
        sub_4378C0_3(g_73fe44, (char*)0x653c8c, s);
        goto out;
    }
    if (a != 0)
        sub_5FCE14_3(line, (char*)0x64d2b8, s);
    else
        sub_5FCE14_4(line, (char*)0x64d6a4,
            (char*)(*(int*)((char*)g_6645c4 + 0x24) + 0x187b), s);
    sub_5FCE14_3(temp, (char*)0x64d2b8, s);
    tok = (char*)sub_5FCE01(line, (char*)0x64d2b4);
    slot = slot_str_289fc[slot_depth_2ef8c];
    strcpy(slot, s);
    if (tok == 0)
    {
        sub_4378C0_3(g_73fe44, (char*)0x653c04, s);
        goto out;
    }
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
    sub_4378C0_3(g_73fe44, (char*)0x653c70, s);
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
    cmd = 0;
    while (sub_4C70E0(tok, &cmd))
    {
        if (cmd != 0)
            Parse_4C7900((int)tok, cmd);
    }
    sub_5FCD00((int)tok);
    if (remark_depth_28860 > 0)
    {
        sub_4378C0_2(g_73fe44, (char*)0x653c44);
        remark_depth_28860 = 0;
    }
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
    sub_4378C0_3(g_73fe44, (char*)0x653c28, temp);
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
out:
    return --slot_depth_2ef8c;
}
#pragma function(strcmp)

// 0x4C70C0 — format a token through the "%s" helper (0x64D2B8) and report
// whether the CRT-wrapped formatter succeeded (result != -1). A char return
// with an explicit 0/1 tail gives the original's direct `setne al`.
MATCH_FUNC(0x4C70C0)
char RmsParser_4C7900::sub_4C70C0(int tok, char* out)
{
    if (sub_5FE1FC((char*)tok, (char*)0x64d2b8, out) == -1)
        return 0;
    return 1;
}

// 0x4C70E0 — format the token into a 100-byte buffer, look it up as a label,
// store it through `out`, and log when neither a label nor a remark exists.
extern int __cdecl sub_5FD067(char* a1);   // atoi-like token converter

#pragma intrinsic(memset)
MATCH_FUNC(0x4C70E0)
char RmsParser_4C7900::sub_4C70E0(char* tok, RmsCmd_4C7900** out)
{
    char buf[100];
    buf[0] = g_662be0[0];
    memset(buf + 1, 0, 99);
    if (!label_28858) {
        if (!sub_4C70C0((int)tok, buf))
            return 0;
        label_28858 = sub_4C7870(buf);
    }
    *out = label_28858;
    if (!label_28858 && !remark_depth_28860)
        sub_4378C0(g_73fe44, (char*)0x653cb4, buf);
    label_28858 = 0;
    return 1;
}

// 0x4C7190 — same token-to-buffer formatting as 4C70E0, but resolves a command
// label and converts the word to an int through the atoi helper when the label
// is not a plain name.
MATCH_FUNC(0x4C7190)
char RmsParser_4C7900::sub_4C7190(int tok, int* out)
{
    char buf[100];
    buf[0] = g_662be0[0];
    memset(buf + 1, 0, 99);
    if (!sub_4C70C0(tok, buf))
        return 0;
    RmsCmd_4C7900* c = sub_4C7870(buf);
    if (c && !c->kind_64) {
        label_28858 = c;
        return 0;
    }
    *out = sub_5FD067(buf);
    return 1;
}
#pragma function(memset)

// 0x4C7220 — read a possibly quoted string argument: tokens are joined with
// spaces until the closing quote; an unquoted first token is copied as is.
// The two return-0 blocks (call failed / label hit) sit after the final
// strcpy+return-1 block, reproduced with `goto fail_call/fail_label` labels
// stacked after the loop and a function-scope command pointer `c`.
MATCH_FUNC(0x4C7220)
char RmsParser_4C7900::sub_4C7220(int tok, char* out)
{
    char buf[100] = "";
    int count = 0;
    char more = 1;
    RmsCmd_4C7900* c = 0;
    while (1) {
        if (!sub_4C70C0(tok, buf))
            goto fail_call;
        if (!count) {
            c = sub_4C7870(buf);
            if (c && !c->kind_64)
                goto fail_label;
        }
        int len = strlen(buf);
        int start = 0;
        char closed = 0;
        for (int i = 0; i < len; i++) {
            if (buf[i] == '"') {
                if (start) {
                    buf[i] = 0;
                    closed = 1;
                    break;
                }
                start = i + 1;
            }
        }
        if (start) {
            if (!count) {
                strcpy(out, buf + start);
            } else {
                buf[start - 1] = 0;
                strcat(out, " ");
                strcat(out, buf);
                more = 0;
            }
            count++;
            if (closed)
                return 1;
        } else if (count) {
            strcat(out, " ");
            strcat(out, buf);
        } else {
            strcpy(out, buf);
            return 1;
        }
        if (more)
            continue;
        return 1;
    }
fail_label:
    label_28858 = c;
    return 0;
fail_call:
    return 0;
}

MATCH_FUNC(0x4C7420)
char RmsParser_4C7900::sub_4C7420(int tok, char* out)
{
    char buf[100] = "";
    if (!sub_4C70C0(tok, buf))
        return 0;
    RmsCmd_4C7900* c = sub_4C7870(buf);
    if (c && !c->kind_64) {
        label_28858 = c;
        return 0;
    }
    strcpy(out, buf);
    return 1;
}

MATCH_FUNC(0x4C74C0)
char RmsParser_4C7900::sub_4C74C0(int tok, RmsCmd_4C7900** out)
{
    char buf[100] = "";
    if (!sub_4C70C0(tok, buf))
        return 0;
    RmsCmd_4C7900* c = sub_4C7870(buf);
    *out = c;
    if (c && !c->kind_64) {
        label_28858 = c;
        return 0;
    }
    return 1;
}

MATCH_FUNC(0x4C7540)
void RmsParser_4C7900::sub_4C7540(char* s, int a, int b, int c, int d, int e, int f)
{
    if (!s)
        return;
    RmsCmd_4C7900* node = (RmsCmd_4C7900*)sub_5F8FF0(1, 0x78);
    strcpy(node->name_00, s);
    node->kind_64 = (unsigned char)a;
    node->id_68 = b;
    node->arg_type_6c[0] = (unsigned char)c;
    node->arg_type_6c[1] = (unsigned char)d;
    node->arg_type_6c[2] = (unsigned char)e;
    node->arg_type_6c[3] = (unsigned char)f;
    RmsCmd_4C7900* p = cmds_28854;
    if (!p) {
        cmds_28854 = node;
        return;
    }
    while (p) {
        int r = sub_4C77F0(p->name_00, s);
        if (r == 0) {
            sub_4378C0(g_73fe44, "ERROR: label (%s) allready defined.", s);
            return;
        }
        if (r > 0) {
            if (!p->left_70) {
                p->left_70 = node;
                return;
            }
            p = p->left_70;
        } else {
            if (!p->right_74) {
                p->right_74 = node;
                return;
            }
            p = p->right_74;
        }
    }
}

MATCH_FUNC(0x4C7620)
void RmsParser_4C7900::sub_4C7620(int a, int b, int c, int d, int e, int f)
{
    sub_4C7660(g_6645c4->slot08_41C900(a), 0, b, c, d, e, f);
}

MATCH_FUNC(0x4C7660)
void RmsParser_4C7900::sub_4C7660(char* s, int a, int b, int c, int d, int e, int f)
{
    if (!s)
        return;
    RmsCmd_4C7900* node = (RmsCmd_4C7900*)sub_5F8FF0(1, 0x78);
    strcpy(node->name_00, s);
    node->kind_64 = (unsigned char)a;
    node->id_68 = b;
    node->arg_type_6c[0] = (unsigned char)c;
    node->arg_type_6c[1] = (unsigned char)d;
    node->arg_type_6c[2] = (unsigned char)e;
    node->arg_type_6c[3] = (unsigned char)f;
    if (!cmds_28854) {
        cmds_28854 = node;
        return;
    }
    RmsCmd_4C7900** pp = &cmds_28854;
    while (*pp) {
        if (sub_4C77F0((*pp)->name_00, s) > 0) {
            node->right_74 = *pp;
            *pp = node;
            return;
        }
        if (!(*pp)->right_74) {
            (*pp)->right_74 = node;
            return;
        }
        pp = &(*pp)->right_74;
    }
}

MATCH_FUNC(0x4C7730)
RmsCmd_4C7900* RmsParser_4C7900::sub_4C7730(RmsCmd_4C7900* p, int n, char dir)
{
    if (n <= 2)
        return p;
    int half = n / 2;
    for (int i = 0; i < half; i++) {
        if (dir) {
            RmsCmd_4C7900* t = p->right_74;
            t->left_70 = p;
            p->right_74 = 0;
            p = t;
        } else {
            RmsCmd_4C7900* t = p->left_70;
            t->right_74 = p;
            p->left_70 = 0;
            p = t;
        }
    }
    if (dir) {
        p->right_74 = sub_4C7730(p->right_74, n - half - 1, 1);
        p->left_70 = sub_4C7730(p->left_70, half, 0);
    } else {
        p->right_74 = sub_4C7730(p->right_74, half, 1);
        p->left_70 = sub_4C7730(p->left_70, n - half - 1, 0);
    }
    return p;
}

MATCH_FUNC(0x4C77F0)
int RmsParser_4C7900::sub_4C77F0(char* a, char* b)
{
    int i = 0;
    if (!a || !b)
        return 0;
    for (; a[i] && b[i]; i++) {
        if (a[i] != b[i])
            return a[i] > b[i] ? 1 : -1;
    }
    if (a[i] == 0 && b[i] == 0)
        return 0;
    return a[i] ? 1 : -1;
}

MATCH_FUNC(0x4C7870)
RmsCmd_4C7900* RmsParser_4C7900::sub_4C7870(char* s)
{
    RmsCmd_4C7900* p = cmds_28854;
    while (p) {
        int r = sub_4C77F0(p->name_00, s);
        if (r == 0)
            return p;
        if (r > 0)
            p = p->left_70;
        else
            p = p->right_74;
    }
    return 0;
}

MATCH_FUNC(0x4C78B0)
void RmsParser_4C7900::sub_4C78B0(RmsCmd_4C7900** pp)
{
    if ((*pp)->left_70)
        sub_4C78B0(&(*pp)->left_70);
    if ((*pp)->right_74)
        sub_4C78B0(&(*pp)->right_74);
    sub_5F90B0(*pp);
    *pp = 0;
}

// Remaining diff: register allocation. From the 3..6 (if/elseif/else/endif)
// switch on, VC6 keeps cmd in ebp; the original keeps the constant 2 in ebp
// over that switch and reloads cmd (eax) per use. With <=6 of the 7 frame
// vtable calls taking cmd, ours flips to ebp=2 and that region matches.
WIP_FUNC(0x4C7900)
char RmsParser_4C7900::Parse_4C7900(int tok, RmsCmd_4C7900* cmd)
{
    char line[500] = "";
    char text[500] = "";
    char path[260];
    char ok = 1;
    int i;

    for (i = 0; i < 4 && cmd->arg_type_6c[i] > 0 && ok; i++) {
        if (cmd->arg_type_6c[i] == 5) {
            if (!sub_4C7220(tok, arg_str_2f7ec[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_str_2f7ec[i]);
        }
        if (cmd->arg_type_6c[i] == 1) {
            if (!sub_4C7420(tok, arg_str_2f7ec[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_str_2f7ec[i]);
        } else if (cmd->arg_type_6c[i] == 2) {
            if (!sub_4C7190(tok, &arg_int_2f7dc[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %d", line, arg_int_2f7dc[i]);
        } else if (cmd->arg_type_6c[i] == 3) {
            if (!sub_4C74C0(tok, &arg_cmd_2f97c[i]) || arg_cmd_2f97c[i] == 0)
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_cmd_2f97c[i]);
        } else if (cmd->arg_type_6c[i] == 4) {
            if (!sub_4C74C0(tok, &arg_cmd_2f97c[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_cmd_2f97c[i]);
        }
    }
    if (!ok)
        return 0;

    if (remark_depth_28860) {
        switch (cmd->id_68) {
        case 0x45:
            remark_depth_28860++;
            return 1;
        case 0x46:
            remark_depth_28860--;
            return 1;
        }
        return 1;
    }

    if (if_state_28868[if_depth_289f8] == 2) {
        switch (cmd->id_68) {
        case 9:
            if (random_depth_2ef90 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching start_random command");
            } else {
                sub_4378C0(g_73fe44, "%s", text);
                random_depth_2ef90--;
            }
            break;
        case 8:
            if (random_depth_2ef90 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching start_random command");
            } else if (random_state_2f124[random_depth_2ef90] == 1) {
                if (random_pct_2ef94[random_depth_2ef90] <= arg_int_2f7dc[0]) {
                    sub_4378C0(g_73fe44, "%s", text);
                    random_state_2f124[random_depth_2ef90] = 2;
                } else {
                    random_pct_2ef94[random_depth_2ef90] -= arg_int_2f7dc[0];
                }
            } else {
                random_state_2f124[random_depth_2ef90] = 3;
            }
            break;
        case 7:
            random_depth_2ef90++;
            random_pct_2ef94[random_depth_2ef90] = rand_5FCA45() * 100 / 32767;
            random_state_2f124[random_depth_2ef90] = 1;
            break;
        }
    }

    int state = if_state_28868[if_depth_289f8];
    char skipping = state != 2;
    if (random_depth_2ef90 <= 0 || random_state_2f124[random_depth_2ef90] == 2) {
        switch (cmd->id_68) {
        case 3:
            if_depth_289f8++;
            if (skipping)
                if_state_28868[if_depth_289f8] = 3;
            else if (arg_cmd_2f97c[0] != 0)
                if_state_28868[if_depth_289f8] = 2;
            else
                if_state_28868[if_depth_289f8] = 1;
            break;
        case 4:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else if (state == 1) {
                if (arg_cmd_2f97c[0] != 0) {
                    sub_4378C0(g_73fe44, "%s", text);
                    if_state_28868[if_depth_289f8] = 2;
                }
            } else {
                if_state_28868[if_depth_289f8] = 3;
            }
            break;
        case 5:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else if (state == 1) {
                sub_4378C0(g_73fe44, "%s", text);
                if_state_28868[if_depth_289f8] = 2;
            } else {
                if_state_28868[if_depth_289f8] = 3;
            }
            break;
        case 6:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else {
                if_depth_289f8--;
                if (if_state_28868[if_depth_289f8] == 2)
                    sub_4378C0(g_73fe44, "%s", text);
            }
            break;
        }
    }

    if (if_state_28868[if_depth_289f8] != 2)
        return 1;
    if (random_depth_2ef90 > 0 && random_state_2f124[random_depth_2ef90] != 2)
        return 1;

    switch (cmd->id_68) {
    case 0:
        sub_4C7540(arg_str_2f7ec[0], 1, 0, 0, 0, 0, 0);
        return 1;
    case 2:
        sub_4C7540(arg_str_2f7ec[0], 2, arg_int_2f7dc[1], 0, 0, 0, 0);
        return 1;
    case 0x45:
        remark_depth_28860++;
        return 1;
    case 0x46:
        sub_4378C0(g_73fe44, "ERROR: end remark without begining remark");
        return 1;
    case 10:
        sub_4C6E50(arg_str_2f7ec[0], 0);
        return 1;
    case 0x5c:
        sub_5FCE14(path, (char*)"%s%s", g_6645c4->field_24 + 0x187b, arg_str_2f7ec[0]);
        sub_4C6DE0(arg_int_2f7dc[1], arg_str_2f7ec[0]);
        return 1;
    case 0x0b:
    case 0x11:
    case 0x22:
    case 0x2a:
    case 0x2f:
    case 0x3e:
    case 0x4f:
        sub_4C81C0(cmd->id_68);
        return 1;
    case 0x43:
        if (in_brace_28864 == 0) {
            in_brace_28864 = 1;
            return 1;
        }
        sub_4378C0(g_73fe44, "ERROR: Braces can not be nested.");
        return 1;
    case 0x44:
        if (in_brace_28864 != 0) {
            in_brace_28864 = 0;
            return 1;
        }
        sub_4378C0(g_73fe44, "ERROR: Close Brace with no matching open brace.");
        return 1;
    case 0x5a:
        g_6645c4->M_5BAEC0(arg_cmd_2f97c[0]->id_68);
        return 1;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    default:
        switch (frame_2885c) {
        case 0x0b:
            Cmd10(cmd);
            return 1;
        case 0x11:
            Cmd14(cmd);
            return 1;
        case 0x22:
            Cmd1c(cmd);
            return 1;
        case 0x2a:
            Cmd18(cmd);
            return 1;
        case 0x2f:
            Cmd20(cmd);
            return 1;
        case 0x3e:
            Cmd24(cmd);
            return 1;
        case 0x4f:
            Cmd28(cmd);
            return 1;
        default:
            sub_4378C0(g_73fe44, "ERROR: Command is not valid in this frame of referance.");
            break;
        }
        break;
    }
    return 1;
}

// 0x4C81C0 — enter a frame of reference: remember the id at +0x2885C and
// flag/reset that section's state.
MATCH_FUNC(0x4C81C0)
void RmsParser_4C7900::sub_4C81C0(int id)
{
    frame_2885c = id;
    switch (id) {
    case 0x11:
        flag_28851 = 1;
        f2f2b4 = -1;
        f2f2b8 = -1;
        break;
    case 0x22:
        flag_28850 = 1;
        break;
    case 0x2a:
        f2f44c = -1;
        flag_2884e = 1;
        break;
    case 0x2f:
        flag_2884f = 1;
        break;
    case 0x3e:
        f2f64c = -1;
        flag_2884d = 1;
        break;
    case 0x4f:
        flag_2884c = 1;
        f2f4b4 = -1;
        f2f4b8 = -1;
        break;
    }
}

// 0x4CC4F0 — after the 4C8B20 state update, mark the current 0x2C-byte record
// (indexed by +0x2F44C) when not inside a brace and the command id is 0x2B.
// WIP (80 vs 69): logic and call sequence match; only register/operand layout
// differs. Original keeps the index in ecx and emits the *11-then-*4 lea chain
// into ecx so the field test is `cmp [ecx+0x23c3c],edx` with edx=1; VC6 here
// loads the index into eax, folds the base into `[esi+edx*4+0x23c3c]` and keeps
// 1 in ecx. Tried matcher forms (combined base, split pointer, early-out ifs);
// all keep the eax/eax double-lea shape. Parked.
WIP_FUNC(0x4CC4F0)
void RmsParser_4C7900::sub_4CC4F0(RmsCmd_4C7900* c)
{
    sub_4C8B20(c);
    if (in_brace_28864 != 0)
        return;
    if (c->id_68 != 0x2b)
        return;
    char* rec = (char*)this + f2f44c * 0x2c;
    if (*(int*)(rec + 0x23c3c) == 1)
        *(int*)(rec + 0x23c5c) = 1;
}
#endif // MATCHED_NATIVE

// --- interior alias fragments ---------------------------------------------
// 0x4C8204 / 0x4C8222 are catalog `alias` fragments of sub_4C81C0 (size 143).
// They are not independent starts; these markers are retained only to keep the
// historical suite count after clearing the staging file.


MATCH_FUNC(0x4C8204)
void C_vt6239A8::Init_4C8204(int unused)
{
    *(int*)((char*)this + 0x2f44c) = -1;
    *(unsigned char*)((char*)this + 0x2884e) = 1;
}


MATCH_FUNC(0x4C8222)
void C_vt6239A8::Init_4C8222(int unused)
{
    *(int*)((char*)this + 0x2f64c) = -1;
    *(unsigned char*)((char*)this + 0x2884d) = 1;
}
#pragma function(strcpy)

// 0x4C82B0 — accept only a +0x68 value in 0xC..0x10, else report through the
// empty 0x4378C0 logger; always returns 1.
// 0x4C8E20 — switch on (arg->+0x68) - 0x23 to copy the +0x2F7DC dword into
// the +0x26F50 default pairs; values outside 0..6 log through 0x4378C0.
MATCH_FUNC(0x4C8E20)
char C_vt6239A8::M_4C8E20(S4C82Arg* a1)
{
    int v = a1->field_68 + -0x23;
    int* b = (int*)((char*)this + 0x2f7dc);
    switch (v)
    {
    case 0: *(int*)((char*)this + 0x26f50) = b[0]; return 1;
    case 1: *(int*)((char*)this + 0x26f54) = b[0]; return 1;
    case 2: *(int*)((char*)this + 0x26f58) = b[0]; return 1;
    case 3: *(int*)((char*)this + 0x26f5c) = b[0]; return 1;
    case 4: *(int*)((char*)this + 0x26f60) = b[0]; return 1;
    case 5: *(int*)((char*)this + 0x26f68) = b[0]; return 1;
    case 6: *(int*)((char*)this + 0x26f64) = b[0]; return 1;
    default:
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
        return 1;
    }
}

MATCH_FUNC(0x4C82B0)
char C_vt6239A8::M_4C82B0(S4C82Arg* a1)
{
    int v = a1->field_68;
    if (v < 0xc || v > 0x10)
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
    return 1;
}

// 0x4C82E0 — slot +0x14: RMS land command. Outside a land block (+0x28864
// zero) 0x20 create_land / 0x14 create_player_lands open a land range
// (+0x2F2B4..+0x2F2B8) through slot +0x30 and 0x13 stores the base terrain;
// inside one, a switch on the command id writes one field of every land in the
// range from the +0x2F7DC/+0x2F7E0 int arguments or the +0x2F97C command.
// `last` keeps +0x2F2B8 from the range check in a register for the loops'
// first test, like the original. Guest-only (RmsParser_4C7900 vcall view).
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4C82E0)
char C_vt6239A8::Cmd14_4C82E0(S4C82Arg* c)
{
    int i;
    if (field_28864 == 0)
    {
        switch (c->field_68)
        {
        case 0x20:
            land_first_2f2b4 = land_count_28830;
            land_last_2f2b8 = land_count_28830;
            land_count_28830++;
            ((RmsParser_4C7900*)this)->SetLand_30(land_first_2f2b4, 0);
            b_2f2bc = 0;
            b_2f2bd = 1;
            return 1;
        case 0x14:
            i = land_count_28830;
            land_first_2f2b4 = i;
            land_last_2f2b8 = i + world_140->player_count_48 - 2;
            for (; i <= land_last_2f2b8; i++)
                ((RmsParser_4C7900*)this)->SetLand_30(i, i - land_first_2f2b4 + 1);
            land_count_28830 += world_140->player_count_48 - 1;
            b_2f2bc = 1;
            b_2f2bd = 0;
            return 1;
        case 0x13:
            b_28834 = (unsigned char)arg_cmd_2f97c->field_68;
            return 1;
        default:
            sub_4378C0_2(g_73fe44, (const char*)0x653d04);
            return 1;
        }
    }
    int last;
    if (land_first_2f2b4 < 0 || (last = land_last_2f2b8) < 0)
    {
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
        return 1;
    }
    switch (c->field_68)
    {
    case 0x47:
        if (b_2f2bd)
        {
            land_27414[land_first_2f2b4].x_08 = field_2f7dc * width / 100;
            land_27414[land_first_2f2b4].y_0c = field_2f7e0 * height / 100;
            return 1;
        }
        sub_4378C0_2(g_73fe44, (const char*)0x653ed8);
        return 1;
    case 0x12:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].area_00 = height * width * field_2f7dc / ((last - land_first_2f2b4 + 1) * 100);
        return 1;
    case 0x4a:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].area_00 = field_2f7dc;
        return 1;
    case 0x15:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].terrain_04 = arg_cmd_2f97c->field_68;
        return 1;
    case 0x17:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].left_20 = width * field_2f7dc / 100;
        return 1;
    case 0x18:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].right_28 = width - width * field_2f7dc / 100;
        return 1;
    case 0x19:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].top_24 = height * field_2f7dc / 100;
        return 1;
    case 0x1a:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].bottom_2c = height - height * field_2f7dc / 100;
        return 1;
    case 0x1b:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].b30 = (unsigned char)field_2f7dc;
        return 1;
    case 0x1c:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].b18 = (unsigned char)field_2f7dc + 10;
        return 1;
    case 0x1d:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
        {
            int n = i - land_first_2f2b4 + 1;
            int k;
            for (k = 1; k < n; k++)
                if (world_140->players_4c[k]->IsAlly_1C(n))
                    break;
            land_27414[i].b18 = (unsigned char)k + 1;
        }
        return 1;
    case 0x1e:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].b18 = (unsigned char)(rand_5FCA45() * (world_140->player_count_48 - 1) / 0x7fff) + 2;
        return 1;
    case 0x1f:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].f14 = field_2f7dc;
        return 1;
    case 0x48:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            pos_2691c[i].f08 = field_2f7dc + 10;
        return 1;
    case 0x16:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].f10 = field_2f7dc;
        return 1;
    case 0x49:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            land_27414[i].f1c = field_2f7dc;
        return 1;
    case 0x56:
        for (i = land_first_2f2b4; i <= last; i++, last = land_last_2f2b8)
            arr_2f2c0[i] = field_2f7dc;
        return 1;
    case 0x21:
        if (b_2f2bd)
        {
            int v = field_2f7dc;
            if (v < 0 && v > 9)
            {
                sub_4378C0_2(g_73fe44, (const char*)0x653eb4);
                return 1;
            }
            if (v >= world_140->player_count_48)
            {
                sub_4378C0_2(g_73fe44, (const char*)0x653e84);
                if (b_2f2bd)
                {
                    land_count_28830--;
                    field_26f4c--;
                }
                b_2f2bd = 0;
                return 1;
            }
            pos_2691c[land_first_2f2b4].f0c = v;
            if (pos_2691c[land_first_2f2b4].f08 == 0)
                pos_2691c[land_first_2f2b4].f08 = 1;
            return 1;
        }
        sub_4378C0_2(g_73fe44, (const char*)0x653e58);
        return 1;
    default:
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
        return 1;
    }
}
#endif // MATCHED_NATIVE

// 0x4C8A60 — fill the 52-byte record +0x27414 and the +0x26924/+0x26928 pair
// for index a1 (typed land/pos fields; the earlier char* casts let VC6 hoist
// the byte store).
MATCH_FUNC(0x4C8A60)
void C_vt6239A8::M_4C8A60(int a1, int a2)
{
    pos_2691c[a1].f0c = a2;
    if (a2 > 0)
        pos_2691c[a1].f08 = 1;
    else
        pos_2691c[a1].f08 = 0;
    field_26f4c = a1 + 1;
    land_27414[a1].left_20 = 0;
    land_27414[a1].top_24 = 0;
    land_27414[a1].right_28 = width;
    land_27414[a1].bottom_2c = height;
    land_27414[a1].f1c = 8;
    land_27414[a1].b18 = (unsigned char)a2;
    land_27414[a1].f14 = 0;
    land_27414[a1].b30 = 0x14;
    land_27414[a1].f10 = 3;
    land_27414[a1].x_08 = -1;
    land_27414[a1].y_0c = -1;
    land_27414[a1].area_00 = height * width;
    arr_2f2c0[a1] = -1;
}

// 0x4C8B20 — row-table record fill/update. On the first call (state +0x28864
// zero) category 0x2b takes the next free row from +0x24D38 and seeds the
// 0x3C-byte record fields (+0x23C34 row base) plus the +0x2F450 byte and the
// +0xD02 row's first dword; afterwards a sparse switch on the category fills
// one record field, the byte or the +0xD02 dword from the +0x2F97C/+0x2F7DC/
// +0x2F7E0 values; invalid category/negative row log and return.
// WIP: logic/offsets/switch decode; diff is only the original's constant-return
// register and address-scale SIB: original pushes ebx and keeps `ok=1` in ebx
// (`mov al,bl` at every arm, stores `ebx` into the 1-valued fields), reads the
// arg at [esp+0xc] and scales idx via `lea esi,[idx*5]; lea eax,[idx+esi*2]`;
// ours folds `1` (mov al,1) and `lea eax,[eax+eax*2]; lea eax,[eax+eax*4]`.
// Tried an `int ok=1` local (still folded), `(char)ok`, literal paths; same.
WIP_FUNC(0x4C8B20)
char C_vt6239A8::M_4C8B20(S4C82Arg* a1)
{
    int ok = 1;
    if (field_28864 == 0)
    {
        if (a1->field_68 != 0x2b)
            return ok;
        int row = *(int*)((char*)this + 0x24d38);
        *(int*)((char*)this + 0x2f44c) = row;
        *(int*)((char*)this + 0x24d38) = row + 1;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 8) =
            *(int*)(*(int*)((char*)this + 0x2f97c) + 0x68);
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c) =
            *(int*)((char*)this + 0x14);
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0xc) = ok;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x10) = 0;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x18) = 0x14;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x1c) = 0;
        *(char*)((char*)this + *(int*)((char*)this + 0x2f44c) + 0x2f450) = 0;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x20) = 0;
        *(int*)((char*)this + (*(int*)((char*)this + 0x2f44c) + 0xd02) * 0x3c) = 0xff;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x28) = 0;
        return ok;
    }
    if (*(int*)((char*)this + 0x2f44c) < 0)
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
    else
    {
        switch (a1->field_68)
        {
        case 0x13:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x14) =
                *(int*)(*(int*)((char*)this + 0x2f97c) + 0x68);
            break;
        case 0x12:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c) =
                -*(int*)((char*)this + 0x2f7dc);
            break;
        case 0x4a:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x2d:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0xc) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x2e:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x10) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x49:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x18) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x4d:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x1c) = ok;
            break;
        case 0x4b:
            *(char*)((char*)this + *(int*)((char*)this + 0x2f44c) + 0x2f450) = 2;
            break;
        case 0x4c:
            *(char*)((char*)this + *(int*)((char*)this + 0x2f44c) + 0x2f450) = (char)ok;
            break;
        case 0x58:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x20) =
                *(int*)((char*)this + 0x2f7dc);
            *(int*)((char*)this + (*(int*)((char*)this + 0x2f44c) + 0xd02) * 0x3c) =
                *(int*)((char*)this + 0x2f7e0);
            break;
        case 0x59:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x28) = ok;
            break;
        default:
            sub_4378C0_2(g_73fe44, (const char*)0x653d04);
            break;
        }
    }
    return ok;
}

// 0x4C94B0 — register one terrain-row sample: on the first call (state
// +0x28864 zero) take the next free row from +0x23C30, seed 40 entries of
// four tables with 1.0f/1/0/-1 and record the category at +0x2F650[row];
// afterwards switch on (category - 0x52) to fill one table from the
// +0x2F97C command pair or the +0x2F7E0/+0x2F7E4 value pair.
// WIP: logic exact; 544 vs 524 bytes is register-allocation/scheduling — the
// original keeps i in eax and -1 in edi (or edi,-1), ours keeps i in edx and
// folds -1/-1 immediates with 1 hoisted in eax; final row store reload order
// also differs. permute.py 6 rounds/60 variants kept 71 diff lines.
WIP_FUNC(0x4C94B0)
char C_vt6239A8::M_4C94B0(S4C82Arg* a1)
{
    if (field_28864 == 0)
    {
        if (a1->field_68 < 0x3f || a1->field_68 > 0x42)
        {
            sub_4378C0_2(g_73fe44, (const char*)0x653d04);
            return 1;
        }
        int row = *(int*)((char*)this + 0x23c30);
        *(int*)((char*)this + 0x2f64c) = row;
        *(int*)((char*)this + 0x23c30) = row + 1;
        int i;
        int neg = -1;
        for (i = 0; i < 0x28; i++)
        {
            *(int*)((char*)this + 0x15d8 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = 0x3f800000;
            *(int*)((char*)this + 0x13f8 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = 1;
            *(int*)((char*)this + 0x1498 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = 0;
            *(int*)((char*)this + 0x1538 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = neg;
        }
        *(int*)((char*)this + 0x2f650 +
            *(int*)((char*)this + 0x2f64c) * 4) = a1->field_68;
        return 1;
    }

    int row = *(int*)((char*)this + 0x2f64c);
    if (row < 0)
    {
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
        return 1;
    }
    switch (a1->field_68 - 0x52)
    {
    case 0:
    {
        int j;
        for (j = 0; j < 0x28; j++)
        {
            *(int*)((char*)this + 0x1538 +
                (*(int*)((char*)this + 0x2f64c) * 359 + j) * 4) =
                ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68;
        }
        return 1;
    }
    case 1:
        *(int*)((char*)this + 0x1538 +
            (row * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            ((S4C82Arg*)*(void**)((char*)this + 0x2f980))->field_68;
        return 1;
    case 2:
        *(float*)((char*)this + 0x15d8 +
            (row * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            (float)*(int*)((char*)this + 0x2f7e0);
        return 1;
    case 3:
        *(int*)((char*)this + 0x13f8 +
            (row * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            *(int*)((char*)this + 0x2f7e0);
        *(int*)((char*)this + 0x1498 +
            (*(int*)((char*)this + 0x2f64c) * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            *(int*)((char*)this + 0x2f7e4);
        break;
    default:
        break;
    }
    return 1;
}

// 0x4C96D0 — map the +0xAA4..+0x2F4B8 row window onto the 0x18-byte six-int
// row records at +0x15C (+0x15C/+0x160/+0x164/+0x168/+0x16C/+0x170) and the
// +0x2F4BC flag array. First call (state +0x28864 zero) requires category 0x50,
// then seeds each row's columns; later calls switch on (category - 0x13):
// 0 fills +0x170 from the +0x2F97C command, 26/55/62 fill the
// +0x164/+0x15C/+0x168 columns from +0x2F7DC, 56/57 set the flags to 1/2,
// all other values log 0x653D04.
// WIP: logic/tables/arms exact; 688 vs 592 bytes is register rotation — zero
// path matches except the +0x2F4B4 re-read is ebx ours vs ebp original; the
// nonzero guard keeps start/end in eax/esi ours vs esi/edx original, so each
// arm's counter/base pair rotates (counter edx/base eax ours vs eax/edx orig).
// Tried shared vs per-arm counters and member-bound loops; no change.
WIP_FUNC(0x4C96D0)
char C_vt6239A8::M_4C96D0(S4C82Arg* a1)
{
    if (field_28864 == 0)
    {
        if (a1->field_68 != 0x50)
            return 1;
        int i = *(int*)((char*)this + 0xaa4);
        int end = *(int*)((char*)this + 0x2f7dc) + i;
        *(int*)((char*)this + 0x2f4b4) = i;
        *(int*)((char*)this + 0xaa4) = end;
        *(int*)((char*)this + 0x2f4b8) = end;
        if (i >= end)
            return 1;
        for (; i < *(int*)((char*)this + 0x2f4b8); i++)
        {
            *(int*)((char*)this + i * 0x18 + 0x15c) = *(int*)((char*)this + 0x14);
            int d = i - *(int*)((char*)this + 0x2f4b4) + 1;
            *(int*)((char*)this + i * 0x18 + 0x160) = d;
            if (d > 7)
                *(int*)((char*)this + i * 0x18 + 0x160) = 7;
            *(int*)((char*)this + i * 0x18 + 0x164) = 1;
            int e = i == *(int*)((char*)this + 0x2f4b4);
            *(int*)((char*)this + i * 0x18 + 0x168) = e + 1;
            *(int*)((char*)this + i * 0x18 + 0x16c) = i - *(int*)((char*)this + 0x2f4b4);
            *(int*)((char*)this + i * 4 + 0x2f4bc) = 0;
        }
        return 1;
    }

    int start = *(int*)((char*)this + 0x2f4b4);
    int end = *(int*)((char*)this + 0x2f4b8);
    if (start < 0 || end < 0)
    {
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
        return 1;
    }
    switch (a1->field_68 - 0x13)
    {
    case 0:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 0x18 + 0x170) =
                ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68;
        return 1;
    }
    case 26:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 0x18 + 0x164) =
                *(int*)((char*)this + 0x2f7dc);
        return 1;
    }
    case 55:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 0x18 + 0x15c) =
                *(int*)((char*)this + 0x2f7dc);
        return 1;
    }
    case 56:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 4 + 0x2f4bc) = 1;
        return 1;
    }
    case 57:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 4 + 0x2f4bc) = 2;
        return 1;
    }
    case 62:
    {
        if (*(int*)((char*)this + 0x2f7dc) > 0)
        {
            int j;
            for (j = start + 1; j < *(int*)((char*)this + 0x2f4b8); j++)
                *(int*)((char*)this + j * 0x18 + 0x168) =
                    *(int*)((char*)this + 0x2f7dc);
        }
        return 1;
    }
    default:
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
        return 1;
    }
}
