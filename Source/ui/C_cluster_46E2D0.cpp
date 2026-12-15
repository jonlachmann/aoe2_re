#include "C_cluster_46E2D0.hpp"

MATCH_FUNC(0x472420)
S472420* __stdcall C_cluster_46E2D0::Resolve_472420(S472420* p)
{
    if (p->field_4E == 0x50) {
        char* q = (char*)p->field_1C4;
        if (q != 0)
            p = (S472420*)q;
    }
    return p;
}
