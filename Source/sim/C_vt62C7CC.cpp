// C_vt62C7CC — main game view (vtable 0x62C7CC, derives the 0x62D080 game
// view): scalar deleting dtor, dtor and slot overrides 0x5C5380..0x5C84F0.
#include "Function.hpp"
#include "C_vt62C7CC.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/C_vt621F6C.hpp"    // panel base Hook_4A1CD0
#include "ui/C_vt622368.hpp"    // player slot view C_vt622368_VT
#include <math.h>

extern void __cdecl sub_5F90B0(void* p);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

class Td5c53a0 {
public:
    void Other_5c53a0();
};
MATCH_FUNC(0x5C5380)
C_vt62C7CC* C_vt62C7CC::D_5C5380(int flags)
{
    ((Td5c53a0*)this)->Other_5c53a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// C_vt62C7CC (main view, derives the 0x62D080 game view) slot overrides: one
// local view. Slots 8 (+0x20 set redraw), 63 (+0xFC), +0x10C world, +0x110 map.
struct G62C7CCType {
    char pad0[4];
    unsigned char f4;             // +0x04 master type (0x50 building)
    char pad5[0x10 - 5];
    short id_10;                  // +0x10
    char pad12[0x95 - 0x12];
    unsigned char f95;            // +0x95
    char pad96;
    unsigned char f97;            // +0x97
    char pad98[0x134 - 0x98];
    float range_134;              // +0x134 max range
    char pad138[0x158 - 0x138];
    float min_158;                // +0x158 min range
};
struct G62C7CCObj {
    char pad0[4];
    int id_4;                     // +0x04
    G62C7CCType* type_8;          // +0x08
    char padc[0x36 - 0xc];
    unsigned char f36;            // +0x36
    char pad37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad44[0x48 - 0x44];
    unsigned char f48;            // +0x48
    char pad49[0x1c4 - 0x49];
    G62C7CCObj* f1c4;             // +0x1C4 (type 0x50)
};
class G62C7CCMap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Slot16(int x0, int y0, int x1, int y1, int a5);     // +0x40
    char pad4[0x8ece - 4];
    char f8ece;                   // +0x8ECE
};
class G62C7CCWorld {
public:
#define V4_7CCW(n) virtual void w##n##0(); virtual void w##n##1(); virtual void w##n##2(); virtual void w##n##3();
    V4_7CCW(0) V4_7CCW(1) V4_7CCW(2) V4_7CCW(3) V4_7CCW(4) V4_7CCW(5) V4_7CCW(6) V4_7CCW(7)
    V4_7CCW(8) V4_7CCW(9) V4_7CCW(a) V4_7CCW(b) V4_7CCW(c) V4_7CCW(d)
#undef V4_7CCW
    virtual void w_e0();
    virtual char Cmd_E4(G62C7CCObj* o);                           // +0xE4
    virtual char Cmd_E8(G62C7CCObj* o);                           // +0xE8
    virtual bool Path_EC(unsigned char n, float* xs, float* ys);  // +0xEC
    virtual char Cmd_F0(float x, float y);                        // +0xF0
    char pad_04[0x74 - 4];
    class G73C0Type** types_74;   // +0x74
    char pad_78[0x9c - 0x78];
    int id_9c;                    // +0x9C player id
    char pad_a0[0x1a4 - 0xa0];
    int f1a4;                     // +0x1A4 selected object
    G62C7CCObj* sel_1a8[40];      // +0x1A8
    int f248;                     // +0x248
    int count_24c;                // +0x24C
    void M_4AD800();
    char Cmd_59F030(float x, float y);
    char Cmd_59F2A0(G62C7CCObj* o);
    char Cmd_59F400(G62C7CCObj* o);
    char Cmd_59F490(float x, float y);
    char Cmd_59F500(G62C7CCObj* o);
};
struct G62C7CCPick { float x; float y; short sx; short sy; void* obj; int f10; };

// 0x5C53A0 — tail-call forwarder to 0x5DEFD0.
extern void sub_5DEFD0();
MATCH_FUNC(0x5C53A0)
void __cdecl sub_5C53A0()
{
    sub_5DEFD0();
}

// 0x5C53E0 — queue a map flare at (x, y): up to nine in +0x924 / +0x94C
// (count +0x974), then the 0x5E2760 notification 0xB92.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C53E0)
void C_vt62C7CC::Flare_5C53E0(float x, float y)
{
    if (count_974 < 9) {
        x_924[count_974] = x;
        y_94c[count_974] = y;
        count_974++;
        M_5E2760(0xb92, x, y, 0, 0, 0);
    }
}
#endif

// 0x5C5440 — add a waypoint (x, y) to +0x924 / +0x94C, then ask the player
// (slot +0xEC) to accept the path: on failure play sound 3, else post 0xB91.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C5440)
void C_vt62C7CC::Waypoint_5C5440(float x, float y)
{
    x_924[count_974] = x;
    y_94c[count_974] = y;
    count_974++;
    M_5E2850();
    if (!world_10c->Path_EC((unsigned char)count_974, x_924, y_94c))
        g_6645c4->M_4222C0(3, 0, 0);
    else
        M_5E2760(0xb91, x, y, 0, -1, 1);
    g_6645c4->slot_004(0, 0);
}
#endif

// 0x5C5520 — slot 37: in game modes 4..7 (and 0x41F660 clear), on screen 0x7C
// clear the world selection (redraw) and run slot 63 code 9; then the
// 0x62D080 base 0x5DF7F0.
MATCH_FUNC(0x5C5520)
int C_vt62C7CC::Slot37_5C5520(int a, int b, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_6645c4->Hook_41F660(0))
        return 0;
    if (g_6645c4->field_1DC == 0x7c) {
        if (world_10c->f1a4) {
            world_10c->M_4AD800();
            SetRedraw(1);
        }
        Slot63(9, a, b, c, d);
    }
    return Base_5DF7F0(a, b, c, d);
}

class G7840Cmd {                  // world +0x68 command issuer
public:
    void M_58E4A0(void* obj, int id, int a, int b, int c, float x, float y, int d);
    void M_58E5E0(void** objs, short n, float x, float y, char c, int d);
    void M_58E700(short player, unsigned char snd, int id, float x, float y);
    void M_58E7D0(void** objs, short n, int id, float x, float y);
};
// local view kept: C_cluster_524360 declares 0x5247B0's z as int and 0x5247E0
// as a stdcall free function; the main view calls both as thiscall members.
class G62C7CCMarks {               // world +0x70 map marker list
public:
    void Move_5247B0(int node, float x, float y, float z);
    void Show_5247E0(int node, int on);
};
struct G68A0Map {
    char pad0[0x10];
    unsigned int flags_10;        // +0x10
    char pad14[0x68 - 0x14];
    G7840Cmd* cmd_68;             // +0x68
    char pad6c[0x70 - 0x6c];
    G62C7CCMarks* marks_70;       // +0x70
    G62C7CCObj* Find_5EA420(int id);
};
struct G7A00Hit { int id; short level; short prio; short s8; short sa; };
extern G7A00Hit g_771f08[64];

// 0x5C55D0 — slot 40: in game modes 4..7, 0x5C56B0 code 1, else the base 0x5DFF50.
MATCH_FUNC(0x5C55D0)
int C_vt62C7CC::Slot40_5C55D0(int a, int b, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (int r = M_5C56B0(1, a, b, c, d))
        return r;
    return Base_5DFF50(a, b, c, d);
}

// 0x5C5640 — slot 45: in game modes 4..7, 0x5C56B0 code 1, else the base 0x5E0C90.
MATCH_FUNC(0x5C5640)
int C_vt62C7CC::Slot45_5C5640(int a, int b, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (int r = M_5C56B0(1, a, b, c, d))
        return r;
    return Base_5E0C90(a, b, c, d);
}

// 0x5C56B0 — main view command click (callers 0x5C55D0/0x5C5640 pass code 1):
// in game modes 4..7 (and 0x41F660 clear), by the app screen +0x1DC: issue the
// pending command (attack, repair, gather, unload, flare/waypoint, ...) at the
// screen point (x, y) for the selection, with sound 3 when it is refused.
// WIP, structurally complete (ours 4160 B vs 3793, ~630 diff lines). The
// original cross-jumps the per-case "sound 3 / slot +0x10 / return 1" tails into
// three shared copies (0x5C5947, 0x5C59AA, 0x5C64A2); ours keeps more copies
// because scratch-register rotation differs (e.g. 0x6F's tail loads the vptr
// into eax, original edx). 0x64 written with the Pick failure as else-arm (the
// original's shape: it jumps into 0x5C64A6) loses the whole-function ebp zero
// register, so it is an early return here. Frame 0x28 vs 0x20: objs/n should
// share the x/y param homes (they do when declared inside the Pick block, but
// the `special:` tail needs them in scope). Case 0xC exists (inner jump table
// starts at 0xC).
#ifndef MATCHED_NATIVE
extern int g_740680;
#include "app/C_vt61CE24.hpp"
#include "game/C_global_66451C.hpp"
WIP_FUNC(0x5C56B0)
int C_vt62C7CC::M_5C56B0(int code, int x, int y, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_6645c4->Hook_41F660(0))
        return 0;
    int scr = g_6645c4->field_1DC;
    G62C7CCPick pick;
    G62C7CCObj* obj;
    switch (scr) {
    case 7:
        if (g_6645c4->field_1E0 != 0x65)
            return 0;
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        Click_5C7840(x, y);
        return 1;
    case 0x70:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        Click_5C7840(x, y);
        return 1;
    case 0x64:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) != 0x33) {
                g_6645c4->M_4222C0(3, 0, 0);
                g_6645c4->slot_004(0, 0);
                return 1;
            }
            Snap_5E2690(&pick);
            for (int i = 0; i < world_10c->count_24c; i++) {
                obj = world_10c->sel_1a8[i];
                if (obj && obj->type_8->f4 >= 0x46 && ((C_vt61CE24*)obj)->AI_52BDA0()) {
                    G62C7CCType* t = obj->type_8;
                    float dist = ((C_vt61CE24*)obj)->Dist_52B510(pick.x, pick.y, 0);
                    if (dist < t->min_158) {
                        g_6645c4->slot_017(0xbfb, world_10c->id_9c);
                        break;
                    }
                    if (dist > t->range_134 && (float)((C_vt61CE24*)obj)->Get_48E2D0() == 0.0f) {
                        g_6645c4->slot_017(0xbfc, world_10c->id_9c);
                        break;
                    }
                }
            }
            if (world_10c->Cmd_59F030(pick.x, pick.y))
                M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
            else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x66:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (!Order_120(x, y, 0, 0x69, 0))
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x65:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (!Order_120(x, y, 0, 0x68, 0))
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x67:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (!Order_120(x, y, 0, 7, 0))
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6e:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            obj = Find_130(x, y, 0, -1, 0, 0, 0, 0);
            if (obj && world_10c->Cmd_59F500(obj)) {
                int id = obj->id_4;
                if (obj->type_8->f4 == 0x50 && (obj = obj->f1c4) != 0)
                    id = obj->id_4;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x68:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            obj = Find_130(x, y, 0, 0x6a, 0, 0, 0, 0);
            if (obj && world_10c->Cmd_59F2A0(obj)) {
                int id = obj->id_4;
                if (obj->type_8->f4 == 0x50 && (obj = obj->f1c4) != 0)
                    id = obj->id_4;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x71:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            obj = Find_130(x, y, 0, 3, 0, 0, 0, 0);
            if (obj) {
                if (obj->type_8->f4 == 0x50 && obj->f1c4)
                    obj = obj->f1c4;
                if (world_10c->Cmd_59F400(obj))
                    Flash_5D3AA0(obj->id_4, 0x5dc, 2, 2);
                else
                    g_6645c4->M_4222C0(3, 0, 0);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x69:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                if (world_10c->Cmd_59F490(pick.x, pick.y))
                    M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                else
                    g_6645c4->M_4222C0(3, 0, 0);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x82:
    case 0x83:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                void* objs;
                int n;
                if (((C_vt622368_VT*)world_10c)->V42(&objs, &n, -1, -1, -1, -1, scr == 0x83, 0)) {
                    if (scr == 0x83)
                        map_108->cmd_68->M_58E5E0((void**)objs, n, pick.x, pick.y, 1,
                                                  g_6645c4->field_1E0);
                    else
                        map_108->cmd_68->M_58E5E0((void**)objs, n, pick.x, pick.y, 0, -1);
                    M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                } else
                    g_6645c4->M_4222C0(3, 0, 0);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (world_10c->f1a4 && Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                char st = 0;
                switch (scr) {
                case 0x84: st = 3; break;
                case 0x85: st = 4; break;
                case 0x86: st = 5; break;
                case 0x87: st = 6; break;
                }
                map_108->cmd_68->M_58E5E0((void**)&world_10c->f1a4, 1, pick.x, pick.y, st,
                                          g_6645c4->field_1E0);
                M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
        }
        g_6645c4->slot_004(0, 0);
        return 1;
    case 0x6b:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            obj = Find_130(x, y, 0, 0xd, 0, 0, 0, 0);
            if (obj && world_10c->Cmd_E4(obj)) {
                int id = obj->id_4;
                if (obj->type_8->f4 == 0x50 && (obj = obj->f1c4) != 0)
                    id = obj->id_4;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6a:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            obj = Find_130(x, y, 0, 2, 1, 0, 0, 0);
            if (obj && world_10c->Cmd_E8(obj)) {
                int id = obj->id_4;
                if (obj->type_8->f4 == 0x50 && (obj = obj->f1c4) != 0)
                    id = obj->id_4;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6c:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                if (world_10c->Cmd_F0(pick.x, pick.y))
                    M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                else
                    g_6645c4->M_4222C0(3, 0, 0);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6d:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            if (d && count_974 < 9) {
                if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                    Snap_5E2690(&pick);
                    Flare_5C53E0(pick.x, pick.y);
                    return 1;
                }
                g_6645c4->M_4222C0(3, 0, 0);
                return 1;
            }
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                Waypoint_5C5440(pick.x, pick.y);
                return 1;
            }
            g_6645c4->M_4222C0(3, 0, 0);
            M_5C5500();
        }
        return 1;
    case 0x6f:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            G62C7CCObj* sel = (G62C7CCObj*)world_10c->f1a4;
            if (sel) {
                void* t;
                void* alt1 = 0;
                void* alt2 = 0;
                int hit;
                void* objs;
                int n;
                switch (sel->type_8->id_10) {
                case 0x6d: t = world_10c->types_74[0x53]; break;
                case 0x2d:
                    t = world_10c->types_74[0xd];
                    alt1 = world_10c->types_74[0x15];
                    alt2 = world_10c->types_74[0x11];
                    break;
                case 0x68: t = world_10c->types_74[0x7d]; break;
                case 0x65: t = world_10c->types_74[0x1c0]; break;
                case 0x57: t = world_10c->types_74[4]; break;
                case 0x31: t = world_10c->types_74[0x23]; break;
                case 0x52: t = world_10c->types_74[8]; break;
                case 0x54: t = world_10c->types_74[0x80]; break;
                case 0xc:
                default: t = world_10c->types_74[0x4a]; break;
                }
                obj = Find_130(x, y, &hit, -1, 0, t, sel, 1);
                if (!obj && alt1)
                    obj = Find_130(x, y, &hit, -1, 0, alt1, (void*)world_10c->f1a4, 1);
                if (!obj && alt2)
                    obj = Find_130(x, y, &hit, -1, 0, alt2, (void*)world_10c->f1a4, 1);
                if (obj) {
                    if (obj->type_8->f4 == 0x50 && obj->f1c4)
                        obj = obj->f1c4;
                } else {
                    int cnt = Hits_114(x, y, 10, 0x1e, 0xf, 4, 1);
                    if (cnt > 0) {
                        int selId = ((G62C7CCObj*)world_10c->f1a4)->id_4;
                        for (int i = 0; i < cnt; i++) {
                            int id = g_771f08[i].id;
                            G62C7CCObj* o = map_108->Find_5EA420(id);
                            if (o && o->type_8->f4 == 0x50 && o->f1c4)
                                id = o->f1c4->id_4;
                            if (id == selId) {
                                if (g_771f08[i].level == 1 || g_771f08[i].level == 2)
                                    obj = (G62C7CCObj*)world_10c->f1a4;
                                break;
                            }
                        }
                    }
                }
                if (obj || Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                    Snap_5E2690(&pick);
                    if (((C_vt622368_VT*)world_10c)->V42(&objs, &n, 3, -1, -1, -1, 0, 0)) {
                        if (obj) {
                            if (!hit || (float)((C_vt61CE24*)obj)->Get_48E2D0() <= 0.0f)
                                goto special;
                            pick.x = obj->x_38;
                            pick.y = obj->y_3c;
                        }
                        map_108->cmd_68->M_58E7D0((void**)objs, n, -1, pick.x, pick.y);
                        M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                        if (g_740680) {
                            map_108->marks_70->Move_5247B0(g_740680, pick.x, pick.y, -1.0f);
                            map_108->marks_70->Show_5247E0(g_740680, 1);
                        }
                    common:
                        g_6645c4->M_4222C0(0x1a, 0, 0);
                        SetRedraw(1);
                    } else
                        g_6645c4->M_4222C0(3, 0, 0);
                }
                g_6645c4->slot_004(0, 0);
                return 1;
            special:
                if (g_6645c4->field_1E0 == 1 && (obj->f36 & 1)) {
                    map_108->cmd_68->M_58E7D0((void**)objs, n, -1, -1.0f, -1.0f);
                    if (g_740680)
                        map_108->marks_70->Show_5247E0(g_740680, 0);
                } else {
                    map_108->cmd_68->M_58E7D0((void**)objs, n, obj->id_4, obj->x_38, obj->y_3c);
                    Flash_5D3AA0(obj->id_4, 0x5dc, 2, 2);
                    if (g_740680) {
                        map_108->marks_70->Move_5247B0(g_740680, obj->x_38, obj->y_3c,
                                                       obj->z_40);
                        map_108->marks_70->Show_5247E0(g_740680, 1);
                    }
                }
                goto common;
            }
        }
        return 1;
    case 0x88:
        ((C_vt621F6C*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            M_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                map_108->cmd_68->M_58E700((short)world_10c->id_9c,
                                          (unsigned char)g_664520->M_42D470(), -1, pick.x, pick.y);
                M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
            } else
                g_6645c4->M_4222C0(3, 0, 0);
            g_6645c4->slot_004(0, 0);
        }
        return 1;
    }
    return 0;
}
#endif

// 0x5C66F0 — slot 41 (double click): on screen 0, pick an own unit or building
// (class 3/4, not type class 0x1B) at (x, y); without ctrl/shift clear the
// player selection, select it plus every selected-list object of the same type
// id (or, for class 3, the same +0x97 class) that is visible (0x5DB240), then
// on app mode 5 notify the parent panel and reset the app screen.
// pick.obj is re-read (no cached local) and the list count/array are cached.
struct G66F0Type {
    char pad0[0x10];
    short id_10;                  // +0x10
    char pad12[0x16 - 0x12];
    short f16;                    // +0x16 type class
    char pad18[0x95 - 0x18];
    unsigned char f95;            // +0x95
    char pad96;
    unsigned char f97;            // +0x97
};
struct G66F0Obj { char pad0[4]; int id_4; G66F0Type* type_8; void* owner_c; };
struct G66F0List { int f0; G66F0Obj** items_4; int count_8; };
class G66F0Player {
public:
    char pad0[0x78];
    G66F0List* sel_78;            // +0x78
    void M_4AD800();
    void Add_4AD680(G66F0Obj* o, int a2);
};
class C_vt62C7CC_66F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);                               // +0x20
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual int Notify(C_vt62C7CC_66F0* who, int code, int id1, int id2); // +0xC4
    char pad4[0x40 - 4];
    C_vt62C7CC_66F0* parent_40;   // +0x40
    char pad44[0x10c - 0x44];
    G66F0Player* player_10c;      // +0x10C
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, G62C7CCPick* out,
                     void* sel, int any);
    char Visible_5DB240(int id, int a2);
    int Slot41_5C66F0(int x, int y, int ctrl, int shift);
};
MATCH_FUNC(0x5C66F0)
int C_vt62C7CC_66F0::Slot41_5C66F0(int x, int y, int ctrl, int shift)
{
    G62C7CCPick pick;
    if (g_6645c4->field_1DC == 0 && Pick_5E1A50(0x29, 1, x, y, &pick, 0, 1) == 0x34) {
        unsigned char k = ((G66F0Obj*)pick.obj)->type_8->f95;
        if ((k == 4 || k == 3) && ((G66F0Obj*)pick.obj)->owner_c == player_10c
            && ((G66F0Obj*)pick.obj)->type_8->f16 != 0x1b) {
            if (!ctrl && !shift)
                player_10c->M_4AD800();
            player_10c->Add_4AD680((G66F0Obj*)pick.obj, 0);
            G66F0Type* t = ((G66F0Obj*)pick.obj)->type_8;
            unsigned char cls = t->f97;
            short id = t->id_10;
            if (cls != 3)
                cls = 0xff;
            G66F0List* l = player_10c->sel_78;
            G66F0Obj** p = l->items_4;
            int n = l->count_8;
            for (int i = 0; i < n; i++) {
                G66F0Obj* e = p[i];
                if (e->type_8->id_10 == id || e->type_8->f97 == cls) {
                    if (Visible_5DB240(e->id_4, 0))
                        player_10c->Add_4AD680(e, 0);
                }
            }
            player_10c->Add_4AD680((G66F0Obj*)pick.obj, 0);
            if (g_6645c4->field_1E0 == 5) {
                if (parent_40) {
                    parent_40->Notify(this, 0, 0, 0);
                    SetRedraw(1);
                }
                g_6645c4->slot_004(0, 5);
            }
            return 1;
        }
    }
    return 0;
}

// 0x5C68A0 — slot 68 (overlay draw): the C_view 0x5D5210, then the building
// placement preview: for the type being placed (app +0x424, a building, master
// type 0x50) under the mouse, adjust/test the tile (slots 10/9), set the cursor
// (g_74079c: 5 = blocked, else 9 | facing<<4), centre on its footprint
// (0x47AAE0) and draw each annex (+0x1D0 ids, +0x1D8/+0x1E8 tile offsets) with
// its slot 14. The `float a/b` partial sums stop VC6 factoring w*(dx+dy); the
// second loop indexes t->annex_1d0 directly (Scripts/permute.py), which keeps
// `ann` spilled as in the original.
extern int g_74079c;
extern int g_7407a0;
class G68A0Type {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual unsigned char Slot9(void* player, float x, float y, int a3, int a4,
                                unsigned char a5, int a6, int a7, int a8, int a9, int a10,
                                int a11);                                   // +0x24
    virtual void Slot10(float* x, float* y, void* map, int a4);            // +0x28
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual void Slot14(void* area, int x, int y, int a4, int a5, int a6, int a7,
                        int a8);                                            // +0x38
    unsigned char f4;             // +0x04 master type (0x50 building)
    char pad5[0x18 - 5];
    void* master_18;              // +0x18
    char pad1c[0x6c - 0x1c];
    unsigned char f6c;            // +0x6C
    char pad6d[0x1d0 - 0x6d];
    short annex_1d0[4];           // +0x1D0 annex type ids
    float annex_dx_1d8[4];        // +0x1D8
    float annex_dy_1e8[4];        // +0x1E8
    void Bounds_47AAE0(void* map, float x, float y, short* a, short* b, short* c, short* d,
                       int* e, short* f, short* g, int* h);
};
struct G68A0Player {
    char pad0[0x74];
    G68A0Type** types_74;         // +0x74
    char pad78[0x158 - 0x78];
    int f158;                     // +0x158
};
MATCH_FUNC(0x5C68A0)
void C_vt62C7CC::Draw_5C68A0()
{
    Base_5D5210();
    short sel = g_6645c4->field_424;
    if (sel == -1)
        return;
    G68A0Type* t = ((G68A0Player*)g_6645c4->M_41F840())->types_74[sel];
    if (!t || t->f4 != 0x50)
        return;
    short* ann = t->annex_1d0;
    int i;
    for (i = 0; i < 4; i++)
        if (ann[i] != -1)
            break;
    TMousePt41F780 pt;
    g_6645c4->M_41F7F0(&pt);
    if (pt.x < left_90 || pt.x > right_98 || pt.y < top_94 || pt.y > bottom_9c)
        return;
    G62C7CCPick pick;
    if (Pick_5D5BD0(0x28, 0, pt.x - left_90, pt.y - top_94, &pick, 0) != 0x33)
        return;
    t->Slot10(&pick.x, &pick.y, map_108, 1);
    int sx, sy;
    if (!Screen_5D6000((int)pick.x, (int)pick.y, &sx, &sy, 1))
        return;
    short b10, b12, b14, b16, b18, b1a;
    int b2c, b30;
    t->Bounds_47AAE0(map_108, pick.x, pick.y, &b10, &b1a, &b18, &b12, &b2c, &b16, &b14, &b30);
    short ok = t->Slot9(g_6645c4->M_41F840(), pick.x, pick.y, 0, 1, t->f6c, 0, 1, 1, 1, 0, 0);
    g_74079c = 1;
    if (!ok)
        g_74079c = 5;
    else {
        unsigned int v = (map_108->flags_10 >> 7) & 7;
        if (v < 4)
            v += 0x24;
        else
            v = 0x2c - v;
        g_74079c = (v << 4) | 9;
    }
    sx += (b10 - (short)b2c) / 2 + b2c;
    sy += (b12 - (short)b30) / 2 + b30;
    for (i = 0; i < 4; i++) {
        if (t->annex_1d0[i] == -1)
            continue;
        G68A0Type* at = ((G68A0Player*)g_6645c4->M_41F840())->types_74[t->annex_1d0[i]];
        if (!at || !at->master_18)
            continue;
        int w = tile_w_118;
        float a = w * t->annex_dy_1e8[i];
        int x = (int)(a + w * t->annex_dx_1d8[i] + (short)sx);
        int h = tile_h_11a;
        float b = -h * t->annex_dx_1d8[i];
        int y = (int)(b + h * t->annex_dy_1e8[i] + (short)sy);
        g_7407a0 = (short)y;
        at->Slot14(area_20, x, y, ((G68A0Player*)g_6645c4->M_41F840())->f158, 0, 0, 0, 0);
    }
    g_74079c = 0;
}

// 0x5C6BD0 — C_vt62C7CC (main view) draw: the main-game-view draw 0x5E0FC0,
// then the C_view overlay pass 0x5D5AB0 in game screen 0x7C.
MATCH_FUNC(0x5C6BD0)
void C_vt62C7CC::Draw_5C6BD0()
{
    Draw_5E0FC0();
    if (g_6645c4->field_1DC == 0x7c)
        Sub_5D5AB0();
}

// 0x5C6BF0 — C_vt62C7CC (main view): draw the wall-placement ghosts for the
// type being placed (app +0x424) along the dragged line (C_view rect 0x5D4190,
// else the single snapped tile under the mouse): diagonals tile by tile
// (end frames 2, inner 3/4), otherwise an L of a long run and a short leg
// (frames 2 at the line ends, 0 along x, 1 along y), clipped to +0x24.
struct G6BF0Area {
    void SetClip_460660(const int* r);
};
MATCH_FUNC(0x5C6BF0)
void C_vt62C7CC::Wall_5C6BF0()
{
    short sel = g_6645c4->field_424;
    if (sel == -1)
        return;
    G68A0Type* t = ((G68A0Player*)world_10c)->types_74[sel];
    if (!t)
        return;
    ((G6BF0Area*)area_20)->SetClip_460660((int*)((char*)this + 0x24));
    int x1, x0, y1, y0;
    TMousePt41F780 pt;
    if (!Rect_5D4190(&x0, &y0, &x1, &y1, 0)) {
        g_6645c4->M_41F7F0(&pt);
        if (!Slot51(pt.x, pt.y))
            return;
        G62C7CCPick pick;
        if (Pick_5E1A50(0x28, 0, pt.x - left_90, pt.y - top_94, &pick, 0, 1) != 0x33)
            return;
        Snap_5E2690(&pick);
        x0 = (int)pick.x;
        y0 = (int)pick.y;
        x1 = x0;
        y1 = y0;
    }
    int vcol = -1;
    int vlo = 0;
    int vhi = 0;
    int hrow = -1;
    int hhi = 0;
    int hlo = 0;
    int i, j;
    if (y0 == y1 && x0 == x1) {
        Ghost_5C7220(x0, y0, t, 2);
        ((G6BF0Area*)area_20)->SetClip_460660(0);
        return;
    }
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    if (dy == dx) {
        if (x1 < x0) {
            if (y1 < y0) {
                Ghost_5C7220(x1, y1, t, 2);
                for (i = x1 + 1, j = y1 + 1; i < x0; i++, j++)
                    Ghost_5C7220(i, j, t, 3);
                Ghost_5C7220(x0, y0, t, 2);
            } else {
                Ghost_5C7220(x0, y0, t, 2);
                for (i = x0 - 1, j = y0 + 1; i > x1; i--, j++)
                    Ghost_5C7220(i, j, t, 4);
                Ghost_5C7220(x1, y1, t, 2);
            }
        } else {
            if (y1 < y0) {
                Ghost_5C7220(x1, y1, t, 2);
                for (i = x1 - 1, j = y1 + 1; i > x0; i--, j++)
                    Ghost_5C7220(i, j, t, 4);
                Ghost_5C7220(x0, y0, t, 2);
            } else {
                Ghost_5C7220(x0, y0, t, 2);
                for (i = x0 + 1, j = y0 + 1; i < x1; i++, j++)
                    Ghost_5C7220(i, j, t, 3);
                Ghost_5C7220(x1, y1, t, 2);
            }
        }
        ((G6BF0Area*)area_20)->SetClip_460660(0);
        return;
    }
    if (dy >= dx) {
        vcol = x0;
        if (y1 > y0) {
            vlo = y0;
            vhi = y1;
        } else {
            vlo = y1;
            vhi = y0;
        }
        if (x0 < x1) {
            hrow = y1;
            hhi = x1;
            hlo = x0 + 1;
        } else if (x0 > x1) {
            hhi = x0 - 1;
            hrow = y1;
            hlo = x1;
        }
        if (hrow != -1 && hhi >= x0) {
            for (i = hhi; i >= hlo; i--)
                Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
            for (j = vlo; j <= vhi; j++)
                Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
        } else {
            for (j = vlo; j <= vhi; j++)
                Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
            if (hrow != -1)
                for (i = hhi; i >= hlo; i--)
                    Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
        }
    } else {
        hrow = y0;
        if (x1 > x0) {
            hhi = x1;
            hlo = x0;
        } else {
            hhi = x0;
            hlo = x1;
        }
        if (y0 < y1) {
            vcol = x1;
            vlo = y0 + 1;
            vhi = y1;
        } else if (y0 > y1) {
            vcol = x1;
            vlo = y1;
            vhi = y0 - 1;
        }
        if (vcol != -1 && vlo <= y0) {
            for (j = vlo; j <= vhi; j++)
                Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
            for (i = hhi; i >= hlo; i--)
                Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
        } else {
            for (i = hhi; i >= hlo; i--)
                Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
            if (vcol != -1)
                for (j = vlo; j <= vhi; j++)
                    Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
        }
    }
    ((G6BF0Area*)area_20)->SetClip_460660(0);
}

// 0x5C7220 — draw the placement ghost of type `t` on tile (tx, ty): cursor
// 0x74079C = 5 (blocked) or the facing cursor, then the type's slot 14 draw
// centred on its footprint with frame+1.
MATCH_FUNC(0x5C7220)
int C_vt62C7CC::Ghost_5C7220(int tx, int ty, G68A0Type* t, int frame)
{
    int sx, sy;
    float x, y;
    short b10, b12, b14, b16, b18, b1a;
    int b2c, b30;
    if (Screen_5D6000(tx, ty, &sx, &sy, 0)) {
        x = tx + 0.5f;
        y = ty + 0.5f;
        t->Bounds_47AAE0(map_108, x, y, &b10, &b1a, &b18, &b12, &b2c, &b16, &b14, &b30);
        if (!t->Slot9(world_10c, x, y, 0, 1, t->f6c, 0, 1, 1, 1, 0, 0))
            g_74079c = 5;
        else {
            unsigned int v = (map_108->flags_10 >> 7) & 7;
            if (v < 4)
                v += 0x24;
            else
                v = 0x2c - v;
            g_74079c = (v << 4) | 9;
        }
        if (t->master_18) {
            sx += (b10 - (short)b2c) / 2 + b2c;
            sy += (b12 - (short)b30) / 2 + b30;
            g_7407a0 = (short)sy;
            t->Slot14(area_20, sx, sy, ((G68A0Player*)g_6645c4->M_41F840())->f158, frame + 1, 0, 0, 0);
        }
    }
    g_74079c = 0;
    return 1;
}

// 0x5C73C0 — C_vt62C7CC (main view): place the building being positioned
// (app +0x424 type id, +0x426 frame). Needs 0x6542C0; off screen 7 it is the
// base 0x5E1070(x, y, 1). Picks the tile, snaps it (0x5E2690), lets the type
// object adjust the point (slot 10) and test it (slot 9), resets the app screen
// for `force` or type 0x26D, places through the player (0x59ED30) and, outside
// screen 0, rolls a random frame for multi-frame types. The app +0x424..+0x428
// stores go through an inline setter (the +0x428 byte is read back first).
// The 0x59ED30 arguments go through locals in the original's load order
// (g, pick.y, pick.x, frame); that alone fixed every later register role.
extern "C" int __cdecl rand(void);
extern int g_6542c0;
struct G73C0Master {
    char pad0[0x5e];
    short frames_5e;              // +0x5E
    char pad60[0x70 - 0x60];
    unsigned char flags_70;       // +0x70
};
class G73C0Type {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual char Slot9(void* player, float x, float y, int a3, int a4, unsigned char a5,
                       int a6, int a7, int a8, int a9, int a10, int a11);  // +0x24
    virtual void Slot10(float* x, float* y, void* map, int a4);        // +0x28
    char pad4[0x10 - 4];
    short id_10;                  // +0x10
    char pad12[0x18 - 0x12];
    G73C0Master* master_18;       // +0x18
    char pad1c[0x6c - 0x1c];
    unsigned char f6c;            // +0x6C
};
class G73C0Player {
public:
    char pad0[0x74];
    G73C0Type** types_74;         // +0x74
    char Place_59ED30(int id, float x, float y, short frame);
};
class C_vt62C7CC_73C0 {
public:
    char pad0[0x108];
    void* map_108;                // +0x108
    G73C0Player* player_10c;      // +0x10C
    char Base_5E1070(int x, int y, int a3);
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, G62C7CCPick* out,
                     void* sel, int any);
    void Snap_5E2690(G62C7CCPick* p);
    char Place_5C73C0(int x, int y, int force);
};
static inline void SetPlaceSel_5C73C0(C_vt62C1E0* g, short id, unsigned char c, short frame)
{
    g->field_424 = id;
    g->field_428 = c;
    g->field_426 = frame;
}
MATCH_FUNC(0x5C73C0)
char C_vt62C7CC_73C0::Place_5C73C0(int x, int y, int force)
{
    if (g_6542c0) {
        if (g_6645c4->field_1DC != 7)
            return Base_5E1070(x, y, 1);
        G62C7CCPick pick;
        if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
            Snap_5E2690(&pick);
            int id = g_6645c4->field_424;
            if (id != -1) {
                G73C0Type* o = player_10c->types_74[id];
                if (o) {
                    o->Slot10(&pick.x, &pick.y, map_108, 0);
                    if (!o->Slot9(player_10c, pick.x, pick.y, 0, 1, o->f6c, 0, 1, 1, 1, 0, 0)) {
                        if (force || id == 0x26d)
                            g_6645c4->slot_004(0, 0);
                        C_vt62C1E0* g = g_6645c4;
                        float py = pick.y;
                        float px = pick.x;
                        short fr = g->field_426;
                        if (player_10c->Place_59ED30(id, px, py, fr)) {
                            if (g_6645c4->field_1DC) {
                                short frame = 0;
                                if (o->master_18->flags_70 & 4) {
                                    frame = (short)(rand() * o->master_18->frames_5e / 32767);
                                    if (frame >= o->master_18->frames_5e)
                                        frame = o->master_18->frames_5e - 1;
                                }
                                SetPlaceSel_5C73C0(g_6645c4, (short)id, g_6645c4->field_428, frame);
                            }
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// 0x5C7570 — C_vt62C7CC (main view): finish a wall/line drag from (x0, y0) to
// (x1, y1) for the type being placed (app +0x424). App mode 7 (editor): draw it
// with 0x5C7740 as one diagonal or as two straight legs (longer axis first);
// other modes: the player places it (0x59EE50), `reset` resets the app screen.
// Then clear the drag outline (0x5D40F0) and redraw.
extern "C" int __cdecl abs(int v);
class G7570Player {
public:
    char pad0[0x74];
    void** types_74;              // +0x74
    char Wall_59EE50(short id, int x0, int y0, int x1, int y1);
};
class C_vt62C7CC_7570 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);                               // +0x20
    char pad4[0x10c - 4];
    G7570Player* player_10c;      // +0x10C
    void Line_5C7740(G7570Player* p, void* type, int x0, int y0, int x1, int y1);
    void Outline_5D40F0(int a, int b, int c, int d);
    int Wall_5C7570(int x0, int y0, int x1, int y1, int reset);
};
MATCH_FUNC(0x5C7570)
int C_vt62C7CC_7570::Wall_5C7570(int x0, int y0, int x1, int y1, int reset)
{
    int result = 0;
    if (!g_6542c0)
        return 0;
    short id = g_6645c4->field_424;
    if (g_6645c4->field_1D8 == 7) {
        if (id != -1) {
            void* type = player_10c->types_74[id];
            if (type) {
                int dx = abs(x1 - x0);
                int dy = abs(y1 - y0);
                if (dy == dx) {
                    Line_5C7740(player_10c, type, x0, y0, x1, y1);
                } else if (dy >= dx) {
                    Line_5C7740(player_10c, type, x0, y0, x0, y1);
                    if (x0 < x1)
                        Line_5C7740(player_10c, type, x0 + 1, y1, x1, y1);
                    else if (x0 > x1)
                        Line_5C7740(player_10c, type, x0 - 1, y1, x1, y1);
                } else {
                    Line_5C7740(player_10c, type, x0, y0, x1, y0);
                    if (y0 < y1)
                        Line_5C7740(player_10c, type, x1, y0 + 1, x1, y1);
                    else if (y0 > y1)
                        Line_5C7740(player_10c, type, x1, y0 - 1, x1, y1);
                }
                result = 1;
            }
        }
    } else {
        if (id != -1 && player_10c->types_74[id]) {
            if (player_10c->Wall_59EE50(id, x0, y0, x1, y1))
                result = 1;
        }
        if (reset)
            g_6645c4->slot_004(0, 0);
    }
    Outline_5D40F0(-1, -1, -1, -1);
    SetRedraw(1);
    return result;
}

// 0x5C7740 — place `type` on every tile of the straight/diagonal line
// (x0, y0)..(x1, y1) where the type's slot 9 test fails (player slot +0xA4).
MATCH_FUNC(0x5C7740)
void C_vt62C7CC_7570::Line_5C7740(G7570Player* p, void* type, int x0, int y0, int x1, int y1)
{
    G73C0Type* t = (G73C0Type*)type;
    int dx, dy;
    if (x0 == x1)
        dx = 0;
    else
        dx = (x1 > x0) ? 1 : -1;
    if (y0 == y1)
        dy = 0;
    else
        dy = (y1 > y0) ? 1 : -1;
    int x = x0;
    int y = y0;
    for (;;) {
        float fx = x + 0.5f;
        float fy = y + 0.5f;
        if (!t->Slot9(p, fx, fy, 0, 1, t->f6c, 0, 1, 1, 1, 0, 0))
            ((C_vt622368_VT*)p)->Build_A4(t->id_10, fx, fy, 0, 1);
        if (x == x1 && y == y1)
            break;
        x += dx;
        y += dy;
    }
}

// 0x5C7840 — click with a building selected for placement: pick the tile,
// and if the type can't be placed there post 0xB91 and order the selection
// to the picked object (0x33, else 0x6D) via 0x58E4A0 mode 2.
// The +0x1A4 test has its own exit: both its arms then start with the
// g_6645c4 load, which VC6 hoists above the test (as the original does).
MATCH_FUNC(0x5C7840)
int C_vt62C7CC::Click_5C7840(int x, int y)
{
    M_5E2850();
    if (!g_6542c0) {
        g_6645c4->slot_004(0, 0);
        return 0;
    }
    G73C0Type* o;
    int id;
    if (!world_10c->f1a4) {
        g_6645c4->slot_004(0, 0);
        return 0;
    }
    if ((id = g_6645c4->field_424) != -1 && (o = world_10c->types_74[id])) {
        G62C7CCPick pick;
        if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
            Snap_5E2690(&pick);
            o->Slot10(&pick.x, &pick.y, map_108, 0);
            if (!o->Slot9(world_10c, pick.x, pick.y, 0, 1, o->f6c, 0, 1, 1, 1, world_10c->f1a4, 0)) {
                M_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                void* obj;
                int oid;
                if (((C_vt622368_VT*)world_10c)->V42(&obj, &oid, -1, 0x33, -1, -1, 0, 0)
                    || ((C_vt622368_VT*)world_10c)->V42(&obj, &oid, -1, -1, 0x6d, -1, 0, 0))
                    map_108->cmd_68->M_58E4A0(obj, oid, 2, 0, 0, pick.x, pick.y, -1);
                g_6645c4->slot_004(0, 0);
                return 1;
            }
        }
    }
    g_6645c4->slot_004(0, 0);
    return 0;
}

// 0x5C7A00 — C_vt62C7CC (main view) hit list: the C_view hits (0x5D9B00) plus,
// when room is left, the object near (x, y) (0x5C7AB0) at level 4 prio 10.
struct G7A00Obj { int f0; int id_4; };
MATCH_FUNC(0x5C7A00)
int C_vt62C7CC::Hits_5C7A00(int x, int y, int lo, int hi, int slop, int max_level,
                                  int need_id)
{
    int n = Hits_5D9B00(x, y, lo, hi, slop, max_level, need_id);
    if (n < 64) {
        G7A00Obj* o = FindNear_5C7AB0(x, y);
        if (o) {
            g_771f08[n].id = o->id_4;
            g_771f08[n].level = 4;
            g_771f08[n].prio = 10;
            g_771f08[n].s8 = 0;
            g_771f08[n].sa = 0;
            n++;
        }
    }
    return n;
}

// 0x5C7A80 — C_vt62C7CC (main view): forwards all eight args to the C_view 0x5E1F30.
MATCH_FUNC(0x5C7A80)
int C_vt62C7CC::Thunk_5C7A80(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return Base_5E1F30(a, b, c, d, e, f, g, h);
}

// 0x5C7AB0 — C_vt62C7CC (main view, a C_view): object near screen (x, y).
// Picks the tile under the cursor (Pick mode 0x28); if its terrain is one of
// 7/8/0x1D/0x1E/0x1F, scans the 5x5 tiles around it for an object of type
// 0x32 or 0x165 whose tile footprint covers the picked tile. Note `yy <= h`
// (original off-by-one).
// WIP: only diff is the tile address in the inner loop: original
// `mov eax,[rowp]; mov eax,[eax]; add eax,edx; mov cl,[eax+0xd]`, ours copies
// the offset first (`mov eax,edx; mov ebp,[ecx]; mov cl,[eax+ebp+0xd]; add eax,ebp`).
struct G7AB0Type { char pad0[0x10]; short id_10; };
struct G7AB0Obj {
    char pad0[8];
    G7AB0Type* type_8;      // +0x08
    char padc[0x38 - 0xc];
    float x_38;             // +0x38
    float y_3c;             // +0x3c
};
struct G7AB0Tile {          // 28 bytes
    char pad0[5];
    unsigned char terrain_5;   // +0x05
    char pad6[0xd - 6];
    unsigned char count_d;     // +0x0d
    char pade[0x14 - 0xe];
    G7AB0Obj** objs_14;        // +0x14
    char pad18[0x1c - 0x18];
};
struct G7AB0Map {
    char pad0[8];
    int width_8;            // +0x08
    int height_c;           // +0x0c
    char pad10[0x8e8c - 0x10];
    G7AB0Tile** rows_8e8c;  // +0x8e8c
};
struct G7AB0Pick { float x; float y; short sx; short sy; void* obj; int f10; };
class C_vt62C7CC_7AB0 {
public:
    char pad0[0x110];
    G7AB0Map* map_110;      // +0x110
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, G7AB0Pick* out,
                     void* sel, int any);
    G7AB0Obj* FindNear_5C7AB0(int x, int y);
};

// height/rows re-read map_110 and the type id is re-read per compare (no
// cached `map`/`id` uses there): register weights then match (Scripts/permute.py).
MATCH_FUNC(0x5C7AB0)
G7AB0Obj* C_vt62C7CC_7AB0::FindNear_5C7AB0(int x, int y)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    G7AB0Pick pick;
    if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 0) != 0x33)
        return 0;
    int tx = (int)pick.x;
    int ty = (int)pick.y;
    if (tx < 0)
        return 0;
    G7AB0Map* map = map_110;
    int w = map->width_8;
    if (tx >= w || ty < 0)
        return 0;
    int h = map_110->height_c;
    if (ty >= h)
        return 0;
    G7AB0Tile** rows = map_110->rows_8e8c;
    unsigned char t = rows[ty][tx].terrain_5;
    if (t != 7 && t != 8 && t != 0x1d && t != 0x1e && t != 0x1f)
        return 0;
    for (int yy = ty - 2; yy <= ty + 2; yy++) {
        for (int xx = tx - 2; xx <= tx + 2; xx++) {
            if (xx < 0 || xx >= w || yy < 0 || yy > h)
                continue;
            G7AB0Tile* tile = &rows[yy][xx];
            int n = tile->count_d;
            for (int i = 0; i < n; i++) {
                G7AB0Obj* o = tile->objs_14[i];
                if (o->type_8->id_10 == 0x32 || o->type_8->id_10 == 0x165) {
                    int ox = (int)o->x_38;
                    int oy = (int)o->y_3c;
                    if (tx >= ox - 2 && tx <= ox + 1 && ty >= oy - 2 && ty <= oy + 1)
                        return o;
                }
            }
        }
    }
    return 0;
#endif
}

// 0x5C7C90 — slot 61 (can select object?): always when the map's +0x8ECE flag
// is clear or the object type is 0x2D/0x54, else the base 0x5EA410.
MATCH_FUNC(0x5C7C90)
int C_vt62C7CC::Slot61_5C7C90(G62C7CCObj* o)
{
    if (!map_110->f8ece)
        return 1;
    if (o) {
        short id = o->type_8->id_10;
        if (id == 0x2d || id == 0x54)
            return 1;
    }
    return Base_5EA410(o);
}

// 0x5C7CE0 — slot 62: cursor/action class for an object under mode m (1..3).
// Types 0x32/0x165 give 2; else by the type's +0x95 class (0x4F/0xEA..0xEC
// count as 3), the object's +0x48 state and the type's +0x97 byte. Switch
// cases in body order (4, 3, 2); case 2 falls into the default `r = 1`.
MATCH_FUNC(0x5C7CE0)
int C_vt62C7CC::Slot62_5C7CE0(G62C7CCObj* o, int m)
{
    G62C7CCType* t = o->type_8;
    short id = t->id_10;
    if (id == 0x32 || id == 0x165)
        return 2;
    unsigned char cls = t->f95;
    if (id == 0x4f || id == 0xea || id == 0xeb || id == 0xec)
        cls = 3;
    int r = 0;
    switch (cls) {
    case 4:
        if (m == 1 || m == 2)
            r = 5;
        else if (m == 3) {
            if (t->f97 != 7)
                r = 4;
        } else if (t->f97 != 7)
            r = 3;
        break;
    case 3:
        if (!o->f48) {
            if (m == 1 || m == 2)
                r = 2;
            else if (m == 3)
                r = 1;
        } else {
            if (m == 1 || m == 2)
                r = 2;
            else if (m == 3 && id == 0xc7)
                r = 1;
        }
        break;
    case 2:
        if (o->f48 > 2) {
            if (m == 1)
                r = 4;
            else if (m == 2)
                r = 3;
            else if (m == 3)
                r = 2;
            break;
        }
        if (m == 1 || m == 2) {
            r = 2;
            break;
        }
        if (m != 3)
            break;
    default:
        r = 1;
        break;
    }
    return r;
}

// 0x5C7E30 — C_vt62C7CC (main view): forwards five args to the C_view 0x5E1470.
MATCH_FUNC(0x5C7E30)
int C_vt62C7CC::Thunk_5C7E30(int a, int b, int c, int d, int e)
{
    return Base_5E1470(a, b, c, d, e);
}

// 0x5C7E60 — C_vt62C7CC (main view): keyboard/edge map scrolling. Reads the
// keyboard, maps hotkey group 2 entries 0..7 (via 0x5C84A0) plus the edge-scroll
// globals to dx/dy, scales the step by elapsed time / world scroll rate and moves
// the view through 0x4ACA30; redraws itself and +0x8b0 when it scrolled.
// WIP: matches byte-for-byte except one instruction's position: the original
// computes elapsed = now - last_8c4 before the `scrolling_8c8` test and copies
// `now` to edi after both field loads; VC6 sinks the subtraction into the else
// unless last_8c4 is volatile, and with volatile it emits `mov edi,eax` before
// the loads (orig: load 8c4, load 8c8, mov edi,eax, sub). Without volatile
// the mov lands right (after both loads) but the sub sinks; local copies of
// both fields, a volatile 8c8, `now -= last` forms: no exact form.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall GetKeyboardState(unsigned char* keys);
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
#endif
struct G7E60World {
    char pad0[0x8d4];
    unsigned long scroll_div_8d4;     // +0x8d4
    float scroll_max_8d8;   // +0x8d8
};
struct G7E60View {
    char pad0[0x168];
    float x_168;            // +0x168
    float y_16c;            // +0x16c
    void SetView_4ACA30(float x, float y, int a3);
};
struct G7E60Wnd {
    int f0;
    void* hwnd_4;           // +0x4
};
struct G7E60Game {
    char pad0[0x24];
    G7E60World* world_24;   // +0x24
    char pad28[0x1d8 - 0x28];
    int state_1d8;          // +0x1d8
    int M_41F660(int a);
};
extern G7E60Game* g_G7E60_6645C4;
extern int g_G7E60_7715D8;   // 0x7715D8 edge-scroll active
extern int g_G7E60_7715DC;   // 0x7715DC edge-scroll direction

class C_vt62C7CC_7E60 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Redraw_20(int a);
    char pad4[0x20 - 4];
    G7E60Wnd* wnd_20;       // +0x20
    char pad24[0x78 - 0x24];
    int active_78;          // +0x78
    char pad7c[0x10c - 0x7c];
    G7E60View* view_10c;    // +0x10c
    char pad110[0x8b0 - 0x110];
    C_vt62C7CC_7E60* child_8b0; // +0x8b0
    char pad8b4[0x8c4 - 0x8b4];
    unsigned long last_8c4; // +0x8c4
    int scrolling_8c8;      // +0x8c8
    bool Key_5C84A0(int group, int idx, unsigned char* keys);
    int KeyScroll_5C7E60();
    int Scroll_5C81F0(int dir);
};

// 0x5C7E60 — keyboard/edge scroll of the main view. `elapsed` is read twice
// (in f and in t's quotient): with one use VC6 sinks `now - last` into the
// else arm; two uses keep it before the branch as in the original.
// Edge-scroll direction 3 really sets dy = -1 (jump table: cases 2 and 3 share).
MATCH_FUNC(0x5C7E60)
int C_vt62C7CC_7E60::KeyScroll_5C7E60()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (g_G7E60_6645C4->M_41F660(0) == 1)
        goto fail;
    {
        int st = g_G7E60_6645C4->state_1d8;
        if (st != 4 && st != 6 && st != 7 && st != 5)
            goto fail;
    }
    if (GetForegroundWindow() != wnd_20->hwnd_4 || !active_78)
        goto fail;
    {
        unsigned char keys[256];
        GetKeyboardState(keys);
        short dx = 0;
        short dy = 0;
        int result = 0;
        G7E60World* world = g_G7E60_6645C4->world_24;
        if (view_10c) {
            if (Key_5C84A0(2, 0, keys))
                dx = -1;
            else if (Key_5C84A0(2, 1, keys))
                dx = 1;
            if (Key_5C84A0(2, 2, keys))
                dy = -1;
            else if (Key_5C84A0(2, 3, keys))
                dy = 1;
            if (Key_5C84A0(2, 4, keys))
                dx = -1;
            else if (Key_5C84A0(2, 5, keys))
                dx = 1;
            if (Key_5C84A0(2, 6, keys))
                dy = -1;
            else if (Key_5C84A0(2, 7, keys))
                dy = 1;
            if (g_G7E60_7715D8) {
                switch (g_G7E60_7715DC) {
                case 0:
                    dx = -1;
                    break;
                case 1:
                    dx = 1;
                    break;
                case 2:
                case 3:
                    dy = -1;
                    break;
                }
            }
            if (dx != 0 || dy != 0) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - last_8c4;
                float step;
                if (!scrolling_8c8) {
                    step = 1.0f;
                    scrolling_8c8 = 1;
                } else {
                    float f = (float)elapsed / (float)world->scroll_div_8d4;
                    float t = (float)(int)((float)elapsed / (float)world->scroll_div_8d4);
                    step = t + ((f - t) < 0.5f ? 0.0f : 0.5f);
                }
                if (step > world->scroll_max_8d8)
                    step = world->scroll_max_8d8;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > world->scroll_max_8d8)
                        step2 = world->scroll_max_8d8;
                    if (dx == -1)
                        view_10c->SetView_4ACA30(view_10c->x_168 - step, view_10c->y_16c - step, 0);
                    else if (dx == 1)
                        view_10c->SetView_4ACA30(view_10c->x_168 + step, view_10c->y_16c + step, 0);
                    if (dy == -1)
                        view_10c->SetView_4ACA30(view_10c->x_168 + step2, view_10c->y_16c - step2, 0);
                    else if (dy == 1)
                        view_10c->SetView_4ACA30(view_10c->x_168 - step2, view_10c->y_16c + step2, 0);
                    last_8c4 = now;
                    result = 1;
                }
            }
        }
        if (dx == 0 && dy == 0)
            scrolling_8c8 = 0;
        if (result) {
            Redraw_20(1);
            if (child_8b0)
                child_8b0->Redraw_20(1);
        }
        return result;
    }
fail:
    scrolling_8c8 = 0;
    return 0;
#endif
}

// 0x5C81F0 — scroll the view one step in direction `dir` (0..3: -x, +x,
// -y, +y), same timing/step rules as the key scroll 0x5C7E60.
// Same two-use `elapsed` shape as 0x5C7E60.
MATCH_FUNC(0x5C81F0)
int C_vt62C7CC_7E60::Scroll_5C81F0(int dir)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (g_G7E60_6645C4->M_41F660(0))
        goto fail;
    {
        int st = g_G7E60_6645C4->state_1d8;
        if (st != 4 && st != 6 && st != 7 && st != 5)
            goto fail;
    }
    if (GetForegroundWindow() != wnd_20->hwnd_4 || !active_78)
        goto fail;
    {
        G7E60World* world = g_G7E60_6645C4->world_24;
        int result = 0;
        short dx = 0;
        short dy = 0;
        if (view_10c) {
            switch (dir) {
            case 0:
                dx = -1;
                break;
            case 1:
                dx = 1;
                break;
            case 2:
                dy = -1;
                break;
            case 3:
                dy = 1;
                break;
            }
            if (dx != 0 || dy != 0) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - last_8c4;
                float step;
                if (!scrolling_8c8) {
                    step = 1.0f;
                    scrolling_8c8 = 1;
                } else {
                    float f = (float)elapsed / (float)world->scroll_div_8d4;
                    float t = (float)(int)((float)elapsed / (float)world->scroll_div_8d4);
                    step = t + ((f - t) < 0.5f ? 0.0f : 0.5f);
                }
                if (step > world->scroll_max_8d8)
                    step = world->scroll_max_8d8;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > world->scroll_max_8d8)
                        step2 = world->scroll_max_8d8;
                    if (dx == -1)
                        view_10c->SetView_4ACA30(view_10c->x_168 - step, view_10c->y_16c - step, 0);
                    else if (dx == 1)
                        view_10c->SetView_4ACA30(view_10c->x_168 + step, view_10c->y_16c + step, 0);
                    if (dy == -1)
                        view_10c->SetView_4ACA30(view_10c->x_168 + step2, view_10c->y_16c - step2, 0);
                    else if (dy == 1)
                        view_10c->SetView_4ACA30(view_10c->x_168 - step2, view_10c->y_16c + step2, 0);
                    last_8c4 = now;
                    result = 1;
                }
            }
        }
        if (dx == 0 && dy == 0)
            scrolling_8c8 = 0;
        if (result) {
            Redraw_20(1);
            if (child_8b0)
                child_8b0->Redraw_20(1);
        }
        return result;
    }
fail:
    scrolling_8c8 = 0;
    return 0;
#endif
}

// 0x5C84A0 — C_vt62C7CC (main view): is hotkey (group, idx) held? Looks the
// key up in the hotkey grid (game +0x10A4, 0x472E50); edge scroll counts as
// held. `if (..) return 1; return 0;` gives the seta (a bare `>` gives sbb/neg).
class G84A0Grid {
public:
    int Get_472E50(int row, int col, unsigned char* f8, unsigned char* f9, unsigned char* fa);
};
MATCH_FUNC(0x5C84A0)
bool C_vt62C7CC::Key_5C84A0(int group, int idx, unsigned char* keys)
{
    unsigned char f8, f9, fa;
    int key = ((G84A0Grid*)g_6645c4->field_10A4)->Get_472E50(group, idx, &f8, &f9, &fa);
    if (g_G7E60_7715D8)
        return 1;
    if (keys[key] > 1)
        return 1;
    return 0;
}

// 0x5C84F0 — slot 66 (drag): the base 0x5DAFC0, then pick the tiles under
// (c, d) and (a, b); on screen 0x7C with e set, map slot 16 draws from the
// last drag tile (+0x308/+0x30C) to the new one, which is then stored.
MATCH_FUNC(0x5C84F0)
int C_vt62C7CC::Slot66_5C84F0(int a, int b, int c, int d, int e)
{
    if (!Base_5DAFC0(a, b, c, d, e))
        return 0;
    G62C7CCPick pick;
    if (Pick_5D5BD0(0x28, 0, c, d, &pick, 0) != 0x33)
        return 0;
    int x1 = (int)pick.x;
    int y1 = (int)pick.y;
    Pick_5D5BD0(0x28, 0, a, b, &pick, 0);
    if (g_6645c4->field_1DC == 0x7c && e)
        map_110->Slot16(f308, f30c, x1, y1, g_6645c4->field_1E0);
    f308 = x1;
    f30c = y1;
    return 1;
}
