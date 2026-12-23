// tu_472AA0.cpp: TU091 of the original link order (0x472AA0-0x472EF0), low confidence; name: placeholder.
// Classes: vt:0x620B74 nv:0x472AA0; hotkey table (same object as C_global_6645C4 +0x10A4)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_472AA0.cpp, Source/ui/C_cluster_472E50.cpp, Source/ui/C_vt620B74.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x472E50.

// ---- from Source/ui/C_cluster_472AA0.cpp
#include "ptrint.h"
#include "C_cluster_472AA0.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"

// 0x472B20 — load the player object's HKI data. Ask the 0x6645C4 app
// (409A10) for the current player index, take its +0x1C game-settings object
// (464FF0) for the player number, and when valid build "player%d_%d"/"player%d"
// in Buffer. Replace the +0x14 in-object name through the matched 499C40,
// build "%s%s.hki" in FileName from the prefix (default 0x662BE0) and that name,
// open through the matched 4BE760(FileName,0x8000), feed the handle to 472C10
// and release the file through 4BE860. Returns 0 on any failure, 1 on success.
// The success block sits inside `if (handle > -1)` so it is laid out before
// the shared failure epilogue.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern char __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void __cdecl sub_499C40(void** a1, char* a2);
extern int __cdecl sub_4BE760(char* a1, int a2);
extern int __cdecl sub_4BE860(int a1);
#include "app/C_vt61C62C.hpp"
#include "gfx/T464FD0.hpp"
class T472C10 {
public:
    char Load_472C10(int a1);
};

// 0x472C10 — read the hotkey table from an open rge file: a version dword
// (ignored), the row count, then per row its cell count and 12-byte cells.
// `count` lands in the dead fd home (edi holds fd).
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);

// ---- from Source/ui/C_vt620B74.cpp
// C_vt620B74 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt620B74.hpp"
#include "matched_mem.h"

// 0x472AF0 — install the vtable at 0x620B74 and forward to 0x472DE0.

// Scalar deleting destructor wrappers.

#include "ui/C_vt620B74.hpp"
#include "vtable.h"

MATCH_FUNC(0x472AA0)
C_cluster_472AA0* C_cluster_472AA0::Init_472AA0(int a1, PTRINT a2)
{
    SET_VTABLE(this, 620B74);
    Clear_472B00();
    this->LoadPlayer_472B20(a1, a2);
    return this;
}

MATCH_FUNC(0x472AD0)
C_vt620B74* C_vt620B74::D_472AD0(int flags)
{
    (this)->M_472AF0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x472AF0)
void C_vt620B74::M_472AF0()
{
    SET_VTABLE(this, 620B74);
    ((C_cluster_472AA0*)this)->Free_472DE0();
}

MATCH_FUNC(0x472B00)
void C_cluster_472AA0::Clear_472B00()
{
    rowCount_8 = 0;
    rows_c = 0;
    rowCap_10 = 0;
    playerName_14 = 0;
    groupNames_18 = 0;
    groupCount_4 = 0;
}

MATCH_FUNC(0x472B20)
char C_cluster_472AA0::LoadPlayer_472B20(int a1, PTRINT a2)
{
    char Buffer[256];
    char FileName[256];
    int v4;
    RGE_Game_Info* v5;
    int v6;
    char* v7;
    char* v8;
    int v9;
    v4 = ((RGE_Action_Bird*)g_game_6645c4)->M_409A10();
    v5 = g_game_6645c4->playerProfile_1C;
    if (v5 == 0)
        goto fail;
    v6 = v5->ProfileId_464FF0();
    if (v6 < 1)
        goto fail;
    if (v4 > 0)
        sub_5FCE14(Buffer, g_str_player_d_d_652D78, v4, v6);
    else
        sub_5FCE14(Buffer, g_str_player_d_652D6C, v6);
    sub_499C40((void**)&playerName_14, Buffer);
    v7 = playerName_14;
    if (v7 == 0)
        goto fail;
    v8 = (char*)a2;
    if (v8 == 0)
        v8 = g_str_empty_662BE0;
    sub_5FCE14(FileName, g_str_s_s_hki_652D60, v8, v7);
    v9 = sub_4BE760(FileName, 0x8000);
    if (v9 > -1)
    {
        Load_472C10(v9);
        sub_4BE860(v9);
        return 1;
    }
fail:
    return 0;
}

MATCH_FUNC(0x472C10)
char C_cluster_472AA0::Load_472C10(int fd)
{
    int version;
    int count;
    int n;
    if (fd >= 0) {
        sub_4BE980(fd, &version, 4);
        sub_4BE980(fd, &count, 4);
        AddRow_473200(count - 1, 0);
        InitGroups_4732B0(count);
        for (int i = 0; i < count; i++) {
            sub_4BE980(fd, &n, 4);
            ReserveRow_4732E0(i, n);
            if (n > 0)
                sub_4BE980(fd, rows_c[i], n * 12);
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
    char* name = playerName_14;
    if (name == 0)
        return 0;
    if (prefix == 0)
        prefix = g_str_empty_662BE0;
    sub_5FCE14(path, g_str_s_s_hki_652D60, prefix, name);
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
    int count = rowCount_8;
    float version = 1.0f;
    if (fd >= 0) {
        sub_4BEBD0(fd, &version, 4);
        sub_4BEBD0(fd, &count, 4);
        for (int i = 0; i < count; i++) {
            sub_4BEBD0(fd, &rowCap_10[i], 4);
            if (rowCap_10[i] > 0)
                sub_4BEBD0(fd, rows_c[i], rowCap_10[i] * 12);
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
    if (rows_c) {
        for (int i = 0; i < rowCount_8; i++)
            if (rows_c[i])
                free_5F90B0(rows_c[i]);
        free_5F90B0(rows_c);
    }
    if (rowCap_10)
        free_5F90B0(rowCap_10);
    if (playerName_14)
        free_5F90B0(playerName_14);
    if (groupNames_18)
        free_5F90B0(groupNames_18);
}
