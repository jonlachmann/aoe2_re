// Com_hand_shared.hpp: TU-local records the files game/Com_hand.cpp, game/tu_43E7C0.cpp, game/tu_43F8B0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x43E7D0 — clear 0x200 records of three dwords (stride 12) at 0x667958.
struct S43E7D0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};

#ifndef MATCHED_NATIVE
class R43E7F0 { public: float m[12]; int Reset_487580(); void Rotation_4875B0(float angle, Vector3* axis); Vector3 Mul_487670(const Vector3& v) const; };
#endif
