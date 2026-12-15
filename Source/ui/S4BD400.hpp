// S4BD400 — 0x4BD400: index of the +0xF8 list node whose +8 dword equals the
// arg (following +0x24), or -1 (body ui/C_pnl_lst.cpp; also called by
// ui/C_scr_sed.cpp). Tc4BD400 is the name another C_pnl_lst.cpp caller binds
// to; host/matched_pe_aliases.cpp forwards it natively.
#pragma once

class S4BD400 {
public:
    char pad_00[0xf8];
    char* list_f8;
    int FindValue_4BD400(int v);
};
class Tc4BD400 {
public:
    int Other_4BD400(int a1);
};
