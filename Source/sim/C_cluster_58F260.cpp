// C_cluster_58F260 — a 0x44-byte record table (+0x00 records, +0x04 short
// count, +0x08 owner; loader 0x58F260). This module (0x58F260-0x5900xx) was
// built without optimisation (ebp frames, `this` spilled to the stack), so the
// TU compiles with optimisation off. Its authoritative header is
// Source/sim/C_cluster_58F260.hpp.
#include "sim/C_cluster_58F260.hpp"

#pragma optimize("", off)

// 0x58F260 — read the table from fd (version-dependent fields; the name is a
// length-prefixed string). Under /Od the local stack slots follow the names:
// the inner counter must be `m` to land at [ebp-0xC].
MATCH_FUNC(0x58F260)
C_cluster_58F260* C_cluster_58F260::Load_58F260(int fd, C_cluster_58F260_Owner* owner)
{
#ifndef MATCHED_NATIVE
    short i;
    short len;
    short m;
    short n;
    owner_8 = owner;
    sub_4BE980(fd, (char*)&count_4, 2);
    if (count_4 > 0) {
        recs_0 = (C_cluster_58F260_Rec*)sub_5F8FF0(0x44, count_4);
        for (i = 0; i < count_4; i++) {
            n = 6;
            if (g_6611fc < 9.72f)
                n = 4;
            for (m = 0; m < n; m++)
                sub_4BE980(fd, (char*)&recs_0[i].attr_4[m], 2);
            for (m = 0; m < 3; m++) {
                sub_4BE980(fd, (char*)&recs_0[i].a16[m], 2);
                sub_4BE980(fd, (char*)&recs_0[i].a1c[m], 2);
                sub_4BE980(fd, (char*)&recs_0[i].a22[m], 1);
            }
            sub_4BE980(fd, (char*)&recs_0[i].w10, 2);
            if (g_6611fc >= 10.22f)
                sub_4BE980(fd, (char*)&recs_0[i].w12, 2);
            else
                recs_0[i].w12 = -1;
            if (g_6611fc >= 10.77f)
                sub_4BE980(fd, (char*)&recs_0[i].w14, 2);
            else
                recs_0[i].w14 = 0;
            sub_4BE980(fd, (char*)&recs_0[i].w30, 2);
            sub_4BE980(fd, (char*)&recs_0[i].w32, 2);
            sub_4BE980(fd, (char*)&recs_0[i].w34, 2);
            sub_4BE980(fd, (char*)&recs_0[i].w26, 2);
            sub_4BE980(fd, (char*)&recs_0[i].id_28, 2);
            sub_4BE980(fd, (char*)&recs_0[i].w2a, 2);
            sub_4BE980(fd, (char*)&recs_0[i].w2c, 2);
            sub_4BE980(fd, (char*)&recs_0[i].b2e, 1);
            sub_4BE980(fd, (char*)&recs_0[i].i38, 4);
            sub_4BE980(fd, (char*)&recs_0[i].i3c, 4);
            sub_4BE980(fd, (char*)&recs_0[i].i40, 4);
            sub_4BE980(fd, (char*)&len, 2);
            if (len > 0) {
                recs_0[i].name_0 = (char*)sub_5F8FF0(1, len);
                sub_4BE980(fd, recs_0[i].name_0, len);
            } else {
                recs_0[i].name_0 = 0;
            }
        }
    } else {
        recs_0 = 0;
        count_4 = 0;
    }
#endif
    return this;
}

// 0x58F65D — text form of 0x58F260: "%d %d" record count / entry count,
// then per entry its index, name ('_' read as ' ') and fields.
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
extern void __cdecl sub_499C40(void** dst, char* src);     // replace heap string
#ifndef MATCHED_NATIVE
extern "C" unsigned int __cdecl strlen(const char* s);
#pragma function(strlen)
#endif
MATCH_FUNC(0x58F65D)
C_cluster_58F260* C_cluster_58F260::LoadText_58F65D(char* path)
{
#ifndef MATCHED_NATIVE
    // /Od stack slots follow the name hash (scratch probe), not declaration order.
    short id;
    short m;
    char name[100];
    short index;
    void* src;
    int ch;
    int chr;
    short jj;
    short total;
    int length;
    recs_0 = 0;
    src = sub_5FCE01(path, "r");
    if (src) {
        if (fscanf_5FE1FC(src, "%d %d", &count_4, &total) != -1 && count_4 > 0) {
            recs_0 = (C_cluster_58F260_Rec*)sub_5F8FF0(0x44, count_4);
            for (index = 0; index < total; index++) {
                fscanf_5FE1FC(src, "%d", &id);
                fscanf_5FE1FC(src, "%s %hd %hd %hd %hd %hd %hd %hd %hd %hd", name, &recs_0[id].w10,
                              &recs_0[id].w12, &recs_0[id].w14, &recs_0[id].w26, &recs_0[id].id_28,
                              &recs_0[id].w2a, &recs_0[id].w2c, &ch, &recs_0[id].w30);
                recs_0[id].b2e = (unsigned char)ch;
                length = strlen(name);
                for (chr = 0; chr < length; chr++) {
                    if (name[chr] == '_')
                        name[chr] = ' ';
                }
                recs_0[id].name_0 = 0;
                sub_499C40((void**)&recs_0[id].name_0, name);
                for (m = 0; m < 6; m++)
                    fscanf_5FE1FC(src, "%hd", &recs_0[id].attr_4[m]);
                for (m = 0; m < 3; m++) {
                    fscanf_5FE1FC(src, "%hd %hd %hd", &recs_0[id].a16[m], &recs_0[id].a1c[m], &jj);
                    recs_0[id].a22[m] = (unsigned char)jj;
                }
                fscanf_5FE1FC(src, "%hd %hd %d %d %d", &recs_0[id].w32, &recs_0[id].w34,
                              &recs_0[id].i38, &recs_0[id].i3c, &recs_0[id].i40);
            }
        }
        sub_5FCD00(src);
    }
#endif
    return this;
}

// 0x58FA2F — free every record name, then the table.
MATCH_FUNC(0x58FA2F)
void C_cluster_58F260::Free_58FA2F()
{
    if (recs_0) {
        for (int i = 0; i < count_4; i++) {
            if (recs_0[i].name_0)
                sub_5F90B0(recs_0[i].name_0);
        }
        sub_5F90B0(recs_0);
        recs_0 = 0;
    }
}

// 0x58FAA3 — range-check record i and forward its id (+0x28, if set) to the
// owner's +0x58 sink (slot +0x08).
MATCH_FUNC(0x58FAA3)
bool C_cluster_58F260::Forward_58FAA3(short i, int a)
{
#ifndef MATCHED_NATIVE
    if (i < 0 || i > count_4)
        return false;
    if (recs_0[i].id_28 >= 0)
        owner_8->sink_58->Put_08(recs_0[i].id_28, a);
#endif
    return true;
}

// 0x58FB0F — write the table in the 0x58F260 layout (name last, with its
// length + 1 as a short).
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x58FB0F)
void C_cluster_58F260::Save_58FB0F(int fd)
{
#ifndef MATCHED_NATIVE
    short m;
    short len;
    short i;
    sub_4BEBD0(fd, &count_4, 2);
    for (i = 0; i < count_4; i++) {
        if (recs_0[i].name_0)
            len = strlen(recs_0[i].name_0) + 1;
        else
            len = 0;
        for (m = 0; m < 6; m++)
            sub_4BEBD0(fd, &recs_0[i].attr_4[m], 2);
        for (m = 0; m < 3; m++) {
            sub_4BEBD0(fd, &recs_0[i].a16[m], 2);
            sub_4BEBD0(fd, &recs_0[i].a1c[m], 2);
            sub_4BEBD0(fd, &recs_0[i].a22[m], 1);
        }
        sub_4BEBD0(fd, &recs_0[i].w10, 2);
        sub_4BEBD0(fd, &recs_0[i].w12, 2);
        sub_4BEBD0(fd, &recs_0[i].w14, 2);
        sub_4BEBD0(fd, &recs_0[i].w30, 2);
        sub_4BEBD0(fd, &recs_0[i].w32, 2);
        sub_4BEBD0(fd, &recs_0[i].w34, 2);
        sub_4BEBD0(fd, &recs_0[i].w26, 2);
        sub_4BEBD0(fd, &recs_0[i].id_28, 2);
        sub_4BEBD0(fd, &recs_0[i].w2a, 2);
        sub_4BEBD0(fd, &recs_0[i].w2c, 2);
        sub_4BEBD0(fd, &recs_0[i].b2e, 1);
        sub_4BEBD0(fd, &recs_0[i].i38, 4);
        sub_4BEBD0(fd, &recs_0[i].i3c, 4);
        sub_4BEBD0(fd, &recs_0[i].i40, 4);
        sub_4BEBD0(fd, &len, 2);
        if (len > 0)
            sub_4BEBD0(fd, recs_0[i].name_0, len);
    }
#endif
}

// 0x58FE5A / 0x58FE93 / 0x58FECC — return record i's dword at +0x38 / +0x3C /
// +0x40; -1 when i is outside [0, count_4] (an index equal to count is valid).
MATCH_FUNC(0x58FE5A)
int C_cluster_58F260::M_58FE5A(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i38;
}
MATCH_FUNC(0x58FE93)
int C_cluster_58F260::M_58FE93(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i3c;
}
MATCH_FUNC(0x58FECC)
int C_cluster_58F260::M_58FECC(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].i40;
}

// 0x58FF05 — return record i's +0x2C short as int; -1 when out of range.
MATCH_FUNC(0x58FF05)
int C_cluster_58F260::M_58FF05(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].w2c;
}

// 0x58FF3F — return record i's +0x00 name pointer; out-of-range returns the
// shared default string at 0x75FBE4 (original behaviour).
MATCH_FUNC(0x58FF3F)
char* C_cluster_58F260::GetName_58FF3F(short i)
{
    if (i < 0 || i > count_4)
        return (char*)0x75fbe4;
    return recs_0[i].name_0;
}

// 0x58FF79 — return record i's +0x32 short; -1 when out of range.
MATCH_FUNC(0x58FF79)
short C_cluster_58F260::M_58FF79(short i)
{
    if (i < 0 || i > count_4)
        return -1;
    return recs_0[i].w32;
}

// 0x58FFB4 — fill the six cost-pair out shorts from record i: each of the
// three slots with a non-zero +0x22 flag copies its +0x16 value into the even
// out pointer and, when that value is >= 0, its +0x1C value into the odd one;
// then each pair whose odd value is <= 0 resets its even value to -1. The six
// defaults are -1/0/-1/0/-1/0; a bad index leaves them at those defaults.
MATCH_FUNC(0x58FFB4)
void C_cluster_58F260::GetCosts_58FFB4(short i, short* p0, short* p1, short* p2,
                                short* p3, short* p4, short* p5)
{
    *p0 = -1;
    *p1 = 0;
    *p2 = -1;
    *p3 = 0;
    *p4 = -1;
    *p5 = 0;
    if (i < 0 || i >= count_4)
        return;
    C_cluster_58F260_Rec* rec = &recs_0[i];
    if (rec->a22[0]) {
        *p0 = rec->a16[0];
        if (*p0 >= 0)
            *p1 = rec->a1c[0];
    }
    if (rec->a22[1]) {
        *p2 = rec->a16[1];
        if (*p2 >= 0)
            *p3 = rec->a1c[1];
    }
    if (rec->a22[2]) {
        *p4 = rec->a16[2];
        if (*p4 >= 0)
            *p5 = rec->a1c[2];
    }
    if (*p1 <= 0)
        *p0 = -1;
    if (*p3 <= 0)
        *p2 = -1;
    if (*p5 <= 0)
        *p4 = -1;
}

#pragma optimize("", on)
