// C_vt61D524 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x410890 — install the vtable at 0x61D524 and forward to 0x440B30.
extern void sub_440B30();
class S410890 {
public:
    void M_410890();
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td410890 {
public:
    void Other_410890();
};
class Sd410870 {
public:
    Sd410870* D_410870(int flags);
};
// 0x410850 — base init (0x440A90), then this class's vtable and an empty
// message buffer at +0xCEC.
class B410850 { public: void Init_440A90(); };
class S410850 {
public:
    S410850* Init_410850();
    static void __cdecl Log_4108A0(S410850* self, char* fmt, ...);
};
MATCH_FUNC(0x410850)
S410850* S410850::Init_410850()
{
    ((B410850*)this)->Init_440A90();
    *(void**)this = (void*)0x61D524;
    *((char*)this + 0xcec) = 0;
    return this;
}

MATCH_FUNC(0x410870)
Sd410870* Sd410870::D_410870(int flags)
{
    ((Td410890*)this)->Other_410890();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x410890)
void S410890::M_410890()
{
    *(void**)this = (void*)0x61D524;
    sub_440B30();
}

// 0x4108A0 — format into the +0xCEC buffer and pass it to the (empty) debug
// sink 0x4378C0.
extern "C" int __cdecl sub_5FD11E(char* buf, char* fmt, void* args);   // vsprintf
typedef void (__cdecl* Fn4378C0_3)(void* self, const char* fmt, char* s);
extern "C" void __cdecl sub_4378C0(void* self, const char* fmt, ...);
MATCH_FUNC(0x4108A0)
void __cdecl S410850::Log_4108A0(S410850* self, char* fmt, ...)
{
    char* buf = (char*)self + 0xcec;
    sub_5FD11E(buf, fmt, (char*)&fmt + 4);
    ((Fn4378C0_3)sub_4378C0)(self, (const char*)0x64d2b8, buf);
}
