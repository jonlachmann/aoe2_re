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
