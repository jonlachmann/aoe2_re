// rge_scenario.cpp: TU158 of the original link order (0x4CD4D0-0x4CFC10), low confidence; name: inferred: core vt:0x623E5C RGE_Scenario.
// Classes: vt:0x623E5C nv:0x4CED80
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4CED80.cpp, Source/ui/C_vt623E5C.cpp, Source/ui/S4CGetBulk.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt623E5C.cpp
// RGE_Scenario — 4-slot class with vtable 0x623E5C (directly after RGE_Scenario_Header's
// 3-slot table): slot 0 0x407B80, slot 1 is the deleting dtor 0x4CD5A0 (dtor
// body 0x4CE010), slots 2-3 0x4237A0/0x4CEDF0.
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_vt623E5C.hpp"
#include "matched_mem.h"

extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
// 0x4CD4D0 — constructor: literal vtable 0x623E5C, owner a1 at +0x08, a new
// 0x14-byte 0x595DF0 helper for it at +0x04, the five +0x1068..+0x1078 slots
// -1, reset through 0x4CE130, then +0x0C = 1, +0x19F0 = 0 and the sixteen
// 0x100-byte name rows at +0x0D cleared with their +0x1010 ids set to -1.
class T4CD4D0Sub {
public:
    T4CD4D0Sub(int owner);        // 0x595DF0
    char pad_00[0x14];
};
class C_vt623E5C_4CD4D0 {
public:
    int vtbl_00;
    T4CD4D0Sub* sub_04;           // +0x04
    int owner_08;                 // +0x08
    char flag_0c;                 // +0x0C
    char rows_0d[16][0x100];      // +0x0D
    char pad_100d[3];
    int ids_1010[16];             // +0x1010
    char pad_1050[0x1068 - 0x1050];
    int slots_1068[5];            // +0x1068..+0x1078
    char pad_107c[0x19f0 - 0x107c];
    int field_19f0;               // +0x19F0
    C_vt623E5C_4CD4D0(int a1);
};
#endif

#include "ui/C_vt623E5C.hpp"

#ifndef MATCHED_NATIVE
// 0x4CD5C0 — load constructor (fd, owner): literal vtable, reset through
// 0x4CE130, then read the version float (+0x18EC) and the version-gated
// fields: player rows/ids/types, the +0x04 helper (0x595C20), the owned
// strings +0x1050..+0x1064, the four +0x156C names, the +0x19F0 object
// (0x4A9B30, ver >= 1.1), the three 16-entry name tables, the per-player data
// blocks, the +0x13DC flags; finally re-resolve the string ids (ver >= 1.16).
// local view kept: constructor (match.py needs the address in the class name).
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);
class T4CD5C0Sub {
public:
    T4CD5C0Sub(int fd, int owner);    // 0x595C20
    char pad_00[0x14];
};
class T4CD5C0Obj {
public:
    T4CD5C0Obj(int fd, int a2);       // 0x4A9B30
    char pad_00[0x24];
};
class C_vt623E5C_4CD5C0 {
public:
    int vtbl_00;
    T4CD5C0Sub* sub_04;           // +0x04
    int owner_08;                 // +0x08
    char flag_0c;                 // +0x0C
    char rows_0d[16][0x100];      // +0x0D
    char pad_100d[3];
    int ids_1010[16];             // +0x1010
    char* p_1050;                 // +0x1050
    char* p_1054;                 // +0x1054
    char* p_1058;
    char* p_105c;
    char* p_1060;
    char* p_1064;
    int slots_1068[5];            // +0x1068..+0x1078
    char pad_107c[0x131c - 0x107c];
    char* name_131c[16];          // +0x131C
    char* name_135c[16];          // +0x135C
    char* name_139c[16];          // +0x139C
    unsigned char on_13dc[16];    // +0x13DC
    char* a_13ec[16];             // +0x13EC
    char* a_142c[16];
    char* a_146c[16];
    int a_14ac[16];               // +0x14AC
    int a_14ec[16];
    int a_152c[16];
    char str_156c[0xe0];          // +0x156C
    char str_164c[0xe0];
    char str_172c[0xe0];
    char str_180c[0xe0];
    float ver_18ec;               // +0x18EC
    int a_18f0[16];               // +0x18F0
    int a_1930[16];
    int a_1970[16];
    int a_19b0[16];
    T4CD5C0Obj* obj_19f0;         // +0x19F0
    C_vt623E5C_4CD5C0(int fd, int owner);
    void SetStr_4CF740(char* s, int which);
};
#endif

#ifndef MATCHED_NATIVE
// 0x4CE130 — reset the sixteen player slots: fetch strings 0xFAE/0xFAF
// through the game object (slot +0x24), clear +0x1054..+0x1064, allocate the
// zeroed 0xE0-byte +0x1050 buffer, copy string 0xFAE into the four +0x156C
// names, then per slot clear the counters, the row name byte, allocate three
// 0xE0-byte names (0xFAF, 0xFAE, 0x65407C) and mark the slot enabled.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern void* __cdecl sub_5F8F60(int n);
#endif

#ifndef MATCHED_NATIVE
// 0x4CEDF0 — save (slot 3): the version float from 0x4CEAD0, the player rows,
// ids and four per-player ints, the +0x0C flag, the +0x04 helper, the
// length-prefixed strings +0x1050..+0x1064 (with the +0x1068 ids), the four
// +0x156C names, the "<+0x180C>.bmp" object (+0x19F0, replaced when it
// loaded), the three name tables, then per player the .ai/.cty/.per files
// (read from the game's +0x24 directory into +0x13EC/+0x142C/+0x146C), their
// sizes and data, the +0x13DC flags and a trailing -99.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int sub_5FCE14(char* dst, const char* fmt, ...);
extern "C" int __cdecl sub_5FDCD4(char* path, int flags);
extern "C" int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern "C" int __cdecl sub_5FDFA4(int fh);
extern "C" int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern "C" int __cdecl sub_5FDA2B(int fh);
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#endif

// ---- from Source/ui/S4CGetBulk.cpp
#include "S4CGetBulk.hpp"

// 0x499C40 — replace `*p` with a heap copy of s (freeing the old string).
extern void __cdecl sub_499C40(char** p, char* s);
// 0x499BC0 — append s to the existing string *p while preserving it.
extern void __cdecl sub_499BC0(char** p, char* old, char* s);

// 0x4CE5F0 — set row index's string id (+0x1010) and, for a valid id with a
// non-empty string, copy the game string into the row.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4CE6E0 — file name of player index's AI script into +0x107C: the raw
// +0x131C name in map mode 7; with build_list == 1 the embedded build list
// written to "<temp>temp_buildlist<n>.tmp", else "<ai dir><name>.ai" unless
// the name is the "none"/"random" string; otherwise the name itself.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathA(unsigned long n, char* buf);
extern int __cdecl sub_5FCE14_sdd(char* dst, char* fmt, char* a3, int a4);    // sprintf
extern int __cdecl sub_5FCE14_sss(char* dst, char* fmt, char* a3, char* a4);  // sprintf
extern int __cdecl sub_5FCE14_ss(char* dst, char* fmt, char* a3);             // sprintf
extern int __cdecl sub_5FDCD4(char* name, int flags, int mode);               // _open
extern int __cdecl sub_5FE04F(int fd, void* buf, int n);                      // _write
extern int __cdecl sub_5FDA2B(int fd);                                        // _close
#pragma intrinsic(strcpy)
static inline char* AiFileBody_4CE6E0(S4CGetBulk* self, int index, int build_list)
{
    char none_s[50];
    char random_s[50];
    char dir[260];
    g_game_6645c4->GetString_41C920(0xfaf, none_s, 0x32);
    g_game_6645c4->GetString_41C920(0xfae, random_s, 0x32);
    if (!GetTempPathA(0x104, dir))
        strcpy(dir, ".");
    if (build_list == 1) {
        if (self->len_14ac[index] > 0 && self->str_13ec[index]) {
            sub_5FCE14_sdd(self->path_107c, "%stemp_buildlist%d.tmp", dir, index);
            int fd = sub_5FDCD4(self->path_107c, 0x8301, 0x180);
            if (fd != -1) {
                sub_5FE04F(fd, self->str_13ec[index], self->len_14ac[index]);
                sub_5FDA2B(fd);
                return self->path_107c;
            }
        }
        char* name = self->str_131c[index];
        if (strcmp(name, random_s) != 0 && strcmp(name, none_s) != 0) {
            sub_5FCE14_sss(self->path_107c, "%s%s.ai", g_game_6645c4->progInfo_24->dir_156c, name);
            return self->path_107c;
        }
    }
    sub_5FCE14_ss(self->path_107c, "%s", self->str_131c[index]);
    return self->path_107c;
}

// 0x4CE8D0 — like 0x4CE6E0 for the city plan: "<temp>temp_CityPlan%d.tmp" from the
// embedded data, else "<ai dir><str_135c name>.cty" unless the player's AI
// name is "none"/"random"; otherwise the name itself.
#pragma intrinsic(strcpy)
static inline char* CityFileBody_4CE8D0(S4CGetBulk* self, int index, int build_list)
{
    char none_s[50];
    char random_s[50];
    char dir[260];
    g_game_6645c4->GetString_41C920(0xfaf, none_s, 0x32);
    g_game_6645c4->GetString_41C920(0xfae, random_s, 0x32);
    if (!GetTempPathA(0x104, dir))
        strcpy(dir, ".");
    if (build_list == 1) {
        if (self->len_14ec[index] > 0 && self->str_142c[index]) {
            sub_5FCE14_sdd(self->path_115c, "%stemp_CityPlan%d.tmp", dir, index);
            int fd = sub_5FDCD4(self->path_115c, 0x8301, 0x180);
            if (fd != -1) {
                sub_5FE04F(fd, self->str_142c[index], self->len_14ec[index]);
                sub_5FDA2B(fd);
                return self->path_115c;
            }
        }
        char* name = self->str_131c[index];
        if (strcmp(name, random_s) != 0 && strcmp(name, none_s) != 0) {
            sub_5FCE14_sss(self->path_115c, "%s%s.cty", g_game_6645c4->progInfo_24->dir_156c,
                           self->str_135c[index]);
            return self->path_115c;
        }
    }
    sub_5FCE14_ss(self->path_115c, "%s", self->str_135c[index]);
    return self->path_115c;
}

// 0x4CEAF0 — like 0x4CE6E0 for the AI rules: "<temp>temp_AiRules%d.tmp" from the
// embedded data, else "<ai dir><str_139c name>.per" unless the player's AI
// name is "none"/"random"; otherwise the name itself.
#pragma intrinsic(strcpy)
static inline char* RulesFileBody_4CEAF0(S4CGetBulk* self, int index, int build_list)
{
    char none_s[50];
    char random_s[50];
    char dir[260];
    g_game_6645c4->GetString_41C920(0xfaf, none_s, 0x32);
    g_game_6645c4->GetString_41C920(0xfae, random_s, 0x32);
    if (!GetTempPathA(0x104, dir))
        strcpy(dir, ".");
    if (build_list == 1) {
        if (self->len_152c[index] > 0 && self->str_146c[index]) {
            sub_5FCE14_sdd(self->path_123c, "%stemp_AiRules%d.tmp", dir, index);
            int fd = sub_5FDCD4(self->path_123c, 0x8301, 0x180);
            if (fd != -1) {
                sub_5FE04F(fd, self->str_146c[index], self->len_152c[index]);
                sub_5FDA2B(fd);
                return self->path_123c;
            }
        }
        char* name = self->str_131c[index];
        if (strcmp(name, random_s) != 0 && strcmp(name, none_s) != 0) {
            sub_5FCE14_sss(self->path_123c, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c,
                           self->str_139c[index]);
            return self->path_123c;
        }
    }
    sub_5FCE14_ss(self->path_123c, "%s", self->str_139c[index]);
    return self->path_123c;
}

extern float g_623e70;

// 0x4CF740 — replace owned string `which` (0..4 = +0x1054..+0x1064) with a
// calloc'd copy of s (null for a null/empty s); the copy is freed again for
// an unknown index. Index 2 keeps the original's inverted free test.
void* sub_5F8FF0(unsigned int n, int size);   // calloc

// 0x4CFB70 — write the list to the file named at +0x00: the count, then per
// record its id, its 0x104-byte name and the object's own save (slot 2).
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);   // open
extern void __cdecl sub_4BE950(int fd, void* data, int size);     // write
extern void __cdecl sub_4BE860(int fd);                           // close

#pragma intrinsic(strcpy)

// ---- from Source/ui/C_cluster_4CED80.cpp
#include "C_cluster_4CED80.hpp"

extern float g_61c584;

// sub_4CEDE0 (VA 0x4CEDE0, 0xD bytes) - member: tail-calls the object at +4
// when present.
#include "sim/C_vt62B024.hpp"


#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x4CD4D0)
C_vt623E5C_4CD4D0::C_vt623E5C_4CD4D0(int a1)
{
    vtbl_00 = 0x623e5c;
    owner_08 = a1;
    sub_04 = new T4CD4D0Sub(owner_08);
    slots_1068[0] = -1;
    slots_1068[1] = -1;
    slots_1068[2] = -1;
    slots_1068[3] = -1;
    slots_1068[4] = -1;
    ((RGE_Scenario*)this)->Reset_4CE130();
    flag_0c = 1;
    field_19f0 = 0;
    for (int i = 0; i < 16; i++)
    {
        memset(rows_0d[i], 0, 0x100);
        ids_1010[i] = -1;
    }
}
#pragma function(memset)
#endif
#pragma function(memset)

MATCH_FUNC(0x4CD5A0)
RGE_Scenario* RGE_Scenario::D_4CD5A0(int flags)
{
    (this)->Dtor_4CE010();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x4CD5C0)
C_vt623E5C_4CD5C0::C_vt623E5C_4CD5C0(int fd, int owner)
{
    vtbl_00 = 0x623e5c;
    char buf[0x1001] = "";
    char tmp[0xe0];
    short len;
    int i;
    owner_08 = owner;
    ((RGE_Scenario*)this)->Reset_4CE130();
    sub_4BE980(fd, &ver_18ec, 4);
    if (ver_18ec > 1.13f)
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, rows_0d[i], 0x100);
    if (ver_18ec >= 1.16f)
    {
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, &ids_1010[i], 4);
    }
    else
        for (i = 0; i < 16; i++)
            ids_1010[i] = -1;
    if (ver_18ec > 1.13)
        for (i = 0; i < 16; i++)
        {
            sub_4BE980(fd, &a_19b0[i], 4);
            sub_4BE980(fd, &a_1930[i], 4);
            sub_4BE980(fd, &a_1970[i], 4);
            sub_4BE980(fd, &a_18f0[i], 4);
        }
    if (ver_18ec >= 1.07)
        sub_4BE980(fd, &flag_0c, 1);
    else
        flag_0c = 1;
    sub_04 = new T4CD5C0Sub(fd, owner_08);
    sub_4BE980(fd, &len, 2);
    if (len > 0)
        sub_4BE980(fd, p_1050, len);
    p_1050[len] = 0;
    if (ver_18ec >= 1.16f)
    {
        sub_4BE980(fd, &slots_1068[0], 4);
        sub_4BE980(fd, &slots_1068[1], 4);
        sub_4BE980(fd, &slots_1068[2], 4);
        sub_4BE980(fd, &slots_1068[3], 4);
        sub_4BE980(fd, &slots_1068[4], 4);
    }
    else
    {
        slots_1068[0] = -1;
        slots_1068[1] = -1;
        slots_1068[2] = -1;
        slots_1068[3] = -1;
        slots_1068[4] = -1;
    }
    sub_4BE980(fd, &len, 2);
    if (len > 0)
    {
        p_1054 = (char*)sub_5F8FF0(len, 1);
        sub_4BE980(fd, p_1054, len);
        p_1054[len - 1] = 0;
    }
    else
        p_1054 = 0;
    if (ver_18ec >= 1.11)
    {
        sub_4BE980(fd, &len, 2);
        if (len > 0)
        {
            p_1058 = (char*)sub_5F8FF0(len, 1);
            sub_4BE980(fd, p_1058, len);
            p_1058[len - 1] = 0;
        }
        else
            p_1058 = 0;
        sub_4BE980(fd, &len, 2);
        if (len > 0)
        {
            p_105c = (char*)sub_5F8FF0(len, 1);
            sub_4BE980(fd, p_105c, len);
            p_105c[len - 1] = 0;
        }
        else
            p_105c = 0;
        sub_4BE980(fd, &len, 2);
        if (len > 0)
        {
            p_1060 = (char*)sub_5F8FF0(len, 1);
            sub_4BE980(fd, p_1060, len);
            p_1060[len - 1] = 0;
        }
        else
            p_1060 = 0;
        sub_4BE980(fd, &len, 2);
        if (len > 0)
        {
            p_1064 = (char*)sub_5F8FF0(len, 1);
            sub_4BE980(fd, p_1064, len);
        }
        else
            p_1064 = 0;
    }
    else
    {
        p_1058 = 0;
        p_105c = 0;
        p_1060 = 0;
        p_1064 = 0;
    }
    if (ver_18ec < 1.03f)
    {
        sub_4BE980(fd, &len, 2);
        if (len > 0)
            sub_4BE980(fd, tmp, len);
        sub_4BE980(fd, &len, 2);
        if (len > 0)
            sub_4BE980(fd, tmp, len);
        sub_4BE980(fd, &len, 2);
        if (len > 0)
            sub_4BE980(fd, tmp, len);
    }
    sub_4BE980(fd, &len, 2);
    if (len > 0)
        sub_4BE980(fd, str_156c, len);
    str_156c[len] = 0;
    sub_4BE980(fd, &len, 2);
    if (len > 0)
        sub_4BE980(fd, str_164c, len);
    str_164c[len] = 0;
    sub_4BE980(fd, &len, 2);
    if (len > 0)
        sub_4BE980(fd, str_172c, len);
    str_172c[len] = 0;
    if (ver_18ec >= 1.09)
    {
        sub_4BE980(fd, &len, 2);
        if (len > 0)
            sub_4BE980(fd, str_180c, len);
        str_180c[len] = 0;
    }
    if (ver_18ec >= 1.1)
        obj_19f0 = new T4CD5C0Obj(fd, 0);
    else
        obj_19f0 = 0;
    for (i = 0; i < 16; i++)
    {
        sub_4BE980(fd, &len, 2);
        if (len > 0)
            sub_4BE980(fd, name_131c[i], len);
        name_131c[i][len] = 0;
    }
    for (i = 0; i < 16; i++)
    {
        sub_4BE980(fd, &len, 2);
        if (len > 0)
            sub_4BE980(fd, name_135c[i], len);
        name_135c[i][len] = 0;
    }
    if (ver_18ec >= 1.08)
        for (i = 0; i < 16; i++)
        {
            sub_4BE980(fd, &len, 2);
            if (len > 0)
                sub_4BE980(fd, name_139c[i], len);
            name_139c[i][len] = 0;
        }
    for (i = 0; i < 16; i++)
    {
        sub_4BE980(fd, &a_14ac[i], 4);
        sub_4BE980(fd, &a_14ec[i], 4);
        if (ver_18ec >= 1.08)
            sub_4BE980(fd, &a_152c[i], 4);
        a_13ec[i] = 0;
        a_142c[i] = 0;
        a_146c[i] = 0;
        if (ver_18ec >= 1.15f)
        {
            if (a_14ac[i] > 0)
            {
                a_13ec[i] = (char*)sub_5F8FF0(a_14ac[i], 1);
                sub_4BE980(fd, a_13ec[i], a_14ac[i]);
            }
            if (a_14ec[i] > 0)
            {
                a_142c[i] = (char*)sub_5F8FF0(a_14ec[i], 1);
                sub_4BE980(fd, a_142c[i], a_14ec[i]);
            }
            if (a_152c[i] > 0)
            {
                a_146c[i] = (char*)sub_5F8FF0(a_152c[i], 1);
                sub_4BE980(fd, a_146c[i], a_152c[i]);
            }
        }
    }
    if (ver_18ec >= 1.2f)
    {
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, &on_13dc[i], 1);
    }
    else
    {
        for (i = 0; i < 16; i++)
            on_13dc[i] = 0;
    }
    int dummy = 0;
    if (ver_18ec > 1.02f)
        sub_4BE980(fd, &dummy, 4);
    if (ver_18ec >= 1.16f)
    {
        for (i = 0; i < 16; i++)
        {
            if (ids_1010[i] >= 0)
            {
                g_game_6645c4->GetString_41C920(ids_1010[i], buf, 0xff);
                if (buf[0])
                    strcpy(rows_0d[i], buf);
            }
        }
        if (slots_1068[0] >= 0)
        {
            g_game_6645c4->GetString_41C920(slots_1068[0], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 0);
        }
        if (slots_1068[1] >= 0)
        {
            g_game_6645c4->GetString_41C920(slots_1068[1], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 1);
        }
        if (slots_1068[2] >= 0)
        {
            g_game_6645c4->GetString_41C920(slots_1068[2], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 2);
        }
        if (slots_1068[3] >= 0)
        {
            g_game_6645c4->GetString_41C920(slots_1068[3], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 3);
        }
        if (slots_1068[4] >= 0)
        {
            g_game_6645c4->GetString_41C920(slots_1068[4], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 4);
        }
    }
}
#pragma function(memset, strcpy)
#endif
#pragma function(memset)
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// 0x4CE010 — destructor body: delete the +0x04 helper, free the owned
// strings (+0x1054..+0x1064 when set, +0x1050 always), destroy and free the
// +0x19F0 object, then the six 16-entry string tables.
MATCH_FUNC(0x4CE010)
void RGE_Scenario::Dtor_4CE010()
{
    vtbl_00 = g_vt_623E5C;
    if (sub_04) {
        sub_04->Delete(1);
        sub_04 = 0;
    }
    if (str_1054)
        sub_5F90B0(str_1054);
    if (str_1058)
        sub_5F90B0(str_1058);
    if (str_105c)
        sub_5F90B0(str_105c);
    if (str_1060)
        sub_5F90B0(str_1060);
    if (str_1064)
        sub_5F90B0(str_1064);
    sub_5F90B0(str_1050);
    T623E5C19F0* o = obj_19f0;
    if (o) {
        o->Dtor_4A9CA0();
        sub_5F90B0(o);
        obj_19f0 = 0;
    }
    for (int i = 0; i < 16; i++) {
        sub_5F90B0(str_131c[i]);
        sub_5F90B0(str_135c[i]);
        sub_5F90B0(str_139c[i]);
        if (str_13ec[i])
            sub_5F90B0(str_13ec[i]);
        if (str_142c[i])
            sub_5F90B0(str_142c[i]);
        if (str_146c[i])
            sub_5F90B0(str_146c[i]);
    }
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x4CE130)
void RGE_Scenario::Reset_4CE130()
{
    char str1[0x20];
    char str2[0x20];
    g_game_6645c4->GetString_41C920(0xfae, str1, 0x1e);
    g_game_6645c4->GetString_41C920(0xfaf, str2, 0x1e);
    str_1054 = 0;
    str_1058 = 0;
    str_105c = 0;
    str_1060 = 0;
    str_1064 = 0;
    str_1050 = (char*)sub_5F8F60(0xe0);
    memset(str_1050, 0, 0xe0);
    strcpy(str_156c, str1);
    strcpy(str_164c, str1);
    strcpy(str_172c, str1);
    strcpy(str_180c, str1);
    for (int i = 0; i < 16; i++)
    {
        a_18f0[i] = 0;
        a_1930[i] = 0;
        a_1970[i] = 0;
        a_19b0[i] = 0;
        rows_0d[i][0] = 0;
        str_131c[i] = (char*)sub_5F8F60(0xe0);
        memset(str_131c[i], 0, 0xe0);
        strcpy(str_131c[i], str2);
        str_135c[i] = (char*)sub_5F8F60(0xe0);
        memset(str_135c[i], 0, 0xe0);
        strcpy(str_135c[i], str1);
        str_139c[i] = (char*)sub_5F8F60(0xe0);
        memset(str_139c[i], 0, 0xe0);
        strcpy(str_139c[i], (char*)0x65407c);
        b_13dc[i] = 1;
        str_13ec[i] = 0;
        str_142c[i] = 0;
        str_146c[i] = 0;
        len_14ac[i] = 0;
        len_14ec[i] = 0;
        len_152c[i] = 0;
    }
}
#pragma function(memset, strcpy)
#endif
#pragma function(memset)
#pragma intrinsic(strcpy)

// 0x4CE380 — copy s into the +0x1050 owned string; a null s writes an empty
// string through the existing buffer (no allocation).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CE380)
void S4CGetBulk::M_4CE380(char* s)
{
    if (s != 0)
        strcpy(str_1050, s);
    else
        *str_1050 = 0;
}
#pragma intrinsic(strcpy)

// 0x4CE3C0..0x4CE480 — copy s into one of the four inline name buffers (an
// empty string for a null s).
MATCH_FUNC(0x4CE3C0)
void S4CGetBulk::SetName156c_4CE3C0(char* s)
{
    if (s)
        strcpy(name_156c, s);
    else
        name_156c[0] = 0;
}

MATCH_FUNC(0x4CE400)
void S4CGetBulk::SetName164c_4CE400(char* s)
{
    if (s)
        strcpy(name_164c, s);
    else
        name_164c[0] = 0;
}

MATCH_FUNC(0x4CE440)
void S4CGetBulk::SetName172c_4CE440(char* s)
{
    if (s)
        strcpy(name_172c, s);
    else
        name_172c[0] = 0;
}

MATCH_FUNC(0x4CE480)
void S4CGetBulk::SetName180c_4CE480(char* s)
{
    if (s)
        strcpy(name_180c, s);
    else
        name_180c[0] = 0;
}
#pragma function(strcpy)
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x4CE4C0)
void S4CGetBulk::Set_4CE4C0(int index, unsigned char v)
{
    array_13dc[index] = v;
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// 0x4CE4E0 — copy s into the +0x139C[index] file-name buffer (empty for a
// null s); strip_ext == 1 cuts the last four characters (".scx").
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CE4E0)
void S4CGetBulk::SetFile_4CE4E0(int index, char* s, int strip_ext)
{
    if (s)
        strcpy(str_139c[index], s);
    else
        str_139c[index][0] = 0;
    if (strip_ext == 1)
        str_139c[index][strlen(s) - 4] = 0;
}
#pragma function(strcpy)
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x4CE550)
void S4CGetBulk::Set_4CE550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1930 + index * 4) = value;
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x4CE570)
void S4CGetBulk::Set_4CE570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1970 + index * 4) = value;
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// S4CE590: ui/S4CGetBulk.hpp
MATCH_FUNC(0x4CE590)
void S4CE590::Set_4CE590(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19b0 + index * 4) = value;
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// 0x4CE5B0 — copy s into the 0x100-byte row at +0x0D + index*0x100.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4CE5B0)
void S4CGetBulk::SetRow_4CE5B0(int index, char* s)
{
    memcpy((char*)this + 0xd + index * 0x100, s, strlen(s) + 1);
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4CE5F0)
void S4CGetBulk::SetRowId_4CE5F0(int index, int id)
{
    char buf[256];
    *(int*)((char*)this + 0x1010 + index * 4) = id;
    if (id > -1) {
        g_game_6645c4->GetString_41C920(id, buf, 0xff);
        if (strcmp(buf, "") != 0)
            SetRow_4CE5B0(index, buf);
    }
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CE680 — the first +0x1050 owned-string pointer.
MATCH_FUNC(0x4CE680)
int S4CGetBulk::Get_4CE680()
{
    return ((int)this->str_1050);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CE690 — the second +0x1054 owned-string pointer.
MATCH_FUNC(0x4CE690)
int S4CGetBulk::Get_4CE690()
{
    return ((int)this->str_1054);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CE6A0 — the first inline path buffer at +0x156c.
MATCH_FUNC(0x4CE6A0)
char* S4CGetBulk::Get_4CE6A0()
{
    return this->name_156c;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CE6B0 — the second inline path buffer at +0x164c.
MATCH_FUNC(0x4CE6B0)
char* S4CGetBulk::Get_4CE6B0()
{
    return this->name_164c;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CE6C0 — the third inline path buffer at +0x172c.
MATCH_FUNC(0x4CE6C0)
char* S4CGetBulk::Get_4CE6C0()
{
    return this->name_172c;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CE6D0 — the fourth inline path buffer at +0x180c.
MATCH_FUNC(0x4CE6D0)
char* S4CGetBulk::Get_4CE6D0()
{
    return this->name_180c;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
MATCH_FUNC(0x4CE6E0)
char* S4CGetBulk::AiFile_4CE6E0(int index, int build_list)
{
    if (g_game_6645c4->gameMode_1D8 == 7)
        return str_131c[index];
    return AiFileBody_4CE6E0(this, index, build_list);
}
#pragma function(strcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CE8D0)
char* S4CGetBulk::CityFile_4CE8D0(int index, int build_list)
{
    if (g_game_6645c4->gameMode_1D8 == 7)
        return str_135c[index];
    return CityFileBody_4CE8D0(this, index, build_list);
}
#pragma function(strcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4CEAD0)
float Get_4CEAD0()
{
    return g_623e70;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4CEAE0)
char S4CGetBulk::Get_4CEAE0(int index)
{
    return *((char*)this + 0x13dc + index);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CEAF0)
char* S4CGetBulk::RulesFile_4CEAF0(int index, int build_list)
{
    if (g_game_6645c4->gameMode_1D8 == 7)
        return str_139c[index];
    return RulesFileBody_4CEAF0(this, index, build_list);
}
#pragma function(strcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CECF0 — player's +0x18F0 type 1..5, 0 for anything else.
MATCH_FUNC(0x4CECF0)
int S4CGetBulk::Type_4CECF0(int player)
{
    if (player >= 0 && player < 9) {
        switch (type_18f0[player]) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 4;
        case 5:
            return 5;
        }
    }
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

MATCH_FUNC(0x4CED60)
char* C_cluster_4CED80::Ref_4CED60(int index)
{
    return (char*)this + 0xd + (index << 8);
}

MATCH_FUNC(0x4CED70)
int C_cluster_4CED80::Get_4CED70(int index)
{
    return *(int*)((char*)this + 0x1010 + index * 4);
}

MATCH_FUNC(0x4CED80)
int C_cluster_4CED80::Get_4CED80(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1930 + index * 4);
}

// S4CEDA0: ui/C_cluster_4CED80.hpp
MATCH_FUNC(0x4CEDA0)
int S4CEDA0::Get_4CEDA0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1970 + index * 4);
}

MATCH_FUNC(0x4CEDC0)
int C_cluster_4CED80::Get_4CEDC0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19b0 + index * 4);
}

MATCH_FUNC(0x4CEDE0)
void C_cluster_4CED80::M_4CEDE0()
{
    char* a = *(char**)((char*)this + 4);
    if (a != 0)
        ((C_vt62B024*)a)->Update_595FC0();
}

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4CEDF0)
void RGE_Scenario::Save_4CEDF0(int fd)
{
    int len;
    int i;
    int dummy;
    char path[0xe0];
    char bmp[0xe0];
    ver_18ec = Version_4CEAD0();
    sub_4BEBD0(fd, &ver_18ec, 4);
    for (i = 0; i < 16; i++)
        sub_4BEBD0(fd, rows_0d[i], 0x100);
    for (i = 0; i < 16; i++)
        sub_4BEBD0(fd, &ids_1010[i], 4);
    for (i = 0; i < 16; i++) {
        sub_4BEBD0(fd, &a_19b0[i], 4);
        sub_4BEBD0(fd, &a_1930[i], 4);
        sub_4BEBD0(fd, &a_1970[i], 4);
        sub_4BEBD0(fd, &a_18f0[i], 4);
    }
    sub_4BEBD0(fd, &flag_0c, 1);
    if (sub_04)
        sub_04->Save_595E70(fd);
    if (str_1050)
        len = strlen(str_1050);
    else
        len = 0;
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_1050, (short)len);
    sub_4BEBD0(fd, &slots_1068[0], 4);
    sub_4BEBD0(fd, &slots_1068[1], 4);
    sub_4BEBD0(fd, &slots_1068[2], 4);
    sub_4BEBD0(fd, &slots_1068[3], 4);
    sub_4BEBD0(fd, &slots_1068[4], 4);
    if (str_1054)
        len = strlen(str_1054) + 1;
    else
        len = 0;
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_1054, (short)len);
    if (str_1058)
        len = strlen(str_1058) + 1;
    else
        len = 0;
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_1058, (short)len);
    if (str_105c)
        len = strlen(str_105c) + 1;
    else
        len = 0;
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_105c, (short)len);
    if (str_1060)
        len = strlen(str_1060) + 1;
    else
        len = 0;
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_1060, (short)len);
    if (str_1064)
        len = strlen(str_1064) + 1;
    else
        len = 0;
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_1064, (short)len);
    len = strlen(str_156c);
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_156c, (short)len);
    len = strlen(str_164c);
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_164c, (short)len);
    len = strlen(str_172c);
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_172c, (short)len);
    len = strlen(str_180c);
    sub_4BEBD0(fd, &len, 2);
    if ((short)len > 0)
        sub_4BEBD0(fd, str_180c, (short)len);
    sub_5FCE14(bmp, "%s.bmp", str_180c);
    T623E5C19F0* o = new T623E5C19F0(bmp, -1, 0, 0, 0);
    if (obj_19f0 && !o->loaded_0) {
        delete o;
    } else {
        delete obj_19f0;
        obj_19f0 = o;
    }
    obj_19f0->Save_4A9D00(fd);
    for (i = 0; i < 16; i++) {
        len = strlen(str_131c[i]);
        sub_4BEBD0(fd, &len, 2);
        if ((short)len > 0)
            sub_4BEBD0(fd, str_131c[i], (short)len);
    }
    for (i = 0; i < 16; i++) {
        len = strlen(str_135c[i]);
        sub_4BEBD0(fd, &len, 2);
        if ((short)len > 0)
            sub_4BEBD0(fd, str_135c[i], (short)len);
    }
    if (ver_18ec >= 1.08)
        for (i = 0; i < 16; i++) {
            len = strlen(str_139c[i]);
            sub_4BEBD0(fd, &len, 2);
            if ((short)len > 0)
                sub_4BEBD0(fd, str_139c[i], (short)len);
        }
    for (i = 0; i < 16; i++) {
        if (str_131c[i]) {
            sub_5FCE14(path, "%s%s.ai", g_game_6645c4->progInfo_24->dir_156c, str_131c[i]);
            int fh = sub_5FDCD4(path, 0x8000);
            if (fh > -1) {
                sub_5FDFB5(fh, 0, 2);
                len_14ac[i] = sub_5FDFA4(fh);
                if (str_13ec[i])
                    sub_5F90B0(str_13ec[i]);
                str_13ec[i] = (char*)sub_5F8FF0(len_14ac[i], 1);
                sub_5FDFB5(fh, 0, 0);
                sub_5FDADE(fh, str_13ec[i], len_14ac[i]);
                sub_5FDA2B(fh);
            }
        }
        if (str_135c[i]) {
            sub_5FCE14(path, "%s%s.cty", g_game_6645c4->progInfo_24->dir_156c, str_135c[i]);
            int fh = sub_5FDCD4(path, 0x8000);
            if (fh > -1) {
                sub_5FDFB5(fh, 0, 2);
                len_14ec[i] = sub_5FDFA4(fh);
                if (str_142c[i])
                    sub_5F90B0(str_142c[i]);
                str_142c[i] = (char*)sub_5F8FF0(len_14ec[i], 1);
                sub_5FDFB5(fh, 0, 0);
                sub_5FDADE(fh, str_142c[i], len_14ec[i]);
                sub_5FDA2B(fh);
            }
        }
        if (str_139c[i]) {
            sub_5FCE14(path, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c, str_139c[i]);
            int fh = sub_5FDCD4(path, 0x8000);
            if (fh > -1) {
                sub_5FDFB5(fh, 0, 2);
                len_152c[i] = sub_5FDFA4(fh);
                if (str_146c[i])
                    sub_5F90B0(str_146c[i]);
                str_146c[i] = (char*)sub_5F8FF0(len_152c[i], 1);
                sub_5FDFB5(fh, 0, 0);
                sub_5FDADE(fh, str_146c[i], len_152c[i]);
                sub_5FDA2B(fh);
            }
        }
        sub_4BEBD0(fd, &len_14ac[i], 4);
        sub_4BEBD0(fd, &len_14ec[i], 4);
        if (ver_18ec >= 1.08)
            sub_4BEBD0(fd, &len_152c[i], 4);
        if (str_13ec[i])
            sub_4BEBD0(fd, str_13ec[i], len_14ac[i]);
        if (str_142c[i])
            sub_4BEBD0(fd, str_142c[i], len_14ec[i]);
        if (str_146c[i])
            sub_4BEBD0(fd, str_146c[i], len_152c[i]);
    }
    for (i = 0; i < 16; i++)
        sub_4BEBD0(fd, &b_13dc[i], 1);
    dummy = -99;
    sub_4BEBD0(fd, &dummy, 4);
}
#endif
#pragma intrinsic(strcpy)

// 0x4CF690 / 0x4CF6C0 — count the 16 players with 0x4CEDC0 set (and, for
// 0x4CF6C0, 0x4CED80 == 1).
MATCH_FUNC(0x4CF690)
int C_cluster_4CED80::CountActive_4CF690()
{
    int n = 0;
    for (int i = 0; i < 16; i++) {
        if (Get_4CEDC0(i))
            n++;
    }
    return n;
}

MATCH_FUNC(0x4CF6C0)
int C_cluster_4CED80::CountType1_4CF6C0()
{
    int n = 0;
    for (int i = 0; i < 16; i++) {
        if (Get_4CEDC0(i) && Get_4CED80(i) == 1)
            n++;
    }
    return n;
}

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4CF6F0)
char S4CGetBulk::Get_4CF6F0()
{
    return this->name_00[12];
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CF700 — set the +0x1054 owned string: an existing value is appended to,
// otherwise a fresh heap copy replaces it. The address of the field is passed.
MATCH_FUNC(0x4CF700)
void S4CGetBulk::M_4CF700(char* s)
{
    if (str_1054 == 0)
        sub_499C40(&str_1054, s);
    else
        sub_499BC0(&str_1054, str_1054, s);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4CF740)
void S4CGetBulk::SetStr_4CF740(char* s, int which)
{
    int n;
    char* copy;
    if (!s)
        n = 0;
    else
        n = strlen(s) + 1;
    if (n > 0)
        copy = (char*)sub_5F8FF0(n, 1);
    else
        copy = 0;
    memcpy(copy, s, n);
    switch (which) {
    case 0:
        if (str_1054)
            sub_5F90B0(str_1054);
        str_1054 = copy;
        return;
    case 1:
        if (str_1058)
            sub_5F90B0(str_1058);
        str_1058 = copy;
        return;
    case 2:
        if (!str_105c)
            sub_5F90B0(str_105c);
        str_105c = copy;
        return;
    case 3:
        if (str_1060)
            sub_5F90B0(str_1060);
        str_1060 = copy;
        return;
    case 4:
        if (str_1064)
            sub_5F90B0(str_1064);
        str_1064 = copy;
        return;
    }
    if (copy)
        sub_5F90B0(copy);
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CF870 — set string id `which` (+0x1068..+0x1078) and, for a valid id
// with a non-empty game string, store the string through 0x4CF740.
MATCH_FUNC(0x4CF870)
void S4CGetBulk::SetStrId_4CF870(int id, int which)
{
    char buf[0x1001] = "";
    switch (which) {
    case 0:
        str_id_1068[0] = id;
        if (id > -1) {
            g_game_6645c4->GetString_41C920(id, buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 0);
        }
        break;
    case 1:
        str_id_1068[1] = id;
        if (id > -1) {
            g_game_6645c4->GetString_41C920(id, buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 1);
        }
        break;
    case 2:
        str_id_1068[2] = id;
        if (id > -1) {
            g_game_6645c4->GetString_41C920(id, buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 2);
        }
        break;
    case 3:
        str_id_1068[3] = id;
        if (id > -1) {
            g_game_6645c4->GetString_41C920(id, buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 3);
        }
        break;
    case 4:
        str_id_1068[4] = id;
        if (id > -1) {
            g_game_6645c4->GetString_41C920(id, buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 4);
        }
        break;
    }
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CFA00 / 0x4CFA60 — owned string / string id `which` (0..4), else 0.
MATCH_FUNC(0x4CFA00)
char* S4CGetBulk::GetStr_4CFA00(int which)
{
    switch (which) {
    case 0:
        return str_1054;
    case 1:
        return str_1058;
    case 2:
        return str_105c;
    case 3:
        return str_1060;
    case 4:
        return str_1064;
    }
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4CFA60)
int S4CGetBulk::GetStrId_4CFA60(int which)
{
    switch (which) {
    case 0:
        return str_id_1068[0];
    case 1:
        return str_id_1068[1];
    case 2:
        return str_id_1068[2];
    case 3:
        return str_id_1068[3];
    case 4:
        return str_id_1068[4];
    }
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CFAC0 — copy a1 into the +0x00 name buffer, clear +0x104/+0x108.
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CFAC0)
char* S4CGetBulk::M_4CFAC0(char* a1)
{
    strcpy(name_00, a1);
    field_104 = 0;
    recs_108 = 0;
    return (char*)this;
}
#pragma function(strcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x4CFB00 — save the list (0x4CFB70), then delete every record object and
// free the record table.
MATCH_FUNC(0x4CFB00)
void S4CGetBulk::Close_4CFB00()
{
    Save_4CFB70();
    if (field_104 > 0) {
        for (int i = 0; i < field_104; i++) {
            if (recs_108[i].obj_04)
                recs_108[i].obj_04->Delete(1);
        }
        sub_5F90B0(recs_108);
        recs_108 = 0;
        field_104 = 0;
    }
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x4CFB70)
void S4CGetBulk::Save_4CFB70()
{
    int fd = sub_4BE7E0(name_00, 0x8301, 0x180);
    if (fd == -1)
        return;
    sub_4BE950(fd, &field_104, 4);
    for (int i = 0; i < field_104; i++) {
        sub_4BE950(fd, &recs_108[i].id_00, 4);
        sub_4BE950(fd, recs_108[i].name_08, 0x104);
        recs_108[i].obj_04->Save(fd);
    }
    sub_4BE860(fd);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)
