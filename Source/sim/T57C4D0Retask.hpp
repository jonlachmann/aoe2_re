// T57C4D0Retask.hpp: TU-local records the files sim/tribetacticalaimodule.cpp, sim/tribetacticalaimodule_5795F0.cpp, sim/tribetacticalaimodule_580B60.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x57C4D0 — place the next build-list node: take one (0x54FED0) if none is
// given, find its spot (0x550C70), pick a builder (nearest when id = -1)
// and, if it can path there (0x4A8010), mark the node started, make the
// builder busy (+0xCC8) and hand the order to the retasker (vtable +0x158).
class T57C4D0Retask {
public:
#define S57C4D0(n) virtual void s##n();
    S57C4D0(00) S57C4D0(01) S57C4D0(02) S57C4D0(03) S57C4D0(04) S57C4D0(05) S57C4D0(06) S57C4D0(07)
    S57C4D0(08) S57C4D0(09) S57C4D0(0a) S57C4D0(0b) S57C4D0(0c) S57C4D0(0d) S57C4D0(0e) S57C4D0(0f)
    S57C4D0(10) S57C4D0(11) S57C4D0(12) S57C4D0(13) S57C4D0(14) S57C4D0(15) S57C4D0(16) S57C4D0(17)
    S57C4D0(18) S57C4D0(19) S57C4D0(1a) S57C4D0(1b) S57C4D0(1c) S57C4D0(1d) S57C4D0(1e) S57C4D0(1f)
    S57C4D0(20) S57C4D0(21) S57C4D0(22) S57C4D0(23) S57C4D0(24) S57C4D0(25) S57C4D0(26) S57C4D0(27)
    S57C4D0(28) S57C4D0(29) S57C4D0(2a) S57C4D0(2b) S57C4D0(2c) S57C4D0(2d) S57C4D0(2e) S57C4D0(2f)
    S57C4D0(30) S57C4D0(31) S57C4D0(32) S57C4D0(33) S57C4D0(34) S57C4D0(35) S57C4D0(36) S57C4D0(37)
    S57C4D0(38) S57C4D0(39) S57C4D0(3a) S57C4D0(3b) S57C4D0(3c) S57C4D0(3d) S57C4D0(3e) S57C4D0(3f)
    S57C4D0(40) S57C4D0(41) S57C4D0(42) S57C4D0(43) S57C4D0(44) S57C4D0(45) S57C4D0(46) S57C4D0(47)
    S57C4D0(48) S57C4D0(49) S57C4D0(4a) S57C4D0(4b) S57C4D0(4c) S57C4D0(4d) S57C4D0(4e) S57C4D0(4f)
    S57C4D0(50) S57C4D0(51) S57C4D0(52) S57C4D0(53) S57C4D0(54) S57C4D0(55)
    virtual void Build_158(int id, int type, float x, float y, int node);   // +0x158
    S57C4D0(57) S57C4D0(58) S57C4D0(59) S57C4D0(5a) S57C4D0(5b) S57C4D0(5c) S57C4D0(5d)
    S57C4D0(5e) S57C4D0(5f) S57C4D0(60) S57C4D0(61)
#undef S57C4D0
    virtual void Assign_188(int id, int b, int c, float x, float y);       // +0x188
};
