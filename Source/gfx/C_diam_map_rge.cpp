// C_diam_map_rge — RGE base of the isometric diamond minimap (diam_map::draw* at 0x444370..
// 0x444D30, see docs/symbol_map.md). The diamond is described by a per-screen-row
// span table (+0x12c) and per-span line parameters (+0x130).
#include "Function.hpp"

struct DiamMapTile { char b[28]; };
struct DiamMapWorld {
    char pad_00[0x8e8c];
    DiamMapTile** rows_8e8c;      // +0x8E8C tile rows [row][col]
};
struct DiamMapSpan {              // 6 bytes, one per screen row
    short line;                   // index into lines_130
    short x0;                     // first pixel of the row
    short width;                  // pixels in the row
};
struct DiamMapLine {              // 0x24 bytes
    int pad_00;
    int pad_04;
    float scale;                  // +0x08 pixel -> tile step
    float offset;                 // +0x0C
    short col0;                   // +0x10
    short row0;                   // +0x12
    char pad_14[0x24 - 0x14];
};

class C_diam_map_rge {
public:
    char pad_00[0x0c];
    int x_0c;                     // +0x0C screen origin
    int y_10;                     // +0x10
    char pad_14[0x100 - 0x14];
    DiamMapWorld* map_100;        // +0x100
    char pad_104[0x12c - 0x104];
    DiamMapSpan* spans_12c;       // +0x12C
    DiamMapLine* lines_130;       // +0x130
    int pad_134;
    short y0_138;                 // +0x138 first diamond row
    short pad_13a;
    short h_13c;                  // +0x13C diamond height

    int Pick_445560(int x, int y, short* col, short* row, DiamMapTile** tile);
};

// 0x445560 — screen point -> map tile under the minimap diamond. Returns 0 when
// the point is outside; otherwise writes col/row/tile (each optional).
MATCH_FUNC(0x445560)
int C_diam_map_rge::Pick_445560(int x, int y, short* col, short* row, DiamMapTile** tile)
{
    if (map_100 == 0 || spans_12c == 0)
        return 0;
    x -= x_0c;
    y -= y_10;
    if (y < y0_138 || y > y0_138 + h_13c - 1)
        return 0;
    DiamMapSpan* r = &spans_12c[y - y0_138];
    if (x < r->x0 || x > r->x0 + r->width - 1)
        return 0;
    DiamMapLine* s = &lines_130[r->line];
    short v = (short)(int)((x - r->x0) * s->scale + s->offset);
    short c = s->col0 + v;
    short rr = s->row0 + v;
    if (col)
        *col = c;
    if (row)
        *row = rr;
    if (tile)
        *tile = &map_100->rows_8e8c[rr][c];
    return 1;
}
