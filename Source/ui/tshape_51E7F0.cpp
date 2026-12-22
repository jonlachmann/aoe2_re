// tshape_51E7F0.cpp: TU185 of the original link order (0x51E7F0-0x51E9E0), low confidence; name: inferred: 1 of 1 functions are TShape; TU186 holds more of the class.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/ui/T51E7F0Entry.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/T51E7F0Entry.cpp
// TShape — the 0x1C-byte SLP shape object (RGE "TShape"): ctor body
// 0x51E7F0, in-memory ctor 0x51E9E0, release 0x51EAE0, hit test 0x51EC30 with
// the SLP pixel classifier 0x51ECE0, and draw 0x51EFF0. Moved out of
// sim/free_sim.cpp; the 0x51EB90 frame rect moved in from ui/free_ui.cpp.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// One 0x20-byte frame row of the shape's +0x10 table (row 0 is the header).
struct TShpRow51E { int f00, f04, f08, f0c, w10, h14, hx18, hy1c; };
#include "ui/T51E7F0Entry.hpp"

// 0x51E7F0 — shape constructor: clear the slots, then for a negative id load
// the named file (first through the 0x655AC8 prefix when the +0x68 config
// byte +0x3D is 1 and the file exists, with the extension replaced by
// 0x655AC4) into a malloc'd buffer; otherwise (or if that failed) fetch the
// 'slp ' resource id. A loaded buffer sets +0x10 = data + 0x20, +0x18 = frame
// count from data + 4 and the +0x14 flag.
extern char s_655AC8[];
extern char s_655AC4[];
extern char __cdecl sub_4BEF00(char* path);
extern int __cdecl sub_5FDCD4(char* path, int flags);     // _open
extern int __cdecl sub_5FDFB5(int fd, int off, int whence); // _lseek
extern int __cdecl sub_5FDFA4(int fd);                    // _tell
extern void* __cdecl sub_5F8F80(int size);                // malloc
extern int __cdecl sub_5FDADE(int fd, void* buf, int n);  // _read
extern int __cdecl sub_5FDA2B(int fd);                    // _close
extern int __cdecl sub_4BE490(int type, int id, int* owned, int* size);

struct TShapeComment51E { int w[6]; };
extern int g_655ad0;
extern TShapeComment51E g_655ad8;

// 0x51EFF0 — draw frame `frame` at (x, y) less its hotspot. With the 0x7407AC
// hardware path set, hand everything to the 0x7407B0 renderer (0x5DC6D0);
// otherwise set the optional 0x74079C colour-key/mask modes (0x619780), clip
// to the area (0x619820, height = min of the two +0x50 extents - 1), apply
// the optional colour (0x6199C0), blit (0x619BC0) and undo the mask mode.
class TDrawSys51E {
public:
    void Add_5DC6D0(void* data, TShpRow51E* row, int a3, int x, int y, int flags, int color,
                  int a8, int a9, int a10, void* shape, int frame);
};
extern int g_7407AC;
extern int g_7407A4;
extern int g_7407A8;
extern int g_7407A0;
extern int g_74079C;
extern TDrawSys51E* g_7407B0;

// 0x51F850..0x51F9B0 — the dirty-span recorder used while drawing shapes:
// an open run (+start/+length) and a growable {start, end} pair list.
struct TSpan51F {
    int start;
    int end;
};
extern unsigned char g_7407b4;        // run open
extern int g_7407b8;                  // run start
extern int g_7407bc;                  // run length
extern TSpan51F* g_7407c0;            // pair list
extern int g_7407c4;                  // pair count
extern int g_7407c8;                  // pair capacity
// The recorder entry points are TShape thiscall members that never use
// `this` (0x51F3D0 passes its ecx through, which shapes the register choice).

#pragma intrinsic(strcpy, strlen)
MATCH_FUNC(0x51E7F0)
TShape* TShape::Init_51E7F0(char* name, int id)
{
    char path[260];
    slp_0c = 0;
    rows_10 = 0;
    valid_14 = 0;
    count_18 = 0;
    frame_buf_08 = 0;
    if (id < 0)
    {
        if (*(char*)(((int)g_game_6645c4->drawSystem_68) + 0x3d) == 1)
        {
            strcpy(path, s_655AC8);
            strcpy(path + strlen(path), name);
            strcpy(path + strlen(path) - 3, s_655AC4);
            if (sub_4BEF00(path))
                goto open;
        }
        strcpy(path, name);
        strcpy(path + strlen(path) - 3, s_655AC4);
    open:
        int fd = sub_5FDCD4(path, 0x8000);
        if (fd != -1)
        {
            sub_5FDFB5(fd, 0, 2);
            int len = sub_5FDFA4(fd);
            slp_0c = (char*)sub_5F8F80(len);
            sub_5FDFB5(fd, 0, 0);
            sub_5FDADE(fd, slp_0c, len);
            sub_5FDA2B(fd);
            malloced_00 = 1;
            size_04 = len;
        }
    }
    if (slp_0c == 0 && id >= 0)
        slp_0c = (char*)(void*)sub_4BE490(0x736c7020, id, &malloced_00, &size_04);
    if (slp_0c)
    {
        rows_10 = (TShapeRow*)(slp_0c + 0x20);
        count_18 = *(int*)(slp_0c + 4);
        valid_14 = 1;
    }
    return this;
}
#pragma function(strcpy, strlen)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
