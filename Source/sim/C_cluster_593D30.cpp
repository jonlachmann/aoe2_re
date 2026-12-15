// C_cluster_593D30 — bodies moved here by owner evidence: the two call sites
// at 0x59CB8D and 0x59DA7E set ecx from [scene+0x16C0] and push the scene as
// the argument, so both bodies are members of this object.
#include "C_cluster_593D30.hpp"

// 0x593D30 — relay the argument's +0x155 byte to 593D50 (a member call on
// this) and return its result; a null argument returns 0. The original
// returns the (null) argument register there rather than a constant, which
// is what gives its inline `ret 4` on the null path (a `return 0` adds a
// xor and shares one ret).
MATCH_FUNC(0x593D30)
int C_cluster_593D30::M_593D30(S593D30Arg* a1)
{
    if (!a1)
        return (int)a1;
    return M_593D50(a1->b_155);
}
