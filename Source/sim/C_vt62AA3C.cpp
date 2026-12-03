#include "C_vt62AA3C.hpp"

// 0x58A350 — mode 1 allocates a 0x4C object and calls 589AF0(arg); other modes
// return 0. The ctor 589AF0 reads a word arg and inits the object fields.
class S58A350 {
public:
    S58A350(short arg);
    char pad_00[0x4c];
};

MATCH_FUNC(0x58A350)
void* C_vt62AA3C::Vt_58A350(short mode, int arg)
{
    if (mode != 1)
        return 0;
    return new S58A350(arg);
}

MATCH_FUNC(0x58A5C0)
bool __stdcall C_vt62AA3C::M_58A5C0(char* p)
{
    return *(short*)(p + 6) == 7;
}
