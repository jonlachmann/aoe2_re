// tlocaladdresslist.cpp: TU044 of the original link order (0x423670-0x423A70), low confidence; name: inferred: core nv:0x423670 TLocalAddressList.
// Classes: nv:0x423670; Winsock local address list
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_423670.cpp, Source/ui/C_TRIBE_Screen_Options.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/C_cluster_423670.cpp
// TLocalAddressList — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/win32_imports.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_423670.hpp"
#include "matched_mem.h"
#include <string.h>

// 0x423670 — ctor: store the owner, reset, WSAStartup(1.1) (thunk 0x6087E0),
// allocate the eight 160-byte records (ctor 0x423740, dtor 0x4237A0), read the
// local host name and list its addresses and aliases into a scratch buffer.

// 0x423740 — clear the two name strings at +0x00 / +0x20; returns this.

// 0x4237B0 — teardown: reset (0x423A30), WSACleanup (thunk 0x6087E6) when
// +0x214 says Winsock was started, delete[] the 160-byte records at +0x220
// (their empty dtor is the folded 0x4237A0) and clear +0x00.
struct R4237B0 { char pad_00[0xa0]; ~R4237B0() {} };

// 0x423810 — fill the 0x80-byte host name at +0x194 (gethostname thunk
// 0x6087EC) and return it; same object as 0x423830/0x423930.

// 0x423830 — resolve the host name at +0x194 (gethostbyname thunk 0x6087F2)
// and copy each alias into the 160-byte records at +0x220 (+0x20 each);
// clears *out, returns the record count (+0x21C).

// 0x423930 — same lookup, but list the host's IPv4 addresses: each dotted
// quad is appended to *out and copied into the 160-byte records at +0x220;
// returns the address count (+0x218).
typedef int (__cdecl* Sprintf4_423930)(char* buf, const char* fmt, int a, int b, int c, int d);
extern int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);

// sub_4238D0 (VA 0x4238D0) - member: pointer to entry index (160-byte stride)
// of the table based at +0x220; out of range/null returns global 0x64DB20.
#include "globals.hpp"

// ---- from Source/ui/C_TRIBE_Screen_Options.cpp
#include "ui/C_TRIBE_Screen_Options.hpp"
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

MATCH_FUNC(0x423670)
TLocalAddressList* TLocalAddressList::Ctor_423670(PTRINT owner)
{
    owner_00 = owner;
    Reset_423A30();
    sub_6087E0(0x101, wsa_04);
    recs_220 = new R423670[8];
    wsa_214 = 1;
    GetHostName_423810();
    char* buf = (char*)operator new(0xff);
    Resolve_423930(buf);
    Resolve_423830(buf);
    operator delete(buf);
    return this;
}

MATCH_FUNC(0x423740)
R423670* R423670::Init_423740()
{
    strcpy(name_00, g_str_empty_662BE0);
    strcpy(name_20, g_str_empty_662BE0);
    return this;
}

MATCH_FUNC(0x4237A0)
void TRIBE_Screen_Options::Nop_4237A0()
{
}

MATCH_FUNC(0x4237B0)
void TLocalAddressList::Dtor_4237B0()
{
    Reset_423A30();
    if (wsa_214)
        sub_6087E6();
    if ((*(R4237B0 **)&recs_220))
        delete[] (*(R4237B0 **)&recs_220);
    owner_00 = 0;
}

MATCH_FUNC(0x423810)
char* TLocalAddressList::GetHostName_423810()
{
    char* p = host_194;
    sub_6087EC(p, 0x80);
    return p;
}

MATCH_FUNC(0x423830)
int TLocalAddressList::Resolve_423830(char* out)
{
    char* name = host_194;
    if (!name)
        return 0;
    THostent* h = sub_6087F2(name);
    if (!h)
        return 0;
    *out = 0;
    char** p = h->h_aliases;
    count_21c = 0;
    while (*p) {
        strcpy((char*)recs_220 + count_21c * 160 + 0x20, *p);
        count_21c++;
        p++;
    }
    return count_21c;
}

// The original recomputes the entry address for the return (inline getter
// called twice); a single local folds the null test into the add's flags.
MATCH_FUNC(0x4238D0)
char* TLocalAddressList::HostName_4238D0(unsigned int a2)
{
    if (Entry(a2) == 0 || a2 > count_218)
        return g_str_x_64DB20;
    return Entry(a2);
}

// 0x423900 — record a1 against the +0x21C count; out of range or null
// returns the global 0x64DB20.
MATCH_FUNC(0x423900)
char* TLocalAddressList::Address_423900(unsigned int a1)
{
    if (a1 > (unsigned int)count_21c)
        return g_str_x_64DB20;
    char* base = (char*)this->recs_220;
    char* p = base + (int)(a1 * 160 + 0x20);
    if (p != 0)
        return p;
    return g_str_x_64DB20;
}

MATCH_FUNC(0x423930)
int TLocalAddressList::Resolve_423930(char* out)
{
    char buf[28];
    char* name = host_194;
    if (!name)
        return 0;
    THostent* h = sub_6087F2(name);
    if (!h)
        return 0;
    *out = 0;
    unsigned char** p = h->h_addr_list;
    count_218 = 0;
    while (*p) {
        unsigned char* a = *p;
        ((Sprintf4_423930)sub_5FCE14)(buf, "%d.%d.%d.%d\n", a[0], a[1], a[2], a[3]);
        strcat(out, buf);
        strcpy((char*)recs_220 + count_218 * 160, buf);
        count_218++;
        p++;
    }
    return count_218;
}

// 0x423A30 — reset: clear the +0x194 host name and both record counts.
MATCH_FUNC(0x423A30)
void TLocalAddressList::Reset_423A30()
{
    strcpy(host_194, g_str_empty_662BE0);
    count_21c = 0;
    count_218 = 0;
}
