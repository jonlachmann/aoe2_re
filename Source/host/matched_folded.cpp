// Native bodies for accessors the original linker folded: one address served several classes
// whose fields share a 32-bit offset but not a native one. Fold_<class>_<address> is the body
// for that class; data/folded.json says which view means which class (Scripts/native_bind.py).
#include "ptrint.h"
#include "ui/C_vt621F6C.hpp"          // TPanel
#include "game/C_cluster_422460.hpp"      // TCampaignFile
#include "game/C_cluster_422A40.hpp"      // TChatLog
#include "ui/C_cluster_4BF6B0.hpp"       // RGE_RANDOM_MAP_MODULE
#include "ui/C_vt6213C0.hpp"          // RGE_Map
#include "ui/C_vt621200.hpp"          // RGE_Master_Static_Object
#include "ui/C_vt620BF8.hpp"
#include "ui/C_pnl_btn.hpp"           // TButtonPanel
#include "app/C_vt61CD2C.hpp"         // RGE_Action_Move_To
#include "app/C_vt61D324.hpp"
#include "app/C_vt61D6C4.hpp"
#include "app/C_vt61D890.hpp"         // UnitAIModule
#include "game/C_global_6645C4.hpp"   // THotkeyTable

#include "sim/S5BFCC0.hpp"
#include "sim/S5BE940.hpp"
#include "sim/C_vt627094.hpp"         // RGE_Static_Object
#include "engine-late/C_cluster_5C30C0.hpp"   // RGE_Victory_Conditions

#define FOLD_GET(cls, addr, type, field)                                        \
    _Static_assert(sizeof(type) >= sizeof(((cls*)0)->field), #cls "::" #field " does not fit " #type);  \
    class Fold_##cls##_##addr { public: type Get_##addr(); };                   \
    type Fold_##cls##_##addr::Get_##addr() { return (type)((cls*)this)->field; }
#define FOLD_SET(cls, addr, type, field, ftype)                                 \
    class Fold_##cls##_##addr { public: void Set_##addr(type v); };             \
    void Fold_##cls##_##addr::Set_##addr(type v) { ((cls*)this)->field = (ftype)v; }

FOLD_GET(TCampaignFile, 5AC760, int, count_104)
FOLD_GET(TPanel, 47DA00, int, x_0c)
FOLD_GET(TPanel, 49F620, int, y_10)
FOLD_GET(TPanel, 460650, PTRINT, render_area_20)
FOLD_GET(TPanel, 47D9F0, PTRINT, prev_modal_08)
FOLD_GET(TPanel, 40B630, int, have_focus_78)
FOLD_SET(TPanel, 5BFB20, PTRINT, prev_modal_08, TPanel*)
FOLD_GET(RGE_Map, 47D9F0, int, width)
FOLD_GET(RGE_Map, 47DA00, int, height)
FOLD_GET(S5BE940, 47D9F0, int, field_8)   // conditions (S5BDBD0) have the same layout
FOLD_GET(S5BFCC0, 47D9F0, PTRINT, names_08)
FOLD_GET(S5BFCC0, 47DA00, PTRINT, names_0c)
FOLD_GET(S5BFCC0, 5C05A0, int, count_18)
FOLD_GET(C_vt61D324, 47D9F0, int, field_08)
FOLD_GET(C_vt61D324, 47ADA0, int, field_a8)
FOLD_SET(C_vt61D324, 5BFB20, PTRINT, field_08, int)
FOLD_GET(THotkeyTable, 47D9F0, int, rowCount_8)
FOLD_GET(UnitAIModule, 5BF820, int, action_30)
FOLD_GET(UnitAIModule, 5BFA50, int, field_2c)
FOLD_GET(UnitAIModule, 49F620, int, norders_10)
FOLD_GET(RGE_Master_Static_Object, 40A430, int, lang_help_a4)
FOLD_GET(TChatLog, 438680, int, lineIndex_124)
FOLD_GET(RGE_RANDOM_MAP_MODULE, 409DF0, float, field_24)
FOLD_GET(RGE_Victory_Conditions, 4A2060, PTRINT, total_1C)
FOLD_SET(C_vt61D320, 5BE8D0, PTRINT, field_04, int)
FOLD_GET(C_vt61D6C4, 52BDA0, PTRINT, count_6c)
FOLD_SET(TButtonPanel, 5AED50, int, drawMode_14c, int)
FOLD_SET(TButtonPanel, 48A850, int, buttonType_148, int)

class Fold_C_vt620BF8_41ADB0 { public: void Set_41ADB0(int x, int y); };
void Fold_C_vt620BF8_41ADB0::Set_41ADB0(int x, int y)
{
    ((C_vt620BF8*)this)->origin_x_c = x;
    ((C_vt620BF8*)this)->origin_y_10 = y;
}

class Fold_RGE_Action_Move_To_4079B0 { public: int InRange_4079B0(); };
int Fold_RGE_Action_Move_To_4079B0::InRange_4079B0()
{
    RGE_Action_Move_To* a = (RGE_Action_Move_To*)this;
    RGE_Static_Object* u = (RGE_Static_Object*)a->actor_08;
    if (a->target_10)
        return u->Dist_52B460((RGE_Static_Object*)a->target_10) <= a->range_40;
    return u->Dist_52B510(a->targetX_20, a->targetY_24, a->targetZ_28) <= a->range_40;
}
