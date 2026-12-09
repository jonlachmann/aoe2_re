// C_cluster_423670 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include <string.h>

#ifndef MATCHED_NATIVE
// 0x423670 — ctor: store the owner, reset, WSAStartup(1.1) (thunk 0x6087E0),
// allocate the eight 160-byte records (ctor 0x423740, dtor 0x4237A0), read the
// local host name and list its addresses and aliases into a scratch buffer.
extern "C" int __stdcall sub_6087E0(int ver, void* data);
struct R423670 { char d[0xa0]; R423670(); ~R423670(); };
class S423670 {
public:
    int field_00;                 // +0x00
    char wsa_04[0x214 - 4];       // +0x04 WSADATA
    int wsa_214;                  // +0x214
    char pad_218[0x220 - 0x218];
    R423670* recs_220;            // +0x220
    S423670* Ctor_423670(int owner);
    void Reset_423A30();
    char* M_423810();
    int Resolve_423830(char* out);
    int Resolve_423930(char* out);
};
MATCH_FUNC(0x423670)
S423670* S423670::Ctor_423670(int owner)
{
    field_00 = owner;
    Reset_423A30();
    sub_6087E0(0x101, wsa_04);
    recs_220 = new R423670[8];
    wsa_214 = 1;
    M_423810();
    char* buf = (char*)operator new(0xff);
    Resolve_423930(buf);
    Resolve_423830(buf);
    operator delete(buf);
    return this;
}
#endif

// 0x423740 — clear the two name strings at +0x00 / +0x20; returns this.
extern char g_662BE0[];
class S423740 {
public:
    char name_00[0x20];           // +0x00
    char name_20[0x80];           // +0x20
    S423740* Init_423740();
};

MATCH_FUNC(0x423740)
S423740* S423740::Init_423740()
{
    strcpy(name_00, g_662BE0);
    strcpy(name_20, g_662BE0);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x4237B0 — teardown: reset (0x423A30), WSACleanup (thunk 0x6087E6) when
// +0x214 says Winsock was started, delete[] the 160-byte records at +0x220
// (their empty dtor is the folded 0x4237A0) and clear +0x00.
extern "C" void __stdcall sub_6087E6();
struct R4237B0 { char pad_00[0xa0]; ~R4237B0() {} };
class S4237B0 {
public:
    int field_00;                 // +0x00
    char pad_04[0x214 - 4];
    int wsa_214;                  // +0x214
    char pad_218[0x220 - 0x218];
    R4237B0* recs_220;            // +0x220
    void Reset_423A30();
    void Dtor_4237B0();
};
MATCH_FUNC(0x4237B0)
void S4237B0::Dtor_4237B0()
{
    Reset_423A30();
    if (wsa_214)
        sub_6087E6();
    if (recs_220)
        delete[] recs_220;
    field_00 = 0;
}
#endif

// 0x423810 — fill the 0x80-byte host name at +0x194 (gethostname thunk
// 0x6087EC) and return it; same object as 0x423830/0x423930.
extern "C" void __stdcall sub_6087EC(char* buf, int len);
class S423810 {
public:
    char* M_423810();
};

MATCH_FUNC(0x423810)
char* S423810::M_423810()
{
    char* p = (char*)this + 0x194;
    sub_6087EC(p, 0x80);
    return p;
}

// 0x423830 — resolve the host name at +0x194 (gethostbyname thunk 0x6087F2)
// and copy each alias into the 160-byte records at +0x220 (+0x20 each);
// clears *out, returns the record count (+0x21C).
struct S423830Hostent {
    char* h_name;
    char** h_aliases;
};
extern "C" S423830Hostent* __stdcall sub_6087F2(const char* name);
class S423830 {
public:
    char pad_00[0x194];
    char host_194[0x21c - 0x194]; // +0x194
    int count_21c;                // +0x21C
    char* base_220;               // +0x220 160-byte records
    int Resolve_423830(char* out);
};

MATCH_FUNC(0x423830)
int S423830::Resolve_423830(char* out)
{
    char* name = host_194;
    if (!name)
        return 0;
    S423830Hostent* h = sub_6087F2(name);
    if (!h)
        return 0;
    *out = 0;
    char** p = h->h_aliases;
    count_21c = 0;
    while (*p) {
        strcpy(base_220 + count_21c * 160 + 0x20, *p);
        count_21c++;
        p++;
    }
    return count_21c;
}

// 0x423930 — same lookup, but list the host's IPv4 addresses: each dotted
// quad is appended to *out and copied into the 160-byte records at +0x220;
// returns the address count (+0x218).
struct S423930Hostent {
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    unsigned char** h_addr_list;
};
typedef int (__cdecl* Sprintf4_423930)(char* buf, const char* fmt, int a, int b, int c, int d);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
class S423930 {
public:
    char pad_00[0x194];
    char host_194[0x218 - 0x194]; // +0x194
    int count_218;                // +0x218
    int count_21c;                // +0x21C
    char* base_220;               // +0x220 160-byte records
    int Resolve_423930(char* out);
};

MATCH_FUNC(0x423930)
int S423930::Resolve_423930(char* out)
{
    char buf[28];
    char* name = host_194;
    if (!name)
        return 0;
    S423930Hostent* h = (S423930Hostent*)sub_6087F2(name);
    if (!h)
        return 0;
    *out = 0;
    unsigned char** p = h->h_addr_list;
    count_218 = 0;
    while (*p) {
        unsigned char* a = *p;
        ((Sprintf4_423930)sub_5FCE14)(buf, "%d.%d.%d.%d\n", a[0], a[1], a[2], a[3]);
        strcat(out, buf);
        strcpy(base_220 + count_218 * 160, buf);
        count_218++;
        p++;
    }
    return count_218;
}


// sub_4238D0 (VA 0x4238D0) - member: pointer to entry index (160-byte stride)
// of the table based at +0x220; out of range/null returns global 0x64DB20.
extern char g_64DB20;
class S4238D0 {
public:
    char pad_00[0x218];
    unsigned int count_218;
    char pad_21c[0x220 - 0x21c];
    char* base_220;               // 160-byte entries
    char* Entry(unsigned i) { return base_220 + 160 * i; }
    char* M_4238D0(unsigned a2);
    void* Get_423900(unsigned int a1);
};

// The original recomputes the entry address for the return (inline getter
// called twice); a single local folds the null test into the add's flags.
MATCH_FUNC(0x4238D0)
char* S4238D0::M_4238D0(unsigned a2)
{
    if (Entry(a2) == 0 || a2 > count_218)
        return &g_64DB20;
    return Entry(a2);
}

// 0x423900 — record a1 against the +0x21C count; out of range or null
// returns the global 0x64DB20.
MATCH_FUNC(0x423900)
void* S4238D0::Get_423900(unsigned int a1)
{
    if (a1 > *(unsigned int*)((char*)this + 0x21c))
        return (void*)&g_64DB20;
    char* base = this->base_220;
    void* p = (void*)(base + (int)(a1 * 160 + 0x20));
    if (p != 0)
        return p;
    return (void*)&g_64DB20;
}

// 0x423A30 — reset: clear the +0x194 host name and both record counts.
class S423A30 {
public:
    char pad_00[0x194];
    char host_194[0x218 - 0x194]; // +0x194
    int count_218;                // +0x218
    int count_21c;                // +0x21C
    void Reset_423A30();
};
MATCH_FUNC(0x423A30)
void S423A30::Reset_423A30()
{
    strcpy(host_194, g_662BE0);
    count_21c = 0;
    count_218 = 0;
}
