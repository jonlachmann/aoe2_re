#include "C_vt61ECBC.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48
#include "ui/C_pnl_edit.hpp"
#include "ui/C_pnl_lst.hpp"

extern int g_652304;

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td447c10 {
public:
    void Other_447c10();
};
MATCH_FUNC(0x447BE0)
C_vt61ECBC* C_vt61ECBC::D_447BE0(int flags)
{
    ((Td447c10*)this)->Other_447c10();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x447C00)
void C_vt61ECBC::M_447C00()
{
    g_66EA48.DestroyPanel_49F960((const char*)&g_652304);
}

#ifndef MATCHED_NATIVE
// 0x447C10 — destructor body: free the 2x10 text buffers, drop the eight
// child panels (0x4A2120), clear +0x820, then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B447C10_4B11A0 {
public:
    virtual void vslot_00();
    ~B447C10_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61ECBC_447C10 : public B447C10_4B11A0 {
public:
    void* f_800;
    void* f_804;
    void* f_808;
    void* f_80c;
    void* f_810;
    void* f_814;
    void* f_818;
    void* f_81c;
    void* f_820;
    char pad_824[0x830 - 0x824];
    char* buf_830[10];
    char* buf_858[10];
    virtual void vslot_00();
    ~C_vt61ECBC_447C10();
};
MATCH_FUNC(0x447C10)
C_vt61ECBC_447C10::~C_vt61ECBC_447C10()
{
    for (int i = 0; i < 10; i++) {
        if (buf_830[i])
            sub_5F90B0(buf_830[i]);
        if (buf_858[i])
            sub_5F90B0(buf_858[i]);
    }
    Destroy_4A2120(&f_808);
    Destroy_4A2120(&f_80c);
    Destroy_4A2120(&f_810);
    Destroy_4A2120(&f_818);
    Destroy_4A2120(&f_81c);
    Destroy_4A2120(&f_814);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&f_804);
    f_820 = 0;
}

// 0x447D10 — input: edit box enter (0) accepts, OK/cancel/edit click (1)
// close; picking a list line (1) copies its text into the edit box, double
// click (3) or OK accepts. Unknown sources go to the panel base 0x4A1BE0.
// local view kept: 0x4A1BE0 lives on the panel base header shared by most TUs.
class S447D10Base { public: int M_4A1BE0(int src, int code, int a3, int a4); };
MATCH_FUNC(0x447D10)
int C_vt61ECBC::Handle_447D10(int src, int code, int a3, int a4)
{
    if (src != 0) {
        if (src == (int)edit_804) {
            if (code == 0) {
                Accept_447DD0();
                return 1;
            }
            if (code == 1) {
                M_447C00();
                return 1;
            }
        } else if (src == (int)f_81c) {
            if (code == 1) {
                M_447C00();
                return 1;
            }
        } else if (src == (int)list_814) {
            if (code == 1) {
                edit_804->SetText_4B3160(buf_858[list_814->GetSelectedValue_4BD5A0()]);
                return 1;
            }
            if (code == 3) {
                Accept_447DD0();
                return 1;
            }
        } else if (src == (int)f_818) {
            if (code == 1) {
                Accept_447DD0();
                return 1;
            }
        }
    } else
        return ((S447D10Base*)this)->M_4A1BE0(0, code, a3, a4);
    return 1;
}

// 0x447DD0 — hand the edit box text to the +0x820 receiver, then close.
class S447DD0Target { public: void M_4F1280(char* text); };
MATCH_FUNC(0x447DD0)
void C_vt61ECBC::Accept_447DD0()
{
    if (target_820)
        ((S447DD0Target*)target_820)->M_4F1280(edit_804->GetText_4B32E0());
    M_447C00();
}
#endif
