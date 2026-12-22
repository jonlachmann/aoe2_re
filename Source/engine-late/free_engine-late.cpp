// free_engine-late — engine-late region free functions migrated from
// Source/simple. Partial struct declarations travel with their bodies.
#include "Function.hpp"

// 0x5DCC30 — clear the C_cluster_522D20 container's +0x2C..+0x38 counters
// (called by its ctor 0x522C70 on itself; formerly the S5DCC30 view).
#include "sim/C_cluster_522D20.hpp"

// 0x5DF040 (main game view edge scroll) lives in C_vt62D080.cpp.

// 0x5ECE26.. — function-pointer global thunks.
extern void (__cdecl *g_iat_VerQueryValueA_61C3B0)();
extern void (__cdecl *g_iat_GetFileVersionInfoA_61C3A8)();
extern void (__cdecl *g_iat_GetFileVersionInfoSizeA_61C3AC)();
extern void (__cdecl *g_iat_ICInfo_61C268)();
extern void (__cdecl *g_iat_MCIWndCreateA_61C26C)();
extern void (__cdecl *g_iat_DPLAYX_ord2_61C020)();
extern void (__cdecl *g_iat_DSOUND_ord1_61C02C)();
extern void (__cdecl *g_iat_ImmSetOpenStatus_61C0B4)();
extern void (__cdecl *g_iat_ImmGetContext_61C0AC)();
extern void (__cdecl *g_iat_ImmReleaseContext_61C0C0)();


MATCH_FUNC(0x5DCC30)
void C_cluster_522D20::M_5DCC30()
{
    int zero = 0;
    this->f_2c = zero;
    this->f_30 = zero;
    this->field_34 = zero;
    this->field_38 = zero;
}

MATCH_FUNC(0x5EC8EE)
void M_5EC8EE()
{
}

MATCH_FUNC(0x5ECE26)
void __cdecl sub_5ECE26() { g_iat_VerQueryValueA_61C3B0(); }

MATCH_FUNC(0x5ECE2C)
void __cdecl sub_5ECE2C() { g_iat_GetFileVersionInfoA_61C3A8(); }

MATCH_FUNC(0x5ECE32)
void __cdecl sub_5ECE32() { g_iat_GetFileVersionInfoSizeA_61C3AC(); }

MATCH_FUNC(0x5ECE38)
void __cdecl sub_5ECE38() { g_iat_ICInfo_61C268(); }

MATCH_FUNC(0x5ECE3E)
void __cdecl sub_5ECE3E() { g_iat_MCIWndCreateA_61C26C(); }

MATCH_FUNC(0x5ECE50)
void __cdecl sub_5ECE50() { g_iat_DPLAYX_ord2_61C020(); }

MATCH_FUNC(0x5ECE56)
void __cdecl sub_5ECE56() { g_iat_DSOUND_ord1_61C02C(); }

MATCH_FUNC(0x5ED915)
int M_5ED915()
{
    return 0xad90;
}

MATCH_FUNC(0x5ED9DC)
void __cdecl sub_5ED9DC() { g_iat_ImmSetOpenStatus_61C0B4(); }

MATCH_FUNC(0x5ED9E2)
void __cdecl sub_5ED9E2() { g_iat_ImmGetContext_61C0AC(); }

MATCH_FUNC(0x5ED9EE)
void __cdecl sub_5ED9EE() { g_iat_ImmReleaseContext_61C0C0(); }
