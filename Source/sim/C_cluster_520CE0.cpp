#include "C_cluster_520CE0.hpp"
#include "sim/C_cluster_5207B0.hpp"
#include "sim/C_cluster_5200F0.hpp"
#include <string.h>
#pragma intrinsic(memset)

extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
extern int __cdecl sub_5FDCD4(char* a1, int a2, int a3);           // _open
extern int __cdecl sub_5FDA2B(int a1);                             // _close
extern char* __cdecl sub_5FCC80(char* a1, char* a2);               // strstr
extern void* __cdecl sub_5F8F60(int a1);                           // operator new
extern void* __cdecl sub_5F8F80(int size);                         // malloc
extern void __cdecl Free_5F90B0(void* p);                          // free

// The original's sprintf calls behave as fixed-arity prototypes: VC6 defers
// the operator-new pops across them (add esp,0x14/0x18), which it never does
// before a call through a variadic prototype. Call through these casts.
typedef int (__cdecl *Sprintf3)(char*, char*, char*);
typedef int (__cdecl *Sprintf4)(char*, char*, char*, char*);
typedef int (__cdecl *Sprintf5)(char*, char*, char*, char*, char*);

extern "C" int cv_ui_520cc0;
extern "C" int cv_ui_520dd0;
extern "C" int cv_ui_520e10;
extern "C" int cv_ui_520e50;
extern "C" int cv_ui_520e90;
extern "C" int cv_ui_520ed0;

// 0x520CC0 — sound manager constructor: store a1/a2, then full reset. Written
// as a this-returning method so the address suffix names it (header also
// declares the real ctor for `new` in 0x41E070).
MATCH_FUNC(0x520CC0)
C_cluster_520CE0* C_cluster_520CE0::Init_520CC0(int a1, int a2)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520cc0;
#endif
    field_c = a1;
    hwnd_4 = a2;
    Reset_520D20();
    return this;
}

// 0x520CE0 — sound manager teardown: free the +0x7C list, release the +0x80
// entries, fclose +0x5B4, close the +0x5BC handle; the trailing +0x59C test
// guards a trace nop.
#ifdef MATCHED_NATIVE
#define TRACE_NOP_520CE0 ;
#else
#define TRACE_NOP_520CE0 __asm nop
#endif
extern int __cdecl sub_5FCD00(void* f);                    // fclose
MATCH_FUNC(0x520CE0)
void C_cluster_520CE0::Teardown_520CE0()
{
    FreeSounds_521870();
    ReleaseAll_521970();
    if (field_5b4)
        sub_5FCD00((void*)field_5b4);
    if (list_wnd_5bc)
        DestroyWnd_522C50();
    if (next_id_59c)
        TRACE_NOP_520CE0
}

MATCH_FUNC(0x520DD0)
void C_cluster_520CE0::CopyName_520DD0(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520dd0;
#endif
    if (a1)
        strcpy(name_84, a1);
}

MATCH_FUNC(0x520E10)
void C_cluster_520CE0::CopyName_520E10(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520e10;
#endif
    if (a1)
        strcpy(name_188, a1);
}

MATCH_FUNC(0x520E50)
void C_cluster_520CE0::CopyName_520E50(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520e50;
#endif
    if (a1)
        strcpy(name_28c, a1);
}

MATCH_FUNC(0x520E90)
void C_cluster_520CE0::CopyName_520E90(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520e90;
#endif
    if (a1)
        strcpy(name_390, a1);
}

MATCH_FUNC(0x520ED0)
void C_cluster_520CE0::CopyName_520ED0(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520ed0;
#endif
    if (a1)
        strcpy(name_494, a1);
}

// 0x520F10 — stop everything: free the +0x7C list, release each +0x598 entry,
// then clear the counters.
MATCH_FUNC(0x520F10)
void C_cluster_520CE0::StopAll_520F10()
{
    FreeSounds_521870();
    ReleaseAll_521970();
    next_id_59c = 0;
    field_5b0 = 0;
    loaded_count_5a4 = 0;
    field_5a0 = 0;
    entry_count_598 = 0;
    field_5a8 = 0;
}

extern "C" int cv_ui_520f50;
extern "C" int cv_ui_521090;

MATCH_FUNC(0x520F50)
void C_cluster_520CE0::SetInt_520F50(int v)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520f50;
#endif
    dsound_70 = v;
}

MATCH_FUNC(0x520F60)
int C_cluster_520CE0::NextId_520F60()
{
    return next_id_59c++;
}

// 0x520F70 — seek a loaded sound's open file to offset v (v > 0).
extern int __cdecl sub_5FDFB5(int fd, int off, int origin);        // _lseek
MATCH_FUNC(0x520F70)
int C_cluster_520CE0::Seek_520F70(int id, int v)
{
    T5210D0Rec* rec = (T5210D0Rec*)Find_5219E0(id);
    if (!rec)
        return 0;
    if (!rec->fh_214)
        return 0;
    if (v <= 0)
        return 0;
    sub_5FDFB5(rec->fh_214, v, 0);
    return 1;
}

// 0x520FB0 — list the playing sounds: for each +0x7C record whose buffer
// reports playing/looping, copy its name into names (0x104 stride) and its
// streamed position into pos; stops after max entries. Returns the count.
// WIP (38 diff lines): the early `return 0` is laid out at the end (orig: inline
// right after the test, before the late ebx/esi/edi pushes) and the param copies
// (out, dst) are stored before the loop-entry test instead of after it.
// Tried: n local vs field_7c retest, decl placement, copies inside the loop,
// for-loop form, compare spellings, permute.py --pragmas (no exact form).
WIP_FUNC(0x520FB0)
int C_cluster_520CE0::ListPlaying_520FB0(int max, char* names, int* pos)
{
    if (!sounds_7c || max < 0)
        return 0;
    int count = 0;
    unsigned long status = 0;
    int* out = pos;
    char* dst = names;
    T5210D0Node* n = sounds_7c;
    while (n) {
        T5210D0Node* next = n->next_4;
        if (n->rec_8 && n->rec_8->dsbuf_258
            && ((TDSoundBuf*)n->rec_8->dsbuf_258)->lpVtbl->GetStatus((TDSoundBuf*)n->rec_8->dsbuf_258, &status) == 0
            && (status & 5)) {
            strcpy(dst, n->rec_8->name_8);
            dst += 0x104;
            *out++ = n->rec_8->pos_21c;
            if (++count >= max)
                break;
        }
        n = next;
    }
    return count;
}

MATCH_FUNC(0x521090)
int C_cluster_520CE0::LoadEx_521090(int a1, int a2, int a3, int a4)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_521090;
#endif
    buf_seconds_78 = a4;
    int r = Load_5210D0((char*)a1, a2, a3);
    if (r != -1 && (a2 & 1))
        field_5b0++;
    return r;
}

// 0x5210D0 — load a sound: unless a3, probe "<+0x84><name>" and remember
// whether it is missing; append a new {prev,next,rec} node to the +0x7C list
// with a zeroed 0x2E4 record, build its path (missing: "<+0x494>game\<+0x84>
// <name>", else "<+0x84><name>" or bare name for a3), store a2, open it as
// mp3 (0x522920) or wav (0x5223E0), then give it the next 0x520F60 id and bump
// the +0x5A4/+0x598 counts. On failure unlink and free the node, return -1.
// The append path (list not empty) writes "%s%s" into the path where the
// first-node path writes the name (original bug), and uses "%s%s%s" for the
// missing case. Each mp3/wav arm carries its own success and failure tails
// (VC6 cross-jumps them into the original's single copies).
MATCH_FUNC(0x5210D0)
int C_cluster_520CE0::Load_5210D0(char* name, int a2, int a3)
{
    int missing;
    char buf[0x104];
    if (a3 == 0)
    {
        ((Sprintf4)sub_5FCE14)(buf, "%s%s", name_84, name);
        int fh = sub_5FDCD4(buf, 0, 0x100);
        if (fh == -1)
        {
            missing = 1;
            goto have;
        }
        sub_5FDA2B(fh);
    }
    missing = 0;
have:
    if (sounds_7c == 0)
    {
        sounds_7c = (T5210D0Node*)sub_5F8F60(0xc);
        sounds_7c->prev_0 = 0;
        sounds_7c->next_4 = 0;
        sounds_7c->rec_8 = (T5210D0Rec*)sub_5F8F60(0x2e4);
        memset(sounds_7c->rec_8, 0, 0x2e4);
        ((Sprintf3)sub_5FCE14)(sounds_7c->rec_8->name_8, "%s", name);
        if (missing)
            ((Sprintf5)sub_5FCE14)(sounds_7c->rec_8->path_10c, "%sgame\\%s%s",
                       name_494, name_84, name);
        else if (a3 == 0)
            ((Sprintf4)sub_5FCE14)(sounds_7c->rec_8->path_10c, "%s%s", name_84, name);
        else
            ((Sprintf3)sub_5FCE14)(sounds_7c->rec_8->path_10c, "%s", name);
        sounds_7c->rec_8->field_4 = a2;
        if (sub_5FCC80(name, ".mp3"))
        {
            sounds_7c->rec_8->mp3_298 = 1;
            if (OpenMp3_522920(sounds_7c->rec_8) != 0)
            {
                sounds_7c->rec_8->id_0 = NextId_520F60();
                loaded_count_5a4++;
                entry_count_598++;
                return sounds_7c->rec_8->id_0;
            }
            else
            {
                Free_5F90B0(sounds_7c->rec_8);
                Free_5F90B0(sounds_7c);
                sounds_7c = 0;
                return -1;
            }
        }
        else
        {
            sounds_7c->rec_8->mp3_298 = 0;
            if (OpenWav_5223E0(sounds_7c->rec_8) != 0)
            {
                sounds_7c->rec_8->id_0 = NextId_520F60();
                loaded_count_5a4++;
                entry_count_598++;
                return sounds_7c->rec_8->id_0;
            }
            else
            {
                Free_5F90B0(sounds_7c->rec_8);
                Free_5F90B0(sounds_7c);
                sounds_7c = 0;
                return -1;
            }
        }
    }

    T5210D0Node* n = sounds_7c;
    while (n->next_4)
        n = n->next_4;
    n->next_4 = (T5210D0Node*)sub_5F8F60(0xc);
    n->next_4->prev_0 = n;
    n->next_4->next_4 = 0;
    n->next_4->rec_8 = (T5210D0Rec*)sub_5F8F60(0x2e4);
    memset(n->next_4->rec_8, 0, 0x2e4);
    ((Sprintf4)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s%s", name_84, name);
    if (missing)
        ((Sprintf5)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s%s%s",
                   name_494, name_84, name);
    else if (a3 == 0)
        ((Sprintf4)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s%s", name_84, name);
    else
        ((Sprintf3)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s", name);
    n->next_4->rec_8->field_4 = a2;
    if (sub_5FCC80(name, ".mp3"))
    {
        n->next_4->rec_8->mp3_298 = 1;
        if (OpenMp3_522920(n->next_4->rec_8) != 0)
        {
            n->next_4->rec_8->id_0 = NextId_520F60();
            loaded_count_5a4++;
            entry_count_598++;
            return n->next_4->rec_8->id_0;
        }
        else
        {
            Free_5F90B0(n->next_4->rec_8);
            Free_5F90B0(n->next_4);
            n->next_4 = 0;
            return -1;
        }
    }
    else
    {
        n->next_4->rec_8->mp3_298 = 0;
        if (OpenWav_5223E0(n->next_4->rec_8) != 0)
        {
            n->next_4->rec_8->id_0 = NextId_520F60();
            loaded_count_5a4++;
            entry_count_598++;
            return n->next_4->rec_8->id_0;
        }
        else
        {
            Free_5F90B0(n->next_4->rec_8);
            Free_5F90B0(n->next_4);
            n->next_4 = 0;
            return -1;
        }
    }
}

MATCH_FUNC(0x5214E0)
void C_cluster_520CE0::M_5214E0()
{
    if (disabled_0 == 0) {
        this->Hook_521580();
        this->Hook_521500();
        this->ResetList_522C30();
    }
}

// 0x521470 — release one key. Gate on +0x00; remember the Find_5219B0 hit in a
// register across Find_5219E0. A +0x7C hit releases through 0x521AC0 and
// decrements +0x5A4; on that miss the remembered +0x80 hit releases through
// 0x521A10 and decrements +0x5A0. Only those two tails reach the shared
// +0x5A8 increment; every miss returns 0.
// WIP: same 112-byte instruction set as the original but VC6 merges the two
// identical success tails at the later site; the original keeps the first.
// Original layout: 5A4 path, tail, then the 5A0 path with `jmp tail`. Tried
// (batch 12): one shared tail after if/else, goto into the first branch's
// tail, an ok flag, early returns, inverted Find_5219E0 test: VC6 always puts
// the 5A0 path inline before the tail.
// Sweep 2: goto-into-tail placed after the 5A4 return (both label orders), a
// trailing `success:` label, if/else-if, `while` for the 5A0 test, early
// `field_0 != 0` return: all keep the 5A0 path inline before the tail.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Wave 6: jumps.sh shows the merge `L386 -> L392` (5A4 tail jumps into the
// 5A0 copy, the head of the join's pred list); the original keeps the first
// copy. if/else with one tail, a goto tail, 5A0-first inverted test, an ok
// flag and while(r) give the same layout.
WIP_FUNC(0x521470)
int C_cluster_520CE0::Release_521470(int a1)
{
    if (disabled_0 == 0)
    {
        int t = Find_5219B0(a1);
        if (Find_5219E0(a1) != 0)
        {
            if (FreeSound_521AC0(a1) == 0)
                return 0;
            loaded_count_5a4--;
            field_5a8++;
            return 1;
        }
        if (t != 0 && FreeBuffer_521A10(a1) != 0)
        {
            field_5a0--;
            field_5a8++;
            return 1;
        }
    }
    return 0;
}

extern void __stdcall sub_5EE620(int dec);
extern void __stdcall sub_5EE2F0(int dec);
extern void __stdcall sub_5F0190(int dec);

// 0x521870 — free the +0x7C sound list: close each record's file, release its
// DS buffer, tear down the mp3 decoder, then free record and node.
MATCH_FUNC(0x521870)
void C_cluster_520CE0::FreeSounds_521870()
{
    T5210D0Node* n;
    T5210D0Node* next;
    if (sounds_7c) {
        for (n = sounds_7c; n; n = next) {
            next = n->next_4;
            if (n->rec_8) {
                if (n->rec_8->fh_214)
                    sub_5FDA2B(n->rec_8->fh_214);
                if (n->rec_8->dsbuf_258) {
                    ((TDSoundBuf*)n->rec_8->dsbuf_258)->lpVtbl->Release((TDSoundBuf*)n->rec_8->dsbuf_258);
                    n->rec_8->dsbuf_258 = 0;
                }
                if (n->rec_8->mp3_298) {
                    if (n->rec_8->buf_2cc)
                        Free_5F90B0(n->rec_8->buf_2cc);
                    if (n->rec_8->buf_2d0)
                        Free_5F90B0(n->rec_8->buf_2d0);
                    sub_5EE620(n->rec_8->dec_29c);
                    sub_5EE2F0(n->rec_8->dec_29c);
                    sub_5F0190(n->rec_8->dec_29c);
                    n->rec_8->dec_29c = 0;
                }
                Stub_5EA410(n->rec_8->id_0);
                Free_5F90B0(n->rec_8);
                n->rec_8 = 0;
            }
            Free_5F90B0(n);
        }
        sounds_7c = 0;
    }
}

// 0x521970 — for each of the field_598 entries, look it up on the +0x80 chain
// and hand its id to 0x521A10.
MATCH_FUNC(0x521970)
void C_cluster_520CE0::ReleaseAll_521970()
{
    int i;
    for (i = 0; i < entry_count_598; i++) {
        int* e = (int*)Find_5219B0(i);
        if (e)
            FreeBuffer_521A10(*e);
    }
}

MATCH_FUNC(0x5219B0)
int C_cluster_520CE0::Find_5219B0(int a2)
{
    int* v2 = buffers_80;
    while (v2) {
        if (*(int*)(*(int*)((char*)v2 + 8)) == a2)
            return *(int*)((char*)v2 + 8);
        v2 = *(int**)((char*)v2 + 4);
    }
    return 0;
}

MATCH_FUNC(0x5219E0)
int C_cluster_520CE0::Find_5219E0(int a2)
{
    int* v2 = (int*)sounds_7c;
    while (v2) {
        if (*(int*)(*(int*)((char*)v2 + 8)) == a2)
            return *(int*)((char*)v2 + 8);
        v2 = *(int**)((char*)v2 + 4);
    }
    return 0;
}

// +0x80 chain records: id at +0x00, DirectSound buffer at +0x4C.
struct T521A10Rec {
    int id_0;                     // +0x00
    char pad_04[0x4c - 4];
    TDSoundBuf* buf_4c;           // +0x4C
};
struct T521A10Node {
    T521A10Node* prev_0;          // +0x00
    T521A10Node* next_4;          // +0x04
    T521A10Rec* rec_8;            // +0x08
};

// 0x521A10 — unlink the +0x80 entry with this id: stop and release its
// buffer, then free record and node. 0 when not found.
MATCH_FUNC(0x521A10)
int C_cluster_520CE0::FreeBuffer_521A10(int a1)
{
    T521A10Node* head = (T521A10Node*)buffers_80;
    T521A10Node* n = (T521A10Node*)buffers_80;   // second read: keeps n a copy of head
    for (; n; n = n->next_4)
        if (n->rec_8->id_0 == a1)
            goto found;
    return 0;
found:
    T521A10Node* prev = n->prev_0;
    T521A10Node* next = n->next_4;
    if (n == head)
        buffers_80 = (int*)next;
    if (prev)
    {
        if (next)
            prev->next_4 = next;
        else
            prev->next_4 = 0;
    }
    if (next)
        next->prev_0 = prev;
    if (n)
    {
        n->rec_8->buf_4c->lpVtbl->Stop(n->rec_8->buf_4c);
        n->rec_8->buf_4c->lpVtbl->Release(n->rec_8->buf_4c);
        n->rec_8->buf_4c = 0;
    }
    Stub_5EA410(n->rec_8->id_0);
    Free_5F90B0(n->rec_8);
    n->rec_8 = 0;
    Free_5F90B0(n);
    return 1;
}

extern void __stdcall sub_5EE620(int dec);
extern void __stdcall sub_5EE2F0(int dec);
extern void __stdcall sub_5F0190(int dec);

// 0x521AC0 — unlink the +0x7C sound with this id: close its file, release its
// DS buffer, tear down the mp3 decoder, then free record and node.
MATCH_FUNC(0x521AC0)
int C_cluster_520CE0::FreeSound_521AC0(int a1)
{
    T5210D0Node* head = sounds_7c;
    T5210D0Node* n;
    if (!head)
        return 0;
    for (n = sounds_7c; n; n = n->next_4)
        if (n->rec_8->id_0 == a1)
            goto found;
    return 0;
found:
    T5210D0Node* prev = n->prev_0;
    T5210D0Node* next = n->next_4;
    if (n == head)
        sounds_7c = next;
    if (prev)
    {
        if (next)
            prev->next_4 = next;
        else
            prev->next_4 = 0;
    }
    if (next)
        next->prev_0 = prev;
    if (n->rec_8->fh_214)
        sub_5FDA2B(n->rec_8->fh_214);
    if (n->rec_8->dsbuf_258) {
        ((TDSoundBuf*)n->rec_8->dsbuf_258)->lpVtbl->Release((TDSoundBuf*)n->rec_8->dsbuf_258);
        n->rec_8->dsbuf_258 = 0;
    }
    if (n->rec_8->mp3_298) {
        if (n->rec_8->buf_2cc)
            Free_5F90B0(n->rec_8->buf_2cc);
        if (n->rec_8->buf_2d0)
            Free_5F90B0(n->rec_8->buf_2d0);
        sub_5EE620(n->rec_8->dec_29c);
        sub_5EE2F0(n->rec_8->dec_29c);
        sub_5F0190(n->rec_8->dec_29c);
        n->rec_8->dec_29c = 0;
    }
    Stub_5EA410(n->rec_8->id_0);
    Free_5F90B0(n->rec_8);
    n->rec_8 = 0;
    Free_5F90B0(n);
    return 1;
}

// IDirectSoundBuffer slot 4 (+0x10) GetCurrentPosition, +0x48 Stop.
struct T521BE0BufVtbl {
    char pad_00[0x10];
    long (__stdcall *GetCurrentPosition)(void* self, unsigned long* play, unsigned long* write);
    char pad_14[0x48 - 0x14];
    long (__stdcall *Stop)(void* self);
};
struct T521BE0Buf { T521BE0BufVtbl* vt; };
#ifdef MATCHED_NATIVE
#define TRACE_NOP_521BE0
#else
#define TRACE_NOP_521BE0 __asm nop
#endif

// 0x521BE0 — streaming poll for rec: read the play cursor; when it crossed
// into the other half, refill the half just played (0x521DC0 / 0x521F30) or,
// once the data end was reached in that half and passed, stop and rewind
// (0x5220B0). Remembers the cursor in +0x23C. Always 0.
MATCH_FUNC(0x521BE0)
int C_cluster_520CE0::StreamPoll_521BE0(int a1)
{
    T5210D0Rec* rec = (T5210D0Rec*)a1;
    unsigned long play = 0;
    unsigned long write = 0;
    T521BE0Buf* b = (T521BE0Buf*)rec->dsbuf_258;
    if (b->vt->GetCurrentPosition(b, &play, &write) != 0)
        return 0;
    if (play > rec->half0End_284 && (unsigned long)rec->field_23c < (unsigned long)rec->half1Off_28c)
    {
        if (rec->eof_22c && rec->eofHalf_230 == 1)
        {
            if (play >= (unsigned long)rec->endPos_240)
            {
                ((T521BE0Buf*)rec->dsbuf_258)->vt->Stop(rec->dsbuf_258);
                Rewind_5220B0(rec);
            }
        }
        else
            Refill0_521DC0(rec);
        field_5b8++;
    }
    if (play < (unsigned long)rec->half1Off_28c && (unsigned long)rec->field_23c > rec->half0End_284)
    {
        if (rec->eof_22c && rec->eofHalf_230 == 2)
        {
            ((T521BE0Buf*)rec->dsbuf_258)->vt->Stop(rec->dsbuf_258);
            Rewind_5220B0(rec);
        }
        else
            Refill1_521F30(rec);
        field_5b8++;
    }
    if (play > rec->half0End_284 && (unsigned long)rec->field_23c > rec->half0End_284
        && rec->eof_22c && rec->eofHalf_230 == 2 && play >= (unsigned long)rec->endPos_240)
    {
        ((T521BE0Buf*)rec->dsbuf_258)->vt->Stop(rec->dsbuf_258);
        Rewind_5220B0(rec);
    }
    if (play < (unsigned long)rec->half1Off_28c && (unsigned long)rec->field_23c < (unsigned long)rec->half1Off_28c
        && rec->eof_22c && rec->eofHalf_230 == 1 && play >= (unsigned long)rec->endPos_240)
    {
        ((T521BE0Buf*)rec->dsbuf_258)->vt->Stop(rec->dsbuf_258);
        Rewind_5220B0(rec);
    }
    if (play < (unsigned long)rec->half1Off_28c && (unsigned long)rec->field_23c < (unsigned long)rec->half1Off_28c)
    {
        if ((unsigned long)rec->field_23c > play)
        {
            TRACE_NOP_521BE0
        }
        else
        {
            TRACE_NOP_521BE0
        }
    }
    if (play > rec->half0End_284 && (unsigned long)rec->field_23c > rec->half0End_284)
    {
        if ((unsigned long)rec->field_23c > play)
        {
            TRACE_NOP_521BE0
            rec->field_23c = play;
            return 0;
        }
        TRACE_NOP_521BE0
    }
    rec->field_23c = play;
    return 0;
}


extern int __cdecl sub_5FDADE(int fd, void* buf, int n);           // _read
extern int __cdecl sub_5FDFB5(int fd, int off, int origin);        // _lseek
extern int __cdecl sub_5FFF63(int fd);
extern void __stdcall sub_5F0880(int a1);
extern void __stdcall sub_5EE620(int dec);
extern int __stdcall sub_5EF7A0(int dec, void* buf);
extern void __stdcall sub_5F0810(int a1, void* a2, int a3);

// IDirectSound at +0x70: slot 3 (+0x0C) is CreateSoundBuffer.
struct T522920DSVtbl {
    void* pad_00[3];
    long (__stdcall *CreateSoundBuffer)(void* self, int* desc, void** out, void* outer);
};
struct T522920DS {
    T522920DSVtbl* vt;
};

// mp3 decoder handle (+0x29C) as seen by 0x5221D0 / 0x522640.
struct T522Mp3Info {
    char pad_00[8];
    unsigned long frame_8;        // +0x08 decoded frame bytes
    int bytes_c;                  // +0x0C bytes per sample
    int stereo_10;                // +0x10
    unsigned long rate_14;        // +0x14
};
struct T522Mp3In { char pad_00[0x14]; int h_14; };
struct T522Mp3Dec {
    int pad_00;
    T522Mp3In* in_4;              // +0x04 input stream
    char pad_08[0x14 - 8];
    T522Mp3Info* info_14;         // +0x14
};
struct T5223E0Hdr {
    char riff_0[4];
    unsigned long riffSize_4;
    char wave_8[4];
    char fmt_c[4];
    unsigned long fmtSize_10;
    unsigned short tag_14;
    unsigned short channels_16;
    unsigned long rate_18;
    unsigned long avg_1c;
    unsigned short align_20;
    unsigned short bits_22;
    char data_24[4];
    unsigned long dataSize_28;
};
extern int __cdecl sub_5FDCD4(char* a1, int a2, int a3);           // _open
extern int __cdecl sub_5FDA2B(int a1);                             // _close
extern int __cdecl sub_5FDFA4(int fd);                             // _tell
extern int __cdecl sub_5FF7F0(const char* a, const char* b, int n); // strncmp
extern int __stdcall sub_5EDA60(int* a1);
extern void __stdcall sub_5F08B0(void* a1);
extern void __stdcall sub_5EDCC0(int a1, void* a2);
extern int __stdcall sub_5EE200(int a1, int a2, int a3);
extern int __stdcall sub_5EE380(int dec);
extern void __stdcall sub_5F0190(int dec);
extern void __stdcall sub_5EE2F0(int dec);

#ifdef MATCHED_NATIVE
#define TRACE_NOP_5221D0
#define TRACE_INT3_5221D0 ;
#else
#define TRACE_NOP_5221D0 __asm nop
#define TRACE_INT3_5221D0 __asm int 3
#endif
#pragma intrinsic(memcpy)

// 0x521DC0 — refill streaming half 0 (+0x280/+0x288) of rec's buffer: lock
// it, pre-fill silence (0x522190), then unless the lock came up short or the
// data already ended, decode mp3 frames (0x5221D0) or read the next wav data;
// hitting the end records it in +0x22C/+0x230/+0x240. 1 when refilled.
// WIP (bucket LAYOUT): the short-lock unlock+return-0 block is placed at the
// end (orig: inline, the lock failure jumps into its epilogue), and the first
// partial-read block is register-allocated differently so the second one is
// not cross-jumped into it (orig shares the _read call). Tried: lock-wrapped
// if/else forms, `size > n`, single-`left` form (merges both B blocks but not
// the layout), permute.py --pragmas (best "s" 145 vs 186).
WIP_FUNC(0x521DC0)
int C_cluster_520CE0::Refill0_521DC0(T5210D0Rec* rec)
{
    void* p;
    unsigned long n;
    if (((TDSoundBuf*)rec->dsbuf_258)->lpVtbl->Lock((TDSoundBuf*)rec->dsbuf_258, rec->half0Off_280, rec->half0Size_288, &p, &n, 0, 0, 0) != 0)
        return 0;
    Silence_522190(rec, p, n);
    if (n < (unsigned long)rec->half0Size_288 || rec->eof_22c) {
        ((TDSoundBuf*)rec->dsbuf_258)->lpVtbl->Unlock((TDSoundBuf*)rec->dsbuf_258, p, n, 0, 0);
        return 0;
    }
    if (rec->mp3_298) {
        DecodeMp3_5221D0(rec, p, n, 1);
    } else if (rec->read_228 == 0) {
        if (rec->dataSize_224 < rec->half0Size_288) {
            int r = sub_5FDADE(rec->fh_214, p, rec->dataSize_224);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
            rec->eof_22c = 1;
            rec->eofHalf_230 = 1;
            rec->endPos_240 = rec->half0Off_280 + r;
        } else {
            int r = sub_5FDADE(rec->fh_214, p, rec->half0Size_288);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
        }
    } else if (rec->dataSize_224 - rec->read_228 < rec->half0Size_288) {
            int r = sub_5FDADE(rec->fh_214, p, rec->dataSize_224 - rec->read_228);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
            rec->eof_22c = 1;
            rec->eofHalf_230 = 1;
            rec->endPos_240 = rec->half0Off_280 + r;
    } else {
            int r = sub_5FDADE(rec->fh_214, p, rec->half0Size_288);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
    }
    ((TDSoundBuf*)rec->dsbuf_258)->lpVtbl->Unlock((TDSoundBuf*)rec->dsbuf_258, p, n, 0, 0);
    return 1;
}

// 0x521F30 — the same refill for streaming half 1 (+0x28C/+0x294).
// WIP: same two layout misses as 0x521DC0 (shared source shape).
WIP_FUNC(0x521F30)
int C_cluster_520CE0::Refill1_521F30(T5210D0Rec* rec)
{
    void* p;
    unsigned long n;
    if (((TDSoundBuf*)rec->dsbuf_258)->lpVtbl->Lock((TDSoundBuf*)rec->dsbuf_258, rec->half1Off_28c, rec->half1Size_294, &p, &n, 0, 0, 0) != 0)
        return 0;
    Silence_522190(rec, p, n);
    if (n < (unsigned long)rec->half1Size_294 || rec->eof_22c) {
        ((TDSoundBuf*)rec->dsbuf_258)->lpVtbl->Unlock((TDSoundBuf*)rec->dsbuf_258, p, n, 0, 0);
        return 0;
    }
    if (rec->mp3_298) {
        DecodeMp3_5221D0(rec, p, n, 2);
    } else if (rec->read_228 == 0) {
        if (rec->dataSize_224 < rec->half1Size_294) {
            int r = sub_5FDADE(rec->fh_214, p, rec->dataSize_224);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
            rec->eof_22c = 1;
            rec->eofHalf_230 = 2;
            rec->endPos_240 = rec->half1Off_28c + r;
        } else {
            int r = sub_5FDADE(rec->fh_214, p, rec->half1Size_294);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
        }
    } else if (rec->dataSize_224 - rec->read_228 < rec->half1Size_294) {
            int r = sub_5FDADE(rec->fh_214, p, rec->dataSize_224 - rec->read_228);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
            rec->eof_22c = 1;
            rec->eofHalf_230 = 2;
            rec->endPos_240 = rec->half1Off_28c + r;
    } else {
            int r = sub_5FDADE(rec->fh_214, p, rec->half1Size_294);
            if (r < 0)
                r = 0;
            rec->read_228 += r;
    }
    ((TDSoundBuf*)rec->dsbuf_258)->lpVtbl->Unlock((TDSoundBuf*)rec->dsbuf_258, p, n, 0, 0);
    return 1;
}

// 0x5220B0 — rewind rec (not for flag-1 records): seek the file back to the
// data start (mp3: to 0, reset the decoder and clear its work buffers),
// then clear the streamed count and end flag.
MATCH_FUNC(0x5220B0)
int C_cluster_520CE0::Rewind_5220B0(T5210D0Rec* rec)
{
    if (!rec)
        return 0;
    if (rec->field_4 & 1)
        return 0;
    if (rec->mp3_298) {
        if (sub_5FDFB5(rec->fh_214, 0, 0) == -1)
            return 0;
        if (rec->dec_29c)
            sub_5F0880(*(int*)(*(int*)(rec->dec_29c + 4) + 0x14));
        if (rec->buf_2cc)
            memset(rec->buf_2cc, 0, 0x1000);
        if (rec->buf_2cc)
            memset(rec->buf_2d0, 0, 0x1200);
        sub_5EE620(rec->dec_29c);
    } else {
        if (sub_5FDFB5(rec->fh_214, rec->dataStart_220, 0) == -1)
            return 0;
    }
    rec->read_228 = 0;
    rec->eof_22c = 0;
    return 1;
}

// 0x522190 — fill n bytes at p with silence for rec's format (0x80 for
// 8-bit samples, else 0).
MATCH_FUNC(0x522190)
int C_cluster_520CE0::Silence_522190(T5210D0Rec* rec, void* p, unsigned long n)
{
    if (!rec)
        return 0;
    if (rec->bits_26a == 8)
        memset(p, 0x80, n);
    else
        memset(p, 0, n);
    return 1;
}

// 0x5221D0 — decode mp3 frames into a locked buffer half: until +0x2DC
// frames are done, read the next 0x1000 file bytes (0x522370) into the
// decoder and decode frames (0x5223C0) into p while it reports ok/need-more
// (0, -600); -0x202 hits a debug break. End of file records the end in
// +0x22C/+0x230/+0x240 (half 1 or 2) and returns 0; a missing decoder
// stream returns 0; otherwise 1.
MATCH_FUNC(0x5221D0)
int C_cluster_520CE0::DecodeMp3_5221D0(T5210D0Rec* rec, void* p, unsigned long n, int half)
{
    if (!rec)
        return 0;
    if (!p)
        return 0;
    char* dst = (char*)p;
    int done = 0;
    int written = 0;
    while (done < rec->frames_2dc) {
        int r = ReadChunk_522370(rec);
        if (r <= 0) {
            rec->eof_22c = 1;
            if (half == 1) {
                rec->eofHalf_230 = 1;
                rec->endPos_240 = rec->half0Off_280 + written;
                return 0;
            }
            rec->eofHalf_230 = 2;
            rec->endPos_240 = rec->half1Off_28c + written;
            return 0;
        }
        T522Mp3Dec* d = (T522Mp3Dec*)rec->dec_29c;
        if (!d || !d->in_4 || !d->in_4->h_14 || !rec->buf_2cc)
            return 0;
        sub_5F0810(d->in_4->h_14, rec->buf_2cc, r);
        int rc = 0;
        while ((rc == 0 || rc == -600) && done < rec->frames_2dc) {
            rc = DecodeFrame_5223C0(rec, rec->buf_2d0);
            if (rc == 0 || rc == -600) {
                memcpy(dst, rec->buf_2d0, ((T522Mp3Dec*)rec->dec_29c)->info_14->frame_8);
                written += ((T522Mp3Dec*)rec->dec_29c)->info_14->frame_8;
                dst += ((T522Mp3Dec*)rec->dec_29c)->info_14->frame_8;
                done++;
            }
            if (rc == -0x202)
                TRACE_INT3_5221D0
        }
        TRACE_NOP_5221D0
    }
    return 1;
}

// 0x522370 — read the next 0x1000 bytes of rec's file into +0x2CC, adding
// them to +0x21C; at end of file run 0x5FFF63 on the handle. Bytes read.
MATCH_FUNC(0x522370)
int C_cluster_520CE0::ReadChunk_522370(T5210D0Rec* rec)
{
    int r = sub_5FDADE(rec->fh_214, rec->buf_2cc, 0x1000);
    if (r != -1) {
        rec->pos_21c += r;
        if (r != 0)
            return r;
        sub_5FFF63(rec->fh_214);
    }
    return 0;
}

// 0x5223C0 — decode the next frame of rec's mp3 into buf.
MATCH_FUNC(0x5223C0)
int C_cluster_520CE0::DecodeFrame_5223C0(T5210D0Rec* rec, void* buf)
{
    return sub_5EF7A0(rec->dec_29c, buf);
}


// 0x5223E0 — open a wav record: _open the path into +0x214 and read the
// 0x2C-byte RIFF header (an open failure falls through with the header
// unread: original bug), require "RIFF" and PCM, skip a "fact" chunk before
// "data", copy the WAVEFORMATEX to +0x25C, size the buffer to +0x78 seconds
// (even), CreateSoundBuffer on +0x70, then record the data start/size and
// split the buffer into the two streaming halves.
// The RIFF/PCM test closes the file in its own copy (VC6 merges it into the
// shared fail tail): that copy's round-robin pick sets the "fact"-skip reads'
// register rotation.
MATCH_FUNC(0x5223E0)
int C_cluster_520CE0::OpenWav_5223E0(T5210D0Rec* rec)
{
    T5223E0Hdr hdr;
    rec->fh_214 = sub_5FDCD4(rec->path_10c, 0x8000, 0);
    if (rec->fh_214 != -1 && sub_5FDADE(rec->fh_214, &hdr, 0x2c) <= 0) {
        sub_5FDA2B(rec->fh_214);
        return 0;
    }
    if (sub_5FF7F0(hdr.riff_0, "RIFF", 4) != 0 || hdr.tag_14 != 1) {
        sub_5FDA2B(rec->fh_214);
        return 0;
    }
    if (sub_5FF7F0(hdr.data_24, "data", 4) != 0) {
        if (sub_5FF7F0(hdr.data_24, "fact", 4) != 0)
            goto fail;
        sub_5FDADE(rec->fh_214, &hdr.dataSize_28, 4);
        sub_5FDADE(rec->fh_214, hdr.data_24, 4);
        sub_5FDADE(rec->fh_214, &hdr.dataSize_28, 4);
    }
    rec->tag_25c = hdr.tag_14;
    rec->channels_25e = hdr.channels_16;
    rec->rate_260 = hdr.rate_18;
    rec->avg_264 = hdr.avg_1c;
    rec->align_268 = hdr.align_20;
    rec->bits_26a = hdr.bits_22;
    rec->cbSize_26c = 0;
    rec->flags_248 = 0x10108;
    rec->desc_244 = 0x14;
    rec->bufBytes_24c = buf_seconds_78 * hdr.avg_1c;
    rec->wfx_254 = &rec->tag_25c;
    rec->reserved_250 = 0;
    while (rec->bufBytes_24c & 1)
        rec->bufBytes_24c++;
    if (((T522920DS*)dsound_70)->vt->CreateSoundBuffer((T522920DS*)dsound_70, &rec->desc_244, &rec->dsbuf_258, 0) != 0)
        return 0;
    rec->dataStart_220 = sub_5FDFA4(rec->fh_214);
    rec->dataSize_224 = hdr.dataSize_28;
    rec->bufSize_234 = rec->bufBytes_24c;
    rec->field_278 = rec->bufBytes_24c;
    rec->field_27c = rec->bufBytes_24c;
    rec->field_23c = 0;
    rec->endPos_240 = 0;
    rec->field_270 = 0;
    rec->half0Off_280 = 0;
    rec->read_228 = 0;
    rec->halfSize_238 = rec->bufBytes_24c >> 1;
    rec->field_274 = rec->bufBytes_24c >> 1;
    rec->half0End_284 = (rec->bufBytes_24c >> 1) - 1;
    rec->half0Size_288 = rec->bufBytes_24c >> 1;
    rec->half1Off_28c = rec->bufBytes_24c >> 1;
    rec->half1End_290 = rec->bufBytes_24c - 1;
    rec->half1Size_294 = rec->bufBytes_24c >> 1;
    return 1;
fail:
    sub_5FDA2B(rec->fh_214);
    return 0;
}

// 0x522640 — prime an mp3 record: open the decoder on +0x29C, read its info
// block, seek and probe it, feed the first 0x1000 file bytes and decode one
// frame; derive the WAVEFORMATEX (16-bit-style from the stream info), size
// the buffer to +0x78 seconds rounded to an even frame count, split it into
// the two streaming halves (frames per half at +0x2DC/+0x2E0), rewind the
// file and reset/close the probe decoder. 0 on any decoder failure.
MATCH_FUNC(0x522640)
int C_cluster_520CE0::PrimeMp3_522640(T5210D0Rec* rec)
{
    if (!rec)
        return 0;
    if (sub_5EDA60(&rec->dec_29c) != 0)
        return 0;
    sub_5F08B0(rec->info_2a0);
    sub_5EDCC0(rec->dec_29c, rec->info_2a0);
    if (rec->dec_29c == 0) {
        sub_5F0190(0);
        return 0;
    }
    if (sub_5EE200(rec->dec_29c, 0, -1) != 0) {
        sub_5F0190(rec->dec_29c);
        return 0;
    }
    if (sub_5EE380(rec->dec_29c) != 0) {
        sub_5F0190(rec->dec_29c);
        return 0;
    }
    int r = sub_5FDADE(rec->fh_214, rec->buf_2cc, 0x1000);
    if (r <= 0) {
        sub_5F0190(rec->dec_29c);
        return 0;
    }
    sub_5F0810(((T522Mp3Dec*)rec->dec_29c)->in_4->h_14, rec->buf_2cc, r);
    if (sub_5EF7A0(rec->dec_29c, rec->buf_2d0) == 0)
        rec->rate_260 = 0;
    rec->tag_25c = 1;
    rec->channels_25e = (((T522Mp3Dec*)rec->dec_29c)->info_14->stereo_10 != 0) + 1;
    rec->rate_260 = ((T522Mp3Dec*)rec->dec_29c)->info_14->rate_14;
    T522Mp3Dec* d = (T522Mp3Dec*)rec->dec_29c;
    rec->bits_26a = (unsigned short)((short)d->info_14->bytes_c << 3);
    rec->avg_264 = d->info_14->bytes_c * rec->rate_260 * rec->channels_25e;
    rec->cbSize_26c = 0;
    rec->align_268 = (unsigned short)((int)(rec->bits_26a * rec->channels_25e) / 8);
    rec->desc_244 = 0x14;
    rec->flags_248 = 0x10108;
    rec->bufBytes_24c = buf_seconds_78 * rec->avg_264;
    rec->reserved_250 = 0;
    rec->wfx_254 = &rec->tag_25c;
    int q = rec->bufBytes_24c / d->info_14->frame_8;
    while (q % 2 != 0)
        q++;
    rec->bufBytes_24c = d->info_14->frame_8 * q;
    rec->dataStart_220 = 0;
    rec->dataSize_224 = 0;
    rec->bufSize_234 = rec->bufBytes_24c;
    rec->field_23c = 0;
    rec->endPos_240 = 0;
    rec->field_270 = 0;
    rec->field_278 = rec->bufBytes_24c;
    rec->field_27c = rec->bufBytes_24c;
    rec->half0Off_280 = 0;
    rec->halfSize_238 = rec->bufBytes_24c >> 1;
    rec->field_274 = rec->bufBytes_24c >> 1;
    rec->half0End_284 = (rec->bufBytes_24c >> 1) - 1;
    rec->half0Size_288 = rec->bufBytes_24c >> 1;
    rec->half1Off_28c = rec->bufBytes_24c >> 1;
    rec->half1End_290 = rec->bufBytes_24c - 1;
    rec->half1Size_294 = rec->bufBytes_24c >> 1;
    rec->read_228 = 0;
    rec->frame_2d4 = d->info_14->frame_8;
    rec->frameCount_2d8 = q;
    rec->frames_2dc = (rec->bufBytes_24c >> 1) / d->info_14->frame_8;
    rec->frames_2e0 = (rec->bufBytes_24c >> 1) / d->info_14->frame_8;
    sub_5FDFB5(rec->fh_214, 0, 0);
    sub_5F0880(((T522Mp3Dec*)rec->dec_29c)->in_4->h_14);
    sub_5EE620(rec->dec_29c);
    sub_5EE2F0(rec->dec_29c);
    sub_5F0190(rec->dec_29c);
    return 1;
}

extern int __stdcall sub_5EDA60(int* a1);                          // mp3 decoder open
extern void __stdcall sub_5F08B0(void* a1);
extern void __stdcall sub_5EDCC0(int a1, void* a2);
extern int __stdcall sub_5EE200(int a1, int a2, int a3);


// A trace macro in the original compiled to a lone `nop` per switch case.
#ifdef MATCHED_NATIVE
#define TRACE_NOP_522920
#else
#define TRACE_NOP_522920 __asm nop
#endif

// 0x522920 — open an mp3 record: _open(path, _O_BINARY) into +0x214, allocate
// and clear the 0x1000/0x1200 work buffers, prime it through 0x522640, open
// the decoder on +0x29C (0x5EDA60), read its info block (0x5F08B0/0x5EDCC0)
// and seek (0x5EE200); either failure frees both buffers. Then set the
// DSBUFFERDESC flags 0x10188 and CreateSoundBuffer(+0x244, +0x258); 1 on
// success, 0 for every HRESULT failure.
// Every error case (and default) of the switch is a lone `nop` before its own
// epilogue, and the function has an ebp frame with `this` spilled to
// [ebp-4]: both come from an `__asm nop` per case (a trace macro in the
// original), reproduced by TRACE_NOP_522920 (empty under MATCHED_NATIVE).
// `__asm nop` without braces runs to end of line, so `break` must be on the
// next line.
MATCH_FUNC(0x522920)
int C_cluster_520CE0::OpenMp3_522920(T5210D0Rec* rec)
{
    rec->fh_214 = sub_5FDCD4(rec->path_10c, 0x8000, 0);
    if (rec->fh_214 == -1)
        return 0;
    rec->buf_2cc = sub_5F8F80(0x1000);
    if (rec->buf_2cc == 0)
        return 0;
    rec->buf_2d0 = sub_5F8F80(0x1200);
    if (rec->buf_2d0 == 0)
        return 0;
    memset(rec->buf_2cc, 0, 0x1000);
    memset(rec->buf_2d0, 0, 0x1200);
    PrimeMp3_522640(rec);
    if (sub_5EDA60(&rec->dec_29c) != 0)
    {
        if (rec->buf_2cc)
            Free_5F90B0(rec->buf_2cc);
        if (rec->buf_2d0)
            Free_5F90B0(rec->buf_2d0);
        return 0;
    }
    sub_5F08B0(rec->info_2a0);
    sub_5EDCC0(rec->dec_29c, rec->info_2a0);
    if (sub_5EE200(rec->dec_29c, 0, -1) != 0)
    {
        if (rec->buf_2cc)
            Free_5F90B0(rec->buf_2cc);
        if (rec->buf_2d0)
            Free_5F90B0(rec->buf_2d0);
        return 0;
    }
    rec->flags_248 = 0x10188;
    T522920DS* ds = (T522920DS*)dsound_70;
    long hr = ds->vt->CreateSoundBuffer(ds, &rec->desc_244, &rec->dsbuf_258, 0);
    if (hr >= 0)
        return 1;
    switch (hr)
    {
        case 0x80004002:          // case order = original body order
            TRACE_NOP_522920
            break;
        case 0x80004001:
            TRACE_NOP_522920
            break;
        case 0x80004005:
            TRACE_NOP_522920
            break;
        case 0x80040110:
            TRACE_NOP_522920
            break;
        case 0x8007000E:
            TRACE_NOP_522920
            break;
        case 0x8878001E:
            TRACE_NOP_522920
            break;
        case 0x8878000A:
            TRACE_NOP_522920
            break;
        case 0x80070057:
            TRACE_NOP_522920
            break;
        case 0x88780032:
            TRACE_NOP_522920
            break;
        case 0x88780082:
            TRACE_NOP_522920
            break;
        case 0x88780064:
            TRACE_NOP_522920
            break;
        case 0x88780096:
            TRACE_NOP_522920
            break;
        case 0x88780078:
            TRACE_NOP_522920
            break;
        case 0x887800A0:
            TRACE_NOP_522920
            break;
        case 0x88780046:
            TRACE_NOP_522920
            break;
        case 0x887800AA:
            TRACE_NOP_522920
            break;
    default:
        TRACE_NOP_522920
        break;
    }
    return 0;
}

extern void (__stdcall *g_pfn_61c2f4)(void* a, int b, int c, int d);
extern void (__stdcall *g_pfn_61c2ec)(void* p);

MATCH_FUNC(0x522C30)
void C_cluster_520CE0::ResetList_522C30()
{
    void* p = list_wnd_5bc;
    if (p)
        g_pfn_61c2f4(p, 0x184, 0, 0);
}

MATCH_FUNC(0x522C50)
void C_cluster_520CE0::DestroyWnd_522C50()
{
    g_pfn_61c2ec(list_wnd_5bc);
    list_wnd_5bc = 0;
}

// 0x5204C0 — walk the +0x79C count, +0x29C pointer table and +0x69C byte
// table on the object pointed to by g_6645c4+0x80, dispatching each entry.
// Not a sound-manager method (offsets run past its 0x5C0 bytes): a local view
// of the 0x7B0 g_6645c4+0x80 screen.
MATCH_FUNC(0x5204C0)
void C_cluster_520CE0::M_5204C0()
{
    for (int i = 0; i < *(int*)((char*)this + 0x79c); i++)
        ((C_cluster_5207B0*)*(int**)((char*)this + 0x29c + i * 4))->Hook_520A80(
            *(char*)((char*)this + i + 0x69c));
}

// 0x521500 — sweep the +0x598 entries through Find_5219E0; for each hit,
// either hand it to 0x521BE0 when 0x5217F0 accepts the +0x00 key, or, when the
// +0x04 bit 1 and +0x210 byte are set, decrement +0x5B0 and pass the key to
// 0x521470.
MATCH_FUNC(0x521500)
void C_cluster_520CE0::Hook_521500()
{
    if (sounds_7c == 0)
        return;
    for (int i = 0; i < entry_count_598; i++)
    {
        int e = Find_5219E0(i);
        if (e != 0)
        {
            if (IsPlaying_5217F0(*(int*)e) != 0)
            {
                StreamPoll_521BE0(e);
            }
            else if ((*(unsigned char*)(e + 4) & 1) != 0 &&
                     *(unsigned char*)(e + 0x210) != 0)
            {
                field_5b0--;
                Release_521470(*(int*)e);
            }
        }
    }
}

// 0x521580 — sweep the +0x598 entries through Find_5219B0; for each entry with
// a non-zero +0x2C byte and +0x08 bit 1, when 0x5217F0 rejects the +0x00 key,
// decrement +0x5B0 and pass the key to 0x521470.
MATCH_FUNC(0x521580)
void C_cluster_520CE0::Hook_521580()
{
    if (buffers_80 == 0)
        return;
    for (int i = 0; i < entry_count_598; i++)
    {
        int e = Find_5219B0(i);
        if (e != 0 && *(unsigned char*)(e + 0x2c) != 0 &&
            (*(unsigned char*)(e + 8) & 1) != 0)
        {
            if (IsPlaying_5217F0(*(int*)e) == 0)
            {
                field_5b0--;
                Release_521470(*(int*)e);
            }
        }
    }
}

// 0x5217F0 — key lookup over the +0x00 gate: try Find_5219E0 then +0x258's
// dispatch table, otherwise Find_5219B0 then +0x4C's table; the successful
// dispatch fills a flags local (VC6 reuses the dead a1 slot for it), which
// then yields 1 for bit 0 or bit 2.
class T5217F0Dispatch {
public:
    char pad_00[0x24];
    int (__stdcall *fn_24)(void* a1, int* a2);
    char pad_28[0x30 - 0x28];
    void (__stdcall *fn_30)(void* a1, int a2, int a3, int a4);
    void (__stdcall *fn_34)(void* a1, int a2);
    char pad_38[0x3c - 0x38];
    int (__stdcall *fn_3c)(void* a1, int a2);
};
class T5217F0Sub {
public:
    T5217F0Dispatch* field_00;
};

MATCH_FUNC(0x5217F0)
int C_cluster_520CE0::IsPlaying_5217F0(int a1)
{
    unsigned int flags;
    if (disabled_0 == 0)
    {
        int t = Find_5219B0(a1);
        int obj = Find_5219E0(a1);
        T5217F0Sub* sub;
        if ((obj != 0 && (sub = *(T5217F0Sub**)(obj + 0x258)) != 0 &&
             sub->field_00->fn_24(sub, (int*)&flags) == 0) ||
            (t != 0 && (sub = *(T5217F0Sub**)(t + 0x4c)) != 0 &&
             sub->field_00->fn_24(sub, (int*)&flags) == 0))
        {
            if (flags & 1)
                return 1;
            flags &= 0xff;      // kept as a separate statement: the folded
            return (flags >> 2) & 1;  // form drops the original's and eax,0xff
        }
    }
    return 0;
}

// 0x521780 — two-argument lookup: gate on +0x00, find through
// Find_5219B0/Find_5219E0, then report success of the +0x258 object's +0x3C
// dispatch (after reading its +0x298 flag) or of the +0x4C subobject's +0x3C
// dispatch; false on every miss.
MATCH_FUNC(0x521780)
int C_cluster_520CE0::SetVolume_521780(int a1, int a2)
{
    if (disabled_0 == 0)
    {
        int t = Find_5219B0(a1);
        int obj = Find_5219E0(a1);
        if (obj != 0)
        {
            // Both arms are identical; VC6 cross-jumps them and leaves the
            // dead test of the +0x298 byte.
            int r;
            T5217F0Sub* sub;
            if (*(unsigned char*)(obj + 0x298) != 0)
            {
                sub = *(T5217F0Sub**)(obj + 0x258);
                r = !sub->field_00->fn_3c(sub, a2);
            }
            else
            {
                sub = *(T5217F0Sub**)(obj + 0x258);
                r = !sub->field_00->fn_3c(sub, a2);
            }
            return r;
        }
        if (t != 0)
        {
            T5217F0Sub* sub = *(T5217F0Sub**)(t + 0x4c);
            return sub->field_00->fn_3c(sub, a2) == 0;
        }
    }
    return 0;
}

// 0x520D20 — full reset: zero the five +0x84/+0x188/+0x28C/+0x390/+0x494
// 0x104-byte blocks, the +0x10 0x60-byte block and the +0x70..+0x80 scalars
// (setting +0x78 to 6), then clear the +0x598..+0x5BC counters and the key.
MATCH_FUNC(0x520D20)
void C_cluster_520CE0::Reset_520D20()
{
    sounds_7c = 0;
    buffers_80 = 0;
    dsound_70 = 0;
    field_74 = 0;
    field_8 = 0;
    buf_seconds_78 = 6;
    memset(name_84, 0, 0x104);
    memset(name_188, 0, 0x104);
    memset(name_28c, 0, 0x104);
    memset(name_390, 0, 0x104);
    memset(name_494, 0, 0x104);
    memset(field_10, 0, 0x60);
    next_id_59c = 0;
    entry_count_598 = 0;
    field_5a0 = 0;
    loaded_count_5a4 = 0;
    field_5a8 = 0;
    field_5b0 = 0;
    volume_5ac = 0;
    field_5b4 = 0;
    list_wnd_5bc = 0;
    field_5b8 = 0;
    disabled_0 = 0;
}
#pragma function(memset)

extern int __stdcall sub_5EE380(int a1);

// 0x5215F0 — one-argument activation of a found entry. Gate on +0x00; resolve
// Find_5219B0 then Find_5219E0; the first hit (t) drives its +0x4C subobject's
// +0x24 flags probe, and on bit 0 clear it runs the +0x3C/+0x34/+0x30
// dispatches and sets t's +0x2C byte. The second hit (obj) drives +0x258's
// subobject the same way; on bit 0 clear it optionally runs sub_5EE380(+0x29C),
// runs +0x3C with this->+0x5AC, +0x34 with obj's +0x280, M_521DC0(obj), copies
// +0x28C into +0x23C, then +0x30 and sets obj's +0x210 byte. Either success
// path returns 1 (bit 0 set short-circuits straight to 1); every miss returns 0.
MATCH_FUNC(0x5215F0)
int C_cluster_520CE0::Play_5215F0(int a1)
{
    if (disabled_0 != 0)
        return 0;
    int t = Find_5219B0(a1);
    int obj = Find_5219E0(a1);
    unsigned int flags;
    if (t != 0)
    {
        if (*(T5217F0Sub**)(t + 0x4c) == 0)
            return 0;
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_24(
            *(T5217F0Sub**)(t + 0x4c), (int*)&flags);
        if (flags & 1)
            goto success;
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_3c(
            *(T5217F0Sub**)(t + 0x4c), volume_5ac);
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_34(
            *(T5217F0Sub**)(t + 0x4c), 0);
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_30(
            *(T5217F0Sub**)(t + 0x4c), 0, 0, 0);
        *(unsigned char*)(t + 0x2c) = 1;
        return 1;
    }
    if (obj != 0)
    {
        if (*(T5217F0Sub**)(obj + 0x258) == 0)
            return 0;
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_24(
            *(T5217F0Sub**)(obj + 0x258), (int*)&flags);
        if (flags & 1)
            goto success;
        if (*(unsigned char*)(obj + 0x298) != 0)
            sub_5EE380(*(int*)(obj + 0x29c));
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_3c(
            *(T5217F0Sub**)(obj + 0x258), volume_5ac);
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_34(
            *(T5217F0Sub**)(obj + 0x258), *(int*)(obj + 0x280));
        Refill0_521DC0((T5210D0Rec*)obj);
        *(int*)(obj + 0x23c) = *(int*)(obj + 0x28c);
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_30(
            *(T5217F0Sub**)(obj + 0x258), 0, 0, 1);
        *(unsigned char*)(obj + 0x210) = 1;
    }
    else
        return 0;
success:
    return 1;
}

// 0x521720 — stop one key: gate on +0x00; a +0x7C hit stops its +0x258
// buffer, otherwise a +0x80 hit stops its +0x4C buffer. 1 when stopped.
MATCH_FUNC(0x521720)
int C_cluster_520CE0::Stop_521720(int a1)
{
    if (disabled_0 == 0)
    {
        int t = Find_5219B0(a1);
        int obj = Find_5219E0(a1);
        if (obj != 0)
        {
            TDSoundBuf* b = *(TDSoundBuf**)(obj + 0x258);
            b->lpVtbl->Stop(b);
            return 1;
        }
        if (t != 0)
        {
            TDSoundBuf* b = *(TDSoundBuf**)(t + 0x4c);
            b->lpVtbl->Stop(b);
            return 1;
        }
    }
    return 0;
}
