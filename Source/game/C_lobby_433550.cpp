// C_lobby_433550 — the DirectPlay lobby / Zone launch object (ctor 0x433550,
// matched below as T433550_433550, teardown 0x433750; the comm object keeps it
// at +0x15F0, see S434530). Bodies 0x433550..0x434640; the C_lobby_433550 layout
// is the ctor's (T433550_433550) with the fields these bodies use.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "game/C_global_66451C.hpp"

// 16-byte GUID copied by value.
struct G433550 {
    int d0, d1, d2, d3;
};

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
    void M_424C20(long hr, const char* what);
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
    void M_5BB930(int restore);
};

class C_lobby_433550 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    I433550Lobby* field_8;        // +0x08 IDirectPlayLobby
    int field_c;                  // +0x0C log handle
    int field_10;                 // +0x10
    int* field_14;                // +0x14 connection settings
    unsigned char field_18;       // +0x18 launched from a lobby
    char pad_19[3];
    T433550Rep* field_1c;         // +0x1C error reporter
    // +0x20..+0x178: Zone AgePresetData (0x158 bytes, copied by 0x433ED0).
    unsigned char civ_avail_20[15]; // +0x20 m_bCivAvail
    unsigned char lock_civ_2f;    // +0x2F m_bLockCivAvail
    unsigned char field_30;       // +0x30 m_bGameType (4/5 = restore)
    unsigned char lock_type_31;   // +0x31 m_bLockGameType
    char game_file_32[0x136 - 0x32]; // +0x32 m_sGameFilename
    unsigned char map_avail_136[16]; // +0x136 m_bMapTypeAvail
    unsigned char lock_map_146;   // +0x146 m_bLockMapTypeAvail
    unsigned char map_size_147;   // +0x147 m_bMapSize
    unsigned char lock_size_148;  // +0x148 m_bLockMapSize
    unsigned char difficulty_149; // +0x149 m_bDifficulty
    unsigned char lock_diff_14a;  // +0x14A m_bLockDifficulty
    unsigned char resources_14b;  // +0x14B m_bResources
    unsigned char lock_res_14c;   // +0x14C m_bLockResources
    char pad_14d[0x150 - 0x14d];
    int population_150;           // +0x150 m_dPopulation
    unsigned char lock_pop_154;   // +0x154 m_bLockPopulation
    unsigned char speed_155;      // +0x155 m_bGamespeed
    unsigned char lock_speed_156; // +0x156 m_bLockGamespeed
    char pad_157[0x175 - 0x157];
    unsigned char bonuses_175;    // +0x175 m_bTeamBonuses
    unsigned char lock_bonus_176; // +0x176 m_bLockTeamBonuses
    char pad_177[0x178 - 0x177];
    int field_178;                // +0x178
    int field_17c;                // +0x17C
    int field_180;                // +0x180 launched
    int field_184;                // +0x184 presets retrieved
    int field_188;                // +0x188 player id set
    int field_18c;                // +0x18C

    int Status_4337C0();
    unsigned char Flag_433E50();
    char Get_433E70(int* a2, int* a3);
    int Presets_434530(int* out);
    char GetSettings_433EA0(void* out);
    int Receive_433ED0();
    void Satisfy_434460(int what);
    long RequestPresets_434570();
    long Send_434640(void* data, unsigned int len, G433550 guid);
    void Release_433780();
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
    void Other_433780();
};
class Tr4378C0 {
public:
    void Other_4378C0();
};
class Sr433750 {
public:
    char pad_00[0x1c];
    Tr4378C0* field_1c;           // +0x1c
    void M_433750();
};
MATCH_FUNC(0x433750)
void Sr433750::M_433750()
{
    ((Tr433780*)this)->Other_433780();
    Tr4378C0* p = this->field_1c;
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
    if (field_14)
    {
        sub_5F90B0(field_14);
        field_14 = 0;
    }
    if (field_8)
    {
        long hr = ((ILobby433780*)field_8)->Release();
        field_1c->M_424C20(hr, "Release");
        field_8 = 0;
    }
    field_18 = 0;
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
    ((Log4Fn_433550)sub_4378C0)(field_c, 8, "LOBBY GAME LAUNCH STATUS = %d", field_18);
    ((Log3iFn_433550)sub_4378C0)(g_669558, "LOBBY GAME LAUNCH STATUS = %d", field_18);
    return field_18;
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

// 0x433E50 — when lobbied, bit 1 of the connection settings' +0x04 flags.
MATCH_FUNC(0x433E50)
unsigned char C_lobby_433550::Flag_433E50()
{
    if (field_18 == 0)
        return 0;
    int w = *(int*)((char*)field_14 + 4);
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
    if (!this->field_18)
        return 0;
    *a2 = *(int*)((char*)*(int*)((char*)this->field_14 + 0xc) + 8);
    *a3 = *(int*)((char*)*(int*)((char*)this->field_14 + 0xc) + 0xc);
    return 1;
}

struct S433EA0Blk { int d[0x14]; };

// 0x433EA0 — copy the 0x50-byte connection block (+0x14 -> +8) when lobbied.
MATCH_FUNC(0x433EA0)
char C_lobby_433550::GetSettings_433EA0(void* out)
{
    if (!field_18)
        return 0;
    *(S433EA0Blk*)out = *(S433EA0Blk*)field_14[2];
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
    if (!field_18)
        return 0;
    if (!field_8)
        return 0;
    size = 0x800;
    long hr = field_8->ReceiveLobbyMessage(0, 0, &flags, buf, &size);
    field_1c->M_424C20(hr, "RX Lobby Messages");
    if (hr == 0x887700be)
        return 0;
    if (size == 0)
        return 0;
    if (hr != 0)
    {
        field_1c->M_424C20(hr, "RxLOBBY MSG");
        ((Log3Fn_433550)sub_4378C0)(field_c, 8, "ERROR RX zone message.");
        return 0;
    }
    ((Log3Fn_433550)sub_4378C0)(field_c, 8, "RX zone message.");
    if (flags == 1)
    {
        ((Log2Fn_433550)sub_4378C0)(g_669558, "LOBBY: System Message");
        switch (*(int*)buf)
        {
        case 4:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "!!! Lobby: Application has been terminated.");
            ((Log4Fn_433550)sub_4378C0)(field_c, 8, "!!! Lobby: Application has been terminated.", field_18);
            return 0;
        case 1:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "Lobby connection settings read.");
            ((Log4Fn_433550)sub_4378C0)(field_c, 8, "Lobby connection settings read.", field_18);
            return 0;
        case 2:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "!!! Lobby: Connection failed.");
            ((Log4Fn_433550)sub_4378C0)(field_c, 8, "!!! Lobby: Connection failed.", field_18);
            return 0;
        case 3:
            ((Log2Fn_433550)sub_4378C0)(g_669558, "Lobby: Connection successful.");
            ((Log4Fn_433550)sub_4378C0)(field_c, 8, "Lobby: Connection successful.", field_18);
            return 0;
        case 10:
            field_18c = 0;
            return 0;
        default:
            ((Log3iFn_433550)sub_4378C0)(g_669558, "!!! Lobby: Unknown message from lobby. %d", *(int*)buf);
            return 0;
        }
    }
    ((Log4Fn_433550)sub_4378C0)(field_c, 8, "Got a propertyresponse message", field_18);
    M433ED0Msg* m = (M433ED0Msg*)buf;
    guid = *(G433550*)(g_6645c4->field_24 + 0x920);
    if (!memcmp(&m->guid_18, &guid, 16))
    {
        if (m->hr_28 == 0)
        {
            ((Log5Fn_433ED0)sub_4378C0)(field_c, 8, "Got preset data - size %ld (AgePresetData size %ld)", m->size_2c, 0x158);
            if (m->size_2c == 0x158)
            {
                memcpy(civ_avail_20, m->data_30, m->size_2c);
                field_178 = 1;
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockCivAvail:%d", lock_civ_2f);
                int i;
                for (i = 0; i < 15; i++)
                    ((Log5Fn_433ED0)sub_4378C0)(field_c, 8, "PRESET: m_bCivAvail[%d]:%d", i, civ_avail_20[i]);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockGameType:%d", lock_type_31);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bGameType:%d", field_30);
                ((Log4sFn_433ED0)sub_4378C0)(field_c, 8, "PRESET: m_sGameFilename:%s", game_file_32);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockMapTypeAvail:%d", lock_map_146);
                for (i = 0; i < 16; i++)
                    ((Log5Fn_433ED0)sub_4378C0)(field_c, 8, "PRESET: m_bMapTypeAvail[%d]:%d", i, map_avail_136[i]);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockMapSize:%d", lock_size_148);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bMapSize:%d", map_size_147);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockDifficulty:%d", lock_diff_14a);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bDifficulty:%d", difficulty_149);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockResources:%d", lock_res_14c);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bResources:%d", resources_14b);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockPopulation:%d", lock_pop_154);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_dPopulation:%d", population_150);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockGamespeed:%d", lock_speed_156);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bGamespeed:%d", speed_155);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bLockTeamBonuses:%d", lock_bonus_176);
                ((Log4Fn_433550)sub_4378C0)(field_c, 8, "PRESET: m_bTeamBonuses:%d", bonuses_175);
                ((Log3Fn_433550)sub_4378C0)(field_c, 8, "PRESET: More to come later if need be...");
                if (field_30 == 4 || field_30 == 5)
                    ((Log4Fn_433550)sub_4378C0)(field_c, 8, "Attempting to launch lobby restore game", field_18);
                else
                    ((Log4Fn_433550)sub_4378C0)(field_c, 8, "Attempting to launch lobby game", field_18);
                Satisfy_434460(0);
                return 0;
            }
            ((Log4Fn_433550)sub_4378C0)(field_c, 8, "    wrong size for data!!", field_18);
            Satisfy_434460(0);
            field_17c = 1;
            return 0;
        }
        ((Log4Fn_433550)sub_4378C0)(field_c, 8, "    hr != OK - PresetData not supported", field_18);
        Satisfy_434460(0);
        return 0;
    }
    ((Log4Fn_433550)sub_4378C0)(field_c, 8, "Guid doesn't match AGE_PresetGuid", field_18);
    return 0;
}

// 0x434460 — satisfyLobbyLaunchCriteria: record a player id (1) or the
// retrieved presets (0); once both are in, launch (restore for types 4/5).
MATCH_FUNC(0x434460)
void C_lobby_433550::Satisfy_434460(int what)
{
    if (g_664520->M_42D490())
        field_188 = 1;
    if (what == 1)
    {
        field_188 = 1;
        ((Log3Fn_433550)sub_4378C0)(field_c, 8, "satisfyLobbyLaunchCriteria: PLAYER_ID_SET");
    }
    else if (what == 0)
    {
        field_184 = 1;
        ((Log3Fn_433550)sub_4378C0)(field_c, 8, "satisfyLobbyLaunchCriteria: PRESETS_RETRIEVED");
    }
    if (field_188 && field_184 && !field_180)
    {
        field_180 = 1;
        if (field_30 != 4 && field_30 != 5)
        {
            ((Log3Fn_433550)sub_4378C0)(field_c, 8, "satisfyLobbyLaunchCriteria: Launching regular");
            ((T5BB930Game*)g_6645c4)->M_5BB930(0);
            return;
        }
        ((Log3Fn_433550)sub_4378C0)(field_c, 8, "satisfyLobbyLaunchCriteria: Launching restore");
        ((T5BB930Game*)g_6645c4)->M_5BB930(1);
    }
}

// 0x434530 — when the presets arrived (+0x178), log and copy the 0x158-byte
// AgePresetData block (+0x20) into the caller buffer; return 1, else 0.
MATCH_FUNC(0x434530)
int C_lobby_433550::Presets_434530(int* out)
{
    if (field_178 == 0)
        return 0;
    sub_4378C0(field_c, 8, 0x650dc8);
    memcpy(out, civ_avail_20, 0x158);
    return 1;
}

// 0x434570 — send the Zone a preset data request (message 7).
MATCH_FUNC(0x434570)
long C_lobby_433550::RequestPresets_434570()
{
    if (!field_18)
        return 0;
    struct { int type_0; int field_4; G433550 app_8; G433550 guid_18; } msg;
    msg.type_0 = 7;
    msg.field_4 = 0;
    msg.app_8 = g_642f88;
    msg.guid_18 = *(G433550*)(g_6645c4->field_24 + 0x920);
    long r = field_8->SendLobbyMessage(0, 0, &msg, 0x28);
    if (r == 0)
        ((Log2Fn_433550)sub_4378C0)(g_669558, "SendLobbyMessage returns OK");
    field_1c->M_424C20(r, "Send Lobby Msg");
    ((Log3Fn_433550)sub_4378C0)(field_c, 8, "Sent zone preset data request.");
    return r;
}

// 0x434640 — wrap `len` bytes in a data message (5) and send it to the Zone.
MATCH_FUNC(0x434640)
long C_lobby_433550::Send_434640(void* data, unsigned int len, G433550 guid)
{
    if (!field_18)
        return 0;
    ((Log4iFn_433550)sub_4378C0)(g_669558, "Sending %d bytes to the Zone (Total message size %d).", len, len + 0x30);
    M433550Msg* m = (M433550Msg*)sub_5F8F60(len + 0x30);
    m->type_0 = 5;
    m->field_4 = 0;
    m->app_8 = g_642f88;
    m->size_28 = len + 0x30;
    m->guid_18 = guid;
    memcpy(m->data_2c, data, len);
    long r = field_8->SendLobbyMessage(0, 0, m, len + 0x30);
    sub_5F90B0(m);
    if (r == 0)
        ((Log2Fn_433550)sub_4378C0)(g_669558, "SendLobbyMessage returns OK");
    field_1c->M_424C20(r, "Send Lobby Msg");
    return r;
}
#endif
