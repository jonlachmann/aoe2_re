// TRIBE_Action_Off_Map_Trade — unit action, vtable 0x628D40 (dtor 0x403DC0 shared), code 0x83.
// +0x30 = target record; 0x547EF0 / 0x547F20 pick the record's alternate
// value while the unit carries the matching resource.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/TActionView.hpp"

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "sim/C_vt627094.hpp"   // folded: T628D40Unit
#include "sim/S589AF0.hpp"   // folded: T628D40Target

class U628D40Obj;   // drop-site view (sim/C_vt628D40.cpp)
// vtable 0x628D40 (was C_vt628D40)
class TRIBE_Action_Off_Map_Trade : public RGE_Action {
public:
    // +0x30 (type_30) = T628D40Target*, +0x08 (unit_08) = T628D40Unit*
    int f40;                      // +0x40 target record id (-1: none)
    int site_id_44;                      // +0x44 site id (0x5A5400)

    TRIBE_Action_Off_Map_Trade* Init_5478B0(PTRINT a1, RGE_Task* a2, float x, float y, float z);
    void Save_547900(PTRINT a1);
    void Activate_547930(char a);                       // slot +0x1C
    void SetState_547980(unsigned char s);       // slot +0x5C
    PTRINT Value_547EF0();
    PTRINT Value_547F20();
    int MoveTo_547F60(RGE_Static_Object* o, float x, float y, float z);   // slot +0x30
    int Work_548060(RGE_Static_Object* o, float x, float y, float z);   // slot +0x34
    void SetInt_548110(int v);    // +0x40
};
