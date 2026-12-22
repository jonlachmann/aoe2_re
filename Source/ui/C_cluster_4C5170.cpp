#include "C_cluster_4C5170.hpp"

// 0x4C5170 — true when no grid / r <= 0 / d < 0, or when the cell at (x,y)
// equals the eight cells at distance r (axis) and d (diagonal) around it.
MATCH_FUNC(0x4C5170)
unsigned char C_cluster_4C5170::Uniform_4C5170(int x, int y, int r, int d)
{
    if (grid == 0 || r <= 0 || d < 0)
        return 1;
    unsigned char c = GetClamped_4C5280(x, y);
    if (GetClamped_4C5280(x, y - r) != c || GetClamped_4C5280(x + d, y - d) != c
        || GetClamped_4C5280(x + r, y) != c || GetClamped_4C5280(x + d, y + d) != c
        || GetClamped_4C5280(x, y + r) != c || GetClamped_4C5280(x - d, y + d) != c
        || GetClamped_4C5280(x - r, y) != c || GetClamped_4C5280(x - d, y - d) != c)
        return 0;
    return 1;
}

// 0x4C5280 — grid cell with x clamped to [0,max_x] and y to [0,max_y].
MATCH_FUNC(0x4C5280)
unsigned char C_cluster_4C5170::GetClamped_4C5280(int x, int y)
{
    if (x < 0)
        x = 0;
    else if (x > max_x)
        x = max_x;
    if (y < 0)
        y = 0;
    else if (y > max_y)
        y = max_y;
    return grid->Get_5EC090(x, y);
}

// 0x4C52D0 — kind-0x1B rows (4C4700): build the +0x1C48 region array once
// (0x487370 on the +0x1C44 owner with player 0's type 0x53, then 0x485620),
// then walk player pi's region list: place the row type along each region's
// edge (x up to x2 and y toward y2), and for regions of at least four cells
// place one of four corner types (0x29B/0x293/0x40/0x58, each at most once)
// at the region's middle.
#include "ui/C_vt623920.hpp"
extern float g_61c588;           // 0.5f
extern float g_61c598;           // 1.0f
struct S4C52D0Node {
    char pad_00[4];
    char on_04;                  // +0x04
    char pad_05[3];
    int x_08;                    // +0x08
    int y_0c;                    // +0x0C
    int x2_10;                   // +0x10
    int y2_14;                   // +0x14
    S4C52D0Node* next_18;        // +0x18
};
struct S4C52D0Arr {
    int count;
    struct { S4C52D0Node* node; int f04; } items[1];
};
class S4C52D0Player {
public:
#define V4C52(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4C52(0) V4C52(1) V4C52(2) V4C52(3) V4C52(4) V4C52(5) V4C52(6) V4C52(7) V4C52(8) V4C52(9)
#undef V4C52
    virtual void v40();
    virtual char VA4(int type, float fx, float fy, int a4, int a5);
    char pad_04[0x74 - 4];
    void** types_74;             // +0x74
};
class T4C52D0Gen { public: S4C3OwnerArray* Analyze_485620(); };
class T4C52D0Own { public: T4C52D0Gen* GetQuadtree_487370(void* type, int r, int a5, int one); };
MATCH_FUNC(0x4C52D0)
void RGE_RMM_Object_Generator::M_4C52D0(S4C3Row* row, int r, int a5, int pi)
{
    char used[4];
    used[0] = 0;
    used[1] = 0;
    used[2] = 0;
    used[3] = 0;
    if (!array_1c48)
        array_1c48 = ((T4C52D0Own*)obj_1c44)->GetQuadtree_487370(
            ((S4C52D0Player**)map_38->players_4c)[0]->types_74[0x53], r, a5, 1)->Analyze_485620();
    S4C52D0Player* pl = ((S4C52D0Player**)map_38->players_4c)[pi];
    S4C52D0Arr* arr = (S4C52D0Arr*)array_1c48;
    if (!arr || pi <= 0)
        return;
    S4C52D0Node* n = arr->items[pi].node;
    if (!n)
        return;
    do {
        if (n->on_04) {
            int x = n->x_08;
            int y = n->y_0c;
            int cnt = 0;
            for (;;) {
                float fy = y + g_61c588;
                cnt++;
                pl->VA4(row->type_00, x + g_61c588, fy, 0, 1);
                char more = 0;
                if (x < n->x2_10) {
                    x++;
                    more = 1;
                }
                if (n->y_0c > n->y2_14) {
                    if (y > n->y2_14) {
                        y--;
                        continue;
                    }
                } else if (y < n->y2_14) {
                    y++;
                    continue;
                }
                if (!more)
                    break;
            }
            if (cnt >= 4) {
                int k, type;
                float fx, fy;
                if (n->y_0c > n->y2_14) {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08 + g_61c598;
                    fy = (n->y_0c - n->y2_14) / 2 + n->y2_14 + g_61c598;
                    k = 0;
                    type = 0x29b;
                } else if (n->x_08 < n->x2_10 && n->y_0c < n->y2_14) {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08;
                    fy = (n->y2_14 - n->y_0c) / 2 + n->y_0c;
                    k = 1;
                    type = 0x293;
                } else if (n->x_08 < n->x2_10) {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08;
                    fy = (n->y2_14 - n->y_0c) / 2 + n->y_0c + g_61c588;
                    k = 2;
                    type = 0x40;
                } else {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08 + g_61c588;
                    fy = (n->y2_14 - n->y_0c) / 2 + n->y_0c;
                    k = 3;
                    type = 0x58;
                }
                if (!used[k]) {
                    used[k] = 1;
                    pl->VA4(type, fx, fy, 0, 1);
                }
            }
        }
        n = n->next_18;
    } while (n);
}
