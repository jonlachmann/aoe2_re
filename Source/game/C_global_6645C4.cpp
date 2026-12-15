#include "C_global_6645C4.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/C_cluster_472E50.hpp"  // hotkey grid view (0x53B9E0)
extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // array allocator
extern void __cdecl Free_5F90B0(void* p);



// 0x4731E0 — bounded pointer-table lookup, 0 for invalid/missing.

// 0x472EF0 — seven-argument grid setter. Call sites pass the +0x83C grid
// object as `this` (not the 0x6645C4 global): reject a1/a2 outside +8 count and
// the +0x10 per-row counts, then fill a 0x20-byte buffer through the global
// 0x6645C4 object's vtable slot +0x24, parse it with 0x5FCFDC, and write the
// 12-byte row selected by a1/a2 (value, then the three byte fields).
extern int __cdecl sub_5FCFDC(char* a1);
class S472EF0 {
public:
    char pad_00[0x08];
    int field_08;                  // +0x08 row count
    int field_0c;                  // +0x0C row pointer array
    int field_10;                  // +0x10 per-row count array
    void M_472EF0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};
MATCH_FUNC(0x472EF0)
void S472EF0::M_472EF0(int a1, int a2, int a3, int a4, int a5, int a6,
                       int a7)
{
    if (a1 < 0 || a1 >= field_08)
        return;
    if (a2 < 0 || a2 >= *(int*)(field_10 + a1 * 4))
        return;
    int value;
    if (a7 > -1)
    {
        char buf[0x20];
        g_6645c4->slot09_41C920(a7, buf, 0x20);
        if (buf[0] != 0)
        {
            int r = sub_5FCFDC(buf);
            value = r != 0 ? r : (int)(signed char)buf[0];
        }
        else
            value = a3;
    }
    else
        value = a3;
    int off = a2 * 12;
    *(int*)(*(int*)(field_0c + a1 * 4) + off) = value;
    *(unsigned char*)(*(int*)(field_0c + a1 * 4) + off + 8) = (unsigned char)a4;
    *(unsigned char*)(*(int*)(field_0c + a1 * 4) + off + 9) = (unsigned char)a5;
    *(unsigned char*)(*(int*)(field_0c + a1 * 4) + off + 0xa) = (unsigned char)a6;
}

// 12-byte hotkey cell of the +0x0C row blocks.
struct T472FB0Cell {
    int value;                     // +0x00 key code
    int id;                        // +0x04 string id (-1 = none)
    unsigned char f8, f9, fa;      // +0x08 ctrl/alt/shift flags
    char pad_0b;
};

// 0x472FB0 — index of the cell in row `row` with this key and flags, -1 if none.
MATCH_FUNC(0x472FB0)
int C_global_6645C4::Find_472FB0(int row, int value, unsigned char f8,
                                 unsigned char f9, unsigned char fa)
{
    if (row >= 0 && row < field_8) {
        int i;
        for (i = 0; i < field_10[row]; i++) {
            T472FB0Cell* c = &((T472FB0Cell*)field_c[row])[i];
            if (c->value == value && c->f8 == f8 && c->f9 == f9 && c->fa == fa)
                return i;
        }
    }
    return -1;
}

// 0x473010 — copy the string of cell (row, col)'s id (0x6645C4 slot +0x24)
// into out; an id < 0 clears out. Returns 1 only when a string was copied.
MATCH_FUNC(0x473010)
char C_global_6645C4::Name_473010(int row, int col, char* out)
{
    char buf[256] = "";
    if (row >= 0 && row < field_8 && col >= 0 && col < field_10[row] && out != 0) {
        int id = ((T472FB0Cell*)field_c[row])[col].id;
        if (id >= 0) {
            g_6645c4->slot09_41C920(id, buf, 0x100);
            strcpy(out, buf);
            return 1;
        }
        *out = 0;
    }
    return 0;
}

// local view kept: not the C_global_6645C4 object (separate record; owner class unknown)
class S4731E0 {
public:
    char pad_00[8];
    int count;                    // self[2]
    int field_0c;
    int* table;                   // self[4]

    int Get_4731E0(int a2);
};
MATCH_FUNC(0x4731E0)
int S4731E0::Get_4731E0(int a2)
{
    int v2;
    if (a2 >= 0 && a2 < this->count && (v2 = (int)this->table) != 0)
        return *(int*)(v2 + 4 * a2);
    else
        return 0;
}

MATCH_FUNC(0x4732B0)
void C_global_6645C4::M_4732B0(int a1)
{
    if (field_4 == 0) {
        field_4 = a1;
        arr_18 = (int*)sub_5F8FF0(a1 + 1, 4);
    }
}

MATCH_FUNC(0x4730D0)
bool C_global_6645C4::M_4730D0(int x, int y, int v)
{
    if (x < 0 || x >= field_8)
        return false;
    if (y < 0)
        return false;
    if (y >= field_10[x])
        return false;
    ((int*)field_c[x])[y * 3 + 1] = v;
    return true;
}

MATCH_FUNC(0x4B0EA0)
void C_global_6645C4::M_4B0EA0(int a1)
{
    field_2cc = a1;
    if (a1 == -1) {
        field_154 = 0;
    } else {
        field_154 = g_6645c4->Hook_41F6E0(a1);
    }
}

MATCH_FUNC(0x473110)
bool C_global_6645C4::M_473110(int i, int v)
{
    if (i >= 0 && i < field_4) {
        arr_18[i] = v;
        return true;
    }
    return false;
}

// 0x473140 — same as 0x473010 for the +0x18 row-id table.
MATCH_FUNC(0x473140)
char C_global_6645C4::Name_473140(int i, char* out)
{
    char buf[256] = "";
    if (i >= 0 && i < field_4 && out != 0) {
        int id = arr_18[i];
        if (id >= 0) {
            g_6645c4->slot09_41C920(id, buf, 0x100);
            strcpy(out, buf);
            return 1;
        }
        *out = 0;
    }
    return 0;
}

// 0x4732E0 — grow index a1 of the cluster to a2 entries. Fail only when the
// index is out of range; when it already has at least a2 entries return true.
// Otherwise allocate a2*0x0C bytes, copy the old entries, free the old block,
// set dword +4 of each new entry to -1, and record the new count and block.
// field_10[a1] is re-read each time (no local), which is what matched.
MATCH_FUNC(0x4732E0)
#pragma intrinsic(memcpy)
bool C_global_6645C4::M_4732E0(int a1, int a2)
{
    if (a1 < 0 || a1 >= field_8)
        return false;
    if (field_10[a1] < a2)
    {
        int* buf = (int*)sub_5F8FF0(a2, 0xc);
        if (field_10[a1] > 0)
        {
            memcpy(buf, field_c[a1], field_10[a1] * 0xc);
            Free_5F90B0(field_c[a1]);
        }
        for (int i = field_10[a1]; i < a2; i++)
            buf[i * 3 + 1] = -1;
        field_10[a1] = a2;
        field_c[a1] = buf;
    }
    return true;
}
#pragma function(memcpy)

// 0x473200 — ensure row a1 has room for a2 entries: when field_8 already
// exceeds a1, just grow via 0x4732E0; otherwise allocate two a1+1 arrays, copy
// the live row-count and block-pointer tables, free the old ones, install the
// new tables and grow the row. Always returns true (0x4732E0's result is
// ignored). The first memcpy comes out as a bare `rep movsd` because VC6
// folds field_8*4 against the field_8 > 0 guard it just loaded.
MATCH_FUNC(0x473200)
#pragma intrinsic(memcpy)
bool C_global_6645C4::M_473200(int a1, int a2)
{
    if (a1 < 0)
        return false;
    if (field_8 <= a1)
    {
        int n = a1 + 1;
        int* rows = (int*)sub_5F8FF0(n, 4);
        int** blocks = (int**)sub_5F8FF0(n, 4);
        if (field_8 > 0)
        {
            memcpy(rows, field_10, field_8 * 4);
            Free_5F90B0(field_10);
            memcpy(blocks, field_c, field_8 * 4);
            Free_5F90B0(field_c);
        }
        field_10 = rows;
        field_8 = n;
        field_c = blocks;
    }
    M_4732E0(a1, a2);
    return true;
}
#pragma function(memcpy)

// 0x473390 — decode a packed key (bits 30/29/28 = flags, see 0x472E50) into
// the static key record at 0x66DB60 and return it. Store order f8,f9,fa,
// value,fb,id was found by brute force.
MATCH_FUNC(0x473390)
T473390Key* __stdcall C_global_6645C4::Decode_473390(int v)
{
    g_66db60.f8 = 0;
    g_66db60.f9 = 0;
    g_66db60.fa = 0;
    g_66db60.value = v;
    g_66db60.fb = 0;
    g_66db60.id = -1;
    if (v & 0x40000000) {
        v &= ~0x40000000;
        g_66db60.f8 = 1;
        g_66db60.value = v;
    }
    if (v & 0x20000000) {
        v &= ~0x20000000;
        g_66db60.f9 = 1;
        g_66db60.value = v;
    }
    if (v & 0x10000000) {
        v &= ~0x10000000;
        g_66db60.fa = 1;
        g_66db60.value = v;
    }
    return &g_66db60;
}

// 0x539B00 — size the 14-row grid (0x4732B0 / 0x473200 per-row capacity),
// set each row's id (0x4E20.., 0x473110), then fill it (0x53A1C0, 0x539C80).
MATCH_FUNC(0x539B00)
void C_global_6645C4::M_539B00(int a1)
{
    M_4732B0(14);
    M_473200(0, 0xf);
    M_473200(1, 0x3f);
    M_473200(2, 0x10);
    M_473200(3, 0x1c);
    M_473200(4, 0x8);
    M_473200(5, 0x9);
    M_473200(6, 0x2);
    M_473200(7, 0x4);
    M_473200(8, 0x3);
    M_473200(9, 0x4);
    M_473200(10, 0x1);
    M_473200(11, 0x1);
    M_473200(12, 0xc);
    M_473200(13, 0x2);
    M_473110(0, 0x4e20);
    M_473110(1, 0x4e21);
    M_473110(2, 0x4e22);
    M_473110(3, 0x4e23);
    M_473110(4, 0x4e24);
    M_473110(5, 0x4e27);
    M_473110(6, 0x4e28);
    M_473110(7, 0x4e29);
    M_473110(8, 0x4e2a);
    M_473110(9, 0x4e2b);
    M_473110(10, 0x4e2c);
    M_473110(11, 0x4e2d);
    M_473110(12, 0x4e2e);
    M_473110(13, 0x4e2f);
    M_53A1C0(a1);
    M_539C80();
}

// 0x539C80 / 0x53A1C0 / 0x53BD10 — table-driven grid setup. 0x53BD10 is a
// nested switch (a = row, b = column) that issues one 0x472EF0 store per
// entry; 0x539C80 calls it for the fixed list of cells, 0x53A1C0 writes the
// per-cell values via 0x4730D0 (its stack arg is unused; ret 4). Bodies were
// generated from the original jump tables; case order = original body order.
MATCH_FUNC(0x539C80)
void C_global_6645C4::M_539C80()
{
    M_53BD10(1, 0x14);
    M_53BD10(1, 0x15);
    M_53BD10(1, 0x16);
    M_53BD10(1, 0x17);
    M_53BD10(1, 0x18);
    M_53BD10(1, 0x2e);
    M_53BD10(1, 0x2f);
    M_53BD10(1, 0x19);
    M_53BD10(1, 0x1a);
    M_53BD10(1, 0x1b);
    M_53BD10(1, 0x1c);
    M_53BD10(1, 0x1d);
    M_53BD10(1, 0x1e);
    M_53BD10(1, 0x1f);
    M_53BD10(1, 0x20);
    M_53BD10(1, 0x21);
    M_53BD10(1, 0x2d);
    M_53BD10(1, 0x2b);
    M_53BD10(1, 0x22);
    M_53BD10(1, 0x23);
    M_53BD10(1, 0x24);
    M_53BD10(1, 0x25);
    M_53BD10(1, 0x26);
    M_53BD10(1, 0x27);
    M_53BD10(1, 0x28);
    M_53BD10(1, 0x29);
    M_53BD10(1, 0x2a);
    M_53BD10(1, 0x30);
    M_53BD10(1, 0x31);
    M_53BD10(1, 0x32);
    M_53BD10(1, 0x33);
    M_53BD10(1, 0x34);
    M_53BD10(1, 0x35);
    M_53BD10(1, 0x36);
    M_53BD10(1, 0x39);
    M_53BD10(1, 0x3b);
    M_53BD10(1, 0x3c);
    M_53BD10(1, 0x3d);
    M_53BD10(1, 0x3e);
    M_53BD10(0, 0);
    M_53BD10(0, 1);
    M_53BD10(0, 2);
    M_53BD10(0, 5);
    M_53BD10(0, 6);
    M_53BD10(0, 7);
    M_53BD10(0, 8);
    M_53BD10(0, 0x30);
    M_53BD10(0, 9);
    M_53BD10(0, 0xa);
    M_53BD10(0, 0xb);
    M_53BD10(0, 0xc);
    M_53BD10(0, 0xd);
    M_53BD10(0, 0xe);
    M_53BD10(2, 0);
    M_53BD10(2, 1);
    M_53BD10(2, 2);
    M_53BD10(2, 3);
    M_53BD10(3, 0);
    M_53BD10(3, 1);
    M_53BD10(3, 2);
    M_53BD10(3, 3);
    M_53BD10(3, 4);
    M_53BD10(3, 5);
    M_53BD10(3, 6);
    M_53BD10(3, 7);
    M_53BD10(3, 8);
    M_53BD10(3, 9);
    M_53BD10(3, 0x14);
    M_53BD10(3, 0xa);
    M_53BD10(3, 0xc);
    M_53BD10(3, 0xd);
    M_53BD10(3, 0xe);
    M_53BD10(3, 0xf);
    M_53BD10(3, 0x10);
    M_53BD10(3, 0x11);
    M_53BD10(3, 0x12);
    M_53BD10(3, 0x13);
    M_53BD10(3, 0x17);
    M_53BD10(3, 0x18);
    M_53BD10(3, 0x19);
    M_53BD10(3, 0x1a);
    M_53BD10(3, 0x1b);
    M_53BD10(4, 0);
    M_53BD10(4, 6);
    M_53BD10(4, 7);
    M_53BD10(5, 0);
    M_53BD10(5, 1);
    M_53BD10(5, 2);
    M_53BD10(5, 3);
    M_53BD10(5, 4);
    M_53BD10(5, 5);
    M_53BD10(5, 7);
    M_53BD10(5, 8);
    M_53BD10(6, 0);
    M_53BD10(6, 1);
    M_53BD10(7, 0);
    M_53BD10(7, 1);
    M_53BD10(7, 2);
    M_53BD10(7, 3);
    M_53BD10(8, 0);
    M_53BD10(8, 1);
    M_53BD10(8, 2);
    M_53BD10(9, 0);
    M_53BD10(9, 2);
    M_53BD10(9, 3);
    M_53BD10(9, 1);
    M_53BD10(0xa, 0);
    M_53BD10(0xb, 0);
    M_53BD10(0xc, 5);
    M_53BD10(0xc, 6);
    M_53BD10(0xc, 7);
    M_53BD10(0xc, 8);
    M_53BD10(0xc, 9);
    M_53BD10(0xc, 0xa);
    M_53BD10(0xc, 0xb);
    M_53BD10(0xc, 1);
    M_53BD10(0xc, 2);
    M_53BD10(0xc, 3);
    M_53BD10(0xc, 4);
    M_53BD10(0xd, 0);
    M_53BD10(0xd, 1);
}

MATCH_FUNC(0x53A1C0)
void C_global_6645C4::M_53A1C0(int unused)
{
    M_4730D0(1, 0x14, 0x4a39);
    M_4730D0(1, 0x15, 0x4a3c);
    M_4730D0(1, 0x16, 0x4a3d);
    M_4730D0(1, 0x17, 0x4a4f);
    M_4730D0(1, 0x18, 0x4a4f);
    M_4730D0(1, 0x2e, 0x4a7c);
    M_4730D0(1, 0x2f, 0x4a7c);
    M_4730D0(1, 0x19, 0x4a50);
    M_4730D0(1, 0x1a, 0x4a50);
    M_4730D0(1, 0x1b, 0x4a51);
    M_4730D0(1, 0x1c, 0x4a52);
    M_4730D0(1, 0x1d, 0x4a52);
    M_4730D0(1, 0x1e, 0x4a53);
    M_4730D0(1, 0x1f, 0x4a54);
    M_4730D0(1, 0x20, 0x4a55);
    M_4730D0(1, 0x21, 0x4b44);
    M_4730D0(1, 0x2d, 0x4a42);
    M_4730D0(1, 0x2b, 0x4b52);
    M_4730D0(1, 0x22, 0x4b45);
    M_4730D0(1, 0x23, 0x4b46);
    M_4730D0(1, 0x24, 0x4b47);
    M_4730D0(1, 0x25, 0x4b48);
    M_4730D0(1, 0x26, 0x4b49);
    M_4730D0(1, 0x27, 0x4b4a);
    M_4730D0(1, 0x28, 0x4b4b);
    M_4730D0(1, 0x29, 0x4b4c);
    M_4730D0(1, 0x2a, 0x4b4d);
    M_4730D0(1, 0x30, 0x4b59);
    M_4730D0(1, 0x31, 0x4b5a);
    M_4730D0(1, 0x32, 0x4b5b);
    M_4730D0(1, 0x33, 0x4b5c);
    M_4730D0(1, 0x34, 0x4b5d);
    M_4730D0(1, 0x35, 0x4b5e);
    M_4730D0(1, 0x36, 0x4b5f);
    M_4730D0(1, 0x39, 0x4b62);
    M_4730D0(1, 0x3b, 0x4b64);
    M_4730D0(1, 0x3c, 0x4b65);
    M_4730D0(1, 0x3d, 0x4b7b);
    M_4730D0(1, 0x3e, 0x4b7d);
    M_4730D0(0, 0, 0x4b0e);
    M_4730D0(0, 1, 0x4b0f);
    M_4730D0(0, 2, 0x4b18);
    M_4730D0(0, 5, 0x4b10);
    M_4730D0(0, 6, 0x4b19);
    M_4730D0(0, 7, 0x4b29);
    M_4730D0(0, 8, 0x4b2a);
    M_4730D0(0, 0x30, 0x4b23);
    M_4730D0(0, 9, 0x4b15);
    M_4730D0(0, 0xa, 0x4b16);
    M_4730D0(0, 0xb, 0x4a44);
    M_4730D0(0, 0xc, 0x4a38);
    M_4730D0(0, 0xd, 0x4a3a);
    M_4730D0(0, 0xe, 0x4b14);
    M_4730D0(2, 0, 0x4a3e);
    M_4730D0(2, 1, 0x4a3f);
    M_4730D0(2, 2, 0x4a40);
    M_4730D0(2, 3, 0x4a41);
    M_4730D0(3, 0, 0x4b0d);
    M_4730D0(3, 1, 0x4b24);
    M_4730D0(3, 2, 0x4a77);
    M_4730D0(3, 3, 0x4a7b);
    M_4730D0(3, 4, 0x4a78);
    M_4730D0(3, 5, 0x4b0a);
    M_4730D0(3, 6, 0x4b25);
    M_4730D0(3, 7, 0x4b0b);
    M_4730D0(3, 8, 0x4b01);
    M_4730D0(3, 9, 0x4b04);
    M_4730D0(3, 0x14, 0x4a7a);
    M_4730D0(3, 0xa, 0x4b40);
    M_4730D0(3, 0xc, 0x4b00);
    M_4730D0(3, 0xd, 0x4a76);
    M_4730D0(3, 0xe, 0x4b06);
    M_4730D0(3, 0xf, 0x4a79);
    M_4730D0(3, 0x10, 0x4b26);
    M_4730D0(3, 0x11, 0x4b05);
    M_4730D0(3, 0x12, 0x4b08);
    M_4730D0(3, 0x13, 0x4b09);
    M_4730D0(3, 0x17, 0x4b53);
    M_4730D0(3, 0x18, 0x4b58);
    M_4730D0(3, 0x19, 0x4b02);
    M_4730D0(3, 0x1a, 0x4b03);
    M_4730D0(3, 0x1b, 0x4b2b);
    M_4730D0(4, 0, 0x4a6e);
    M_4730D0(4, 6, 0x4b77);
    M_4730D0(4, 7, 0x4b7c);
    M_4730D0(5, 0, 0x4a65);
    M_4730D0(5, 1, 0x4a64);
    M_4730D0(5, 2, 0x4a73);
    M_4730D0(5, 3, 0x4a6f);
    M_4730D0(5, 5, 0x4b50);
    M_4730D0(5, 4, 0x4b4f);
    M_4730D0(5, 7, 0x4b54);
    M_4730D0(5, 8, 0x4b78);
    M_4730D0(6, 0, 0x4a5b);
    M_4730D0(6, 1, 0x4a5a);
    M_4730D0(7, 0, 0x4a5e);
    M_4730D0(7, 1, 0x4a63);
    M_4730D0(7, 2, 0x4a60);
    M_4730D0(7, 3, 0x4a61);
    M_4730D0(8, 0, 0x4a74);
    M_4730D0(8, 1, 0x4a57);
    M_4730D0(8, 2, 0x4a56);
    M_4730D0(9, 0, 0x4a70);
    M_4730D0(9, 2, 0x4b55);
    M_4730D0(9, 3, 0x4a67);
    M_4730D0(9, 1, 0x4a69);
    M_4730D0(0xa, 0, 0x4a6b);
    M_4730D0(0xb, 0, 0x4b56);
    M_4730D0(0xc, 5, 0x4b70);
    M_4730D0(0xc, 6, 0x4b71);
    M_4730D0(0xc, 7, 0x4b72);
    M_4730D0(0xc, 8, 0x4b73);
    M_4730D0(0xc, 9, 0x4b74);
    M_4730D0(0xc, 0xa, 0x4b75);
    M_4730D0(0xc, 0xb, 0x4b76);
    M_4730D0(0xc, 1, 0x4b67);
    M_4730D0(0xc, 2, 0x4b68);
    M_4730D0(0xc, 3, 0x4b69);
    M_4730D0(0xc, 4, 0x4b6a);
    M_4730D0(0xd, 0, 0x4b79);
    M_4730D0(0xd, 1, 0x4b7a);
}

// 0x53A960 — hotkey of a unit-command button id: map the id to its cell in
// hotkey row 3 and return the cell's key (0x472E50; modifier flags dropped).
MATCH_FUNC(0x53A960)
int C_global_6645C4::Hotkey_53A960(int id)
{
    unsigned char d = 0;
    switch (id) {
    case 0x3f00:
    case 0x3f01:
    case 0x3f02:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0xd, &d, &d, &d);
    case 0x3f03:
    case 0x3f04:
    case 0x3f05:
    case 0x3f06:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x2, &d, &d, &d);
    case 0x3f07:
    case 0x3f08:
    case 0x3f09:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x4, &d, &d, &d);
    case 0x3f0a:
    case 0x3f0b:
    case 0x3f0c:
    case 0x3f0d:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0xf, &d, &d, &d);
    case 0x3f0e:
    case 0x3f0f:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x14, &d, &d, &d);
    case 0x3f10:
    case 0x3f11:
    case 0x3f12:
    case 0x3f13:
    case 0x3f14:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x3, &d, &d, &d);
    case 0x3f15:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0xc, &d, &d, &d);
    case 0x3f1c:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x9, &d, &d, &d);
    case 0x3f1d:
    case 0x3f1e:
    case 0x3f1f:
    case 0x3f20:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x1, &d, &d, &d);
    case 0x3f21:
    case 0x3f22:
    case 0x3f23:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x6, &d, &d, &d);
    case 0x3f24:
    case 0x3f25:
    case 0x3f26:
    case 0x3f27:
    case 0x3f28:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x10, &d, &d, &d);
    case 0x3f29:
    case 0x3f2a:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x11, &d, &d, &d);
    case 0x3f2b:
    case 0x3f2c:
    case 0x3f2d:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0xe, &d, &d, &d);
    case 0x3f2e:
    case 0x3f2f:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x15, &d, &d, &d);
    case 0x3f1a:
    case 0x3f1b:
    case 0x3f32:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x8, &d, &d, &d);
    case 0x3f30:
    case 0x3f31:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x12, &d, &d, &d);
    case 0x3f36:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x13, &d, &d, &d);
    case 0x3f4a:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x5, &d, &d, &d);
    case 0x3f4b:
    case 0x3f4c:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x7, &d, &d, &d);
    case 0x3fb7:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x16, &d, &d, &d);
    case 0x3f37:
    case 0x3f38:
    case 0x3f39:
    case 0x401d:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0xa, &d, &d, &d);
    case 0x3fd8:
    case 0x3fd9:
    case 0x3fda:
    case 0x3fdb:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x0, &d, &d, &d);
    case 0x4050:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x17, &d, &d, &d);
    case 0x4067:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x18, &d, &d, &d);
    case 0x406f:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x19, &d, &d, &d);
    case 0x4078:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x1a, &d, &d, &d);
    }
    return 0;
}

// 0x53AE30 — hotkey of a building/unit-train button id (rows 0, 1, 3, 4, 12).
MATCH_FUNC(0x53AE30)
int C_global_6645C4::Hotkey_53AE30(int id)
{
    unsigned char d = 0;
    switch (id) {
    case 0x17:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0xe, &d, &d, &d);
    case 0x74:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x0, &d, &d, &d);
    case 0x73:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x1, &d, &d, &d);
    case 0x1f:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x2, &d, &d, &d);
    case 0x5:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x5, &d, &d, &d);
    case 0x6e:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x7, &d, &d, &d);
    case 0x6f:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x8, &d, &d, &d);
    case 0x7:
    case 0x4e:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x6, &d, &d, &d);
    case 0xc:
    case 0xaa:
        return ((C_cluster_472E50*)this)->Get_472E50(3, 0x1b, &d, &d, &d);
    case 0x33:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0xd, &d, &d, &d);
    case 0x1c:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0x9, &d, &d, &d);
    case 0x1d:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0xa, &d, &d, &d);
    case 0x7b:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0xb, &d, &d, &d);
    case 0x31:
    case 0xa7:
        return ((C_cluster_472E50*)this)->Get_472E50(0, 0xc, &d, &d, &d);
    case 0xa1:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x17, &d, &d, &d);
    case 0x32:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x30, &d, &d, &d);
    case 0x28:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x36, &d, &d, &d);
    case 0x29:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x34, &d, &d, &d);
    case 0x2a:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x35, &d, &d, &d);
    case 0x95:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x2b, &d, &d, &d);
    case 0xe:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x39, &d, &d, &d);
    case 0x18:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x21, &d, &d, &d);
    case 0xa8:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x3b, &d, &d, &d);
    case 0xd:
        return ((C_cluster_472E50*)this)->Get_472E50(1, 0x3c, &d, &d, &d);
    case 0xa:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x0, &d, &d, &d);
    case 0x54:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x1, &d, &d, &d);
    case 0x55:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x2, &d, &d, &d);
    case 0x56:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x3, &d, &d, &d);
    case 0x57:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x4, &d, &d, &d);
    case 0x26:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x5, &d, &d, &d);
    case 0x24:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x6, &d, &d, &d);
    case 0x25:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x7, &d, &d, &d);
    case 0x21:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x8, &d, &d, &d);
    case 0x22:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0x9, &d, &d, &d);
    case 0x16:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0xa, &d, &d, &d);
    case 0x23:
        return ((C_cluster_472E50*)this)->Get_472E50(12, 0xb, &d, &d, &d);
    case 0xa3:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x6, &d, &d, &d);
    case 0xab:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x7, &d, &d, &d);
    }
    return 0;
}

// 0x53B3D0 — hotkey of a game-screen command id (rows 4-11, 13).
MATCH_FUNC(0x53B3D0)
int C_global_6645C4::Hotkey_53B3D0(int id)
{
    unsigned char d = 0;
    switch (id) {
    case 0x3ed7:
    case 0x3ed8:
        return ((C_cluster_472E50*)this)->Get_472E50(7, 0x1, &d, &d, &d);
    case 0x3ed6:
        return ((C_cluster_472E50*)this)->Get_472E50(7, 0x3, &d, &d, &d);
    case 0x3ee3:
        return ((C_cluster_472E50*)this)->Get_472E50(10, 0x0, &d, &d, &d);
    case 0x3ed9:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x1, &d, &d, &d);
    case 0x3eda:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x0, &d, &d, &d);
    case 0x3f9f:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x3, &d, &d, &d);
    case 0x3ee4:
        return ((C_cluster_472E50*)this)->Get_472E50(11, 0x0, &d, &d, &d);
    case 0x3edd:
        return ((C_cluster_472E50*)this)->Get_472E50(9, 0x3, &d, &d, &d);
    case 0x3ef9:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x0, &d, &d, &d);
    case 0x3ed3:
    case 0x3ed4:
    case 0x4022:
        return ((C_cluster_472E50*)this)->Get_472E50(7, 0x0, &d, &d, &d);
    case 0x3ed5:
    case 0x401c:
        return ((C_cluster_472E50*)this)->Get_472E50(7, 0x2, &d, &d, &d);
    case 0x3ecf:
    case 0x3ed0:
    case 0x3ed1:
    case 0x401b:
    case 0x4055:
        return ((C_cluster_472E50*)this)->Get_472E50(6, 0x0, &d, &d, &d);
    case 0x3ece:
    case 0x4018:
    case 0x4019:
        return ((C_cluster_472E50*)this)->Get_472E50(6, 0x1, &d, &d, &d);
    case 0x402a:
    case 0x402d:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x4, &d, &d, &d);
    case 0x4028:
    case 0x4029:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x5, &d, &d, &d);
    case 0x3eea:
    case 0x4049:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x8, &d, &d, &d);
    case 0x3edb:
    case 0x3fb5:
    case 0x4034:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x2, &d, &d, &d);
    case 0x403b:
        return ((C_cluster_472E50*)this)->Get_472E50(5, 0x7, &d, &d, &d);
    case 0x3ede:
    case 0x3fa1:
    case 0x403e:
        return ((C_cluster_472E50*)this)->Get_472E50(9, 0x0, &d, &d, &d);
    case 0x3ee0:
    case 0x4037:
        return ((C_cluster_472E50*)this)->Get_472E50(9, 0x1, &d, &d, &d);
    case 0x3edf:
    case 0x4040:
    case 0x406d:
        return ((C_cluster_472E50*)this)->Get_472E50(9, 0x2, &d, &d, &d);
    case 0x3ec4:
    case 0x3ec6:
    case 0x4057:
        return ((C_cluster_472E50*)this)->Get_472E50(8, 0x2, &d, &d, &d);
    case 0x4020:
    case 0x4021:
        return ((C_cluster_472E50*)this)->Get_472E50(8, 0x1, &d, &d, &d);
    case 0x3fc6:
    case 0x403c:
        return ((C_cluster_472E50*)this)->Get_472E50(8, 0x0, &d, &d, &d);
    case 0x405a:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x2, &d, &d, &d);
    case 0x405c:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x3, &d, &d, &d);
    case 0x405e:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x4, &d, &d, &d);
    case 0x4060:
        return ((C_cluster_472E50*)this)->Get_472E50(4, 0x5, &d, &d, &d);
    case 0x3ee5:
    case 0x3ee6:
    case 0x3ee7:
    case 0x3ee8:
    case 0x3ee9:
    case 0x3eeb:
    case 0x3eec:
    case 0x3eed:
    case 0x3eee:
    case 0x3eef:
    case 0x3ef0:
    case 0x3ef1:
    case 0x40be:
        return ((C_cluster_472E50*)this)->Get_472E50(13, 0x1, &d, &d, &d);
    case 0x3ffd:
        return ((C_cluster_472E50*)this)->Get_472E50(13, 0x0, &d, &d, &d);
    }
    return 0;
}

// 0x53B9E0 — find the hotkey cell already bound to key + modifiers: search
// *row first (or, when *row is 1, every row but 1), then rows 1 and 2; on a
// hit in another row store that row in *row and return the column, else -1.
MATCH_FUNC(0x53B9E0)
int C_global_6645C4::M_53B9E0(int* row, int key, int a3, int ctrl, int shift)
{
    C_cluster_472E50* g = (C_cluster_472E50*)this;
    unsigned char f9, f8, fa;
    int i;
    if (!row)
        return 0;
    int n = ((S4731E0*)this)->Get_4731E0(*row);
    if (*row != 1) {
        for (i = 0; i < n; i++) {
            if ((unsigned char)g->Get_472E50(*row, i, &f8, &f9, &fa) == key && a3 == f9 &&
                f8 == ctrl && shift == fa)
                return i;
        }
        for (i = 0; i < 0x3f; i++) {
            if ((unsigned char)g->Get_472E50(1, i, &f8, &f9, &fa) == key && a3 == f9 &&
                f8 == ctrl && shift == fa) {
                *row = 1;
                return i;
            }
        }
        for (i = 0; i < 0x10; i++) {
            if ((unsigned char)g->Get_472E50(2, i, &f8, &f9, &fa) == key && a3 == f9 &&
                f8 == ctrl && shift == fa) {
                *row = 2;
                return i;
            }
        }
        return -1;
    }
    for (int r = 0; r < 14; r++) {
        if (r != 1) {
            n = ((S4731E0*)this)->Get_4731E0(r);
            for (i = 0; i < n; i++) {
                if ((unsigned char)g->Get_472E50(r, i, &f8, &f9, &fa) == key && a3 == f9 &&
                    f8 == ctrl && shift == fa) {
                    *row = r;
                    return i;
                }
            }
        }
    }
    for (i = 0; i < 0x3f; i++) {
        if ((unsigned char)g->Get_472E50(1, i, &f8, &f9, &fa) == key && a3 == f9 &&
            f8 == ctrl && shift == fa) {
            *row = 1;
            return i;
        }
    }
    for (i = 0; i < 0x10; i++) {
        if ((unsigned char)g->Get_472E50(2, i, &f8, &f9, &fa) == key && a3 == f9 &&
            f8 == ctrl && shift == fa) {
            *row = 2;
            return i;
        }
    }
    return -1;
}

MATCH_FUNC(0x53BD10)
void C_global_6645C4::M_53BD10(int a, int b)
{
    switch (a) {
    case 1:
        switch (b) {
        case 0x14:
            M_472EF0(1, 0x14, 0xd, 0, 0, 0, -1);
            break;
        case 0x15:
            M_472EF0(1, 0x15, 0x6b, 0, 0, 0, -1);
            break;
        case 0x16:
            M_472EF0(1, 0x16, 0x6d, 0, 0, 0, -1);
            break;
        case 0x17:
            M_472EF0(1, 0x17, 0xbe, 0, 0, 0, -1);
            break;
        case 0x18:
            M_472EF0(1, 0x18, 0xfb, 0, 0, 0, -1);
            break;
        case 0x2e:
            M_472EF0(1, 0x2e, 0xbc, 0, 0, 0, -1);
            break;
        case 0x2f:
            M_472EF0(1, 0x2f, 0, 0, 0, 0, -1);
            break;
        case 0x19:
            M_472EF0(1, 0x19, 0x24, 0, 0, 0, -1);
            break;
        case 0x1a:
            M_472EF0(1, 0x1a, 0xfd, 0, 0, 0, -1);
            break;
        case 0x1b:
            M_472EF0(1, 0x1b, 0x20, 0, 0, 0, -1);
            break;
        case 0x1c:
            M_472EF0(1, 0x1c, 0x48, 0, 0, 0, 0x103f);
            break;
        case 0x1d:
            M_472EF0(1, 0x1d, 0xfc, 0, 0, 0, -1);
            break;
        case 0x1e:
            M_472EF0(1, 0x1e, 0x4d, 1, 0, 0, 0x1043);
            break;
        case 0x1f:
            M_472EF0(1, 0x1f, 0x21, 0, 0, 0, -1);
            break;
        case 0x20:
            M_472EF0(1, 0x20, 0x22, 0, 0, 0, -1);
            break;
        case 0x21:
            M_472EF0(1, 0x21, 0x73, 0, 0, 0, -1);
            break;
        case 0x2d:
            M_472EF0(1, 0x2d, 0x7a, 0, 0, 0, -1);
            break;
        case 0x2b:
            M_472EF0(1, 0x2b, 0x71, 0, 0, 0, -1);
            break;
        case 0x22:
            M_472EF0(1, 0x22, 0x42, 1, 0, 0, 0x1041);
            break;
        case 0x23:
            M_472EF0(1, 0x23, 0x41, 1, 0, 0, 0x1039);
            break;
        case 0x24:
            M_472EF0(1, 0x24, 0x4c, 1, 0, 0, 0x1045);
            break;
        case 0x25:
            M_472EF0(1, 0x25, 0x4b, 1, 0, 0, 0x1044);
            break;
        case 0x26:
            M_472EF0(1, 0x26, 0x44, 1, 0, 0, 0x1042);
            break;
        case 0x27:
            M_472EF0(1, 0x27, 0x59, 1, 0, 0, 0x1046);
            break;
        case 0x28:
            M_472EF0(1, 0x28, 0x53, 1, 0, 0, 0x1058);
            break;
        case 0x29:
            M_472EF0(1, 0x29, 0x49, 1, 0, 0, 0x1059);
            break;
        case 0x2a:
            M_472EF0(1, 0x2a, 0x55, 1, 0, 0, 0x1047);
            break;
        case 0x30:
            M_472EF0(1, 0x30, 0x46, 0, 1, 0, 0x104a);
            break;
        case 0x31:
            M_472EF0(1, 0x31, 0x56, 1, 0, 0, 0x1057);
            break;
        case 0x32:
            M_472EF0(1, 0x32, 0x47, 1, 0, 0, 0x105b);
            break;
        case 0x33:
            M_472EF0(1, 0x33, 0x5a, 1, 0, 0, 0x105d);
            break;
        case 0x34:
            M_472EF0(1, 0x34, 0x43, 0, 1, 0, 0x1060);
            break;
        case 0x35:
            M_472EF0(1, 0x35, 0x52, 0, 1, 0, 0x1061);
            break;
        case 0x36:
            M_472EF0(1, 0x36, 0x4e, 0, 1, 0, 0x1062);
            break;
        case 0x39:
            M_472EF0(1, 0x39, 0x44, 0, 1, 0, 0x1063);
            break;
        case 0x3b:
            M_472EF0(1, 0x3b, 0x4f, 0, 1, 0, 0x1064);
            break;
        case 0x3c:
            M_472EF0(1, 0x3c, 0x54, 0, 1, 0, 0x1065);
            break;
        case 0x3d:
            M_472EF0(1, 0x3d, 0x72, 0, 0, 0, -1);
            break;
        case 0x3e:
            M_472EF0(1, 0x3e, 0x7b, 0, 0, 0, -1);
            break;
        }
        break;
    case 0:
        switch (b) {
        case 0:
            M_472EF0(0, 0, 0x42, 0, 0, 0, 0x1037);
            break;
        case 1:
            M_472EF0(0, 1, 0x56, 0, 0, 0, 0x103a);
            break;
        case 2:
            M_472EF0(0, 2, 0x52, 0, 0, 0, 0x104d);
            break;
        case 5:
            M_472EF0(0, 5, 0x53, 0, 0, 0, 0x1038);
            break;
        case 6:
            M_472EF0(0, 6, 0x4c, 0, 0, 0, 0x104e);
            break;
        case 7:
            M_472EF0(0, 7, 0x50, 0, 0, 0, 0x104b);
            break;
        case 8:
            M_472EF0(0, 8, 0x55, 0, 0, 0, 0x104c);
            break;
        case 9:
            M_472EF0(0, 9, 0x45, 0, 0, 0, 0x1048);
            break;
        case 0xa:
            M_472EF0(0, 0xa, 0x43, 0, 0, 0, 0x1049);
            break;
        case 0xb:
            M_472EF0(0, 0xb, 0x47, 0, 0, 0, 0x105c);
            break;
        case 0xc:
            M_472EF0(0, 0xc, 0x2e, 0, 0, 0, -1);
            break;
        case 0xd:
            M_472EF0(0, 0xd, 0x49, 0, 0, 0, 0x103c);
            break;
        case 0xe:
            M_472EF0(0, 0xe, 0x54, 0, 0, 0, 0x103e);
            break;
        }
        break;
    case 2:
        switch (b) {
        case 0:
            M_472EF0(2, 0, 0x25, 0, 0, 0, -1);
            break;
        case 1:
            M_472EF0(2, 1, 0x27, 0, 0, 0, -1);
            break;
        case 2:
            M_472EF0(2, 2, 0x26, 0, 0, 0, -1);
            break;
        case 3:
            M_472EF0(2, 3, 0x28, 0, 0, 0, -1);
            break;
        }
        break;
    case 3:
        switch (b) {
        case 0:
            M_472EF0(3, 0, 0x45, 0, 0, 0, 0x3fd8);
            break;
        case 1:
            M_472EF0(3, 1, 0x49, 0, 0, 0, 0x3f1d);
            break;
        case 2:
            M_472EF0(3, 2, 0x53, 0, 0, 0, 0x3f03);
            break;
        case 3:
            M_472EF0(3, 3, 0x44, 0, 0, 0, 0x3f10);
            break;
        case 4:
            M_472EF0(3, 4, 0x42, 0, 0, 0, 0x3f07);
            break;
        case 5:
            M_472EF0(3, 5, 0x50, 0, 0, 0, 0x3f4a);
            break;
        case 6:
            M_472EF0(3, 6, 0x4d, 0, 0, 0, 0x3f21);
            break;
        case 7:
            M_472EF0(3, 7, 0x57, 0, 0, 0, 0x3f4b);
            break;
        case 8:
            M_472EF0(3, 8, 0x54, 0, 0, 0, 0x3f32);
            break;
        case 9:
            M_472EF0(3, 9, 0x4a, 0, 0, 0, 0x3f1c);
            break;
        case 0x14:
            M_472EF0(3, 0x14, 0x56, 0, 0, 0, 0x3f0e);
            break;
        case 0xa:
            M_472EF0(3, 0xa, 0xbf, 0, 0, 0, 0x3f39);
            break;
        case 0xc:
            M_472EF0(3, 0xc, 0x46, 0, 0, 0, 0x3f15);
            break;
        case 0xd:
            M_472EF0(3, 0xd, 0x41, 0, 0, 0, 0x3f00);
            break;
        case 0xe:
            M_472EF0(3, 0xe, 0x4c, 0, 0, 0, 0x3f2b);
            break;
        case 0xf:
            M_472EF0(3, 0xf, 0x59, 0, 0, 0, 0x3f0a);
            break;
        case 0x10:
            M_472EF0(3, 0x10, 0x4e, 0, 0, 0, 0x3f24);
            break;
        case 0x11:
            M_472EF0(3, 0x11, 0x4b, 0, 0, 0, 0x3f29);
            break;
        case 0x12:
            M_472EF0(3, 0x12, 0x55, 0, 0, 0, 0x3f30);
            break;
        case 0x13:
            M_472EF0(3, 0x13, 0x4f, 0, 0, 0, 0x3f36);
            break;
        case 0x17:
            M_472EF0(3, 0x17, 0x5a, 0, 0, 0, 0x4050);
            break;
        case 0x18:
            M_472EF0(3, 0x18, 0x47, 0, 0, 0, 0x4067);
            break;
        case 0x19:
            M_472EF0(3, 0x19, 0x52, 0, 0, 0, 0x406f);
            break;
        case 0x1a:
            M_472EF0(3, 0x1a, 0x51, 0, 0, 0, 0x4078);
            break;
        case 0x1b:
            M_472EF0(3, 0x1b, 0x58, 0, 0, 0, 0x103b);
            break;
        }
        break;
    case 4:
        switch (b) {
        case 7:
            M_472EF0(4, 7, 0x57, 0, 0, 0, 0x1265);
            break;
        case 6:
            M_472EF0(4, 6, 0x42, 0, 0, 0, 0x105f);
            break;
        case 0:
            M_472EF0(4, 0, 0x43, 0, 0, 0, 0x3ef9);
            break;
        }
        break;
    case 5:
        switch (b) {
        case 0:
            M_472EF0(5, 0, 0x46, 0, 0, 0, 0x3eda);
            break;
        case 1:
            M_472EF0(5, 1, 0x54, 0, 0, 0, 0x3ed9);
            break;
        case 2:
            M_472EF0(5, 2, 0x41, 0, 0, 0, 0x4034);
            break;
        case 3:
            M_472EF0(5, 3, 0x43, 0, 0, 0, 0x3f9f);
            break;
        case 4:
            M_472EF0(5, 4, 0x52, 0, 0, 0, 0x402a);
            break;
        case 5:
            M_472EF0(5, 5, 0x44, 0, 0, 0, 0x4028);
            break;
        case 7:
            M_472EF0(5, 7, 0x50, 0, 0, 0, 0x403b);
            break;
        case 8:
            M_472EF0(5, 8, 0x4c, 0, 0, 0, 0x3eea);
            break;
        }
        break;
    case 6:
        switch (b) {
        case 1:
            M_472EF0(6, 1, 0x45, 0, 0, 0, 0x3ece);
            break;
        case 0:
            M_472EF0(6, 0, 0x53, 0, 0, 0, 0x3ecf);
            break;
        }
        break;
    case 7:
        switch (b) {
        case 0:
            M_472EF0(7, 0, 0x41, 0, 0, 0, 0x3ed3);
            break;
        case 1:
            M_472EF0(7, 1, 0x52, 0, 0, 0, 0x3ed7);
            break;
        case 2:
            M_472EF0(7, 2, 0x43, 0, 0, 0, 0x3ed5);
            break;
        case 3:
            M_472EF0(7, 3, 0x45, 0, 0, 0, 0x3ed6);
            break;
        }
        break;
    case 8:
        switch (b) {
        case 2:
            M_472EF0(8, 2, 0x4e, 0, 0, 0, 0x3ec4);
            break;
        case 1:
            M_472EF0(8, 1, 0x43, 0, 0, 0, 0x4020);
            break;
        case 0:
            M_472EF0(8, 0, 0x53, 0, 0, 0, 0x3fc6);
            break;
        }
        break;
    case 9:
        switch (b) {
        case 0:
            M_472EF0(9, 0, 0x52, 0, 0, 0, 0x3ede);
            break;
        case 2:
            M_472EF0(9, 2, 0x41, 0, 0, 0, 0x3edf);
            break;
        case 3:
            M_472EF0(9, 3, 0x43, 0, 0, 0, 0x3edd);
            break;
        case 1:
            M_472EF0(9, 1, 0x4e, 0, 0, 0, 0x3ee0);
            break;
        }
        break;
    case 10:
        switch (b) {
        case 0:
            M_472EF0(0xa, 0, 0x54, 0, 0, 0, 0x3ee3);
            break;
        }
        break;
    case 11:
        switch (b) {
        case 0:
            M_472EF0(0xb, 0, 0x54, 0, 0, 0, 0x3ee4);
            break;
        }
        break;
    case 12:
        switch (b) {
        case 5:
            M_472EF0(0xc, 5, 0x5a, 0, 0, 0, 0x1054);
            break;
        case 6:
            M_472EF0(0xc, 6, 0x58, 0, 0, 0, 0x1052);
            break;
        case 7:
            M_472EF0(0xc, 7, 0x43, 0, 0, 0, 0x1053);
            break;
        case 8:
            M_472EF0(0xc, 8, 0x41, 0, 0, 0, 0x104f);
            break;
        case 9:
            M_472EF0(0xc, 9, 0x44, 0, 0, 0, 0x1050);
            break;
        case 0xa:
            M_472EF0(0xc, 0xa, 0x4e, 0, 0, 0, 0x103d);
            break;
        case 0xb:
            M_472EF0(0xc, 0xb, 0x4f, 0, 0, 0, 0x1051);
            break;
        case 1:
            M_472EF0(0xc, 1, 0x57, 0, 0, 0, 0x125d);
            break;
        case 2:
            M_472EF0(0xc, 2, 0x51, 0, 0, 0, 0x125e);
            break;
        case 3:
            M_472EF0(0xc, 3, 0x45, 0, 0, 0, 0x125f);
            break;
        case 4:
            M_472EF0(0xc, 4, 0x46, 0, 0, 0, 0x1260);
            break;
        }
        break;
    case 13:
        switch (b) {
        case 1:
            M_472EF0(0xd, 1, 0x54, 0, 0, 0, 0x3ee5);
            break;
        case 0:
            M_472EF0(0xd, 0, 0x52, 0, 0, 0, 0x3ee1);
            break;
        }
        break;
    }
}


