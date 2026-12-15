#include "C_cluster_4B7720.hpp"
#include "ui/C_vt621F6C.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#include "sim/C_cluster_520CE0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

extern "C" int __cdecl Strncmp_5FF7F0(const char* a, const char* b, unsigned int n);
extern "C" char* __cdecl Hook_5FCB40(char* dst, char* src, int n);

// 0x4B6C60 — show (or queue) a message. Unless the same state/text/font is
// already shown: when no sound is pending here or on the +0x390/+0x394
// sibling panels, take the font triple (when font is given), state and text,
// mark it shown, restart the timer (+0x304 period when a8 > 0), take the
// colours, redraw, activate and redraw self and parent (as 0x4B6F80); then
// run a10 through 0x4222C0 and start the scenario\a9.mp3 (else .wav) sound
// (0x521090/0x5215F0). Otherwise append a 0x244-byte copy to the +0x38C queue.
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);
#pragma intrinsic(memset)
MATCH_FUNC(0x4B6C60)
void C_cluster_4B7720::M_4B6C60(int state, char* text, unsigned char color, unsigned char shadow,
                                int font, int a6, int a7, int a8, char* a9, int a10)
{
    char buf[100];
    if (field_2fc && field_f8 == state && !Strncmp_5FF7F0(text, text_fc, 0x1ff) &&
        (!font || font == field_308))
        return;
    if (field_384 == -1 && (!field_390 || field_390->field_384 == -1) &&
        (!field_394 || field_394->field_384 == -1))
    {
        if (font)
        {
            field_308 = font;
            field_30c = a6;
            field_310 = a7;
        }
        field_f8 = state;
        memset(text_fc, 0, sizeof(text_fc));
        Hook_5FCB40(text_fc, text, 0x1ff);
        ((C_vt621F6C*)this)->field_e4++;
        field_2fc = 1;
        field_300 = timeGetTime();
        if (a8 > 0)
            field_304 = a8;
        field_318 = 1;
        color_314 = color;
        shadow_315 = shadow;
        if (field_334)
            Draw_4B7850();
        ((C_vt621F6C*)this)->slot_05(1);
        ((C_vt621F6C*)this)->slot_08(1);
        if (((C_vt621F6C*)this)->field_40)
            ((C_vt621F6C*)this)->field_40->slot_08(1);
        if (a10 > -1)
            g_6645c4->M_4222C0(a10, 0, 0);
        if (!a9)
            return;
        C_cluster_520CE0* snd = g_6645c4->field_90;
        if (!snd)
            return;
        sub_5FCE14(buf, "scenario\\%s.mp3", a9);
        field_384 = snd->M_521090((int)buf, 0, 0, 6);
        if (field_384 == -1)
        {
            sub_5FCE14(buf, "scenario\\%s.wav", a9);
            field_384 = snd->M_521090((int)buf, 0, 0, 6);
        }
        if (field_384 > -1)
        {
            snd->M_5215F0(field_384);
            field_388 = timeGetTime();
        }
        return;
    }
    T4B77B0Msg* m = (T4B77B0Msg*)sub_5F8FF0(1, sizeof(T4B77B0Msg));
    if (!m)
        return;
    m->time_00 = timeGetTime();
    m->state_04 = state;
    Hook_5FCB40(m->text_08, text, 0x1ff);
    Hook_5FCB40(m->text_208, a9, 0x20);
    m->field_228 = a10;
    m->field_22c = a8;
    m->field_234 = a6;
    m->font_230 = font;
    m->field_238 = a7;
    m->color_23c = color;
    m->shadow_23d = shadow;
    m->next_240 = 0;
    if (queue_38c)
    {
        T4B77B0Msg* p = queue_38c;
        while (p->next_240)
            p = p->next_240;
        p->next_240 = m;
    }
    else
        queue_38c = m;
}
#pragma function(memset)

// 0x4B6F80 — show a message: unless the same text/state/font/a8..a11 are
// already shown, record the font triple (when a5 is given), the state and
// a8..a11, copy the text (0x1FF bytes into the zeroed +0xFC buffer), mark it
// shown, bump the +0xE4 counter, restart the timer, take the colours, redraw
// through 0x4B7850 when a draw area is attached, then activate (slot +0x14)
// and request a redraw of this panel and its parent (slot +0x20).
#pragma intrinsic(memset)
MATCH_FUNC(0x4B6F80)
void C_cluster_4B7720::Set_4B6F80(int state, char* text, int color, int shadow, int font,
                                  int a6, int a7, int a8, int a9, int a10, int a11)
{
    if (field_2fc && field_f8 == state && !Strncmp_5FF7F0(text, text_fc, 0x1ff) &&
        (!font || font == field_308) && field_374 == a8 && field_378 == a10 &&
        field_37c == a9 && field_380 == a11)
        return;
    if (font)
    {
        field_308 = font;
        field_30c = a6;
        field_310 = a7;
    }
    field_f8 = state;
    field_374 = a8;
    field_37c = a9;
    field_380 = a11;
    field_378 = a10;
    memset(text_fc, 0, sizeof(text_fc));
    Hook_5FCB40(text_fc, text, 0x1ff);
    field_2fc = 1;
    ((C_vt621F6C*)this)->field_e4++;
    field_300 = timeGetTime();
    field_318 = 0;
    field_31c = color;
    field_320 = shadow;
    if (field_334)
        Draw_4B7850();
    ((C_vt621F6C*)this)->slot_05(1);
    ((C_vt621F6C*)this)->slot_08(1);
    if (((C_vt621F6C*)this)->field_40)
        ((C_vt621F6C*)this)->field_40->slot_08(1);
}
#pragma function(memset)

// 0x4B70F0 — hide the message: when shown, clear the shown flag and timer,
// deactivate (slot +0x14) and redraw this panel and its parent (slot +0x20);
// clear +0x370 and release a pending sound id through 0x521470 (then 0x4B7730).
MATCH_FUNC(0x4B70F0)
void C_cluster_4B7720::M_4B70F0()
{
    if (field_2fc)
    {
        field_2fc = 0;
        field_300 = 0;
        ((C_vt621F6C*)this)->slot_05(0);
        ((C_vt621F6C*)this)->slot_08(1);
        if (((C_vt621F6C*)this)->field_40)
            ((C_vt621F6C*)this)->field_40->slot_08(1);
    }
    field_370 = 0;
    if (field_384 != -1)
    {
        C_cluster_520CE0* o = g_6645c4->field_90;
        if (o != 0)
            o->M_521470(field_384);
        field_384 = -1;
        M_4B7730();
    }
}

// 0x4B7650 — pnl_msg vtable slot +0x4C (idle tick). While the panel is
// active (+0x6C, +0x2FC) with no pending id and in state 1/3/4, fire 0x4B70F0
// once the +0x300/+0x304 timer expires. With a pending id at +0x384, poll the
// g_6645C4+0x90 object once per second: if 0x5217F0 rejects the id, release
// it through 0x521470 and clear it; a cleared id runs 0x4B7730.
MATCH_FUNC(0x4B7650)
int C_cluster_4B7720::M_4B7650()
{
    if (field_6c != 0 && field_2fc != 0 && field_384 == -1)
    {
        int s = field_f8;
        if (s == 1 || s == 3 || s == 4)
        {
            if ((int)(timeGetTime() - field_300) >= field_304)
                M_4B70F0();
        }
    }
    if (field_384 != -1)
    {
        unsigned long t = timeGetTime();
        if (t - field_388 >= 1000)
        {
            field_388 = t;
            C_cluster_520CE0* o = g_6645c4->field_90;
            if (o != 0)
            {
                if (o->M_5217F0(field_384) != 0)
                    goto check;
                o->M_521470(field_384);
            }
            field_384 = -1;
        check:
            if (field_384 == -1)
                M_4B7730();
        }
    }
    return 0;
}

MATCH_FUNC(0x4B7720)
int C_cluster_4B7720::M_4B7720()
{
    char* p = *(char**)((char*)this + 0x38c);
    if (p != 0)
        return *(int*)p;
    return 0;
}

// 0x4B7730 — of this panel and its two siblings (+0x390/+0x394), show the
// queued message that is due first (smallest non-zero due time) via 0x4B77B0.
MATCH_FUNC(0x4B7730)
void C_cluster_4B7720::M_4B7730()
{
    unsigned int best = 0;
    C_cluster_4B7720* who = 0;
    unsigned int t;
    if (queue_38c) {
        t = M_4B7720();
        if (t > 0) {
            best = t;
            who = this;
        }
    }
    if (field_390) {
        t = field_390->M_4B7720();
        if (t > 0 && (best == 0 || t < best)) {
            who = field_390;
            best = t;
        }
    }
    if (field_394) {
        t = field_394->M_4B7720();
        if (t > 0 && (best == 0 || t < best))
            who = field_394;
    }
    if (who)
        who->M_4B77B0();
}

// 0x4B77B0 — pop the first queued message: hide the current one (0x4B70F0),
// show the queued one through 0x4B6C60, unlink and free it.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x4B77B0)
void C_cluster_4B7720::M_4B77B0()
{
    if (!queue_38c)
        return;
    M_4B70F0();
    T4B77B0Msg* q = queue_38c;
    M_4B6C60(q->state_04, q->text_08, q->color_23c, q->shadow_23d, q->font_230,
             q->field_234, q->field_238, q->field_22c, q->text_208, q->field_228);
    q = queue_38c;
    queue_38c = q->next_240;
    sub_5F90B0(q);
}

#include "ui/C_pnl_lst.hpp"

MATCH_FUNC(0x4B7830)
int S4BGetBulk::Get_4B7830()
{
    return *(int*)((char*)this + 0x300);
}

// S4BSetBulk: see ui/C_pnl_lst.hpp

MATCH_FUNC(0x4B7840)
void S4BSetBulk::SetInt_4B7840(int v)
{
    *(int*)((char*)this + 0x300) = v;
}


