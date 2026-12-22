// C_vt61CE24_shared.hpp: TU-local records the files app/C_vt61CE24.cpp, app/diplomacyaimodule.cpp, app/informationaimodule.cpp, app/rge_action_move_to.cpp, app/rge_action_object.cpp, app/rge_animated_object.cpp, app/rge_moving_object.cpp, app/strategyaimodule.cpp, app/tacticalaimodule.cpp, app/tu_40B6B0.cpp, app/tu_4113A0.cpp, app/tu_53CBC0.cpp, sim/stat_obj.cpp, sim/tribe_combat_object.cpp, sim/tribeinformationaimodule.cpp, sim/tribetacticalaimodule.cpp, ui/rge_master_animated_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
