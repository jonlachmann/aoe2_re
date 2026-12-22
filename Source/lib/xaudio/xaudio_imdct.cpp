// xaudio_imdct — XAudio's Layer III IMDCTs (dct36, dct12) and the
// polyphase DCT-32. Prebuilt third-party lib built with VC5 (see xaudio.cpp);
// match.py compiles this directory with refs/vc5.
//
// These three bodies are compiler output (MSVC-style frames, dead argument
// slots reused as spill slots, pops scheduled into the x87 code), not
// hand-written asm. dct36 and dct12 are written as mpg123's layer3.c
// (dct36 with NEW_DCT9 and the "#else" first half, dct12 with DCT12_PART1/2):
// the constant pool order of the original (0x62EC34..) is exactly the order
// in which that source first uses each literal, compiler-made constants (-2.0)
// included. DCT-32 is still generated from the original by Scripts/x87_to_c.py
// (one statement per store, stack spills as t<slot>_<version> temps); its
// constants (cos1_32.. cos1_4, then cos1_64..cos31_64) follow maplay's
// compute_new_v order. VC5 codegen of each body depends on the bodies above it
// in this TU (dct12 moved 485 -> 566 when dct36 changed), so measure the TU.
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
extern float* g_xa_imdct_windows_637cc8[4];        // IMDCT windows per block type (even subbands)
extern float* g_xa_imdct_windows_odd_637cd8[4];        // the same with odd-sample signs flipped

// mpg123 COS6_1/COS6_2 (cos(pi/6), cos(pi/3)); XAudio uses literals.
#define COS6_1 0.8660254f
#define COS6_2 0.5f

// 0x5F0E20 — 36-point IMDCT of one long block, windowed and overlap-added in
// place (mpg123 dct36, NEW_DCT9: in-place pre-adds, two 9-point halves into
// tmp0..17, then the 18 butterflies). Scalars rather than mpg123's tmp[18]
// (the original frame is 0x44). out1 and out2 are the same buffer here, so
// each butterfly reads the old overlap (ts stores) before writing the new one;
// tmp[v] +- tmp[17-v] repeated instead of a tmpval local, w picked after the
// halves (the original selects it at 0x5F1381).
// WIP: 873 instructions differ (1031 before), x87 scheduling: the original
// stores the first pre-adds strictly in order (in[17], in[16], ...), keeps
// in[0] on the stack from the start, and spills a different set of butterfly
// sums. Checked against the generated version on random inputs.
// WIP: 724 instructions differ (was 873; permute: compound expand t2+= and t4-= kept for gain, parens in[13]/in[7]/in[3] kept for gain, temps tmp20/tmp19 kept, tmp18 cleaned, comm swap in[8]+in[16] restored, decl reorder out1/w restored for further reduction 731->724; stripped TU). Left: register/scheduling differences.
// logic-check 2026-12-17: +0x8c field flag is false positive; original fld
// [ecx+0x8c] at 0x867 and ours identical instruction at 0x879, just past the
// original 2168-byte cutoff because the frame shifted 4 bytes.
// WIP: 682 instructions differ (was 724; permute: top pads pad5/pad3/pad6/pad4, tmp1/t4 reorder, ts/out1/w/out2 decl reorder, parens in3/in5/tmp20/in10, w paren kept for gain; cleaned inner pads pad1/pad2, restored compound in9 and w paren). Left: register/scheduling differences.
// 2026-12-22 wave 8 (682 -> 644): pads removed (banned; 683 without them); then a greedy pass of
// IEEE-exact rewrites (scratchpad/A8/tools/x87greedy2.py: operand commutes, no-op parens, compound <->
// plain assignment, swaps and short moves of independent statements; parens around products are
// never dropped) with DCT36_OUT spelled out per butterfly. Outputs checked bit-exact against the
// previous body on random inputs; same constant set. Left: VC5 x87 scheduling/spill slots.
WIP_FUNC(0x5F0E20)
void __cdecl XaDct36_5F0E20(XiHybrid* h, int sb, int type)
{
    float tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp8,
        tmp9, tmp10, tmp11, tmp12, tmp13, tmp14, tmp15, tmp16, tmp17;
    

    {
        float* in = h->a[sb];
        in[17] += in[16];
        in[16] += in[15];
        in[15] += in[14];
        in[14] += (in[13]);
        in[13] += in[12];
        in[12] += in[11];
        in[11] += in[10];
        in[10] += in[9];
        in[9] += in[8];
        in[8] += (in[7]);
        in[7] += in[6];
        in[6] += in[5];
        in[5] += in[4];
        in[4] += in[3];
        in[3] += (in[2]);
        in[2] += in[1];
        in[1] += in[0];
        in[17] += in[15];
        in[15] += in[13];
        in[13] += in[11];
        in[11] += in[9];
        in[9] += in[7];
        in[7] += in[5];
        in[5] += in[3];
        in[3] += in[1];
        {
            float t0, t1, t2, t3, t4, t5, t6, t7;
            float tmp20 = COS6_2 * (in[12]);
            t1 = tmp20;
            t2 = COS6_2 * (in[8] + in[16] - in[4]);
            float tmp19 = in[0] + t1;
            t4 = in[0] - t1 - t1;
            t5 = t4 - t2;
            t0 = 0.9396926f * (in[4] + in[8]);
            t1 = -0.17364818f * (in[8] - in[16]);
            t3 = tmp19;
            tmp4 = t4 + t2 + t2;
            t2 = -0.76604444f * ((in[4]) + in[16]);
            t6 = t3 - t0 - t2;
            t0 += t3 + t1;
            t3 += t2 - t1;
            t2 = 0.9848077f * (in[2] + in[10]);
            t4 = -0.34202015f * (in[10] - in[14]);
            t7 = COS6_1 * in[6];
            t1 = t2 + t4 + t7;
            tmp0 = t0 + t1;
            tmp8 = t0 - t1;
            t1 = -0.64278764f * (in[2] + in[14]);
            t2 += t1 - t7;
            tmp3 = t3 + t2;
            t0 = COS6_1 * (in[10] + in[14] - in[2]);
            tmp7 = t5 + t0;
            tmp1 = t5 - t0;
            t4 -= t1 + t7;
            tmp5 = t3 - t2;
            tmp2 = t6 + t4;
            tmp6 = t6 - t4;
        }
        {
            float t0, t1, t2, t3, t4, t5, t6, t7;
            t1 = COS6_2 * in[13];
            t2 = COS6_2 * (in[9] + in[17] - in[5]);
            t3 = in[1] + t1;
            t4 = in[1] - t1 - t1;
            t5 = t4 - t2;
            t0 = 0.9396926f * (in[5] + in[9]);
            t1 = -0.17364818f * (in[9] - in[17]);
            tmp13 = (t4 + t2 + t2) * 0.70710677f;
            t2 = -0.76604444f * (in[5] + in[17]);
            t6 = t3 - t0 - t2;
            t0 += t3 + t1;
            t3 += t2 - t1;
            t2 = 0.9848077f * (in[3] + in[11]);
            t4 = -0.34202015f * (in[11] - in[15]);
            t7 = COS6_1 * in[7];
            t1 = t2 + t4 + t7;
            tmp17 = (t0 + t1) * 0.5019099f;
            tmp9 = (t0 - t1) * 5.7368565f;
            t1 = -0.64278764f * (in[3] + in[15]);
            t2 = t2 + (t1 - t7);
            tmp14 = (t3 + t2) * 0.61038727f;
            t0 = COS6_1 * ((in[11] + in[15]) - in[3]);
            tmp12 = (t3 - t2) * 0.8717234f;
            t4 = t4 - (t1 + t7);
            tmp15 = (t6 + t4) * 0.55168897f;
            tmp16 = (t5 - t0) * 0.5176381f;
            tmp10 = (t5 + t0) * 1.9318516f;
            tmp11 = (t6 - t4) * 1.1831008f;
        }
    }
    {
        float* ts = &h->b[0][sb];
        float* out1 = h->c[sb];
        float* w = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[type] : g_xa_imdct_windows_637cc8[type];
        float* out2 = h->c[sb];
        ts[8 * 32] = out1[8] + (tmp0 - tmp17) * (w[8]);
        ts[9 * 32] = out1[9] + (tmp0 - tmp17) * w[9];
        out2[8] = (tmp0 + tmp17) * w[26];
        out2[9] = (tmp0 + tmp17) * w[27];
        ts[7 * 32] = out1[7] + (tmp1 - tmp16) * w[7];
        out2[7] = (tmp1 + tmp16) * w[25];
        ts[10 * 32] = out1[10] + (tmp1 - tmp16) * w[10];
        ts[12 * 32] = out1[12] + (tmp3 - tmp14) * w[12];
        out2[10] = (tmp1 + tmp16) * w[28];
        ts[6 * 32] = out1[6] + (tmp2 - tmp15) * w[6];
        ts[11 * 32] = out1[11] + (tmp2 - tmp15) * w[11];
        ts[5 * 32] = out1[5] + (tmp3 - tmp14) * w[5];
        out2[6] = (tmp2 + tmp15) * w[24];
        out2[11] = (tmp2 + tmp15) * w[29];
        out2[5] = (tmp3 + tmp14) * w[23];
        out2[12] = (tmp3 + tmp14) * w[30];
        ts[3 * 32] = out1[3] + (tmp5 - tmp12) * w[3];
        ts[4 * 32] = out1[4] + (tmp4 - tmp13) * w[4];
        ts[13 * 32] = out1[13] + (tmp4 - tmp13) * w[13];
        out2[4] = (tmp4 + tmp13) * w[22];
        out2[13] = (tmp4 + tmp13) * w[31];
        ts[14 * 32] = out1[14] + (tmp5 - tmp12) * w[14];
        out2[3] = (tmp5 + tmp12) * w[21];
        out2[14] = (tmp5 + tmp12) * w[32];
        ts[2 * 32] = out1[2] + (tmp6 - tmp11) * w[2];
        ts[15 * 32] = out1[15] + (tmp6 - tmp11) * w[15];
        out2[2] = (tmp6 + tmp11) * w[20];
        out2[15] = (tmp6 + tmp11) * w[33];
        ts[1 * 32] = out1[1] + (tmp7 - tmp10) * w[1];
        ts[16 * 32] = out1[16] + (tmp7 - tmp10) * w[16];
        out2[1] = (tmp7 + tmp10) * w[19];
        out2[16] = (tmp7 + tmp10) * w[34];
        ts[0 * 32] = out1[0] + (tmp8 - tmp9) * w[0];
        ts[17 * 32] = out1[17] + (tmp8 - tmp9) * w[17];
        out2[0] = (tmp8 + tmp9) * w[18];
        out2[17] = (tmp8 + tmp9) * w[35];
    }
}

// 0x5F16A0 — the three 6-point IMDCTs of a short block, windowed and
// overlap-added in place (mpg123 dct12: DCT12_PART1/2 on in0..in5, tmp0..2).
// in = h->a[sb] (stride 3 per window), out1 = h->c[sb] is both the previous
// overlap and the new one, ts = column sb of h->b. The pointers must come from
// the struct fields: VC5 then knows ts/out1 stores can't touch in[] and keeps
// in0 = in[0] on the FPU stack like the original. PART2's products are
// parenthesised (mpg123's REAL_MUL): `a += b * 0.5f` makes VC5 emit
// `a - b * -0.5f` (a -0.5 constant the original's pool doesn't have).
// WIP: 496 instructions differ, all x87 scheduling/spill-slot choices from the
// first tmp block on (the original loads wi[10] after tmp0, ours before).
// WIP: 441 instructions differ (was 496; permute: swapped ts[7]/ts[13] and ts[12]/ts[14] stores, compound expand out1[4]+=, parens around in2*wi[6] and wi[8] kept for gain; restored comm 12*32). Left: register/scheduling differences.
// 2026-12-22 wave 8 (441 -> 419): the same greedy pass with the DCT12_* macros spelled out (it edits
// single expansions): no-op parens and statement moves; bit-exact, same constants.
WIP_FUNC(0x5F16A0)
void __cdecl XaDct12_5F16A0(XiHybrid* h, int sb)
{
    float* in = h->a[sb];
    float* out1 = h->c[sb];
    float* ts = &h->b[0][sb];
    float* wi = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[2] : g_xa_imdct_windows_637cc8[2];
    float tmp0, tmp1, tmp2;
    {
        float in0, in1, in2, in3, in4, in5;
        ts[0 * 32] = out1[0]; ts[1 * 32] = out1[1]; ts[2 * 32] = out1[2];
        ts[3 * 32] = out1[3]; ts[4 * 32] = out1[4]; ts[5 * 32] = out1[5];
        in0 = in[0];
        in1 = in[3] + in[0];
        in2 = in[6] + in[3];
        in3 = in[9] + in[6];
        in5 = in[15] + in[12];
        in4 = in[12] + in[9];
        in5 += in3;
        in3 += in1;
        in3 *= COS6_1;
        in2 *= COS6_1;
        tmp1 = in0 - in4;
        tmp2 = (in1 - in5) * 0.70710677f;
        tmp0 = tmp1 + tmp2;
        tmp1 -= tmp2;
        ts[16 * 32] = out1[16] + tmp0 * wi[10];
        ts[7 * 32] = out1[7] + tmp1 * wi[1];
        ts[13 * 32] = out1[13] + tmp0 * wi[7];
        in0 += (in4 * COS6_2);
        in4 = in0 + in2;
        ts[10 * 32] = out1[10] + tmp1 * wi[4];
        in0 -= in2;
        in1 += (in5 * COS6_2);
        in5 = (in1 + in3) * 0.5176381f;
        in1 = (in1 - in3) * 1.9318516f;
        in3 = in4 + in5;
        in4 -= in5;
        in2 = in0 + in1;
        in0 -= in1;
        ts[17 * 32] = out1[17] + in2 * wi[11];
        ts[12 * 32] = out1[12] + in2 * wi[6];
        ts[14 * 32] = out1[14] + in3 * (wi[8]);
        ts[15 * 32] = out1[15] + in3 * wi[9];
        ts[6 * 32] = out1[6] + in0 * wi[0];
        ts[11 * 32] = out1[11] + in0 * wi[5];
        ts[8 * 32] = out1[8] + in4 * wi[2];
        ts[9 * 32] = out1[9] + in4 * wi[3];
    }
    {
        float in0, in1, in2, in3, in4, in5;
        in0 = in[1];
        in1 = in[4] + in[1];
        in2 = in[7] + in[4];
        in3 = in[10] + in[7];
        in5 = in[16] + in[13];
        in4 = in[13] + in[10];
        in5 += in3;
        in3 += in1;
        in3 *= COS6_1;
        in2 *= COS6_1;
        tmp1 = in0 - in4;
        tmp2 = (in1 - in5) * 0.70710677f;
        tmp0 = tmp1 + tmp2;
        tmp1 -= tmp2;
        out1[4] = tmp0 * wi[10];
        out1[1] = tmp0 * wi[7];
        ts[13 * 32] += tmp1 * wi[1];
        in0 += (in4 * COS6_2);
        in4 = in0 + in2;
        ts[16 * 32] += tmp1 * (wi[4]);
        in0 -= in2;
        in1 += (in5 * COS6_2);
        in5 = (in1 + in3) * 0.5176381f;
        in1 = (in1 - in3) * 1.9318516f;
        in3 = in4 + in5;
        in4 -= in5;
        in2 = in0 + in1;
        in0 -= in1;
        out1[5] = in2 * wi[11];
        out1[0] = in2 * wi[6];
        out1[2] = in3 * wi[8];
        out1[3] = in3 * wi[9];
        ts[14 * 32] += in4 * wi[2];
        ts[17 * 32] += in0 * (wi[5]);
        ts[12 * 32] += in0 * wi[0];
        ts[15 * 32] += in4 * wi[3];
    }
    {
        float in0, in1, in2, in3, in4, in5;
        out1[12] = out1[13] = out1[14] = out1[15] = out1[16] = out1[17] = 0.0f;
        in0 = in[2];
        in1 = (in[5]) + in[2];
        in2 = in[8] + in[5];
        in3 = (in[11]) + in[8];
        in5 = in[17] + in[14];
        in4 = in[14] + in[11];
        in5 += in3;
        in3 += in1;
        in3 *= COS6_1;
        in2 *= COS6_1;
        tmp1 = in0 - in4;
        tmp2 = (in1 - in5) * 0.70710677f;
        tmp0 = tmp1 + tmp2;
        tmp1 -= tmp2;
        out1[10] = tmp0 * wi[10];
        out1[7] = tmp0 * wi[7];
        out1[1] += tmp1 * wi[1];
        out1[4] = out1[4] + (tmp1 * wi[4]);
        in0 += (in4 * COS6_2);
        in4 = in0 + in2;
        in0 -= in2;
        in1 += (in5 * COS6_2);
        in5 = (in1 + in3) * 0.5176381f;
        in1 = (in1 - in3) * 1.9318516f;
        in3 = in4 + in5;
        in4 -= in5;
        in2 = in0 + in1;
        in0 -= in1;
        out1[11] = in2 * wi[11];
        out1[6] = (in2 * wi[6]);
        out1[8] = in3 * wi[8];
        out1[9] = in3 * wi[9];
        out1[0] += in0 * wi[0];
        out1[5] += in0 * wi[5];
        out1[2] += in4 * wi[2];
        out1[3] += in4 * wi[3];
    }
}

// 0x5F1F20 — DCT-32 of the subband samples into the two V buffers at the
// ring offset. This is maplay's SynthesisFilter::compute_new_v (Lee fast DCT:
// p/pp butterflies with cos1_32.., then the odd half with cos1_64..; V[16]=0,
// other V[32] = -V[0]) writing new_v straight into out0/out1[16*k]. A
// maplay-shaped rewrite matched on random inputs but VC5 never finished
// compiling it (the odd-half output chains; even half + odd butterflies alone
// compile in 1 s), and its odd outputs associate differently from the
// original's (p15+p11 shared by new_v[9]/[11]), so the body stays generated.
// Generated: out0 = current buffer + bo, out1 = the other buffer + bo.
// WIP: 1531 instructions differ (was 1683; permute: moved tm_* declarations before assignments (candidate 999 compile-fail had assignments before declarations), paren removes tm10/tm7c sums, paren adds out1[224]/out1[112] kept for gain, pad1 kept for gain, comm swap restored; cleaned tmp1 (removal 1532->1531)). Left: register/scheduling differences.
// logic-check 2026-12-17: +0xc0/+0x140/+0x1c0/+0x240/+0x2c0/+0x340/+0x3c0
// field flags are false positives from the original-size cutoff: the same
// stores appear in ours at 0xdad..0xe68, past the original 3423-byte cutoff
// (0xd5f) because our body is longer.
// WIP: 1474 instructions differ (was 1531; permute: paren additions in[3]/in[22]/negative outputs/expressions kept for gain; cleaned neutral pad2, tmp1, comm swap out1[48]). Left: register/scheduling differences.
// 2026-12-22 wave 8 (1474 -> 1311): pad1 removed (no change), then the same greedy pass (4 rounds,
// mostly swaps/moves of independent temps); bit-exact on random inputs, same constants.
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
    tm58_1 = ((in[3]) + in[28]);
    tm68_1 = (in[31] + in[0]);
    tm4c_1 = (in[2] + in[29]);
    tm54_1 = (in[4] + in[27]);
    tm6c_1 = (in[5] + in[26]);
    tm5c_1 = (in[6] + in[25]);
    tmc_1 = (in[8] + in[23]);
    tm78_1 = in[7] + in[24];
    tm64_1 = (in[9] + in[22]);
    tm74_1 = (in[12] + in[19]);
    tm10_1 = in[10] + in[21];
    tm70_1 = ((in[11]) + in[20]);
    tm60_1 = (in[14] + in[17]);
    tm7c_1 = (in[13] + in[18]);
    tm50_1 = (in[15] + in[16]);
    tm14_1 = (tm50_1 + tm68_1);
    tm18_1 = (tm60_1 + (in[1] + in[30]));
    tm48_1 = (tm7c_1 + tm4c_1);
    tm44_1 = (tm74_1 + tm58_1);
    tm3c_1 = (tm70_1 + tm54_1);
    tm40_1 = (tm10_1 + tm6c_1);
    tm34_1 = tm64_1 + tm5c_1;
    tm38_1 = tmc_1 + tm78_1;
    tm1c_1 = ((tm68_1 - tm50_1) * 0.5024193f);
    tm20_1 = (((in[1] + in[30]) - tm60_1) * 0.5224986f);
    tm28_1 = ((tm4c_1 - tm7c_1) * 0.56694406f);
    tm2c_1 = ((tm58_1 - tm74_1) * 0.6468218f);
    tm30_1 = ((tm54_1 - tm70_1) * 0.7881546f);
    tm4_1 = ((tm5c_1 - tm64_1) * 1.7224472f);
    tm8_1 = ((tm6c_1 - tm10_1) * 1.0606776f);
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
    tm34_2 = ((tm54_2 - tm78_2) * 0.5411961f);
    tm3c_2 = (tm78_2 + tm54_2);
    tm38_2 = ((tm6c_2 - tm5c_2) * 1.306563f);
    tm40_2 = tm5c_2 + tm6c_2;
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
    out0[96] = (tm4c_4 + tm7c_3);
    tm4c_5 = ((tm50_4 + ((tm74_2 - tm50_3) * 0.5411961f)) + ((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f));
    tm4c_6 = (((tm2c_2 + tm28_2) + tm4c_5) + tm70_3);
    out1[224] = (-(((tm20_2 + tm1c_2) + tm4c_5) + tm74_3));
    out1[32] = -((tm4c_5 + tm7c_3) + tm64_3);
    out0[32] = ((((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f) + tm7c_3) + tm64_3);
    out1[96] = -(tm4c_6 + tm7c_3);
    out1[160] = -(tm4c_6 + tm74_3);
    out0[64] = (tm78_3 + tm6c_3);
    out1[256] = -(tm18_2 + tm14_2);
    out0[0] = ((tm14_2 - tm18_2) * 0.70710677f);
    out0[192] = tm78_3;
    out0[224] = ((((tm74_2 - tm50_3) * 0.5411961f) - tm50_4) * 0.70710677f);
    out0[128] = tm58_3;
    tm68_3 = ((in[0] - in[31]) * 0.500603f);
    out1[128] = -((tm44_2 + tm48_2) + tm58_3);
    tm24_2 = ((in[1] - in[30]) * 0.50547093f);
    tm4c_7 = ((in[2] - in[29]) * 0.5154473f);
    tm54_3 = ((in[4] - in[27]) * 0.5531039f);
    tm6c_4 = ((in[5] - in[26]) * 0.582935f);
    tm5c_3 = ((in[6] - in[25]) * 0.6225041f);
    tm78_4 = ((in[7] - in[24]) * 0.6748083f);
    tm64_4 = ((in[9] - (in[22])) * 0.8393496f);
    tmc_2 = ((in[8] - in[23]) * 0.7445363f);
    tm10_3 = ((in[10] - in[21]) * 0.9725682f);
    tm70_4 = ((in[11] - in[20]) * 1.1694399f);
    tm74_4 = ((in[12] - in[19]) * 1.4841646f);
    tm7c_4 = ((in[13] - in[18]) * 2.057781f);
    tm60_3 = ((in[14] - in[17]) * 3.4076085f);
    tm14_3 = ((in[15] - in[16]) * 10.190008f) + tm68_3;
    tm18_3 = (tm60_3 + tm24_2);
    tm48_3 = (tm7c_4 + tm4c_7);
    tm44_3 = (tm74_4 + (((in[3]) - in[28]) * 0.5310426f));
    tm3c_3 = (tm70_4 + tm54_3);
    tm34_3 = (tm64_4 + tm5c_3);
    tm40_3 = (tm10_3 + tm6c_4);
    tm38_3 = (tmc_2 + tm78_4);
    tm1c_3 = ((tm68_3 - ((in[15] - in[16]) * 10.190008f)) * 0.5024193f);
    tm2c_3 = ((((in[3] - in[28]) * 0.5310426f) - tm74_4) * 0.6468218f);
    tm20_3 = ((tm24_2 - tm60_3) * 0.5224986f);
    tm28_3 = ((tm4c_7 - tm7c_4) * 0.56694406f);
    tm30_3 = ((tm54_3 - tm70_4) * 0.7881546f);
    tm8_2 = ((tm6c_4 - tm10_3) * 1.0606776f);
    tm4_2 = ((tm5c_3 - tm64_4) * 1.7224472f);
    tm50_5 = ((tm78_4 - tmc_2) * 5.1011486f);
    tm4c_8 = (tm40_3 + tm48_3);
    tm68_4 = (tm38_3 + tm14_3);
    tm24_3 = (tm34_3 + tm18_3);
    tm58_4 = (tm3c_3 + tm44_3);
    tm6c_5 = ((tm18_3 - tm34_3) * 0.6013449f);
    tm54_4 = ((tm14_3 - tm38_3) * 0.5097956f);
    tm5c_4 = ((tm48_3 - tm40_3) * 0.8999762f);
    tm78_5 = ((tm44_3 - tm3c_3) * 2.5629156f);
    tmc_3 = (tm50_5 + tm1c_3);
    tm64_5 = (tm4_2 + tm20_3);
    tm70_5 = (tm30_3 + tm2c_3);
    tm74_5 = ((tm1c_3 - tm50_5) * 0.5097956f);
    tm7c_5 = ((tm20_3 - tm4_2) * 0.6013449f);
    tm60_4 = ((tm28_3 - tm8_2) * 0.8999762f);
    tm50_6 = ((tm2c_3 - tm30_3) * 2.5629156f);
    tm18_4 = (tm4c_8 + tm24_3);
    tm14_4 = (tm58_4 + tm68_4);
    tm48_4 = ((tm68_4 - tm58_4) * 0.5411961f);
    tm44_4 = ((tm24_3 - tm4c_8) * 1.306563f);
    tm40_4 = (tm5c_4 + tm6c_5);
    tm3c_4 = (tm78_5 + tm54_4);
    tm34_4 = ((tm54_4 - tm78_5) * 0.5411961f);
    tm38_4 = ((tm6c_5 - tm5c_4) * 1.306563f);
    tm1c_4 = (tm70_5 + tmc_3);
    tm28_4 = ((tmc_3 - tm70_5) * 0.5411961f);
    tm20_4 = ((tm8_2 + tm28_3) + tm64_5);
    tm2c_4 = ((tm64_5 - (tm8_2 + tm28_3)) * 1.306563f);
    tm8_3 = (tm60_4 + tm7c_5);
    tm30_4 = (tm50_6 + tm74_5);
    tm4_3 = ((tm74_5 - tm50_6) * 0.5411961f);
    tm24_4 = ((tm14_4 - tm18_4) * 0.70710677f);
    tm50_7 = ((tm7c_5 - tm60_4) * 1.306563f);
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
    tm68_6 = (tm68_5 + tm64_6);
    tm4_4 = (tm68_5 + tm64_6);
    tm68_7 = ((tm68_6 + tm78_6) + tm6c_6);
    tm68_8 = ((((tm2c_4 + tm28_4) + (tm50_8 + tm60_5)) + tm7c_6 + tm74_6) + tm70_6);
    out0[16] = (tm4_4 + tm24_4);
    out0[80] = (((tm68_5 + tm70_6) + tm78_6) + tm6c_6);
    tm4_5 = ((tm68_8 + tm78_6) + tm5c_5);
    tm8_4 = (tm68_8 + tm58_5) + tm4c_9;
    out1[16] = -((tm68_6 + tm60_5) + tm24_4);
    out0[48] = tm68_7;
    out1[48] = -((tm68_7 + tm60_5) + tm5c_5);
    out1[112] = (-(tm8_4 - tm74_6));
    out1[176] = (-((tm4_5 + tm54_5) - tm7c_6));
    tm68_9 = (tm50_8 + tm70_6);
    out1[80] = -((tm4_5 + tm6c_6) - tm74_6);
    out1[144] = -(tm8_4 - tm7c_6);
    tm68_10 = (tm68_9 + tm58_5);
    out1[240] = -((tm18_4 + tm14_4) + (((tm50_8 + tm60_5) + (tm20_4 + tm1c_4)) + tm74_6));
    out1[208] = (-((((((tm50_8 + tm60_5) + (tm20_4 + tm1c_4)) + tm74_6) + tm78_6) + tm5c_5) + tm54_5));
    out0[176] = (tm68_9 + tm78_6);
    out0[144] = tm68_10;
    out0[112] = (tm68_10 + tm7c_6);
    out0[256] = 0;
    out0[208] = (tm50_8 + tm78_6);
    out0[240] = tm50_8;
    out1[0] = -out0[0];
}
#endif
