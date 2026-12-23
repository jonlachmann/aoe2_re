#pragma once

// S4ACB60 — the player's +0x158 owner-link node chain. The +0x4 field is the
// owner index read by Get_4ACB60 (body in ui/C_cluster_4ACA10.cpp).
class S4ACB60Node {
public:
    char pad_00[PAD(4, 8)];
    int owner_4;
};

class S4ACB60 {
public:
    char pad_00[PAD(0x158, 408)];
    S4ACB60Node* owner_links_158;
    int Get_4ACB60();
};
