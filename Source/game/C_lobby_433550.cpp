// C_lobby_433550 — the DirectPlay lobby / Zone launch object (ctor 0x433550,
// matched below as T433550_433550, teardown 0x433750; the comm object keeps it
// at +0x15F0, see S434530). Bodies 0x433550..0x434640; the C_lobby_433550 layout
// is the ctor's (T433550_433550) with the fields these bodies use.
#include "Function.hpp"
#include "C_lobby_433550.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "game/C_global_66451C.hpp"

// 16-byte GUID copied by value.

// IDirectPlayLobby at +0x08 (slot +0x24 = ReceiveLobbyMessage, +0x2C = SendLobbyMessage).
class I433550Lobby {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8();
    virtual long __stdcall ReceiveLobbyMessage(int flags, int app, unsigned long* msgFlags,
                                               void* data, unsigned long* size); // +0x24
    virtual void s10();
    virtual long __stdcall SendLobbyMessage(int flags, int app, void* data, int size); // +0x2C
};

// 0x8-byte error reporter at +0x1C (0x424BC0 family).
class T433550Rep {
public:
    void ReportError_424C20(long hr, const char* what);
};

// Lobby message header (0x28 bytes, optionally followed by data).
struct M433550Msg {
    int type_0;                   // +0x00 (5 data, 7 preset request)
    int field_4;                  // +0x04
    G433550 app_8;                // +0x08 application GUID (0x642F88)
    G433550 guid_18;              // +0x18
    int size_28;                  // +0x28 (data messages only)
    char data_2c[4];              // +0x2C
};

class T5BB930Game {
public:
    void LobbyLaunch_5BB930(int restore);
};


#include <string.h>
#pragma intrinsic(strcpy)   // T433550Opts inline ctor (0x433550)
// 0x433550 — constructor of the object 0x433750 tears down: +0 = a1, +0xC = a2,
// +0x1C = new 0x424BC0 node(a1), +0x17C = 1, the rest zeroed; the +0x20 block
// (0x158 bytes) is an inline-constructed options record (two 0x01-filled byte
// runs, an empty 260-byte name, defaults 2/2/3/100/0xE/1). Written as byte
// loops: VC6 folds them into the same dword stores as the original, while
// memset() would compute a lea'd destination for the second run.
class T433550Node {
public:
    int field_0;
    int field_4;
    T433550Node(int v);           // 0x424BC0 (matched as S424BC0::Init_424BC0)
};
struct T433550Opts {
    unsigned char f0[15];         // +0x00 all 1
    unsigned char f_f, f_10, f_11;
    char name[260];               // +0x12
    unsigned char f116[16];       // +0x116 all 1
    unsigned char f126, f127, f128, f129, f12a, f12b, f12c;
    char pad_12d[3];
    int f130;                     // +0x130 = 100
    unsigned char f134, f135, f136, f137, f138, f139, f13a;
    char pad_13b;
    int f13c;
    unsigned char f140, f141, f142, f143, f144, f145, f146, f147;
    unsigned char f148, f149, f14a, f14b, f14c, f14d, f14e, f14f;
    unsigned char f150, f151, f152, f153, f154, f155, f156, f157;
    T433550Opts()
    {
        int i;
        for (i = 0; i < 15; i++)
            f0[i] = 1;
        f_f = 0; f_10 = 0; f_11 = 0;
        strcpy(name, (char*)ADDR(0x662be0));
        for (i = 0; i < 16; i++)
            f116[i] = 1;
        f126 = 0; f127 = 2; f128 = 0; f157 = 3; f155 = 1; f156 = 0; f129 = 2;
        f12a = 0; f12b = 0; f12c = 0; f130 = 100; f134 = 0; f135 = 1;
        f136 = 0; f137 = 0; f138 = 0; f139 = 0; f13a = 0; f13c = 0;
        f140 = 0; f141 = 0; f142 = 0; f143 = 0; f144 = 0; f147 = 0; f148 = 0; f145 = 0; f146 = 0;
        f149 = 0; f14a = 0; f14b = 0; f14c = 0; f14d = 0; f14e = 0; f14f = 0xe;
        f150 = 0; f151 = 1; f152 = 0; f153 = 1; f154 = 0;
    }
};
class T433550_433550 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    unsigned char field_18;
    char pad_19[3];
    T433550Node* field_1c;        // +0x1C (released by 0x433750)
    T433550Opts opts;             // +0x20
    int field_178;
    int field_17c;
    int field_180;
    int field_184;
    int field_188;
    T433550_433550(int a1, int a2);
};
MATCH_FUNC(0x433550)
T433550_433550::T433550_433550(int a1, int a2)
{
    field_0 = a1;
    field_1c = new T433550Node(a1);
    field_10 = 0;
    field_14 = 0;
    field_4 = 0;
    field_8 = 0;
    field_18 = 0;
    field_178 = 0;
    field_c = a2;
    field_188 = 0;
    field_184 = 0;
    field_180 = 0;
    field_17c = 1;
}

// 0x433750 — helper call then release the pointer field at +0x1c.
extern void __cdecl sub_5F90B0(void* p);
class Tr433780 {
public:
    void Release_433780();
};
class Tr4378C0 {
public:
    void Other_4378C0();
};
MATCH_FUNC(0x433750)
void C_lobby_433550::Destroy_433750()
{
    ((Tr433780*)this)->Release_433780();
    Tr4378C0* p = (*(Tr4378C0 **)&this->errors_1c);
    if (p) {
        p->Other_4378C0();
        sub_5F90B0(p);
    }
}

#ifndef MATCHED_NATIVE
// 0x433780 — drop the connection settings (+0x14), release the lobby
// interface (reporting the result) and clear the lobby state.
class ILobby433780 {
public:
    virtual long __stdcall QueryInterface(void* iid, void** out);
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
};
MATCH_FUNC(0x433780)
void C_lobby_433550::Release_433780()
{
    if (connSettings_14)
    {
        sub_5F90B0(connSettings_14);
        connSettings_14 = 0;
    }
    if (lobby_8)
    {
        long hr = ((ILobby433780*)lobby_8)->Release();
        errors_1c->ReportError_424C20(hr, "Release");
        lobby_8 = 0;
    }
    lobbyLaunched_18 = 0;
    field_10 = 0;
}
#endif
#pragma function(strcpy)

#ifndef MATCHED_NATIVE
typedef void (__cdecl *Log3Fn_433550)(int h, int lvl, const char* fmt);
typedef void (__cdecl *Log4Fn_433550)(int h, int lvl, const char* fmt, int a);
typedef void (__cdecl *Log2Fn_433550)(int h, const char* fmt);
typedef void (__cdecl *Log3iFn_433550)(int h, const char* fmt, int a);
typedef void (__cdecl *Log4iFn_433550)(int h, const char* fmt, int a, int b);
extern void __cdecl sub_4378C0(int a1, ...);
extern G433550 g_642f88;                   // 0x642F88 application GUID
extern void* __cdecl sub_5F8F60(int a1);   // operator new
extern void __cdecl sub_5F90B0(void* p);   // operator delete

// 0x4337C0 — log and return the lobby launch status (+0x18).
MATCH_FUNC(0x4337C0)
int C_lobby_433550::Status_4337C0()
{
    ((Log4Fn_433550)sub_4378C0)(log_c, 8, "LOBBY GAME LAUNCH STATUS = %d", lobbyLaunched_18);
    ((Log3iFn_433550)sub_4378C0)(g_669558, "LOBBY GAME LAUNCH STATUS = %d", lobbyLaunched_18);
    return lobbyLaunched_18;
}

// 0x433800 — DirectPlay EnumPlayers callback: trace the player id, name and
// local/remote flags; keep enumerating.
struct DPName433800 { int size; int flags; char* short_8; char* long_c; };
MATCH_FUNC(0x433800)
int __stdcall EnumPlayer_433800(int dpid, int type, DPName433800* name,
                                unsigned int flags, void* ctx)
{
    ((Log3iFn_433550)sub_4378C0)(g_669558, "ENUMPLAYER: DPID = %ld", dpid);
    ((Log3iFn_433550)sub_4378C0)(g_669558, "ENUMPLAYER: NAME = %s", (int)name->short_8);
    ((Log2Fn_433550)sub_4378C0)(g_669558, "+++ Enumeration not done");
    if (flags & 0x10)
        ((Log2Fn_433550)sub_4378C0)(g_669558, "Remote Player");
    if (flags & 8)
        ((Log2Fn_433550)sub_4378C0)(g_669558, "Local Player");
    return 1;
}

// 0x433890 — lobby launch: create the DirectPlay lobby (IID 0x62E448 into
// +0x08), fetch the connection settings (waiting up to 30 s for a
// NEWCONNECTIONSETTINGS message, both for the size query and the real read),
// force the session flags/max players, connect (retrying for 30 s while the
// status screen counts), take IDirectPlay (IID 0x62E378) into *dp and list
// its players. 1 on success, 0 when not lobbied / settings failed, 0xFF when
// the connect failed.
// WIP: block layout exact; register roles swap (&field_4/&lobby_8 temps vs the
// hr webs: ours ebx/edi/ebp where the original has edi/ebp/ebx): the &lobby_8
// temp (prio 121) is coloured before the Connect hr web (119). A do/while or
// goto retry loop gives the original's registers but rotates the timeout test
// to the bottom. Tried continue/break forms, permute.py, a 0..63 SymPad scan.
// logic-check 2026-12-16: calls 62/63 = codegen: ours duplicates the 30 s timeGetTime test at the loop bottom (rotation), the original jumps back to it
class IUnk433890 {
public:
    virtual long __stdcall QueryInterface(void* iid, void* out);
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
};
class ILobby433890 {
public:
    virtual long __stdcall QueryInterface(void* iid, void* out);   // +0x00
    virtual long __stdcall AddRef();                               // +0x04
    virtual long __stdcall Release();                              // +0x08
    virtual long __stdcall Connect(int flags, int* dp, void* outer); // +0x0C
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual long __stdcall GetConnectionSettings(int app, void* data, unsigned long* size); // +0x20
    virtual void s24(); virtual void s28(); virtual void s2c();
    virtual long __stdcall SetConnectionSettings(int flags, int app, void* conn); // +0x30
    virtual void s34(); virtual void s38(); virtual void s3c(); virtual void s40(); virtual void s44();
    virtual long __stdcall WaitForConnectionSettings(int flags); // +0x48
};
class IDP433890 {
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
    virtual long __stdcall EnumPlayers(void* guid, void* cb, void* ctx, int flags); // +0x30
};
class T433890Panels {
public:
    void* FindPanel_49F630(const char* name);   // 0x49F630
};
class T433890Status {
public:
    void Show_51D400(char* text, char show);    // 0x51D400
};
extern T433890Panels g_66EA48_433890;
extern char g_62E448[];                        // IID_IDirectPlayLobby3A
extern char g_62E378[];                        // IID_IDirectPlay3A
extern "C" long __stdcall sub_5ECE44(void* guid, void* out, void* outer, void* data, unsigned long size); // DirectPlayLobbyCreateA
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
typedef int (__cdecl *Sprintf2Fn_433890)(char* buf, const char* fmt, int a, unsigned int b);
int __stdcall EnumPlayer_433800(int dpid, int type, DPName433800* name, unsigned int flags, void* ctx);
// WIP: 4 instructions differ (was 60; permute: while(1) -> for(;;) in the status-screen timeout loop). Left: 4 instructions remaining.
WIP_FUNC(0x433890)
unsigned char C_lobby_433550::Connect_433890(void* dp_out)
{
    unsigned long size = 0x29;
    unsigned long t0;
    void* panel;
    char text[0x400];
    void** dp = (void**)dp_out;
    *dp = 0;
    Release_433780();
    long hr = sub_5ECE44(0, &field_4, 0, 0, 0);
    errors_1c->ReportError_424C20(hr, "Lobby Create");
    if (hr < 0) {
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "LOBBY CREATE FATAL WITH %ld code", hr);
        return 0;
    }
    hr = ((IUnk433890*)field_4)->QueryInterface(g_62E448, &lobby_8);
    if (field_4) {
        int rc = ((IUnk433890*)field_4)->Release();
        ((Log3iFn_433550)sub_4378C0)(g_669558, "Release count = %d", rc);
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Release count = %d", rc);
    }
    if (!lobby_8) {
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "COULD NOT GET LOBBY 3 INTERFACE (%ld)", hr);
        return 0;
    }
    field_18c = 0;
    hr = ((ILobby433890*)lobby_8)->GetConnectionSettings(0, 0, &size);
    if (hr == 0x8877042e) {
        field_18c = 1;
        ((ILobby433890*)lobby_8)->WaitForConnectionSettings(0);
        unsigned long start = timeGetTime();
        while (field_18c) {
            if (timeGetTime() - start >= 30000)
                break;
            Receive_433ED0();
        }
        if (field_18c) {
            lobbyLaunched_18 = 0;
            ((Log3Fn_433550)sub_4378C0)(log_c, 8, "GetConnectionSettings (first call) failed because of timeout waiting for settings");
            return 0;
        }
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Retrieved NEWCONNECTIONSETTINGS message on first call");
        hr = ((ILobby433890*)lobby_8)->GetConnectionSettings(0, 0, &size);
    }
    if (hr < 0 && hr != 0x8877001e) {
        lobbyLaunched_18 = 0;
        errors_1c->ReportError_424C20(hr, "GetConnectionSettings1");
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "GetConnectionSettings (first call) failed (%ld)", hr);
        return 0;
    }
    connSettings_14 = (int*)sub_5F8F60(size + 1);
    hr = ((ILobby433890*)lobby_8)->GetConnectionSettings(0, connSettings_14, &size);
    if (hr == 0x8877042e) {
        field_18c = 1;
        ((ILobby433890*)lobby_8)->WaitForConnectionSettings(0);
        unsigned long start = timeGetTime();
        while (field_18c) {
            if (timeGetTime() - start >= 30000)
                break;
            Receive_433ED0();
        }
        if (field_18c) {
            lobbyLaunched_18 = 0;
            ((Log3Fn_433550)sub_4378C0)(log_c, 8, "GetConnectionSettings (second call) failed because of timeout waiting for settings");
            return 0;
        }
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Retrieved NEWCONNECTIONSETTINGS message on second call");
        hr = ((ILobby433890*)lobby_8)->GetConnectionSettings(0, connSettings_14, &size);
    }
    if (hr < 0) {
        lobbyLaunched_18 = 0;
        errors_1c->ReportError_424C20(hr, "GetConnectionSettings2");
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "GetConnectionSettings (second call) failed (%ld)", hr);
        return 0;
    }
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "LOBBY LAUNCHED GAME.");
    ((Log2Fn_433550)sub_4378C0)(g_669558, "LOBBY LAUNCHED GAME.");
    *(int*)(connSettings_14[2] + 4) = 0x44;
    *(int*)(connSettings_14[2] + 0x28) = 9;
    ((ILobby433890*)lobby_8)->SetConnectionSettings(0, 0, connSettings_14);
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Pre-connect");
    ((Log2Fn_433550)sub_4378C0)(g_669558, "Pre-connect");
    hr = ((ILobby433890*)lobby_8)->Connect(0, &field_10, 0);
    panel = g_66EA48_433890.FindPanel_49F630("Status Screen");
    t0 = timeGetTime();
    if (hr == 0x8877015e) {
        for (;;) {
            if (timeGetTime() - t0 > 30000)
                break;
            if (panel) {
                ((Sprintf2Fn_433890)sub_5FCE14)(text, "%s: (%d)", 0x4bf, (timeGetTime() - t0) / 1000);
                ((T433890Status*)panel)->Show_51D400(text, 0);
            }
            hr = ((ILobby433890*)lobby_8)->Connect(0, &field_10, 0);
            if (hr != 0x8877015e)
                break;
        }
        errors_1c->ReportError_424C20(hr, "Connect");
        return 0xff;
    }
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Post Connect");
    ((Log2Fn_433550)sub_4378C0)(g_669558, "Post Connect");
    if (hr < 0) {
        if (hr == 0x887700f0) {
            ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Failed to connect due to timeout");
            return 0xff;
        }
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Failed to connect!");
        ((Log2Fn_433550)sub_4378C0)(g_669558, "Failed to connect!");
        errors_1c->ReportError_424C20(hr, "Connect");
        return 0xff;
    }
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Pre QI");
    ((Log2Fn_433550)sub_4378C0)(g_669558, "Pre QI");
    hr = ((IUnk433890*)field_10)->QueryInterface(g_62E378, dp);
    errors_1c->ReportError_424C20(hr, "Lobby QI");
    if (field_10) {
        int rc = ((IUnk433890*)field_10)->Release();
        ((Log3iFn_433550)sub_4378C0)(g_669558, "Release count = %d", rc);
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Release count = %d", rc);
    }
    if (hr < 0) {
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Queryinterface failed.");
        ((Log2Fn_433550)sub_4378C0)(g_669558, "Queryinterface failed.");
        return 0xff;
    }
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Calling enumeration of players.");
    ((Log2Fn_433550)sub_4378C0)(g_669558, "Calling enumeration of players.");
    ((IDP433890*)*dp)->EnumPlayers(0, (void*)EnumPlayer_433800, this, 0);
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Post ENUMP");
    ((Log2Fn_433550)sub_4378C0)(g_669558, "Post ENUMP");
    field_17c = *(int*)(connSettings_14[2] + 0x40) != 1;
    lobbyLaunched_18 = 1;
    return 1;
}

// 0x433E50 — when lobbied, bit 1 of the connection settings' +0x04 flags.
MATCH_FUNC(0x433E50)
unsigned char C_lobby_433550::IsHost_433E50()
{
    if (lobbyLaunched_18 == 0)
        return 0;
    int w = *(int*)((char*)connSettings_14 + 4);
    unsigned char v = (unsigned char)w;
    v = v >> 1;
    v = v & 1;
    return v;
}

// 0x433E70 — when lobbied, the +0x08/+0x0C dwords of the settings' +0x0C
// block through out params.
MATCH_FUNC(0x433E70)
char C_lobby_433550::Get_433E70(int* a2, int* a3)
{
    if (!this->lobbyLaunched_18)
        return 0;
    *a2 = *(int*)((char*)*(int*)((char*)this->connSettings_14 + 0xc) + 8);
    *a3 = *(int*)((char*)*(int*)((char*)this->connSettings_14 + 0xc) + 0xc);
    return 1;
}

struct S433EA0Blk { int d[0x14]; };

// 0x433EA0 — copy the 0x50-byte connection block (+0x14 -> +8) when lobbied.
MATCH_FUNC(0x433EA0)
char C_lobby_433550::GetSettings_433EA0(void* out)
{
    if (!lobbyLaunched_18)
        return 0;
    *(S433EA0Blk*)out = *(S433EA0Blk*)connSettings_14[2];
    return 1;
}

// Zone reply carrying the AgePresetData block.
struct M433ED0Msg {
    int type_0;                   // +0x00
    int field_4;                  // +0x04
    G433550 app_8;                // +0x08
    G433550 guid_18;              // +0x18 must equal the AGE_PresetGuid
    int hr_28;                    // +0x28 (nonzero = not supported)
    int size_2c;                  // +0x2C (0x158)
    unsigned char data_30[0x158]; // +0x30
};

typedef void (__cdecl *Log5Fn_433ED0)(int h, int lvl, const char* fmt, int a, int b);
typedef void (__cdecl *Log4sFn_433ED0)(int h, int lvl, const char* fmt, char* a);

// 0x433ED0 — poll one lobby message: system messages are logged (type 10
// clears +0x18C); a property response with the AGE_PresetGuid and the right
// size is copied into the +0x20 preset block, dumped to the log, and then
// counts as "presets retrieved" (0x434460). Matching notes: the error paths
// are the else arms (emitted last), and the copy uses the checked size field
// (constant-propagated to 0x56 dwords, but it keeps the +0x0C reload after it).
MATCH_FUNC(0x433ED0)
int C_lobby_433550::Receive_433ED0()
{
    unsigned long size;
    unsigned long flags;
    G433550 guid;
    char buf[0x800];
    if (!lobbyLaunched_18)
        return 0;
    if (!lobby_8)
        return 0;
    size = 0x800;
    long hr = lobby_8->ReceiveLobbyMessage(0, 0, &flags, buf, &size);
    errors_1c->ReportError_424C20(hr, "RX Lobby Messages");
    if (hr == 0x887700be)
        return 0;
    if (size == 0)
        return 0;
    if (hr != 0)
    {
        errors_1c->ReportError_424C20(hr, "RxLOBBY MSG");
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "ERROR RX zone message.");
        return 0;
    }
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "RX zone message.");
    if (flags == 1)
    {
        ((Log2Fn_433550)sub_4378C0)(g_669558, "LOBBY: System Message");
        switch (*(int*)buf)
        {
        case 4:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "!!! Lobby: Application has been terminated.");
            ((Log4Fn_433550)sub_4378C0)(log_c, 8, "!!! Lobby: Application has been terminated.", lobbyLaunched_18);
            return 0;
        case 1:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "Lobby connection settings read.");
            ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Lobby connection settings read.", lobbyLaunched_18);
            return 0;
        case 2:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "!!! Lobby: Connection failed.");
            ((Log4Fn_433550)sub_4378C0)(log_c, 8, "!!! Lobby: Connection failed.", lobbyLaunched_18);
            return 0;
        case 3:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "Lobby: Connection successful.");
            ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Lobby: Connection successful.", lobbyLaunched_18);
            return 0;
        case 10:
            field_18c = 0;
            return 0;
        default:
            ((Log3iFn_433550)sub_4378C0)(g_669558, "!!! Lobby: Unknown message from lobby. %d", *(int*)buf);
            return 0;
        }
    }
    ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Got a propertyresponse message", lobbyLaunched_18);
    M433ED0Msg* m = (M433ED0Msg*)buf;
    guid = *(G433550*)(g_6645c4->field_24 + 0x920);
    if (!memcmp(&m->guid_18, &guid, 16))
    {
        if (m->hr_28 == 0)
        {
            ((Log5Fn_433ED0)sub_4378C0)(log_c, 8, "Got preset data - size %ld (AgePresetData size %ld)", m->size_2c, 0x158);
            if (m->size_2c == 0x158)
            {
                memcpy(civ_avail_20, m->data_30, m->size_2c);
                field_178 = 1;
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockCivAvail:%d", lock_civ_2f);
                int i;
                for (i = 0; i < 15; i++)
                    ((Log5Fn_433ED0)sub_4378C0)(log_c, 8, "PRESET: m_bCivAvail[%d]:%d", i, civ_avail_20[i]);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockGameType:%d", lock_type_31);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bGameType:%d", gameType_30);
                ((Log4sFn_433ED0)sub_4378C0)(log_c, 8, "PRESET: m_sGameFilename:%s", game_file_32);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockMapTypeAvail:%d", lock_map_146);
                for (i = 0; i < 16; i++)
                    ((Log5Fn_433ED0)sub_4378C0)(log_c, 8, "PRESET: m_bMapTypeAvail[%d]:%d", i, map_avail_136[i]);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockMapSize:%d", lock_size_148);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bMapSize:%d", map_size_147);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockDifficulty:%d", lock_diff_14a);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bDifficulty:%d", difficulty_149);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockResources:%d", lock_res_14c);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bResources:%d", resources_14b);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockPopulation:%d", lock_pop_154);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_dPopulation:%d", population_150);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockGamespeed:%d", lock_speed_156);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bGamespeed:%d", speed_155);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bLockTeamBonuses:%d", lock_bonus_176);
                ((Log4Fn_433550)sub_4378C0)(log_c, 8, "PRESET: m_bTeamBonuses:%d", bonuses_175);
                ((Log3Fn_433550)sub_4378C0)(log_c, 8, "PRESET: More to come later if need be...");
                if (gameType_30 == 4 || gameType_30 == 5)
                    ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Attempting to launch lobby restore game", lobbyLaunched_18);
                else
                    ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Attempting to launch lobby game", lobbyLaunched_18);
                SatisfyLaunchCriteria_434460(0);
                return 0;
            }
            ((Log4Fn_433550)sub_4378C0)(log_c, 8, "    wrong size for data!!", lobbyLaunched_18);
            SatisfyLaunchCriteria_434460(0);
            field_17c = 1;
            return 0;
        }
        ((Log4Fn_433550)sub_4378C0)(log_c, 8, "    hr != OK - PresetData not supported", lobbyLaunched_18);
        SatisfyLaunchCriteria_434460(0);
        return 0;
    }
    ((Log4Fn_433550)sub_4378C0)(log_c, 8, "Guid doesn't match AGE_PresetGuid", lobbyLaunched_18);
    return 0;
}

// 0x434460 — satisfyLobbyLaunchCriteria: record a player id (1) or the
// retrieved presets (0); once both are in, launch (restore for types 4/5).
MATCH_FUNC(0x434460)
void C_lobby_433550::SatisfyLaunchCriteria_434460(int what)
{
    if (g_664520->IsHost_42D490())
        playerIdSet_188 = 1;
    if (what == 1)
    {
        playerIdSet_188 = 1;
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "satisfyLobbyLaunchCriteria: PLAYER_ID_SET");
    }
    else if (what == 0)
    {
        presetsRetrieved_184 = 1;
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "satisfyLobbyLaunchCriteria: PRESETS_RETRIEVED");
    }
    if (playerIdSet_188 && presetsRetrieved_184 && !launched_180)
    {
        launched_180 = 1;
        if (gameType_30 != 4 && gameType_30 != 5)
        {
            ((Log3Fn_433550)sub_4378C0)(log_c, 8, "satisfyLobbyLaunchCriteria: Launching regular");
            ((T5BB930Game*)g_6645c4)->LobbyLaunch_5BB930(0);
            return;
        }
        ((Log3Fn_433550)sub_4378C0)(log_c, 8, "satisfyLobbyLaunchCriteria: Launching restore");
        ((T5BB930Game*)g_6645c4)->LobbyLaunch_5BB930(1);
    }
}

// 0x434530 — when the presets arrived (+0x178), log and copy the 0x158-byte
// AgePresetData block (+0x20) into the caller buffer; return 1, else 0.
MATCH_FUNC(0x434530)
int C_lobby_433550::Presets_434530(int* out)
{
    if (field_178 == 0)
        return 0;
    sub_4378C0(log_c, 8, 0x650dc8);
    memcpy(out, civ_avail_20, 0x158);
    return 1;
}

// 0x434570 — send the Zone a preset data request (message 7).
MATCH_FUNC(0x434570)
long C_lobby_433550::RequestPresets_434570()
{
    if (!lobbyLaunched_18)
        return 0;
    struct { int type_0; int field_4; G433550 app_8; G433550 guid_18; } msg;
    msg.type_0 = 7;
    msg.field_4 = 0;
    msg.app_8 = g_642f88;
    msg.guid_18 = *(G433550*)(g_6645c4->field_24 + 0x920);
    long r = lobby_8->SendLobbyMessage(0, 0, &msg, 0x28);
    if (r == 0)
        ((Log2Fn_433550)sub_4378C0)(g_669558, "SendLobbyMessage returns OK");
    errors_1c->ReportError_424C20(r, "Send Lobby Msg");
    ((Log3Fn_433550)sub_4378C0)(log_c, 8, "Sent zone preset data request.");
    return r;
}

// 0x434640 — wrap `len` bytes in a data message (5) and send it to the Zone.
MATCH_FUNC(0x434640)
long C_lobby_433550::Send_434640(void* data, unsigned int len, G433550 guid)
{
    if (!lobbyLaunched_18)
        return 0;
    ((Log4iFn_433550)sub_4378C0)(g_669558, "Sending %d bytes to the Zone (Total message size %d).", len, len + 0x30);
    M433550Msg* m = (M433550Msg*)sub_5F8F60(len + 0x30);
    m->type_0 = 5;
    m->field_4 = 0;
    m->app_8 = g_642f88;
    m->size_28 = len + 0x30;
    m->guid_18 = guid;
    memcpy(m->data_2c, data, len);
    long r = lobby_8->SendLobbyMessage(0, 0, m, len + 0x30);
    sub_5F90B0(m);
    if (r == 0)
        ((Log2Fn_433550)sub_4378C0)(g_669558, "SendLobbyMessage returns OK");
    errors_1c->ReportError_424C20(r, "Send Lobby Msg");
    return r;
}
#endif
