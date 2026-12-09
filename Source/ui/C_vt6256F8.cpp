#include "C_vt6256F8.hpp"
#include "globals.hpp"
#include "C_pnl_btn.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl *Sprintf3Fn_4F6850)(char*, int, int);

class T4F6850Ctl {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void SetVisible_14(int v);
    void SetColor_4BBA80(int color, int b);
};
// +0xFC is far down the vtable: declare via padding slots.
class T4F6850Text : public T4F6850Ctl {
public:
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void s61(); virtual void s62();
    virtual void SetText_fc(char* text, int b);
    void M_4BBA80(int color, int shadow);
};
class T6256Label {
public:
    char pad_00[0x108];
    int field_108;                  // +0x108
    int M_4B2A10(int a1);
    int M_4B2810(int a1);
    int M_4B2A50();
};
#include "game/C_global_66451C.hpp"   // g_664520
#include "game/S438120.hpp"
#include "sim/C_cluster_520CE0.hpp"
class T4F6850Btn { public: void M_4AF980(int v); };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4f37c0 {
public:
    void Other_4f37c0();
};
MATCH_FUNC(0x4F3440)
C_vt6256F8* C_vt6256F8::D_4F3440(int flags)
{
    ((Td4f37c0*)this)->Other_4f37c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4F37C0 — destructor: release the eight +0xDBC controls (0x4A2120), then
// the setup-screen base dtor 0x4F6080 (shadow base for the compiler-emitted
// vptr store and EH frame).
class SdBase4F37C0 {             // local view kept: real base dtor (0x4F6080) for the EH frame
public:
    virtual void Vt_00();
    ~SdBase4F37C0();
    char pad_04[0xdbc - 4];
};
class C_vt6256F8_4F37C0 : public SdBase4F37C0 {
public:
    void* f_dbc[8];               // +0xDBC
    virtual void Vt_00();
    ~C_vt6256F8_4F37C0();
    void Destroy_4A2120(void* slot);
};
MATCH_FUNC(0x4F37C0)
C_vt6256F8_4F37C0::~C_vt6256F8_4F37C0()
{
    for (int i = 0; i < 8; i++)
        Destroy_4A2120(&f_dbc[i]);
}

// 0x4F5AB0 — reset the setup screen's state (slot 89, shared by the 0x6256F8
// and 0x6258F8 vtables): clear the control/value fields, then reset the game
// object's settings and the eight player slots (multiplayer: colours, teams,
// civs; single-player: the scenario defaults). Matched with the 15-array
// clear loop in the original's store order (Scripts/hc_order.py); the
// +0xB60..+0xB7C block really is cleared twice.
extern unsigned char g_64d4ac;
extern "C" void __cdecl sub_5FCA3B(unsigned int seed);   // srand
class T4F5AB0Prof {
public:
    void M_465110();
    void M_465140();
};
MATCH_FUNC(0x4F5AB0)
void C_vt6256F8::M_4F5AB0()
{
    int i;

    field_7f8 = 0;
    field_7fc = 0;
    field_800 = 0;
    field_808 = 0;
    field_80c = 0;
    field_810 = 0;
    field_814 = 0;
    field_818 = 0;
    field_d64 = 0;
    field_7e4 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    field_7f0 = 0;
    field_7f4 = 0;
    field_dac = 0;
    field_db0 = 0;
    field_da8 = 0;
    field_b9c = -1;
    field_ba0 = -1;
    for (i = 0; i < 8; i++) {
        latency_time_d68[i] = 0;
        array_9a0[i] = 0;
        array_9c0[i] = 0;
        array_9e0[i] = 0;
        array_940[i] = 0;
        array_960[i] = 0;
        array_980[i] = 0;
        array_840[i] = 0;
        latency_860[i] = 0;
        array_880[i] = 0;
        array_8a0[i] = 0;
        array_8c0[i] = 0;
        array_8e0[i] = 0;
        array_900[i] = 0;
        array_920[i] = 0;
    }
    field_a00 = 0;
    field_a04 = 0;
    field_a0c = 0;
    field_a08 = 0;
    field_b90 = 0;
    field_a10 = 0;
    field_a14 = 0;
    field_a18 = 0;
    for (i = 0; i < 20; i++) {
        array_a1c[i] = 0;
        array_a6c[i] = 0;
        array_cc8[i] = 1;
    }
    field_abc = 0;
    field_ac0 = 0;
    field_ac4 = 0;
    field_ae4 = 0;
    field_ac8 = 0;
    field_acc = 0;
    field_ad0 = 0;
    field_ad4 = 0;
    field_ad8 = 0;
    field_adc = 0;
    field_ae0 = 0;
    field_ae8 = 0;
    field_aec = 0;
    field_af0 = 0;
    field_af4 = 0;
    field_af8 = 0;
    field_afc = 0;
    field_b20 = 0;
    field_b24 = 0;
    field_b28 = 0;
    field_b2c = 0;
    field_b30 = 0;
    field_b34 = 0;
    field_b00 = 0;
    field_b04 = 0;
    field_b10 = 0;
    field_b14 = 0;
    field_b08 = 0;
    field_b0c = 0;
    field_b18 = 0;
    field_b1c = 0;
    field_b60 = 0;
    field_b64 = 0;
    field_b70 = 0;
    field_b74 = 0;
    field_b78 = 0;
    field_b7c = 0;
    field_b84 = 0;
    for (i = 0; i < 5; i++) {
        array_b38[i] = 0;
        array_b4c[i] = 0;
    }
    field_b60 = 0;
    field_b64 = 0;
    field_b70 = 0;
    field_b74 = 0;
    field_b78 = 0;
    field_b7c = 0;
    field_b94 = -2;
    field_b98 = 0;
    field_ba4 = 0;
    field_bac = 0;
    field_bb0 = -1;
    field_bb4 = 0;
    field_bb8 = 0;
    field_bbc = 0;
    field_bc0 = 0;
    field_cc0 = g_6645c4->IsZero928_421770();
    field_d20 = 8;
    field_ba8 = 8;
    field_cc4 = 0;
    field_d18 = 0;
    field_d1c = 0;
    field_d24 = 0;
    field_d28 = 0;
    field_d2c = 0;
    field_d30 = 0;
    field_d34 = 0;
    for (i = 0; i < 8; i++)
        array_d40[i] = 0;
    field_d60 = 0;
    field_d88 = 0;
    g_6645c4->Set9D0_421B60(0);
    if (g_6645c4->Get9AA_4217C0()) {
        g_6645c4->Set9D4_421AB0(0);
        g_6645c4->Set9D8_421AC0(0);
        g_6645c4->Set928_421A60(0);
        g_6645c4->M_421A80(g_662be0);
        ((T4F5AB0Prof*)g_6645c4->field_1C)->M_465140();
        g_6645c4->SetInt_5BAF20(1);
        g_6645c4->SetInt_5BAF40(1);
        g_6645c4->Set9B3_421B90(8);
        g_6645c4->Set9B1_421B70(1);
        g_6645c4->Set9AE_421B40(0);
        g_6645c4->SetByte_5BB180(0);
        g_6645c4->SetByte_5BB170(1);
        g_6645c4->Set9BF_421710(0);
        g_6645c4->SetByte_5BB1D0(0);
        g_6645c4->SetByte_5BB1E0(0);
        g_6645c4->SetByte_5BB1F0(0);
        g_6645c4->SetByte_5BB210(0);
        g_6645c4->Set9AE_421B40(0);
        sub_5FCA3B(timeGetTime());
        for (i = 0; i < 8; i++) {
            array_d38[i] = (unsigned char)(i + 1);
            g_6645c4->SetByte_5BAFA0(i, 0x1e);
            g_6645c4->SetInt_5BAFD0(i, i);
            g_6645c4->SetBit_421BB0(i, 0);
            g_6645c4->M_421BD0(i, g_64d4ac);
            g_6645c4->Set_5BB000(i, array_d38[i]);
            g_6645c4->Set_421C30(i, 1);
            g_6645c4->SetByte2_5BB040(i, 0);
            g_6645c4->M_5BB080(i, 0);
        }
        if (g_664520->M_42D490()) {
            g_6645c4->M_421BD0(0, g_64d4ac);
            g_6645c4->slot_019();
            field_d88 = 0;
        }
    } else {
        sub_5FCA3B(timeGetTime());
        ((T4F5AB0Prof*)g_6645c4->field_1C)->M_465110();
        g_6645c4->Set9D4_421AB0(0);
        g_6645c4->Set9D8_421AC0(0);
        g_6645c4->SetInt_5BAF20(1);
        g_6645c4->SetInt_5BAF40(1);
        g_6645c4->Set9B1_421B70(1);
        g_6645c4->Set9AE_421B40(1);
        g_6645c4->SetByte_5BB180(0);
        g_6645c4->SetByte_5BB170(1);
        g_6645c4->SetByte_5BB1D0(0);
        g_6645c4->SetByte_5BB210(0);
        for (i = 0; i < 8; i++) {
            g_6645c4->SetBit_421BB0(i, 0);
            g_6645c4->M_421BD0(i, g_64d4ac);
        }
        if (g_6645c4->Get928_421760())
            g_6645c4->Set_5BAF70(0, 0);
    }
}

MATCH_FUNC(0x4F6850)
int C_vt6256F8::M_4F6850()
{
#ifndef MATCHED_NATIVE
    unsigned long now = timeGetTime();
    if (field_7e4 && g_6645c4->field_90) {
        if (!g_6645c4->field_90->M_5217F0(field_b9c)) {
            V_c4(field_7e8, field_7ec, field_7f0, field_7f4);
            return 1;
        }
    } else {
        if (!g_6645c4->field_200)
            g_6645c4->Hook_421EC0();
        if (g_6645c4->Get9AA_4217C0()) {
            g_664520->M_433350();
            if (field_d64 == 0) {
                field_d64 = now;
            } else if (now - field_d64 > 200) {
                field_d64 = now;
                for (int i = 0; i < 8; i++) {
                    char buf[20];
                    C_global_66451C* g = g_664520;
                    int lat = g->field_15f8->Latency_438910(i + 1);
                    if (lat >= 0 && i != g_664520->M_42D470() - 1) {
                        if (latency_time_d68[i] == 0)
                            latency_time_d68[i] = now;
                        ((Sprintf3Fn_4F6850)sub_5FCE14)(buf, 0x64daf4, lat);
                        latency_860[i]->SetVisible_14(1);
                    } else {
                        latency_time_d68[i] = 0;
                        buf[0] = 0;
                        latency_860[i]->SetText_fc(g_662be0, 0);
                        latency_860[i]->SetVisible_14(0);
                    }
                    if ((unsigned int)lat <= 400)
                        latency_860[i]->SetColor_4BBA80(0xff00, 0);
                    else if ((unsigned int)lat <= 1000)
                        latency_860[i]->SetColor_4BBA80(0xffff, 0);
                    else
                        latency_860[i]->SetColor_4BBA80(0xff, 0);
                    if (now - latency_time_d68[i] > 5000)
                        latency_860[i]->SetText_fc(buf, 0);
                }
            }
            if (field_d60 && g_664520->M_42D490())
                g_664520->M_428C20(0, 1);
            field_d60 = now;
            if (field_dac) {
                if (!g_664520->M_42F680() && g_664520->M_42D490()) {
                    M_4F6B70(1);
                } else {
                    unsigned int secs = 10 - (timeGetTime() - field_dac) / 1000;
                    if (secs == 0 || secs > 10) {
                        field_dac = 0;
                        field_db0 = 0;
                        if (g_664520->M_42D490() && !V_168(0)) {
                            field_ac8->M_4AF980(0);
                            M_4F6BE0(0x29a);
                        }
                        return 1;
                    }
                    if (secs != field_db0) {
                        field_db0 = secs;
                        if (g_664520->M_42D490()) {
                            M_4F6BE0(field_db0);
                            return M_4A1160();
                        }
                        if (field_db0 == 10 || field_db0 == 5 || field_db0 == 1) {
                            M_4F9520(field_db0);
                            return M_4A1160();
                        }
                    }
                }
            }
        }
        return M_4A1160();
    }
    return 1;
#else
    return 1;
#endif
}

MATCH_FUNC(0x4FA920)
int C_vt6256F8::M_4FA920(int a, int b)
{
    (void)a; (void)b;
    return 1;
}

MATCH_FUNC(0x4FA930)
void C_vt6256F8::M_4FA930(int index, int flag)
{
    if (flag == 1 && field_bb4 != 0)
        array_960[index]->M_4AF8F0(field_bb4);
    else
        array_960[index]->M_4AF8F0(g_6645c4->Get_5BAFF0(index));
    int id = array_960[index]->Get_4AF9F0();
    char* line1;
    char* line2;
    array_960[index]->GetText_4AFA20((short)id, &line1, &line2);
    int color;
    int shadow;
    array_960[index]->GetColors_4AFA60((short)id, &color, &shadow);
    ((T4F6850Text*)array_900[index])->SetText_fc(line1, 0);
    ((T4F6850Text*)array_900[index])->M_4BBA80(color, shadow);
}

MATCH_FUNC(0x4FA9E0)
void C_vt6256F8::M_4FA9E0(int index, int flag)
{
    if (flag == 1 && field_bb8 != 0) {
        array_980[index]->SetState_F4(field_bb8 - 1);
    } else {
        int v = g_6645c4->GetIndexed9C0_421A00(index);
        if (v >= 0x32)
            v -= 0x32;
        array_980[index]->SetState_F4(v - 1);
    }
    int id = array_980[index]->Get_4AF9F0();
    char* line1;
    char* line2;
    array_980[index]->GetText_4AFA20((short)id, &line1, &line2);
    ((T4F6850Text*)array_920[index])->SetText_fc(line1, 0);
}

MATCH_FUNC(0x4FAA80)
void C_vt6256F8::M_4FAA80(int index, int flag)
{
    if (array_9c0[index]->field_108 != 2) {
        int r;
        if (flag == 1 && field_bac != 0)
            r = array_9c0[index]->M_4B2A10(field_bac);
        else {
            int v = g_6645c4->GetId_5BAF90(index);
            if (v >= 0x32)
                v -= 0x32;
            r = array_9c0[index]->M_4B2A10(v);
        }
        array_9c0[index]->M_4B2810(r);
    }
    array_880[index]->SetText_fc((char*)array_9c0[index]->M_4B2A50(), 0);
}
