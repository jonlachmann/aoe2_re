#include "C_cluster_4BE3B0.hpp"
#include <string.h>

extern T4BE3B0Node* g_73facc;

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned long access,
    unsigned long share, void* sa, unsigned long disp, unsigned long flags, void* tmpl);
extern "C" __declspec(dllimport) void* __stdcall CreateFileMappingA(void* file, void* sa,
    unsigned long prot, unsigned long hi, unsigned long lo, const char* name);
extern "C" __declspec(dllimport) void* __stdcall MapViewOfFile(void* map, unsigned long access,
    unsigned long hi, unsigned long lo, unsigned long n);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
extern int __cdecl sub_5FDCD4(char* path, int flags);                  // _open
extern void* __cdecl sub_5F8F80(int size);                            // malloc
extern int __cdecl sub_5FDFB5(int fd, int off, int origin);           // _lseek
extern int __cdecl sub_5FDADE(int fd, void* buf, int n);              // _read
extern char* __cdecl sub_5FF7F0(char* dst, const char* src, int n);   // strncpy

struct TDrsHeader4BE0F0 {
    char pad_00[0x3c];
    int first_3c;                 // +0x3C end of the table area
};

// 0x4BE0F0 — register a DRS archive: path = dir + name. use_file == 0 maps
// the whole file (CreateFile/CreateFileMapping/MapViewOfFile) and the node's
// inline base and record both point at the view (fd -1). Otherwise _open it
// O_BINARY, read the 0x40-byte header and load the table area (header +0x3C
// bytes) from offset 0 into a malloc'd record. The 0x114-byte node is appended
// to the 0x73FACC list; a record whose file type matches `ftype` gets its
// version patched to "1.00".
MATCH_FUNC(0x4BE0F0)
void __cdecl sub_4BE0F0(char* name, char* ftype, char* dir, int use_file)
{
    void* view = 0;
    int fd = -1;
    TDrsHeader4BE0F0 hdr;
    char path[260];
    sub_5FCE14(path, "%s%s", dir, name);
    if (use_file == 0)
    {
        void* f = CreateFileA(path, 0x80000000, 1, 0, 4, 0x80, 0);
        if (f == (void*)-1)
            return;
        void* m = CreateFileMappingA(f, 0, 2, 0, 0, 0);
        CloseHandle(f);
        if (m == 0)
            return;
        view = MapViewOfFile(m, 4, 0, 0, 0);
        if (view == 0)
            return;
        CloseHandle(m);
    }
    else
    {
        fd = sub_5FDCD4(path, 0x8000);
        if (fd == -1)
            return;
    }
    T4BE3B0Node* node = (T4BE3B0Node*)sub_5F8F80(sizeof(T4BE3B0Node));
    if (node == 0)
        return;
    strcpy(node->name_10, name);
    node->next_c = 0;
    if (use_file == 0)
    {
        node->field_4 = -1;
        node->field_0 = (int)view;
        node->field_8 = (T4BE3B0Record*)view;
    }
    else
    {
        node->field_4 = fd;
        node->field_0 = 0;
        sub_5FDFB5(fd, 0, 1);
        if (sub_5FDADE(fd, &hdr, 0x40) != 0x40)
            return;
        node->field_8 = (T4BE3B0Record*)sub_5F8F80(hdr.first_3c);
        sub_5FDFB5(fd, 0, 0);
        if (sub_5FDADE(fd, node->field_8, hdr.first_3c) != hdr.first_3c)
            return;
    }
    if (g_73facc == 0)
        g_73facc = node;
    else
    {
        T4BE3B0Node* p = g_73facc;
        while (p->next_c != 0)
            p = p->next_c;
        p->next_c = node;
    }
    if (strcmp(node->field_8->ftype_2c, ftype) == 0)
        sub_5FF7F0(node->field_8->version_28, "1.00", 4);
}


// 0x4BE3B0 — walk the 0x73FACC node list and search each node's inline record
// entry table for a1 then each entry's record-relative sub-array for a2.
// Outputs start at -1/0; a hit writes node keys and sub-entry fields and
// returns 1. The head load sits before the output stores in the source.
MATCH_FUNC(0x4BE3B0)
int __cdecl sub_4BE3B0(int a1, int a2, int* a3, int* a4, int* a5, int* a6)
{
    T4BE3B0Node* node = g_73facc;
    *a3 = -1;
    *a4 = 0;
    *a5 = 0;
    *a6 = 0;
    for (; node != 0; node = node->next_c)
    {
        T4BE3B0Record* rec = node->field_8;
        for (int i = 0; i < rec->field_38; i++)
        {
            if (rec->field_40[i].field_0 == a1)
            {
                T4BE3B0Sub* sub =
                    (T4BE3B0Sub*)((char*)rec + rec->field_40[i].field_4);
                for (int k = 0; k < rec->field_40[i].field_8; k++)
                {
                    if (sub[k].field_0 == a2)
                    {
                        *a3 = node->field_4;
                        *a4 = sub[k].field_4;
                        *a5 = node->field_0;
                        *a6 = sub[k].field_8;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

extern void* __cdecl sub_5F8FF0(int n, int size);                     // calloc
extern int __cdecl sub_5ED915();
extern int __cdecl sub_5ED91B(int src, int srcoff, int* srclen, int dst, int dstoff,
                              int* dstlen, int work, int flag);
extern int g_6539ac;
extern int g_6539b0;
extern int g_73fe18;
extern int g_73fe1c;
extern int g_73fe20;
extern int g_73fe24;
extern int g_73fe28;
extern int g_73fe2c;
extern unsigned char g_73fe30;
extern int g_73fe34;
extern int g_73fe38;
extern int g_73fe3c;
extern int g_73fe40;
extern int __cdecl sub_5FE04F(int fd, void* buf, int n);              // _write

// 0x4BE920 — plain _read of n bytes and drop the 0x73FE3C remaining count
// (no compressed-mode handling).
MATCH_FUNC(0x4BE920)
void __cdecl sub_4BE920(int fd, void* buf, int n)
{
    if (fd < 0)
        return;
    sub_5FDADE(fd, buf, n);
    g_73fe3c -= n;
}

// 0x4BE950 — plain _write of n bytes; a nonpositive result sets the
// 0x73FE40 error flag.
MATCH_FUNC(0x4BE950)
void __cdecl sub_4BE950(int fd, void* buf, int n)
{
    if (fd < 0)
        return;
    if (sub_5FE04F(fd, buf, n) <= 0)
        g_73fe40 = 1;
}

// 0x4BEBA0 — _write on the cached file 0x73FE1C and the same error flag;
// returns 0.
MATCH_FUNC(0x4BEBA0)
int __cdecl sub_4BEBA0(void* buf, int n)
{
    if (sub_5FE04F(g_73fe1c, buf, n) <= 0)
        g_73fe40 = 1;
    return 0;
}

// 0x4BE980 — read n bytes from the cached file fd into buf. Uncompressed
// mode (0x6539AC == 0): plain _read, advance the 0x73FE18 position and drop
// the 0x73FE3C remaining count; a position crossing the 0x6539B0 watch value
// hits a debug int3. Compressed mode: on first use (0x73FE30) allocate the
// work/input buffers, read the whole stream and inflate the first 64 KiB
// block (0x5ED91B); then copy from the 0x73FE34 output window, inflating the
// next block each time the 0x10000-byte window is exhausted.
MATCH_FUNC(0x4BE980)
void __cdecl sub_4BE980(int fd, char* buf, int n)
{
    char* dst = buf;
    if (g_6539ac == 0)
    {
        if (fd < 0 || fd != g_73fe1c)
            return;
        sub_5FDADE(fd, buf, n);
        g_73fe3c -= n;
        g_73fe18 += n;
        if (g_73fe18 > g_6539b0 && g_73fe18 <= g_6539b0 + n)
        {
#ifdef MATCHED_NATIVE
            __builtin_trap();
#else
            __asm int 3
#endif
        }
        return;
    }
    if (fd < 0 || fd != g_73fe1c)
        return;
    int srclen;
    int dstlen;
    if (g_73fe30)
    {
        int work = sub_5ED915();
        g_73fe24 = (int)sub_5F8FF0(work, 1);
        g_73fe38 = (int)sub_5F8FF0(g_73fe3c, 1);
        sub_5FDADE(fd, (void*)g_73fe38, g_73fe3c);
        srclen = g_73fe3c;
        g_73fe20 = 0;
        dstlen = 0x10000;
        sub_5ED91B(g_73fe38, g_73fe20, &srclen, g_73fe34, 0, &dstlen, g_73fe24, 1);
        g_73fe20 += srclen;
        g_73fe30 = 0;
    }
    while (g_73fe28 + n >= 0x10000)
    {
        int chunk = 0x10000 - g_73fe28;
        memcpy(dst, (void*)g_73fe2c, chunk);
        srclen = g_73fe3c;
        dstlen = 0x10000;
        sub_5ED91B(g_73fe38, g_73fe20, &srclen, g_73fe34, 0, &dstlen, g_73fe24, 1);
        g_73fe20 += srclen;
        g_73fe28 = 0;
        n -= chunk;
        dst += chunk;
        g_73fe2c = g_73fe34;
    }
    if (n > 0)
    {
        memcpy(dst, (void*)g_73fe2c, n);
        g_73fe28 += n;
        g_73fe2c += n;
    }
}
