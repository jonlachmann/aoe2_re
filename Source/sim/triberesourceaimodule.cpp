#include "ptrint.h"
#include "C_vt629AB0.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "vtable.h"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write

// 0x56C410 — constructor: module base (name 0x64D460, id 0x3EF), no AI
// player yet, count resources.
MATCH_FUNC(0x56C410)
TribeResourceAIModule* TribeResourceAIModule::Init_56C410(int a1, int a2, int count, int a4, int a5, int a6)
{
    this->Init_411450(g_str_resource_ai_64D460, 0x3ef, a2, a1);
    this->ai_f0 = 0;
    this->count_f4 = count;
    SET_VTABLE(this, 629AB0);
    return this;
}

MATCH_FUNC(0x56C450)
TribeResourceAIModule* TribeResourceAIModule::D_56C450(int flags)
{
    Init_56C4F0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x56C470 — load constructor: module base (name "ResAI", id 0x3EF), no AI
// player yet, read the resource count. Address-suffixed view so the EH frame
// and vptr store are compiler-emitted.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class B56C470 {
public:
    virtual void v00();
    B56C470(char* name, int id, int a, int b);   // 0x411450
    ~B56C470();
    char pad_04[PAD(0xf0 - 4, 248)];
};
class C_vt629AB0_56C470 : public B56C470 {
public:
    virtual void v00();
    C_vt629AB0_56C470(int a1, int fd);
    Ai629AB0* ai_f0;              // +0xF0
    int count_f4;                 // +0xF4
};
MATCH_FUNC(0x56C470)
C_vt629AB0_56C470::C_vt629AB0_56C470(int a1, int fd)
    : B56C470("ResAI", 0x3ef, a1, 0), ai_f0(0)
{
    sub_4BE980(fd, &count_f4, 4);
}

MATCH_FUNC(0x56C4F0)
void TribeResourceAIModule::Init_56C4F0()
{
    SET_VTABLE(this, 629AB0);
    Dtor_4114F0();
}

// 0x56C500 — save the resource count +0xF4 as one 4-byte field and return 1.
MATCH_FUNC(0x56C500)
int TribeResourceAIModule::Save_56C500(int fd)
{
    sub_4BEBD0(fd, (char*)this + OFF(TribeResourceAIModule, 0xf4, 264), 4);
    return 1;
}

// 0x56C520 — the AI player's stock of resource i, -1 out of range.
MATCH_FUNC(0x56C520)
int TribeResourceAIModule::Stock_56C520(int i)
{
    if (i >= 0 && i < count_f4)
        return (int)ai_f0->player_f0->res_a8[i];
    return -1;
}

// 0x56C560 — 1 if cost has one entry per resource and the AI player's
// resource stock covers every entry.
// The stock chain is the left operand (evaluated before the call, as in the
// original) and no `res` local: `this` then outweighs it for ebx.
MATCH_FUNC(0x56C560)
int TribeResourceAIModule::CanAfford_56C560(Res629AB0* cost)
{
    if (!cost)
        return 0;
    if (this->count_f4 != cost->Count_52BDA0())
        return 0;
    for (int i = 0; i < cost->Count_52BDA0(); i++) {
        if (this->ai_f0->player_f0->res_a8[i] < cost->Get_4118C0(i))
            return 0;
    }
    return 1;
}

// 0x56C5F0 — resource name for index 0..3.
MATCH_FUNC(0x56C5F0)
const char* TribeResourceAIModule::Name_56C5F0(int i)
{
    if (i == 0)
        return "Food";
    if (i == 1)
        return "Wood";
    if (i == 2)
        return "Stone";
    if (i == 3)
        return "Gold";
    return "Unknown";
}
