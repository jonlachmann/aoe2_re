// C_vt62C1E0_tribe_game_shared.hpp: TU-local records the files sim/C_vt62C1E0.cpp, sim/tribe_game.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x5B0EC0 — derived (vtable 0x62C1E0) constructor. Written as a real C++
// constructor so VC6 emits the EH frame: the base subobject (inline ctor ->
// 0x41B760, out-of-line non-trivial dtor) is "constructed" state 0. Member
// stores, the literal vtable store, the 0x5BAxxx/0x5BBxxx setters, the nine
// 0x75FExx globals, the +0x1AB8 loop (rep stosd), 0x421B90(4), 0x5BC460 and
// 0x5B17D0 when the flag is set. The base dtor here is an empty stand-in for
// the unwind path only (the original's ~TApp is not reconstructed).
class CvAppBase {
public:
    CvAppBase(void* parent, int flag) { ((TRIBE_Game*)this)->M_41B760(parent, flag); }
    ~CvAppBase();
};

class CvApp_5B0EC0 : public CvAppBase {
public:
    CvApp_5B0EC0(void* parent, int flag);
};
