// C_vt623E5C — 4-slot class with vtable 0x623E5C (directly after C_vt623E50's
// 3-slot table): slot 0 0x407B80, slot 1 is the deleting dtor 0x4CD5A0 (dtor
// body 0x4CE010), slots 2-3 0x4237A0/0x4CEDF0.
#include "Function.hpp"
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
    void Reset_4CE130();
};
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
    Reset_4CE130();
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

class Td4ce010 {
public:
    void Other_4ce010();
};
MATCH_FUNC(0x4CD5A0)
C_vt623E5C* C_vt623E5C::D_4CD5A0(int flags)
{
    ((Td4ce010*)this)->Other_4ce010();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x4CD5C0 — load constructor (fd, owner): literal vtable, reset through
// 0x4CE130, then read the version float (+0x18EC) and the version-gated
// fields: player rows/ids/types, the +0x04 helper (0x595C20), the owned
// strings +0x1050..+0x1064, the four +0x156C names, the +0x19F0 object
// (0x4A9B30, ver >= 1.1), the three 16-entry name tables, the per-player data
// blocks, the +0x13DC flags; finally re-resolve the string ids (ver >= 1.16).
// local view kept: constructor (match.py needs the address in the class name).
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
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
    void Reset_4CE130();
    void SetStr_4CF740(char* s, int which);
};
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
    Reset_4CE130();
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
                g_6645c4->slot09_41C920(ids_1010[i], buf, 0xff);
                if (buf[0])
                    strcpy(rows_0d[i], buf);
            }
        }
        if (slots_1068[0] >= 0)
        {
            g_6645c4->slot09_41C920(slots_1068[0], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 0);
        }
        if (slots_1068[1] >= 0)
        {
            g_6645c4->slot09_41C920(slots_1068[1], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 1);
        }
        if (slots_1068[2] >= 0)
        {
            g_6645c4->slot09_41C920(slots_1068[2], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 2);
        }
        if (slots_1068[3] >= 0)
        {
            g_6645c4->slot09_41C920(slots_1068[3], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 3);
        }
        if (slots_1068[4] >= 0)
        {
            g_6645c4->slot09_41C920(slots_1068[4], buf, 0x1000);
            if (buf[0])
                SetStr_4CF740(buf, 4);
        }
    }
}
#pragma function(memset, strcpy)
#endif


#ifndef MATCHED_NATIVE
// 0x4CE130 — reset the sixteen player slots: fetch strings 0xFAE/0xFAF
// through the game object (slot +0x24), clear +0x1054..+0x1064, allocate the
// zeroed 0xE0-byte +0x1050 buffer, copy string 0xFAE into the four +0x156C
// names, then per slot clear the counters, the row name byte, allocate three
// 0xE0-byte names (0xFAF, 0xFAE, 0x65407C) and mark the slot enabled.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern void* __cdecl sub_5F8F60(int n);
class T623E5C_Players {
public:
    int vtbl_00;
    int sub_04;
    int owner_08;
    char flag_0c;
    char rows_0d[16][0x100];      // +0x0D
    char pad_100d[3];
    int ids_1010[16];             // +0x1010
    char* p_1050;                 // +0x1050
    int f_1054[5];                // +0x1054..+0x1064
    char pad_1068[0x131c - 0x1068];
    char* name_131c[16];          // +0x131C
    char* name_135c[16];          // +0x135C
    char* name_139c[16];          // +0x139C
    unsigned char on_13dc[16];    // +0x13DC
    int a_13ec[16];               // +0x13EC
    int a_142c[16];
    int a_146c[16];
    int a_14ac[16];
    int a_14ec[16];
    int a_152c[16];
    char str_156c[0xe0];          // +0x156C
    char str_164c[0xe0];
    char str_172c[0xe0];
    char str_180c[0xe0];          // ..+0x18EC
    int pad_18ec;
    int a_18f0[16];               // +0x18F0
    int a_1930[16];
    int a_1970[16];
    int a_19b0[16];               // ..+0x19F0
    void Reset_4CE130();
};
#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x4CE130)
void T623E5C_Players::Reset_4CE130()
{
    char str1[0x20];
    char str2[0x20];
    g_6645c4->slot09_41C920(0xfae, str1, 0x1e);
    g_6645c4->slot09_41C920(0xfaf, str2, 0x1e);
    f_1054[0] = 0;
    f_1054[1] = 0;
    f_1054[2] = 0;
    f_1054[3] = 0;
    f_1054[4] = 0;
    p_1050 = (char*)sub_5F8F60(0xe0);
    memset(p_1050, 0, 0xe0);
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
        name_131c[i] = (char*)sub_5F8F60(0xe0);
        memset(name_131c[i], 0, 0xe0);
        strcpy(name_131c[i], str2);
        name_135c[i] = (char*)sub_5F8F60(0xe0);
        memset(name_135c[i], 0, 0xe0);
        strcpy(name_135c[i], str1);
        name_139c[i] = (char*)sub_5F8F60(0xe0);
        memset(name_139c[i], 0, 0xe0);
        strcpy(name_139c[i], (char*)0x65407c);
        on_13dc[i] = 1;
        a_13ec[i] = 0;
        a_142c[i] = 0;
        a_146c[i] = 0;
        a_14ac[i] = 0;
        a_14ec[i] = 0;
        a_152c[i] = 0;
    }
}
#pragma function(memset, strcpy)
#endif

// 0x4CE010 — destructor body: delete the +0x04 helper, free the owned
// strings (+0x1054..+0x1064 when set, +0x1050 always), destroy and free the
// +0x19F0 object, then the six 16-entry string tables.
MATCH_FUNC(0x4CE010)
void C_vt623E5C::Dtor_4CE010()
{
    vtbl_00 = ADDR(0x623e5c);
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
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
MATCH_FUNC(0x4CEDF0)
void C_vt623E5C::Save_4CEDF0(int fd)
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
    if (obj_19f0 && !o->field_0) {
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
            sub_5FCE14(path, "%s%s.ai", (char*)g_6645c4->field_24 + 0x156c, str_131c[i]);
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
            sub_5FCE14(path, "%s%s.cty", (char*)g_6645c4->field_24 + 0x156c, str_135c[i]);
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
            sub_5FCE14(path, "%s%s.per", (char*)g_6645c4->field_24 + 0x156c, str_139c[i]);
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
