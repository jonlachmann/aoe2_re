// xaudio_imdct — XAudio's Layer III IMDCTs (dct36, dct12). Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp);
// match.py compiles this directory with refs/vc5sp3.
//
// These bodies are compiler output (MSVC-style frames, dead argument slots
// reused as spill slots, pops scheduled into the x87 code), not hand-written
// asm. The structure is mpg123's (dct36 with NEW_DCT9, dct12 with
// DCT12_PART1/2): the constant pool order of the original (0x62EC34..) is the
// order in which that source first uses each literal. VC5 codegen of each body
// depends on the bodies above it in this TU, so measure the TU.
// The DCT-32 (0x5F1F20) is with the synthesis filter in xaudio_dsp.cpp.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XiHybrid {
    float a[32][18];              // +0x0000 dequantised input per subband
    float b[18][32];              // +0x0900 output (time x subband)
    float c[32][18];              // +0x1200 overlap for the next granule
};
extern float* g_xa_imdct_windows_637cc8[4];        // IMDCT windows per block type (even subbands)
extern float* g_xa_imdct_windows_odd_637cd8[4];        // the same with odd-sample signs flipped

// mpg123 COS6_1/COS6_2 (cos(pi/6), cos(pi/3)); XAudio uses literals.
#define COS6_1 0.8660254f
#define COS6_2 0.5f

// Constant times expression, rounded to float. Sums are parenthesised at the use; a plain subscript is not
// (`(in[12])` changes the whole x87 schedule).
#define MUL(k, x) ((float)((k) * x))
#define DCT36_OUT(v, m, lo, hi) \
    { \
        float d = tmp##v - tmp##m; \
        float s = tmp##m + tmp##v; \
        ts[32 * (lo)] = ot[lo] + ((d) * (w[lo])); \
        ts[32 * (hi)] = ot[hi] + ((d) * (w[hi])); \
        ot[lo] = ((s) * (w[18 + (lo)])); \
        ot[hi] = ((s) * (w[18 + (hi)])); \
    }

// 0x5F0E20 — 36-point IMDCT of one long block, windowed and overlap-added in
// place: in-place pre-adds, two 9-point halves into tmp0..17 (scalars, the
// original frame is 0x44), then the 18 butterflies. The overlap buffer is read
// (ts stores) before the new half is written.
// 2026-12-23 wave 12: clean rewrite for VC5 SP3 (644 under RTM -> 279 under SP3). Every stored value has the
// same operation tree as the original (checked with a symbolic x87 run). The previous body made SP3's c2 loop
// forever; so do many small variants of this one, so compile changes with a timeout. Left: x87 scheduling. The
// original loads in[0] before the first pre-add and keeps it on the stack, and spills t1 and the d/s temps.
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
        in[14] += in[13];
        in[13] += in[12];
        in[12] += in[11];
        in[11] += in[10];
        in[10] += in[9];
        in[9] += in[8];
        in[8] += in[7];
        in[7] += in[6];
        in[6] += in[5];
        in[5] += in[4];
        in[4] += in[3];
        in[3] += in[2];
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
            t1 = MUL(0.5f, in[12]);
            t2 = MUL(0.5f, (in[8] + in[16] - in[4]));
            t3 = in[0] + t1;
            t4 = in[0] - t1 - t1;
            t5 = t4 - t2;
            t0 = MUL(0.9396926f, (in[4] + in[8]));
            t1 = MUL(-0.17364818f, (in[8] - in[16]));
            tmp4 = t4 + t2 + t2;
            t2 = MUL(-0.76604444f, (in[4] + in[16]));
            t6 = t3 - t0 - t2;
            t0 += t3 + t1;
            t3 += t2 - t1;
            t2 = MUL(0.9848077f, (in[2] + in[10]));
            t4 = MUL(-0.34202015f, (in[10] - in[14]));
            t7 = MUL(0.8660254f, in[6]);
            t1 = t2 + t4 + t7;
            tmp0 = t0 + t1;
            tmp8 = t0 - t1;
            t1 = MUL(-0.64278764f, (in[2] + in[14]));
            t2 += t1 - t7;
            tmp3 = t3 + t2;
            t0 = MUL(0.8660254f, (in[10] + in[14] - in[2]));
            tmp5 = t3 - t2;
            t4 -= t1 + t7;
            tmp7 = t5 + t0;
            tmp1 = t5 - t0;
            tmp2 = t6 + t4;
            tmp6 = t6 - t4;
        }
        {
            float t0, t1, t2, t3, t4, t5, t6, t7;
            t1 = MUL(0.5f, in[13]);
            t2 = MUL(0.5f, (in[9] + in[17] - in[5]));
            t3 = in[1] + t1;
            t4 = in[1] - t1 - t1;
            t5 = t4 - t2;
            t0 = MUL(0.9396926f, (in[5] + in[9]));
            t1 = MUL(-0.17364818f, (in[9] - in[17]));
            tmp13 = MUL(0.70710677f, (t4 + t2 + t2));
            t2 = MUL(-0.76604444f, (in[5] + in[17]));
            t6 = t3 - t0 - t2;
            t0 += t3 + t1;
            t3 += t2 - t1;
            t2 = MUL(0.9848077f, (in[3] + in[11]));
            t4 = MUL(-0.34202015f, (in[11] - in[15]));
            t7 = MUL(0.8660254f, in[7]);
            t1 = t2 + t4 + t7;
            tmp17 = MUL(0.5019099f, (t0 + t1));
            tmp9 = MUL(5.7368565f, (t0 - t1));
            t1 = MUL(-0.64278764f, (in[3] + in[15]));
            t2 += t1 - t7;
            tmp14 = MUL(0.61038727f, (t3 + t2));
            t0 = MUL(0.8660254f, (in[11] + in[15] - in[3]));
            tmp12 = MUL(0.8717234f, (t3 - t2));
            t4 -= t1 + t7;
            tmp10 = MUL(1.9318516f, (t5 + t0));
            tmp16 = MUL(0.5176381f, (t5 - t0));
            tmp15 = MUL(0.55168897f, (t6 + t4));
            tmp11 = MUL(1.1831008f, (t6 - t4));
        }
    }
    {
        float* ot = h->c[sb];
        float* ts = &h->b[0][sb];
        float* w;
        w = (sb & 1) ? g_xa_imdct_windows_odd_637cd8[type]
            : g_xa_imdct_windows_637cc8[type];
        DCT36_OUT(0, 17, 8, 9)
        DCT36_OUT(1, 16, 7, 10)
        DCT36_OUT(2, 15, 6, 11)
        DCT36_OUT(3, 14, 5, 12)
        DCT36_OUT(4, 13, 4, 13)
        DCT36_OUT(5, 12, 3, 14)
        DCT36_OUT(6, 11, 2, 15)
        DCT36_OUT(7, 10, 1, 16)
        DCT36_OUT(8, 9, 0, 17)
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

#endif
