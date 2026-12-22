#include "C_cluster_4BE3B0.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include <string.h>
#include "matched_mem.h"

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
        node->header_8 = (T4BE3B0Record*)view;
    }
    else
    {
        node->field_4 = fd;
        node->field_0 = 0;
        sub_5FDFB5(fd, 0, 1);
        if (sub_5FDADE(fd, &hdr, 0x40) != 0x40)
            return;
        node->header_8 = (T4BE3B0Record*)sub_5F8F80(hdr.first_3c);
        sub_5FDFB5(fd, 0, 0);
        if (sub_5FDADE(fd, node->header_8, hdr.first_3c) != hdr.first_3c)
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
    if (strcmp(node->header_8->ftype_2c, ftype) == 0)
        sub_5FF7F0(node->header_8->version_28, "1.00", 4);
}


// 0x4BE300 — unregister the DRS archive `name`: unlink its node from the
// 0x73FACC list, free a loaded (non-mapped) record, close the file handle,
// unmap a mapped view and free the node.
extern void __cdecl sub_5F90B0(void* p);
extern int __cdecl sub_5FDA2B(int a1);                                // _close
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void* p);
MATCH_FUNC(0x4BE300)
void __cdecl sub_4BE300(char* name)
{
    T4BE3B0Node* prev = 0;
    for (T4BE3B0Node* n = g_73facc; n; n = n->next_c)
    {
        if (strcmp(name, n->name_10) == 0)
        {
            if (n->field_0 == 0)
                sub_5F90B0(n->header_8);
            if (prev)
                prev->next_c = n->next_c;
            else
                g_73facc = n->next_c;
            if (n->field_4 != -1)
                sub_5FDA2B(n->field_4);
            if (n->field_0)
                UnmapViewOfFile((void*)n->field_0);
            sub_5F90B0(n);
            return;
        }
        prev = n;
    }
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
        T4BE3B0Record* rec = node->header_8;
        for (int i = 0; i < rec->tableCount_38; i++)
        {
            if (rec->tables_40[i].type_0 == a1)
            {
                T4BE3B0Sub* sub =
                    (T4BE3B0Sub*)((char*)rec + rec->tables_40[i].offset_4);
                for (int k = 0; k < rec->tables_40[i].count_8; k++)
                {
                    if (sub[k].id_0 == a2)
                    {
                        *a3 = node->field_4;
                        *a4 = sub[k].offset_4;
                        *a5 = node->field_0;
                        *a6 = sub[k].size_8;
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

// 0x4BE490 — locate a resource through the matched 0x4BE3B0 lookup, which
// fills (fd, pos, inline, size) into the dead parameter slots. Inline hit:
// *a3 = 0, return pos + inline. Otherwise *a3 = 1, allocate size bytes
// (0x5F8F80), _lseek(fd, pos, 0) and _read(fd, p, size); return p only when
// the read returned size. *a4 receives size on both hit paths.
extern int __cdecl sub_4BE3B0(int a1, int a2, int* a3, int* a4, int* a5,
                              int* a6);
extern int __cdecl sub_5FDFB5(int a1, int a2, int a3);
extern int __cdecl sub_5FDADE(int a1, int a2, int a3);

MATCH_FUNC(0x4BE490)
int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4)
{
    int fd, pos, inl, size;
    int p;
    *a3 = -1;
    *a4 = 0;
    if (!sub_4BE3B0(a1, a2, &fd, &pos, &inl, &size))
        return 0;
    if (inl)
    {
        *a3 = 0;
        p = pos + inl;
        *a4 = size;
    }
    else
    {
        *a3 = 1;
        p = (int)sub_5F8F80(size);
        *a4 = size;
        if (!p)
            return p;
        sub_5FDFB5(fd, pos, 0);
        if (sub_5FDADE(fd, p, size) != size)
            return 0;
    }
    return p;
}

extern void __cdecl sub_5F90B0(void* p);
// 0x4BE550 — extract a resource to a temp file: locate it through 0x4BE490,
// build a temp name (GetTempPathA, falling back to 0x6539A8) with
// GetTempFileNameA into `name`, fopen it into *out, write the record and
// rewind; an allocated record is freed. Returns whether the file opened.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathA(unsigned long n, char* buf);
extern "C" __declspec(dllimport) unsigned int __stdcall GetTempFileNameA(const char* path,
    const char* prefix, unsigned int unique, char* name);
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FFC19(void* buf, int size, int count, void* f);
extern int __cdecl sub_5FFB8D(void* f, int offset, int origin);
MATCH_FUNC(0x4BE550)
int __cdecl sub_4BE550(int tag, int id, char* name, void** out)
{
    int flag;
    int size;
    char path[260];
    *out = 0;
    int p = sub_4BE490(tag, id, &flag, &size);
    if (!p)
        return p;
    if (!GetTempPathA(0x104, path))
        strcpy(path, g_str_x_6539A8);
    if (GetTempFileNameA(path, g_str_temp_6539A0, 0, name))
    {
        *out = sub_5FCE01(name, g_str_wb_65399C);
        if (*out && size > 0)
        {
            sub_5FFC19((void*)p, size, 1, *out);
            sub_5FFB8D(*out, 0, 0);
        }
    }
    if (flag == 1)
        sub_5F90B0((void*)p);
    return *out != 0;
}

// 0x4BE650 — load one animation resource: locate the record through
// 0x4BE490(tag,id,&tag,&id); if found, fopen the name (0x5FCE01), and when
// id > 0 read id bytes into the record (0x5FFC19) and rewind (0x5FFB8D),
// then fclose. tag == 1 frees the record; returns whether the file opened.
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose
extern int __cdecl sub_5FFC19(void* buf, int size, int count, void* f);
extern int __cdecl sub_5FFB8D(void* f, int offset, int origin);

MATCH_FUNC(0x4BE650)
int __cdecl sub_4BE650(int tag, int id, char* name)
{
    int p = sub_4BE490(tag, id, &tag, &id);
    void* f;
    if (!p)
        return p;
    f = sub_5FCE01(name, g_str_wb_65399C);
    if (!f)
        goto release;
    if (id > 0)
    {
        sub_5FFC19((void*)p, id, 1, f);
        sub_5FFB8D(f, 0, 0);
    }
    sub_5FCD00(f);
release:
    if (tag == 1)
        sub_5F90B0((void*)p);
    return f != 0;
}

// 0x4BE6D0 — guarded indirect call through the global 0x61C11C function pointer.
extern int (__stdcall* g_61C11C)(int a1, int a2, int a3);
MATCH_FUNC(0x4BE6D0)
int __cdecl sub_4BE6D0(int a1, int a2)
{
    if (a1 && a2 > 0)
        return g_61C11C(a1, a2, 0x4000);
    return 0;
}

// 0x4BE700 — attach an already-open handle (fd, size) to the 0x73FE18 read
// cache: mode 2, a fresh 0x10000-byte buffer, zeroed counters. Returns fd.
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);   // calloc
extern unsigned char g_73fe30;
extern int g_73fe28;
extern int g_73fe34;
extern int g_73fe2c;
extern int g_73fe38;
extern int g_73fe24;
extern int g_73fe1c;
extern int g_73fe3c;
MATCH_FUNC(0x4BE700)
int __cdecl sub_4BE700(int fd, int size)
{
    if (fd < 0)
        return fd;
    g_73fe30 = 2;
    g_73fe28 = 0;
    void* h = sub_5F8FF0(0x10000, 1);
    g_73fe34 = (int)h;
    g_73fe2c = (int)h;
    g_73fe38 = 0;
    g_73fe24 = 0;
    g_73fe1c = fd;
    g_73fe3c = size;
    return fd;
}

// 0x4BE760 — allocate the +0x73FE18..+0x73FE3C global table: reserve a1/a2
// bytes, install the two 0x10000-byte blocks, zero the counters and return the
// allocation size (also on failure).
extern int __cdecl sub_5FDCD4(int a1, int a2);
extern int __cdecl sub_5FDFB5(int a1, int a2, int a3);
extern int __cdecl sub_5FDFA4(int a1);
extern unsigned char g_73fe30;
extern int g_73fe28;
extern int g_73fe34;
extern int g_73fe2c;
extern int g_73fe38;
extern int g_73fe24;
extern int g_73fe1c;
extern int g_73fe3c;
extern int g_73fe18;

MATCH_FUNC(0x4BE760)
int __cdecl sub_4BE760(int a1, int a2)
{
    int r = sub_5FDCD4(a1, a2);
    if (r < 0)
        return r;
    g_73fe30 = 2;
    g_73fe28 = 0;
    void* h = sub_5F8FF0(0x10000, 1);
    g_73fe34 = (int)h;
    g_73fe2c = (int)h;
    g_73fe38 = 0;
    g_73fe24 = 0;
    g_73fe1c = r;
    sub_5FDFB5(r, 0, 2);
    int v = sub_5FDFA4(r);
    g_73fe3c = v;
    g_73fe18 = 0;
    sub_5FDFB5(r, 0, 0);
    return r;
}

// 0x4BE7E0 — 0x4BE760 with the three-argument _open (path, flags, mode).
extern int __cdecl sub_5FDCD4(int a1, int a2, int a3);
MATCH_FUNC(0x4BE7E0)
int __cdecl sub_4BE7E0(int a1, int a2, int a3)
{
    int r = sub_5FDCD4(a1, a2, a3);
    if (r < 0)
        return r;
    g_73fe30 = 2;
    g_73fe28 = 0;
    void* h = sub_5F8FF0(0x10000, 1);
    g_73fe34 = (int)h;
    g_73fe2c = (int)h;
    g_73fe38 = 0;
    g_73fe24 = 0;
    g_73fe1c = r;
    sub_5FDFB5(r, 0, 2);
    int v = sub_5FDFA4(r);
    g_73fe3c = v;
    g_73fe18 = 0;
    sub_5FDFB5(r, 0, 0);
    return r;
}

// 0x4BE860 — close/clean the 0x73FE18 file cache: when the ready byte is 1 and
// the +0x24 handle is live, run the 0x440F90(handle,0,0,1) probe (a result of 2
// marks +0x40), release through 0x4437F0, set +0x1C to -1 and free the three
// +0x24/+0x34/+0x38 blocks, then hand `a1` to 0x5FDA2B and return its result.
extern int __cdecl sub_440F90(int a1, int a2, int a3, int a4);
extern int __cdecl sub_5F90B0(int a1);   // overload: int-handle callers
extern int __cdecl sub_5FDA2B(int a1);
extern void __cdecl sub_4437F0(int a1);

MATCH_FUNC(0x4BE860)
int __cdecl sub_4BE860(int a1)
{
    extern unsigned char g_73fe30;
    extern int g_73fe24;
    extern int g_73fe34;
    extern int g_73fe38;
    extern int g_73fe1c;
    if (a1 >= 0)
    {
        if (g_73fe30 == 1 && g_73fe24 != 0)
        {
            int r = sub_440F90(g_73fe24, 0, 0, 1);
            if (r == 2)
                g_73fe40 = 1;
            sub_4437F0(g_73fe24);
        }
        g_73fe1c = -1;
        if (g_73fe34 != 0)
        {
            sub_5F90B0(g_73fe34);
            g_73fe34 = 0;
        }
        if (g_73fe24 != 0)
        {
            sub_5F90B0(g_73fe24);
            g_73fe24 = 0;
        }
        if (g_73fe38 != 0)
        {
            sub_5F90B0(g_73fe38);
            g_73fe38 = 0;
        }
        return sub_5FDA2B(a1);
    }
    return a1;
}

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
void __cdecl sub_4BE980(int fd, void* buf, int n)
{
    char* dst = (char*)buf;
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
        sub_5FDADE(fd, g_73fe38, g_73fe3c);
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

// 0x4BEBD0 — write n bytes to the cached file fd. Uncompressed mode: plain
// _write (nonpositive result sets the 0x73FE40 error flag). Compressed mode:
// on first use (0x73FE30 != 1) allocate the deflate state and open the stream
// (0x443810, output through 0x4BEBA0 in 64 KiB blocks), then deflate buf
// (0x440F90); result 2 sets the error flag.
extern int __cdecl sub_443960();
extern void __cdecl sub_443810(int state, int level, int a3, int a4, int out, int outlen,
                               int (__cdecl* flush)(void*, int));
extern int __cdecl sub_440F90(int state, void* buf, int n, int flush);
MATCH_FUNC(0x4BEBD0)
void __cdecl sub_4BEBD0(int fd, void* buf, int n)
{
    if (g_6539ac == 0)
    {
        if (fd < 0 || fd != g_73fe1c)
            return;
        if (sub_5FE04F(fd, buf, n) <= 0)
            g_73fe40 = 1;
        return;
    }
    if (fd < 0 || fd != g_73fe1c)
        return;
    if (g_73fe30 != 1)
    {
        g_73fe30 = 1;
        int size = sub_443960();
        g_73fe24 = (int)sub_5F8FF0(size, 1);
        sub_443810(g_73fe24, 0x4b, 2, 1, g_73fe34, 0x10000, sub_4BEBA0);
    }
    if (sub_440F90(g_73fe24, buf, n, 0) == 2)
        g_73fe40 = 1;
}
