#include "C_vt61C62C.hpp"

// 0x402990 — three-argument constructor wrapper with type word 0xa.
extern char g_vt_61C62C;
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"

// 0x4029C0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C62Cf;

extern int __cdecl rand_5FCA45();

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#include "sim/C_cluster_403DC0.hpp"
MATCH_FUNC(0x403DC0)
RGE_Action_Bird* RGE_Action_Bird::D_403DC0(int flags)
{
    ((C_cluster_403DC0*)this)->M_540780();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x409AD0 — slot +0x54: notify the owner world's old target before switching
// to the new one; a non-null new target stores its +4 id and gets the unit,
// this's +4 code and 0 through its +0xCC slot; null stores -1.
MATCH_FUNC(0x409AD0)
void RGE_Action_Bird::SetTarget_409AD0(T402AF0Unit* t)
{
    if (target_10 && ((T402AF0Unit*)target_10) != t)
    {
        T402AF0Ref* found = ((T402AF0Ref*)actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18));
        if (found)
            ((T409AD0Target*)found)->Td0(((T402AF0Unit*)actor_08));
    }
    if (((T402AF0Unit*)target_10) != t)
    {
        target_10 = (RGE_Static_Object*)(t);
        if (t)
        {
            targetId_18 = t->id_04;
            ((T409AD0Target*)t)->Tcc(((T402AF0Unit*)actor_08), this->actionType_04, 0);
        }
        else
        {
            targetId_18 = -1;
        }
    }
}

MATCH_FUNC(0x409A10)
int RGE_Action_Bird::M_409A10()
{
    return 0;
}

MATCH_FUNC(0x409CB0)
void RGE_Action_Bird::Remap_409CB0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}
