#include "C_vt6256F8.hpp"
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
class T4F6850Q { public: int Latency_438910(int player); };
class T4F6850Game {
public:
    char pad_00[0x15f8];
    T4F6850Q* field_15f8;
    void M_433350();
    int M_42D470();
    int M_42D490();
    void M_428C20(int a, int b);
    int M_42F680();
};
class T4F6850Chk { public: int M_5217F0(int v); };
class T4F6850App {
public:
    char pad_00[0x90];
    T4F6850Chk* field_90;
    char pad_94[0x200 - 0x94];
    int field_200;
    void M_421EC0();
    int M_4217C0();
    int Get_5BAFF0(int index);
    int Get_5BAF90(int index);
    int Get_421A00(int index);
};
class T4F6850Btn { public: void M_4AF980(int v); };
extern T4F6850App* g_6645c4;
extern T4F6850Game* g_664520;
extern char g_662be0[];


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4f37c0 {
public:
    void Other_4f37c0();
};
class Sd4F3440 {
public:
    Sd4F3440* D_4F3440(int flags);
};
MATCH_FUNC(0x4F3440)
Sd4F3440* Sd4F3440::D_4F3440(int flags)
{
    ((Td4f37c0*)this)->Other_4f37c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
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
            g_6645c4->M_421EC0();
        if (g_6645c4->M_4217C0()) {
            g_664520->M_433350();
            if (field_d64 == 0) {
                field_d64 = now;
            } else if (now - field_d64 > 200) {
                field_d64 = now;
                for (int i = 0; i < 8; i++) {
                    char buf[20];
                    T4F6850Game* g = g_664520;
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

WIP_FUNC(0x4FA930)
void C_vt6256F8::M_4FA930(int index, int flag)
{
    int value = (flag == 1 && field_bb4 != 0)
        ? field_bb4
        : ((T4F6850App*)g_6645c4)->Get_5BAFF0(index);
    array_960[index]->M_4AF8F0(value);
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
        int v = ((T4F6850App*)g_6645c4)->Get_421A00(index);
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

WIP_FUNC(0x4FAA80)
void C_vt6256F8::M_4FAA80(int index, int flag)
{
    if (array_9c0[index]->field_108 != 2) {
        int v;
        if (flag == 1 && field_bac != 0)
            v = field_bac;
        else {
            v = ((T4F6850App*)g_6645c4)->Get_5BAF90(index);
            if (v >= 0x32)
                v -= 0x32;
        }
        int r = array_9c0[index]->M_4B2A10(v);
        array_9c0[index]->M_4B2810(r);
    }
    int text = array_9c0[index]->M_4B2A50();
    ((T4F6850Text*)array_880[index])->SetText_fc((char*)text, 0);
}
