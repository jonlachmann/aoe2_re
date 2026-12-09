// C_cluster_4BEC90 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_4BEC90.hpp"

extern char g_662be0[];
extern void __cdecl sub_5FCB40(void* dst, void* src, int n);   // memcpy
extern int __cdecl sub_5FDCD4(char* path, int flags);           // _open
extern int __cdecl sub_5FDFB5(int fd, int off, int origin);    // _lseek
extern int __cdecl sub_5FDA2B(int fd);                          // _close
extern int __cdecl sub_5FDADE(int fd, void* buf, int n);       // _read

// 0x4BEC90 — ctor: reset, then copy the path.
MATCH_FUNC(0x4BEC90)
C_cluster_4BEC90::C_cluster_4BEC90(char* path)
{
    Reset_4BECC0();
    SetPath_4BECF0(path);
}


// 0x4BECB0 — return the flag at +0x105, forwarding when set.
class T4BEE10 {
public:
    char Other_4BEE10();
};
class S4BECB0 {
public:
    void M_4BECB0();
};
MATCH_FUNC(0x4BECB0)
void S4BECB0::M_4BECB0()
{
    if (*(char*)((char*)this + 0x105))
        ((T4BEE10*)this)->Other_4BEE10();
}

// 0x4BECC0 — clear the path and mark closed.
MATCH_FUNC(0x4BECC0)
void C_cluster_4BEC90::Reset_4BECC0()
{
    SetPath_4BECF0(g_662be0);
    fd_108 = -1;
    open_105 = 0;
    size_10c = 0;
}

// 0x4BECF0 — copy a non-null path (0x104 bytes) and terminate it.
MATCH_FUNC(0x4BECF0)
void C_cluster_4BEC90::SetPath_4BECF0(char* path)
{
    if (path)
    {
        sub_5FCB40(path_0, path, 0x104);
        term_104 = 0;
    }
}

// 0x4BED20 — close if open, set a new path and open it.
MATCH_FUNC(0x4BED20)
char C_cluster_4BEC90::Reopen_4BED20(char* path)
{
    if (open_105)
        Close_4BEE10();
    SetPath_4BECF0(path);
    return Open_4BED50();
}

// 0x4BED50 — open the path O_BINARY and measure its length (seek end, back to 0);
// already open rewinds instead.
MATCH_FUNC(0x4BED50)
char C_cluster_4BEC90::Open_4BED50()
{
    if (open_105)
    {
        Seek_4BEE60(0);
        return 1;
    }
    if (strlen(path_0) < 1)
        return 0;
    fd_108 = sub_5FDCD4(path_0, 0x8002);
    if (fd_108 == -1)
    {
        open_105 = 0;
        size_10c = -1;
        return 0;
    }
    size_10c = sub_5FDFB5(fd_108, 0, 2);
    if (size_10c == -1)
    {
        sub_5FDA2B(fd_108);
        open_105 = 0;
        fd_108 = -1;
        return 0;
    }
    sub_5FDFB5(fd_108, 0, 0);
    open_105 = 1;
    return 1;
}

// 0x4BEE10 — close the fd if open and reset the state.
MATCH_FUNC(0x4BEE10)
char C_cluster_4BEC90::Close_4BEE10()
{
    if (!open_105)
        return 0;
    if (fd_108 != -1)
        sub_5FDA2B(fd_108);
    open_105 = 0;
    fd_108 = -1;
    size_10c = -1;
    return 1;
}

// 0x4BEE60 — seek to an absolute offset; true when it landed there.
MATCH_FUNC(0x4BEE60)
bool C_cluster_4BEC90::Seek_4BEE60(int off)
{
    if (!open_105)
        return 0;
    if (fd_108 == -1)
        return 0;
    if (off < 0)
        return 0;
    int r = sub_5FDFB5(fd_108, off, 0);
    if (r == -1)
        return 0;
    if (r == off)
        return 1;
    return 0;
}

// 0x4BEEB0 — read exactly n bytes.
MATCH_FUNC(0x4BEEB0)
char C_cluster_4BEC90::Read_4BEEB0(void* buf, int n)
{
    if (open_105 && fd_108 != -1 && n > 0 && buf)
    {
        int r = sub_5FDADE(fd_108, buf, n);
        if (r > 0 && r == n)
            return 1;
    }
    return 0;
}

// 0x4BEF00 — does the file `path` exist (FindFirstFileA into the 0x73FCD8
// find-data block, then FindClose)? A miss runs the empty debug hook 0x4378C0.
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* name, void* data);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* h);
extern void __cdecl sub_4378C0(int a1, ...);
typedef void (__cdecl *Log0_4BEF00)();
extern char g_73fcd8[];
MATCH_FUNC(0x4BEF00)
char __cdecl sub_4BEF00(char* path)
{
    char ok = 0;
    if (path == 0)
        return 0;
    if (*path == 0)
        return 0;
    void* h = FindFirstFileA(path, g_73fcd8);
    if (h != (void*)-1 && FindClose(h))
        ok = 1;
    else
        ((Log0_4BEF00)sub_4378C0)();
    return ok;
}
