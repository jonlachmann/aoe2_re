#include "C_cluster_525610.hpp"

void __cdecl sub_4BE980(int fd, char* buf, int n);   // read n bytes from fd
void* __cdecl sub_5F8FF0(int n, int size);            // calloc
extern float g_6611fc;                                // data file version

// 0x525010 — default constructor: empty record with sprite id `id`.
MATCH_FUNC(0x525010)
C_cluster_525610* C_cluster_525610::Init_525010(short id)
{
    table_18 = 0;
    field_72 = id;
    field_20 = 0;
    field_24 = 0;
    name_48[0] = 0;
    name_00[0] = 0;
    field_10 = 0;
    count_5e = 0;
    count_60 = 0;
    field_2a = 0;
    field_2e = 0;
    field_30 = 0;
    field_32 = 0;
    field_34 = 0;
    field_64 = 0;
    field_68 = 0;
    field_6c = 0;
    count_36 = 0;
    field_14 = 0;
    entry_1c = 0;
    pal_3c = 0;
    field_74 = 0;
    field_28 = 0;
    field_29 = 0;
    field_2c = 0;
    field_40 = 0;
    field_70 = 0;
    data_38 = 0;
    ents_44 = 0;
    field_75 = 0;
    return this;
}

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

// 0x525300 — load the record from a text definition (constructor body):
// the field line, the delta list (" %hd %hd %hd %hd" each) and, for records
// with cue sounds, "%hd %hd %hd" facing/frame/sound lines (up to 3 per facing).
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
MATCH_FUNC(0x525300)
C_cluster_525610* C_cluster_525610::Init_525300(void* f, short id, T525Pal** pals)
{
    short mir, type, layer, flag2, flag4, sel, flag1, flag8, cnt_sound, sound;
    short pal_idx, ncues;
    short prev = -1;
    short n = 0;
    field_72 = id;
    table_18 = 0;
    field_20 = 0;
    field_24 = 0;
    if (fscanf_5FE1FC(f, " %s %s %d %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %f %f %f %hd %hd %hd %hd",
            name_48, name_00, &field_10, &count_5e, &count_60, &mir, &type, &layer, &field_2a,
            &flag4, &sel, &flag1, &flag2, &flag8, &field_2e, &field_30, &field_32, &field_34,
            &field_64, &field_68, &field_6c, &sound, &count_36, &pal_idx, &ncues) == -1)
        return this;
    field_14 = 0;
    entry_1c = 0;
    pal_3c = (pal_idx >= 0) ? pals[pal_idx] : 0;
    if (mir > 0)
        field_74 = (count_60 >> 2) + (count_60 >> 1);
    else
        field_74 = 0;
    field_28 = (unsigned char)type;
    field_29 = (unsigned char)layer;
    field_2c = (unsigned char)sel;
    field_75 = (unsigned char)sound;
    field_40 = ncues > 0;
    field_70 = flag1 > 0;
    if (flag2)
        field_70 += 2;
    if (flag4)
        field_70 += 4;
    if (flag8)
        field_70 += 8;
    if (count_36 > 0) {
        data_38 = sub_5F8FF0(count_36, 0x10);
        for (short i = 0; i < count_36; i++) {
            fscanf_5FE1FC(f, " %hd %hd %hd %hd", &((T525Delta*)data_38)[i].id_00, &((T525Delta*)data_38)[i].x_08,
                &((T525Delta*)data_38)[i].y_0a, &((T525Delta*)data_38)[i].frame_0c);
        }
    } else {
        data_38 = 0;
    }
    if (field_40) {
    ents_44 = (T525Ent*)sub_5F8FF0(count_60, 0x14);
    for (short i = 0; i < count_60; i++) {
        for (int j = 0; j < 3; j++)
            ents_44[i].val[j] = -1;
    }
    for (short k = 0; k < ncues; k++) {
        short facing, frame, snd;
        if (fscanf_5FE1FC(f, "%hd %hd %hd", &facing, &frame, &snd) == -1)
            continue;
        if (prev == facing) {
            n++;
        } else {
            n = 0;
            prev = facing;
        }
        if (facing >= 0 && facing < count_60 && n < 3) {
            ents_44[facing].pal[n] = pals[snd];
            ents_44[facing].val[n] = frame;
        }
    }
    } else {
        ents_44 = 0;
    }
    return this;
}

// 0x5255B0 — destructor: free the loaded shape, the cue table and the
// delta list.
void __cdecl sub_5F90B0(char* p);                        // free
class TSpriteRec_5255B0 : public C_cluster_525610 {
public:
    ~TSpriteRec_5255B0();
};
MATCH_FUNC(0x5255B0)
TSpriteRec_5255B0::~TSpriteRec_5255B0()
{
    if (entry_1c && field_14) {
        delete entry_1c;
        field_14 = 0;
    }
    entry_1c = 0;
    if (ents_44) {
        sub_5F90B0((char*)ents_44);
        ents_44 = 0;
    }
    if (data_38) {
        sub_5F90B0((char*)data_38);
        data_38 = 0;
    }
    table_18 = 0;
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

// 0x525670 — save the record (the layout 0x525080 loads): palette refs are
// written as their +0x0C ids (-1 none).
void __cdecl sub_4BEBD0(int fd, void* p, int n);     // write n bytes to fd
MATCH_FUNC(0x525670)
void C_cluster_525610::Save_525670(int fd)
{
    int idx = -1;
    if (pal_3c)
        idx = *(short*)&pal_3c->color_c;
    sub_4BEBD0(fd, name_48, 0x15);
    sub_4BEBD0(fd, name_00, 0xd);
    sub_4BEBD0(fd, &field_10, 4);
    sub_4BEBD0(fd, &field_14, 1);
    sub_4BEBD0(fd, &field_28, 1);
    sub_4BEBD0(fd, &field_29, 1);
    sub_4BEBD0(fd, &field_2a, 2);
    sub_4BEBD0(fd, &field_2c, 1);
    sub_4BEBD0(fd, &field_2e, 2);
    sub_4BEBD0(fd, &field_30, 2);
    sub_4BEBD0(fd, &field_32, 2);
    sub_4BEBD0(fd, &field_34, 2);
    sub_4BEBD0(fd, &count_36, 2);
    sub_4BEBD0(fd, &idx, 2);
    sub_4BEBD0(fd, &field_40, 1);
    sub_4BEBD0(fd, &count_5e, 2);
    sub_4BEBD0(fd, &count_60, 2);
    sub_4BEBD0(fd, &field_64, 4);
    sub_4BEBD0(fd, &field_68, 4);
    sub_4BEBD0(fd, &field_6c, 4);
    sub_4BEBD0(fd, &field_70, 1);
    sub_4BEBD0(fd, &field_72, 2);
    sub_4BEBD0(fd, &field_74, 1);
    sub_4BEBD0(fd, &field_75, 1);
    if (data_38)
        sub_4BEBD0(fd, data_38, count_36 * 16);
    if (field_40) {
        for (int i = 0; i < count_60; i++) {
            for (int j = 0; j < 3; j++) {
                int k;
                if (ents_44[i].pal[j])
                    k = *(short*)&ents_44[i].pal[j]->color_c;
                else
                    k = -1;
                sub_4BEBD0(fd, &ents_44[i].val[j], 2);
                sub_4BEBD0(fd, &k, 2);
            }
        }
    }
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
// Sweep 2: permute.py --types --loose best 35 -> 29 (count_36 >= 1, re-read
// d->sprite_04, short sf), not exact and not kept.
// Bucket CONST (docs/wip_analysis.md).
// Wave 5: `n >= 1` (35 -> 34); the zero const still takes esi before n.
// W10: the loop path really returns i (eax = i at exit, like 0x525E50);
// writing it (`int i` + `i = 1` + `return i`) costs 38-41, so the body
// still falls off the end there.
// W12: 0x525E50's shape (`int i` at top, `i = 1` in the else, `return i`) with/without `short n`:
// 28-55; `0 < n`, `void* p = data_38`, `for (; n > i;)`: no change (13).
// blk-near 2026-12-18: 2 tries + cached guided_search (no improvement), best blk 13 (baseline), no drop.
// Tried truthy pointer guard data_38 without != 0 (13), ternary frame reset frame >= count_60 ? 0 : frame (74).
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

// 0x525E50 — draw only the type-0x14 parts (children with +0x29 == 20, or
// this record). The delta-list path returns the loop count (one shared i).
MATCH_FUNC(0x525E50)
char C_cluster_525610::Draw_525E50(int frame, int a2, int x, int y, T525Pal* pal, TDrawArea* area)
{
    int i;
    if (frame >= count_60)
        frame = 0;
    if (count_36 > 0 && data_38 != 0) {
        for (i = 0; i < count_36; i++) {
            C_cluster_525610* c = ((T525Delta*)data_38)[i].sprite_04;
            T525Delta* d = &((T525Delta*)data_38)[i];
            if (c->field_29 == 0x14 && (d->frame_0c < 0 || d->frame_0c == frame))
                c->Draw_525B00(c->count_60 * frame / count_60, a2, d->x_08 + x, d->y_0a + y, pal, area, 0);
        }
    } else {
        if (field_29 == 0x14)
            Draw_525B00(frame, a2, x, y, pal, area, 0);
        i = 1;
    }
    return i;
}


// 0x525F50 — draw the parts below type 0x14 except type `skip`.
// WIP (5 lines): only the address operand order differs, [edx+ecx] vs ours
// [ecx+edx] for data_38[i]; tried c/d order, i[p], p+i, a t temp.
// Wave 5: a TU-local view with a typed T525Delta* at +0x38, (char*)+off and
// an explicit off+=16 induction variable: no change (or worse).
// W7-6: SymPad scan 0..63: no change (SIB order is not the symbol counter).
MATCH_FUNC(0x525F50)
char C_cluster_525610::Draw_525F50(int frame, int a2, int x, int y, T525Pal* pal, TDrawArea* area, unsigned char skip)
{
    int i;
    void** pp = &data_38;
    if (frame >= count_60)
        frame = 0;
    if (count_36 > 0 && data_38 != 0) {
        for (i = 0; i < count_36; i++) {
            C_cluster_525610* c = ((T525Delta*)*pp)[i].sprite_04;
            T525Delta* d = &((T525Delta*)*pp)[i];
            if (c->field_29 != skip && c->field_29 < 0x14 && (d->frame_0c < 0 || d->frame_0c == frame))
                c->Draw_525B00(c->count_60 * frame / count_60, a2, d->x_08 + x, d->y_0a + y, pal, area, 0);
        }
    } else {
        if (field_29 != skip && field_29 < 0x14)
            Draw_525B00(frame, a2, x, y, pal, area, 0);
        i = 1;
    }
    return i;
}


// 0x526060 — the frame's box (0x51EB90), lazily loading <name>.shp first
// (timed into app stat slot 0xB); 0 when the record has no shape.
MATCH_FUNC(0x526060)
int C_cluster_525610::Box_526060(int* x0, int* y0, int* x1, int* y1, int frame)
{
#ifndef MATCHED_NATIVE
    if (entry_1c == 0) {
        if (field_14) {
            char* name = 0;
            sub_499BC0(&name, name_00, ".shp");
            unsigned long t0 = timeGetTime();
            entry_1c = new T51E7F0Entry(name, field_10);
            g_6645c4->Add_41C800(0xb, timeGetTime() - t0);
            sub_5F90B0(name);
        } else {
            return 0;
        }
    }
    return entry_1c->FrameRect_51EB90(x0, y0, x1, y1, frame);
#else
    return 0;
#endif
}

// 0x526160 — the record's (minx, miny, maxx, maxy) box: lazily load
// <name>.shp, use the stored +0x2E..+0x34 box when set, else grow an empty
// box over the delta children (frame rescaled to each child) or over this
// record itself; 0 when the box stays empty.
MATCH_FUNC(0x526160)
int C_cluster_525610::Box_526160(short* minx, short* miny, short* maxx, short* maxy, int a1, int a2)
{
#ifndef MATCHED_NATIVE
    if (entry_1c == 0) {
        if (field_14) {
            char* name = 0;
            sub_499BC0(&name, name_00, ".shp");
            unsigned long t0 = timeGetTime();
            entry_1c = new T51E7F0Entry(name, field_10);
            g_6645c4->Add_41C800(0xb, timeGetTime() - t0);
            sub_5F90B0(name);
        } else {
            return 0;
        }
    }
    if ((field_2e || field_32) && (field_30 || field_34)) {
        *minx = field_2e;
        *miny = field_30;
        *maxx = field_32;
        *maxy = field_34;
        return 1;
    }
    *minx = 0;
    *miny = 0;
    *maxx = 0;
    *maxy = 0;
    if (count_36 > 0 && data_38) {
        for (int i = 0; i < count_36; i++) {
            if (field_2c > 0) {
                ((T525Delta*)data_38)[i].sprite_04->Bounds_526350(minx, miny, maxx, maxy,
                    ((T525Delta*)data_38)[i].sprite_04->count_60 * a1 / count_60, a2,
                    ((T525Delta*)data_38)[i].x_08, ((T525Delta*)data_38)[i].y_0a);
            }
        }
    } else {
        Bounds_526350(minx, miny, maxx, maxy, a1, a2, 0, 0);
    }
    if ((*minx || *maxx) && (*miny || *maxy))
        return 1;
    return 0;
#else
    return 0;
#endif
}

// 0x526350 — grow the (minx, miny, maxx, maxy) box by this record's frame
// box at (ox, oy), mirrored when the facing maps to a flipped frame.
// The mirror swaps x0/x1 in place through a negated temp (`t = -x0`); the
// l/r locals of earlier attempts gave neg-in-esi instead of neg ecx + copy.
MATCH_FUNC(0x526350)
int C_cluster_525610::Bounds_526350(short* minx, short* miny, short* maxx, short* maxy, int a1, int a2, short ox, short oy)
{
    int frame;
    if (a2 >= count_5e)
        a2 = 0;
    int mir = Frame_525A40(a1, a2, &frame);
    int x0, y0, x1, y1;
    if (!Box_526060(&x0, &y0, &x1, &y1, frame))
        return 0;
    if (mir) {
        int t = -x0;
        x0 = -x1;
        x1 = t;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    y1 += oy;
    if (x0 < *minx)
        *minx = x0;
    if (y0 < *miny)
        *miny = y0;
    if (x1 > *maxx)
        *maxx = x1;
    if (y1 > *maxy)
        *maxy = y1;
    return 1;
}





















































// 0x526430 — lowest +0x29 type over the delta children (20 if none), or
// this record's type without a delta list.
MATCH_FUNC(0x526430)
unsigned char C_cluster_525610::MinType_526430()
{
    if (count_36 == 0)
        return field_29;
    unsigned char m = 0x14;
    for (short i = 0; i < count_36; i++) {
        unsigned char t = ((T525Delta*)data_38)[i].sprite_04->field_29;
        if (t < m)
            m = t;
    }
    return m;
}




// 0x526470 — hit test (x, y): inside the +0x2E..+0x34 box when one is set,
// else the delta children (offset, frame rescaled) or this record (0x526550).
MATCH_FUNC(0x526470)
char C_cluster_525610::Hit_526470(short x, short y, int frame, int a4)
{
    if (field_2e != 0 || field_32 != 0) {
        if (field_30 != 0 || field_34 != 0) {
            if (x >= field_2e && x <= field_32 && y >= field_30 && y <= field_34)
                return 1;
        }
    }
    if (count_36 > 0 && data_38 != 0) {
        for (int i = 0; i < count_36; i++) {
            C_cluster_525610* c = ((T525Delta*)data_38)[i].sprite_04;
            T525Delta* d = &((T525Delta*)data_38)[i];
            int sf = c->count_60 * frame / count_60;
            if (c->Hit_526550(x - d->x_08, y - d->y_0a, sf, a4))
                return 1;
        }
        return 0;
    }
    return Hit_526550(x, y, frame, a4);
}

// 0x526550 — hit test of the record's own shape (lazily loaded): +0x2C mode
// 1 = pixel test (0x51EC30), 2 = frame box (mirrored for flipped frames).
// WIP: block layout + frame slots: the original keeps the shared `return 0`
// block at the very end and merges the two x-range `jg` tails; ours places
// it after the first box test (and f/box ints in other slots). Tried: case
// order 2,1,0, one combined condition, breaks to the final return.
// Wave 5: declaration order of x0..y1/f does not move the frame slots.
// W7-6: two separate ifs in the mirrored arm put the `return 0` block at the
// end (33 -> 22 lines). Left: the two x-range `jg` are not cross-jumped (the
// original's mirrored arm jumps to the other arm's jg) and f sits between
// x1 and y0 (orig after y1). Splitting the other tests changes nothing.
// W10: the 0x526350 in-place mirror swap (t = -x0) gives 41; all four tests
// split into single ifs: 36 (same).
WIP_FUNC(0x526550)
char C_cluster_525610::Hit_526550(short x, short y, int frame, int a4)
{
#ifndef MATCHED_NATIVE
    int f;
    int x0, y0, x1, y1;
    if (entry_1c == 0) {
        if (field_14) {
            char* name = 0;
            sub_499BC0(&name, name_00, ".shp");
            unsigned long t0 = timeGetTime();
            entry_1c = new T51E7F0Entry(name, field_10);
            g_6645c4->Add_41C800(0xb, timeGetTime() - t0);
            sub_5F90B0(name);
        } else {
            return 0;
        }
    }
    if (a4 > count_5e)
        a4 = 0;
    char mir = Frame_525A40(frame, a4, &f);
    switch (field_2c) {
    case 2:
        if (entry_1c) {
            entry_1c->FrameRect_51EB90(&x0, &y0, &x1, &y1, f);
            if (mir) {
                if (x < -x1)
                    break;
                if (x > -x0)
                    break;
            } else {
                if (x < x0 || x > x1)
                    break;
            }
            if (y < y0 || y > y1)
                break;
            return 1;
        }
        break;
    case 1:
        if (entry_1c)
            return entry_1c->Hit_51EC30(x, y, f, mir != 0, 0, 1);
        break;
    case 0:
        return 0;
    }
#endif
    return 0;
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
