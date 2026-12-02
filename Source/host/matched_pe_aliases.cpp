// PE-named C++ forwarding methods for matched bodies.
// The binary's callers reference these mangled class/method names, while the
// equivalent byte-exact bodies exist under different names in the matched
// tree. Each wrapper calls the real matched code with the same arguments, so
// the linker binds the PE symbol to actual code rather than a host stub.

#include "Function.hpp"

class S5BFBF0 {
public:
    int Get_5BFBF0();
};

class C_cluster_522D20 {
public:
    void M_522D20(int);
};

class S4AF3E0 {
public:
    void M_4AF3E0(int,int);
};

class S4B88A0 {
public:
    void M_4B88A0();
};

class Sb474CB0 {
public:
    void M_474CB0(int);
};

class S5DCC30 {
public:
    void Init_5DCC30();
};

#include "ui/C_TRIBE_Screen_Options.hpp"

class S4AF4B0 {
public:
    void Set_4AF4B0(short,int,int);
};

class S48B3C0 {
public:
    void M_48B3C0(int);
};

#include "gfx/TDrawArea.hpp"

class S46GetBulk {
public:
    int Get_464290();
    int Get_463260();
};

class S5D17D0 {
public:
    bool Check_5D17D0();
};

class S410890 {
public:
    void M_410890();
};

class S464D90 {
public:
    bool Set_464D90(int);
};

class S4BD3E0 {
public:
    int M_4BD3E0();
};

// Minimal view (authoritative layout: app/C_vt61CE24.hpp, where these are
// virtual slots; Itanium mangling ignores virtual, and the calls below must
// stay direct, so this TU keeps its own non-virtual declaration).
class C_vt61CE24 {
public:
    int Get_48F970();
    double Get_48E2D0();
    void M_408650(int unused);
};

// Folded-body names used by other TUs (0x48F970 return +4, 0x408650 empty).
class S48F970Get { public: int Get_48F970(); };
class S408650Nop { public: void M_408650(int unused); };

class S4A0C10 {
public:
    void M_4A0C10(int);
};

class S58SetBulk {
public:
    void SetInt_58A7F0(int);
};

class S474250 {
public:
    void M_474250();
};

class Sb477C60 {
public:
    void M_477C60(int);
};

class S579640 {
public:
    int Get_579640(int);
};

class S4AF7D0 {
public:
    void M_4AF7D0(int,int,int);
};

class S43FAB0 {
public:
    S43FAB0* Self_43FAB0();
};

class S4B9D70 {
public:
    void M_4B9D70();
};

class S567BD0 {
public:
    int Get_567BD0(int);
};

class S4ASetBulk {
public:
    void SetInt_4AF860(int);
};

class S567BC0 {
public:
    int Get_567BC0(int);
};

class S49F770 {
public:
    void M_49FB00(int,int);
};

class T43A410 {
public:
    void SetInt_43A090(int);
};

class C_cluster_43A0A0 {
public:
    void SetInt_43A0A0(int);
};

class S4A2060 {
public:
    int Get_4A2060();
};

class C_pnl_edit {
public:
    void Hook_4A08C0(int);
};

class S410840 {
public:
    void M_410840();
};

class S4060A0 {
public:
    bool Check_4060A0();
};

class S4BD400 {
public:
    int M_4BD400(int);
};

class Sb474CE0 {
public:
    void M_474CE0(int);
};

void sub_58A7E0();
int __stdcall sub_4A2140(int,char*,int);
void Init_4A6E40();
void __cdecl sub_5F90B0(void*);
void Init_5CFAF0();
void Init_48BAD0();
void Free_4EE210();
void Init_4654D0();

class T5BFBF0 {
public:
    int Other_5BFBF0();
};

class S522C70 {
public:
    void M_522D20(int);
    void M_5DCC30();
};

class S4AF3A0 {
public:
    void M_4AF3E0(int,int);
    void M_4AF7D0(int,int,int);
};

class T4B88A0 {
public:
    void Other_4B88A0();
};

class T474CB0 {
public:
    void Other_474CB0(int);
};

class T4A1CD0_49F770 {
public:
    void Other_4A1CD0();
};

class S4AF2E0 {
public:
    void M_4AF4B0(short,int,int);
    void M_4AF860(int);
};

class T4A1CD0 {
public:
    void Other_4A1CD0();
};

class T48B3C0 {
public:
    void Other_48B3C0(int);
};

class T4BD6A0Registry {
public:
    int M_45FE50(int);
    void M_45FEA0(int);
};

class T464290 {
public:
    int Other_464290();
};

class S4ACC84 {
public:
    bool M_5D17D0();
};

class Ta474CB0 {
public:
    void Other_474CB0(int);
};

class Td410890 {
public:
    void Other_410890();
};

class T464D90 {
public:
    bool Other_464D90(int);
};

class C4BD3E0 {
public:
    int M_4BD3E0();
};

class T463260 {
public:
    int Other_463260();
};

class C_global_66EA48 {
public:
    int Hook_48F970();
};

class T4A0C10 {
public:
    void Other_4A0C10(int);
};

class S58A780 {
public:
    void M_58A7F0(int);
};

class Td474250 {
public:
    void Other_474250();
};

class Ta477C60 {
public:
    void Other_477C60(int);
};

class T579640 {
public:
    int Get_579640(int);
};

class T43FAB0 {
public:
    S43FAB0* Other_43FAB0();
};

class T4B9D70 {
public:
    void Other_4B9D70();
};

class T48F970 {
public:
    int Other_48F970();
};

class T4364F0 {
public:
    int Other_4364F0(int,int);
};

class T567BD0 {
public:
    int Get_567BD0(int);
};

class T567BC0 {
public:
    int Get_567BC0(int);
};

#include "ui/C_cluster_49F630.hpp"

// Linker-folded 0x49F620 body as called on a parent panel by ui/C_pnl_inp.cpp.
class TPnlInpParent49F620 {
public:
    int Get_49F620();
};

class T425650Sub {
public:
    void Hook_43A090(int);
    void Hook_43A0A0(int);
};


class T4A08C0 {
public:
    void Other_4A08C0(int);
};

class Td410840 {
public:
    void Other_410840();
};

class T4060A0 {
public:
    bool Other_4060A0();
};

class C_vt627428 {
public:
    double Sub_48E2D0();
};

class Tc4BD400 {
public:
    int Other_4BD400(int);
};

class T474CE0 {
public:
    void Other_474CE0(int);
};

class Tr58A7E0 {
public:
    void Other_58A7E0();
};

class C_pnl_inp {
public:
    int __stdcall Other_4A2140(int,char*,int);
};

int T5BFBF0::Other_5BFBF0()
{ return ((S5BFBF0*)this)->Get_5BFBF0(); }

void S522C70::M_522D20(int a1)
{ ((C_cluster_522D20*)this)->M_522D20(a1); }

void S4AF3A0::M_4AF3E0(int a1, int a2)
{ ((S4AF3E0*)this)->M_4AF3E0(a1, a2); }

void T4B88A0::Other_4B88A0()
{ ((S4B88A0*)this)->M_4B88A0(); }

void T474CB0::Other_474CB0(int a1)
{ ((Sb474CB0*)this)->M_474CB0(a1); }

void S522C70::M_5DCC30()
{ ((S5DCC30*)this)->Init_5DCC30(); }

void T4A1CD0_49F770::Other_4A1CD0()
{ ((C_TRIBE_Screen_Options*)this)->Hook_4A1CD0(); }

void S4AF2E0::M_4AF4B0(short a1, int a2, int a3)
{ ((S4AF4B0*)this)->Set_4AF4B0(a1, a2, a3); }

void T4A1CD0::Other_4A1CD0()
{ ((C_TRIBE_Screen_Options*)this)->Hook_4A1CD0(); }

void T48B3C0::Other_48B3C0(int a1)
{ ((S48B3C0*)this)->M_48B3C0(a1); }

int T4BD6A0Registry::M_45FE50(int a1)
{ return ((TDrawArea*)this)->GetDC_45FE50(a1); }

int T464290::Other_464290()
{ return ((S46GetBulk*)this)->Get_464290(); }

void T4BD6A0Registry::M_45FEA0(int a1)
{ ((TDrawArea*)this)->ReleaseDC_45FEA0(a1); }

bool S4ACC84::M_5D17D0()
{ return ((S5D17D0*)this)->Check_5D17D0(); }

void Ta474CB0::Other_474CB0(int a1)
{ ((Sb474CB0*)this)->M_474CB0(a1); }

void Td410890::Other_410890()
{ ((S410890*)this)->M_410890(); }

bool T464D90::Other_464D90(int a1)
{ return ((S464D90*)this)->Set_464D90(a1); }

int C4BD3E0::M_4BD3E0()
{ return ((S4BD3E0*)this)->M_4BD3E0(); }

int T463260::Other_463260()
{ return ((S46GetBulk*)this)->Get_463260(); }

int C_global_66EA48::Hook_48F970()
{ return ((C_vt61CE24*)this)->Get_48F970(); }

int S48F970Get::Get_48F970()
{ return ((C_vt61CE24*)this)->Get_48F970(); }

void S408650Nop::M_408650(int a1)
{ ((C_vt61CE24*)this)->M_408650(a1); }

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

void S4AF3A0::M_4AF7D0(int a1, int a2, int a3)
{ ((S4AF7D0*)this)->M_4AF7D0(a1, a2, a3); }

S43FAB0* T43FAB0::Other_43FAB0()
{ return ((S43FAB0*)this)->Self_43FAB0(); }

void T4B9D70::Other_4B9D70()
{ ((S4B9D70*)this)->M_4B9D70(); }

int T48F970::Other_48F970()
{ return ((C_vt61CE24*)this)->Get_48F970(); }

int T4364F0::Other_4364F0(int a1, int a2)
{ return ((C_TRIBE_Screen_Options*)this)->M_4364F0(a1, a2); }

int T567BD0::Get_567BD0(int a1)
{ return ((S567BD0*)this)->Get_567BD0(a1); }

void S4AF2E0::M_4AF860(int a1)
{ ((S4ASetBulk*)this)->SetInt_4AF860(a1); }

int T567BC0::Get_567BC0(int a1)
{ return ((S567BC0*)this)->Get_567BC0(a1); }

void C_cluster_49F630::Hook_49FB00(int a1, int a2)
{ ((S49F770*)this)->M_49FB00(a1, a2); }

void T425650Sub::Hook_43A090(int a1)
{ ((T43A410*)this)->SetInt_43A090(a1); }

void T425650Sub::Hook_43A0A0(int a1)
{ ((C_cluster_43A0A0*)this)->SetInt_43A0A0(a1); }

int T49F650Key::Get_4A2060()
{ return ((S4A2060*)this)->Get_4A2060(); }

int TPnlInpParent49F620::Get_49F620()
{ return ((C_cluster_49F630*)this)->Get_49F620(); }

void T4A08C0::Other_4A08C0(int a1)
{ ((C_pnl_edit*)this)->Hook_4A08C0(a1); }

void Td410840::Other_410840()
{ ((S410840*)this)->M_410840(); }

bool T4060A0::Other_4060A0()
{ return ((S4060A0*)this)->Check_4060A0(); }

double C_vt627428::Sub_48E2D0()
{ return ((C_vt61CE24*)this)->Get_48E2D0(); }

int Tc4BD400::Other_4BD400(int a1)
{ return ((S4BD400*)this)->M_4BD400(a1); }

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

