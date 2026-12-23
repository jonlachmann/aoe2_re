// PE-named C++ forwarding methods for matched bodies.
// The binary's callers reference these mangled class/method names, while the
// equivalent byte-exact bodies exist under different names in the matched
// tree. Each wrapper calls the real matched code with the same arguments, so
// the linker binds the PE symbol to actual code rather than a host stub.

#include "Function.hpp"

#include "sim/T5BF470.hpp"           // S5BFBF0
#include "sim/C_cluster_522D20.hpp"


#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70

#include "ui/C_vt620C7C_views.hpp"


#include "ui/C_TRIBE_Screen_Options.hpp"



#include "gfx/TDrawArea.hpp"

#include "gfx/T463320.hpp"   // TCampaignProgress / TPlayerProfile (profile records)
#include "gfx/T464FD0.hpp"   // profile list

#include "engine-late/C_cluster_5C30C0.hpp"

#include "app/S410890.hpp"

class S4BD3E0 {
public:
    int M_4BD3E0();
};

// Minimal view (authoritative layout: app/C_vt61CE24.hpp, where these are
// virtual slots; Itanium mangling ignores virtual, and the calls below must
// stay direct, so this TU keeps its own non-virtual declaration).
#include "app/C_vt61CE24.hpp"

// Folded-body names used by other TUs (0x48F970 return +4, 0x408650 empty).
#include "app/S48F970Get.hpp"
#include "host/matched_pe_aliases.hpp"


#include "sim/S58A780.hpp"          // S58A780 / S58SetBulk



#include "sim/S579640.hpp"


#include "game/S43FAB0.hpp"          // S43FAB0 / T43FAB0


#include "sim/S567BC0.hpp"          // S567BC0 / S567BD0

#include "ui/C_pnl_btn.hpp"
#include "ui/T4A3DE0Button.hpp"
#include "ui/C_pnl_pic.hpp"
#include "ui/pnl_pic_tribe_screen_main_menu_shared.hpp"   // T6251Pic
#include "ui/C_pnl_lst.hpp"           // TListPanel


#include "ui/C_vt621F6C_views.hpp"     // S4A2060 / T4A5C10Panels

#include "app/S410840.hpp"

#include "app/S4060A0.hpp"



int __stdcall sub_4A2140(int,char*,int);
void Init_4A6E40();
void __cdecl sub_5F90B0(void*);
void Init_5CFAF0();
void Init_48BAD0();
void Free_4EE210();
void Init_4654D0();





#include "ui/T4A1CD0_49F770.hpp"


class T4A1CD0 {
public:
    void Other_4A1CD0();
};


#include "ui/C_pnl_inp_views.hpp"       // T4BD6A0Registry / TPnlInpParent49F620


#include "ui/S4ACC84.hpp"


// Td410890: see app/S410890.hpp


class C4BD3E0 {
public:
    int M_4BD3E0();
};






#include "sim/C_vt6299CC.hpp"       // T579640 / T567BC0 / T567BD0




#include "ui/C_scr_game_views.hpp"     // T4A08C0 / T4364F0



#include "ui/C_cluster_49F630.hpp"

// Linker-folded 0x49F620 body as called on a parent panel by ui/C_pnl_inp.cpp.



// Td410840: see app/S410840.hpp

#include "app/T4060A0.hpp"

#include "sim/C_vt627428.hpp"




class TInputPanel {
public:
    int __stdcall Other_4A2140(int,char*,int);
};

int T5BFBF0::Other_5BFBF0()
{ return ((S5BFBF0*)this)->S5BFBF0::Get_5BFBF0(); }


void T4B88A0::Other_4B88A0()
{ ((S4B88A0*)this)->S4B88A0::M_4B88A0(); }

void T474CB0::Other_474CB0(int a1)
{ ((Sb474CB0*)this)->Sb474CB0::M_474CB0(a1); }


void T4A1CD0_49F770::Other_4A1CD0()
{ ((TPanel*)this)->TPanel::Hook_4A1CD0(); }


void T4A1CD0::Other_4A1CD0()
{ ((TPanel*)this)->TPanel::Hook_4A1CD0(); }


void* T4BD6A0Registry::GetDC_45FE50(const char* who)
{ return (void*)(size_t)(unsigned int)((TDrawArea*)this)->GetDC_45FE50(who); }

void T4BD6A0Registry::ReleaseDC_45FEA0(const char* who)
{ ((TDrawArea*)this)->TDrawArea::ReleaseDC_45FEA0(who); }

bool S4ACC84::Check_5D17D0()
{ return ((RGE_Victory_Conditions*)this)->RGE_Victory_Conditions::Check_5D17D0(); }

void Ta474CB0::Other_474CB0(int a1)
{ ((Sb474CB0*)this)->Sb474CB0::M_474CB0(a1); }

void Td410890::Other_410890()
{ ((S410890*)this)->S410890::M_410890(); }

int C4BD3E0::M_4BD3E0()
{ return ((TListPanel*)this)->TListPanel::GetSelection_4BD3E0(); }

// Panel system 0x66EA48 (ui/C_cluster_49F630.hpp): folded accessors whose
// matched bodies live under other class names, and 0x4A5C10's int-returning
// local view of 0x49FE60.
#include "ui/S47D9F0.hpp"
#include "ui/C_cluster_47DA00.hpp"

PTRINT TPanelSystem::GetCapturePanel_48F970()
{ return capturePanel_04; }

PTRINT TPanelSystem::Get_47D9F0()
{ return field_08; }

PTRINT TPanelSystem::GetFocusPanel_47DA00()
{ return focusPanel_0c; }

PTRINT T4A5C10Panels::M_49FE60()
{ ((TPanelSystem*)this)->TPanelSystem::M_49FE60(); return 0; }

int S48F970Get::Get_48F970()
{ return ((RGE_Action_Object*)this)->RGE_Action_Object::GetId_48F970(); }

void S408650Nop::M_408650(int a1)
{ ((RGE_Action_Object*)this)->RGE_Action_Object::M_408650(a1); }



void Td474250::Other_474250()
{ ((S474250*)this)->S474250::M_474250(); }

void Ta477C60::Other_477C60(int a1)
{ ((Sb477C60*)this)->Sb477C60::M_477C60(a1); }

int T579640::Get_579640(int a1)
{ return ((S579640*)this)->S579640::Get_579640(a1); }


char* T43FAB0::Other_43FAB0()
{ return (char*)((S43FAB0*)this)->Self_43FAB0(); }

void T4B9D70::Other_4B9D70()
{ ((S4B9D70*)this)->S4B9D70::M_4B9D70(); }

int T48F970::Other_48F970()
{ return ((RGE_Action_Object*)this)->RGE_Action_Object::GetId_48F970(); }

int T4364F0::Other_4364F0(PTRINT a1, PTRINT a2)
{ return ((TRIBE_Screen_Options*)this)->TRIBE_Screen_Options::Nop_4364F0(a1, a2); }

int T567BD0::Get_567BD0(int a1)
{ return ((S567BD0*)this)->S567BD0::Get_567BD0(a1); }


int T567BC0::Get_567BC0(int a1)
{ return ((S567BC0*)this)->S567BC0::Get_567BC0(a1); }

PTRINT T49F650Key::Get_4A2060()
{ return ((TPanel*)this)->Get_4A2060(); }

PTRINT TPnlInpParent49F620::GetY_49F620()
{ return ((TPanel*)this)->y_10; }

void T4A08C0::Other_4A08C0(int a1)
{ ((TPanel*)this)->TPanel::Hook_4A08C0(a1); }

void Td410840::Other_410840()
{ ((S410840*)this)->S410840::M_410840(); }

unsigned char T4060A0::Other_4060A0()
{ return ((S4060A0*)this)->Check_4060A0(); }

float TRIBE_Building_Object::Sub_48E2D0()
{ return this->RGE_Action_Object::GetSpeed_48E2D0(); }


void T474CE0::Other_474CE0(int a1)
{ ((Sb474CE0*)this)->M_474CE0(a1); }

int __stdcall TInputPanel::Other_4A2140(int a1, char* a2, int a3)
{ return sub_4A2140(a1, a2, a3); }

void sub_4A6E40()
{ Init_4A6E40(); }

void __cdecl Free_5F90B0(void* a1)
{ return sub_5F90B0(a1); }

void sub_5CFAF0()
{ Init_5CFAF0(); }

void sub_48BAD0()
{ Init_48BAD0(); }

void sub_4EE210()
{ Free_4EE210(); }

void sub_4654D0()
{ Init_4654D0(); }

// 0x5EA410: linker-folded `xor eax,eax; ret 4`, called by 0x521870 on the
// sound manager.
#include "sim/C_cluster_520CE0.hpp"
int TSound_Driver::Stub_5EA410(PTRINT)
{ return 0; }

// Field accessors of different classes with the same offset are one function in the original. The
// native offsets differ, so each class has its own here.
#include "ui/C_vt621F6C.hpp"
#include "sim/T5BF470.hpp"           // trigger
#include "sim/S5BFCC0.hpp"           // trigger list
int TPanel::GetX_47DA00() { return x_0c; }
PTRINT TPanel::GetY_49F620() { return y_10; }
int TPanel::GetWidth_5C07A0() { return width_14; }
int TPanel::GetHeight_5C05A0() { return height_18; }
void* TPanel::GetRenderArea_460650() { return render_area_20; }
void TButtonPanel::SetInt_5AED50(int a1) { drawMode_14c = a1; }
#include "sim/C_vt62C064.hpp"        // timeline panel
void TRIBE_Panel_Timeline::SetTextColor_48A840(int v) { text_color_144 = v; }
void TRIBE_Panel_Timeline::SetField148_48A850(int v) { field_148 = v; }
#include "sim/S538660.hpp"           // score history
PTRINT S538660::GetCount_49F620() { return count_10; }
void T4A3DE0Button::SetInt_5AED50(int a1) { ((TButtonPanel*)this)->drawMode_14c = a1; }

// partial views of TPanel
class S44EE00Area { public: PTRINT GetPitch_460650(); };
PTRINT S44EE00Area::GetPitch_460650() { return (PTRINT)((TPanel*)this)->render_area_20; }
int T6251Pic::GetX_47DA00() { return ((TPanel*)this)->x_0c; }
int T6251Pic::Get_5C07A0() { return ((TPanel*)this)->width_14; }
class T4B1E60Pnl { public: int GetX_47DA00(); PTRINT GetY_49F620(); int GetW_5C07A0(); int GetH_5C05A0(); };
int T4B1E60Pnl::GetX_47DA00() { return ((TPanel*)this)->x_0c; }
PTRINT T4B1E60Pnl::GetY_49F620() { return ((TPanel*)this)->y_10; }
int T4B1E60Pnl::GetW_5C07A0() { return ((TPanel*)this)->width_14; }
int T4B1E60Pnl::GetH_5C05A0() { return ((TPanel*)this)->height_18; }

// partial views of the trigger and of the trigger list
#define TRIGGER ((T5BF470*)this)
class T5181C0Trig { public: PTRINT Count_460650(); int* Conds_4A2060(); };
PTRINT T5181C0Trig::Count_460650() { return TRIGGER->count_20; }
int* T5181C0Trig::Conds_4A2060() { return TRIGGER->condOrder_1c; }
class T518730Trig { public: PTRINT Count_460650(); };
PTRINT T518730Trig::Count_460650() { return TRIGGER->count_20; }
class T519B40Trig { public: PTRINT Count_460650(); };
PTRINT T519B40Trig::Count_460650() { return TRIGGER->count_20; }
class TSedTrig { public: PTRINT Count_460650(); };
PTRINT TSedTrig::Count_460650() { return TRIGGER->count_20; }
class TSedTrigList { public: int Count_5C05A0(); };
int TSedTrigList::Count_5C05A0() { return ((S5BFCC0*)this)->count_18; }
class T519B40Trigs { public: int Count_5C05A0(); };
int T519B40Trigs::Count_5C05A0() { return ((S5BFCC0*)this)->count_18; }
class T518110Trigs { public: int Count_5C05A0(); };
int T518110Trigs::Count_5C05A0() { return ((S5BFCC0*)this)->count_18; }

// 0x409A10 returns 0; the linker folded an argument-less AI condition with RGE_Action_Bird's method.
int False_409A10() { return 0; }
