#include "C_cluster_40E1C0.hpp"


// sub_40E600 (VA 0x40E600, 0x15 bytes) - member: when the +0x28 object
// exists, clears its +4 dword and returns 1 (0 otherwise).
class T40E600 {
public:
    int Other_40E600();
};

MATCH_FUNC(0x40E600)
int T40E600::Other_40E600()
{
    char* p = *(char**)((char*)this + 0x28);
    if (p == 0)
        return 0;
    *(int*)(p + 4) = 0;
    return 1;
}

MATCH_FUNC(0x40E6E0)
int C_cluster_40E1C0::M_40E6E0(int i)
{
    if (i < 0 || i >= count_1C)
        return 0;
    int* e = (int*)((char*)arr_20 + (i << 4));
    return *e != 0;
}
