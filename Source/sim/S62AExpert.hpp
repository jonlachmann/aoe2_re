// S62AExpert — VC6 views shared by the AI expert-family unit AIs 0x586A00..
// (TribeTradeUnitAIModule, TribeTransportShipUnitAIModule, ...; base app/C_vt61D890.hpp): notify record, the
// unit at +0x04, its master type and player. The real unit/player views
// (S413Obj/S413Player) are TU-local to app/C_vt61D890.cpp, so these stay views.
#pragma once

#include "Function.hpp"

#ifndef MATCHED_NATIVE
class T4058C0Target;   // app/C_vt61CE24.hpp (unit action list)
class Vector3;         // app/C_vt61CE24.hpp
struct S62ANote { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
// +0x16 unit class
#include "app/C_vt61CE24.hpp"   // folded: S62AObj
#include "ui/C_vt6213C0.hpp"   // folded: S62ATerrain
#include "engine-late/C_vt62D238.hpp"   // folded: S62AWorld
class S62AMap { public: char Get_5DDB50(int x, int y); };   // terrain map
#include "sim/C_vt62B5A0.hpp"   // folded: S62APlayer
struct S62AList { RGE_Action_Object** p_0; int n_4; };
#endif
