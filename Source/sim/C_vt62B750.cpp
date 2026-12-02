#include "C_vt62B750.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5a44b0 {
public:
    void Other_5a44b0();
};
class Sd5A4330 {
public:
    Sd5A4330* D_5A4330(int flags);
};
MATCH_FUNC(0x5A4330)
Sd5A4330* Sd5A4330::D_5A4330(int flags)
{
    ((Td5a44b0*)this)->Other_5a44b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x5A46C0 — clear five consecutive (offset pair) dwords from 0x1C40 through
// 0x1C58 and return the first dword past the cleared tail (0x1C5C).
MATCH_FUNC(0x5A46C0)
int* C_vt62B750::ClearTail_5A46C0()
{
    int* result = (int*)this + 1810;
    int v2 = 5;
    do {
        *(result - 2) = 0;
        *result = 0;
        result += 4;
        --v2;
    } while (v2);
    return result;
}
