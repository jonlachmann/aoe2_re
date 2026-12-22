#include "C_cluster_4ED280.hpp"
#include "sim/C_vt62C1E0.hpp"   // structure pass 2: the global
#include "matched_mem.h"

extern int g_chat_log_664524;
extern void __cdecl sub_5F90B0(void* p);
extern int __cdecl sub_5FF460(char* a1, char* a2);

#include "ui/C_cluster_4AF360.hpp"
#include "ui/C_cluster_4AF870.hpp"
#include "app/C_vt61DF78.hpp"   // basegame object (0x6645C4)

// 0x4ED280 — dispatch the object's +0x10C slot (this, &field_97c, 0x24E,
// 0x181, 0x1C, 0x1C, 0, 0); when nonzero dispatch +0x120 (this, &field_978,
// 0x2536, 0x272, 0x17E, 0x9E, 0x26, 0xB, 0, 1, 1); when nonzero require the
// 0x664524 global, run its 0x422A70 entry, then the 0x58A800 entry on the
// result; only when that entry returns zero call the +0x97C object's +0xF4
// slot with 1.
MATCH_FUNC(0x4ED280)
void T4ED280Self::BuildOptions_4ED280()
{
    if (Vt_67((int)this, (int*)&field_97c, 0x24E, 0x181, 0x1C, 0x1C, 0, 0) == 0)
        return;
    if (Vt_72((__int16**)this, (__int16**)field_978, 0x2536, 0x272, 0x17E, 0x9E, 0x26, 0xB,
              0, 1, 1) == 0)
        return;
    T4ED280Global* g = ((T4ED280Global*)ADDR(g_chat_log_664524));
    if (g == 0)
        return;
    int r = g->GetDisplay_422A70();
    if (r == 0)
        return;
    if (((T4ED280Bulk*)r)->M_58A800() != 0)
        return;
    ((T4ED280Obj*)field_97c)->SetState_F4(1);
}

class S4ED000Draw { public: int M_45E2C0(int w, int a2, int bpp); };

// 0x4ED000 — build the screen-resolution panel: title +0x938, three rows
// (label +0x93C[k] id 0x2532+k, radio +0x958[k]) at y = 401 + 30*k; group the
// radios (0x4AF400), select by the app config width (+0x8F4: 1024 -> [1],
// 1280 -> [2], else [0]) and disable (0x4F22F0) each mode 0x45E2C0 rejects.
MATCH_FUNC(0x4ED000)
void T4ED280Self::BuildResolutionPanel_4ED000()
{
    if (!Vt_72((__int16**)this, (__int16**)&resTitle_938, 0x2531, 0x1be, 0x17d,
               0xa1, 0x12, 0xb, 0, 1, 0))
        return;
    int k;
    for (k = 0; k < 3; k++)
    {
        if (!Vt_72((__int16**)this, (__int16**)&resLabels_93c[k], k + 0x2532,
                   0x1de, 0x191 + k * 0x1e, 0x64, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Vt_68((__int16**)this, (__int16**)&resRadios_958[k], 0x1be,
                   0x191 + k * 0x1e, 0x1c, 0x1c, 0, 0))
            return;
    }
    for (k = 0; k < 3; k++)
        ((S4AF400*)resRadios_958[k])->SetRadioGroup_4AF400((int*)resRadios_958, 3);
    switch (*(int*)(*(char**)((char*)g_game_6645c4 + 0x24) + 0x8f4))
    {
    case 0x400:
        ((C_cluster_4AF870*)resRadios_958[1])->SelectRadio_4AF870();
        break;
    case 0x500:
        ((C_cluster_4AF870*)resRadios_958[2])->SelectRadio_4AF870();
        break;
    default:
        ((C_cluster_4AF870*)resRadios_958[0])->SelectRadio_4AF870();
        break;
    }
    if (!(*(S4ED000Draw**)*(char**)((char*)this + 0x20))->M_45E2C0(0x320, 0, 8))
        EnableRowButton_4F22F0(resRadios_958[0], 1);
    if (!(*(S4ED000Draw**)*(char**)((char*)this + 0x20))->M_45E2C0(0x400, 0, 8))
        EnableRowButton_4F22F0(resRadios_958[1], 1);
    if (!(*(S4ED000Draw**)*(char**)((char*)this + 0x20))->M_45E2C0(0x500, 0, 8))
        EnableRowButton_4F22F0(resRadios_958[2], 1);
}

// 0x4ED180 — build the +0x948 panel: a +0x120 call for the title, then three
// rows (label +0x94C[k] with id 0x253A+k, button +0x964[k] via +0x110) at
// y = 270 + 30*k, bailing on the first failure. Then 0x4AF400(&+0x964, 3) on
// each button and select one by the 0x6645C4 app's 0x421FB0 value (1 -> [2],
// 2 -> [1], 3/default -> [0]) through 0x4AF870. Returns void (eax garbage).
// Matched with a `k < 3` index loop (VC6 rewrites the test to y < 0x168) and
// separate `case 3` / `default` bodies (the cross-jumped `dec eax`).
MATCH_FUNC(0x4ED180)
void T4ED280Self::BuildPanel948_4ED180()
{
    if (!Vt_72((__int16**)this, (__int16**)&field_948, 0x253d, 0x2bc, 0xe6,
               0x62, 0x28, 0xb, 0, 1, 1))
        return;
    int k;
    for (k = 0; k < 3; k++)
    {
        if (!Vt_72((__int16**)this, (__int16**)&field_94c[k], k + 0x253a,
                   0x2da, 0x10e + k * 0x1e, 0x64, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Vt_68((__int16**)this, (__int16**)&field_964[k], 0x2bc,
                   0x10e + k * 0x1e, 0x1c, 0x1c, 0, 0))
            return;
    }
    for (k = 0; k < 3; k++)
        ((S4AF400*)field_964[k])->SetRadioGroup_4AF400((int*)field_964, 3);
    switch (((RGE_Base_Game*)g_game_6645c4)->Get_421FB0())
    {
    case 1:
        ((C_cluster_4AF870*)field_964[2])->SelectRadio_4AF870();
        break;
    case 2:
        ((C_cluster_4AF870*)field_964[1])->SelectRadio_4AF870();
        break;
    case 3:
        ((C_cluster_4AF870*)field_964[0])->SelectRadio_4AF870();
        break;
    default:
        ((C_cluster_4AF870*)field_964[0])->SelectRadio_4AF870();
        break;
    }
}

// 0x4ED310 — pass a1 to slot +0x14 of the +0x990, +0x988, +0x994, +0x998
// and +0x99C controls (in that order, no null checks).
MATCH_FUNC(0x4ED310)
void T4ED280Self::ActivateGroup_4ED310(int a1)
{
    field_990->SetActive_14(a1);
    field_988->SetActive_14(a1);
    field_994->SetActive_14(a1);
    field_998->SetActive_14(a1);
    field_99c->SetActive_14(a1);
}

// 0x4ED630 — +0x8A4 button gets slot +0x14 with 0, the ten +0x8A8.. buttons
// with a1; then +0x8A8..+0x8C8 (nine) get colour 0xFAFAFA through 0x4BBA80.
MATCH_FUNC(0x4ED630)
void T4ED280Self::ActivateButtons_4ED630(int a1)
{
    if (buttons_8a4[0])
        buttons_8a4[0]->SetActive_14(0);
    if (buttons_8a4[1])
        buttons_8a4[1]->SetActive_14(a1);
    if (buttons_8a4[2])
        buttons_8a4[2]->SetActive_14(a1);
    if (buttons_8a4[3])
        buttons_8a4[3]->SetActive_14(a1);
    if (buttons_8a4[4])
        buttons_8a4[4]->SetActive_14(a1);
    if (buttons_8a4[5])
        buttons_8a4[5]->SetActive_14(a1);
    if (buttons_8a4[6])
        buttons_8a4[6]->SetActive_14(a1);
    if (buttons_8a4[7])
        buttons_8a4[7]->SetActive_14(a1);
    if (buttons_8a4[8])
        buttons_8a4[8]->SetActive_14(a1);
    if (buttons_8a4[9])
        buttons_8a4[9]->SetActive_14(a1);
    if (buttons_8a4[10])
        buttons_8a4[10]->SetActive_14(a1);
    if (buttons_8a4[1])
        buttons_8a4[1]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[2])
        buttons_8a4[2]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[3])
        buttons_8a4[3]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[4])
        buttons_8a4[4]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[5])
        buttons_8a4[5]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[6])
        buttons_8a4[6]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[7])
        buttons_8a4[7]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[8])
        buttons_8a4[8]->SetTextColors_4BBA80(0xfafafa, 0);
    if (buttons_8a4[9])
        buttons_8a4[9]->SetTextColors_4BBA80(0xfafafa, 0);
}

// Owner of the two pnl_btn calls made by 0x4F22F0: 0x4AF980 (set disabled)
// and 0x4AF800 (set the state's text/shadow colour pair).
class S4F22F0Btn {
public:
    void SetDisabled_4AF980(int disabled);
    void Set_4AF800(int index, int a, int b);
};

// 0x4F22F0 — enable/disable a row button: forward a2 to 0x4AF980, then colour
// state 0 grey (0x8A8E93 twice) when disabled, else with this screen's
// +0x330/+0x334 text colours. A null control is ignored.
MATCH_FUNC(0x4F22F0)
void T4ED280Self::EnableRowButton_4F22F0(int* ctl, int a2)
{
    if (ctl == 0)
        return;
    ((S4F22F0Btn*)ctl)->SetDisabled_4AF980(a2);
    if (a2)
        ((S4F22F0Btn*)ctl)->Set_4AF800(0, 0x8a8e93, 0x8a8e93);
    else
        ((S4F22F0Btn*)ctl)->Set_4AF800(0, *(int*)((char*)this + 0x330),
                                       *(int*)((char*)this + 0x334));
}
