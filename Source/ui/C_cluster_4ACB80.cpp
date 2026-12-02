#include "C_cluster_4ACB80.hpp"

MATCH_FUNC(0x4ACB80)
void C_cluster_4ACB80::SetOne_4ACB80()
{
    if (field_A2 == 0)
        V1(1);
}
#include "ui/S4ACC84.hpp"
#include "ui/S4ACC60.hpp"

MATCH_FUNC(0x4ACBA0)
void S4ACC60::SetTwo_4ACBA0()
{
    if (field_a2 == 0)
        V1(2);
}

MATCH_FUNC(0x4AD440)
char C_cluster_4ACB80::M_4AD440(int index)
{
    char* base = (char*)field_D4;
    return base[index];
}
