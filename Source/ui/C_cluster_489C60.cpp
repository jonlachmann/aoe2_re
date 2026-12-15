#include "C_cluster_489C60.hpp"

extern double g_61c590;           // |d| epsilon (1e-7f)

// Copy a by-value vector into *d (gives the original's load-then-store copy).
static inline void CopyV(Vector3* d, Vector3 s) { *d = s; }

// 0x489C60 — p advanced along dir by (+0x6C + +0x78 * dt) * dt.
// WIP: only the fmul is scheduled early (orig loads dir and &tmp before the
// fmul by dt; ours right after the 0x489EE0 call). Tried inline/assignment
// expression forms, double temp (pushes via fstp [esp]), dt reuse.
// W4-03: `dt *= MultiplyAdd(...)` then `dt * *dir` gives the orig arg passing
// (fstp into dt's home, push) but the fmul still lands right after the call.
// W5-04: sched.sh: the fmul (p94) outranks `mov ecx,dir` (p90)/`lea` (p70) after the call;
// double m local, inline Step/Mul helpers, Vector3 temp for s * *dir: no change (6 lines).
WIP_FUNC(0x489C60)
Vector3 C_cluster_489C60::Advance_489C60(Vector3* p, Vector3* dir, float dt)
{
    Vector3 r;
    float s = (float)(MultiplyAdd_489EE0(speed_6c, accel_78, dt, (int)p) * dt);
    r = *p + s * *dir;
    return r;
}

// 0x489CD0 — flat unit direction from -> to (y dropped); same body as
// C_vt61CE24 0x4919E0 minus its a == b branch.
MATCH_FUNC(0x489CD0)
int C_cluster_489C60::Dir_489CD0(Vector3* from, Vector3* to, Vector3* out)
{
    CopyV(out, *to - *from);
    out->y = 0.0f;
    out->Normalize();
    return 1;
}

// 0x489D40 — signed turn angle from a2 to a1, optionally clamped to
// a3 * +0x9C; negative when the cross product points up.
MATCH_FUNC(0x489D40)
float C_cluster_489C60::Turn_489D40(Vector3* a1, Vector3* a2, float a3, int clamp)
{
    float ang = a2->Angle(*a1);
    float lim = a3 * angleScale_9c;
    if (clamp == 1 && ang > lim)
        ang = lim;
    Vector3 c;
    c = a2->Cross(*a1);
    if (c.y > 0.0f)
        return -ang;
    return ang;
}

// 0x489DD0 — 0 when a3 is no farther from a2 than a1 (flat distance);
// 2 when a1 is nearer a2 than a3 or a3 is within 0.1 of a2; else 1.
// WIP: only B's z*z differs (original fld B.z; fld st(0); fmulp, ours
// fld/fmul mem as for A). Tried term orders, (float)/double sqrt, dB local,
// cached bz, inline FlatR/FlatV helpers, early-return shape, permute --climb 5.
// W5-04: Sq() inline (float/double), (float) casts, double/float bx local, z*z first: no change.
WIP_FUNC(0x489DD0)
int C_cluster_489C60::Side_489DD0(Vector3* a1, Vector3* a2, Vector3* a3, int unused)
{
    Vector3 A, B, C;
    A = *a1 - *a2;
    B = *a1 - *a3;
    C = *a3 - *a2;
    float dA = (float)sqrt(A.x * A.x + A.z * A.z);
    float dC = C.Magnitude();
    if (dC > dA) {
        if (dA < (float)sqrt(B.x * B.x + B.z * B.z) || dC < 0.1f)
            return 2;
        return 1;
    }
    return 0;
}

// 0x489EE0 — factorA * factorB + addend; the fourth argument is unused.
MATCH_FUNC(0x489EE0)
double C_cluster_489C60::MultiplyAdd_489EE0(float addend, float factorA,
                                            float factorB, int unused)
{
    (void)unused;
    return factorA * factorB + addend;
}

// 0x489EF0 / 0x489F50 / 0x489FB0 — move along axis +0x40 / +0x4C / +0x58.
MATCH_FUNC(0x489EF0)
void C_cluster_489C60::Move_489EF0(float d)
{
    if (fabs(d) > g_61c590) {
        pos_34 += d * axis_40;
        Changed_98(0, 1);
    }
}

MATCH_FUNC(0x489F50)
void C_cluster_489C60::Move_489F50(float d)
{
    if (fabs(d) > g_61c590) {
        pos_34 += d * axis_4c;
        Changed_98(0, 1);
    }
}

MATCH_FUNC(0x489FB0)
void C_cluster_489C60::Move_489FB0(float d)
{
    if (fabs(d) > g_61c590) {
        pos_34 += d * axis_58;
        Changed_98(0, 1);
    }
}

// 0x48A010 — rotate axes +0x40/+0x58 about +0x4C and renormalise them.
MATCH_FUNC(0x48A010)
void C_cluster_489C60::Rotate_48A010(float angle)
{
    if (fabs(angle) > g_61c590) {
        Matrix3 m;
        m.Rotation_4875B0(angle, &axis_4c);
        axis_40 = m * axis_40;
        axis_58 = m * axis_58;
        axis_40.Normalize();
        axis_58.Normalize();
        Changed_98(0, 1);
    }
}

// 0x48A110 — save the frame (+0x04..+0xB7): the two 0x30-byte vector blocks,
// four 12-byte vectors, five floats, the +0xA8 order list (count, then each
// node via 0x4A6BF0 from the tail) and +0xAC/+0xB0/+0xB4.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
struct T48A110Node {
    char pad_00[4];
    T48A110Node* next_04;         // +0x04
    void Save_4A6BF0(int fd);
};
static inline T48A110Node* Nth48A110(T48A110Node* p, int k)
{
    for (; k > 0; k--)
        p = p->next_04;
    return p;
}
MATCH_FUNC(0x48A110)
void C_cluster_489C60::Save_48A110(int fd)
{
    char* b = (char*)this;
    sub_4BEBD0(fd, b + 0x04, 0x30);
    sub_4BEBD0(fd, b + 0x34, 0x30);
    sub_4BEBD0(fd, b + 0x64, 0xc);
    sub_4BEBD0(fd, b + 0x70, 0xc);
    sub_4BEBD0(fd, b + 0x7c, 0xc);
    sub_4BEBD0(fd, b + 0x88, 0xc);
    sub_4BEBD0(fd, b + 0x94, 4);
    sub_4BEBD0(fd, b + 0x98, 4);
    sub_4BEBD0(fd, b + 0x9c, 4);
    sub_4BEBD0(fd, b + 0xa0, 4);
    sub_4BEBD0(fd, b + 0xa4, 4);
    int n = 0;
    T48A110Node* p = *(T48A110Node**)(b + 0xa8);
    while (p) {
        p = p->next_04;
        n++;
    }
    sub_4BEBD0(fd, &n, 4);
    for (int i = 0; i < n; i++)
        Nth48A110(*(T48A110Node**)(b + 0xa8), n - i - 1)->Save_4A6BF0(fd);
    int v = *(int*)(b + 0xac);
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, b + 0xb0, 4);
    sub_4BEBD0(fd, b + 0xb4, 4);
}

// 0x48A260 — load counterpart of 0x48A110; the order list is rebuilt by
// pushing each new node (ctor 0x4A6930, load 0x4A6C90) on the head; +0xB4
// only from data version 10.6.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
class T48A260Node {
public:
    T48A260Node();                // 0x4A6930
    void Load_4A6C90(int fd);
    char pad_00[4];
    T48A260Node* next_04;         // +0x04
    char pad_08[0x34 - 0x08];
};
MATCH_FUNC(0x48A260)
void C_cluster_489C60::Load_48A260(int fd)
{
    char* b = (char*)this;
    sub_4BE980(fd, b + 0x04, 0x30);
    sub_4BE980(fd, b + 0x34, 0x30);
    sub_4BE980(fd, b + 0x64, 0xc);
    sub_4BE980(fd, b + 0x70, 0xc);
    sub_4BE980(fd, b + 0x7c, 0xc);
    sub_4BE980(fd, b + 0x88, 0xc);
    sub_4BE980(fd, b + 0x94, 4);
    sub_4BE980(fd, b + 0x98, 4);
    sub_4BE980(fd, b + 0x9c, 4);
    sub_4BE980(fd, b + 0xa0, 4);
    sub_4BE980(fd, b + 0xa4, 4);
    int n;
    T48A260Node* head = 0;
    sub_4BE980(fd, &n, 4);
    for (int i = 0; i < n; i++) {
        T48A260Node* p = new T48A260Node;
        if (!p)
            break;
        p->Load_4A6C90(fd);
        p->next_04 = head;
        head = p;
    }
    *(T48A260Node**)(b + 0xa8) = head;
    int v;
    sub_4BE980(fd, &v, 4);
    *(int*)(b + 0xac) = v;
    sub_4BE980(fd, b + 0xb0, 4);
    if (g_6611fc >= 10.6f)
        sub_4BE980(fd, b + 0xb4, 4);
    else
        *(int*)(b + 0xb4) = 0;
}
