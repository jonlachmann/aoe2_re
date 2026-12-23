#include "ptrint.h"
#include "C_vt629B70.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt629B74.hpp"
#include "sim/C_vt629C5C.hpp"
#include "vtable.h"


// Scalar deleting destructor wrappers.

// 0x56C630 — constructor: every strategic number -1, then the defaults.
MATCH_FUNC(0x56C630)
C_vt629B70* C_vt629B70::Init_56C630()
{
    SET_VTABLE(this, 629B70);
    for (int i = 0; i < 0xef; i++)
        this->sn_04[i] = -1;
    this->sn_04[0] = 34;   // +0x4
    this->sn_04[1] = 0;   // +0x8
    this->sn_04[2] = 66;   // +0xc
    this->sn_04[3] = 2;   // +0x10
    this->sn_04[4] = 2;   // +0x14
    this->sn_04[5] = -1;   // +0x18
    this->sn_04[16] = 4;   // +0x44
    this->sn_04[18] = 4;   // +0x4c
    this->sn_04[19] = 50;   // +0x50
    this->sn_04[20] = 25;   // +0x54
    this->sn_04[22] = 12;   // +0x5c
    this->sn_04[23] = 10;   // +0x60
    this->sn_04[24] = 75;   // +0x64
    this->sn_04[25] = 1;   // +0x68
    this->sn_04[26] = 10;   // +0x6c
    this->sn_04[28] = 4;   // +0x74
    this->sn_04[29] = 85;   // +0x78
    this->sn_04[32] = 100;   // +0x84
    this->sn_04[34] = 50;   // +0x8c
    this->sn_04[35] = 0;   // +0x90
    this->sn_04[36] = 0;   // +0x94
    this->sn_04[37] = 0;   // +0x98
    this->sn_04[38] = 0;   // +0x9c
    this->sn_04[39] = 0;   // +0xa0
    this->sn_04[41] = 4;   // +0xa8
    this->sn_04[42] = 0;   // +0xac
    this->sn_04[43] = 1;   // +0xb0
    this->sn_04[44] = 1;   // +0xb4
    this->sn_04[45] = 0;   // +0xb8
    this->sn_04[50] = 0;   // +0xcc
    this->sn_04[51] = 0;   // +0xd0
    this->sn_04[52] = 0;   // +0xd4
    this->sn_04[53] = 0;   // +0xd8
    this->sn_04[54] = 0;   // +0xdc
    this->sn_04[55] = 0;   // +0xe0
    this->sn_04[56] = 7;   // +0xe4
    this->sn_04[57] = 3;   // +0xe8
    this->sn_04[58] = 0;   // +0xec
    this->sn_04[59] = 1;   // +0xf0
    this->sn_04[60] = 5;   // +0xf4
    this->sn_04[61] = 0;   // +0xf8
    this->sn_04[62] = 1;   // +0xfc
    this->sn_04[63] = 2;   // +0x100
    this->sn_04[66] = 0;   // +0x10c
    this->sn_04[67] = 0;   // +0x110
    this->sn_04[68] = 0;   // +0x114
    this->sn_04[69] = 0;   // +0x118
    this->sn_04[70] = 0;   // +0x11c
    this->sn_04[72] = 2;   // +0x124
    this->sn_04[73] = 12;   // +0x128
    this->sn_04[74] = 20;   // +0x12c
    this->sn_04[75] = 3;   // +0x130
    this->sn_04[76] = 15;   // +0x134
    this->sn_04[77] = 50;   // +0x138
    this->sn_04[78] = 0;   // +0x13c
    this->sn_04[79] = 0;   // +0x140
    this->sn_04[80] = 0;   // +0x144
    this->sn_04[81] = 0;   // +0x148
    this->sn_04[82] = 0;   // +0x14c
    this->sn_04[83] = 0;   // +0x150
    this->sn_04[86] = 25;   // +0x15c
    this->sn_04[87] = 100;   // +0x160
    this->sn_04[89] = 4294967271;   // +0x168
    this->sn_04[90] = 0;   // +0x16c
    this->sn_04[92] = 5;   // +0x174
    this->sn_04[93] = 1;   // +0x178
    this->sn_04[94] = 0;   // +0x17c
    this->sn_04[98] = 1;   // +0x18c
    this->sn_04[99] = 10;   // +0x190
    this->sn_04[100] = 3;   // +0x194
    this->sn_04[101] = 1;   // +0x198
    this->sn_04[102] = 15;   // +0x19c
    this->sn_04[103] = 0;   // +0x1a0
    this->sn_04[104] = 0;   // +0x1a4
    this->sn_04[105] = 0;   // +0x1a8
    this->sn_04[106] = -1;   // +0x1ac
    this->sn_04[107] = -1;   // +0x1b0
    this->sn_04[108] = -1;   // +0x1b4
    this->sn_04[109] = 0;   // +0x1b8
    this->sn_04[110] = 0;   // +0x1bc
    this->sn_04[111] = 0;   // +0x1c0
    this->sn_04[112] = 300;   // +0x1c4
    this->sn_04[114] = 25;   // +0x1cc
    this->sn_04[115] = 10;   // +0x1d0
    this->sn_04[116] = 10;   // +0x1d4
    this->sn_04[117] = 0;   // +0x1d8
    this->sn_04[118] = 0;   // +0x1dc
    this->sn_04[119] = 0;   // +0x1e0
    this->sn_04[120] = 0;   // +0x1e4
    this->sn_04[122] = 100;   // +0x1ec
    this->sn_04[123] = 0;   // +0x1f0
    this->sn_04[124] = 0;   // +0x1f4
    this->sn_04[125] = 0;   // +0x1f8
    this->sn_04[126] = 0;   // +0x1fc
    this->sn_04[127] = 0;   // +0x200
    this->sn_04[128] = -1;   // +0x204
    this->sn_04[129] = 0;   // +0x208
    this->sn_04[130] = 0;   // +0x20c
    this->sn_04[131] = 3;   // +0x210
    this->sn_04[132] = 0;   // +0x214
    this->sn_04[133] = 0;   // +0x218
    this->sn_04[134] = 0;   // +0x21c
    this->sn_04[135] = 1;   // +0x220
    this->sn_04[136] = 15;   // +0x224
    this->sn_04[138] = 0;   // +0x22c
    this->sn_04[139] = 0;   // +0x230
    this->sn_04[140] = 0;   // +0x234
    this->sn_04[141] = 0;   // +0x238
    this->sn_04[142] = 0;   // +0x23c
    this->sn_04[143] = 1;   // +0x240
    this->sn_04[144] = 0;   // +0x244
    this->sn_04[145] = 10;   // +0x248
    this->sn_04[146] = 50;   // +0x24c
    this->sn_04[147] = 10;   // +0x250
    this->sn_04[148] = 20;   // +0x254
    this->sn_04[149] = 40;   // +0x258
    this->sn_04[155] = 10;   // +0x270
    this->sn_04[156] = 0;   // +0x274
    this->sn_04[157] = 0;   // +0x278
    this->sn_04[158] = 0;   // +0x27c
    this->sn_04[159] = 0;   // +0x280
    this->sn_04[160] = 50;   // +0x284
    this->sn_04[163] = 3;   // +0x290
    this->sn_04[164] = 3;   // +0x294
    this->sn_04[165] = 3;   // +0x298
    this->sn_04[166] = 3;   // +0x29c
    this->sn_04[167] = 2;   // +0x2a0
    this->sn_04[168] = 50;   // +0x2a4
    this->sn_04[169] = 10;   // +0x2a8
    this->sn_04[170] = 200;   // +0x2ac
    this->sn_04[171] = 250;   // +0x2b0
    this->sn_04[172] = 150;   // +0x2b4
    this->sn_04[173] = 200;   // +0x2b8
    this->sn_04[178] = 10;   // +0x2cc
    this->sn_04[179] = 30;   // +0x2d0
    this->sn_04[184] = 20;   // +0x2e4
    this->sn_04[185] = 50;   // +0x2e8
    this->sn_04[186] = 0;   // +0x2ec
    this->sn_04[187] = 0;   // +0x2f0
    this->sn_04[188] = 1;   // +0x2f4
    this->sn_04[189] = 50;   // +0x2f8
    this->sn_04[190] = 3000;   // +0x2fc
    this->sn_04[191] = 2000;   // +0x300
    this->sn_04[192] = 1500;   // +0x304
    this->sn_04[193] = 3000;   // +0x308
    this->sn_04[194] = 1;   // +0x30c
    this->sn_04[195] = 25;   // +0x310
    this->sn_04[196] = 1;   // +0x314
    this->sn_04[197] = 120;   // +0x318
    this->sn_04[198] = 50;   // +0x31c
    this->sn_04[199] = 25;   // +0x320
    this->sn_04[200] = 50;   // +0x324
    this->sn_04[201] = 0;   // +0x328
    this->sn_04[202] = 25;   // +0x32c
    this->sn_04[203] = 0;   // +0x330
    this->sn_04[204] = 5;   // +0x334
    this->sn_04[212] = 0;   // +0x354
    this->sn_04[213] = 0;   // +0x358
    this->sn_04[214] = 0;   // +0x35c
    this->sn_04[215] = 1;   // +0x360
    this->sn_04[216] = 50;   // +0x364
    this->sn_04[217] = 0;   // +0x368
    this->sn_04[218] = 100;   // +0x36c
    this->sn_04[219] = 100;   // +0x370
    this->sn_04[221] = 3;   // +0x378
    this->sn_04[222] = 10;   // +0x37c
    this->sn_04[224] = 0;   // +0x384
    this->sn_04[225] = 1;   // +0x388
    this->sn_04[226] = 0;   // +0x38c
    this->sn_04[227] = 75;   // +0x390
    this->sn_04[228] = 75;   // +0x394
    this->sn_04[229] = 0;   // +0x398
    this->sn_04[230] = 20;   // +0x39c
    this->sn_04[231] = 0;   // +0x3a0
    this->sn_04[232] = 0;   // +0x3a4
    this->sn_04[233] = -1;   // +0x3a8
    this->sn_04[234] = -1;   // +0x3ac
    this->sn_04[235] = -1;   // +0x3b0
    this->sn_04[236] = -1;   // +0x3b4
    this->sn_04[237] = -1;   // +0x3b8
    this->sn_04[238] = -1;   // +0x3bc
    return this;
}

MATCH_FUNC(0x56CB30)
C_vt629B70* C_vt629B70::D_56CB30(int flags)
{
    SetVt_56CB50();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x56CB50)
void C_vt629B70::SetVt_56CB50()
{
    SET_VTABLE(this, 629B70);
}

// 0x56CB60 — -2 for the listed result codes (1, 2, 12-14, 16-18, 21-49), else 0.
MATCH_FUNC(0x56CB60)
int C_vt629B70::Check_56CB60(Player629B74* player, PTRINT code)
{
    switch (code) {
    case 1: case 2: case 12: case 13: case 14: case 16: case 17: case 18:
    case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
    case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40:
    case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
        return -2;
    }
    return 0;
}

// 0x56CBD0 — push this table's strategic numbers into the AI's tactical module
// (TribeTacticalAIModule at AI +0x40E4) for one script group (code 1..49); level 0..12.
static inline TribeTacticalAIModule* Tac_56CBD0(Player629B74* p) { return (TribeTacticalAIModule*)(p->ai_1068 + OFF(TribeMainDecisionAIModule, 0x40e4, 17072)); }
#define T(p) Tac_56CBD0(p)
MATCH_FUNC(0x56CBD0)
int C_vt629B70::Apply_56CBD0(Player629B74* player, int level, PTRINT code)
{
    if (level < 0 || level >= 13)
        return 0;
    T(player)->SetSn_579660(0xe5, this->sn_04[0xe5]);
    switch (code) {
    case 1:
        T(player)->SetSn_579660(0x0, this->sn_04[0x0]);
        T(player)->SetSn_579660(0x1, this->sn_04[0x1]);
        T(player)->SetSn_579660(0x2, this->sn_04[0x2]);
        T(player)->SetSn_579660(0x3, this->sn_04[0x3]);
        T(player)->SetSn_579660(0x4, this->sn_04[0x4]);
        T(player)->SetSn_579660(0x5, this->sn_04[0x5]);
        T(player)->SetSn_579660(0x23, this->sn_04[0x23]);
        T(player)->SetSn_579660(0x64, this->sn_04[0x64]);
        T(player)->SetSn_579660(0xe1, this->sn_04[0xe1]);
        T(player)->SetSn_579660(0x75, this->sn_04[0x75]);
        T(player)->SetSn_579660(0x76, this->sn_04[0x76]);
        T(player)->SetSn_579660(0x77, this->sn_04[0x77]);
        T(player)->SetSn_579660(0x78, this->sn_04[0x78]);
        T(player)->SetSn_579660(0x9c, this->sn_04[0x9c]);
        T(player)->SetSn_579660(0x9f, this->sn_04[0x9f]);
        T(player)->SetSn_579660(0x9e, this->sn_04[0x9e]);
        T(player)->SetSn_579660(0x9d, this->sn_04[0x9d]);
        T(player)->SetSn_579660(0xa0, this->sn_04[0xa0]);
        T(player)->SetSn_579660(0x8e, this->sn_04[0x8e]);
        T(player)->SetSn_579660(0x94, this->sn_04[0x94]);
        T(player)->SetSn_579660(0x95, this->sn_04[0x95]);
        T(player)->SetSn_579660(0xcb, this->sn_04[0xcb]);
        T(player)->SetSn_579660(0xa3, this->sn_04[0xa3]);
        T(player)->SetSn_579660(0xa4, this->sn_04[0xa4]);
        T(player)->SetSn_579660(0xa6, this->sn_04[0xa6]);
        T(player)->SetSn_579660(0xa5, this->sn_04[0xa5]);
        T(player)->SetSn_579660(0xa7, this->sn_04[0xa7]);
        T(player)->SetSn_579660(0xb3, this->sn_04[0xb3]);
        T(player)->SetSn_579660(0xde, this->sn_04[0xde]);
        T(player)->SetSn_579660(0xd4, this->sn_04[0xd4]);
        T(player)->SetSn_579660(0xd5, this->sn_04[0xd5]);
        T(player)->SetSn_579660(0xd6, this->sn_04[0xd6]);
        T(player)->SetSn_579660(0xe0, this->sn_04[0xe0]);
        T(player)->SetSn_579660(0xa9, this->sn_04[0xa9]);
        T(player)->SetSn_579660(0xaa, this->sn_04[0xaa]);
        T(player)->SetSn_579660(0xab, this->sn_04[0xab]);
        T(player)->SetSn_579660(0xac, this->sn_04[0xac]);
        T(player)->SetSn_579660(0xad, this->sn_04[0xad]);
        T(player)->SetSn_579660(0xbe, this->sn_04[0xbe]);
        T(player)->SetSn_579660(0xbf, this->sn_04[0xbf]);
        T(player)->SetSn_579660(0xc0, this->sn_04[0xc0]);
        T(player)->SetSn_579660(0xc1, this->sn_04[0xc1]);
        T(player)->SetSn_579660(0xcc, this->sn_04[0xcc]);
        break;
    case 2:
        T(player)->SetSn_579660(0x10, this->sn_04[0x10]);
        T(player)->SetSn_579660(0x1a, this->sn_04[0x1a]);
        T(player)->SetSn_579660(0x24, this->sn_04[0x24]);
        T(player)->SetSn_579660(0x25, this->sn_04[0x25]);
        T(player)->SetSn_579660(0x5d, this->sn_04[0x5d]);
        T(player)->SetSn_579660(0x5e, this->sn_04[0x5e]);
        T(player)->SetSn_579660(0x62, this->sn_04[0x62]);
        T(player)->SetSn_579660(0x83, this->sn_04[0x83]);
        T(player)->SetSn_579660(0x8f, this->sn_04[0x8f]);
        T(player)->SetSn_579660(0xe2, this->sn_04[0xe2]);
        T(player)->SetSn_579660(0xe3, this->sn_04[0xe3]);
        T(player)->SetSn_579660(0xe4, this->sn_04[0xe4]);
        T(player)->SetSn_579660(0xe6, this->sn_04[0xe6]);
        T(player)->SetSn_579660(0xe7, this->sn_04[0xe7]);
        T(player)->SetSn_579660(0xe8, this->sn_04[0xe8]);
        T(player)->SetSn_579660(0xe9, this->sn_04[0xe9]);
        T(player)->SetSn_579660(0xea, this->sn_04[0xea]);
        T(player)->SetSn_579660(0xeb, this->sn_04[0xeb]);
        T(player)->SetSn_579660(0xec, this->sn_04[0xec]);
        T(player)->SetSn_579660(0xed, this->sn_04[0xed]);
        T(player)->SetSn_579660(0xee, this->sn_04[0xee]);
        break;
    case 12:
        T(player)->SetSn_579660(0x12, this->sn_04[0x12]);
        break;
    case 13:
        T(player)->SetSn_579660(0x13, this->sn_04[0x13]);
        break;
    case 14:
        T(player)->SetSn_579660(0x14, this->sn_04[0x14]);
        break;
    case 16:
        T(player)->SetSn_579660(0x16, this->sn_04[0x16]);
        T(player)->SetSn_579660(0x48, this->sn_04[0x48]);
        T(player)->SetSn_579660(0x39, this->sn_04[0x39]);
        T(player)->SetSn_579660(0x5c, this->sn_04[0x5c]);
        break;
    case 17:
        T(player)->SetSn_579660(0x17, this->sn_04[0x17]);
        break;
    case 18:
        T(player)->SetSn_579660(0x18, this->sn_04[0x18]);
        break;
    case 21:
        T(player)->SetSn_579660(0x19, this->sn_04[0x19]);
        T(player)->SetSn_579660(0x1c, this->sn_04[0x1c]);
        T(player)->SetSn_579660(0x26, this->sn_04[0x26]);
        T(player)->SetSn_579660(0x27, this->sn_04[0x27]);
        break;
    case 22:
        T(player)->SetSn_579660(0x1d, this->sn_04[0x1d]);
        break;
    case 23:
        T(player)->SetSn_579660(0x20, this->sn_04[0x20]);
        T(player)->SetSn_579660(0x91, this->sn_04[0x91]);
        break;
    case 24:
        T(player)->SetSn_579660(0x22, this->sn_04[0x22]);
        break;
    case 25:
        T(player)->SetSn_579660(0x4b, this->sn_04[0x4b]);
        break;
    case 26:
        T(player)->SetSn_579660(0x29, this->sn_04[0x29]);
        break;
    case 27:
        T(player)->SetSn_579660(0x2b, this->sn_04[0x2b]);
        T(player)->SetSn_579660(0x2c, this->sn_04[0x2c]);
        T(player)->SetSn_579660(0x2a, this->sn_04[0x2a]);
        T(player)->SetSn_579660(0x2d, this->sn_04[0x2d]);
        break;
    case 29:
        T(player)->SetSn_579660(0x66, this->sn_04[0x66]);
        T(player)->SetSn_579660(0x67, this->sn_04[0x67]);
        T(player)->SetSn_579660(0x68, this->sn_04[0x68]);
        T(player)->SetSn_579660(0x86, this->sn_04[0x86]);
        break;
    case 31:
        T(player)->SetSn_579660(0x87, this->sn_04[0x87]);
        T(player)->SetSn_579660(0x88, this->sn_04[0x88]);
        T(player)->SetSn_579660(0xc8, this->sn_04[0xc8]);
        break;
    case 32:
        T(player)->SetSn_579660(0x32, this->sn_04[0x32]);
        T(player)->SetSn_579660(0x33, this->sn_04[0x33]);
        T(player)->SetSn_579660(0x34, this->sn_04[0x34]);
        T(player)->SetSn_579660(0x35, this->sn_04[0x35]);
        T(player)->SetSn_579660(0x36, this->sn_04[0x36]);
        T(player)->SetSn_579660(0x37, this->sn_04[0x37]);
        T(player)->SetSn_579660(0x38, this->sn_04[0x38]);
        T(player)->SetSn_579660(0x46, this->sn_04[0x46]);
        break;
    case 33:
        T(player)->SetSn_579660(0x3a, this->sn_04[0x3a]);
        T(player)->SetSn_579660(0x3b, this->sn_04[0x3b]);
        T(player)->SetSn_579660(0x3c, this->sn_04[0x3c]);
        break;
    case 34:
        T(player)->SetSn_579660(0x3d, this->sn_04[0x3d]);
        T(player)->SetSn_579660(0x3e, this->sn_04[0x3e]);
        T(player)->SetSn_579660(0x3f, this->sn_04[0x3f]);
        break;
    case 35:
        T(player)->SetSn_579660(0x42, this->sn_04[0x42]);
        T(player)->SetSn_579660(0xd8, this->sn_04[0xd8]);
        break;
    case 36:
        T(player)->SetSn_579660(0x43, this->sn_04[0x43]);
        T(player)->SetSn_579660(0x44, this->sn_04[0x44]);
        T(player)->SetSn_579660(0x45, this->sn_04[0x45]);
        break;
    case 37:
        T(player)->SetSn_579660(0x47, this->sn_04[0x47]);
        break;
    case 38:
        T(player)->SetSn_579660(0x49, this->sn_04[0x49]);
        T(player)->SetSn_579660(0x4a, this->sn_04[0x4a]);
        break;
    case 39:
        T(player)->SetSn_579660(0x4c, this->sn_04[0x4c]);
        break;
    case 40:
        T(player)->SetSn_579660(0x4d, this->sn_04[0x4d]);
        T(player)->SetSn_579660(0x4e, this->sn_04[0x4e]);
        T(player)->SetSn_579660(0x4f, this->sn_04[0x4f]);
        T(player)->SetSn_579660(0x50, this->sn_04[0x50]);
        T(player)->SetSn_579660(0x51, this->sn_04[0x51]);
        T(player)->SetSn_579660(0x52, this->sn_04[0x52]);
        T(player)->SetSn_579660(0x53, this->sn_04[0x53]);
        T(player)->SetSn_579660(0x59, this->sn_04[0x59]);
        T(player)->SetSn_579660(0x5a, this->sn_04[0x5a]);
        T(player)->SetSn_579660(0x6a, this->sn_04[0x6a]);
        T(player)->SetSn_579660(0x6b, this->sn_04[0x6b]);
        T(player)->SetSn_579660(0x6c, this->sn_04[0x6c]);
        T(player)->SetSn_579660(0x6d, this->sn_04[0x6d]);
        T(player)->SetSn_579660(0x6e, this->sn_04[0x6e]);
        T(player)->SetSn_579660(0x6f, this->sn_04[0x6f]);
        T(player)->SetSn_579660(0x7a, this->sn_04[0x7a]);
        T(player)->SetSn_579660(0x7b, this->sn_04[0x7b]);
        T(player)->SetSn_579660(0x90, this->sn_04[0x90]);
        T(player)->SetSn_579660(0xb8, this->sn_04[0xb8]);
        T(player)->SetSn_579660(0xb9, this->sn_04[0xb9]);
        break;
    case 42:
        T(player)->SetSn_579660(0x56, this->sn_04[0x56]);
        T(player)->SetSn_579660(0x57, this->sn_04[0x57]);
        T(player)->SetSn_579660(0xca, this->sn_04[0xca]);
        T(player)->SetSn_579660(0xa8, this->sn_04[0xa8]);
        break;
    case 43:
        T(player)->SetSn_579660(0x65, this->sn_04[0x65]);
        T(player)->SetSn_579660(0x9b, this->sn_04[0x9b]);
        T(player)->SetSn_579660(0xba, this->sn_04[0xba]);
        T(player)->SetSn_579660(0xbb, this->sn_04[0xbb]);
        T(player)->SetSn_579660(0xc2, this->sn_04[0xc2]);
        T(player)->SetSn_579660(0xc4, this->sn_04[0xc4]);
        T(player)->SetSn_579660(0xc5, this->sn_04[0xc5]);
        T(player)->SetSn_579660(0xbc, this->sn_04[0xbc]);
        T(player)->SetSn_579660(0xc3, this->sn_04[0xc3]);
        T(player)->SetSn_579660(0xbd, this->sn_04[0xbd]);
        T(player)->SetSn_579660(0xc6, this->sn_04[0xc6]);
        T(player)->SetSn_579660(0xc7, this->sn_04[0xc7]);
        T(player)->SetSn_579660(0xd7, this->sn_04[0xd7]);
        T(player)->SetSn_579660(0xd9, this->sn_04[0xd9]);
        T(player)->SetSn_579660(0xda, this->sn_04[0xda]);
        T(player)->SetSn_579660(0xdb, this->sn_04[0xdb]);
        T(player)->SetSn_579660(0xdd, this->sn_04[0xdd]);
        break;
    case 44:
        T(player)->SetSn_579660(0x63, this->sn_04[0x63]);
        break;
    case 45:
        T(player)->SetSn_579660(0x69, this->sn_04[0x69]);
        break;
    case 46:
        T(player)->SetSn_579660(0x70, this->sn_04[0x70]);
        break;
    case 47:
        T(player)->SetSn_579660(0x72, this->sn_04[0x72]);
        T(player)->SetSn_579660(0x73, this->sn_04[0x73]);
        T(player)->SetSn_579660(0x74, this->sn_04[0x74]);
        T(player)->SetSn_579660(0x92, this->sn_04[0x92]);
        T(player)->SetSn_579660(0x93, this->sn_04[0x93]);
        break;
    case 48:
        T(player)->SetSn_579660(0x7c, this->sn_04[0x7c]);
        T(player)->SetSn_579660(0x7d, this->sn_04[0x7d]);
        T(player)->SetSn_579660(0x7e, this->sn_04[0x7e]);
        T(player)->SetSn_579660(0x7f, this->sn_04[0x7f]);
        T(player)->SetSn_579660(0x80, this->sn_04[0x80]);
        T(player)->SetSn_579660(0x81, this->sn_04[0x81]);
        T(player)->SetSn_579660(0x82, this->sn_04[0x82]);
        T(player)->SetSn_579660(0x84, this->sn_04[0x84]);
        T(player)->SetSn_579660(0x85, this->sn_04[0x85]);
        T(player)->SetSn_579660(0xb2, this->sn_04[0xb2]);
        T(player)->SetSn_579660(0xc9, this->sn_04[0xc9]);
        break;
    case 49:
        T(player)->SetSn_579660(0x8a, this->sn_04[0x8a]);
        T(player)->SetSn_579660(0x8b, this->sn_04[0x8b]);
        T(player)->SetSn_579660(0x8c, this->sn_04[0x8c]);
        T(player)->SetSn_579660(0x8d, this->sn_04[0x8d]);
        break;
    case 28: case 30: case 41:
        break;

    default:
        return 0;
    }
    return 1;
}
#undef T
