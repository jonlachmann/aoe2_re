#include "C_cluster_423AC0.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"

extern "C" void sub_5FDFB5(int a1, int a2, int a3);
extern "C" int sub_5FE04F(int a1, void* a2, int a3);
extern "C" void sub_5FDA2B(int a1);
extern "C" int sub_5FDADE(int fh, void* buf, int n);
extern "C" int sub_5FDFA4(int fh);
extern "C" int sub_5FD11E(char* buf, const char* fmt, void* args);
extern "C" void sub_5FE314(int fh);
extern "C" void* sub_5F8FF0(int n, int size);
extern "C" void sub_5F90B0(void* p);

// 0x423A70 — constructor of this 0x54C object (new'd into the comm object's
// +0x1610 by 0x425750). Still the raw S423A70 view: app/C_vt61DF78.cpp and
// free_game.cpp call it under that name.
// S423A70: game/C_cluster_423AC0.hpp
MATCH_FUNC(0x423A70)
S423A70* S423A70::Init_423A70()
{
    field_4 = 0;
    field_0 = 0;
    field_8 = -1;
    field_14 = 0;
    field_1c = -1;
    field_524 = 0;
    field_420 = 0;
    field_540 = 0;
    field_52c = 1;
    field_53c = 1;
    field_528 = 1;
    field_530 = 0;
    field_548 = 0;
    return this;
}


MATCH_FUNC(0x423AC0)
void C_cluster_423AC0::M_423AC0()
{
    this->M_4241B0();
    this->M_4242F0();
    field_14 = 0;
    field_524 = 0;
}

// 0x423AE0 — write the recording header: patch the old tail offset, then
// version, the +0x524 flag, the player, a game value, the +0x18 byte and the
// sizes of the two scenario files (0; -1 on a short write).
struct FindData_423AE0 {
    int attrs;                    // +0x00
    int times[6];                 // +0x04
    unsigned size_hi;             // +0x1C
    unsigned size_lo;             // +0x20
    char rest[0x140 - 0x24];
};
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* name, FindData_423AE0* data);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* h);
extern char g_61E1E0[];
extern char* g_772778;
extern char g_64DB34[];
MATCH_FUNC(0x423AE0)
int C_cluster_423AC0::M_423AE0()
{
    int player;
    int value;
    FindData_423AE0 fd;
    int zero;
    sub_5FDFB5(field_8, 0, 2);
    int pos = sub_5FDFA4(field_8);
    sub_5FDFB5(field_8, 0, 0);
    zero = 0;
    sub_5FE04F(field_8, &zero, 4);
    field_544 = pos;
    sub_5FDFB5(field_8, pos, 0);
    if (sub_5FE04F(field_8, g_61E1E0, 4) <= 0) {
        M_4241B0();
        return -1;
    }
    field_524 = g_6645c4->Get9AA_4217C0() != 0;
    if (sub_5FE04F(field_8, &field_524, 4) <= 0) {
        M_4241B0();
        return -1;
    }
    C_vt62D238* w = g_6645c4->field_41c;
    player = w ? w->curr_player_94 : 0;
    field_534 = player;
    if (sub_5FE04F(field_8, &player, 4) <= 0) {
        M_4241B0();
        return -1;
    }
    value = g_6645c4->Get_5BAD50();
    if (sub_5FE04F(field_8, &value, 4) <= 0) {
        M_4241B0();
        return -1;
    }
    field_14 = 0;
    field_18 = (unsigned char)g_6645c4->M_422180((int)g_64DB34);
    if (sub_5FE04F(field_8, &field_18, 4) <= 0)
        return -1;
    field_c = 500;
    field_10 = 500;
    void* h = FindFirstFileA(g_772778, &fd);
    if (h != (void*)-1) {
        if (sub_5FE04F(field_8, &fd.size_lo, 4) <= 0) {
            FindClose(h);
            return -1;
        }
        if (sub_5FE04F(field_8, &fd.size_hi, 4) <= 0) {
            FindClose(h);
            return -1;
        }
        FindClose(h);
    }
    char* name = (char*)g_6645c4->field_24 + 0x1f8;
    void* h2 = FindFirstFileA(name, &fd);
    if (h2 != (void*)-1) {
        if (sub_5FE04F(field_8, &fd.size_lo, 4) <= 0) {
            FindClose(h2);
            return -1;
        }
        if (sub_5FE04F(field_8, &fd.size_hi, 4) <= 0) {
            FindClose(h2);
            return -1;
        }
        FindClose(h2);
    }
    return 1;
}

// 0x423D70 — read the recording header back (inverse of 0x423AE0); 5 when
// a scenario file's size differs and 0x422180 does not accept it, -1 on a
// short read, else 1.
extern char g_64DB60[];
extern char g_64DB50[];
extern char g_64DB40[];
MATCH_FUNC(0x423D70)
int C_cluster_423AC0::M_423D70()
{
    int tail;
    int mode;
    int player;
    FindData_423AE0 saved;
    FindData_423AE0 fd;
    int changed = 0;
    field_538 = 0;
    sub_5FDFB5(field_8, 0, 0);
    tail = 0;
    sub_5FDADE(field_8, &tail, 4);
    if (tail == 0)
        return -1;
    sub_5FDFB5(field_8, tail, 0);
    if (sub_5FDADE(field_8, &field_10, 4) <= 0)
        return -1;
    if (sub_5FDADE(field_8, &field_524, 4) <= 0)
        return -1;
    if (g_6645c4->M_422180((int)g_64DB60))
        field_538 = 1;
    if (sub_5FDADE(field_8, &player, 4) <= 0) {
        M_4241B0();
        return -1;
    }
    field_534 = player;
    if (sub_5FDADE(field_8, &mode, 4) <= 0) {
        M_4241B0();
        return -1;
    }
    field_540 = mode;
    field_14 = 0;
    if (sub_5FDADE(field_8, &field_18, 4) <= 0)
        return -1;
    void* h = FindFirstFileA(g_772778, &fd);
    if (h != (void*)-1) {
        if (sub_5FDADE(field_8, &saved.size_lo, 4) <= 0) {
            FindClose(h);
            return -1;
        }
        if (fd.size_lo != saved.size_lo)
            changed = 1;
        if (sub_5FDADE(field_8, &saved.size_hi, 4) <= 0) {
            FindClose(h);
            return -1;
        }
        if (fd.size_hi != saved.size_hi)
            changed = 1;
        FindClose(h);
        if (changed && !g_6645c4->M_422180((int)g_64DB50))
            return 5;
    }
    char* name = (char*)g_6645c4->field_24 + 0x1f8;
    h = FindFirstFileA(name, &fd);
    if (h != (void*)-1) {
        if (sub_5FDADE(field_8, &saved.size_lo, 4) <= 0) {
            FindClose(h);
            return -1;
        }
        if (fd.size_lo != saved.size_lo)
            changed = 1;
        if (sub_5FDADE(field_8, &saved.size_hi, 4) <= 0) {
            FindClose(h);
            return -1;
        }
        if (fd.size_hi != saved.size_hi)
            changed = 1;
        FindClose(h);
        if (changed && !g_6645c4->M_422180((int)g_64DB50))
            return 5;
    }
    field_c = field_10;
    if (field_524 == 2) {
        field_524 = 1;
        if (!g_6645c4->M_422180((int)g_64DB40))
            field_538 = 1;
        if (sub_5FDADE(field_8, &field_c, 4) <= 0)
            return -1;
    } else if (field_524 == 3) {
        field_524 = 0;
        if (!g_6645c4->M_422180((int)g_64DB40))
            field_538 = 1;
        if (sub_5FDADE(field_8, &field_c, 4) <= 0)
            return -1;
    }
    return 1;
}

// 0x4240E0 — close both streams and the +0x1C log file.
MATCH_FUNC(0x4240E0)
void C_cluster_423AC0::M_4240E0()
{
    this->M_4241B0();
    this->M_4242F0();
    if (field_1c != -1)
    {
        sub_5FDA2B(field_1c);
        field_1c = -1;
    }
}

// 0x424110 — open `name` for recording (O_WRONLY|O_CREAT... 0x8001, 0x180)
// after closing any open stream, write the header (0x423AE0), keep the name
// at +0x420 and enter mode 2; 0 on failure.
extern "C" int sub_5FDCD4(const char* name, int flags, int mode);
MATCH_FUNC(0x424110)
int C_cluster_423AC0::M_424110(char* name)
{
    if (field_0 > 0 || field_4 > 0)
    {
        this->M_4241B0();
        this->M_4242F0();
    }
    field_8 = sub_5FDCD4(name, 0x8001, 0x180);
    if (field_8 == -1)
    {
        this->M_4241B0();
        return 0;
    }
    if (!this->M_423AE0())
    {
        this->M_4241B0();
        return 0;
    }
    strcpy(text_420, name);
    field_0 = 2;
    return 1;
}

MATCH_FUNC(0x4241B0)
void C_cluster_423AC0::M_4241B0()
{
    if (field_8 >= 0) {
        sub_5FDFB5(field_8, 0, 0);
        sub_5FE04F(field_8, &field_544, 4);
        sub_5FDA2B(field_8);
    }
    field_8 = -1;
    field_0 = 0;
}

MATCH_FUNC(0x424200)
void __cdecl Log_424200(C_cluster_423AC0* s, const char* fmt, ...)
{
    if (s->field_1c != -1) {
        int n = sub_5FD11E(s->buf_20, fmt, (char*)&fmt + 4);
        sub_5FE04F(s->field_1c, s->buf_20, n);
        sub_5FE314(s->field_1c);
    }
}

// 0x424240 — open `name` for playback (O_RDONLY|O_BINARY), read the header
// (0x423D70), keep the name at +0x420, enter mode 2 and log it.
extern char g_64DB6C[];
MATCH_FUNC(0x424240)
int C_cluster_423AC0::M_424240(char* name)
{
    if (field_0 > 0 || field_4 > 0)
    {
        this->M_4241B0();
        this->M_4242F0();
    }
    field_8 = sub_5FDCD4(name, 0x8000, 0x180);
    if (field_8 == -1)
    {
        this->M_4242F0();
        return -1;
    }
    int r = this->M_423D70();
    if (r != 1)
    {
        this->M_4242F0();
        return r;
    }
    strcpy(text_420, name);
    field_4 = 2;
    Log_424200(this, g_64DB6C);
    return 1;
}

MATCH_FUNC(0x4242F0)
void C_cluster_423AC0::M_4242F0()
{
    if (field_8 >= 0)
        sub_5FDA2B(field_8);
    field_8 = -1;
    field_4 = 0;
}

MATCH_FUNC(0x424320)
int C_cluster_423AC0::M_424320()
{
    if (field_18) {
        field_14++;
        int r = sub_5FE04F(field_8, &field_14, 1);
        if (r <= 0)
            return r;
    }
    return 1;
}

MATCH_FUNC(0x424350)
int C_cluster_423AC0::M_424350()
{
    unsigned char c;
    if (field_18) {
        field_14++;
        int r = sub_5FDADE(field_8, &c, 1);
        if (r <= 0)
            return r;
        if (c != field_14)
            return 2;
    }
    return 1;
}

MATCH_FUNC(0x4243A0)
int C_cluster_423AC0::M_4243A0(int a1, int a2, unsigned int a3)
{
    int r;
    int type;
    if (field_0 > 0) {
    type = 1;
    if ((r = sub_5FE04F(field_8, &type, 4)) <= 0)
        return r;
    if ((r = M_424320()) != 1)
        return r;
    if ((r = sub_5FE04F(field_8, &a2, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, (void*)a1, a2)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &a3, 4)) <= 0)
        return r;
    return 1;
    }
    return 7;
}

MATCH_FUNC(0x424430)
int C_cluster_423AC0::M_424430(int* a1, int* a2, int* a3)
{
    int r;
    int type;
    int pos;
    if (field_4 > 0) {
    type = -1;
    pos = sub_5FDFA4(field_8);
    if ((r = sub_5FDADE(field_8, &type, 4)) <= 0)
        return r;
    if (type != 1) {
        sub_5FDFB5(field_8, pos, 0);
        *a1 = 0;
        return 4;
    }
    if ((r = M_424350()) != 1)
        return r;
    if ((r = sub_5FDADE(field_8, a2, 4)) <= 0)
        return r;
    *a1 = (int)sub_5F8FF0(1, *a2);
    if ((r = sub_5FDADE(field_8, (void*)*a1, *a2)) <= 0) {
        sub_5F90B0((void*)*a1);
        *a1 = 0;
        return r;
    }
    if ((r = sub_5FDADE(field_8, a3, 4)) <= 0) {
        sub_5F90B0((void*)*a1);
        *a1 = 0;
        return r;
    }
    return 1;
    }
    return 6;
}

MATCH_FUNC(0x424560)
int C_cluster_423AC0::M_424560(unsigned a1, unsigned a2, unsigned a3)
{
    int r;
    int type;
    if (field_0 > 0) {
    type = 2;
    if ((r = sub_5FE04F(field_8, &type, 4)) <= 0)
        return r;
    if ((r = M_424320()) != 1)
        return r;
    if ((r = sub_5FE04F(field_8, &a1, 4)) <= 0)
        return r;
    if (field_548) {
        if ((r = sub_5FE04F(field_8, &a2, 4)) <= 0)
            return r;
        if ((r = sub_5FE04F(field_8, &a3, 4)) <= 0)
            return r;
    }
    if (--field_c == 0) {
        if ((r = M_424720()) != 1)
            return r;
        field_c = field_10;
    }
    return 1;
    }
    return 7;
}

MATCH_FUNC(0x424620)
int C_cluster_423AC0::M_424620(int* a1, int* a2, int* a3)
{
    int r;
    int type;
    int pos;
    if (field_4 > 0) {
    type = -1;
    pos = sub_5FDFA4(field_8);
    if ((r = sub_5FDADE(field_8, &type, 4)) <= 0)
        return r;
    if (type != 2) {
        sub_5FDFB5(field_8, pos, 0);
        return 4;
    }
    if ((r = M_424350()) != 1)
        return r;
    if ((r = sub_5FDADE(field_8, a1, 4)) <= 0)
        return r;
    if (field_548) {
        if ((r = sub_5FDADE(field_8, a2, 4)) <= 0)
            return r;
        if ((r = sub_5FDADE(field_8, a3, 4)) <= 0)
            return r;
    }
    if (--field_c == 0) {
        if (field_548)
            r = M_424850(0);
        else
            r = M_424850(*a1);
        if (r != 1)
            return r;
        field_c = field_10;
    }
    return 1;
    }
    return 6;
}

MATCH_FUNC(0x424720)
int C_cluster_423AC0::M_424720()
{
    int r;
    int type;
    int f1;
    int a;
    int b;
    int c;
    int f2;
    int t;
    if (field_0 > 0) {
    f1 = 0;
    a = 0;
    b = 0;
    c = 0;
    f2 = 0;
    t = 0;
    g_6645c4->SumPlayers_421DB0(&a, &b, &c);
    t = g_6645c4->field_41c->world_time_10;
    type = 0;
    if ((r = sub_5FE04F(field_8, &type, 4)) <= 0)
        return r;
    if ((r = M_424320()) != 1)
        return r;
    if ((r = sub_5FE04F(field_8, &f1, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &a, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &b, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &c, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &f2, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &t, 4)) <= 0)
        return r;
    return 1;
    }
    return 7;
}

MATCH_FUNC(0x424850)
int C_cluster_423AC0::M_424850(int dt)
{
    int r;
    int type;
    int pos;
    int t0;
    int ma;
    int mb;
    int mc;
    int f1;
    int a;
    int b;
    int c;
    int f2;
    int t;
    if (field_4 > 0) {
    ma = 0;
    mb = 0;
    mc = 0;
    f1 = 0;
    a = 0;
    b = 0;
    c = 0;
    f2 = 0;
    t = 0;
    g_6645c4->SumPlayers_421DB0(&ma, &mb, &mc);
    t0 = g_6645c4->field_41c->world_time_10 + dt;
    type = -1;
    pos = sub_5FDFA4(field_8);
    if ((r = sub_5FDADE(field_8, &type, 4)) <= 0)
        return r;
    if (type != 0) {
        sub_5FDFB5(field_8, pos, 0);
        return 4;
    }
    if ((r = M_424350()) != 1)
        return r;
    if ((r = sub_5FDADE(field_8, &f1, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, &a, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, &b, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, &c, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, &f2, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, &t, 4)) <= 0)
        return r;
    if (a != ma && !field_538)
        return 3;
    if (b != mb && !field_538)
        return 3;
    if (c != mc && !field_538)
        return 3;
    if (t != t0 && !field_538)
        return 3;
    return 1;
    }
    return 6;
}

MATCH_FUNC(0x424A60)
int C_cluster_423AC0::M_424A60(int a1, int a2, int a3)
{
    int r;
    int type;
    if (field_0 > 0) {
    type = 3;
    if ((r = sub_5FE04F(field_8, &type, 4)) <= 0)
        return r;
    if ((r = M_424320()) != 1)
        return r;
    if ((r = sub_5FE04F(field_8, &a1, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &a2, 4)) <= 0)
        return r;
    if ((r = sub_5FE04F(field_8, &a3, 4)) <= 0)
        return r;
    return 1;
    }
    return 7;
}

MATCH_FUNC(0x424AF0)
int C_cluster_423AC0::M_424AF0(int* a1, int* a2, int* a3)
{
    int r;
    int type;
    int pos;
    if (field_4 > 0) {
    type = -1;
    pos = sub_5FDFA4(field_8);
    if ((r = sub_5FDADE(field_8, &type, 4)) <= 0)
        return r;
    if (type != 3) {
        sub_5FDFB5(field_8, pos, 0);
        return 4;
    }
    if ((r = M_424350()) != 1)
        return r;
    if ((r = sub_5FDADE(field_8, a1, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, a2, 4)) <= 0)
        return r;
    if ((r = sub_5FDADE(field_8, a3, 4)) <= 0)
        return r;
    return 1;
    }
    return 6;
}
