#include "C_global_66451C.hpp"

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
