// C_scr_vc — the scr_vc panel_ez screen, vtable 0x626B28 (87 slots). Deleting
// dtor 0x51E500 (slot 0) runs the dtor body 0x51E520.
#include "Function.hpp"
#include "ui/C_scr_vc.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td51e520 {
public:
    void Other_51e520();
};
class Sd51E500 {
public:
    Sd51E500* D_51E500(int flags);
};
MATCH_FUNC(0x51E500)
Sd51E500* Sd51E500::D_51E500(int flags)
{
    ((Td51e520*)this)->Other_51e520();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x51E520 — dtor: delete the child panels (+0x7E4..+0x7F0, +0x7F4[3]),
// then the screen base dtor 0x4B9B50. Address-suffixed dtor view over a local
// vptr-carrying base (like 0x503E00).
class T51E520Obj {
public:
    virtual ~T51E520Obj();
};
class B51E520 {
public:
    virtual void vslot_00(int a1);
    ~B51E520();                   // 0x4B9B50
    char pad_04[0x7e4 - 4];
};
class C_scr_vc_51E520 : public B51E520 {
public:
    virtual void vslot_00(int a1);
    ~C_scr_vc_51E520();
    T51E520Obj* field_7e4;        // +0x7E4
    T51E520Obj* field_7e8;        // +0x7E8
    T51E520Obj* field_7ec;        // +0x7EC
    T51E520Obj* field_7f0;        // +0x7F0
    T51E520Obj* field_7f4[3];     // +0x7F4
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51E520)
C_scr_vc_51E520::~C_scr_vc_51E520()
{
    delete field_7e4;
    delete field_7e8;
    delete field_7ec;
    delete field_7f0;
    for (int i = 0; i < 3; i++)
        delete field_7f4[i];
}
#endif

// 0x51E5D0 — slot +0x30 (draw): base draw; with the picture: full redraw
// fill, then draw the picture clipped to (x+0x90, y+0x61)..(x+0x2B3, y+0x180).
class T51E5D0Pic {
public:
    void M_4A9F30(TField20Obj* area, int x, int y, int a4, int a5);
};
MATCH_FUNC(0x51E5D0)
void C_scr_vc::Draw_51E5D0()
{
    Draw_4B9B90();
    if (field_804)
    {
        slot_10(0);
        if (field_38 == 2)
            field_20->Fill_460180(field_24, field_468);
        if (field_20->Lock_45FD90("scr_vc::draw", 1))
        {
            field_20->SetClipBounds_460740(field_0c + 0x90, field_10 + 0x61,
                                           field_0c + 0x2b3, field_10 + 0x180);
            field_804->M_4A9F30(field_20, field_0c + 0x90, field_10 + 0x61, 0, 0);
            field_20->Hook_460660((int)field_24);
            field_20->Unlock_45FE10("scr_vc::draw");
        }
        slot_11();
    }
}

// 0x51E690 — slot +0xC4 (child notify): the three page buttons show the
// victory / scenario / hints text (world +0x6C strings 4, 0, 1); OK closes
// the dialog: back to the game (restarting a paused single-player game), or
// 0x5B9430 when shown before the game started.
class T51E690Str {
public:
    char* M_4CFA00(int a1, int a2);
};
class T51E690World {
public:
    char pad_00[0x6c];
    T51E690Str* field_6c;         // +0x6C scenario strings
};
static inline T51E690World* W51E690() { return (T51E690World*)g_6645c4->field_41c; }
class T51E690Txt : public C_vt621F6C {
public:
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63(char* text);   // +0xFC set text
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51E690)
int C_scr_vc::Notify_51E690(C_vt621F6C* who, int code, int a3, int a4)
{
    if (code == 1)
    {
        if (who == field_7f4[0])
            field_7e8->slot_63(W51E690()->field_6c->M_4CFA00(4, 0));
        if (who == field_7f4[1])
            field_7e8->slot_63(W51E690()->field_6c->M_4CFA00(0, 0));
        if (who == field_7f4[2])
            field_7e8->slot_63(W51E690()->field_6c->M_4CFA00(1, 0));
        if (who == field_7f0)
        {
            if (field_800)
            {
                if (g_6645c4->Get9A9_4217B0() == 1 && g_6645c4->field_B3C == 0)
                    g_6645c4->Hook_41F730(0, 0);
                g_66EA48.M_49F770("Blank Screen", 0);
                g_6645c4->M_421F20();
                g_66EA48.M_49F770("Game Screen", 0);
            }
            else
                g_6645c4->M_5B9430();
            g_66EA48.M_49F960("Mission Dialog");
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
