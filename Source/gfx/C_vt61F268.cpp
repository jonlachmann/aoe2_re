#include "C_vt61F268.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48
#include "sim/C_vt62C1E0.hpp"         // g_6645c4

extern void __cdecl sub_5F90B0(void* p);
class Td44b470 {
public:
    void Other_44b470();
};
MATCH_FUNC(0x44B3E0)
C_vt61F268* C_vt61F268::D_44B3E0(int flags)
{
    ((Td44b470*)this)->Other_44b470();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44B400 — constructor: screen base 0x4B0F30("Help Dialog"), vtable
// 0x61F268, then the setup 0x44B500(a1..a6).
class B44B400_4B0F30 {
public:
    B44B400_4B0F30(char* name);   // 0x4B0F30
    ~B44B400_4B0F30();            // 0x4B11A0
    char pad_00[0x914];
};
class C_vt61F268_44B400 : public B44B400_4B0F30 {
public:
    C_vt61F268_44B400(int a1, int a2, int a3, int a4, int a5, int a6);
    void Setup_44B500(int a1, int a2, int a3, int a4, int a5, int a6);
};
MATCH_FUNC(0x44B400)
C_vt61F268_44B400::C_vt61F268_44B400(int a1, int a2, int a3, int a4, int a5, int a6)
    : B44B400_4B0F30("Help Dialog")
{
    *(int*)this = 0x61f268;
    Setup_44B500(a1, a2, a3, a4, a5, a6);
}

// 0x44B470 — destructor body: delete the four buttons, then the screen
// base dtor 0x4B11A0.
class T44B470Child {
public:
    virtual ~T44B470Child();
};
class B44B470_4B11A0 {
public:
    virtual void vslot_00();
    ~B44B470_4B11A0();            // 0x4B11A0
    char pad_04[0x904 - 4];
};
class C_vt61F268_44B470 : public B44B470_4B11A0 {
public:
    T44B470Child* field_904;
    T44B470Child* field_908;
    T44B470Child* ok_90c;
    T44B470Child* help_910;
    virtual void vslot_00();
    ~C_vt61F268_44B470();
};
MATCH_FUNC(0x44B470)
C_vt61F268_44B470::~C_vt61F268_44B470()
{
    delete ok_90c;
    delete help_910;
    delete field_908;
    delete field_904;
}

extern "C" __declspec(dllimport) int __stdcall WinHelpA(void* hwnd, const char* file,
                                                          unsigned int cmd, unsigned long data);

// 0x44B860 — child notify: ok closes the dialog (reactivate +0x804, destroy
// "Help Dialog"); the help button does the same and opens empires.hlp at
// the +0x800 topic (HELP_KEY).
MATCH_FUNC(0x44B860)
int C_vt61F268::M_44B860(void* who, int code, int a3, int a4)
{
    int topic = topic_800;
    if (code == 1) {
        if (who == ok_90c) {
            g_66EA48.M_49F770(back_804, 0);
            g_66EA48.M_49F960("Help Dialog");
            return 1;
        }
        if (who == help_910) {
            g_66EA48.M_49F770(back_804, 0);
            g_66EA48.M_49F960("Help Dialog");
            void* hwnd = g_6645c4->field_28;
            WinHelpA(hwnd, "empires.hlp", 0x101, (unsigned long)GetString_4A2180(topic));
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif

// 0x44B920 — mouse handler: a press outside the dialog (slot +0xCC) acts as
// the ok button; otherwise the panel_ez handler 0x4A3370.
MATCH_FUNC(0x44B920)
int C_vt61F268::M_44B920(int a1, int x, int y, int a4, int a5)
{
    if (!slot_51(x, y)) {
        slot_49(ok_90c, 1, 0, 0);
        return 1;
    }
    return M_4A3370(a1, x, y, a4, a5);
}
