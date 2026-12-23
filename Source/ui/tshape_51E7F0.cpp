// tshape_51E7F0.cpp: TU185 of the original link order (0x51E7F0-0x51E9E0), low confidence; name: inferred: 1 of 1 functions are TShape; TU186 holds more of the class.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/ui/T51E7F0Entry.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/T51E7F0Entry.cpp
// TShape — the 0x1C-byte SLP shape object (RGE "TShape"): ctor body
// 0x51E7F0, in-memory ctor 0x51E9E0, release 0x51EAE0, hit test 0x51EC30 with
// the SLP pixel classifier 0x51ECE0, and draw 0x51EFF0. Moved out of
// sim/free_sim.cpp; the 0x51EB90 frame rect moved in from ui/free_ui.cpp.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "ui/tshape_tshape_51E7F0_shared.hpp"   // TShpRow51E, TShapeComment51E, TSpan51F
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
extern PTRINT __cdecl sub_4BE490(int type, int id, int* owned, int* size);

extern int g_slp_version_655ad0;
extern TShapeComment51E g_slp_comment_655ad8;

#include "ui/tshape_tshape_51E7F0_shared2.hpp"   // TDrawSys51E
extern TDrawSys51E* g_draw_list_7407B0;

extern unsigned char g_span_open_7407b4;        // run open
extern int g_span_start_7407b8;                  // run start
extern int g_span_length_7407bc;                  // run length
extern TSpan51F* g_span_pairs_7407c0;            // pair list
extern int g_span_pair_count_7407c4;                  // pair count
extern int g_span_pair_cap_7407c8;                  // pair capacity
// The recorder entry points are TShape thiscall members that never use
// `this` (0x51F3D0 passes its ecx through, which shapes the register choice).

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
        if (*(char*)(((PTRINT)g_game_6645c4->drawSystem_68) + OFF(TDrawSystem, 0x3d, 101)) == 1)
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
            lseek_5FDFB5(fd, 0, 2);
            int len = tell_5FDFA4(fd);
            slp_0c = (char*)malloc_5F8F80(len);
            lseek_5FDFB5(fd, 0, 0);
            read_5FDADE(fd, slp_0c, len);
            close_5FDA2B(fd);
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
