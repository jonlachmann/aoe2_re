#include "ptrint.h"
#include "C_vt624100.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_cluster_49F630.hpp"

// 0x4D3C60 — the aftermath screen constructor ("Aftermath Screen", vtable
// 0x624100). Written as the ctor of an address-suffixed view over a local
// screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0), like 0x4EB4B0.
// Shows the scenario's victory (text 2) or defeat (text 3) aftermath text.
extern char g_vt_624100;
class P4D3C60 {                   // created child panels
public:
    virtual void Delete_00(); virtual void Setup_04(); virtual void s02(); virtual void SetPosSize_0C();
    virtual void SetColor_10(); virtual void SetActive_14(); virtual void SetPositioning_18(); virtual void SetFixedPos_1C();
    virtual void SetRedraw_20(); virtual void RedrawOverlaps_24(); virtual void BeginDraw_28(); virtual void EndDraw_2C();
    virtual void Draw_30(); virtual void DrawBackground_34(); virtual void DrawOffset_38(); virtual void DrawBackground_3C();
    virtual void DrawOffsetAlt_40(); virtual void Present_44(); virtual void s18(); virtual void Idle_4C();
    virtual void Resize_50(); virtual void Paint_54(); virtual void Key_58(); virtual void Char_5C();
    virtual void Command_60(); virtual void User_64(); virtual void Timer_68(); virtual void Scroll_6C();
    virtual void MouseDown_70(); virtual void MouseMove_74(); virtual void MouseUp_78(); virtual void DblClick_7C();
    virtual void Wheel_80(); virtual void OwnWheel_84(); virtual void ExtraButton_88(); virtual void OwnExtraButton_8C();
    virtual void Move_90(); virtual void LeftDown_94(); virtual void LeftHold_98(); virtual void LeftDrag_9C();
    virtual void LeftUp_A0(); virtual void LeftDblClick_A4(); virtual void RightDown_A8(); virtual void RightHold_AC();
    virtual void RightDrag_B0(); virtual void RightUp_B4(); virtual void RightDblClick_B8(); virtual void OwnKey_BC();
    virtual void OwnChar_C0(); virtual void Notify_C4(); virtual void GetRect_C8(); virtual void Contains_CC();
    virtual void SetFocus_D0(); virtual void SetTabLinks_D4(); virtual void s54(); virtual void HelpAt_DC();
    virtual void s56(); virtual void AllOk_E4(); virtual void s58(); virtual void s59();
    virtual void QueryPoint_F0(); virtual void s61(); virtual void s62(); virtual void SetText_FC();
    virtual void s64(); virtual void s65(); virtual void s66();
    virtual void SetBevel_10C(int a1, int c0, int c1, int c2, int c3, int c4, int c5); // +0x10C
};
class T4D3C60Scn { public: char* Text_4CFA00(int i); };
class TScr4D3C60 {
public:
    TScr4D3C60(char* name);       // 0x4B9B30
    ~TScr4D3C60();                // 0x4B9B50
    int M_4B9B60(PTRINT a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    int M_4A4570(void* parent, P4D3C60** out, PTRINT id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4830(void* parent, P4D3C60** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, P4D3C60** out, int id, int a4, PTRINT x, int y, int w,
                 int h, int a9, int a10, int a11);
    void SetCurrChild_4A1DD0(P4D3C60* p);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x328 - 0xe0];
    unsigned char bevel_328[6];   // +0x328 bevel colours
    char pad_32e[0x7e4 - 0x32e];
};
class C_vt624100_4D3C60 : public TScr4D3C60 {
public:
    C_vt624100_4D3C60();
    P4D3C60* title_7e4;           // +0x7E4
    P4D3C60* text_7e8;           // +0x7E8
    P4D3C60* scrollbar_7ec;           // +0x7EC
    P4D3C60* continue_7f0;           // +0x7F0
};
#ifndef MATCHED_NATIVE
// World view through an inline getter: both scenario-text arms load the world
// into eax and share the +0x6C load and call (it also fixed the &field_7e4
// vs &field_7ec register choice).
struct W4D3C60W { char pad[0x6c]; T4D3C60Scn* obj_6c; };
static inline W4D3C60W* W4D3C60() { return (W4D3C60W*)g_game_6645c4->world_41C; }
MATCH_FUNC(0x4D3C60)
C_vt624100_4D3C60::C_vt624100_4D3C60() : TScr4D3C60("Aftermath Screen")
{
    PTRINT dd;
    char* text;

    *(void**)this = &g_vt_624100;
    title_7e4 = 0;
    continue_7f0 = 0;
    text_7e8 = 0;
    scrollbar_7ec = 0;
    dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1))
    {
        error_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    M_4A4570(this, &title_7e4, 0xc351, 3, 0xc, 0x31a, 0x28, 1, 1, 1, 0);
    if (g_game_6645c4->CurrentPlayer_41F840()->field_a2 == 1)
        text = W4D3C60()->obj_6c->Text_4CFA00(2);
    else
        text = W4D3C60()->obj_6c->Text_4CFA00(3);
    M_4A4830(this, &text_7e8, text, 0x57, 0x57, 0x272, 0x1aa, 0xb, 0, 0, 1);
    ((TEasy_Panel*)this)->M_4A55F0(&scrollbar_7ec, text_7e8, 0x14);
    ((TEasy_Panel*)this)->Redraw_4A66F0((class TTextPanel*)text_7e8);
    text_7e8->SetBevel_10C(3, bevel_328[0], bevel_328[1], bevel_328[2], bevel_328[3],
                       bevel_328[4], bevel_328[5]);
    M_4A3D40(this, &continue_7f0, 0xc352, 0, 0x131, 0x226, 0xbe, 0x25, 0, 0, 0);
    SetCurrChild_4A1DD0(continue_7f0);
}
#endif

class Td4d3e70 {
public:
    void Other_4d3e70();
};
MATCH_FUNC(0x4D3E50)
TRIBE_Screen_Aftermath* TRIBE_Screen_Aftermath::D_4D3E50(int flags)
{
    ((Td4d3e70*)this)->Other_4d3e70();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4D3E70 — aftermath screen destructor: delete the four child panels
// through their virtual deleting dtors, then the screen base dtor 0x4B9B50.
class P4D3E70 {
public:
    virtual ~P4D3E70();
};
class B4D3E70 {
public:
    virtual void vslot_00(int a1);
    ~B4D3E70();                   // 0x4B9B50
    char pad_04[0x7e4 - 4];
};
class C_vt624100_4D3E70 : public B4D3E70 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624100_4D3E70();
    P4D3E70* title_7e4;           // +0x7E4
    P4D3E70* text_7e8;           // +0x7E8
    P4D3E70* scrollbar_7ec;           // +0x7EC
    P4D3E70* continue_7f0;           // +0x7F0
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D3E70)
C_vt624100_4D3E70::~C_vt624100_4D3E70()
{
    if (title_7e4)
        delete title_7e4;
    if (text_7e8)
        delete text_7e8;
    if (scrollbar_7ec)
        delete scrollbar_7ec;
    if (continue_7f0)
        delete continue_7f0;
}
#endif

// 0x4D3F00 — slot +0x4C (idle): make sure the app is active, then the
// panel base tick 0x4A1160.
MATCH_FUNC(0x4D3F00)
int TRIBE_Screen_Aftermath::Idle_4D3F00()
{
    if (!g_game_6645c4->active_200)
        g_game_6645c4->Hook_421EC0();
    return Idle_4A1160();
}

// 0x4D3F30 — slot +0xC4 (child notify): the continue button returns to the
// achievements screen and drops this one.
MATCH_FUNC(0x4D3F30)
int TRIBE_Screen_Aftermath::Notify_4D3F30(void* who, int code, int a3, int a4)
{
    if (code == 1 && who == continue_7f0)
    {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Achievements Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Aftermath Screen");
        return 1;
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

