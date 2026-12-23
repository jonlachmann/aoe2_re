// C_vt61D524 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "vtable.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt61D524.hpp"
#include "matched_mem.h"


// 0x410890 — install the vtable at 0x61D524 and forward to 0x440B30.
#include "game/T440B30.hpp"
#include "app/S410890.hpp"

// Scalar deleting destructor wrappers.

// 0x410850 — base init (0x440A90), then this class's vtable and an empty
// message buffer at +0xCEC.
#include "gfx/C_vt61E948.hpp"   // folded: B410850, T440A90
MATCH_FUNC(0x410850)
C_vt61D524* C_vt61D524::Init_410850()
{
    ((TDebugLog*)this)->Init_440A90();
    SET_VTABLE(this, 61D524);
    *((char*)this + sizeof(TDebugLog)) = 0;
    return this;
}

MATCH_FUNC(0x410870)
C_vt61D524* C_vt61D524::D_410870(int flags)
{
    ((Td410890*)this)->Other_410890();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
MATCH_FUNC(0x410890)
void S410890::M_410890()
{
    SET_VTABLE(this, 61D524);
    ((T440B30*)this)->Other_440B30();
}

// 0x4108A0 — format into the +0xCEC buffer and pass it to the (empty) debug
// sink 0x4378C0.
typedef void (__cdecl* Fn4378C0_3)(void* self, const char* fmt, char* s);
#include "globals.hpp"
MATCH_FUNC(0x4108A0)
void __cdecl C_vt61D524::Log_4108A0(C_vt61D524* self, char* fmt, ...)
{
    char* buf = (char*)self + sizeof(TDebugLog);
    va_list ap;
    va_start(ap, fmt);
    vsprintf_5FD11E(buf, fmt, ap);
    ((Fn4378C0_3)sub_4378C0)(self, (const char*)ADDR(0x64d2b8), buf);
}
