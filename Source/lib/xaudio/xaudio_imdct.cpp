// xaudio_imdct — XAudio's Layer III IMDCTs (dct36, dct12) and the
// polyphase DCT-32 (mpg123 dct64 family). Prebuilt third-party lib built with
// VC5 (see xaudio.cpp); match.py compiles this directory with refs/vc5.
//
// These three bodies are compiler output (MSVC-style frames, dead argument
// slots reused as spill slots, pops scheduled into the x87 code), not
// hand-written asm, but VC5 does not reproduce their x87 schedule (docs/
// matching.md "XAudio x87 kernels"). The bodies below were generated from the
// original by Scripts/x87_to_c.py (one statement per store, stack spills as
// t<slot>_<version> temps; configs in the function comments) and are
// semantically exact; they are WIPs kept for the record and for a native build.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XiHybrid {
    float a[32][18];              // +0x0000 dequantised input per subband
    float b[18][32];              // +0x0900 output (time x subband)
    float c[32][18];              // +0x1200 overlap for the next granule
};
struct XiSynth {                  // polyphase synthesis state (XaSynth in xaudio.cpp)
    int f0;                       // +0x00 V buffer 0
    int f4;                       // +0x04 V buffer 1
    int f8;                       // +0x08 current V buffer
    float* in_c;                  // +0x0C 32 subband samples
    float* b_10;                  // +0x10
    int shift_14;                 // +0x14
    int bo_18;                    // +0x18 ring offset
};
extern float* g_637cc8[4];        // IMDCT windows per block type (even subbands)
extern float* g_637cd8[4];        // the same with odd-sample signs flipped

// 0x5F0E20 — 36-point IMDCT of one long block (mpg123 dct36 shape: in-place
// pre-adds, 9-point halves, window and overlap-add).
// Generated: ARGS h, sb, type; win selected at 0x5F1381 (odd subbands use
// g_637cd8). WIP: source shape is the generated one; VC5 schedules the x87
// code differently (study: docs/matching.md "XAudio x87 kernels").
WIP_FUNC(0x5F0E20)
void __cdecl XaDct36_5F0E20(XiHybrid* h, int sb, int type)
{
    float* in = h->a[sb];
    float* ov = h->c[sb];
    float* out = &h->b[0][sb];
    float* win = (sb & 1) ? g_637cd8[type] : g_637cc8[type];
    float tm38_1, t4_1, t8_1, tm3c_1, tm40_1, tm30_1, tm44_1, t4_2,
        t8_2, tm2c_1, tm44_2, tm18_1, tm3c_2, t8_3, tm34_1, tm40_2,
        tm28_1, tm4_1, t4_3, t8_4, t4_4, tm1c_1, tm44_3, tm40_3,
        tm14_1, tm24_1, tmc_1, tm20_1, tm10_1, t8_5, tm3c_3, tm44_4,
        tm2c_2, tm40_4, t4_5, tm38_2, t8_6, tm30_2, tm34_2, tm44_5,
        t8_7, tm40_5, t4_6, tm3c_4, t4_7, tm8_1, t8_8, tm40_6,
        tm34_3, tm3c_5, t8_9, tm44_6, tm40_7, tm2c_3, tm30_3, tc_1,
        t4_8, tc_2, t8_10, t4_9, tc_3, t8_11, tc_4, t8_12,
        tc_5, tc_6, t8_13, t4_10;
    in[17] = (in[16] + in[17]);
    in[16] = (in[15] + in[16]);
    in[15] = (in[14] + in[15]);
    in[14] = (in[13] + in[14]);
    in[13] = (in[12] + in[13]);
    in[12] = (in[11] + in[12]);
    in[11] = (in[10] + in[11]);
    in[10] = (in[9] + in[10]);
    in[9] = (in[8] + in[9]);
    in[8] = (in[7] + in[8]);
    in[7] = (in[6] + in[7]);
    in[6] = (in[5] + in[6]);
    in[5] = (in[4] + in[5]);
    in[4] = (in[3] + in[4]);
    tm38_1 = (in[0] + in[1]);
    in[3] = (in[2] + in[3]);
    in[2] = (in[2] + in[1]);
    in[1] = tm38_1;
    in[17] = (in[15] + in[17]);
    in[15] = (in[13] + in[15]);
    t4_1 = (in[12] * 0.5f);
    in[13] = (in[11] + in[13]);
    in[11] = (in[9] + in[11]);
    in[9] = (in[7] + in[9]);
    in[7] = (in[5] + in[7]);
    in[5] = (in[3] + in[5]);
    in[3] = (tm38_1 + in[3]);
    t8_1 = (((in[8] + in[16]) - in[4]) * 0.5f);
    tm3c_1 = (in[0] + t4_1);
    tm40_1 = ((in[0] - t4_1) - t4_1);
    tm30_1 = (tm40_1 - t8_1);
    tm44_1 = ((in[4] + in[8]) * 0.9396926f);
    t4_2 = ((in[8] - in[16]) * -0.17364818f);
    t8_2 = ((in[4] + in[16]) * -0.76604444f);
    tm2c_1 = ((tm3c_1 - tm44_1) - t8_2);
    tm44_2 = ((tm3c_1 + t4_2) + tm44_1);
    tm18_1 = (tm40_1 - (t8_1 * -2.0f));
    tm3c_2 = ((t8_2 - t4_2) + tm3c_1);
    t8_3 = ((in[2] + in[10]) * 0.9848077f);
    tm34_1 = (in[6] * 0.8660254f);
    tm40_2 = ((in[10] - in[14]) * -0.34202015f);
    tm28_1 = (((tm34_1 + tm40_2) + t8_3) + tm44_2);
    tm4_1 = (tm44_2 - ((tm34_1 + tm40_2) + t8_3));
    t4_3 = ((in[2] + in[14]) * -0.64278764f);
    t8_4 = ((t4_3 - tm34_1) + t8_3);
    t4_4 = (in[13] * 0.5f);
    tm1c_1 = (tm3c_2 + t8_4);
    tm44_3 = (((in[10] + in[14]) - in[2]) * 0.8660254f);
    tm40_3 = (tm40_2 - (tm34_1 + t4_3));
    tm14_1 = (tm3c_2 - t8_4);
    tm24_1 = (tm30_1 - tm44_3);
    tmc_1 = (tm30_1 + tm44_3);
    tm20_1 = (tm2c_1 + tm40_3);
    tm10_1 = (tm2c_1 - tm40_3);
    t8_5 = (((in[9] + in[17]) - in[5]) * 0.5f);
    tm3c_3 = (tm38_1 + t4_4);
    tm44_4 = ((tm38_1 - t4_4) - t4_4);
    tm2c_2 = (tm44_4 - t8_5);
    tm40_4 = ((in[5] + in[9]) * 0.9396926f);
    t4_5 = ((in[9] - in[17]) * -0.17364818f);
    tm38_2 = ((tm44_4 - (t8_5 * -2.0f)) * 0.70710677f);
    t8_6 = ((in[5] + in[17]) * -0.76604444f);
    tm30_2 = ((tm3c_3 - tm40_4) - t8_6);
    tm34_2 = (in[7] * 0.8660254f);
    tm44_5 = ((in[11] - in[15]) * -0.34202015f);
    t8_7 = ((in[3] + in[11]) * 0.9848077f);
    tm40_5 = ((tm3c_3 + t4_5) + tm40_4);
    t4_6 = ((tm34_2 + tm44_5) + t8_7);
    tm3c_4 = ((t8_6 - t4_5) + tm3c_3);
    t4_7 = ((t4_6 + tm40_5) * 0.5019099f);
    tm8_1 = ((tm40_5 - t4_6) * 5.7368565f);
    t8_8 = ((((in[3] + in[15]) * -0.64278764f) - tm34_2) + t8_7);
    tm40_6 = (((in[11] + in[15]) - in[3]) * 0.8660254f);
    tm34_3 = ((tm3c_4 + t8_8) * 0.61038727f);
    tm3c_5 = ((tm3c_4 - t8_8) * 0.8717234f);
    t8_9 = ((tm2c_2 - tm40_6) * 0.5176381f);
    tm44_6 = (tm44_5 - (tm34_2 + ((in[3] + in[15]) * -0.64278764f)));
    tm40_7 = ((tm2c_2 + tm40_6) * 1.9318516f);
    tm2c_3 = ((tm30_2 + tm44_6) * 0.55168897f);
    tm30_3 = ((tm30_2 - tm44_6) * 1.1831008f);
    tc_1 = (tm28_1 - t4_7);
    t4_8 = (t4_7 + tm28_1);
    out[256] = ((win[8] * tc_1) + ov[8]);
    out[288] = ((win[9] * tc_1) + ov[9]);
    tc_2 = (t8_9 + tm24_1);
    ov[8] = (win[26] * t4_8);
    t8_10 = (tm20_1 - tm2c_3);
    ov[9] = (win[27] * t4_8);
    t4_9 = (tm2c_3 + tm20_1);
    out[224] = ((win[7] * (tm24_1 - t8_9)) + ov[7]);
    out[320] = ((win[10] * (tm24_1 - t8_9)) + ov[10]);
    ov[7] = (win[25] * tc_2);
    ov[10] = (win[28] * tc_2);
    out[192] = ((win[6] * t8_10) + ov[6]);
    out[352] = ((win[11] * t8_10) + ov[11]);
    ov[6] = (win[24] * t4_9);
    tc_3 = (tm1c_1 - tm34_3);
    ov[11] = (win[29] * t4_9);
    t8_11 = (tm34_3 + tm1c_1);
    out[160] = ((win[5] * tc_3) + ov[5]);
    out[384] = ((win[12] * tc_3) + ov[12]);
    tc_4 = (tm38_2 + tm18_1);
    ov[5] = (win[23] * t8_11);
    t8_12 = (tm14_1 - tm3c_5);
    ov[12] = (win[30] * t8_11);
    out[128] = ((win[4] * (tm18_1 - tm38_2)) + ov[4]);
    out[416] = ((win[13] * (tm18_1 - tm38_2)) + ov[13]);
    ov[4] = (win[22] * tc_4);
    ov[13] = (win[31] * tc_4);
    out[96] = ((win[3] * t8_12) + ov[3]);
    out[448] = ((win[14] * t8_12) + ov[14]);
    ov[3] = (win[21] * (tm3c_5 + tm14_1));
    tc_5 = (tm10_1 - tm30_3);
    ov[14] = (win[32] * (tm3c_5 + tm14_1));
    out[64] = ((win[2] * tc_5) + ov[2]);
    tc_6 = (tmc_1 - tm40_7);
    out[480] = ((win[15] * tc_5) + ov[15]);
    t8_13 = (tm40_7 + tmc_1);
    t4_10 = (tm4_1 - tm8_1);
    ov[2] = (win[20] * (tm30_3 + tm10_1));
    ov[15] = (win[33] * (tm30_3 + tm10_1));
    out[32] = ((win[1] * tc_6) + ov[1]);
    out[512] = ((win[16] * tc_6) + ov[16]);
    ov[1] = (win[19] * t8_13);
    ov[16] = (win[34] * t8_13);
    out[0] = ((win[0] * t4_10) + ov[0]);
    out[544] = ((win[17] * t4_10) + ov[17]);
    ov[0] = (win[18] * (tm8_1 + tm4_1));
    ov[17] = (win[35] * (tm8_1 + tm4_1));
}

// 0x5F16A0 — the three 6-point IMDCTs of a short block (mpg123 dct12 shape),
// windowed and overlap-added; ov[12..17] cleared.
// Generated: ARGS h, sb; win = short-block window (block type 2).
WIP_FUNC(0x5F16A0)
void __cdecl XaDct12_5F16A0(XiHybrid* h, int sb)
{
    float* in = h->a[sb];
    float* ov = h->c[sb];
    float* out = &h->b[0][sb];
    float* win = (sb & 1) ? g_637cd8[2] : g_637cc8[2];
    float t4_1, tm1c_1, tm18_1, tm20_1, t8_1, tm24_1, t4_2, tm20_2,
        tm18_2, t8_2, tm18_3, t8_3, tm24_2, tm20_3, tm1c_2, t4_3,
        tm1c_3, t8_4, t4_4, t8_5, tm24_3, tm18_4, tm20_4, tm1c_4,
        tm14_1, tm18_5, t8_6, t4_5, t8_7, t4_6, tm20_5, tm18_6,
        tm24_4, tm24_5, t4_7, tm1c_5, t4_8, t8_8, tm18_7, tm20_6,
        tm1c_6, tmc_1, tm18_8, t8_9, t4_9, t8_10, t4_10, tm20_7,
        tm18_9, tm24_6, tm1c_7, tm24_7, t4_11;
    out[0] = ov[0];
    out[32] = ov[1];
    out[64] = ov[2];
    out[96] = ov[3];
    out[128] = ov[4];
    out[160] = ov[5];
    t4_1 = (in[9] + in[6]);
    tm1c_1 = (in[12] + in[9]);
    tm18_1 = (((in[3] + in[0]) - ((in[15] + in[12]) + t4_1)) * 0.70710677f);
    tm20_1 = (in[0] - tm1c_1);
    t8_1 = (tm18_1 + tm20_1);
    out[512] = ((win[10] * t8_1) + ov[16]);
    tm24_1 = ((in[6] + in[3]) * 0.8660254f);
    t4_2 = ((t4_1 + (in[3] + in[0])) * 0.8660254f);
    tm20_2 = (tm20_1 - tm18_1);
    out[416] = ((win[7] * t8_1) + ov[13]);
    tm18_2 = ((((in[15] + in[12]) + t4_1) * 0.5f) + (in[3] + in[0]));
    t8_2 = ((tm1c_1 * 0.5f) + in[0]);
    out[224] = ((win[1] * tm20_2) + ov[7]);
    tm18_3 = ((tm18_2 - t4_2) * 1.9318516f);
    t8_3 = (t8_2 - tm24_1);
    out[320] = ((win[4] * tm20_2) + ov[10]);
    tm24_2 = (tm18_3 + t8_3);
    out[544] = ((win[11] * tm24_2) + ov[17]);
    tm20_3 = ((t4_2 + tm18_2) * 0.5176381f);
    tm1c_2 = (tm24_1 + t8_2);
    out[384] = ((win[6] * tm24_2) + ov[12]);
    t4_3 = (tm20_3 + tm1c_2);
    tm1c_3 = (tm1c_2 - tm20_3);
    t8_4 = (t8_3 - tm18_3);
    out[448] = ((win[8] * t4_3) + ov[14]);
    out[480] = ((win[9] * t4_3) + ov[15]);
    out[192] = ((win[0] * t8_4) + ov[6]);
    out[352] = ((win[5] * t8_4) + ov[11]);
    out[256] = ((win[2] * tm1c_3) + ov[8]);
    out[288] = ((win[3] * tm1c_3) + ov[9]);
    t4_4 = in[1];
    t8_5 = (in[4] + in[1]);
    tm24_3 = (in[13] + in[10]);
    tm18_4 = (t4_4 - tm24_3);
    tm20_4 = ((in[7] + in[4]) * 0.8660254f);
    tm1c_4 = (((in[10] + in[7]) + t8_5) * 0.8660254f);
    tm14_1 = ((t8_5 - ((in[16] + in[13]) + (in[10] + in[7]))) * 0.70710677f);
    ov[4] = (win[10] * (tm14_1 + tm18_4));
    ov[1] = (win[7] * (tm14_1 + tm18_4));
    tm18_5 = (tm18_4 - tm14_1);
    t8_6 = ((((in[16] + in[13]) + (in[10] + in[7])) * 0.5f) + t8_5);
    out[416] = ((win[1] * tm18_5) + out[416]);
    t4_5 = ((tm24_3 * 0.5f) + t4_4);
    t8_7 = ((t8_6 - tm1c_4) * 1.9318516f);
    t4_6 = (t4_5 - tm20_4);
    out[512] = ((win[4] * tm18_5) + out[512]);
    tm20_5 = (t8_7 + t4_6);
    ov[5] = (win[11] * tm20_5);
    tm18_6 = ((tm1c_4 + t8_6) * 0.5176381f);
    tm24_4 = (tm20_4 + t4_5);
    ov[0] = (win[6] * tm20_5);
    tm24_5 = (tm24_4 - tm18_6);
    t4_7 = (t4_6 - t8_7);
    ov[2] = (win[8] * (tm18_6 + tm24_4));
    ov[3] = (win[9] * (tm18_6 + tm24_4));
    out[384] = ((win[0] * t4_7) + out[384]);
    out[544] = ((win[5] * t4_7) + out[544]);
    out[448] = ((win[2] * tm24_5) + out[448]);
    out[480] = ((win[3] * tm24_5) + out[480]);
    ov[17] = 0;
    ov[16] = 0;
    ov[15] = 0;
    ov[14] = 0;
    ov[13] = 0;
    ov[12] = 0;
    tm1c_5 = (in[11] + in[8]);
    t4_8 = in[2];
    t8_8 = (((in[5] + in[2]) - ((in[17] + in[14]) + tm1c_5)) * 0.70710677f);
    tm18_7 = (t4_8 - (in[14] + in[11]));
    tm20_6 = ((in[8] + in[5]) * 0.8660254f);
    tm1c_6 = ((tm1c_5 + (in[5] + in[2])) * 0.8660254f);
    tmc_1 = (t8_8 + tm18_7);
    ov[10] = (win[10] * tmc_1);
    ov[7] = (win[7] * tmc_1);
    tm18_8 = (tm18_7 - t8_8);
    t8_9 = ((((in[17] + in[14]) + tm1c_5) * 0.5f) + (in[5] + in[2]));
    ov[1] = ((win[1] * tm18_8) + ov[1]);
    t4_9 = (((in[14] + in[11]) * 0.5f) + t4_8);
    t8_10 = ((t8_9 - tm1c_6) * 1.9318516f);
    t4_10 = (t4_9 - tm20_6);
    ov[4] = ((win[4] * tm18_8) + ov[4]);
    tm20_7 = (t8_10 + t4_10);
    ov[11] = (win[11] * tm20_7);
    tm18_9 = ((tm1c_6 + t8_9) * 0.5176381f);
    tm24_6 = (tm20_6 + t4_9);
    ov[6] = (win[6] * tm20_7);
    tm1c_7 = (tm18_9 + tm24_6);
    tm24_7 = (tm24_6 - tm18_9);
    t4_11 = (t4_10 - t8_10);
    ov[8] = (win[8] * tm1c_7);
    ov[9] = (win[9] * tm1c_7);
    ov[0] = ((win[0] * t4_11) + ov[0]);
    ov[5] = ((win[5] * t4_11) + ov[5]);
    ov[2] = ((win[2] * tm24_7) + ov[2]);
    ov[3] = ((win[3] * tm24_7) + ov[3]);
}

// 0x5F1F20 — DCT-32 of the subband samples into the two V buffers at the
// ring offset (mpg123 dct64 shape; cos64 constants inlined).
// Generated: out0 = current buffer + bo, out1 = the other buffer + bo.
WIP_FUNC(0x5F1F20)
void __cdecl XaDct64_5F1F20(XiSynth* s)
{
    float* out0 = (float*)s->f8 + s->bo_18;
    float* out1 = (float*)(s->f8 == s->f0 ? s->f4 : s->f0) + s->bo_18;
    float* in = s->in_c;
    float tm68_1, tm4c_1, tm58_1, tm54_1, tm6c_1, tm5c_1, tm78_1, tmc_1,
        tm64_1, tm10_1, tm70_1, tm74_1, tm7c_1, tm60_1, tm50_1, tm14_1,
        tm18_1, tm48_1, tm44_1, tm3c_1, tm40_1, tm34_1, tm38_1, tm1c_1,
        tm20_1, tm28_1, tm2c_1, tm30_1, tm8_1, tm4_1, tm50_2, tm68_2,
        tm24_1, tm4c_2, tm58_2, tm54_2, tm6c_2, tm5c_2, tm78_2, tm64_2,
        tm10_2, tm70_2, tm74_2, tm7c_2, tm60_2, tm50_3, tm14_2, tm18_2,
        tm48_2, tm44_2, tm3c_2, tm40_2, tm34_2, tm38_2, tm1c_2, tm20_2,
        tm28_2, tm64_3, tm2c_2, tm30_2, tm70_3, tm74_3, tm50_4, tm58_3,
        tm6c_3, tm78_3, tm7c_3, tm4c_3, tm4c_4, tm4c_5, tm4c_6, tm68_3,
        tm24_2, tm4c_7, tm54_3, tm6c_4, tm5c_3, tm78_4, tmc_2, tm64_4,
        tm10_3, tm70_4, tm74_4, tm7c_4, tm60_3, tm14_3, tm18_3, tm48_3,
        tm44_3, tm3c_3, tm40_3, tm34_3, tm38_3, tm1c_3, tm20_3, tm28_3,
        tm2c_3, tm30_3, tm8_2, tm4_2, tm50_5, tm68_4, tm24_3, tm4c_8,
        tm58_4, tm54_4, tm6c_5, tm5c_4, tm78_5, tmc_3, tm64_5, tm70_5,
        tm74_5, tm7c_5, tm60_4, tm50_6, tm14_4, tm18_4, tm48_4, tm44_4,
        tm3c_4, tm40_4, tm34_4, tm38_4, tm1c_4, tm20_4, tm28_4, tm2c_4,
        tm30_4, tm8_3, tm4_3, tm50_7, tm24_4, tm4c_9, tm58_5, tm54_5,
        tm6c_6, tm5c_5, tm78_6, tm64_6, tm70_6, tm74_6, tm50_8, tm7c_6,
        tm68_5, tm60_5, tm4_4, tm68_6, tm68_7, tm68_8, tm4_5, tm8_4,
        tm68_9, tm68_10;
    tm68_1 = (in[31] + in[0]);
    tm4c_1 = (in[2] + in[29]);
    tm58_1 = (in[3] + in[28]);
    tm54_1 = (in[4] + in[27]);
    tm6c_1 = (in[5] + in[26]);
    tm5c_1 = (in[6] + in[25]);
    tm78_1 = (in[7] + in[24]);
    tmc_1 = (in[8] + in[23]);
    tm64_1 = (in[9] + in[22]);
    tm10_1 = (in[10] + in[21]);
    tm70_1 = (in[11] + in[20]);
    tm74_1 = (in[12] + in[19]);
    tm7c_1 = (in[13] + in[18]);
    tm60_1 = (in[14] + in[17]);
    tm50_1 = (in[15] + in[16]);
    tm14_1 = (tm50_1 + tm68_1);
    tm18_1 = (tm60_1 + (in[1] + in[30]));
    tm48_1 = (tm7c_1 + tm4c_1);
    tm44_1 = (tm74_1 + tm58_1);
    tm3c_1 = (tm70_1 + tm54_1);
    tm40_1 = (tm10_1 + tm6c_1);
    tm34_1 = (tm64_1 + tm5c_1);
    tm38_1 = (tmc_1 + tm78_1);
    tm1c_1 = ((tm68_1 - tm50_1) * 0.5024193f);
    tm20_1 = (((in[1] + in[30]) - tm60_1) * 0.5224986f);
    tm28_1 = ((tm4c_1 - tm7c_1) * 0.56694406f);
    tm2c_1 = ((tm58_1 - tm74_1) * 0.6468218f);
    tm30_1 = ((tm54_1 - tm70_1) * 0.7881546f);
    tm8_1 = ((tm6c_1 - tm10_1) * 1.0606776f);
    tm4_1 = ((tm5c_1 - tm64_1) * 1.7224472f);
    tm50_2 = ((tm78_1 - tmc_1) * 5.1011486f);
    tm68_2 = (tm38_1 + tm14_1);
    tm24_1 = (tm34_1 + tm18_1);
    tm4c_2 = (tm40_1 + tm48_1);
    tm58_2 = (tm3c_1 + tm44_1);
    tm54_2 = ((tm14_1 - tm38_1) * 0.5097956f);
    tm6c_2 = ((tm18_1 - tm34_1) * 0.6013449f);
    tm5c_2 = ((tm48_1 - tm40_1) * 0.8999762f);
    tm78_2 = ((tm44_1 - tm3c_1) * 2.5629156f);
    tm64_2 = (tm4_1 + tm20_1);
    tm10_2 = (tm8_1 + tm28_1);
    tm70_2 = (tm30_1 + tm2c_1);
    tm74_2 = ((tm1c_1 - tm50_2) * 0.5097956f);
    tm7c_2 = ((tm20_1 - tm4_1) * 0.6013449f);
    tm60_2 = ((tm28_1 - tm8_1) * 0.8999762f);
    tm50_3 = ((tm2c_1 - tm30_1) * 2.5629156f);
    tm14_2 = (tm58_2 + tm68_2);
    tm18_2 = (tm4c_2 + tm24_1);
    tm48_2 = ((tm68_2 - tm58_2) * 0.5411961f);
    tm44_2 = ((tm24_1 - tm4c_2) * 1.306563f);
    tm3c_2 = (tm78_2 + tm54_2);
    tm40_2 = (tm5c_2 + tm6c_2);
    tm34_2 = ((tm54_2 - tm78_2) * 0.5411961f);
    tm38_2 = ((tm6c_2 - tm5c_2) * 1.306563f);
    tm1c_2 = (tm70_2 + (tm50_2 + tm1c_1));
    tm20_2 = (tm10_2 + tm64_2);
    tm28_2 = (((tm50_2 + tm1c_1) - tm70_2) * 0.5411961f);
    tm64_3 = ((tm1c_2 - tm20_2) * 0.70710677f);
    tm2c_2 = ((tm64_2 - tm10_2) * 1.306563f);
    tm30_2 = (tm50_3 + tm74_2);
    tm70_3 = ((tm28_2 - tm2c_2) * 0.70710677f);
    tm74_3 = ((tm60_2 + tm7c_2) + tm30_2);
    tm50_4 = ((tm7c_2 - tm60_2) * 1.306563f);
    tm58_3 = ((tm48_2 - tm44_2) * 0.70710677f);
    tm6c_3 = ((tm3c_2 - tm40_2) * 0.70710677f);
    tm78_3 = ((tm34_2 - tm38_2) * 0.70710677f);
    tm7c_3 = ((tm30_2 - (tm60_2 + tm7c_2)) * 0.70710677f);
    tm4c_3 = ((tm38_2 + tm34_2) + tm78_3);
    tm4c_4 = (((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f) + tm70_3);
    out1[64] = -(tm4c_3 + tm6c_3);
    out1[192] = -((tm40_2 + tm3c_2) + tm4c_3);
    out0[160] = tm4c_4;
    tm4c_5 = ((tm50_4 + ((tm74_2 - tm50_3) * 0.5411961f)) + ((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f));
    out0[96] = (tm4c_4 + tm7c_3);
    tm4c_6 = (((tm2c_2 + tm28_2) + tm4c_5) + tm70_3);
    out1[224] = -(((tm20_2 + tm1c_2) + tm4c_5) + tm74_3);
    out1[32] = -((tm4c_5 + tm7c_3) + tm64_3);
    out1[96] = -(tm4c_6 + tm7c_3);
    out1[160] = -(tm4c_6 + tm74_3);
    out0[32] = ((((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f) + tm7c_3) + tm64_3);
    out0[64] = (tm78_3 + tm6c_3);
    out1[256] = -(tm18_2 + tm14_2);
    out0[0] = ((tm14_2 - tm18_2) * 0.70710677f);
    out0[128] = tm58_3;
    out0[192] = tm78_3;
    out0[224] = ((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f);
    out1[128] = -((tm44_2 + tm48_2) + tm58_3);
    tm68_3 = ((in[0] - in[31]) * 0.500603f);
    tm24_2 = ((in[1] - in[30]) * 0.50547093f);
    tm4c_7 = ((in[2] - in[29]) * 0.5154473f);
    tm54_3 = ((in[4] - in[27]) * 0.5531039f);
    tm6c_4 = ((in[5] - in[26]) * 0.582935f);
    tm5c_3 = ((in[6] - in[25]) * 0.6225041f);
    tm78_4 = ((in[7] - in[24]) * 0.6748083f);
    tmc_2 = ((in[8] - in[23]) * 0.7445363f);
    tm64_4 = ((in[9] - in[22]) * 0.8393496f);
    tm10_3 = ((in[10] - in[21]) * 0.9725682f);
    tm70_4 = ((in[11] - in[20]) * 1.1694399f);
    tm74_4 = ((in[12] - in[19]) * 1.4841646f);
    tm7c_4 = ((in[13] - in[18]) * 2.057781f);
    tm60_3 = ((in[14] - in[17]) * 3.4076085f);
    tm14_3 = (((in[15] - in[16]) * 10.190008f) + tm68_3);
    tm18_3 = (tm60_3 + tm24_2);
    tm48_3 = (tm7c_4 + tm4c_7);
    tm44_3 = (tm74_4 + ((in[3] - in[28]) * 0.5310426f));
    tm3c_3 = (tm70_4 + tm54_3);
    tm40_3 = (tm10_3 + tm6c_4);
    tm34_3 = (tm64_4 + tm5c_3);
    tm38_3 = (tmc_2 + tm78_4);
    tm1c_3 = ((tm68_3 - ((in[15] - in[16]) * 10.190008f)) * 0.5024193f);
    tm20_3 = ((tm24_2 - tm60_3) * 0.5224986f);
    tm28_3 = ((tm4c_7 - tm7c_4) * 0.56694406f);
    tm2c_3 = ((((in[3] - in[28]) * 0.5310426f) - tm74_4) * 0.6468218f);
    tm30_3 = ((tm54_3 - tm70_4) * 0.7881546f);
    tm8_2 = ((tm6c_4 - tm10_3) * 1.0606776f);
    tm4_2 = ((tm5c_3 - tm64_4) * 1.7224472f);
    tm50_5 = ((tm78_4 - tmc_2) * 5.1011486f);
    tm68_4 = (tm38_3 + tm14_3);
    tm24_3 = (tm34_3 + tm18_3);
    tm4c_8 = (tm40_3 + tm48_3);
    tm58_4 = (tm3c_3 + tm44_3);
    tm54_4 = ((tm14_3 - tm38_3) * 0.5097956f);
    tm6c_5 = ((tm18_3 - tm34_3) * 0.6013449f);
    tm5c_4 = ((tm48_3 - tm40_3) * 0.8999762f);
    tm78_5 = ((tm44_3 - tm3c_3) * 2.5629156f);
    tmc_3 = (tm50_5 + tm1c_3);
    tm64_5 = (tm4_2 + tm20_3);
    tm70_5 = (tm30_3 + tm2c_3);
    tm74_5 = ((tm1c_3 - tm50_5) * 0.5097956f);
    tm7c_5 = ((tm20_3 - tm4_2) * 0.6013449f);
    tm60_4 = ((tm28_3 - tm8_2) * 0.8999762f);
    tm50_6 = ((tm2c_3 - tm30_3) * 2.5629156f);
    tm14_4 = (tm58_4 + tm68_4);
    tm18_4 = (tm4c_8 + tm24_3);
    tm48_4 = ((tm68_4 - tm58_4) * 0.5411961f);
    tm44_4 = ((tm24_3 - tm4c_8) * 1.306563f);
    tm3c_4 = (tm78_5 + tm54_4);
    tm40_4 = (tm5c_4 + tm6c_5);
    tm34_4 = ((tm54_4 - tm78_5) * 0.5411961f);
    tm38_4 = ((tm6c_5 - tm5c_4) * 1.306563f);
    tm1c_4 = (tm70_5 + tmc_3);
    tm20_4 = ((tm8_2 + tm28_3) + tm64_5);
    tm28_4 = ((tmc_3 - tm70_5) * 0.5411961f);
    tm2c_4 = ((tm64_5 - (tm8_2 + tm28_3)) * 1.306563f);
    tm30_4 = (tm50_6 + tm74_5);
    tm8_3 = (tm60_4 + tm7c_5);
    tm4_3 = ((tm74_5 - tm50_6) * 0.5411961f);
    tm50_7 = ((tm7c_5 - tm60_4) * 1.306563f);
    tm24_4 = ((tm14_4 - tm18_4) * 0.70710677f);
    tm4c_9 = (tm44_4 + tm48_4);
    tm58_5 = ((tm48_4 - tm44_4) * 0.70710677f);
    tm54_5 = (tm40_4 + tm3c_4);
    tm6c_6 = ((tm3c_4 - tm40_4) * 0.70710677f);
    tm5c_5 = (tm38_4 + tm34_4);
    tm78_6 = ((tm34_4 - tm38_4) * 0.70710677f);
    tm64_6 = ((tm1c_4 - tm20_4) * 0.70710677f);
    tm70_6 = ((tm28_4 - tm2c_4) * 0.70710677f);
    tm74_6 = (tm8_3 + tm30_4);
    tm50_8 = ((tm4_3 - tm50_7) * 0.70710677f);
    tm7c_6 = ((tm30_4 - tm8_3) * 0.70710677f);
    tm68_5 = (tm50_8 + tm7c_6);
    tm60_5 = (tm50_7 + tm4_3);
    tm4_4 = (tm68_5 + tm64_6);
    tm68_6 = (tm68_5 + tm64_6);
    tm68_7 = ((tm68_6 + tm78_6) + tm6c_6);
    tm68_8 = (((((tm2c_4 + tm28_4) + (tm50_8 + tm60_5)) + tm7c_6) + tm74_6) + tm70_6);
    out0[16] = (tm4_4 + tm24_4);
    out0[80] = (((tm68_5 + tm70_6) + tm78_6) + tm6c_6);
    tm4_5 = ((tm68_8 + tm78_6) + tm5c_5);
    tm8_4 = ((tm68_8 + tm58_5) + tm4c_9);
    out1[16] = -((tm68_6 + tm60_5) + tm24_4);
    out0[48] = tm68_7;
    out1[48] = -((tm68_7 + tm60_5) + tm5c_5);
    out1[112] = -(tm8_4 - tm74_6);
    out1[176] = -((tm4_5 + tm54_5) - tm7c_6);
    tm68_9 = (tm50_8 + tm70_6);
    out1[80] = -((tm4_5 + tm6c_6) - tm74_6);
    out1[144] = -(tm8_4 - tm7c_6);
    tm68_10 = (tm68_9 + tm58_5);
    out1[240] = -((tm18_4 + tm14_4) + (((tm50_8 + tm60_5) + (tm20_4 + tm1c_4)) + tm74_6));
    out1[208] = -((((((tm50_8 + tm60_5) + (tm20_4 + tm1c_4)) + tm74_6) + tm78_6) + tm5c_5) + tm54_5);
    out0[176] = (tm68_9 + tm78_6);
    out0[144] = tm68_10;
    out0[112] = (tm68_10 + tm7c_6);
    out0[256] = 0;
    out0[208] = (tm50_8 + tm78_6);
    out0[240] = tm50_8;
    out1[0] = -out0[0];
}
#endif
