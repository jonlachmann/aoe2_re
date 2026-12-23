// Own52DD40.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x52DD40 — vtable +0x64: set the build state st (also applied to the four
// annex units). Entering st >= 2 from 0 adds the type to the owner's count
// (0x4AEB80); leaving 0 un-founds (0x52F510); 0 -> 2 finishes construction:
// full progress, slot +0x380, first-time visibility switch, the +0x18 master
// graphic, the +0x1C2 icon, the +0x1C6 annex master (pathing block and map
// placement), the +0x1C8 terrain notice, the +0x1CC tech, the "building
// complete" sound / 0x69 notice, owner slot +0x164, the per-type attribute
// bumps (0x52 / 0x114 / 0x68) and the resource-cost totals; 2 -> 3 is the
// death path (slot +0x37C, map cell, attribute drops). Then the 0x533B00 base,
// the 0x49A920 count check on death, and slot +0x70 when a finished +0x1C4
// master is set. The pathing-block reads go through field_08 each time: a
// cached master local flips one x87 fadd operand order in the death block.
class Own52DD40 {
public:
    virtual void vo_00(); virtual void vo_01(); virtual void vo_02(); virtual void vo_03(); virtual void vo_04(); virtual void vo_05();
    virtual void vo_06(); virtual void vo_07(); virtual void vo_08(); virtual void vo_09(); virtual void vo_0a(); virtual void vo_0b();
    virtual void vo_0c(); virtual void vo_0d(); virtual void vo_0e(); virtual void vo_0f(); virtual void vo_10(); virtual void vo_11();
    virtual void vo_12(); virtual void vo_13(); virtual void vo_14(); virtual void vo_15(); virtual void vo_16(); virtual void vo_17();
    virtual void vo_18(); virtual void vo_19(); virtual void vo_1a(); virtual void vo_1b(); virtual void vo_1c();
    virtual void Vt_74(int id, float v);  // +0x74
    virtual void Vt_78(short id, float v, int z);  // +0x78
    virtual void vo_1f(); virtual void vo_20(); virtual void vo_21(); virtual void vo_22(); virtual void vo_23(); virtual void vo_24();
    virtual void vo_25(); virtual void vo_26(); virtual void vo_27(); virtual void vo_28(); virtual void vo_29(); virtual void vo_2a();
    virtual void vo_2b(); virtual void vo_2c(); virtual void vo_2d(); virtual void vo_2e(); virtual void vo_2f(); virtual void vo_30();
    virtual void vo_31(); virtual void vo_32(); virtual void vo_33(); virtual void vo_34(); virtual void vo_35(); virtual void vo_36();
    virtual void vo_37(); virtual void vo_38(); virtual void vo_39(); virtual void vo_3a(); virtual void vo_3b(); virtual void vo_3c();
    virtual void vo_3d(); virtual void vo_3e(); virtual void vo_3f(); virtual void vo_40(); virtual void vo_41(); virtual void vo_42();
    virtual void vo_43(); virtual void vo_44(); virtual void vo_45(); virtual void vo_46(); virtual void vo_47(); virtual void vo_48();
    virtual void vo_49(); virtual void vo_4a(); virtual void vo_4b(); virtual void vo_4c(); virtual void vo_4d(); virtual void vo_4e();
    virtual void vo_4f(); virtual void vo_50(); virtual void vo_51(); virtual void vo_52(); virtual void vo_53(); virtual void vo_54();
    virtual void vo_55(); virtual void vo_56(); virtual void vo_57(); virtual void vo_58();
    virtual void Vt_164(void* u, int a2);  // +0x164
};
