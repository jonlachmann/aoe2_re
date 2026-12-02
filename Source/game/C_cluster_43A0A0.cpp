// 0x43A0A0 — Sc439CB0 dword setter (+0x10); the class-map cluster
// "C_cluster_43A0A0" is the 0x7F4 Sc439CB0 object (0x425650 calls it and
// 0x43A090 on the same +0x15FC pointer).
#include "Sc439CB0.hpp"

MATCH_FUNC(0x43A0A0)
void Sc439CB0::SetInt_43A0A0(int v)
{
    field_10 = v;
}
