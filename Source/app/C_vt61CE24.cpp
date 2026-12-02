#include "C_vt61CE24.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;
extern void __stdcall sub_48CB50(int a1);
extern void __stdcall sub_48C860(void* a1);
extern void __cdecl sub_4BEBD0(void* a1, void* a2, int a3);
extern int g_66e3e8;     // world up axis (Vector3) used by 0x48F6A0
extern float g_61d998;   // 1e-7 epsilon

MATCH_FUNC(0x4079B0)
int C_vt61CE24::M_4079B0()
{
    if (this->field_10 != 0)
    {
        if (((T52B460Target*)this->field_08)->Method_52B460((int)this->field_10) <= this->field_40)
            return 1;
        return 0;
    }
    if (((T52B460Target*)this->field_08)->Method_52B510((int)this->field_20, (int)this->field_24, this->field_28) <= this->field_40)
        return 1;
    return 0;
}

MATCH_FUNC(0x407B50)
void C_vt61CE24::M_407B50(void* a1)
{
    int x = (int)this->field_3C;
    int y = (int)this->field_38;
    ((T5DDB50Target*)*(void**)((char*)a1 + 0x88))->Hook_5DDB50(y, x);
}

MATCH_FUNC(0x407FD0)
void C_vt61CE24::M_407FD0(void* a1)
{
    sub_48C860(a1);
    sub_4BEBD0(a1, &this->byte_12c, 1);
    sub_4BEBD0(a1, &this->byte_134, 1);
    ((T4058C0Target*)this->field_130)->Method_405880(a1);
}

MATCH_FUNC(0x407E30)
void C_vt61CE24::M_407E30()
{
    if (this->field_130 != 0)
        this->field_130->Clear_4058C0();
    this->Hook_526CA0();
}

MATCH_FUNC(0x407FB0)
void C_vt61CE24::M_407FB0()
{
    this->Hook_529AF0();
    this->field_130->Clear_405860();
}

MATCH_FUNC(0x408010)
void C_vt61CE24::M_408010(int a1)
{
    sub_48CB50(a1);
    this->field_130->Clear_4058C0();
}

MATCH_FUNC(0x408030)
void C_vt61CE24::M_408030()
{
    this->field_130->Clear_4058C0();
    this->Hook_52A990();
}

MATCH_FUNC(0x407E80)
int C_vt61CE24::M_407E80(int a1, int a2, int a3, int a4, int a5)
{
    this->Hook_48C330(a1, a2, a3, a4, a5);
    this->byte_4e = 0x28;
    this->byte_12c = 0;
    this->field_130 = (T4058C0Target*)this->Vat_32C();
    this->byte_134 = 0;
    return 1;
}

MATCH_FUNC(0x408060)
void C_vt61CE24::M_408060(void* a1, int a2, int a3, int a4)
{
    if (a1 != (void*)this)
    {
        Vat_308(a1, a2, a3, a4, 0, -1);
        this->byte_134++;
    }
}

MATCH_FUNC(0x407E50)
void C_vt61CE24::M_407E50(int a1, int a2, int a3, int a4, int a5)
{
    this->Hook_48C240(a1, a2, a3, a4, a5);
    this->byte_12c = 0;
}

MATCH_FUNC(0x407B30)
bool C_vt61CE24::M_407B30()
{
    return false;
}

MATCH_FUNC(0x407B40)
int C_vt61CE24::M_407B40()
{
    return 0;
}

MATCH_FUNC(0x407B80)
int C_vt61CE24::M_407B80(int unused)
{
    (void)unused;
    return 0;
}

MATCH_FUNC(0x407B90)
float C_vt61CE24::Get_407B90(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x407BA0)
int C_vt61CE24::M_407BA0()
{
    return -1;
}

MATCH_FUNC(0x407BB0)
float C_vt61CE24::Get_407BB0()
{
    return g_61c5a8;
}

MATCH_FUNC(0x407BC0)
bool C_vt61CE24::M_407BC0(int unused)
{
    (void)unused;
    return false;
}

MATCH_FUNC(0x407BD0)
bool C_vt61CE24::M_407BD0(int unused)
{
    (void)unused;
    return true;
}

MATCH_FUNC(0x407BE0)
bool C_vt61CE24::M_407BE0()
{
    return true;
}

MATCH_FUNC(0x407BF0)
void C_vt61CE24::M_407BF0(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

MATCH_FUNC(0x407C30)
int C_vt61CE24::M_407C30(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 0;
}

MATCH_FUNC(0x407C50)
void C_vt61CE24::M_407C50(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x407C60)
int C_vt61CE24::M_407C60(int unused)
{
    (void)unused;
    return -1;
}

MATCH_FUNC(0x407C70)
float C_vt61CE24::Get_407C70()
{
    return *(float*)((char*)this + 0xa4);
}

MATCH_FUNC(0x407C80)
float C_vt61CE24::Get_407C80()
{
    return *(float*)((char*)this + 0xb8);
}

MATCH_FUNC(0x407C90)
void C_vt61CE24::Set_407C90()
{
    *(int*)((char*)this + 0xdc) = 0x0;
}

MATCH_FUNC(0x407CA0)
int C_vt61CE24::Get_407CA0()
{
    return *(int*)((char*)this + 0xdc);
}

MATCH_FUNC(0x407CB0)
S407CB0Vec3 C_vt61CE24::CopyE4_407CB0()
{
    return vec_E4;
}

MATCH_FUNC(0x407CE0)
int C_vt61CE24::Get_407CE0()
{
    return *(int*)((char*)this + 0x108);
}

MATCH_FUNC(0x407CF0)
int C_vt61CE24::Get_407CF0()
{
    return *(int*)((char*)this + 0x114);
}

MATCH_FUNC(0x407D00)
S407CB0Vec3 C_vt61CE24::CopyF0_407D00()
{
    return vec_F0;
}

MATCH_FUNC(0x408650)
void C_vt61CE24::M_408650(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x408660)
void C_vt61CE24::Wrap_408660()
{
    ((S408660Target*)field_08)->Vat_30(field_0C);
}

MATCH_FUNC(0x408670)
void C_vt61CE24::Wrap_408670()
{
    ((S408660Target*)field_08)->Vat_34(field_0C);
}

MATCH_FUNC(0x408BC0)
float C_vt61CE24::Get_408BC0()
{
    return *(float*)((char*)field_08 + 0x100);
}

MATCH_FUNC(0x41A0A0)
float C_vt61CE24::Get_41A0A0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return g_61c584;
}

MATCH_FUNC(0x41A410)
char C_vt61CE24::Dec_41A410(int unused)
{
    (void)unused;
    unsigned char result = this->field_4F;
    if (result > 0) {
        result = --result;
        this->field_4F = result;
    }
    return (char)result;
}

MATCH_FUNC(0x4747F0)
float C_vt61CE24::Get_4747F0(int unused)
{
    (void)unused;
    return g_61c584;
}

MATCH_FUNC(0x474800)
float C_vt61CE24::Get_474800()
{
    return g_61c584;
}

MATCH_FUNC(0x48CB90)
unsigned char C_vt61CE24::M_48CB90()
{
    if (field_A4 > g_61C584)
        return 1;
    return 0;
}

MATCH_FUNC(0x48CBB0)
void C_vt61CE24::Set_48CBB0()
{
    *(int*)((char*)this + 0xa4) = 0x0;
}

#define UNIT ((T48CF00Unit*)field_08)
#define OWNER ((T48CF00Owner*)field_0C)

// Move override: lay a trail of effects (mode 1: one at the old spot, mode 2:
// one every field_dc along the path, carrying the remainder in field_A8),
// keep the unit inside the map border, call the base move, then play the
// terrain footstep sounds when the tile's terrain changes or the unit crosses
// a sound-grid cell, and remember the last position in vec_E4 (x, z, y).
// Remaining diff: the int temp of (float)n lands in fn's slot ([1c]) instead
// of pz's ([28]), and from the same-terrain block on the scratch registers are
// rotated (eax/ecx/edx), costing one byte; statement-order and CSE variants
// fix one or the other, not both.
WIP_FUNC(0x48CF00)
float C_vt61CE24::SetLocation_48CF00(float x, float y, float z)
{
    if (UNIT->field_d8 != 0 && field_1C != 0 && UNIT->field_d6 != -1) {
        T48CF00Graphic* g = OWNER->field_74[UNIT->field_d6];
        if (g != 0) {
                switch (UNIT->field_d8) {
                case 1:
                    OWNER->field_8c->field_70->Add_524420(g->field_18, field_38, field_3C, field_40, byte_35, 0, -1);
                    break;
                case 2: {
                    float dx = x - field_38;
                    float dy = y - field_3C;
                    float dz = z - field_40;
                    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz) + field_A8;
                    short n = (short)(dist / UNIT->field_dc);
                    if (n > 0) {
                        float px = field_38;
                        float py = field_3C;
                        float pz = field_40;
                        int i = n;
                        float fn = (float)n;
                        dx = dx / fn;
                        dy = dy / fn;
                        dz = dz / fn;
                        do {
                            OWNER->field_8c->field_70->Add_524420(g->field_18, px, py, pz, byte_35, 0, -1);
                            px += dx;
                            py += dy;
                            pz += dz;
                        } while (--i);
                        field_A8 = dist - fn * UNIT->field_dc;
                    } else {
                        field_A8 = dist + field_A8;
                    }
                    break;
                }
                }
            }
    }

    float ox = field_38;
    float oy = field_3C;
    float oz = field_40;
    T48CF00Tile* oldTile = field_1C;
    char oldC0 = field_C0;
    if (Vat_118() > 0.0000001f) {
        float w;
        float lox = UNIT->field_34 + 0.01f;
        if (x < lox) {
            x = lox;
        } else {
            w = (float)OWNER->field_8c->field_34->field_08;
            if (x > w - lox)
                x = w - UNIT->field_34 - 0.01f;
        }
        float loy = UNIT->field_38 + 0.01f;
        if (y < loy) {
            y = loy;
        } else {
            w = (float)OWNER->field_8c->field_34->field_08;
            if (y > w - loy)
                y = w - UNIT->field_38 - 0.01f;
        }
    }
    float result = SetLocation_529E50(x, y, z);

    short st = UNIT->field_6e;
    if (st >= 0 && field_1C != 0) {
        unsigned char newT = field_1C->field_05;
        T48CF00Sound* snd = OWNER->field_8c->field_64[st];
        unsigned char oldT = oldTile ? oldTile->field_05 : 0xFF;
        if (oldC0 && oldTile) {
            if (field_C0) {
                if (oldT != newT) {
                    int s = snd[newT].field_04;
                    if (s > 0)
                        OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], field_38, field_3C, field_40, byte_35, 8, -1);
                    snd += oldT;
                    if (snd->field_00 > 0)
                        OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[snd->field_04], ox, oy, oz, byte_35, 8, -1);
                } else {
                    T48CF00Sound* e = &snd[newT];
                    int s = e->field_08;
                    if (s > 0) {
                        float scale = (float)e->field_0c;
                        if ((int)(field_38 * scale) != (int)(ox * scale) || (int)(field_3C * scale) != (int)(oy * scale))
                            OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], field_38, field_3C, field_40, byte_35, 0, -1);
                    }
                }
            } else {
                int s = snd[oldT].field_00;
                if (s > 0)
                    OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], ox, oy, oz, byte_35, 8, -1);
            }
        } else if (field_C0 && oldTile) {
            int s = snd[newT].field_04;
            if (s > 0)
                OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], field_38, field_3C, field_40, byte_35, 8, -1);
        }
    }

    if (fabs(field_38 - vec_E4.x) > 0.0000001f || fabs(field_3C - vec_E4.z) > 0.0000001f || fabs(field_40 - vec_E4.y) > 0.0000001f) {
        field_114 = OWNER->field_8c->field_10;
        vec_E4.x = field_38;
        vec_E4.y = field_40;
        vec_E4.z = field_3C;
    }
    return result;
}

#undef UNIT
#undef OWNER

MATCH_FUNC(0x48E2D0)
double C_vt61CE24::Get_48E2D0()
{
    int* v1 = (int*)this->field_10;
    if (v1 && *(float*)((char*)v1 + 100) > 0.0)
        return *(float*)((char*)this->field_08 + 196) * *(float*)((char*)v1 + 100);
    else
        return *(float*)((char*)this->field_08 + 196);
}

MATCH_FUNC(0x48E330)
void C_vt61CE24::SetByte_48E330(unsigned char v)
{
    *(unsigned char*)((char*)this + 0xd4) = v;
}

MATCH_FUNC(0x48E340)
int C_vt61CE24::Get_48E340(int index)
{
    if (index < 0 || index >= this->count)
        return 0;
    else
        return (int)this->records + 12 * index;
}

MATCH_FUNC(0x48F470)
float C_vt61CE24::M_48F470()
{
    if (field_110 != 0)
        return *(float*)((char*)field_110 + 8);
    return g_61C584;
}

MATCH_FUNC(0x48F520)
float C_vt61CE24::M_48F520()
{
    if (field_110 != 0)
        return *(float*)((char*)field_110 + 0x14);
    return g_61C584;
}

// Rotate both direction vectors about the up axis, renormalize, and set the
// facing step (2*pi / frame count) for the current facing index.
MATCH_FUNC(0x48F6A0)
void C_vt61CE24::Rotate_48F6A0(float angle)
{
    Matrix3 rot;
    rot.Rotation_4875B0(angle, (Vector3*)&g_66e3e8);
    vec_F0 = rot * vec_F0;
    vec_FC = rot * vec_FC;
    vec_F0.Normalize();
    vec_FC.Normalize();
    Vat_25C(&vec_F0, (Vector3*)&g_66e3e8);
    int n;
    T48F6A0Sub* sub = (T48F6A0Sub*)field_10;
    if (sub != 0 && sub->f60 > 8)
        n = sub->f60;
    else
        n = 8;
    if (byte_35 >= n) {
        field_B8 = 0.0f;
        return;
    }
    field_B8 = (byte_35 + 1) * (6.2831855f / n);
}

MATCH_FUNC(0x48F950)
void C_vt61CE24::M_48F950(int v)
{
    char* p = (char*)field_108;
    if (p != 0)
        *(int*)(p + 0x28) = v;
}

MATCH_FUNC(0x48F970)
int C_vt61CE24::Get_48F970()
{
    return *(int*)((char*)this + 0x4);
}

MATCH_FUNC(0x4919A0)
double C_vt61CE24::Get_4919A0(int unused)
{
    (void)unused;
    int* v2 = (int*)this->field_10;
    if (v2 && *(float*)((char*)v2 + 100) > 0.0)
        return *(float*)((char*)this->field_08 + 196) * *(float*)((char*)v2 + 100);
    else
        return *(float*)((char*)this->field_08 + 196);
}

// Where does c lie relative to segment a-b: 1 = at a (or a==c), 2 = past b
// from a's side within reach, 0 = farther from b than a is. Modes 3/4 compare
// in the ground plane (y dropped).
MATCH_FUNC(0x491B50)
int C_vt61CE24::Classify_491B50(Vector3* a, Vector3* b, Vector3* c)
{
    Vector3 ab, ac, cb;
    ab = *a - *b;
    ac = *a - *c;
    cb = *c - *b;
    if (IsMode_52C620(3) || IsMode_52C620(4)) {
        ab.y = 0.0f;
        ac.y = 0.0f;
    }
    float lab = ab.Magnitude();
    float lac = ac.Magnitude();
    if (lac < g_61d998)
        return 1;
    float lcb = cb.Magnitude();
    if (lcb > lab) {
        if (lab < lac)
            return 2;
        return 1;
    }
    return 0;
}

// Unit type at [this+0x08]: slots +0x40/+0x44 give the min/max speed on a
// terrain id.
class T491CF0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual float MinSpeed(int terrain);   // +0x40
    virtual float MaxSpeed(int terrain);   // +0x44
};

// Pick the move speed toward target: the terrain's minimum with no movement
// record; the maximum in mode 1 (and reset +0x274); otherwise the maximum
// when one turning step along vec_FC (side chosen by the cross product with
// the facing) already lands within speed of the target, else the minimum
// when the record's height is below the terrain height. t is unused.
MATCH_FUNC(0x491CF0)
int C_vt61CE24::UpdateSpeed_491CF0(Vector3* target, float t, int mode)
{
    float lo = ((T491CF0Unit*)field_08)->MinSpeed(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    float hi = ((T491CF0Unit*)field_08)->MaxSpeed(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    if (field_110 == 0) {
        Vat_27C(lo);
        return 1;
    }
    float h = Vat_2A8(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    Vector3 d;
    d = *target - vec_E4;
    Vector3 dir = d;
    dir.Normalize();
    float ang = vec_F0.Angle(dir);
    float speed = Vat_2B8();
    if (mode == 1) {
        Vat_27C(hi);
        Vat_274(0);
        return 1;
    }
    if (((TPath492040*)field_110)->pos.z > g_61C584 && fabs(ang) > 0.0000001f) {
        Vector3 c;
        c = dir.Cross(vec_F0);
        Vector3 u = vec_FC;
        if (c.y > g_61C584)
            u = -u;
        u.x *= speed;
        u.y *= speed;
        u.z *= speed;
        const Vector3& e = vec_E4;
        u.x += e.x;
        u.y += e.y;
        u.z += e.z;
        Vector3 r;
        r = *target - u;
        if (r.Magnitude() < speed) {
            Vat_27C(hi);
            return 1;
        }
    }
    if (((TPath492040*)field_110)->pos.z < h)
        Vat_27C(lo);
    return 1;
}

// Position after t along the movement record, clamped to the terrain height
// at the current tile, then advanced along dir.
MATCH_FUNC(0x492040)
Vector3 C_vt61CE24::Project_492040(Vector3* dir, float t)
{
    if (field_110 == 0)
        return vec_E4;
    Vector3 p;
    p = ((TPath492040*)field_110)->pos + t * ((TPath492040*)field_110)->vel;
    float h = Vat_2A8(((TOwner492040*)field_0C)->world->map->rows[(int)vec_E4.z][(int)vec_E4.x].f5);
    if (p.z > h || p.z <= 0.0f)
        p.z = h;
    Vector3 r;
    r = vec_E4 + (p.z * t) * *dir;
    return r;
}

MATCH_FUNC(0x4921B0)
int C_vt61CE24::UseCC_4921B0()
{
    int* p = ((S492100Sub*)field_08)->field_cc;
    if (p != 0) {
        Vat_40(p);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4921D0)
int C_vt61CE24::UseC8_4921D0()
{
    int* p = ((S492100Sub*)field_08)->field_c8;
    if (p != 0) {
        Vat_40(p);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4921F0)
int C_vt61CE24::M_4921F0()
{
    char* q = ((T4921F0*)field_08)->field_18;
    if (q != 0) {
        Vat_40(q);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x52A440)
void C_vt61CE24::M_52A440(int v)
{
    if (field_18 != 0)
        ((T41A820*)field_18)->Other_41A820(v);
}

MATCH_FUNC(0x52AE20)
bool C_vt61CE24::Less_52AE20()
{
    if (Value() < ((S52AE20B*)field_08)->field_30)
        return true;
    return false;
}

MATCH_FUNC(0x52B330)
void C_vt61CE24::Set_52B330(unsigned short a, int b)
{
    field_4C = a;
    field_44 = b;
}

MATCH_FUNC(0x52BC80)
char C_vt61CE24::Get_52BC80()
{
    return *(char*)((char*)this + 0x76);
}

MATCH_FUNC(0x52BC90)
void C_vt61CE24::SetByte_52BC90(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x76) = v;
}

MATCH_FUNC(0x52C6A0)
int C_vt61CE24::Get_52C6A0()
{
    int* result = (int*)this->field_24;
    if (!result)
        return (int)result;
    return *(int*)((char*)result + 4);
}

MATCH_FUNC(0x52AF30)
void C_vt61CE24::M_52AF30()
{
    T52AF30Sub* sub = field_20;
    if (sub)
        sub->Vat_EC(this);
}

MATCH_FUNC(0x48D470)
void C_vt61CE24::M_48D470(void* p)
{
    *(void**)((char*)this + 0xb8) = p;
    Vat_2F4();
}
