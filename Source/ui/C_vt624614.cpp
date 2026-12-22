#include "C_vt624614.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_cluster_49F630.hpp"

extern "C" void __cdecl sub_5F90B0(void* p);                  // free
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);     // calloc
#ifndef MATCHED_NATIVE
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);    // sprintf
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, ...); // _open
extern "C" int __cdecl sub_5FDFB5(int fh, int off, int whence);     // _lseek
extern "C" int __cdecl sub_5FDFA4(int fh);                          // _tell
extern "C" int __cdecl sub_5FDADE(int fh, void* buf, int n);        // _read
extern "C" void __cdecl sub_5FDA2B(int fh);                         // _close
#endif

// 0x4D6120 — the credits screen constructor ("Credits Screen", vtable
// 0x624614). Written as the ctor of an address-suffixed view over a local
// screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0), like 0x4EB4B0.
// Reads data\list.cr, picks the scroll delay/step from the registry
// "Processor Speed" value, creates the centred credits list (0x4D6930),
// loads credits2/3.slp and starts the credits music.
extern char g_vt_624614;
extern void* g_66451c;
class T4D6120Reg { public: int M_4BE080(int a1, char* name); };
struct T4D6120Font { int f0, f4, f8; };
class T4D6120List {               // TRIBE_Panel_Credits, 0x1C4 bytes
public:
    T4D6120List(void* parent, int area, int x, int y, int w, int h, int delay,
                int step, int f0, int f4, int f8, char* text);      // 0x4D6930
    char pad_00[0x1c4];
};
class TScr4D6120 {
public:
    TScr4D6120(char* name);       // 0x4B9B30
    ~TScr4D6120();                // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetF8_4A3410(int a, int b);
    char pad_00[0x14];
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[0x20 - 0x1c];
    int field_20;                 // +0x20 draw area
    char pad_24[0xdc - 0x24];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x208 - 0xe0];
    TShape* field_208;      // +0x208 background picture
    char pad_20c[0x7e4 - 0x20c];
};
class C_vt624614_4D6120 : public TScr4D6120 {
public:
    C_vt624614_4D6120();
    T4D6120List* field_7e4;       // +0x7E4
    int field_7e8;
    int field_7ec;
    int field_7f0;
    int field_7f4;
    int field_7f8;
    char pad_7fc[0xc00 - 0x7fc];
    TShape* field_c00[3];   // +0xC00
    int field_c0c[4];             // +0xC0C
    int field_c1c;                // +0xC1C
    int field_c20;                // +0xC20
    int field_c24;                // +0xC24
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D6120)
C_vt624614_4D6120::C_vt624614_4D6120() : TScr4D6120("Credits Screen")
{
    char name[16];
    char* text;
    int fh;
    int size;
    T4D6120Font* font;
    int delay;
    int step;
    int r;
    int i;
    int dd;

    *(void**)this = &g_vt_624614;
    field_7e4 = 0;
    field_7e8 = 1;
    field_7ec = 1;
    field_7f0 = 0;
    field_7f4 = 0;
    field_7f8 = 1;
    field_c1c = 1;
    field_c20 = 0;
    field_c24 = -1;
    for (i = 0; i < 7; i++)
        (&field_c00[0])[i] = 0;
    dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr_cred", 0xc38b, 1))
    {
        field_dc = 1;
        return;
    }
    SetF8_4A3410(0x320, 0x258);
    text = 0;
    fh = sub_5FDCD4("data\\list.cr", 0x8000);
    if (fh != -1)
    {
        sub_5FDFB5(fh, 0, 2);
        size = sub_5FDFA4(fh);
        text = (char*)sub_5F8FF0(size + 1, 0x400);
        if (text)
        {
            sub_5FDFB5(fh, 0, 0);
            sub_5FDADE(fh, text, size);
        }
        sub_5FDA2B(fh);
    }
    font = (T4D6120Font*)g_game_6645c4->Font_41F6A0(0x1f);
    delay = 0x2f;
    step = 2;
    r = ((T4D6120Reg*)g_66451c)->M_4BE080(0, "Processor Speed");
    if (r != -1)
    {
        if (r < 0xd2)
        {
            delay = 0x8d;
            step = 6;
        }
        else if (r < 0x136)
        {
            delay = 0x5e;
            step = 4;
        }
    }
    field_7e4 = new T4D6120List(this, field_20, field_14 / 2 - 200, field_18 / 2 - 150,
                                400, 300, delay, step, font->f0, font->f4, font->f8, text);
    if (text)
        sub_5F90B0(text);
    field_c00[0] = field_208;
    for (i = 1; i < 3; i++)
    {
        sub_5FCE14(name, "credits%d.slp", i + 1);
        field_c00[i] = new TShape(name, i + 0xc3eb);
    }
    if (g_game_6645c4->soundManager_90)
        field_c24 = g_game_6645c4->soundManager_90->LoadEx_521090((int)"stream\\credits.mp3", 0, 0, 1);
}
#endif

class Td4d63f0 {
public:
    void Other_4d63f0();
};
MATCH_FUNC(0x4D63D0)
TRIBE_Screen_Credits* TRIBE_Screen_Credits::D_4D63D0(int flags)
{
    ((Td4d63f0*)this)->Other_4d63f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4D63F0 — credits screen destructor: delete the seven shapes at +0xC00,
// forget the background, delete the credits list, then the screen base dtor
// 0x4B9B50. Written as an address-suffixed dtor view (like 0x4D5920).
class P4D63F0 {
public:
    virtual ~P4D63F0();
};
class B4D63F0 {
public:
    virtual void vslot_00(int a1);
    ~B4D63F0();                   // 0x4B9B50
    char pad_04[0x208 - 4];
    TShape* field_208;      // +0x208
    char pad_20c[0x7e4 - 0x20c];
};
class C_vt624614_4D63F0 : public B4D63F0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624614_4D63F0();
    P4D63F0* field_7e4;           // +0x7E4
    char pad_7e8[0xc00 - 0x7e8];
    TShape* field_c00[7];   // +0xC00
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D63F0)
C_vt624614_4D63F0::~C_vt624614_4D63F0()
{
    int i;
    for (i = 0; i < 7; i++)
    {
        if (field_c00[i])
        {
            delete field_c00[i];
            field_c00[i] = 0;
        }
    }
    field_208 = 0;
    if (field_7e4)
    {
        delete field_7e4;
        field_7e4 = 0;
    }
}
#endif

// 0x4D64A0 — call cleanup helper and report success; five stacked arguments.
#include "ui/C_vt624614.hpp"
MATCH_FUNC(0x4D64A0)
int TRIBE_Screen_Credits::M_4D64A0(int a1, int a2, int a3, int a4, int a5)
{
    (this)->Exit_4D6810();
    return 1;
}

// 0x4D6730 — slot +0x30 draw: in the fade state on a palette-switched draw
// area just clear the panel rect; otherwise draw the three background frames
// once (each as the screen picture), then the screen.
struct T4D6730Dd {
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
};

// 0x4D64B0 — slot +0x4C idle: the credits picture cycle. State 1 waits 10 s,
// then (on a palette display) fades out to black (state 2) or switches at
// once (4); 2 and 5 step the fade; 4 shows the next of the three pictures and
// fades it in (5) before returning to 1. Keeps the music looping and leaves
// once the list has finished or +0xC20 is set.
#include "ui/C_scr_cred.hpp"
#include "game/PalEntry422FF0.hpp"
#include "gfx/TDrawArea.hpp"
#include "gfx/C_cluster_45DF20.hpp"
class S4D6D40Area;
extern void __cdecl FadeStart_4D6D40(S4D6D40Area* area, int target, float duration, char fade_in,
                                     PaletteEntry* src, int a5, int a6);
extern int __cdecl FadeStep_4D6E50();
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start,
                                                                          unsigned int n, void* out);
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D64B0)
int TRIBE_Screen_Credits::Idle_4D64B0()
{
    if (!g_game_6645c4->field_200)
        g_game_6645c4->Hook_421EC0();
    if (field_7f8 == 1) {
        if (field_7f0) {
            if (timeGetTime() - field_7f0 >= 10000) {
                T4D6730Dd* dd = (T4D6730Dd*)render_area_20->DrawSystem_0;
                if (dd->field_3d == 2 || dd->field_3c == 1) {
                    field_7f8 = 2;
                    rgb_bfc[0] = 0;
                    rgb_bfc[1] = 0;
                    rgb_bfc[2] = 0;
                    if (!palette_210)
                        render_area_20->CopyPalette_461C70(pal_7fc);
                    else
                        GetPaletteEntries((void*)palette_210, 0, 0x100, pal_7fc);
                    FadeStart_4D6D40((S4D6D40Area*)render_area_20, *(int*)rgb_bfc, 0.5f, 1, 0, 0xff, -1);
                } else {
                    field_7f8 = 4;
                }
            }
        } else {
            field_7f0 = timeGetTime();
        }
    } else if (field_7f8 == 2) {
        if (FadeStep_4D6E50()) {
            field_7f8 = 4;
            field_7f4 = 0;
            SetRedraw_20(1);
            slot_21();
            ((TDrawSystem*)render_area_20->DrawSystem_0)->Present_45EF10(0);
        }
    } else if (field_7f8 == 4) {
        if (!field_7f4) {
            field_7f4 = timeGetTime();
        } else {
            timeGetTime();
            field_7f8 = 5;
            if (++field_7ec > 3)
                field_7ec = 1;
            bg_pic_208 = pics_c00[field_7ec - 1];
            SetRedraw_20(1);
            slot_21();
            ((TDrawSystem*)render_area_20->DrawSystem_0)->Present_45EF10(0);
            T4D6730Dd* dd = (T4D6730Dd*)render_area_20->DrawSystem_0;
            if (dd->field_3d == 2 || dd->field_3c == 1) {
                FadeStart_4D6D40((S4D6D40Area*)render_area_20, *(int*)rgb_bfc, 0.5f, 2,
                                 (PaletteEntry*)pal_7fc, 0xff, -1);
            } else {
                field_7f8 = 1;
                field_7f0 = timeGetTime();
            }
        }
    } else if (field_7f8 == 5) {
        if (FadeStep_4D6E50()) {
            field_7f8 = 1;
            field_7f0 = timeGetTime();
        }
    }
    TSound_Driver* snd = g_game_6645c4->soundManager_90;
    if (snd && !snd->IsPlaying_5217F0(music_c24))
        snd->Play_5215F0(music_c24);
    if (!field_c20 && !((TRIBE_Panel_Credits*)credits_7e4)->timerGate_1a8)
        return M_4A1160();
    Exit_4D6810();
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D6730)
void TRIBE_Screen_Credits::Draw_4D6730()
{
    if (field_7f8 == 4)
    {
        T4D6730Dd* dd = (T4D6730Dd*)render_area_20->DrawSystem_0;
        if (dd->field_3d == 2 || dd->field_3c == 1)
        {
            render_area_20->Fill_460180(clip_rect_24, 0);
            return;
        }
    }
    if (field_c1c)
    {
        int i;
        for (i = 0; i < 3; i++)
        {
            bg_pic_208 = pics_c00[i];
            M_4B9B90();
        }
        bg_pic_208 = pics_c00[0];
        field_c1c = 0;
    }
    M_4B9B90();
}
#endif

// 0x4D67B0 — slot +0x58 key: Enter or Escape leave the credits.
MATCH_FUNC(0x4D67B0)
int TRIBE_Screen_Credits::Key_4D67B0(int key, int a2, int alt, int ctrl, int shift)
{
    if (key == 0xd || key == 0x1b)
    {
        Exit_4D6810();
        return 1;
    }
    return 0;
}

// 0x4D67D0 — slot +0xC4 child notify: the credits list reports its end.
MATCH_FUNC(0x4D67D0)
int TRIBE_Screen_Credits::Notify_4D67D0(TPanel* who, int code, int a3, int a4)
{
    if (who && who == credits_7e4 && code == 1)
    {
        field_c20 = code;
        return code;
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

// 0x4D6810 — leave the credits: stop the music, then return to the game
// screen if one exists, else build the main menu (0x4EB4B0) and show it.
#include "ui/C_cluster_498F00.hpp"
class T4D6810Menu {
public:
    T4D6810Menu();                // 0x4EB4B0
    char pad_00[0xd2c];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D6810)
void TRIBE_Screen_Credits::Exit_4D6810()
{
    if (g_game_6645c4 && g_game_6645c4->soundManager_90)
        g_game_6645c4->soundManager_90->Release_521470(music_c24);
    if (g_panel_system_66ea48.FindPanel_49F630("Game Screen"))
    {
        g_game_6645c4->Hook_421E60();
        if (g_game_6645c4->music_84)
            ((C_cluster_498F00*)g_game_6645c4->music_84)->Resume_4995B0();
        if (g_game_6645c4->Get9A9_4217B0() == 1 && g_game_6645c4->field_B3C == 0)
            g_game_6645c4->Hook_41F730(0, 0);
        g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
        g_game_6645c4->M_421F20();
        g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
    }
    else
    {
        new T4D6810Menu;
        g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Credits Screen");
}
#endif
