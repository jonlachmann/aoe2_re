// C_cluster_422460 — campaign file object (see header).
#include "game/C_cluster_422460.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>

typedef int (__cdecl* Sprintf2_422460)(char* buf, const char* fmt, const char* a, const char* b);
typedef int (__cdecl* Open2_422460)(const char* path, int flags);
typedef int (__cdecl* Open3_422460)(const char* path, int flags, int mode);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, ...);
extern "C" int sub_5FDADE(int fh, void* buf, int n);
extern "C" int sub_5FE04F(int fh, void* buf, int n);
extern "C" int sub_5FDFB5(int fh, int off, int whence);
extern "C" int sub_5FDFA4(int fh);
extern "C" void sub_5FDA2B(int fh);
extern "C" void* sub_5F8FF0(int n, int size);
extern "C" void sub_5F90B0(void* p);
extern "C" void sub_4BE700(int fh, int size);
extern "C" void sub_499C40(char** dst, const char* src);

#define SPRINTF_422460 ((Sprintf2_422460)sub_5FCE14)
#define OPEN2_422460 ((Open2_422460)sub_5FDCD4)
#define OPEN3_422460 ((Open3_422460)sub_5FDCD4)

MATCH_FUNC(0x422460)
C_cluster_422460* C_cluster_422460::Init_422460(const char* fname)
{
    SPRINTF_422460(path_10c, "%s%s", (char*)g_6645c4->field_24 + 0xe49, fname);
    int fd = OPEN2_422460(path_10c, 0x8000);
    if (fd >= 0) {
        sub_5FDADE(fd, this, 0x108);
        if (count_104 > 0) {
            entries_108 = (S422460Entry*)sub_5F8FF0(count_104, 0x208);
            sub_5FDADE(fd, entries_108, count_104 * 0x208);
        } else {
            entries_108 = 0;
        }
        sub_5FDA2B(fd);
    } else {
        strcpy(name_4, "FILE NOT FOUND");
        count_104 = 0;
        *(int*)version_0 = 0;
        entries_108 = 0;
    }
    return this;
}

MATCH_FUNC(0x422560)
C_cluster_422460* C_cluster_422460::Init_422560(const char* fname, const char* title, int count,
                                                 char** files, char** names)
{
    SPRINTF_422460(path_10c, "%s%s", (char*)g_6645c4->field_24 + 0xe49, fname);
    memcpy(version_0, "1.00", 4);
    strcpy(name_4, title);
    count_104 = count;
    if (count > 0) {
        entries_108 = (S422460Entry*)sub_5F8FF0(count, 0x208);
        for (int i = 0; i < count; i++) {
            strcpy(entries_108[i].name_8, names[i]);
            strcpy(entries_108[i].file_107, files[i]);
        }
    } else {
        entries_108 = 0;
    }
    Save_4226A0();
    return this;
}

MATCH_FUNC(0x4226A0)
void C_cluster_422460::Save_4226A0()
{
    char buf[300];
    int fd = OPEN3_422460(path_10c, 0x8301, 0x180);
    if (fd < 0)
        return;
    sub_5FE04F(fd, this, 0x108);
    if (count_104 > 0) {
        sub_5FE04F(fd, entries_108, count_104 * 0x208);
        int offset = count_104 * 0x208 + 0x108;
        for (int i = 0; i < count_104; i++) {
            SPRINTF_422460(buf, "%s%s", (char*)g_6645c4->field_24 + 0xd44, entries_108[i].file_107);
            int f = OPEN2_422460(buf, 0x8000);
            if (f > -1) {
                sub_5FDFB5(f, 0, 2);
                int size = sub_5FDFA4(f);
                void* data = sub_5F8FF0(size, 1);
                sub_5FDFB5(f, 0, 0);
                sub_5FDADE(f, data, size);
                sub_5FE04F(fd, data, size);
                entries_108[i].offset_4 = offset;
                entries_108[i].size_0 = size;
                offset += size;
                sub_5F90B0(data);
                sub_5FDA2B(f);
            }
        }
        sub_5FDFB5(fd, 0x108, 0);
        sub_5FE04F(fd, entries_108, count_104 * 0x208);
    }
    sub_5FDA2B(fd);
}

MATCH_FUNC(0x422860)
int C_cluster_422460::OpenEntry_422860(int index)
{
    if (index >= 0 && index < count_104) {
        int fd = OPEN2_422460(path_10c, 0x8000);
        if (fd >= 0) {
            sub_5FDFB5(fd, entries_108[index].offset_4, 0);
            sub_4BE700(fd, entries_108[index].size_0);
            return fd;
        }
    }
    return -1;
}

// 0x4228E0 — the campaign title (+0x04).
MATCH_FUNC(0x4228E0)
char* C_cluster_422460::Name_4228E0()
{
    return name_4;
}

MATCH_FUNC(0x4228F0)
int C_cluster_422460::GetNames_4228F0(char*** out)
{
    *out = (char**)sub_5F8FF0(count_104, 4);
    for (int i = 0; i < count_104; i++)
        sub_499C40(&(*out)[i], entries_108[i].name_8);
    return count_104;
}

// 0x422960 — entry i's display name (entries_108[i].name_8).
MATCH_FUNC(0x422960)
char* C_cluster_422460::EntryName_422960(int index)
{
    return entries_108[index].name_8;
}
