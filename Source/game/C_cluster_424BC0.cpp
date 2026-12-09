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
#endif
