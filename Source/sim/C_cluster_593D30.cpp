// C_cluster_593D30 — bodies moved here by owner evidence: the two call sites
// at 0x59CB8D and 0x59DA7E set ecx from [scene+0x16C0] and push the scene as
// the argument, so both bodies are members of this object.
#include "C_cluster_593D30.hpp"

// 0x593D30 — null argument returns; otherwise relay the argument's +0x155
// byte to 593D50 (a member call on this, ecx preserved).
// WIP (32 vs 28): only epilogue layout differs. Original lays the null `ret 4`
// inline at 0x8 and jumps `jne` forward to the call block (separate ret after
// the call); ours canonicalizes to `je` the shared end `ret`. Tried: `if (!a1)`,
// `if (a1==0)`, else forms, `if (a1)` only, `if (a1!=0)`+else, explicit return
// in both arms, empty then-block, goto forms (`if (a1!=0) goto body; return;
// body: call`), bool local, two separate ifs, named byte temp before/inside,
// do-while(0), and a static-inline relay helper — all keep the single shared ret.
// jumps.sh shows no merge; the difference is the front end's branch polarity.
WIP_FUNC(0x593D30)
void C_cluster_593D30::M_593D30(S593D30Arg* a1)
{
    if (!a1)
        return;
    M_593D50(a1->b_155);
    return;
}
