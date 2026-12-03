#include "C_cluster_525610.hpp"

void __cdecl sub_4BE980(int fd, char* buf, int n);   // read n bytes from fd
void* __cdecl sub_5F8FF0(int n, int size);            // calloc
extern float g_6611fc;                                // data file version

// 0x525080 — load the record from the data file (constructor body; the caller
// does new(0x78)). The +0x75 byte exists from data version 10.72 on.
MATCH_FUNC(0x525080)
C_cluster_525610* C_cluster_525610::Init_525080(int fd, T525Pal** pals, T525Pal** table)
{
    short idx;
    table_18 = table;
    field_20 = 0;
    field_24 = 0;
    sub_4BE980(fd, name_48, 0x15);
    sub_4BE980(fd, name_00, 0xd);
    sub_4BE980(fd, (char*)&field_10, 4);
    sub_4BE980(fd, (char*)&field_14, 1);
    sub_4BE980(fd, (char*)&field_28, 1);
    sub_4BE980(fd, (char*)&field_29, 1);
    sub_4BE980(fd, (char*)&field_2a, 2);
    sub_4BE980(fd, (char*)&field_2c, 1);
    sub_4BE980(fd, (char*)&field_2e, 2);
    sub_4BE980(fd, (char*)&field_30, 2);
    sub_4BE980(fd, (char*)&field_32, 2);
    sub_4BE980(fd, (char*)&field_34, 2);
    sub_4BE980(fd, (char*)&count_36, 2);
    sub_4BE980(fd, (char*)&idx, 2);
    sub_4BE980(fd, (char*)&field_40, 1);
    sub_4BE980(fd, (char*)&count_5e, 2);
    sub_4BE980(fd, (char*)&count_60, 2);
    sub_4BE980(fd, (char*)&field_64, 4);
    sub_4BE980(fd, (char*)&field_68, 4);
    sub_4BE980(fd, (char*)&field_6c, 4);
    sub_4BE980(fd, (char*)&field_70, 1);
    sub_4BE980(fd, (char*)&field_72, 2);
    sub_4BE980(fd, (char*)&field_74, 1);
    if (g_6611fc >= 10.72f)
        sub_4BE980(fd, (char*)&field_75, 1);
    else
        field_75 = 0;
    pal_3c = (idx >= 0) ? pals[idx] : 0;
    if (count_36 > 0) {
        data_38 = sub_5F8FF0(count_36, 0x10);
        sub_4BE980(fd, (char*)data_38, count_36 * 16);
    } else {
        data_38 = 0;
    }
    if (field_40) {
        ents_44 = (T525Ent*)sub_5F8FF0(count_60, 0x14);
        for (int i = 0; i < count_60; i++) {
            for (int j = 0; j < 3; j++) {
                short k;
                sub_4BE980(fd, (char*)&ents_44[i].val[j], 2);
                sub_4BE980(fd, (char*)&k, 2);
                ents_44[i].pal[j] = (k >= 0) ? pals[k] : 0;
            }
        }
    } else {
        ents_44 = 0;
    }
    return this;
}

// 0x525610 — resolve the delta list's sprite indices against the loaded
// sprite table (-1 = this record), then reset the lazy shape.
MATCH_FUNC(0x525610)
void C_cluster_525610::Link_525610(C_cluster_525610** sprites)
{
    if (count_36 > 0 && data_38 != 0) {
        for (short i = 0; i < count_36; i++) {
            T525Delta* d = &((T525Delta*)data_38)[i];
            if (d->id_00 == -1)
                d->sprite_04 = this;
            else
                d->sprite_04 = sprites[d->id_00];
        }
    }
    Set_525870((int)sprites);
}

MATCH_FUNC(0x525870)
void C_cluster_525610::Set_525870(int unused)
{
    *(int*)((char*)this + 0x1c) = 0;
    *(unsigned char*)((char*)this + 0x14) = 1;
}

// 0x525880 — play the frame-transition sounds between frames `from` and
// `to` (wrapping when to < from): the record sound (+0x3C) on a restart and
// the facing's three cue sounds (+0x44) whose frame lies in the range. Pan
// and volume come from the unit (0x52C240) when there is one.
#include "ui/C_cluster_51FB60.hpp"
class T525880Unit { public: char Pan_52C240(int* pan, int* vol); };
MATCH_FUNC(0x525880)
void C_cluster_525610::Sound_525880(short from, short to, short facing, T525880Unit* u, int pan, int vol)
{
    if (facing >= count_60)
        facing = 0;
    if (from == to)
        return;
    if (pal_3c && (from == 0 || (to < from && to != 0))) {
        if (u) {
            if (u->Pan_52C240(&pan, &vol))
                ((C_cluster_51FB60*)pal_3c)->Play_51FF10(2, pan, vol, -1, -1);
        } else
            ((C_cluster_51FB60*)pal_3c)->Play_51FF10(2, pan, vol, -1, -1);
    }
    if (!field_40)
        return;
    if (from < to) {
        for (int i = 0; i < 3; i++) {
            int v = ents_44[facing].val[i];
            if (v <= -1)
                return;
            if (v >= from && v < to) {
                if (u) {
                    if (u->Pan_52C240(&pan, &vol))
                        ((C_cluster_51FB60*)ents_44[facing].pal[i])->Play_51FF10(2, pan, vol, -1, -1);
                } else
                    ((C_cluster_51FB60*)ents_44[facing].pal[i])->Play_51FF10(2, 0, 0, -1, -1);
            }
        }
    } else {
        for (int i = 0; i < 3; i++) {
            int v = ents_44[facing].val[i];
            if (v <= -1)
                return;
            if (v >= from || v < to) {
                if (u) {
                    if (u->Pan_52C240(&pan, &vol))
                        ((C_cluster_51FB60*)ents_44[facing].pal[i])->Play_51FF10(2, pan, vol, -1, -1);
                } else
                    ((C_cluster_51FB60*)ents_44[facing].pal[i])->Play_51FF10(2, pan, vol, -1, -1);
            }
        }
    }
}

// 0x525A40 — map a facing (a1) to a frame index (base a2). Mirrored records
// (+0x74) fold facings outside [count_60/4, field_74] and return 1 (draw flipped).
MATCH_FUNC(0x525A40)
bool C_cluster_525610::Frame_525A40(int a1, int a2, int* frame)
{
    if (field_74 && count_60 == 2) {
        *frame = a2;
        return *(bool*)&a1;
    }
    if (field_74 && (a1 > field_74 || a1 < count_60 >> 2)) {
        if (a1 > count_60 >> 1)
            *frame = (count_60 >> 1) - a1 + count_60;
        else
            *frame = (count_60 >> 1) - a1;
        *frame = (*frame - (count_60 >> 2)) * count_5e + a2;
        return 1;
    }
    if (field_74) {
        *frame = (a1 - (count_60 >> 2)) * count_5e + a2;
        return 0;
    }
    *frame = count_5e * a1 + a2;
    return 0;
}

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void __cdecl sub_499BC0(char** dst, char* a, char* b);   // *dst = a + b (allocated)
void __cdecl sub_5F90B0(char* p);                        // free
void __cdecl sub_619860(int color);
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_7407a4;
struct S7407B0 { char pad_00[0x78]; short* field_78; };
extern S7407B0* g_7407b0;
#endif

// 0x525B00 — draw the record: lazily load <name>.shp (timed into app stat
// slot 0xB), set the shared draw globals, pick the colour from table_18 or the
// caller's palette, then draw via the plain or mirrored shape blitter.
MATCH_FUNC(0x525B00)
void C_cluster_525610::Draw_525B00(int a1, int a2, int x, int y, T525Pal* pal, TDrawArea* area, unsigned char a7)
{
#ifndef MATCHED_NATIVE
    char* name = 0;
    int frame;
    if (a2 >= count_5e)
        a2 = 0;
    if (entry_1c == 0) {
        if (!field_14)
            return;
        sub_499BC0(&name, name_00, ".shp");
        unsigned long t0 = timeGetTime();
        entry_1c = new T51E7F0Entry(name, field_10);
        g_6645c4->Add_41C800(0xb, timeGetTime() - t0);
        sub_5F90B0(name);
    }
    field_24 = 0;
    int m = field_29;
    g_7407a4 = m;
    if (m < a7)
        g_7407a4 = a7;
    if (g_7407b0) {
        g_7407b0->field_78 = 0;
        if (field_2e)
            g_7407b0->field_78 = &field_2e;
    }
    if (Frame_525A40(a1, a2, &frame)) {
        if (field_2a < 0) {
            if (pal)
                sub_619860(pal->color_c);
            entry_1c->Draw_51F1A0(area, x, y, frame, 0);
        } else {
            if (table_18[field_2a])
                sub_619860(table_18[field_2a]->color_c);
            entry_1c->Draw_51F1A0(area, x, y, frame, 0);
        }
    } else {
        if (field_2a < 0) {
            if (pal)
                sub_619860(pal->color_c);
            entry_1c->Draw_51EFF0(area, x, y, frame, 0);
        } else {
            if (table_18[field_2a])
                sub_619860(table_18[field_2a]->color_c);
            entry_1c->Draw_51EFF0(area, x, y, frame, 0);
        }
    }
#endif
}

// 0x525D20 — draw a sprite: with a delta list, draw every child whose frame
// filter matches (frame rescaled to the child's count); else draw itself.
// Types > 10 use the (x1,y1) origin, others (x0,y0). Loop path returns garbage.
// WIP: ours hoists a zero register (xor ecx/esi at entry, cmp vs reg); original
// keeps n in si and tests against 0 (test si,si / mov eax,[+38]; test eax,eax).
// Batch 12 tried (no change): no n temp, inverted early-return form, i outside
// + return i, short frame_0c temp, pointer/char-offset forms of d, short i,
// void* p temp for data_38, nested ifs, do-while loop.
WIP_FUNC(0x525D20)
int C_cluster_525610::Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, T525Pal* pal, TDrawArea* area, unsigned char a9)
{
    if (frame >= count_60)
        frame = 0;
    short n = count_36;
    if (n > 0 && data_38 != 0) {
        for (int i = 0; i < count_36; i++) {
            T525Delta* d = &((T525Delta*)data_38)[i];
            if (d->frame_0c < 0 || d->frame_0c == frame) {
                C_cluster_525610* c = d->sprite_04;
                int sf = c->count_60 * frame / count_60;
                if (c->field_29 <= 10)
                    c->Draw_525B00(sf, a2, d->x_08 + x0, d->y_0a + y0, pal, area, a9);
                else
                    c->Draw_525B00(sf, a2, d->x_08 + x1, d->y_0a + y1, pal, area, a9);
            }
        }
    } else {
        if (field_29 <= 10)
            Draw_525B00(frame, a2, x0, y0, pal, area, a9);
        else
            Draw_525B00(frame, a2, x1, y1, pal, area, a9);
        return 1;
    }
}

// 0x526710 — new the sprite player for this record: the animated one
// (0x2C bytes, 0x41B020) when +0x70 bit0 is set, else the static one (0x18
// bytes, 0x41AC60, shadow on). The players take (record, a2, a1). The
// stand-in ctors give the original's EH states; bodies are VC6-only.
#ifndef MATCHED_NATIVE
class T526710Anim { public: T526710Anim(C_cluster_525610* g, int a2, int a3); char pad_00[0x2c]; };
class T526710Static { public: T526710Static(C_cluster_525610* g, int a2, int a3, unsigned char shadow); char pad_00[0x18]; };
MATCH_FUNC(0x526710)
void* C_cluster_525610::MakeSprite_526710(int a1, int a2)
{
    if (field_70 & 1)
        return new T526710Anim(this, a2, a1);
    return new T526710Static(this, a2, a1, 1);
}
#endif

// 0x5267D0 — 1 when any delta child (or, without a delta list, this record)
// has +0x29 <= 5.
MATCH_FUNC(0x5267D0)
int C_cluster_525610::Small_5267D0()
{
    if (count_36 > 0 && data_38 != 0) {
        for (int i = 0; i < count_36; i++) {
            if (((T525Delta*)data_38)[i].sprite_04->field_29 <= 5)
                return 1;
        }
    } else if (field_29 <= 5) {
        return 1;
    }
    return 0;
}

// 0x526810 — age the lazily loaded shape: +0x24 accumulates time since
// first use (+0x20 = last tick); after 180 s unused the shape is freed.
MATCH_FUNC(0x526810)
void C_cluster_525610::Age_526810(int now)
{
    if (field_14 && entry_1c) {
        if (field_24 == 0.0) {
            field_24 = 1;
            field_20 = now;
            return;
        }
        field_24 = field_24 - field_20 + now;
        field_20 = now;
        if (field_24 >= 180000) {
            delete entry_1c;
            entry_1c = 0;
        }
    }
}
