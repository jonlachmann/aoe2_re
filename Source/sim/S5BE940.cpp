// S5BE940 — scenario trigger effect (methods 0x5BE8D0..0x5BEC40), moved out
// of free_sim.cpp. Layout and notes: sim/S5BE940.hpp.
#include "Function.hpp"
#include "sim/S5BE940.hpp"

extern void __cdecl sub_5F90B0(void* p);                 // free
extern void __cdecl sub_499C40(void** dst, char* src);   // replace heap string

extern double g_65dcf8;                                   // scenario file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write
extern void* __cdecl sub_5F8F60(int size);                 // operator new
extern void* __cdecl sub_5F8FF0(unsigned int num, int size); // calloc

// 0x5BDDB0 — ctor: field table, +0x08, no type / texts / units, fields -1.
MATCH_FUNC(0x5BDDB0)
S5BE940* S5BE940::Init_5BDDB0(int** table, int a2)
{
    array_0 = (S5BEItem**)table;
    field_4 = 0;
    field_6c = 0;
    field_70 = 0;
    field_8 = a2;
    field_68 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    return this;
}

#ifndef MATCHED_NATIVE   // guest file I/O / heap
// 0x5BDDF0 — load ctor: type, fields (16 before version 1.0+, else counted),
// the two texts and the unit list (one id before version 1.1).
MATCH_FUNC(0x5BDDF0)
S5BE940* S5BE940::Load_5BDDF0(int fd, int** table, int a3)
{
    array_0 = (S5BEItem**)table;
    field_8 = a3;
    field_4 = 0;
    field_6c = 0;
    field_70 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    sub_4BE980(fd, &field_4, 4);
    if (g_65dcf8 <= 1.0) {
        sub_4BE980(fd, (int*)this + 3, 0x40);
    } else {
        int n;
        sub_4BE980(fd, &n, 4);
        sub_4BE980(fd, (int*)this + 3, n * 4);
        for (; n < 0x17; n++)
            ((int*)this)[3 + n] = -1;
    }
    field_68 = 0;
    int len;
    sub_4BE980(fd, &len, 4);
    if (len > 0) {
        field_6c = (int)sub_5F8FF0(1, len);
        sub_4BE980(fd, (void*)field_6c, len);
    }
    sub_4BE980(fd, &len, 4);
    if (len > 0) {
        field_70 = (int)sub_5F8FF0(1, len);
        sub_4BE980(fd, (void*)field_70, len);
    }
    if (g_65dcf8 <= 1.1f) {
        if (field_1c > -1) {
            AddUnit_5BEA60(field_1c);
            field_1c = 1;
        }
    } else if (field_1c > 0) {
        field_68 = (int)sub_5F8F60(field_1c * 4);
        sub_4BE980(fd, (void*)field_68, field_1c * 4);
    }
    return this;
}

// 0x5BDF70 — free the two texts and the unit list.
MATCH_FUNC(0x5BDF70)
void S5BE940::Free_5BDF70()
{
    if (field_70)
        sub_5F90B0((void*)field_70);
    if (field_6c)
        sub_5F90B0((void*)field_6c);
    if (field_68)
        sub_5F90B0((void*)field_68);
}

// 0x5BDFB0 — save: type, field count 23 + fields, the texts (length incl.
// NUL, 0 = none) and the unit list.
// WIP: only the frame differs: VC6 puts n in fd's (enregistered) param
// home; the original gives it its own slot (push ecx). Tried 3 locals (8 bytes).
WIP_FUNC(0x5BDFB0)
void S5BE940::Save_5BDFB0(int fd)
{
    int n;
    sub_4BEBD0(fd, &field_4, 4);
    n = 0x17;
    sub_4BEBD0(fd, &n, 4);
    sub_4BEBD0(fd, (int*)this + 3, 0x5c);
    if (field_6c)
        n = strlen((char*)field_6c) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, (void*)field_6c, n);
    if (field_70)
        n = strlen((char*)field_70) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, (void*)field_70, n);
    if (field_68)
        sub_4BEBD0(fd, (void*)field_68, field_1c * 4);
}
#endif

// 0x5BE880 — reset: no type, all 23 int fields -1, free the two strings.
MATCH_FUNC(0x5BE880)
void S5BE940::Reset_5BE880()
{
    field_4 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    if (field_6c) {
        sub_5F90B0((void*)field_6c);
        field_6c = 0;
    }
    if (field_70) {
        sub_5F90B0((void*)field_70);
        field_70 = 0;
    }
    Clear_5BEA30();
}

MATCH_FUNC(0x5BE8D0)
void S5BE940::SetIndex_5BE8D0(int index)
{
    field_4 = index;
}

// 0x5BE8E0 — set int field index when the effect type uses it (the
// location / area / trigger / text slots have their own setters).
MATCH_FUNC(0x5BE8E0)
bool S5BE940::SetField_5BE8E0(int index, int v)
{
    S5BEItem* item = array_0[field_4];
    if (((unsigned char*)item)[index] == 0 || index == 4 || index == 0xe || index == 0xf
        || index == 0x10 || index == 0x11 || index == 0x12 || index == 0x13 || index == 0xb
        || index == 0xa)
        return false;
    ((int*)this)[(0xc / 4) + index] = v;
    return true;
}

MATCH_FUNC(0x5BE940)
bool S5BE940::Set_5BE940(int a, int b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_e == 0)
        return false;
    field_44 = a;
    field_48 = b;
    return true;
}

MATCH_FUNC(0x5BE970)
bool S5BE940::Set4_5BE970(int a, int b, int c, int d)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_10 == 0)
        return false;
    field_4c = a;
    field_50 = b;
    field_54 = c;
    field_58 = d;
    return true;
}

// 0x5BE9B0 / 0x5BE9F0 — set the message / sound text (+0x6C / +0x70) and
// its id (+0x34 / +0x38) when the type uses it.
MATCH_FUNC(0x5BE9B0)
bool S5BE940::SetText_5BE9B0(char* s, int v)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_a == 0)
        return false;
    sub_499C40((void**)&field_6c, s);
    field_34 = v;
    return true;
}

MATCH_FUNC(0x5BE9F0)
bool S5BE940::SetText2_5BE9F0(char* s, int v)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_b == 0)
        return false;
    sub_499C40((void**)&field_70, s);
    field_38 = v;
    return true;
}

// 0x5BEA30 — free the +0x68 unit list and reset its count (+0x1C = -1).
MATCH_FUNC(0x5BEA30)
void S5BE940::Clear_5BEA30()
{
    if (field_68)
        sub_5F90B0((void*)field_68);
    field_68 = 0;
    field_1c = -1;
}

// 0x5BEA60 — append a unit id (must exist in the world) to the +0x68 list.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
class T5BEA60World { public: void* GetObject_5EA420(int id); };
static inline T5BEA60World* W_5BEA60() { return (T5BEA60World*)g_6645c4->field_41c; }
MATCH_FUNC(0x5BEA60)
char S5BE940::AddUnit_5BEA60(int id)
{
    if (array_0[field_4]->flag_4 == 0)
        return 0;
    if (!W_5BEA60()->GetObject_5EA420(id))
        return 0;
    int n;
    if (field_1c < 1)
        n = 1;
    else
        n = field_1c + 1;
    int* a = (int*)sub_5F8F60(n * 4);
    if (field_68) {
        memcpy(a, (void*)field_68, field_1c * 4);
        sub_5F90B0((void*)field_68);
    }
    a[n - 1] = id;
    field_1c = n;
    field_68 = (int)a;
    return 1;
}
#endif

MATCH_FUNC(0x5BEB10)
bool S5BE940::Read_5BEB10(int index, int* out)
{
    S5BEItem* item = array_0[field_4];
    if (((unsigned char*)item)[index] == 0)
        return false;
    *out = ((int*)this)[(0xc / 4) + index];
    return true;
}

MATCH_FUNC(0x5BEB40)
bool S5BE940::GetBoth_5BEB40(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_e == 0)
        return false;
    *a = field_44;
    *b = field_48;
    return true;
}

MATCH_FUNC(0x5BEB70)
bool S5BE940::Get4_5BEB70(int* a, int* b, int* c, int* d)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_10 == 0)
        return false;
    *a = field_4c;
    *b = field_50;
    *c = field_54;
    *d = field_58;
    return true;
}

MATCH_FUNC(0x5BEBB0)
bool S5BE940::GetFlags_5BEBB0(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_a == 0)
        return false;
    *a = field_6c;
    *b = field_34;
    return true;
}

MATCH_FUNC(0x5BEBE0)
bool S5BE940::Get2_5BEBE0(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_b == 0)
        return false;
    *a = field_70;
    *b = field_38;
    return true;
}

MATCH_FUNC(0x5BEC10)
bool S5BE940::GetFlag4_5BEC10(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_4 == 0)
        return false;
    *a = field_68;
    *b = field_1c;
    return true;
}

MATCH_FUNC(0x5BEC40)
void S5BE940::Adjust_5BEC40(int limit)
{
    if (field_4 == 8 || field_4 == 9) {
        if (field_40 == limit)
            field_40 = -1;
        int value = field_40;
        if (value > limit)
            field_40 = value - 1;
    }
}

// 0x5BEC70 — validate the effect: a type is set, unused fields are reset to
// -1 (and the +0x6C / +0x70 texts freed), required fields set (the texts count
// for fields 10/11); with a world, field 4 resolves the +0x68 unit list,
// field 5 an object, 7/8 players, 14/15 lie inside the map. Area effects
// (row byte 4) without explicit units collect them from player 1's two unit
// lists (0x49AC80). Hands back units / count / object / players.
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
#include "engine-late/T5E5CF0Map.hpp"
#include "ui/C_cluster_49A240.hpp"
extern void __cdecl sub_5F90B0(void* p);
// local view kept: the player's +0x78 / +0x7C unit lists (T5E5CF0Player is TU-local in engine-late)
class T5BEC70Player { public: char pad_00[0x78]; C_cluster_49A240* list_78; C_cluster_49A240* list_7c; };
#define F_5BEC70(i) (((int*)((char*)this + 0xc))[i])
// WIP: structure matches; VC6 rotates the registers (ours ebx=0/ebp=n/edi=i, original
// edi=0/ebx=n/ebp=i), so the frame slots shift, and it moves the i==11 test of
// the v==-1 branch out of line. Tried ternary / nested-if / goto forms.
WIP_FUNC(0x5BEC70)
char S5BE940::Valid_5BEC70(C_vt62D238* world, C_vt61CE24** units, int* count, C_vt61CE24** obj,
                           T5E5CF0Player** player1, T5E5CF0Player** player2)
{
    C_vt61CE24* o = 0;
    T5E5CF0Player* p1 = 0;
    T5E5CF0Player* p2 = 0;
    char optional = 0;
    int set = 0;
    int n = 0;
    if (field_4 == 0)
        return 0;
    for (int i = 0; i < 0x17; i++) {
        char used = ((char*)array_0[field_4])[i];
        if (used) {
            int v = F_5BEC70(i);
            if (v == -1) {
                if (i == 10) {
                    if (field_6c == 0)
                        goto unset;
                } else if (i == 11) {
                    if (field_70 == 0)
                        goto unset;
                } else {
unset:
                    if (used != 2)
                        return 0;
                    continue;
                }
            }
            if (used == 2) {
                optional = 1;
                set++;
            }
            if (world) {
                switch (i) {
                case 4:
                    if (v > 0) {
                        C_vt61CE24** out = units + n;
                        char found;
                        int j = 0;
                        do {
                            found = 0;
                            C_vt61CE24* u = world->GetObject_5EA420(((int*)field_68)[j]);
                            if (u) {
                                if (units)
                                    *out = u;
                                found = 1;
                                n++;
                                out++;
                            }
                            j++;
                        } while (j < F_5BEC70(i));
                        if (!found)
                            return 0;
                    }
                    break;
                case 5:
                    o = world->GetObject_5EA420(v);
                    if (o == 0)
                        return 0;
                    break;
                case 7:
                    if (world->player_count_48 <= v)
                        return 0;
                    p1 = world->players_4c[v];
                    break;
                case 8:
                    if (world->player_count_48 <= v)
                        return 0;
                    p2 = world->players_4c[v];
                    break;
                case 14:
                    if (v >= world->map_34->width_8)
                        return 0;
                    break;
                case 15:
                    if (v >= world->map_34->height_c)
                        return 0;
                    break;
                }
            }
        } else {
            F_5BEC70(i) = -1;
            if (i == 10) {
                if (field_6c) {
                    sub_5F90B0((void*)field_6c);
                    field_6c = 0;
                }
            } else if (i == 11) {
                if (field_70) {
                    sub_5F90B0((void*)field_70);
                    field_70 = 0;
                }
            }
        }
    }
    if (optional && set == 0)
        return 0;
    if (obj)
        *obj = o;
    if (player1)
        *player1 = p1;
    if (player2)
        *player2 = p2;
    if (array_0[field_4]->flag_4 && n == 0 && units && player1) {
        T5BEC70Player* pl = (T5BEC70Player*)*player1;
        n = pl->list_78->Collect_49AC80(field_24, field_5c, 2, field_4c, field_50, field_54, field_58,
                                        field_60, units);
        n += pl->list_7c->Collect_49AC80(field_24, field_5c, 2, field_4c, field_50, field_54, field_58,
                                         field_60, units + n);
    }
    if (count)
        *count = n;
    return 1;
}
#undef F_5BEC70
#endif
