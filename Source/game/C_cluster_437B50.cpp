// C_cluster_437B50 — DirectPlay session list (see header).
#include "C_cluster_437B50.hpp"
#include "globals.hpp"
#include "matched_mem.h"

extern void __cdecl sub_4378C0_2(int, char*);
extern void __cdecl sub_4378C0_3(int, char*, int);
extern void __cdecl sub_4378C0_4(int, char*, int, int);
extern void __cdecl sub_4378C0_G(int, char*, G437B50);
extern int Get_42F0A0();
// 0x42F0A0 is called with ecx = comm (thiscall view; the shared definition is
// a free function, so the native build forwards to it).
class V437B50Comm {
public:
    int Get_42F0A0();
};
#ifdef MATCHED_NATIVE
int V437B50Comm::Get_42F0A0() { return ::Get_42F0A0(); }
#endif

struct DPSESSIONDESC2_437B50 {
    unsigned long dwSize;         // +0x00
    unsigned long dwFlags;        // +0x04
    G437B50 guidInstance;         // +0x08
    G437B50 guidApplication;      // +0x18
    unsigned long dwMaxPlayers;   // +0x28
    unsigned long dwCurrentPlayers; // +0x2C
    char* lpszSessionName;        // +0x30
    char* lpszPassword;           // +0x34
    unsigned long dwReserved1;    // +0x38
    unsigned long dwReserved2;    // +0x3C
    unsigned long dwUser1;        // +0x40
    unsigned long dwUser2;        // +0x44
    unsigned long dwUser3;        // +0x48
    unsigned long dwUser4;        // +0x4C
};

class IDirectPlay4_437B50 {
public:
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall AddPlayerToGroup(int, int);
    virtual long __stdcall Close();
    virtual long __stdcall CreateGroup(int, int, int, int, int);
    virtual long __stdcall CreatePlayer(int, int, int, int, int, int);
    virtual long __stdcall DeletePlayerFromGroup(int, int);
    virtual long __stdcall DestroyGroup(int);
    virtual long __stdcall DestroyPlayer(int);
    virtual long __stdcall EnumGroupPlayers(int, int, int, int, int);
    virtual long __stdcall EnumGroups(int, int, int, int);
    virtual long __stdcall EnumPlayers(int, int, int, int);
    virtual long __stdcall EnumSessions(DPSESSIONDESC2_437B50* sd, unsigned long timeout,
                                        void* cb, void* ctx, unsigned long flags);
};

// Comm-object call used to decode a lobby-encoded session name.
class T42E120 {
public:
    void M_42E120(char* name, char* text, int* out, char* buf);
};

struct S437B50Comm {
    char pad_00[0x12dc];
    G437B50 guid_12dc;            // +0x12DC
    G437B50 guid_12ec;            // +0x12EC
};

extern C_global_66451C* g_665378;
extern IDirectPlay4_437B50* g_66537c;
extern G437B50 g_665380;
extern G437B50 g_665390;

// 0x437B50 — constructor: log, cache the comm object, its IDirectPlay4 and
// its two GUIDs, then clear the list.
// The getter is a thiscall on comm: ecx = comm is a copy hint, not a
// round-robin pick, which puts the GUID copy pointers in ecx/eax.
MATCH_FUNC(0x437B50)
C_cluster_437B50* C_cluster_437B50::Init_437B50(C_global_66451C* comm)
{
    sub_4378C0_2(g_669558, (char*)ADDR(0x650ecc));
    g_665378 = comm;
    g_66537c = (IDirectPlay4_437B50*)((V437B50Comm*)comm)->Get_42F0A0();
    g_665390 = ((S437B50Comm*)g_665378)->guid_12dc;
    g_665380 = ((S437B50Comm*)g_665378)->guid_12ec;
    count_0 = 0;
    Clear_437C10();
    return this;
}

// 0x437BF0 — log line only (0x650EE0).
MATCH_FUNC(0x437BF0)
void C_cluster_437B50::Log_437BF0()
{
    sub_4378C0_2(g_669558, (char*)ADDR(0x650ee0));
}

#pragma intrinsic(memset)
MATCH_FUNC(0x437C10)
void C_cluster_437B50::Clear_437C10()
{
    sub_4378C0_2(g_669558, (char*)ADDR(0x650ef4));
    count_0 = 0;
    memset(rec, 0, sizeof(rec));
}
#pragma function(memset)

MATCH_FUNC(0x437C60)
R437B50* C_cluster_437B50::Get_437C60(int i)
{
    if (i < 0 || i > count_0)
        return 0;
    R437B50* r = &rec[i];
    sub_4378C0_4(g_669558, (char*)ADDR(0x650f1c), i, (int)r);
    return r;
}

// 0x437CA0 / 0x437CC0 / 0x437CE0 — record i's +0x200, +0x204 and the
// +0x228 text.
MATCH_FUNC(0x437CA0)
int C_cluster_437B50::Get200_437CA0(int i)
{
    return rec[i].field_200;
}

MATCH_FUNC(0x437CC0)
int C_cluster_437B50::Get204_437CC0(int i)
{
    return rec[i].field_204;
}

MATCH_FUNC(0x437CE0)
char* C_cluster_437B50::Text_437CE0(int i)
{
    return rec[i].text_228;
}

MATCH_FUNC(0x437D00)
G437B50* C_cluster_437B50::GetInst_437D00(int i)
{
    if (i < 0 || i > count_0)
        return 0;
    G437B50* g = &rec[i].inst_218;
    sub_4378C0_G(g_669558, (char*)ADDR(0x650f38), *g);
    return g;
}

MATCH_FUNC(0x437D60)
int C_cluster_437B50::Inc_437D60()
{
    sub_4378C0_3(g_669558, (char*)ADDR(0x650f5c), ++count_0);
    return count_0;
}

MATCH_FUNC(0x437D90)
int C_cluster_437B50::Add_437D90(G437B50 inst, G437B50 app, int max, int cur,
                                 char* name, char* password,
                                 int u1, int u2, int u3, int u4)
{
    char buf[100];
    sub_4378C0_4(g_669558, (char*)ADDR(0x650f8c), count_0, (int)name);
    sub_4378C0_4(g_669558, (char*)ADDR(0x650f68), max, cur);
    rec[count_0].app_208 = app;
    rec[count_0].inst_218 = inst;
    rec[count_0].max_254 = max;
    rec[count_0].cur_250 = cur;
    rec[count_0].user_258 = u1;
    rec[count_0].user_258 = u2;
    rec[count_0].user_258 = u3;
    rec[count_0].user_258 = u4;
    if (name)
        strcpy(rec[count_0].name_0, name);
    if (password)
        strcpy(rec[count_0].password_ff, password);
    if (rec[count_0].name_0[0] == 3 && rec[count_0].name_0[1] == 2)
    {
        ((T42E120*)g_665378)->M_42E120(name, rec[count_0].text_228,
                                       &rec[count_0].field_204, buf);
        rec[count_0].field_200 = 1;
        strcpy(rec[count_0].name_0, buf);
    }
    Inc_437D60();
    return 1;
}

extern int __stdcall Cb_438080(DPSESSIONDESC2_437B50* sd, unsigned long* timeout,
                               unsigned long flags, void* ctx);

#pragma intrinsic(memset)
MATCH_FUNC(0x437FD0)
void C_cluster_437B50::Enum_437FD0(int all, int fast)
{
    DPSESSIONDESC2_437B50 sd;
    Clear_437C10();
    memset(&sd, 0, sizeof(sd));
    sd.dwSize = 0x50;
    sd.guidApplication = g_665380;
    unsigned long timeout = fast ? 500 : 4000;
    sub_4378C0_2(g_669558, (char*)ADDR(0x650fa8));
    unsigned long fl = 1;
    if (!all)
        fl = 0x11;
    g_66537c->EnumSessions(&sd, timeout, (void*)Cb_438080, this, fl);
}
#pragma function(memset)

MATCH_FUNC(0x438080)
int __stdcall Cb_438080(DPSESSIONDESC2_437B50* sd, unsigned long* timeout,
                        unsigned long flags, void* ctx)
{
    if (flags & 1)
        return 0;
    sub_4378C0_3(g_669558, (char*)ADDR(0x650fd0), (int)sd->lpszSessionName);
    ((C_cluster_437B50*)ctx)->Add_437D90(sd->guidInstance, sd->guidApplication,
        sd->dwMaxPlayers, sd->dwCurrentPlayers, sd->lpszSessionName,
        sd->lpszPassword, sd->dwUser1, sd->dwUser2, sd->dwUser3, sd->dwUser4);
    return 1;
}
