// VisSpan — sight span tables shared by the occupancy grid (C_occgrid.cpp,
// 0x5DCDD0 distance table) and the fog-of-war grid (C_visgrid.cpp).
#pragma once

struct VisSpan { int dy; int x0; int x1; };   // terminated by dy == 999
extern VisSpan* g_circle_spans_661154[];       // 0x661154 circle spans by radius (0..20)
extern VisSpan* g_square_spans_6611a8[];       // 0x6611A8 square spans by radius
