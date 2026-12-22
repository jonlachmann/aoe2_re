#include "S4CGetBulk.hpp"

// 0x499C40 — replace `*p` with a heap copy of s (freeing the old string).
extern void __cdecl sub_499C40(char** p, char* s);
// 0x499BC0 — append s to the existing string *p while preserving it.
extern void __cdecl sub_499BC0(char** p, char* old, char* s);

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


MATCH_FUNC(0x4CE4C0)
void S4CGetBulk::Set_4CE4C0(int index, unsigned char v)
{
    array_13dc[index] = v;
}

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

MATCH_FUNC(0x4CE550)
void S4CGetBulk::Set_4CE550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1930 + index * 4) = value;
}

MATCH_FUNC(0x4CE570)
void S4CGetBulk::Set_4CE570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1970 + index * 4) = value;
}

// S4CE590: ui/S4CGetBulk.hpp
MATCH_FUNC(0x4CE590)
void S4CE590::Set_4CE590(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19b0 + index * 4) = value;
}

// 0x4CE5B0 — copy s into the 0x100-byte row at +0x0D + index*0x100.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4CE5B0)
void S4CGetBulk::SetRow_4CE5B0(int index, char* s)
{
    memcpy((char*)this + 0xd + index * 0x100, s, strlen(s) + 1);
}
#pragma function(memcpy)

// 0x4CE5F0 — set row index's string id (+0x1010) and, for a valid id with a
// non-empty string, copy the game string into the row.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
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
MATCH_FUNC(0x4CE6E0)
char* S4CGetBulk::AiFile_4CE6E0(int index, int build_list)
{
    if (g_game_6645c4->gameMode_1D8 == 7)
        return str_131c[index];
    return AiFileBody_4CE6E0(this, index, build_list);
}
#pragma function(strcpy)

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
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CE8D0)
char* S4CGetBulk::CityFile_4CE8D0(int index, int build_list)
{
    if (g_game_6645c4->gameMode_1D8 == 7)
        return str_135c[index];
    return CityFileBody_4CE8D0(this, index, build_list);
}
#pragma function(strcpy)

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
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CEAF0)
char* S4CGetBulk::RulesFile_4CEAF0(int index, int build_list)
{
    if (g_game_6645c4->gameMode_1D8 == 7)
        return str_139c[index];
    return RulesFileBody_4CEAF0(this, index, build_list);
}
#pragma function(strcpy)

// 0x4CE680 — the first +0x1050 owned-string pointer.
MATCH_FUNC(0x4CE680)
int S4CGetBulk::Get_4CE680()
{
    return ((int)this->str_1050);
}

// 0x4CE690 — the second +0x1054 owned-string pointer.
MATCH_FUNC(0x4CE690)
int S4CGetBulk::Get_4CE690()
{
    return ((int)this->str_1054);
}

// 0x4CE6A0 — the first inline path buffer at +0x156c.
MATCH_FUNC(0x4CE6A0)
char* S4CGetBulk::Get_4CE6A0()
{
    return this->name_156c;
}

// 0x4CE6B0 — the second inline path buffer at +0x164c.
MATCH_FUNC(0x4CE6B0)
char* S4CGetBulk::Get_4CE6B0()
{
    return this->name_164c;
}

// 0x4CE6C0 — the third inline path buffer at +0x172c.
MATCH_FUNC(0x4CE6C0)
char* S4CGetBulk::Get_4CE6C0()
{
    return this->name_172c;
}

// 0x4CE6D0 — the fourth inline path buffer at +0x180c.
MATCH_FUNC(0x4CE6D0)
char* S4CGetBulk::Get_4CE6D0()
{
    return this->name_180c;
}

extern float g_623e70;

MATCH_FUNC(0x4CEAD0)
float Get_4CEAD0()
{
    return g_623e70;
}

MATCH_FUNC(0x4CEAE0)
char S4CGetBulk::Get_4CEAE0(int index)
{
    return *((char*)this + 0x13dc + index);
}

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

MATCH_FUNC(0x4CF6F0)
char S4CGetBulk::Get_4CF6F0()
{
    return this->name_00[12];
}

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

// 0x4CF740 — replace owned string `which` (0..4 = +0x1054..+0x1064) with a
// calloc'd copy of s (null for a null/empty s); the copy is freed again for
// an unknown index. Index 2 keeps the original's inverted free test.
extern "C" void* sub_5F8FF0(unsigned int n, int size);   // calloc
extern void __cdecl sub_5F90B0(void* p);                 // free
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

// 0x4CFB70 — write the list to the file named at +0x00: the count, then per
// record its id, its 0x104-byte name and the object's own save (slot 2).
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);   // open
extern void __cdecl sub_4BE950(int fd, void* data, int size);     // write
extern void __cdecl sub_4BE860(int fd);                           // close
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
