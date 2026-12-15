// PE-named C++ forwarding methods for matched bodies.
// The binary's callers reference these mangled class/method names, while the
// equivalent byte-exact bodies exist under different names in the matched
// tree. Each wrapper calls the real matched code with the same arguments, so
// the linker binds the PE symbol to actual code rather than a host stub.

#include "Function.hpp"

#include "sim/T5BF470.hpp"           // S5BFBF0
#include "sim/C_cluster_522D20.hpp"

#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70

#include "ui/C_vt620C7C_views.hpp"


#include "ui/C_TRIBE_Screen_Options.hpp"


#include "ui/S48B3C0.hpp"

#include "gfx/TDrawArea.hpp"

#include "gfx/T463320.hpp"   // T462C10 / T463320 (profile records)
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

#include "ui/S4A0C10.hpp"            // S4A0C10 / T4A0C10

#include "sim/S58A780.hpp"          // S58A780 / S58SetBulk



#include "sim/S579640.hpp"


#include "game/S43FAB0.hpp"          // S43FAB0 / T43FAB0


#include "sim/S567BC0.hpp"          // S567BC0 / S567BD0

#include "ui/C_pnl_btn.hpp"


#include "ui/C_vt621F6C_views.hpp"     // S4A2060 / T4A5C10Panels

#include "app/S410840.hpp"

#include "app/S4060A0.hpp"

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400


void sub_58A7E0();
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

class T48B3C0 {
public:
    void Other_48B3C0(int);
};

#include "ui/C_pnl_inp_views.hpp"       // T4BD6A0Registry / TPnlInpParent49F620

class T464290 {
public:
    int Other_464290();
};

#include "ui/S4ACC84.hpp"


// Td410890: see app/S410890.hpp


class C4BD3E0 {
public:
    int M_4BD3E0();
};

class T463260 {
public:
    int Other_463260();
};





#include "sim/C_vt6299CC.hpp"       // T579640 / T567BC0 / T567BD0




#include "ui/C_scr_game_views.hpp"     // T4A08C0 / T4364F0



#include "ui/C_cluster_49F630.hpp"

// Linker-folded 0x49F620 body as called on a parent panel by ui/C_pnl_inp.cpp.



// Td410840: see app/S410840.hpp

#include "app/T4060A0.hpp"

#include "sim/C_vt627428.hpp"




class C_pnl_inp {
public:
    int __stdcall Other_4A2140(int,char*,int);
};

int T5BFBF0::Other_5BFBF0()
{ return ((S5BFBF0*)this)->Get_5BFBF0(); }

void S4AF3A0::SetTextPos_4AF3E0(int a1, int a2)
{ ((S4AF3E0*)this)->SetTextPos_4AF3E0(a1, a2); }

void T4B88A0::Other_4B88A0()
{ ((S4B88A0*)this)->M_4B88A0(); }

void T474CB0::Other_474CB0(int a1)
{ ((Sb474CB0*)this)->M_474CB0(a1); }


void T4A1CD0_49F770::Other_4A1CD0()
{ ((C_TRIBE_Screen_Options*)this)->Hook_4A1CD0(); }

void S4AF2E0::SetNotifyIds_4AF4B0(short a1, int a2, int a3)
{ ((S4AF4B0*)this)->SetNotifyIds_4AF4B0(a1, a2, a3); }

void T4A1CD0::Other_4A1CD0()
{ ((C_TRIBE_Screen_Options*)this)->Hook_4A1CD0(); }

void T48B3C0::Other_48B3C0(int a1)
{ ((S48B3C0*)this)->M_48B3C0(a1); }

void* T4BD6A0Registry::GetDC_45FE50(int a1)
{ return (void*)(size_t)(unsigned int)((TDrawArea*)this)->GetDC_45FE50(a1); }

int T464290::Other_464290()
{ return ((T463320*)this)->Get_464290(); }

void T4BD6A0Registry::ReleaseDC_45FEA0(int a1)
{ ((TDrawArea*)this)->ReleaseDC_45FEA0(a1); }

bool S4ACC84::Check_5D17D0()
{ return ((C_cluster_5C30C0*)this)->Check_5D17D0(); }

void Ta474CB0::Other_474CB0(int a1)
{ ((Sb474CB0*)this)->M_474CB0(a1); }

void Td410890::Other_410890()
{ ((S410890*)this)->M_410890(); }

bool T464D90::Other_464D90(int a1)
{ return ((T464FD0*)this)->Set_464D90(a1); }

int C4BD3E0::M_4BD3E0()
{ return ((S4BD3E0*)this)->M_4BD3E0(); }

int T463260::Other_463260()
{ return ((T462C10*)this)->Get_463260(); }

// Panel system 0x66EA48 (ui/C_cluster_49F630.hpp): folded accessors whose
// matched bodies live under other class names, and 0x4A5C10's int-returning
// local view of 0x49FE60.
#include "ui/S47D9F0.hpp"
#include "ui/C_cluster_47DA00.hpp"

int C_cluster_49F630::GetCapturePanel_48F970()
{ return ((C_vt61CE24*)this)->C_vt61CE24::Get_48F970(); }

int C_cluster_49F630::Get_47D9F0()
{ return ((S47D9F0*)this)->Get_47D9F0(); }

int C_cluster_49F630::GetFocusPanel_47DA00()
{ return ((C_cluster_47DA00*)this)->GetX_47DA00(); }

int T4A5C10Panels::M_49FE60()
{ ((C_cluster_49F630*)this)->M_49FE60(); return 0; }

int S48F970Get::Get_48F970()
{ return ((C_vt61CE24*)this)->C_vt61CE24::Get_48F970(); }

void S408650Nop::M_408650(int a1)
{ ((C_vt61CE24*)this)->C_vt61CE24::M_408650(a1); }

void T4A0C10::Other_4A0C10(int a1)
{ ((S4A0C10*)this)->M_4A0C10(a1); }

void S58A780::M_58A7F0(int a1)
{ ((S58SetBulk*)this)->SetInt_58A7F0(a1); }

void Td474250::Other_474250()
{ ((S474250*)this)->M_474250(); }

void Ta477C60::Other_477C60(int a1)
{ ((Sb477C60*)this)->M_477C60(a1); }

int T579640::Get_579640(int a1)
{ return ((S579640*)this)->Get_579640(a1); }

void S4AF3A0::SetFont_4AF7D0(int a1, int a2, int a3)
{ ((S4AF7D0*)this)->SetFont_4AF7D0(a1, a2, a3); }

char* T43FAB0::Other_43FAB0()
{ return (char*)((S43FAB0*)this)->Self_43FAB0(); }

void T4B9D70::Other_4B9D70()
{ ((S4B9D70*)this)->M_4B9D70(); }

int T48F970::Other_48F970()
{ return ((C_vt61CE24*)this)->C_vt61CE24::Get_48F970(); }

int T4364F0::Other_4364F0(int a1, int a2)
{ return ((C_TRIBE_Screen_Options*)this)->Nop_4364F0(a1, a2); }

int T567BD0::Get_567BD0(int a1)
{ return ((S567BD0*)this)->Get_567BD0(a1); }

void S4AF2E0::SetSound_4AF860(int a1)
{ ((C_pnl_btn*)this)->SetSound_4AF860(a1); }

int T567BC0::Get_567BC0(int a1)
{ return ((S567BC0*)this)->Get_567BC0(a1); }

int T49F650Key::Get_4A2060()
{ return ((S4A2060*)this)->Get_4A2060(); }

int TPnlInpParent49F620::GetY_49F620()
{ return ((C_cluster_49F630*)this)->GetCurrentPanel_49F620(); }

void T4A08C0::Other_4A08C0(int a1)
{ ((C_vt621F6C*)this)->Hook_4A08C0(a1); }

void Td410840::Other_410840()
{ ((S410840*)this)->M_410840(); }

unsigned char T4060A0::Other_4060A0()
{ return ((S4060A0*)this)->Check_4060A0(); }

float C_vt627428::Sub_48E2D0()
{ return ((C_vt61CE24*)this)->C_vt61CE24::Get_48E2D0(); }

int Tc4BD400::Other_4BD400(int a1)
{ return ((S4BD400*)this)->FindValue_4BD400(a1); }

void T474CE0::Other_474CE0(int a1)
{ ((Sb474CE0*)this)->M_474CE0(a1); }

void Tr58A7E0::Other_58A7E0()
{ sub_58A7E0(); }

int __stdcall C_pnl_inp::Other_4A2140(int a1, char* a2, int a3)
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
int C_cluster_520CE0::Stub_5EA410(int)
{ return 0; }

