#include "C_cluster_472AA0.hpp"
#include "matched_mem.h"

MATCH_FUNC(0x472AA0)
C_cluster_472AA0* C_cluster_472AA0::Init_472AA0(int a1, int a2)
{
    *(void**)this = (void*)0x620b74;
    M_472B00();
    this->Hook_472B20(a1, a2);
    return this;
}

// 0x472B20 — load the player object's HKI data. Ask the 0x6645C4 app
// (409A10) for the current player index, take its +0x1C game-settings object
// (464FF0) for the player number, and when valid build "player%d_%d"/"player%d"
// in Buffer. Replace the +0x14 in-object name through the matched 499C40,
// build "%s%s.hki" in FileName from the prefix (default 0x662BE0) and that name,
// open through the matched 4BE760(FileName,0x8000), feed the handle to 472C10
// and release the file through 4BE860. Returns 0 on any failure, 1 on success.
// The success block sits inside `if (handle > -1)` so it is laid out before
// the shared failure epilogue.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern char __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void __cdecl sub_499C40(void** a1, char* a2);
extern int __cdecl sub_4BE760(int a1, int a2);
extern int __cdecl sub_4BE860(int a1);
class C_vt61C62C {
public:
    int M_409A10();
};
#include "gfx/T464FD0.hpp"
class T472C10 {
public:
    char Other_472C10(int a1);
};

MATCH_FUNC(0x472B20)
char C_cluster_472AA0::Hook_472B20(int a1, int a2)
{
    char Buffer[256];
    char FileName[256];
    int v4;
    T464FD0* v5;
    int v6;
    char* v7;
    char* v8;
    int v9;
    v4 = ((C_vt61C62C*)g_6645c4)->M_409A10();
    v5 = *(T464FD0**)((char*)g_6645c4 + 0x1c);
    if (v5 == 0)
        goto fail;
    v6 = v5->M_464FF0();
    if (v6 < 1)
        goto fail;
    if (v4 > 0)
        sub_5FCE14(Buffer, (char*)ADDR(0x652d78), v4, v6);
    else
        sub_5FCE14(Buffer, (char*)ADDR(0x652d6c), v6);
    sub_499C40((void**)&field_14, Buffer);
    v7 = field_14;
    if (v7 == 0)
        goto fail;
    v8 = (char*)a2;
    if (v8 == 0)
        v8 = (char*)ADDR(0x662be0);
    sub_5FCE14(FileName, (char*)ADDR(0x652d60), v8, v7);
    v9 = sub_4BE760((int)FileName, 0x8000);
    if (v9 > -1)
    {
        ((T472C10*)this)->Other_472C10(v9);
        sub_4BE860(v9);
        return 1;
    }
fail:
    return 0;
}

MATCH_FUNC(0x472B00)
void C_cluster_472AA0::M_472B00()
{
    field_8 = 0;
    field_C = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_4 = 0;
}

// 0x472C10 — read the hotkey table from an open rge file: a version dword
// (ignored), the row count, then per row its cell count and 12-byte cells.
// `count` lands in the dead fd home (edi holds fd).
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x472C10)
char C_cluster_472AA0::Load_472C10(int fd)
{
    int version;
    int count;
    int n;
    if (fd >= 0) {
        sub_4BE980(fd, &version, 4);
        sub_4BE980(fd, &count, 4);
        M_473200(count - 1, 0);
        M_4732B0(count);
        for (int i = 0; i < count; i++) {
            sub_4BE980(fd, &n, 4);
            M_4732E0(i, n);
            if (n > 0)
                sub_4BE980(fd, field_C[i], n * 12);
        }
        return 1;
    }
    return 0;
}

// 0x472CC0 — write "<prefix><name>.hki" (default prefix 0x662BE0) through
// 0x4BE7E0(path, 0x8301, 0x180) and 0x472D40. First argument unused.
MATCH_FUNC(0x472CC0)
char C_cluster_472AA0::Save_472CC0(int unused, char* prefix)
{
    char path[256];
    char* name = field_14;
    if (name == 0)
        return 0;
    if (prefix == 0)
        prefix = (char*)ADDR(0x662be0);
    sub_5FCE14(path, (char*)ADDR(0x652d60), prefix, name);
    int h = sub_4BE7E0(path, 0x8301, 0x180);
    if (h >= 0) {
        Save_472D40(h);
        sub_4BE860(h);
        return 1;
    }
    return 0;
}

// 0x472D40 — mirror of 0x472C10: version 1.0f, row count, per-row cells.
MATCH_FUNC(0x472D40)
char C_cluster_472AA0::Save_472D40(int fd)
{
    int count = field_8;
    float version = 1.0f;
    if (fd >= 0) {
        sub_4BEBD0(fd, &version, 4);
        sub_4BEBD0(fd, &count, 4);
        for (int i = 0; i < count; i++) {
            sub_4BEBD0(fd, &field_10[i], 4);
            if (field_10[i] > 0)
                sub_4BEBD0(fd, field_C[i], field_10[i] * 12);
        }
        return 1;
    }
    return 0;
}

// 0x472DE0 — destructor body (0x472AF0): free every row block, the row and
// count tables, the name buffer and the id table.
MATCH_FUNC(0x472DE0)
void C_cluster_472AA0::Free_472DE0()
{
    if (field_C) {
        for (int i = 0; i < field_8; i++)
            if (field_C[i])
                sub_5F90B0(field_C[i]);
        sub_5F90B0(field_C);
    }
    if (field_10)
        sub_5F90B0(field_10);
    if (field_14)
        sub_5F90B0(field_14);
    if (field_18)
        sub_5F90B0(field_18);
}
