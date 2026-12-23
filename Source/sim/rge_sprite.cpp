#include "C_cluster_525610.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_cluster_51FB60.hpp"
#include "game/C_vt61E15C.hpp"
#include "crt/win32_imports.hpp"

void __cdecl sub_4BE980(int fd, void* buf, int n);   // read n bytes from fd
extern float g_save_version_6611fc;                                // data file version

// 0x525010 — default constructor: empty record with sprite id `id`.
MATCH_FUNC(0x525010)
RGE_Sprite* RGE_Sprite::Init_525010(short id)
{
    table_18 = 0;
    id_72 = id;
    field_20 = 0;
    field_24 = 0;
    name_48[0] = 0;
    name_00[0] = 0;
    slp_10 = 0;
    count_5e = 0;
    count_60 = 0;
    player_color_2a = 0;
    box_x0_2e = 0;
    box_y0_30 = 0;
    box_x1_32 = 0;
    box_y1_34 = 0;
    speed_mult_64 = 0;
    frame_duration_68 = 0;
    replay_delay_6c = 0;
    count_36 = 0;
    is_loaded_14 = 0;
    entry_1c = 0;
    sound_3c = 0;
    mirroring_mode_74 = 0;
    old_color_flag_28 = 0;
    layer_29 = 0;
    transparent_selection_2c = 0;
    attack_sound_used_40 = 0;
    sequence_type_70 = 0;
    data_38 = 0;
    ents_44 = 0;
    editor_flag_75 = 0;
    return this;
}

// 0x525080 — load the record from the data file (constructor body; the caller
// does new(0x78)). The +0x75 byte exists from data version 10.72 on.
MATCH_FUNC(0x525080)
RGE_Sprite* RGE_Sprite::Init_525080(int fd, RGE_Sound** sounds, RGE_Color_Table** table)
{
    short idx;
    table_18 = table;
    field_20 = 0;
    field_24 = 0;
    sub_4BE980(fd, name_48, 0x15);
    sub_4BE980(fd, name_00, 0xd);
    sub_4BE980(fd, &slp_10, 4);
    sub_4BE980(fd, &is_loaded_14, 1);
    sub_4BE980(fd, &old_color_flag_28, 1);
    sub_4BE980(fd, &layer_29, 1);
    sub_4BE980(fd, &player_color_2a, 2);
    sub_4BE980(fd, &transparent_selection_2c, 1);
    sub_4BE980(fd, &box_x0_2e, 2);
    sub_4BE980(fd, &box_y0_30, 2);
    sub_4BE980(fd, &box_x1_32, 2);
    sub_4BE980(fd, &box_y1_34, 2);
    sub_4BE980(fd, &count_36, 2);
    sub_4BE980(fd, &idx, 2);
    sub_4BE980(fd, &attack_sound_used_40, 1);
    sub_4BE980(fd, &count_5e, 2);
    sub_4BE980(fd, &count_60, 2);
    sub_4BE980(fd, &speed_mult_64, 4);
    sub_4BE980(fd, &frame_duration_68, 4);
    sub_4BE980(fd, &replay_delay_6c, 4);
    sub_4BE980(fd, &sequence_type_70, 1);
    sub_4BE980(fd, &id_72, 2);
    sub_4BE980(fd, &mirroring_mode_74, 1);
    if (g_save_version_6611fc >= 10.72f)
        sub_4BE980(fd, &editor_flag_75, 1);
    else
        editor_flag_75 = 0;
    sound_3c = (idx >= 0) ? sounds[idx] : 0;
    if (count_36 > 0) {
        data_38 = (T525Delta*)calloc_5F8FF0(count_36, 0x10);
        sub_4BE980(fd, data_38, count_36 * 16);
    } else {
        data_38 = 0;
    }
    if (attack_sound_used_40) {
        ents_44 = (T525Ent*)calloc_5F8FF0(count_60, 0x14);
        for (int i = 0; i < count_60; i++) {
            for (int j = 0; j < 3; j++) {
                short k;
                sub_4BE980(fd, &ents_44[i].val[j], 2);
                sub_4BE980(fd, &k, 2);
                ents_44[i].sound[j] = (k >= 0) ? sounds[k] : 0;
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
RGE_Sprite* RGE_Sprite::Init_525300(void* f, short id, RGE_Sound** sounds)
{
    short mir, type, layer, flag2, flag4, sel, flag1, flag8, cnt_sound, sound;
    short pal_idx, ncues;
    short prev = -1;
    short n = 0;
    id_72 = id;
    table_18 = 0;
    field_20 = 0;
    field_24 = 0;
    if (fscanf_5FE1FC(f, " %s %s %d %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %f %f %f %hd %hd %hd %hd",
            name_48, name_00, &slp_10, &count_5e, &count_60, &mir, &type, &layer, &player_color_2a,
            &flag4, &sel, &flag1, &flag2, &flag8, &box_x0_2e, &box_y0_30, &box_x1_32, &box_y1_34,
            &speed_mult_64, &frame_duration_68, &replay_delay_6c, &sound, &count_36, &pal_idx, &ncues) == -1)
        return this;
    is_loaded_14 = 0;
    entry_1c = 0;
    sound_3c = (pal_idx >= 0) ? sounds[pal_idx] : 0;
    if (mir > 0)
        mirroring_mode_74 = (count_60 >> 2) + (count_60 >> 1);
    else
        mirroring_mode_74 = 0;
    old_color_flag_28 = (unsigned char)type;
    layer_29 = (unsigned char)layer;
    transparent_selection_2c = (unsigned char)sel;
    editor_flag_75 = (unsigned char)sound;
    attack_sound_used_40 = ncues > 0;
    sequence_type_70 = flag1 > 0;
    if (flag2)
        sequence_type_70 += 2;
    if (flag4)
        sequence_type_70 += 4;
    if (flag8)
        sequence_type_70 += 8;
    if (count_36 > 0) {
        data_38 = (T525Delta*)calloc_5F8FF0(count_36, 0x10);
        for (short i = 0; i < count_36; i++) {
            fscanf_5FE1FC(f, " %hd %hd %hd %hd", &data_38[i].id_00, &data_38[i].x_08,
                &data_38[i].y_0a, &data_38[i].frame_0c);
        }
    } else {
        data_38 = 0;
    }
    if (attack_sound_used_40) {
    ents_44 = (T525Ent*)calloc_5F8FF0(count_60, 0x14);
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
            ents_44[facing].sound[n] = sounds[snd];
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
class TSpriteRec_5255B0 : public RGE_Sprite {
public:
    ~TSpriteRec_5255B0();
};
MATCH_FUNC(0x5255B0)
TSpriteRec_5255B0::~TSpriteRec_5255B0()
{
    if (entry_1c && is_loaded_14) {
        delete entry_1c;
        is_loaded_14 = 0;
    }
    entry_1c = 0;
    if (ents_44) {
        free_5F90B0((char*)ents_44);
        ents_44 = 0;
    }
    if (data_38) {
        free_5F90B0((char*)data_38);
        data_38 = 0;
    }
    table_18 = 0;
}

// 0x525610 — resolve the delta list's sprite indices against the loaded
// sprite table (-1 = this record), then reset the lazy shape.
MATCH_FUNC(0x525610)
void RGE_Sprite::Link_525610(RGE_Sprite** sprites)
{
    if (count_36 > 0 && data_38 != 0) {
        for (short i = 0; i < count_36; i++) {
            T525Delta* d = &data_38[i];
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
void RGE_Sprite::Save_525670(int fd)
{
    int idx = -1;
    if (sound_3c)
        idx = sound_3c->id_0c;
    sub_4BEBD0(fd, name_48, 0x15);
    sub_4BEBD0(fd, name_00, 0xd);
    sub_4BEBD0(fd, &slp_10, 4);
    sub_4BEBD0(fd, &is_loaded_14, 1);
    sub_4BEBD0(fd, &old_color_flag_28, 1);
    sub_4BEBD0(fd, &layer_29, 1);
    sub_4BEBD0(fd, &player_color_2a, 2);
    sub_4BEBD0(fd, &transparent_selection_2c, 1);
    sub_4BEBD0(fd, &box_x0_2e, 2);
    sub_4BEBD0(fd, &box_y0_30, 2);
    sub_4BEBD0(fd, &box_x1_32, 2);
    sub_4BEBD0(fd, &box_y1_34, 2);
    sub_4BEBD0(fd, &count_36, 2);
    sub_4BEBD0(fd, &idx, 2);
    sub_4BEBD0(fd, &attack_sound_used_40, 1);
    sub_4BEBD0(fd, &count_5e, 2);
    sub_4BEBD0(fd, &count_60, 2);
    sub_4BEBD0(fd, &speed_mult_64, 4);
    sub_4BEBD0(fd, &frame_duration_68, 4);
    sub_4BEBD0(fd, &replay_delay_6c, 4);
    sub_4BEBD0(fd, &sequence_type_70, 1);
    sub_4BEBD0(fd, &id_72, 2);
    sub_4BEBD0(fd, &mirroring_mode_74, 1);
    sub_4BEBD0(fd, &editor_flag_75, 1);
    if (data_38)
        sub_4BEBD0(fd, data_38, count_36 * 16);
    if (attack_sound_used_40) {
        for (int i = 0; i < count_60; i++) {
            for (int j = 0; j < 3; j++) {
                int k;
                if (ents_44[i].sound[j])
                    k = ents_44[i].sound[j]->id_0c;
                else
                    k = -1;
                sub_4BEBD0(fd, &ents_44[i].val[j], 2);
                sub_4BEBD0(fd, &k, 2);
            }
        }
    }
}

MATCH_FUNC(0x525870)
void RGE_Sprite::Set_525870(int unused)
{
    this->entry_1c = 0;
    this->is_loaded_14 = 1;
}

// 0x525880 — play the frame-transition sounds between frames `from` and
// `to` (wrapping when to < from): the record sound (+0x3C) on a restart and
// the facing's three cue sounds (+0x44) whose frame lies in the range. Pan
// and volume come from the unit (0x52C240) when there is one.
#include "ui/C_cluster_51FB60.hpp"
#include "sim/C_vt627094.hpp"   // folded: T525880Unit
MATCH_FUNC(0x525880)
void RGE_Sprite::Sound_525880(short from, short to, short facing, RGE_Static_Object* u, int pan, int vol)
{
    if (facing >= count_60)
        facing = 0;
    if (from == to)
        return;
    if (sound_3c && (from == 0 || (to < from && to != 0))) {
        if (u) {
            if (u->SoundPos_52C240(&pan, &vol))
                sound_3c->Play_51FF10(2, pan, vol, -1, -1);
        } else
            sound_3c->Play_51FF10(2, pan, vol, -1, -1);
    }
    if (!attack_sound_used_40)
        return;
    if (from < to) {
        for (int i = 0; i < 3; i++) {
            int v = ents_44[facing].val[i];
            if (v <= -1)
                return;
            if (v >= from && v < to) {
                if (u) {
                    if (u->SoundPos_52C240(&pan, &vol))
                        ents_44[facing].sound[i]->Play_51FF10(2, pan, vol, -1, -1);
                } else
                    ents_44[facing].sound[i]->Play_51FF10(2, 0, 0, -1, -1);
            }
        }
    } else {
        for (int i = 0; i < 3; i++) {
            int v = ents_44[facing].val[i];
            if (v <= -1)
                return;
            if (v >= from || v < to) {
                if (u) {
                    if (u->SoundPos_52C240(&pan, &vol))
                        ents_44[facing].sound[i]->Play_51FF10(2, pan, vol, -1, -1);
                } else
                    ents_44[facing].sound[i]->Play_51FF10(2, pan, vol, -1, -1);
            }
        }
    }
}

// 0x525A40 — map a facing (a1) to a frame index (base a2). Mirrored records
// (+0x74) fold facings outside [count_60/4, field_74] and return 1 (draw flipped).
MATCH_FUNC(0x525A40)
bool RGE_Sprite::Frame_525A40(int a1, int a2, int* frame)
{
    if (mirroring_mode_74 && count_60 == 2) {
        *frame = a2;
        return *(bool*)&a1;
    }
    if (mirroring_mode_74 && (a1 > mirroring_mode_74 || a1 < count_60 >> 2)) {
        if (a1 > count_60 >> 1)
            *frame = (count_60 >> 1) - a1 + count_60;
        else
            *frame = (count_60 >> 1) - a1;
        *frame = (*frame - (count_60 >> 2)) * count_5e + a2;
        return 1;
    }
    if (mirroring_mode_74) {
        *frame = (a1 - (count_60 >> 2)) * count_5e + a2;
        return 0;
    }
    *frame = count_5e * a1 + a2;
    return 0;
}

#ifndef MATCHED_NATIVE
void __cdecl sub_499BC0(char** dst, char* a, char* b);   // *dst = a + b (allocated)
void __cdecl sub_619860(int color);
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "globals.hpp"
struct S7407B0 { char pad_00[0x78]; short* field_78; };
extern S7407B0* g_draw_list_7407b0;
#endif

// 0x525B00 — draw the record: lazily load <name>.shp (timed into app stat
// slot 0xB), set the shared draw globals, pick the colour from table_18 or the
// caller's palette, then draw via the plain or mirrored shape blitter.
MATCH_FUNC(0x525B00)
void RGE_Sprite::Draw_525B00(int a1, int a2, int x, int y, RGE_Color_Table* pal, TDrawArea* area, unsigned char a7)
{
#ifndef MATCHED_NATIVE
    char* name = 0;
    int frame;
    if (a2 >= count_5e)
        a2 = 0;
    if (entry_1c == 0) {
        if (!is_loaded_14)
            return;
        sub_499BC0(&name, name_00, ".shp");
        unsigned long t0 = timeGetTime();
        entry_1c = new TShape(name, slp_10);
        g_game_6645c4->Add_41C800(0xb, timeGetTime() - t0);
        free_5F90B0(name);
    }
    field_24 = 0;
    int m = layer_29;
    g_shape_draw_arg_7407a4 = m;
    if (m < a7)
        g_shape_draw_arg_7407a4 = a7;
    if (g_draw_list_7407b0) {
        g_draw_list_7407b0->field_78 = 0;
        if (box_x0_2e)
            g_draw_list_7407b0->field_78 = &box_x0_2e;
    }
    if (Frame_525A40(a1, a2, &frame)) {
        if (player_color_2a < 0) {
            if (pal)
                sub_619860(pal->f_0C);
            entry_1c->Draw_51F1A0(area, x, y, frame, 0);
        } else {
            if (table_18[player_color_2a])
                sub_619860(table_18[player_color_2a]->f_0C);
            entry_1c->Draw_51F1A0(area, x, y, frame, 0);
        }
    } else {
        if (player_color_2a < 0) {
            if (pal)
                sub_619860(pal->f_0C);
            entry_1c->Draw_51EFF0(area, x, y, frame, 0);
        } else {
            if (table_18[player_color_2a])
                sub_619860(table_18[player_color_2a]->f_0C);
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
// 2026-12-23 wave 11 (13 -> 9): the delta is read as data_38[i].x throughout (no pointer local). Left: the #0
// web still joins the loop's offset IV and takes esi from the entry; the original has n there and separate
// zeros. 7000 spellings of the guard, loop, delta access and returns: 9.
WIP_FUNC(0x525D20)
int RGE_Sprite::Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, RGE_Color_Table* pal, TDrawArea* area, unsigned char a9)
{
    if (frame >= count_60)
        frame = 0;
    short n = count_36;
    if (n > 0 && data_38 != 0) {
        for (int i = 0; i < count_36; i++) {
            if (data_38[i].frame_0c < 0 || data_38[i].frame_0c == frame) {
                RGE_Sprite* c = data_38[i].sprite_04;
                int sf = c->count_60 * frame / count_60;
                if (c->layer_29 <= 10)
                    c->Draw_525B00(sf, a2, data_38[i].x_08 + x0, data_38[i].y_0a + y0, pal, area, a9);
                else
                    c->Draw_525B00(sf, a2, data_38[i].x_08 + x1, data_38[i].y_0a + y1, pal, area, a9);
            }
        }
    } else {
        if (layer_29 <= 10)
            Draw_525B00(frame, a2, x0, y0, pal, area, a9);
        else
            Draw_525B00(frame, a2, x1, y1, pal, area, a9);
        return 1;
    }
}

// 0x525E50 — draw only the type-0x14 parts (children with +0x29 == 20, or
// this record). The delta-list path returns the loop count (one shared i).
MATCH_FUNC(0x525E50)
char RGE_Sprite::Draw_525E50(int frame, int a2, int x, int y, RGE_Color_Table* pal, TDrawArea* area)
{
    int i;
    if (frame >= count_60)
        frame = 0;
    if (count_36 > 0 && data_38 != 0) {
        for (i = 0; i < count_36; i++) {
            RGE_Sprite* c = data_38[i].sprite_04;
            T525Delta* d = &data_38[i];
            if (c->layer_29 == 0x14 && (d->frame_0c < 0 || d->frame_0c == frame))
                c->Draw_525B00(c->count_60 * frame / count_60, a2, d->x_08 + x, d->y_0a + y, pal, area, 0);
        }
    } else {
        if (layer_29 == 0x14)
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
char RGE_Sprite::Draw_525F50(int frame, int a2, int x, int y, RGE_Color_Table* pal, TDrawArea* area, unsigned char skip)
{
    int i;
    void** pp = (void**)&data_38;
    if (frame >= count_60)
        frame = 0;
    if (count_36 > 0 && data_38 != 0) {
        for (i = 0; i < count_36; i++) {
            RGE_Sprite* c = ((T525Delta*)*pp)[i].sprite_04;
            T525Delta* d = &((T525Delta*)*pp)[i];
            if (c->layer_29 != skip && c->layer_29 < 0x14 && (d->frame_0c < 0 || d->frame_0c == frame))
                c->Draw_525B00(c->count_60 * frame / count_60, a2, d->x_08 + x, d->y_0a + y, pal, area, 0);
        }
    } else {
        if (layer_29 != skip && layer_29 < 0x14)
            Draw_525B00(frame, a2, x, y, pal, area, 0);
        i = 1;
    }
    return i;
}


// 0x526060 — the frame's box (0x51EB90), lazily loading <name>.shp first
// (timed into app stat slot 0xB); 0 when the record has no shape.
MATCH_FUNC(0x526060)
int RGE_Sprite::Box_526060(int* x0, int* y0, int* x1, int* y1, int frame)
{
#ifndef MATCHED_NATIVE
    if (entry_1c == 0) {
        if (is_loaded_14) {
            char* name = 0;
            sub_499BC0(&name, name_00, ".shp");
            unsigned long t0 = timeGetTime();
            entry_1c = new TShape(name, slp_10);
            g_game_6645c4->Add_41C800(0xb, timeGetTime() - t0);
            free_5F90B0(name);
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
int RGE_Sprite::Box_526160(short* minx, short* miny, short* maxx, short* maxy, int a1, int a2)
{
#ifndef MATCHED_NATIVE
    if (entry_1c == 0) {
        if (is_loaded_14) {
            char* name = 0;
            sub_499BC0(&name, name_00, ".shp");
            unsigned long t0 = timeGetTime();
            entry_1c = new TShape(name, slp_10);
            g_game_6645c4->Add_41C800(0xb, timeGetTime() - t0);
            free_5F90B0(name);
        } else {
            return 0;
        }
    }
    if ((box_x0_2e || box_x1_32) && (box_y0_30 || box_y1_34)) {
        *minx = box_x0_2e;
        *miny = box_y0_30;
        *maxx = box_x1_32;
        *maxy = box_y1_34;
        return 1;
    }
    *minx = 0;
    *miny = 0;
    *maxx = 0;
    *maxy = 0;
    if (count_36 > 0 && data_38) {
        for (int i = 0; i < count_36; i++) {
            if (transparent_selection_2c > 0) {
                data_38[i].sprite_04->Bounds_526350(minx, miny, maxx, maxy,
                    data_38[i].sprite_04->count_60 * a1 / count_60, a2,
                    data_38[i].x_08, data_38[i].y_0a);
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
int RGE_Sprite::Bounds_526350(short* minx, short* miny, short* maxx, short* maxy, int a1, int a2, short ox, short oy)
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
unsigned char RGE_Sprite::MinType_526430()
{
    if (count_36 == 0)
        return layer_29;
    unsigned char m = 0x14;
    for (short i = 0; i < count_36; i++) {
        unsigned char t = data_38[i].sprite_04->layer_29;
        if (t < m)
            m = t;
    }
    return m;
}




// 0x526470 — hit test (x, y): inside the +0x2E..+0x34 box when one is set,
// else the delta children (offset, frame rescaled) or this record (0x526550).
MATCH_FUNC(0x526470)
char RGE_Sprite::Hit_526470(short x, short y, int frame, int a4)
{
    if (box_x0_2e != 0 || box_x1_32 != 0) {
        if (box_y0_30 != 0 || box_y1_34 != 0) {
            if (x >= box_x0_2e && x <= box_x1_32 && y >= box_y0_30 && y <= box_y1_34)
                return 1;
        }
    }
    if (count_36 > 0 && data_38 != 0) {
        for (int i = 0; i < count_36; i++) {
            RGE_Sprite* c = data_38[i].sprite_04;
            T525Delta* d = &data_38[i];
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
// Matched 2026-12-22 (wave 7, parked 8 -> 0): each arm tests the whole box positively and returns 1
// (`if (x >= x0 && x <= x1 && y >= y0 && y <= y1) return 1;`, mirrored x in the other arm), then breaks
// to the shared `return 0`: the two arms' y tests become one cross-jumped tail like the original's.
MATCH_FUNC(0x526550)
char RGE_Sprite::Hit_526550(short x, short y, int frame, int a4)
{
#ifndef MATCHED_NATIVE
    int f;
    int x0, y0, x1, y1;
    if (entry_1c == 0) {
        if (is_loaded_14) {
            char* name = 0;
            sub_499BC0(&name, name_00, ".shp");
            unsigned long t0 = timeGetTime();
            entry_1c = new TShape(name, slp_10);
            g_game_6645c4->Add_41C800(0xb, timeGetTime() - t0);
            free_5F90B0(name);
        } else {
            return 0;
        }
    }
    if (a4 > count_5e)
        a4 = 0;
    char mir = Frame_525A40(frame, a4, &f);
    switch (transparent_selection_2c) {
    case 2:
        if (entry_1c) {
            entry_1c->FrameRect_51EB90(&x0, &y0, &x1, &y1, f);
            if (mir) {
                if (x >= -x1 && x <= -x0 && y >= y0 && y <= y1)
                    return 1;
            } else {
                if (x >= x0 && x <= x1 && y >= y0 && y <= y1)
                    return 1;
            }
            break;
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
class T526710Anim { public: T526710Anim(RGE_Sprite* g, int a2, int a3); char pad_00[0x2c]; };
class T526710Static { public: T526710Static(RGE_Sprite* g, int a2, int a3, unsigned char shadow); char pad_00[0x18]; };
MATCH_FUNC(0x526710)
void* RGE_Sprite::MakeSprite_526710(int a1, int a2)
{
    if (sequence_type_70 & 1)
        return new T526710Anim(this, a2, a1);
    return new T526710Static(this, a2, a1, 1);
}
#endif

// 0x5267D0 — 1 when any delta child (or, without a delta list, this record)
// has +0x29 <= 5.
MATCH_FUNC(0x5267D0)
int RGE_Sprite::Small_5267D0()
{
    if (count_36 > 0 && data_38 != 0) {
        for (int i = 0; i < count_36; i++) {
            if (data_38[i].sprite_04->layer_29 <= 5)
                return 1;
        }
    } else if (layer_29 <= 5) {
        return 1;
    }
    return 0;
}

// 0x526810 — age the lazily loaded shape: +0x24 accumulates time since
// first use (+0x20 = last tick); after 180 s unused the shape is freed.
MATCH_FUNC(0x526810)
void RGE_Sprite::Age_526810(int now)
{
    if (is_loaded_14 && entry_1c) {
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
