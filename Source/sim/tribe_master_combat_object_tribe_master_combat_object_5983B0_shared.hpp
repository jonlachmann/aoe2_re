// tribe_master_combat_object_tribe_master_combat_object_5983B0_shared.hpp: TU-local records the files sim/tribe_master_combat_object.cpp, sim/tribe_master_combat_object_5983B0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
// 0x5979C0 — type-70 copy ctor (vtable 0x62B198), written as a real C++ ctor
// for the EH frame: type-50 copy ctor 0x474D10 with 0 (state 0), the literal
// vtable store, then the type-70 copy 0x597BB0 when the flag is set. The base
// dtor is an empty stand-in for the unwind path.
class T474D10Calls {
public:
    void CopyCtor50(void* src, int copy);
};
#endif

#ifndef MATCHED_NATIVE
class TMasterCopyBase50s {
public:
    TMasterCopyBase50s(void* src) { ((T474D10Calls*)this)->CopyCtor50(src, 0); }
    ~TMasterCopyBase50s();
};
#endif
