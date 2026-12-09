// C_cluster_424BC0 — the 8-byte DirectPlay error reporter: the window handle
// (+0x00) and a last-error slot (+0x04). Ctor 0x424BC0; the report method
// 0x424C20 (hr, where) is called by the comm object (its +0x1604, see
// C_global_66451C.cpp / C_cluster_42AEE0.cpp) and the lobby (C_lobby_433550 +0x1C).
// The lobby still uses its T433550Node / T433550Rep views.
#include "game/C_cluster_424BC0.hpp"

MATCH_FUNC(0x424BC0)
S424BC0* S424BC0::Init_424BC0(int v)
{
    field_0 = v;
    field_4 = 0;
    return this;
}

#ifndef MATCHED_NATIVE
// 0x424BE0 — post WM_USER (msg, param) to the window and log it.
extern "C" __declspec(dllimport) int __stdcall PostMessageA(void* hwnd, unsigned int msg, unsigned int wp, long lp);
extern void __cdecl sub_4378C0(int a1, ...);
extern int g_669558;
typedef void (__cdecl *Log4Fn_424BE0)(int h, const char* s, int a, int b);
class S424BE0 {
public:
    void* hwnd_0;                 // +0x00
    void Post_424BE0(int msg, int param);
};
MATCH_FUNC(0x424BE0)
void S424BE0::Post_424BE0(int msg, int param)
{
    PostMessageA(hwnd_0, 0x400, msg, param);
    ((Log4Fn_424BE0)sub_4378C0)(g_669558,
        "COMM: Send msg to window WM_USER  Msg=%d  Param=%d ", msg, param);
}

// 0x424C20 — report a failed DirectPlay call: log it, keep hr at +0x04 and
// log/post (0x424BE0) a message per DPERR_* code. WIP: same compare tree and
// jump tables, but the original cross-jumps every third log block (the ones
// whose round-robin reg is edx, scheduled push-str-first) into a shared tail;
// ours never merges (tried return vs break, inline helper, direct callee).
typedef void (__cdecl *Log2Fn_424C20)(int h, const char* s);
typedef void (__cdecl *Log4Fn_424C20)(int h, const char* s, long a, const char* b);
typedef void (__cdecl *Log5Fn_424C20)(int h, const char* s, const char* a, long b, long c);
WIP_FUNC(0x424C20)
void S424BC0::M_424C20(long hr, const char* where)
{
    if (hr == 0)
        return;
    ((Log4Fn_424C20)sub_4378C0)(g_669558, "+++COMM______DP CALL FAILED_(Code %u)_____ %s____", hr, where);
    field_4 = hr;
    switch (hr) {
    case (long)0x80004002:
        ((S424BE0*)this)->Post_424BE0(0x17b5, 0);
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! No Interface");
        break;
    case (long)0x80004001:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Unsupported.");
        break;
    case (long)0x8000000A:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "COM Error pending");
        break;
    case (long)0x80004003:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "COM Invalid Pointer");
        break;
    case (long)0x80040110:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! COMM: CLASS NO AGGREGATION.");
        break;
    case (long)0x80004005:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! GENERIC (Undefined) ERROR ");
        ((S424BE0*)this)->Post_424BE0(0x17b5, 0);
        break;
    case (long)0x80004004:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "COM Aborted");
        break;
    case (long)0x80070005:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "COM error Access Denied");
        ((S424BE0*)this)->Post_424BE0(0x17b7, 0);
        break;
    case (long)0x80070057:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Invalid Params");
        break;
    case (long)0x8007000E:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Out Of Memory");
        break;
    case (long)0x80070006:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "COM Invalid Handle");
        break;
    case (long)0x88770005:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Already Initialized");
        break;
    case (long)0x88770014:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Active Players - command invalid with active players.");
        break;
    case (long)0x8877000A:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Access Denied - busy service or invalid use of host commands.");
        ((S424BE0*)this)->Post_424BE0(0x17b7, 0);
        break;
    case (long)0x8877001E:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Buffer size failure (SMALL)");
        break;
    case (long)0x88770028:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't Add Player");
        ((S424BE0*)this)->Post_424BE0(0x17b4, 0);
        break;
    case (long)0x88770032:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't Create Group");
        break;
    case (long)0x8877003C:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't create player.");
        break;
    case (long)0x88770046:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't create session.");
        break;
    case (long)0x88770050:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Device caps are not available.");
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! ERROR!");
        break;
    case (long)0x8877005A:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Exception Raised");
        break;
    case (long)0x88770078:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Invalid Flags");
        break;
    case (long)0x8877009B:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Invalid Group");
        break;
    case (long)0x88770082:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Invalid Object");
        break;
    case (long)0x88770096:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Invalid Player");
        break;
    case (long)0x887700A0:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Not able to do multipayer!");
        break;
    case (long)0x887700AA:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! No Connection");
        break;
    case (long)0x887700BE:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! No messages");
        break;
    case (long)0x887700C8:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! No name server running!");
        break;
    case (long)0x8877010E:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Busy Rcvd");
        break;
    case (long)0x88770122:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Unable to create server");
        break;
    case (long)0x8877015E:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! The session is in the process of connecting");
        break;
    case (long)0x88770154:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! The secure password is invalid.");
        break;
    case (long)0x8877014A:
        ((S424BE0*)this)->Post_424BE0(0x17b4, 0);
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! The session is in the process of connecting");
        break;
    case (long)0x887700D2:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! No players are connected!");
        break;
    case (long)0x887700DC:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! No sessions are available");
        break;
    case (long)0x8877012C:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Player Lost connection.");
        break;
    case (long)0x887700E6:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Send overflow!");
        break;
    case (long)0x88770136:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Lost connection to session.");
        ((S424BE0*)this)->Post_424BE0(0x17b1, 0);
        break;
    case (long)0x887700F0:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! COMM TIMEOUT Rcvd from HOST connection.");
        ((S424BE0*)this)->Post_424BE0(0x17c2, 0);
        break;
    case (long)0x887700FA:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Communications / Session is Unavailable");
        ((S424BE0*)this)->Post_424BE0(0x17b4, 0);
        break;
    case (long)0x88770140:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Unknown application specified");
        ((S424BE0*)this)->Post_424BE0(0x17b7, 0);
        break;
    case (long)0x88770118:
        ((S424BE0*)this)->Post_424BE0(0x17b7, 0);
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! User Cancel");
        break;
    case (long)0x887703E8:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Buffer size failure (LARGE)");
        break;
    case (long)0x88770410:
        break;
    case (long)0x887703FC:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Application has not been started yet.");
        break;
    case (long)0x887703F2:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't start the application.");
        break;
    case (long)0x8877041A:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Unknown application specified");
        break;
    case (long)0x887707D0:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Security authentify failed.");
        break;
    case (long)0x8877042E:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Not A Lobby Session");
        break;
    case (long)0x887707DA:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't load security SSPI package.");
        break;
    case (long)0x887707F8:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't load security package.");
        break;
    case (long)0x887707EE:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! The security sign failed.");
        break;
    case (long)0x887707E4:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! The encryption failed.");
        break;
    case (long)0x8877080C:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! Can't load CAPI");
        break;
    default:
        ((Log5Fn_424C20)sub_4378C0)(g_669558, "!!! %s: Unhandled DP ERROR/exception in call.  Result=%ld  (%d)", where, hr, hr);
        break;
    case (long)0x88770820:
        ((Log2Fn_424C20)sub_4378C0)(g_669558, "!!! The secure logon failed.");
        break;
    }
}
#endif
