// T586330Row - one 8-byte {id, count} row of the g_occ_buckets_772260 per-band tables
// (row counts g_occ_counts_77224c), read by 0x586330
// (sim/C_vt62A1AC.cpp) and the unit AI (app/C_vt61D890.cpp).
#pragma once

struct T586330Row { int id; unsigned char n; char pad_5[3]; };
