// C_cluster_424BC0 — the 8-byte DirectPlay error reporter: the window handle
// (+0x00) and a last-error slot (+0x04). Ctor 0x424BC0; the report method
// 0x424C20 (hr, where) is called by the comm object (its +0x1604, see
// C_global_66451C.cpp / C_cluster_42AEE0.cpp) and the lobby (TLobbyHandler +0x1C).
// The lobby still uses its T433550Node / T433550Rep views.
#include "ptrint.h"
#include "game/C_cluster_424BC0.hpp"
#include "crt/win32_imports.hpp"

MATCH_FUNC(0x424BC0)
TDPlayErrorReporter* TDPlayErrorReporter::Init_424BC0(PTRINT v)
{
    hwnd_0 = v;
    lastError_4 = 0;
    return this;
}

#ifndef MATCHED_NATIVE
// 0x424BE0 — post WM_USER (msg, param) to the window and log it.
#include "globals.hpp"
extern PTRINT g_debug_log_669558;
typedef void (__cdecl *Log4Fn_424BE0)(int h, const char* s, int a, int b);
MATCH_FUNC(0x424BE0)
void TDPlayErrorReporter::Post_424BE0(int msg, int param)
{
    PostMessageA((void*)hwnd_0, 0x400, msg, param);
    ((Log4Fn_424BE0)sub_4378C0)(g_debug_log_669558,
        "COMM: Send msg to window WM_USER  Msg=%d  Param=%d ", msg, param);
}

// 0x424C20 — report a failed DirectPlay call: log it, keep hr at +0x04 and
// log/post (0x424BE0) a message per DPERR_* code. The unreachable `case 0`
// (DP_OK) is what gives the original's case tree (VC6 picks the pivots by case
// count); every case returns except 0x80070005, whose `break` puts its jump at
// the head of the cross-jump list so 0x8877000A / 0x88770140 merge into it.
typedef void (__cdecl *Log2Fn_424C20)(int h, const char* s);
typedef void (__cdecl *Log4Fn_424C20)(int h, const char* s, long a, const char* b);
typedef void (__cdecl *Log5Fn_424C20)(int h, const char* s, const char* a, long b, long c);
MATCH_FUNC(0x424C20)
void TDPlayErrorReporter::ReportError_424C20(long hr, const char* where)
{
    if (hr == 0)
        return;
    ((Log4Fn_424C20)sub_4378C0)(g_debug_log_669558, "+++COMM______DP CALL FAILED_(Code %u)_____ %s____", hr, where);
    lastError_4 = hr;
    switch (hr) {
    case 0:     // DP_OK: unreachable after the early return, but counts in the case tree
        return;
    case (long)0x80004002:
        Post_424BE0(0x17b5, 0);
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! No Interface");
        return;
    case (long)0x80004001:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Unsupported.");
        return;
    case (long)0x8000000A:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "COM Error pending");
        return;
    case (long)0x80004003:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "COM Invalid Pointer");
        return;
    case (long)0x80040110:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! COMM: CLASS NO AGGREGATION.");
        return;
    case (long)0x80004005:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! GENERIC (Undefined) ERROR ");
        Post_424BE0(0x17b5, 0);
        return;
    case (long)0x80004004:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "COM Aborted");
        return;
    case (long)0x80070005:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "COM error Access Denied");
        Post_424BE0(0x17b7, 0);
        break;
    case (long)0x80070057:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Invalid Params");
        return;
    case (long)0x8007000E:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Out Of Memory");
        return;
    case (long)0x80070006:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "COM Invalid Handle");
        return;
    case (long)0x88770005:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Already Initialized");
        return;
    case (long)0x88770014:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Active Players - command invalid with active players.");
        return;
    case (long)0x8877000A:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Access Denied - busy service or invalid use of host commands.");
        Post_424BE0(0x17b7, 0);
        return;
    case (long)0x8877001E:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Buffer size failure (SMALL)");
        return;
    case (long)0x88770028:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't Add Player");
        Post_424BE0(0x17b4, 0);
        return;
    case (long)0x88770032:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't Create Group");
        return;
    case (long)0x8877003C:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't create player.");
        return;
    case (long)0x88770046:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't create session.");
        return;
    case (long)0x88770050:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Device caps are not available.");
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! ERROR!");
        return;
    case (long)0x8877005A:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Exception Raised");
        return;
    case (long)0x88770078:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Invalid Flags");
        return;
    case (long)0x8877009B:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Invalid Group");
        return;
    case (long)0x88770082:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Invalid Object");
        return;
    case (long)0x88770096:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Invalid Player");
        return;
    case (long)0x887700A0:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Not able to do multipayer!");
        return;
    case (long)0x887700AA:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! No Connection");
        return;
    case (long)0x887700BE:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! No messages");
        return;
    case (long)0x887700C8:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! No name server running!");
        return;
    case (long)0x8877010E:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Busy Rcvd");
        return;
    case (long)0x88770122:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Unable to create server");
        return;
    case (long)0x8877015E:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! The session is in the process of connecting");
        return;
    case (long)0x88770154:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! The secure password is invalid.");
        return;
    case (long)0x8877014A:
        Post_424BE0(0x17b4, 0);
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! The session is in the process of connecting");
        return;
    case (long)0x887700D2:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! No players are connected!");
        return;
    case (long)0x887700DC:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! No sessions are available");
        return;
    case (long)0x8877012C:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Player Lost connection.");
        return;
    case (long)0x887700E6:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Send overflow!");
        return;
    case (long)0x88770136:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Lost connection to session.");
        Post_424BE0(0x17b1, 0);
        return;
    case (long)0x887700F0:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! COMM TIMEOUT Rcvd from HOST connection.");
        Post_424BE0(0x17c2, 0);
        return;
    case (long)0x887700FA:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Communications / Session is Unavailable");
        Post_424BE0(0x17b4, 0);
        return;
    case (long)0x88770140:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Unknown application specified");
        Post_424BE0(0x17b7, 0);
        return;
    case (long)0x88770118:
        Post_424BE0(0x17b7, 0);
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! User Cancel");
        return;
    case (long)0x887703E8:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Buffer size failure (LARGE)");
        return;
    case (long)0x88770410:
        return;
    case (long)0x887703FC:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Application has not been started yet.");
        return;
    case (long)0x887703F2:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't start the application.");
        return;
    case (long)0x8877041A:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Unknown application specified");
        return;
    case (long)0x887707D0:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Security authentify failed.");
        return;
    case (long)0x8877042E:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Not A Lobby Session");
        return;
    case (long)0x887707DA:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't load security SSPI package.");
        return;
    case (long)0x887707F8:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't load security package.");
        return;
    case (long)0x887707EE:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! The security sign failed.");
        return;
    case (long)0x887707E4:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! The encryption failed.");
        return;
    case (long)0x8877080C:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! Can't load CAPI");
        return;
    default:
        ((Log5Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! %s: Unhandled DP ERROR/exception in call.  Result=%ld  (%d)", where, hr, hr);
        return;
    case (long)0x88770820:
        ((Log2Fn_424C20)sub_4378C0)(g_debug_log_669558, "!!! The secure logon failed.");
        return;
    }
}
#endif
