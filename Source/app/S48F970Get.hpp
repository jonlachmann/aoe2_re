// S48F970Get — the COMDAT-folded accessor 0x48F970 (return this+0x04; also the
// RGE_Action_Object slot Get_48F970) under the name its non-RGE_Action_Object callers bind
// to (player objects in game/C_vt61E8A0, game/C_cluster_43A0A0,
// sim/C_vt62C1E0). The native forwarder is in host/matched_pe_aliases.cpp.
#pragma once

class S48F970Get { public: int Get_48F970(); };
// The same 0x48F970 as 0x5872E0 (sim/C_vt62A37C.cpp) calls it, result unused.
class T48F970 { public: int Other_48F970(); };
