// C_cluster_4E7C60 — body moved here by owner evidence: the four call sites
// (0x4D72F0, 0x4D72F8, 0x4E7AEE, 0x4E7B48) all pass the big object as ecx and
// a 0/1 mode word as the stack argument.
#include "C_cluster_4E7C60.hpp"

// 0x4E7C60 — mode 0 clears the +0x830 table (250 dwords) and +0xC18, mode 1
// clears the +0xC1C table and +0x1004. The original expands memset to the
// `rep stosd` intrinsic (no CRT call), so a local intrinsic pair is required.
// On the mode-0 path eax is already the zero fill value; the mode-1 path must
// zero it explicitly, which the original's `xor eax,eax` shows.
#pragma intrinsic(memset)
MATCH_FUNC(0x4E7C60)
void C_cluster_4E7C60::M_4E7C60(int mode)
{
    if (mode == 0)
    {
        memset(arr_830, 0, 250 * 4);
        field_c18 = 0;
    }
    else if (mode == 1)
    {
        memset(arr_c1c, 0, 250 * 4);
        field_1004 = 0;
    }
}
#pragma function(memset)
