// Tc5E3100 / Tc5E3120 — 0x5E3100/0x5E3120 forwarders to the +0x34 settings store (bodies in engine-late/C_vt62C9CC.cpp).
#pragma once

class Tc5E3100 {
public:
    char pad_00[PAD(0x34, 64)];
    void* map_34;
    void Other_5E3100(int v);
};

class Tc5E3120 {
public:
    char pad_00[PAD(0x34, 64)];
    void* map_34;
    void Other_5E3120(int v);
};
