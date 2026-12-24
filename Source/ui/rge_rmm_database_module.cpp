// RGE_RMM_Database_Module — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_vt6237E0.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

// 0x4C0AE0 — vtable-0x6237E0 text constructor: base grid init 0x4BF1C0(0,0,0),
// +0x38 = 0, +0x3C = -1, +0x40 = 0, then four text files (fopen 0x5FCE01,
// fscanf 0x5FE1FC, fclose 0x5FCD00): a4 = the map type list at +0x5718
// (0x48-byte records, first int each), a1 = per-record header + land list
// (0x2C-byte lands), a2 = terrain blocks (+0x30, 0x18-byte elements),
// a3 = object blocks (+0x38, 0x2C-byte elements). No EH frame: only CRT calls.
// The terrain-block loop goes through `pp`, a named field pointer first
// referenced (= 0) before the a2 file: its symbol id (0x17) puts b->p first,
// the original [p + off] SIB order (docs/matching.md, "SIB base/index order").
extern int __cdecl sub_5FE1FC(void* f, char* fmt, ...);     // fscanf
typedef int (__cdecl* Scan1_4C0AE0)(void* f, char* fmt, void* a);
typedef int (__cdecl* Scan5_4C0AE0)(void* f, char* fmt, void*, void*, void*, void*, void*);
typedef int (__cdecl* Scan9_4C0AE0)(void* f, char* fmt, void*, void*, void*, void*, void*,
                                     void*, void*, void*, void*);
typedef int (__cdecl* Scan12_4C0AE0)(void* f, char* fmt, void*, void*, void*, void*, void*,
                                      void*, void*, void*, void*, void*, void*, void*);
struct TerrBlk_4C0AE0 { int n; S6237E0MapTerr* p; };
struct SpotBlk_4C0AE0 { int n; S6237E0MapSpot* p; };
#include "ui/C_cluster_4BF6B0.hpp"   // folded: T4BF1C0_4C0AE0, T4BF1C0_62388C
#include "vtable.h"

MATCH_FUNC(0x4C0AE0)
RGE_RMM_Database_Module* RGE_RMM_Database_Module::Ctor_4C0AE0(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4)
{
    void* f;
    int idx;
    int n1, n2, n3;
    int t28, t2c, t30, t34, t38;
    int t3c, t40;
    int i;

    ((RGE_RANDOM_MAP_MODULE*)this)->Init_4BF1C0(0, 0, 0);
    SET_VTABLE(this, 6237E0);
    world_38 = 0;
    map_type_3c = -1;
    player_count_40 = 0;
    f = fopen_5FCE01((char*)ADDR(a4), g_str_r_64D2B4);
    if (f)
    {
        ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_653AB8, &map_count_5718);
        if (map_count_5718 > 0)
        {
            maps_571c = (S6237E0Map*)calloc_5F8FF0(map_count_5718, sizeof(S6237E0Map));
            for (i = 0; i < map_count_5718; i++)
                ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, i + maps_571c);
        }
        else
            maps_571c = 0;
        fclose_5FCD00(f);
    }
    else
    {
        maps_571c = 0;
        map_count_5718 = 0;
    }
    if (map_count_5718 > 0)
    {
        f = fopen_5FCE01((char*)ADDR(a1), g_str_r_64D2B4);
        if (f)
        {
            ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, &n1);
            for (a4 = 0; a4 < n1; a4++)
            {
                ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, &idx);
                S6237E0MapHdr* h = (S6237E0MapHdr*)&maps_571c[idx].pad_00[4];
                ((Scan9_4C0AE0)sub_5FE1FC)(f, g_str_d_d_d_d_d_d_d_d_d_653A9C, &h->n_24, &h->f_00, &h->f_04,
                    &h->f_08, &h->f_0c, &h->b_10, &h->f_14, &h->b_18, &h->pct_1c);
                if (h->n_24 > 0)
                {
                    h->p_28 = (S6237E0MapLand*)calloc_5F8FF0(h->n_24, sizeof(S6237E0MapLand));
                    for (int k = 0; k < h->n_24; k++)
                    {
                        S6237E0MapLand* l = h->p_28 + k;
                        ((Scan12_4C0AE0)sub_5FE1FC)(f, g_str_d_d_d_d_d_d_d_d_d_d_d_d_653A78, &l->f_00, &t28, &l->f_08,
                            &l->f_0c, &t2c, &t30, &l->f_14, &l->f_18, &t34, &t38,
                            &l->f_20, &l->f_24);
                        h->p_28[k].b_04 = (unsigned char)t28;
                        h->p_28[k].b_10 = (unsigned char)t2c;
                        h->p_28[k].b_11 = (unsigned char)t30;
                        h->p_28[k].b_1c = (unsigned char)t34;
                        h->p_28[k].b_1d = (unsigned char)t38;
                        h->p_28[k].f_28 = 8;
                    }
                }
                else
                    h->p_28 = 0;
            }
            fclose_5FCD00(f);
        }
        S6237E0MapTerr** pp = 0;  // first reference here: SIB order (docs/matching.md)
        f = fopen_5FCE01((char*)ADDR(a2), g_str_r_64D2B4);
        if (f)
        {
            ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, &n2);
            for (a4 = 0; a4 < n2; a4++)
            {
                ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, &idx);
                TerrBlk_4C0AE0* b = (TerrBlk_4C0AE0*)&maps_571c[idx].n_30;
                ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, b);
                pp = &b->p;
                if (b->n > 0)
                {
                    b->p = (S6237E0MapTerr*)calloc_5F8FF0(b->n, sizeof(S6237E0MapTerr));
                    for (int k = 0; k < b->n; k++)
                    {
                        ((Scan5_4C0AE0)sub_5FE1FC)(f, g_str_d_d_d_d_d_653A68, &(*pp)[k].f_00, &(*pp)[k].f_04,
                            &(*pp)[k].f_08, &(*pp)[k].f_0c, &(*pp)[k].f_10);
                        (*pp)[k].f_14 = 0x14;
                    }
                }
                else
                    b->p = 0;
            }
            fclose_5FCD00(f);
        }
        f = fopen_5FCE01((char*)ADDR(a3), g_str_r_64D2B4);
        if (f)
        {
            ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, &n3);
            for (a4 = 0; a4 < n3; a4++)
            {
                ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, &idx);
                SpotBlk_4C0AE0* b = (SpotBlk_4C0AE0*)&maps_571c[idx].n_38;
                ((Scan1_4C0AE0)sub_5FE1FC)(f, g_str_d_64DAF4, b);
                if (b->n > 0)
                {
                    b->p = (S6237E0MapSpot*)calloc_5F8FF0(b->n, sizeof(S6237E0MapSpot));
                    for (int k = 0; k < b->n; k++)
                    {
                        ((Scan12_4C0AE0)sub_5FE1FC)(f, g_str_d_d_d_d_d_d_d_d_d_d_d_d_653A78, &b->p[k].f_00, &b->p[k].f_04,
                            &t3c, &t40, &b->p[k].f_0c, &b->p[k].f_10, &b->p[k].f_14, &b->p[k].f_18,
                            &b->p[k].f_1c, &b->p[k].f_20, &b->p[k].f_24, &b->p[k].f_28);
                        b->p[k].b_08 = (unsigned char)t3c;
                        b->p[k].b_09 = (unsigned char)t40;
                    }
                }
                else
                    b->p = 0;
            }
            fclose_5FCD00(f);
        }
        return this;
    }
    map_count_5718 = 0;
    maps_571c = 0;
    return this;
}

#include "ui/C_vt6237E0.hpp"
MATCH_FUNC(0x4C0F70)
RGE_RMM_Database_Module* RGE_RMM_Database_Module::D_4C0F70(int flags)
{
    (this)->Destroy_4C1160();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4C0F90 — vtable-0x6237E0 load constructor: base grid init 0x4BF1C0(0,0,0)
// (real base ctor/dtor view for the EH frame), +0x38 = 0, +0x3C = -1,
// +0x40 = 0, then read the {count, records} list at +0x5718 from fd: the
// 0x48-byte records, and for each its 0x2C-byte header (with a 0x2C-byte
// sub-array) and three {count, array} blocks at +0x30/+0x38/+0x40
// (0x18/0x2C/0x18-byte elements), allocating each through 0x5F8FF0.
// WIP (13 lines): semantics and block shape match (per-block pointer locals
// were needed; b3 assigned before b2 fixes the later rotation). Left: the
// record address add (original `mov edx,[this+0x571C]; mov eax,off;
// add eax,edx`, ours eax/edi) and the four block-pointer leas, where the
// original computes b3 last as `add eax,0x40` (in source order h,b1,b2,b3
// the leas match but every later scratch register rotates, 32 lines).
// Tried &p[i] / i + p / int arithmetic, a {n, p} struct for the outer list,
// direct member access without locals, all declaration/assignment orders,
// permute --climb 5.
// W8-7: C2 add-order lever: a `S4C0F90Rec** pp = &list_5718.p` base with 5..7
// dead pads before it puts the offset first (as the original) but the base
// load then lands in ebx after the offset load (orig: base into edx first);
// b2-before-b3 with that: 27. A `self` copy is folded. Not counter-sensitive.
// W9-6 (opdump5): the record add is `16d [this+0x571c]{1c007} + SR off id
// 0x12b {14ac0}`: the base is a load through CSE temp 0xEB (&list_5718.p,
// hash (0xEB&3)<<14 = 0xC000), so it wins; it needs a temp id = 0/1 mod 4.
// An allocation local for the record list leaves the temp ids unchanged.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);

class B4C0F90 {
public:
    void* vtbl_00;
    char pad_04[PAD(0x38 - 4, 88)];
    B4C0F90(PTRINT a1, PTRINT a2, char a3);   // 0x4BF1C0
    ~B4C0F90();                          // 0x4BF2A0
};
struct S4C0F90Sub2c { char b[0x2c]; };
struct S4C0F90Sub18 { char b[0x18]; };
struct S4C0F90Hdr {               // 0x2C bytes read at once
    char pad_00[0x24];
    int n_24;
    S4C0F90Sub2c* p_28;
};
struct S4C0F90Blk18 { int n; S4C0F90Sub18* p; };
struct S4C0F90Blk2c { int n; S4C0F90Sub2c* p; };
struct S4C0F90Rec {
    int f_00;
    S4C0F90Hdr hdr_04;            // +0x04
    S4C0F90Blk18 b_30;            // +0x30
    S4C0F90Blk2c b_38;            // +0x38
    S4C0F90Blk18 b_40;            // +0x40
};
class C_vt6237E0_4C0F90 : public B4C0F90 {
public:
    PTRINT f_38;                     // +0x38
    int f_3c;                     // +0x3C
    int f_40;                     // +0x40
    char pad_44[PAD(0x5718 - 0x44, 22228)];
    struct { int n; S4C0F90Rec* p; } list_5718;   // +0x5718
    C_vt6237E0_4C0F90(int fd);
};

// W12: declaring b1, b2, b3 in that order gives the original's lea ebx/lea ebp/add eax,0x40 block, but
// every later rr pick shifts by one (23): the original forms r as `offset + p` with two rr picks
// (mov edx,p; mov eax,[off]; add eax,edx) where ours loads p into eax (r) and the offset into edi.
// `list.p + i`, `&p[i]`, char-offset forms, `r = p; r += i;`, a p local: no change.
// wave 4 2026-12-21: MATCH with no record local: each block pointer indexes the list itself
// (`&list_5718.p[i].b_30`), declared in field order h, b1, b2, b3.
MATCH_FUNC(0x4C0F90)
C_vt6237E0_4C0F90::C_vt6237E0_4C0F90(int fd) : B4C0F90(0, 0, 0)
{
    SET_VTABLE(this, 6237E0);
    f_38 = 0;
    f_3c = -1;
    f_40 = 0;
    READ_RECS(sub_4BE980, fd, &list_5718, 1, 8, "ip");
    if (list_5718.n > 0)
    {
        list_5718.p = (S4C0F90Rec*)calloc_5F8FF0(list_5718.n, sizeof(S4C0F90Rec));
        READ_RECS(sub_4BE980, fd, list_5718.p, list_5718.n, 0x48, "i|10ip|ip|ip|ip");
        for (int i = 0; i < list_5718.n; i++)
        {
            S4C0F90Hdr* h = &list_5718.p[i].hdr_04;
            S4C0F90Blk18* b1 = &list_5718.p[i].b_30;
            S4C0F90Blk2c* b2 = &list_5718.p[i].b_38;
            S4C0F90Blk18* b3 = &list_5718.p[i].b_40;
            READ_RECS(sub_4BE980, fd, h, 1, 0x2c, "10ip");
            if (h->n_24 > 0)
            {
                h->p_28 = (S4C0F90Sub2c*)calloc_5F8FF0(h->n_24, sizeof(S4C0F90Sub2c));
                sub_4BE980(fd, h->p_28, h->n_24 * 0x2c);
            }
            READ_RECS(sub_4BE980, fd, b1, 1, 8, "ip");
            if (b1->n > 0)
            {
                b1->p = (S4C0F90Sub18*)calloc_5F8FF0(b1->n, sizeof(S4C0F90Sub18));
                sub_4BE980(fd, b1->p, b1->n * 0x18);
            }
            READ_RECS(sub_4BE980, fd, b2, 1, 8, "ip");
            if (b2->n > 0)
            {
                b2->p = (S4C0F90Sub2c*)calloc_5F8FF0(b2->n, sizeof(S4C0F90Sub2c));
                sub_4BE980(fd, b2->p, b2->n * 0x2c);
            }
            READ_RECS(sub_4BE980, fd, b3, 1, 8, "ip");
            if (b3->n > 0)
            {
                b3->p = (S4C0F90Sub18*)calloc_5F8FF0(b3->n, sizeof(S4C0F90Sub18));
                sub_4BE980(fd, b3->p, b3->n * 0x18);
            }
        }
    }
}

// Base grid (RGE_RANDOM_MAP_MODULE) helpers and the raw vtable slots used below.
// local view kept: RGE_RMM_Database_Module keeps the guest vtable word as a plain field.
#include "ui/C_cluster_4BF6B0.hpp"
class T6237E0VT {
public:
    virtual void Del_00(int flags);       // +0x00 scalar deleting dtor
    virtual void v_04();
    virtual void Slot_08(char a1);        // +0x08 (0x4C1910)
    virtual void Slot_0C();               // +0x0C (0x4C2050)
    virtual void Slot_10();               // +0x10
    virtual void Slot_14();               // +0x14 (0x4C2360)
};

// 0x4C1160 — dtor body: reinstall the 0x6237E0 vtable, free the four blocks
// of every +0x571C map record and the record list, then the grid dtor 0x4BF2A0.
MATCH_FUNC(0x4C1160)
void RGE_RMM_Database_Module::Destroy_4C1160()
{
    SET_VTABLE(this, 6237E0);
    if (map_count_5718 > 0 && maps_571c) {
        for (int i = 0; i < map_count_5718; i++) {
            if (maps_571c[i].n_28 > 0)
                free_5F90B0(maps_571c[i].p_2c);
            if (maps_571c[i].n_30 > 0)
                free_5F90B0(maps_571c[i].p_34);
            if (maps_571c[i].n_38 > 0)
                free_5F90B0(maps_571c[i].p_3c);
            if (maps_571c[i].n_40 > 0)
                free_5F90B0(maps_571c[i].p_44);
        }
        free_5F90B0(maps_571c);
        map_count_5718 = 0;
    }
    ((RGE_RANDOM_MAP_MODULE*)this)->D_4BF2A0();
}

// 0x4C1240 — save counterpart of the 0x4C0F90 load ctor: the {count, records}
// list at +0x5718, then per record its 0x2C-byte header (+ sub-array) and the
// three {count, array} blocks at +0x30/+0x38/+0x40.
// WIP: same 3-line root as 0x4C0F90: the record address is `mov edx,[this+
// 0x571C]; mov eax,off; add eax,edx` in the original, ours loads the base
// into eax and the offset into edi; the two later size/pointer push pairs
// rotate from it. Tried i+p, p+i, &p[i], char* offset forms, a base local,
// RGE_RMM_Database_Module's own map fields.
// W8-7: same pp+pads result as 0x4C0F90 (order fixed, base in ebx), `self`
// copy and per-call size locals: 14.
// W9-6 (opdump5): base temp 0xC5 (&maps_571c, hash 0x4007) vs SR offset
// 0xF6 (0x3D80); needs temp id 0 mod 4 (0xC4/0xC8). Reading the pointer as
// `*(S6237E0Map**)(&map_count_5718 + 1)` is canonicalised to the same temp.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
// WIP: 9 instructions differ (was 14; permute: declared b3 before b2). Left: record-address register roles (base temp vs SR offset).
// wave 4 2026-12-21: MATCH like 0x4C0F90: no record local (`&maps_571c[i].n_30` per block), the
// permuter's b3-before-b2 undone (field order h, b1, b2, b3).
MATCH_FUNC(0x4C1240)
char RGE_RMM_Database_Module::Save_4C1240(int fd)
{
    WRITE_RECS(sub_4BEBD0, fd, &map_count_5718, 1, 8, "ip");
    if (map_count_5718 > 0)
    {
        WRITE_RECS(sub_4BEBD0, fd, maps_571c, map_count_5718, 0x48, "i|10ip|ip|ip|ip");
        for (int i = 0; i < map_count_5718; i++)
        {
            S4C0F90Hdr* h = (S4C0F90Hdr*)((char*)&maps_571c[i] + sizeof(void*));
            S4C0F90Blk18* b1 = (S4C0F90Blk18*)&maps_571c[i].n_30;
            S4C0F90Blk2c* b2 = (S4C0F90Blk2c*)&maps_571c[i].n_38;
            S4C0F90Blk18* b3 = (S4C0F90Blk18*)&maps_571c[i].n_40;
            WRITE_RECS(sub_4BEBD0, fd, h, 1, 0x2c, "10ip");
            if (h->n_24 > 0)
                sub_4BEBD0(fd, h->p_28, h->n_24 * 0x2c);
            WRITE_RECS(sub_4BEBD0, fd, b1, 1, 8, "ip");
            if (b1->n > 0)
                sub_4BEBD0(fd, b1->p, b1->n * 0x18);
            WRITE_RECS(sub_4BEBD0, fd, b2, 1, 8, "ip");
            if (b2->n > 0)
                sub_4BEBD0(fd, b2->p, b2->n * 0x2c);
            WRITE_RECS(sub_4BEBD0, fd, b3, 1, 8, "ip");
            if (b3->n > 0)
                sub_4BEBD0(fd, b3->p, b3->n * 0x18);
        }
    }
    return 1;
}

// 0x4C13A0 — slot +0x04: create the terrain (0x4CAE20), land (0x4C3030),
// 0x4C3A50 and elevation (0x4C25B0) sub-generators (each registers itself
// with this grid), then run the grid (0x4BF310).
// local view kept: `new` needs each sub-generator's size and a C++ ctor
// (their classes keep Init_ methods for the guest-layout constructors).
class N4C13A0Terr { public: N4C13A0Terr(PTRINT map, RGE_RMM_Database_Module* owner, void* src); char b[PAD(0x1778, 6056)]; };
class N4C13A0Land { public: N4C13A0Land(PTRINT map, RGE_RMM_Database_Module* owner, void* src); char b[PAD(0x1470, 5272)]; };
class N4C13A0Gen3 { public: N4C13A0Gen3(PTRINT map, RGE_RMM_Database_Module* owner, PTRINT a3, void* src, int a5); char b[PAD(0x1c4c, 7304)]; };
class N4C13A0Elev { public: N4C13A0Elev(PTRINT map, RGE_RMM_Database_Module* owner, void* src); char b[PAD(0xfb8, 4064)]; };
MATCH_FUNC(0x4C13A0)
void RGE_RMM_Database_Module::Build_4C13A0()
{
    new N4C13A0Terr(map_0c, this, terr_147c);
    new N4C13A0Land(map_0c, this, land_44);
    new N4C13A0Gen3(map_0c, this, world_38, (char*)this + OFF(RGE_RMM_Database_Module, 0x2bb8, 11236), 1);
    new N4C13A0Elev(map_0c, this, elev_4798);
    ((RGE_RANDOM_MAP_MODULE*)this)->Run_4BF310();
}

// 0x4C14B0 — generate: store the +0x38/+0x3C/+0x40 parameters, attach the
// map and build the grid, then run slots +0x08 (a5), +0x0C, +0x10, +0x14.
MATCH_FUNC(0x4C14B0)
char RGE_RMM_Database_Module::Generate_4C14B0(PTRINT a1, int a2, char a3, int a4, char a5)
{
    world_38 = a2;
    map_type_3c = (unsigned char)a3;
    player_count_40 = a4;
    ((RGE_RANDOM_MAP_MODULE*)this)->SetMap_4BF610((void*)a1);
    ((RGE_RANDOM_MAP_MODULE*)this)->InitGrid_4BF4B0();
    ((T6237E0VT*)this)->Slot_08(a5);
    ((T6237E0VT*)this)->Slot_0C();
    ((T6237E0VT*)this)->Slot_10();
    ((T6237E0VT*)this)->Slot_14();
    return 1;
}

// 0x4C1510 — reset: clear the parameters, delete every child generator
// (each unlinks itself), clear the grid and detach the map.
MATCH_FUNC(0x4C1510)
char RGE_RMM_Database_Module::Reset_4C1510()
{
    world_38 = 0;
    map_type_3c = -1;
    player_count_40 = 0;
    RGE_RANDOM_MAP_MODULE* g = (RGE_RANDOM_MAP_MODULE*)this;
    while (g->children) {
        if (g->children->obj)
            ((T6237E0VT*)g->children->obj)->Del_00(1);
    }
    g->Clear_4BF590();
    g->SetMap_4BF610(0);
    return 0;
}

// 0x4C1560 — place `count` lands from index `first`: kind 0 random inside
// the border, kind 1 at the record's fixed point, kind 2 random outside a
// central box (side 0.9 x spacing) and at least `spacing` (0.9/0.8 scaled
// for 4..6 / 7+ lands) from the lands placed before (a too-close previous
// land is moved there instead, then retried). Logged through 0x4378C0.
// WIP: registers and blocks match up to two spots: (1) frame slots: the
// original keeps x0 in [esp+0x10] and both w/2, h/2 fild temps in the dead
// `border` home, ours puts x0 in that home (the int/half-local, box-array
// spellings don't move it); (2) the case-2 inner distance loop is not rotated
// (ours re-tests j < i at the top with a jmp back) and computes dy*dy+dx*dx
// in ebp instead of the original's dx-spill/eax order.
#include <math.h>
struct T4C1560Rec {
    char pad_00[0x11];
    unsigned char kind_11;        // +0x11 placement kind
    char pad_12[2];
    int x_14;                     // +0x14
    int y_18;                     // +0x18
};
extern PTRINT g_debug_log_669558;
typedef void (__cdecl* Log4C1560_2)(int, char*);
typedef void (__cdecl* Log4C1560_3)(int, char*, int);
typedef void (__cdecl* Log4C1560_5)(int, char*, int, int, int);
#pragma intrinsic(sqrt)
// 0x4C1560 — place `count` lands from `first`: kind 2 = random points outside
// the centre box at least sqrt(dsq) apart (retry on a close pair; a close
// pair with the previous land moves that land), 1 = the record's fixed
// point, 0 = random points. The retry is a `bad` flag do-while (VC6 threads
// the flag); a goto retry left the j loop unrotated (138) or misplaced the
// close block (77).
MATCH_FUNC(0x4C1560)
void RGE_RMM_Database_Module::CalcLands_4C1560(int first, int border, int count, S6237E0MapLand* rec)
{
    ((Log4C1560_3)sub_4378C0)(g_debug_log_669558, "********Random Map calc land start, rand: %d", rand_5FCA45());
    float d = (right_14 - border * 2) / sqrt((double)count);
    if (count > 3 && count < 7)
        d *= 0.9f;
    else if (count >= 7)
        d *= 0.8f;
    float dsq = d * d;
    double cx = right_14 / 2;
    double r = d * 0.9;
    int x0 = (int)(cx - r);
    double cy = h_18 / 2;
    int y0 = (int)(cy - r);
    int x1 = (int)(r + cx);
    int y1 = (int)(cy + r);
    if (x0 <= border)
        x0 = border + 1;
    if (y0 <= border)
        y0 = border + 1;
    if (x1 >= right_14 - border - 1)
        x1 = right_14 - border - 2;
    if (y1 >= h_18 - border - 1)
        y1 = h_18 - border - 2;
    int i, j, x, y;
    switch (rec->b_11) {
    case 2:
        ((Log4C1560_2)sub_4378C0)(g_debug_log_669558, "********Random Map calc land end (point3) ");
        for (i = first; i < first + count; i++) {
            int bad;
            do {
                do {
                    x = rand_5FCA45() * (right_14 - border * 2) / 32767 + border;
                    y = rand_5FCA45() * (h_18 - border * 2) / 32767 + border;
                } while (x > x0 && x < x1 && y > y0 && y < y1);
                bad = 0;
                for (j = first; j < i; j++) {
                    int dx = x - land_44[j].x_08;
                    if (dx < 0)
                        dx = -dx;
                    int dy = y - land_44[j].y_0c;
                    if (dy < 0)
                        dy = -dy;
                    if (dy * dy + dx * dx <= dsq) {
                        if (j == i - 1) {
                            land_44[j].y_0c = y;
                            land_44[j].x_08 = x;
                            ((Log4C1560_5)sub_4378C0)(g_debug_log_669558, "********Random Map calc land xy player %d (%d, %d)", j, x, y);
                        }
                        bad = 1;
                        break;
                    }
                }
            } while (bad);
            land_44[i].x_08 = x;
            land_44[i].y_0c = y;
            ((Log4C1560_5)sub_4378C0)(g_debug_log_669558, "********Random Map calc land xy player %d (%d, %d)", i, x, y);
        }
        break;
    case 1:
        ((Log4C1560_2)sub_4378C0)(g_debug_log_669558, "********Random Map calc land end (point2) ");
        for (i = first; i < first + count; i++) {
            land_44[i].x_08 = rec->f_14;
            land_44[i].y_0c = rec->f_18;
        }
        break;
    case 0:
        ((Log4C1560_2)sub_4378C0)(g_debug_log_669558, "********Random Map calc land end (point1) ");
        for (i = first; i < first + count; i++) {
            land_44[i].x_08 = rand_5FCA45() * (right_14 - border * 2) / 32767 + border;
            land_44[i].y_0c = rand_5FCA45() * (h_18 - border * 2) / 32767 + border;
        }
        break;
    }
    ((Log4C1560_2)sub_4378C0)(g_debug_log_669558, "********Random Map calc land end, rand:");
}
#pragma function(sqrt)

// 0x4C1910 — slot +0x08: build the land list of the selected map type: count
// the lands (a per-player record gives f_40 of them), copy the map type's
// border/terrain defaults to +0x1464..+0x1478, then fill one +0x44 land per
// record or per player (0x4C1560 places them; size = land percent x area).
// With a1 set, reassign the land positions by team: sort every land's
// neighbours by distance, group the players into teams by 0x4AD440, give each
// team the nearest free positions (moving another team's land when the
// nearest ring is full) and move the positions to their new lands.
// WIP: all frame slots, registers and blocks match except three spots:
// (1) `win = size` (+0x28) is stored before the `size > 0` test (original:
// after it); (2) the retry jump repeats `mov ebp,[esp+0x20]` before its jmp
// where the original jumps to the shared reload; (3) the last team-to-land
// match loop does not hoist `team[i]` into ecx before the inner guard (any
// local for it - new or reused - reallocates nl/t across the whole second
// half: diff 23 -> 88..99). Tried while/goto/post-loop-if shapes, bounds by
// nl or land_count_1460, permute.py (4 rounds).
// W9-6: 29 -> 23: no `size` local (`win = dist[i]; j < dist[i]`) fixed (2)
// (the retry jump now hits the shared reload). Left: (1) win stored before
// the guard and (3) team[i] not hoisted (ralog: no temp for it at all, so
// the original had a named local; `int tt = team[i];` -> 156, frame slots
// 0x14/0x18 and 0x20/0x24 swap across the first half). `team[i] == pos[k]`,
// goto-found, `for (j = 0, win = ..)` = no change; `if (dist[i] > 0)` -> 179.
// With tt the last loop matches except nl in ebp (orig: spilled at 0x20,
// ebx in the tail); the rest is frame-slot renumbering (nl 0x20->0x2c, k/a14
// 0x14<->0x18, area 0x20<->0x24): a slot-order problem (c2.py raw slotlog).
// blk-near 2026-12-18: 2 tries + cached guided_search (no improvement), best blk 12 (baseline), no drop.
// Tried wrapping team j loop in if (dist[i] > 0) with win declared inside (114), and guarding win = dist[i]
// with if (dist[i] > 0) before the loop (118); both reshuffled frame slots across the function.
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_vt622368.hpp"
// W12: permute.py 15 rounds from the current form: flat (12).
// 2026-12-23 wave 10 (12 -> 2): the j-loop's win init inside an explicit guard (`j = 0; if (j < dist[i]) { int win
// = dist[i]; for (; ..) } }`, E9 guardx: the original stores win after the zero-trip test) and team[i] read into
// `int tt` before the k-loop (compared as `pos[k] == tt`; `tt == pos[k]` 3). Left: the for(;;) back edge
// reloads nl (ebp) before win (ebx), the original win first, so its ebp reload cross-jumps into the loop-top
// reload block (0x4ED); win/nl colour at the same prio -56 (ties 379/334); decl position of win, no nl / all-nl
// spellings and a SymPad scan 0..64: no change.
// 2026-12-23 wave 10 (2 -> MATCH): the far-scan `for (q = nl - 1; ; q--) { if (!(q >= 0)) break; ..}` with the exit
// test at the top of an endless for (A5 loopx): its zero-trip edge then joins the back edge's nl reload.
MATCH_FUNC(0x4C1910)
void RGE_RMM_Database_Module::InitLands_4C1910(int a1)
{
    int dist[8];
    int team[8];
    int order[8][8];
    int pos[8];
    int ypos[8];
    S6237E0MapHdr* h = (S6237E0MapHdr*)((char*)&maps_571c[map_type_3c] + sizeof(void*));
    int area = h->pct_1c * right_14 * h_18 / 100;
    int a14 = h->f_14;
    int i, j, k, q, n;
    land_count_1460 = 0;
    for (i = 0; i < h->n_24; i++) {
        if (h->p_28[i].b_1d)
            land_count_1460 += player_count_40;
        else
            land_count_1460++;
    }
    b_1464 = h->b_18;
    left_1468 = h->f_00;
    top_146c = h->f_04;
    right_1470 = right_14 - h->f_08;
    bottom_1474 = h_18 - h->f_0c;
    b_1478 = h->b_10;
    n = 0;
    for (j = 0; j < h->n_24; j++) {
        if (h->p_28[j].b_1d) {
            CalcLands_4C1560(n, a14, player_count_40, &h->p_28[j]);
            for (k = 0; k < player_count_40; k++) {
                land_44[n].f_04 = h->p_28[j].b_04;
                land_44[n].f_14 = h->p_28[j].f_08;
                land_44[n].f_10 = h->p_28[j].f_0c;
                if (h->p_28[j].b_1d == 1)
                    land_44[n].team_18 = h->p_28[j].b_10;
                else
                    land_44[n].team_18 = (unsigned char)k;
                land_44[n].size_00 = h->p_28[j].b_1c * area / (player_count_40 * 100);
                land_44[n].f_1c = h->p_28[j].f_28;
                land_44[n].left_20 = left_1468;
                land_44[n].top_24 = top_146c;
                land_44[n].right_28 = right_1470;
                land_44[n].bottom_2c = bottom_1474;
                land_44[n].b_30 = b_1478;
                n++;
            }
        } else {
            land_44[n].f_04 = h->p_28[j].b_04;
            land_44[n].f_14 = h->p_28[j].f_08;
            land_44[n].f_10 = h->p_28[j].f_0c;
            land_44[n].team_18 = h->p_28[j].b_10;
            CalcLands_4C1560(n, a14, 1, &h->p_28[j]);
            land_44[n].size_00 = h->p_28[j].b_1c * area / 100;
            land_44[n].f_1c = h->p_28[j].f_28;
            land_44[n].left_20 = left_1468;
            land_44[n].top_24 = top_146c;
            land_44[n].right_28 = right_1470;
            land_44[n].bottom_2c = bottom_1474;
            land_44[n].b_30 = b_1478;
            n++;
        }
    }
    if (!(char)a1)
        return;

    int victim = 0;
    int far_ = 0;
    for (i = 0; i < land_count_1460; i++) {
        for (k = 0; k < land_count_1460; k++) {
            int dx = land_44[i].x_08 - land_44[k].x_08;
            int dy = land_44[i].y_0c - land_44[k].y_0c;
            dist[k] = dx * dx + dy * dy;
        }
        for (k = 0; k < land_count_1460; k++)
            order[i][k] = k;
        int sorted;
        do {
            sorted = 1;
            for (k = 1; k < land_count_1460; k++) {
                if (dist[k - 1] > dist[k]) {
                    int t = dist[k - 1];
                    dist[k - 1] = dist[k];
                    dist[k] = t;
                    t = order[i][k - 1];
                    order[i][k - 1] = order[i][k];
                    order[i][k] = t;
                    sorted = 0;
                }
            }
        } while (!sorted);
    }
    for (k = 0; k < land_count_1460; k++)
        pos[k] = -1;
    int nteams = 0;
    for (i = 0; i < land_count_1460; i++) {
        if (pos[i] == -1) {
            pos[i] = nteams;
            dist[nteams] = 1;
            for (k = 0; k < land_count_1460; k++) {
                if (!((RGE_Game_World*)world_38)->players_4c[i + 1]->Stance_4AD440(k + 1)) {
                    pos[k] = nteams;
                    dist[nteams]++;
                }
            }
            nteams++;
        }
    }
    int nl = land_count_1460;
    for (k = 0; k < nl; k++)
        team[k] = -1;
    for (i = 0; i < nteams; i++) {
        for (k = 0; k < nl; k++)
            if (team[k] == -1)
                break;
        int slot = k;
        j = 0;
        if (j < dist[i]) {
            int win = dist[i];
            for (; j < dist[i]; j++) {
                for (;;) {
                    int d;
                    for (q = 0; q < win; q++) {
                        d = order[slot][q];
                        if (team[d] == -1) {
                            team[d] = i;
                            break;
                        }
                    }
                    if (q < win)
                        break;
                    if (win < nl)
                        win++;
                    for (q = nl - 1; ; q--) {
                        if (!(q >= 0))
                            break;
                        d = order[slot][q];
                        if (team[d] == -1) {
                            far_ = d;
                            break;
                        }
                    }
                    int tm = -1;
                    for (q = 0; q < nl; q++) {
                        int e = order[far_][q];
                        if (team[e] != i && team[e] > -1) {
                            tm = team[e];
                            victim = e;
                            for (k = 0; k < win; k++) {
                                int c = order[slot][k];
                                if (team[c] == tm) {
                                    tm = team[c];
                                    victim = c;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                    team[far_] = tm;
                    team[victim] = -1;
                    for (q = nl - 1; q >= 0; q--) {
                        int c = order[tm][q];
                        if (team[c] == tm) {
                            for (k = 0; k < nl; k++) {
                                d = order[far_][k];
                                if (team[d] == -1 && d != victim) {
                                    team[c] = -1;
                                    team[d] = tm;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (k = 0; k < nl; k++)
        dist[k] = -1;
    for (i = 0; i < nl; i++) {
        int tt = team[i];
        for (k = 0; k < land_count_1460; k++) {
            if (dist[k] == -1 && pos[k] == tt) {
                dist[k] = i;
                break;
            }
        }
    }
    for (k = 0; k < nl; k++) {
        pos[k] = land_44[dist[k]].x_08;
        team[k] = land_44[dist[k]].y_0c;
    }
    for (k = 0; k < land_count_1460; k++) {
        land_44[k].x_08 = pos[k];
        land_44[k].y_0c = team[k];
    }
}

// 0x4C2050 — slot +0x0C: copy the selected map type's terrain records into
// +0x147C (amount = percentage x terrain area / 100) and one placement point
// per land (+0x2584; f_40 points for a per-player entry), count at +0x2BB4.
// The source records are read through `pp` (named field pointer, symbol id 3):
// it gives the original [offset+base] SIB order (docs/matching.md, "SIB
// base/index order").
MATCH_FUNC(0x4C2050)
void RGE_RMM_Database_Module::InitTerrain_4C2050()
{
    S6237E0Map* m = &maps_571c[map_type_3c];
    S6237E0MapTerr** pp = &m->p_34;
    int area = m->terrain_pct_20 * h_18 * right_14 / 100;
    terr_count_2580 = m->n_30;
    int i;
    for (i = 0; i < m->n_30; i++) {
        terr_147c[i].f_00 = (int)((REGFLOAT)((*pp)[i].f_00 * area) * 0.01f);
        terr_147c[i].type_08 = (*pp)[i].f_04;
        terr_147c[i].f_0c = (*pp)[i].f_08;
        terr_147c[i].f_14 = (*pp)[i].f_10;
        terr_147c[i].f_04 = 0;
        terr_147c[i].f_10 = (*pp)[i].f_0c;
        terr_147c[i].f_18 = (*pp)[i].f_14;
        terr_147c[i].f_1c = 1;
    }
    int n = 0;
    for (i = 0; i < m->n_28; i++) {
        if (m->p_2c[i].f_20 >= 0) {
            if (m->p_2c[i].b_1d) {
                for (int k = 0; k < player_count_40; k++) {
                    pts_2584[n].x_00 = land_44[n].x_08;
                    pts_2584[n].y_04 = land_44[n].y_0c;
                    pts_2584[n].a_08 = m->p_2c[i].f_20;
                    pts_2584[n].b_0c = m->p_2c[i].f_24;
                    n++;
                }
            } else {
                pts_2584[n].x_00 = land_44[n].x_08;
                pts_2584[n].y_04 = land_44[n].y_0c;
                pts_2584[n].a_08 = m->p_2c[i].f_20;
                pts_2584[n].b_0c = m->p_2c[i].f_24;
                n++;
            }
        }
    }
    pts_count_2bb4 = n;
}

// 0x4C2210 — copy the selected map type's spot records into +0x2BB8 (count
// +0x4160), then one point per land into +0x4164 (count +0x4794) carrying the
// map's land record value and a per-player run counter (b_1d records start a
// run of f_40 lands).
// The spot records are read through `pp` (named field pointer, symbol id 3):
// it gives the original [offset+base] SIB order (docs/matching.md, "SIB
// base/index order").
MATCH_FUNC(0x4C2210)
void RGE_RMM_Database_Module::InitObjects_4C2210()
{
    S6237E0Map* m = &maps_571c[map_type_3c];
    S6237E0MapSpot** pp = &m->p_3c;
    object_count_4160 = m->n_38;
    int i;
    for (i = 0; i < m->n_38; i++) {
        objects_2bb8[i].f_00 = (*pp)[i].f_00;
        objects_2bb8[i].f_04 = (*pp)[i].f_04;
        objects_2bb8[i].b_08 = (*pp)[i].b_08;
        objects_2bb8[i].b_09 = (*pp)[i].b_09;
        objects_2bb8[i].f_0c = (*pp)[i].f_0c;
        objects_2bb8[i].f_10 = (*pp)[i].f_10;
        objects_2bb8[i].f_14 = (*pp)[i].f_14;
        objects_2bb8[i].f_1c = (*pp)[i].f_1c;
        objects_2bb8[i].f_20 = (*pp)[i].f_20;
        objects_2bb8[i].f_24 = (*pp)[i].f_24;
        objects_2bb8[i].f_28 = (*pp)[i].f_28;
        objects_2bb8[i].f_18 = (*pp)[i].f_18;
        objects_2bb8[i].f_2c = 1;
    }
    pts_count_4794 = land_count_1460;
    int run = 0;
    if (m->p_2c->b_1d)
        run = 1;
    int k = 0;
    for (i = 0; i < land_count_1460; i++) {
        pts_4164[i].x_00 = land_44[i].x_08;
        pts_4164[i].y_04 = land_44[i].y_0c;
        pts_4164[i].a_08 = m->p_2c[k].f_00;
        pts_4164[i].b_0c = run;
        if (run > 0) {
            run++;
            if (run > player_count_40)
                run = 0;
        }
        if (run == 0) {
            k++;
            if (m->p_2c[k].b_1d)
                run = 1;
        }
    }
}

// 0x4C2360 — slot +0x14: the four fixed elevation layers (10/8/6/4 % of the
// selected map type's land area) and one placement point per land into
// +0x50E4 (count +0x5714), as in 0x4C2050. Each layer's f_14/f_10/f_0c are
// stored in reverse field order (the original's store order).
MATCH_FUNC(0x4C2360)
void RGE_RMM_Database_Module::InitElevation_4C2360()
{
    S6237E0MapHdr* h = (S6237E0MapHdr*)((char*)&maps_571c[map_type_3c] + sizeof(void*));
    int area = h->pct_1c * h_18 * right_14 / 100;
    elev_count_50e0 = 4;
    elev_4798[0].f_00 = area * 10 / 100;
    elev_4798[0].f_04 = 1;
    elev_4798[0].f_08 = 10;
    elev_4798[0].f_14 = 0;
    elev_4798[0].f_10 = 0;
    elev_4798[0].f_0c = 2;
    elev_4798[1].f_00 = area * 8 / 100;
    elev_4798[1].f_04 = 2;
    elev_4798[1].f_08 = 8;
    elev_4798[1].f_14 = 0;
    elev_4798[1].f_10 = 1;
    elev_4798[1].f_0c = 1;
    elev_4798[2].f_00 = area * 6 / 100;
    elev_4798[2].f_04 = 3;
    elev_4798[2].f_08 = 6;
    elev_4798[2].f_14 = 0;
    elev_4798[2].f_10 = 2;
    elev_4798[2].f_0c = 1;
    elev_4798[3].f_00 = area * 4 / 100;
    elev_4798[3].f_04 = 4;
    elev_4798[3].f_08 = 4;
    elev_4798[3].f_14 = 0;
    elev_4798[3].f_10 = 3;
    elev_4798[3].f_0c = 1;
    int n = 0;
    for (int i = 0; i < h->n_24; i++) {
        if (h->p_28[i].f_20 >= 0) {
            if (h->p_28[i].b_1d) {
                for (int k = 0; k < player_count_40; k++) {
                    pts_50e4[n].x_00 = land_44[n].x_08;
                    pts_50e4[n].y_04 = land_44[n].y_0c;
                    pts_50e4[n].a_08 = h->p_28[i].f_20;
                    pts_50e4[n].b_0c = h->p_28[i].f_24;
                    n++;
                }
            } else {
                pts_50e4[n].x_00 = land_44[n].x_08;
                pts_50e4[n].y_04 = land_44[n].y_0c;
                pts_50e4[n].a_08 = h->p_28[i].f_20;
                pts_50e4[n].b_0c = h->p_28[i].f_24;
                n++;
            }
        }
    }
    pts_count_5714 = n;
}
