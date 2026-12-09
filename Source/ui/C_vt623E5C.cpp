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
