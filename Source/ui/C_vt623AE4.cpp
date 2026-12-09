// C_vt623AE4 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt623AE4.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4C9FF0 — tail-call forwarder to 0x4C1160.
extern void sub_4C1160();

// 0x4CA060 — run the reset helper and report success.
class T4C1510 {
public:
    void Other_4C1510();
};

class Td4c9ff0 {
public:
    void Other_4c9ff0();
};

// 0x4CA000 — construct via helper then install vtable 0x623AE4.
extern char g_vt_623AE4;
class Tc4C0F90 {
public:
    void Other_4C0F90(int a1);
};
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x4C9FA0 — constructor: base ctor 0x4C0AE0, then vtable 0x623AE4.
MATCH_FUNC(0x4C9FA0)
C_vt623AE4* C_vt623AE4::Init_4C9FA0(int a1, int a2, int a3, int a4)
{
    Ctor_4C0AE0(a1, a2, a3, a4);
    *(void**)this = &g_vt_623AE4;
    return this;
}

MATCH_FUNC(0x4C9FD0)
C_vt623AE4* C_vt623AE4::D_4C9FD0(int flags)
{
    ((Td4c9ff0*)this)->Other_4c9ff0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4C9FF0)
void __cdecl sub_4C9FF0()
{
    sub_4C1160();
}
MATCH_FUNC(0x4CA000)
C_vt623AE4* C_vt623AE4::Init_4CA000(int a1)
{
    ((Tc4C0F90*)this)->Other_4C0F90(a1);
    *(void**)this = &g_vt_623AE4;
    return this;
}
// 0x4CA020 — slot: run the base generator 0x4C14B0 with the 5th flag replaced
// by "game object +0x1230 byte is clear".
MATCH_FUNC(0x4CA020)
char C_vt623AE4::M_4CA020(int a1, int a2, int a3, int a4, char a5)
{
    a5 = g_6645c4->Get_5BB0F0() == 0;
    M_4C14B0(a1, a2, a3, a4, a5);
    return 1;
}

MATCH_FUNC(0x4CA060)
char C_vt623AE4::M_4CA060()
{
    ((T4C1510*)this)->Other_4C1510();
    return 1;
}

// 0x4CA070 — slot 8: base land setup 0x4C1910, then randomise the land
// corner/edge anchors (types < 5 and 8), the teams (types 2..6 and 8) and
// the per-land size (types 5 and 8: 70% of the inner map area split evenly).
extern int __cdecl rand_5FCA45();
extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);
MATCH_FUNC(0x4CA070)
void C_vt623AE4::M_4CA070(int a1)
{
    int i;
    M_4C1910(a1);
    if (type_3c < 5) {
        if (rand_5FCA45() < 0x3fff) {
            f_1468 = -1;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].f_20 = -1;
        }
        if (rand_5FCA45() < 0x3fff) {
            f_146c = -1;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].f_24 = -1;
        }
        if (rand_5FCA45() < 0x3fff) {
            f_1470 = w_14;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].f_28 = w_14;
        }
        if (rand_5FCA45() < 0x3fff) {
            f_1474 = h_18;
            for (i = 0; i < land_count_1460; i++)
                land_44[i].f_2c = h_18;
        }
    }
    if (type_3c == 8) {
        if (rand_5FCA45() < 0x3fff) {
            f_1470 = w_14;
            f_1468 = -1;
            for (i = 0; i < land_count_1460; i++) {
                land_44[i].f_20 = -1;
                land_44[i].f_28 = w_14;
            }
        } else {
            f_1474 = h_18;
            f_146c = -1;
            for (i = 0; i < land_count_1460; i++) {
                land_44[i].f_24 = -1;
                land_44[i].f_2c = h_18;
            }
        }
    }
    if ((type_3c >= 2 && type_3c <= 6) || type_3c == 8) {
        if (rand_5FCA45() < 0x3fff) {
            if (rand_5FCA45() < 0x3fff) {
                for (i = 0; i < land_count_1460; i += 2)
                    land_44[i].team_18 = 0;
            } else {
                for (i = 0; i < land_count_1460; i += 2)
                    land_44[i].team_18 = (unsigned char)i;
            }
            if (rand_5FCA45() < 0x3fff) {
                for (i = 1; i < land_count_1460; i += 2)
                    land_44[i].team_18 = 1;
            } else {
                for (i = 1; i < land_count_1460; i += 2)
                    land_44[i].team_18 = (unsigned char)i;
            }
            M_4CACC0();
        } else if (type_3c == 4) {
            for (i = 0; i < land_count_1460; i++)
                land_44[i].team_18 = 0;
            b_1464 = 0;
        } else if (type_3c >= 5) {
            for (i = 0; i < land_count_1460; i++)
                land_44[i].team_18 = 0;
        }
    }
    if (type_3c == 5 || type_3c == 8) {
        int total = (int)((float)((w_14 - 0x28) * (h_18 - 0x14)) * 0.7f);
        for (i = 0; i < land_count_1460; i++)
            land_44[i].size_00 = total / land_count_1460;
    }
    sub_4378C0(g_669558, "Random Map land initilization, rand: %d", rand_5FCA45());
}

// 0x4CA390 — slot 0xC: base terrain setup 0x4C2050, scale every non-water
// terrain amount by the map type's coverage, then 1/8 of the time reshape the
// forest/desert/water patches.
// Remaining diff (19 lines): in the type-13/10/6 arms VC6 hoists the
// `f_1c = 2/0` store above the f_00/f_0c updates (original keeps source
// order), and the last loop swaps eax/ecx (pointer vs type). The record
// pointer local fixed the strength-reduction anchor (+0x1488). permute x5: 19.
WIP_FUNC(0x4CA390)
void C_vt623AE4::M_4CA390()
{
    int i;
    int area = maps_571c[type_3c].terrain_pct_20 * h_18 * w_14 / 100;
    M_4C2050();
    float scale = (float)area * 0.00005f;
    for (i = 0; i < terr_count_2580; i++) {
        if (terr_147c[i].type_08 != 6 && scale > 1.0)
            terr_147c[i].f_0c = (int)((float)terr_147c[i].f_0c * scale);
    }
    if (rand_5FCA45() < 0x1fff) {
        for (i = 0; i < terr_count_2580; i++) {
            S6237E0Terrain* r = &terr_147c[i];
            int t = r->type_08;
            if (t == 13) {
                r->f_00 *= 3;
                r->f_0c *= 3;
                r->f_1c = 2;
            } else if (t == 20) {
                r->f_00 /= 2;
                r->f_0c /= 2;
            } else if (t == 19) {
                r->f_00 /= 2;
                r->f_0c /= 2;
            } else if (t == 10) {
                r->f_00 /= 2;
                r->f_0c /= 2;
                r->f_1c = 2;
            } else if (t == 6) {
                r->f_00 *= 2;
                r->f_1c = 0;
            }
        }
    } else {
        for (i = 0; i < terr_count_2580; i++) {
            S6237E0Terrain* r = &terr_147c[i];
            int t = r->type_08;
            if (t == 6)
                r->f_1c = 0;
            else if (t == 10 || t == 13)
                r->f_1c = 2;
        }
    }
    sub_4378C0(g_669558, "Random Map terrain initilization, rand: %d", rand_5FCA45());
}

// 0x4CAC30 — slot 0x14: base elevation setup 0x4C2360, then scale every
// elevation amount by 70..130% (x5 on map type 7).
MATCH_FUNC(0x4CAC30)
void C_vt623AE4::M_4CAC30()
{
    M_4C2360();
    float scale = ((float)rand_5FCA45() * 0.001831110566854477f + 70.0f) * 0.01f;
    if (type_3c == 7)
        scale *= 5.0f;
    for (int i = 0; i < elev_count_50e0; i++)
        elev_4798[i].f_00 = (int)((float)elev_4798[i].f_00 * scale);
    sub_4378C0(g_669558, "Random Map elevation initilization, rand: %d", rand_5FCA45());
}

// 0x4CACC0 — build the land-connection generator: one group holding every
// land's position (defaults per member, members 1 and 22 tuned), then run it
// by constructing a C_vt623A5C (0x22B90 bytes) on the stack image; the object
// is not kept.
#include "ui/C_vt623A5C.hpp"
class T4C9980_4C9980 {   // local view kept: a real C++ ctor gives the new-expression EH state
public:
    char pad_00[0x22b90];
    T4C9980_4C9980(int map, C_vt623AE4* owner, Init623A5C* src);
};
MATCH_FUNC(0x4CACC0)
void C_vt623AE4::M_4CACC0()
{
    Init623A5C s;
    int i;
    s.group_count = 1;
    for (i = 0; i < 40; i++) {
        s.groups[0].f_04[i] = 1;
        s.groups[0].f_a4[i] = 0;
        s.groups[0].f_144[i] = -1;
        s.groups[0].f_1e4[i] = 1.0f;
    }
    s.groups[0].f_a4[1] = 1;
    s.groups[0].f_04[1] = 2;
    s.groups[0].f_04[22] = 2;
    s.groups[0].f_a4[22] = 1;
    s.groups[0].f_1e4[1] = 7.0f;
    s.groups[0].f_1e4[22] = 14.0f;
    s.groups[0].f_1e4[4] = 2.0f;
    s.groups[0].f_144[1] = 4;
    s.groups[0].f_144[22] = 4;
    s.groups[0].count = land_count_1460;
    for (i = 0; i < s.groups[0].count; i++) {
        s.pos_00[i].x = land_44[i].x_08;
        s.pos_00[i].y = land_44[i].y_0c;
    }
    new T4C9980_4C9980(map_0c, this, &s);
    sub_4378C0(g_669558, "Random Map shallows initilization, rand: %d", rand_5FCA45());
}
