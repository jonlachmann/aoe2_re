// C_pnl_inp_views — local views ui/C_pnl_inp.cpp binds to; native forwarders
// in host/matched_pe_aliases.cpp:
// - T4BD6A0Registry: the +0x20 draw area's GetDC/ReleaseDC 0x45FE50/0x45FEA0
//   (TDrawArea) as 0x4BD6A0 calls them (HDC kept as void*);
// - TPnlInpParent49F620: the linker-folded "return [this+0x10]" 0x49F620 read
//   on the parent panel (+0x10 y), not the 0x66EA48 panel system that owns the
//   name (C_cluster_49F630::GetY_49F620).
#pragma once

class T4BD6A0Registry {
public:
    void* GetDC_45FE50(int a1);
    void ReleaseDC_45FEA0(int a1);
};
class TPnlInpParent49F620 { public: int GetY_49F620(); };
