#include "C_cluster_560BE0.hpp"

// 0x560BE0 — map a negative id (-399,-398, -299..-271) to a unit/object id;
// anything else gives -1 (byte-indexed jump table).
MATCH_FUNC(0x560BE0)
int C_cluster_560BE0::Map_560BE0(int id)
{
    switch (id)
    {
    case -399: return 0x75;
    case -398: return 0x4f;
    case -299: return 4;
    case -298: return 0x27;
    case -297: return 7;
    case -296: return 0x4a;
    case -295: return 0x5d;
    case -294: return 0x20f;
    case -293: return 0x211;
    case -292: return 0x21b;
    case -291: return 0x23;
    case -290: return 0x118;
    case -289: return 0x117;
    case -288: return 0x149;
    case -287: return 0x26;
    case -286: return 0x1c0;
    case -285: return 0x1a4;
    case -284: return 0xfa;
    case -283: return 0x2b4;
    case -282: return 0x28;
    case -281: return 0x49;
    case -280: return 0x29;
    case -279: return 0x2e;
    case -278: return 8;
    case -277: return 0x11a;
    case -276: return 0xb;
    case -275: return 0x123;
    case -274: return 0x19;
    case -273: return 0x119;
    case -272: return 0xef;
    case -271: return 0xe8;
    }
    return -1;
}
