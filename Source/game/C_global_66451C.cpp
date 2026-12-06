#include "C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "game/C_cluster_437740.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt622060.hpp"

// 0x4263E0 — forward to the +0x15E8 record table (0x437520).
MATCH_FUNC(0x4263E0)
int C_global_66451C::M_4263E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return field_15e8->M_437520(a1, a2, a3, a4, a5, a6, a7);
}

// 0x426420 — check the +0x1610 player settings: with pending entries
// (+0x4) poll 0x424430(&result, &b, &d); on 2/0/other-than-1,4 show
// string 0x2336 (2 only), reset (0x4242F0) and flag the app's +0x149C screen
// (+0x17A8 = 1, kept at +0x4700). Otherwise take the result from the +0x15E8
// table (0x437760, or 0x4377C0 by turn when networked). A result that
// 0x4243A0 rejects resets the settings (0x4241B0) and shows string 0x2333.
// Stores the world time at +0x1614 and returns the result.
MATCH_FUNC(0x426420)
int C_global_66451C::M_426420()
{
#ifndef MATCHED_NATIVE
    int result = 0;
    int b = 1;
    unsigned int t = g_6645c4->field_41c->world_time_10;
    char buf[260];
    if (field_1610->field_4 > 0) {
        int d;
        int r = field_1610->M_424430(&result, &b, &d);
        if (r != 1) {
            C_cluster_423AC0* s = field_1610;
            strcpy(buf, s->text_420);
            if (r == 2) {
                C_vt622060* p = (C_vt622060*)g_66EA48.Get_49F620();
                if (p)
                    p->M_4A5CE0(0x2336, 0, 0x1c2, 0x64, 1);
                field_1610->M_4242F0();
                field_4700 = (int)g_6645c4->field_149c;
                if (field_4700)
                    *(int*)((char*)field_4700 + 0x17a8) = 1;
            } else if (r == 0) {
                field_4700 = (int)g_6645c4->field_149c;
                if (field_4700)
                    *(int*)((char*)field_4700 + 0x17a8) = 1;
            } else if (r != 4) {
                s->M_4242F0();
                field_4700 = (int)g_6645c4->field_149c;
                if (field_4700)
                    *(int*)((char*)field_4700 + 0x17a8) = 1;
            }
        }
    } else if (field_1e38 == 3) {
        result = field_15e8->M_437760(&b);
    } else if (field_10e4 == 0) {
        result = field_15e8->M_437760(&b);
    } else {
        result = field_15e8->M_4377C0(field_10c8, &b);
    }
    if (result && field_1610->field_0 > 0) {
        if (!field_1610->M_4243A0(result, b, t)) {
            field_1610->M_4241B0();
            C_vt622060* p = (C_vt622060*)g_66EA48.Get_49F620();
            if (p)
                p->M_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
        }
    }
    field_1614 = t;
    return result;
#else
    return 0;
#endif
}

// 0x42D0D0 — session status code: 15/14/13 for the post-turn-6 / state-5
// cases, 12 options pending (+0x1E30), 9 (g_665348), 7 (+0x1C), 6/5 when the
// +0x1318 GUID differs from +0x12FC/+0x12DC, 4 DirectPlay up, 3 networked,
// else 2 when +0x10E0 == 1, 1 otherwise.
extern int g_665348;
extern int g_665340;
MATCH_FUNC(0x42D0D0)
int C_global_66451C::M_42D0D0()
{
    if (M_42D210() && field_10c8 >= 6)
        return 15;
    if (field_1e38 == 5 && field_10c8 >= 6)
        return 14;
    if (field_1e38 == 5 && field_10c8 < 6)
        return 13;
    if (field_1e30)
        return 12;
    if (g_665348)
        return 9;
    if (field_1c)
        return 7;
    if (memcmp(guid_12fc, guid_1318, 16))
        return 6;
    if (memcmp(guid_12dc, guid_1318, 16))
        return 5;
    if (g_665340)
        return 4;
    if (field_10e4)
        return 3;
    return field_10e0 == 1 ? 2 : 1;
}

// 0x42D580 — player state of slot p (+0x1FB4), 0 outside 1..count_12d8.
MATCH_FUNC(0x42D580)
int C_global_66451C::M_42D580(unsigned int player)
{
    if (player >= 1 && player <= count_12d8)
        return array_1fb4[player];
    return 0;
}

// 0x42F130 — refresh player slot a1 from its DirectPlay id (+0x1E44) by the
// +0x1FB4 state: 0/3 and 1/4 drop the id (+0x1E74 = 0/1); 6 flags +0x1E74 and
// joins 2/5, which query IDirectPlay::GetPlayerName (slot 0x54) twice (size,
// then a calloc'd DPNAME). Copy the short/long names into the +0x12C8/+0x12CC
// 0x80-byte rows on success; "Error!" on DPERR_INVALIDPARAMS/BUFFERTOOSMALL/
// INVALIDPLAYER; DPERR 0x88770096 in state 3 reports a missing player ('?'
// message through 0x427550). Unknown states write "Error". With a2, notify
// 0x428460(0x17AC).
#ifndef MATCHED_NATIVE
struct DPName42F130 {
    int dwSize;
    int dwFlags;
    char* shortName;              // +0x08
    char* longName;               // +0x0C
};
typedef long (__stdcall *GetPlayerName42F130)(void* self, int id, void* data, unsigned long* size);
struct IDPVtbl42F130 {
    void* slots[21];
    GetPlayerName42F130 GetPlayerName; // +0x54
};
struct IDP42F130 {
    IDPVtbl42F130* vtbl;
};
extern int g_665340;
#include "globals.hpp"
extern void __cdecl sub_4378C0(int a1, ...);
typedef void (__cdecl *Log4Fn_42F130)(int h, int lvl, const char* fmt, char* s);
typedef void (__cdecl *Log2Fn_42F130)(int h, const char* s);
typedef void (__cdecl *Log3Fn_42F130)(int h, const char* fmt, int v);
extern void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);
extern void __cdecl sub_5F90B0(void* p);
#define DP_42F130 ((IDP42F130*)g_665340)
struct Msg42F130 {
    char type;                    // +0 '?' = missing-player report
    int player;                   // +4 DirectPlay id
};
#endif
MATCH_FUNC(0x42F130)
void C_global_66451C::M_42F130(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    int state = array_1fb4[a1];
    int id = array_1e44[a1];
    switch (state) {
    case 0:
    case 3:
        array_1e44[a1] = 0;
        array_1e74[a1] = 0;
        if (a2)
            M_428460(0x17ac);
        return;
    case 1:
    case 4:
        array_1e44[a1] = 0;
        array_1e74[a1] = 1;
        break;
    case 6:
        array_1e74[a1] = 1;
    case 2:
    case 5:
    {
        if (id == 0)
            return;
        unsigned long size = 0;
        DP_42F130->vtbl->GetPlayerName(DP_42F130, id, 0, &size);
        DPName42F130* name = (DPName42F130*)sub_5F8FF0(size, 1);
        long hr = DP_42F130->vtbl->GetPlayerName(DP_42F130, id, name, &size);
        switch (hr) {
        case (long)0x88770082:
        case (long)0x80070057:
        case (long)0x8877001e:
            strcpy(field_12c8 + a1 * 0x80, "Error!");
            array_1fb4[a1] = 0;
            break;
        default:
            array_1fb4[a1] = 0;
            array_1e44[a1] = 0;
            break;
        case 0:
            strcpy(field_12c8 + a1 * 0x80, name->shortName);
            strcpy(field_12cc + a1 * 0x80, name->longName);
            ((Log4Fn_42F130)sub_4378C0)(field_160c, 8, "UpdatePlayer: player name %s", name->longName);
            array_1fb4[a1] = 2;
            break;
        case (long)0x88770096:
            if (field_1e38 == 3) {
                array_1fb4[a1] = 2;
                if (M_42D610(a1)) {
                    Msg42F130 msg;
                    ((Log2Fn_42F130)sub_4378C0)(g_669558, "INVALID PLAYER");
                    msg.player = id;
                    ((Log3Fn_42F130)sub_4378C0)(g_669558, "TX Missing Player report for player %d", id);
                    msg.type = '?';
                    M_427550(0, (char*)&msg, 8, 0, 0, 1);
                }
            }
            break;
        }
        sub_5F90B0(name);
        break;
    }
    default:
        strcpy(field_12c8 + a1 * 0x80, "Error");
        return;
    }
    if (a2)
        M_428460(0x17ac);
#endif
}

// 0x42F5F0 — 1 when not networked (+0x10E4 == 0), else turn +0x10C8 > 6.
MATCH_FUNC(0x42F5F0)
int C_global_66451C::M_42F5F0()
{
    if (field_10e4 == 0)
        return 1;
    return field_10c8 > 6;
}

// 0x42F640 — like 0x42F5F0, but before turn 7 run 0x428C20(0, 1) and poll
// 0x426740(0), returning 0.
MATCH_FUNC(0x42F640)
int C_global_66451C::M_42F640()
{
    if (field_10e4 == 0)
        return 1;
    if (field_10c8 > 6)
        return 1;
    this->M_428C20(0, 1);
    this->M_426740(0);
    return 0;
}

// 0x42FAE0 — host sets the options block: reject len > 2000, reset (0x42FB90),
// copy buf into a new len+1 block at +0x4 (+0x2010 = len), flag +0x1E30 when
// +0x1C is set, and log the size.
#ifndef MATCHED_NATIVE
typedef void (__cdecl *Log3Fn_42FAE0)(int h, const char* fmt, unsigned int v);
#endif
MATCH_FUNC(0x42FAE0)
int C_global_66451C::M_42FAE0(char* buf, unsigned int len)
{
#ifndef MATCHED_NATIVE
    if (len > 2000)
        return 0;
    this->M_42FB90();
    if (buf != 0 && len != 0) {
        field_4 = (char*)operator new(len + 1);
        if (field_4 == 0)
            return 0;
        memcpy(field_4, buf, len);
        field_2010 = len;
    }
    if (field_1c != 0)
        field_1e30 = 1;
    ((Log3Fn_42FAE0)sub_4378C0)(g_669558, "Host Set Options to size %d", len);
#endif
    return 1;
}

MATCH_FUNC(0x42FD20)
void C_global_66451C::Init_42FD20()
{
    field_17e4 = -1;
    field_1b7c = 0;
    this->Hook_4308C0();
    field_17f8 = 0;
    field_1bb4 = 1;
}

MATCH_FUNC(0x42FD60)
void C_global_66451C::Init_42FD60()
{
    field_1a50 = -1;
    for (int i = 0; i < 10; ++i) {
        array_1a64[i] = 0;
        array_1adc[i] = 0xc800;
        array_1b04[i] = 0xc800;
        array_1b80[i] = 0;
    }
    field_1bac = 0;
    field_1bb8 = 0x100;
}

MATCH_FUNC(0x42FBC0)
int C_global_66451C::Get_42FBC0()
{
    return field_2008;
}

MATCH_FUNC(0x4308C0)
void C_global_66451C::Hook_4308C0()
{
    for (int i = 0; i < 8; ++i)
        ((unsigned char*)this)[0x3860 + i * 0x20c] = 0;
}

MATCH_FUNC(0x432B30)
void C_global_66451C::Set_432B30(int index, int v)
{
    array_267C[index] = v;
}

extern int __cdecl sub_5FDA2B(int a1);                              // _close

// 0x431680 — two chained helper calls.
MATCH_FUNC(0x431680)
void C_global_66451C::M_431680()
{
    this->Hook_4316A0();
    this->Other_431710();
}

// 0x4316A0 — close the +0x17E4 handle (unless -1), reset through 0x42FD20, then
// dispatch a 12-byte "^3" descriptor through 0x427550 using the +0x1E44 table
// entry selected by 0x42FBC0 (arguments built right-to-left: table id, length,
// buffer, 0, 0, 1). Finally, if +0x10E0 is set, notify through 0x428470 with
// message 0x17AA.
MATCH_FUNC(0x4316A0)
void C_global_66451C::Hook_4316A0()
{
    if (field_17e4 != -1)
    {
        sub_5FDA2B(field_17e4);
        this->Init_42FD20();
        char buf[0xc];
        buf[0] = 0x5e;
        buf[1] = 0x33;
        this->M_427550(array_1e44[this->Get_42FBC0()], buf, 0xc, 0, 0, 1);
    }
    if (field_10e0 != 0)
        this->M_428470(0x17aa, field_10e0);
}

#pragma intrinsic(strcpy)

// 0x432C50 — when the first argument is zero, run 0x4316A0 and clear the
// +0x352C marker; otherwise, when a name is supplied, set the marker and copy
// the name into the +0x3530 buffer.
MATCH_FUNC(0x432C50)
void C_global_66451C::M_432C50(int a1, char* a2)
{
    if (a1 == 0)
    {
        this->Hook_4316A0();
        field_352c = 0;
        return;
    }
    if (a2 != 0)
    {
        field_352c = 1;
        strcpy(text_3530, a2);
    }
}

#pragma function(strcpy)
