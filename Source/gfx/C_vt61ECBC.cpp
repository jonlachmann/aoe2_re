#include "C_vt61ECBC.hpp"

extern G447C g_66EA48;
extern int g_652304;

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td447c10 {
public:
    void Other_447c10();
};
class Sd447BE0 {
public:
    Sd447BE0* D_447BE0(int flags);
};
MATCH_FUNC(0x447BE0)
Sd447BE0* Sd447BE0::D_447BE0(int flags)
{
    ((Td447c10*)this)->Other_447c10();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x447C00)
void __cdecl C_vt61ECBC::M_447C00()
{
    g_66EA48.Method_49F960(&g_652304);
}
