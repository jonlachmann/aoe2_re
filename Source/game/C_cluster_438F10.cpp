#include "C_cluster_438F10.hpp"
#include "matched_mem.h"

extern void __cdecl Free_5F90B0(void* p);

// 0x438F10 — free the 0x20-stride records at +0xE54 and then the array
// itself, clearing the +0xE58 count; a null array only clears the count.
MATCH_FUNC(0x438F10)
void C_cluster_438F10::M_438F10()
{
    if (field_E54 != 0)
    {
        for (int i = 0; i < field_E58; i++)
        {
            int p = (int)((R438F10*)field_E54)[i].field_0;
            if (p != 0)
                Free_5F90B0((void*)p);
            ((R438F10*)field_E54)[i].field_0 = 0;
        }
        Free_5F90B0((void*)field_E54);
        field_E54 = 0;
        field_E58 = 0;
    }
    else
    {
        field_E58 = 0;
    }
}

struct WIN32_FIND_DATAA_439030 {
    unsigned long dwFileAttributes;     // +0x00
    unsigned long ftCreationTime[2];    // +0x04
    unsigned long ftLastAccessTime[2];  // +0x0C
    unsigned long ftLastWriteTimeLo;    // +0x14
    unsigned long ftLastWriteTimeHi;    // +0x18
    unsigned long nFileSizeHigh;        // +0x1C
    unsigned long nFileSizeLow;         // +0x20
    unsigned long dwReserved0;          // +0x24
    unsigned long dwReserved1;          // +0x28
    char cFileName[260];                // +0x2C
    char cAlternateFileName[14];
};
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char*, WIN32_FIND_DATAA_439030*);
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(void*, WIN32_FIND_DATAA_439030*);
extern "C" __declspec(dllimport) int __stdcall FindClose(void*);

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);          // calloc
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
extern int __cdecl sub_5FCE14_14(char* dst, char* fmt,
    int, int, int, int, int, int, int, int, int, int, int, int);
extern int __cdecl sub_5FDCD4(char* a1, int a2, int a3);           // _open
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);           // _read
extern int __cdecl sub_5FDA2B(int a1);                             // _close

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// sub_438FA0 (VA 0x438FA0) - stdcall: copies a 16-byte (four dword) struct.
struct P438FA0 {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
};
MATCH_FUNC(0x438FA0)
extern "C" void __stdcall sub_438FA0(P438FA0* dst, P438FA0* src)
{
    *dst = *src;
}

// 0x438FD0 — format a 0x14-byte saved-game header into arg1 with the
// 0x6510E0 format: dword +0, words +4/+6, then bytes +8..+0x10.
MATCH_FUNC(0x438FD0)
void C_cluster_438F10::M_438FD0(char* dst, R438FD0Data* src)
{
    sub_5FCE14_14(dst, (char*)ADDR(0x6510e0), src->field_0,
                  src->field_4, src->field_6, src->field_8, src->field_9,
                  src->field_a, src->field_b, src->field_c, src->field_d,
                  src->field_e, src->field_f, src->field_10);
}

// 0x439030 — rebuild the saved-game list: clear it (0x438F10), count the
// "*.mgs" files in "c:\\" (when the app's +0xB44 flag is set) or the game's
// save directory (0x439610), then read each name, ftLastWriteTime and 16-byte
// header into a scratch array and selection-sort it into the +0xE54 array:
// each pass takes the newest remaining entry (zeroing its time) and stores
// it from the top index down, so the last index is the newest and index 0
// the oldest. Scratch names and array are freed afterwards.
//
// WIP: everything matches except the max-search inner loop. The original
// keeps the running unsigned __int64 max in edx:esi and loads each half of
// tmp[j].time_8 lazily into ebp (no CSE with the `t = tmp[j].time_8`
// reload); VC6 here CSEs both halves into ecx/edx, runs out of registers and
// spills t.lo to [esp+0x24] (frame 0x260 vs 0x258). Also field_E54[i]
// addresses come out [field+off] where the original has [off+field].
// Tried without effect: pointer walk vs index (both sides), inline compare
// helper, x temporary, signed/unsigned field/t mixes, FILETIME struct with
// unsigned __int64 casts, split hi/lo compare (fixes the frame, wrong shape),
// for vs do-while (do-while needed), cached count, i[field_E54],
// t < x / !(x <= t) / signed __int64 compare forms.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x439030)
void C_cluster_438F10::Scan_439030()
{
    int best = 0;
    unsigned __int64 t;
    int j;
    char path[260];
    WIN32_FIND_DATAA_439030 fd;
    int count = 0;

    M_438F10();
    if (((C_vt62C1E0*)ADDR(g_6645c4))->GetB44_421730())
        sub_5FCE14(path, "%s%s", "c:\\", "*.mgs");
    else
        sub_5FCE14(path, "%s%s", Dir_439610(), "*.mgs");

    void* h = FindFirstFileA(path, &fd);
    if (h != (void*)-1)
    {
        do
            count++;
        while (FindNextFileA(h, &fd));
    }
    FindClose(h);
    field_E58 = count;
    if (count == 0)
        return;

    R438F10* tmp = (R438F10*)sub_5F8FF0(count, 0x20);
    field_E54 = (R438F10*)sub_5F8FF0(count, 0x20);
    h = FindFirstFileA(path, &fd);
    if (h != (void*)-1)
    {
        R438F10* r = tmp;
        do
        {
            sub_5FCE14(path, "%s", fd.cFileName);
            r->field_0 = 0;
            r->field_0 = (char*)sub_5F8FF0(strlen(path) + 1, 1);
            strcpy(r->field_0, path);
            r->field_0[strlen(path)] = 0;
            ((unsigned long*)&r->time_8)[1] = fd.ftLastWriteTimeHi;
            ((unsigned long*)&r->time_8)[0] = fd.ftLastWriteTimeLo;
            if (((C_vt62C1E0*)ADDR(g_6645c4))->GetB44_421730())
                sub_5FCE14(path, "%s%s", "c:\\", fd.cFileName);
            else
                sub_5FCE14(path, "%s%s", Dir_439610(), fd.cFileName);
            int f = sub_5FDCD4(path, 0x8002, 0x180);   // _O_RDONLY | _O_BINARY
            if (f != -1)
                sub_5FDADE(f, &r->data_10, 0x10);
            sub_5FDA2B(f);
            if (!FindNextFileA(h, &fd))
                break;
            r++;
        } while (1);
    }
    FindClose(h);

    int i = field_E58 - 1;
    do
    {
        t = 0;
        for (j = 0; j < field_E58; j++)
        {
            if (tmp[j].time_8 > t)
            {
                t = tmp[j].time_8;
                best = j;
            }
        }
        field_E54[i].field_0 = 0;
        field_E54[i].field_0 = (char*)sub_5F8FF0(strlen(tmp[best].field_0) + 1, 1);
        strcpy(field_E54[i].field_0, tmp[best].field_0);
        field_E54[i].field_0[strlen(tmp[best].field_0)] = 0;
        field_E54[i].time_8 = tmp[best].time_8;
        Copy_438FA0(&field_E54[i].data_10, &tmp[best].data_10);
        tmp[best].time_8 = 0;
        i--;
    } while (i >= 0);

    for (j = 0; j < field_E58; j++)
        Free_5F90B0(tmp[j].field_0);
    Free_5F90B0(tmp);
}
