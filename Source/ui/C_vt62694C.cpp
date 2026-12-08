#include "C_vt62694C.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td51d380 {
public:
    void Other_51d380();
};
class Sd51D120 {
public:
    Sd51D120* D_51D120(int flags);
};
MATCH_FUNC(0x51D120)
Sd51D120* Sd51D120::D_51D120(int flags)
{
    ((Td51d380*)this)->Other_51d380();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x51D400 — show/hide the 20-row list: set the +0x7E4 text, then with
// `show` shrink it (slot +0x158 place, 0x1CC wide), create the 20 rows once
// (panel_ez slot +0x128, 0x14 apart from y 0x53) and activate them before the
// 0x51D500 refresh; otherwise widen the text to 0x230 and deactivate the rows.
#include "ui/C_pnl_txt.hpp"
extern char g_662be0[];
class C_vt62694C_51D400 {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9)
    V4(10) V4(11) V4(12) V4(13) V4(14) V4(15) V4(16) V4(17)
#undef V4
    virtual void slot_72();
    virtual void slot_73();
    virtual int slot_74(C_vt62694C_51D400* parent, C_vt621F6C** out, char* name, int x, int y,
                        int w, int h, int font, int a9, int a10, int a11);   // +0x128
    virtual void slot_75(); virtual void slot_76(); virtual void slot_77();
    virtual void slot_78(); virtual void slot_79(); virtual void slot_80();
    virtual void slot_81(); virtual void slot_82(); virtual void slot_83();
    virtual void slot_84(); virtual void slot_85();
    virtual void slot_86(C_pnl_txt* child, int x, int y, int w, int h);       // +0x158
    char pad_04[0x7e4 - 4];
    C_pnl_txt* text_7e4;          // +0x7E4
    C_vt621F6C* rows_7e8[20];     // +0x7E8
    void Show_51D400(char* text, char show);
    void Refresh_51D500();
};
MATCH_FUNC(0x51D400)
void C_vt62694C_51D400::Show_51D400(char* text, char show)
{
    text_7e4->slot_63(text, 0);
    if (show) {
        slot_86(text_7e4, 0x28, 0x28, 0x1cc, 0x190);
        if (rows_7e8[0] == 0) {
            for (int i = 0; i < 20; i++)
                if (!slot_74(this, &rows_7e8[i], g_662be0, 0x1a4, i * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
                    return;
        }
        for (int i = 0; i < 20; i++)
            rows_7e8[i]->slot_05(1);
        Refresh_51D500();
    } else {
        slot_86(text_7e4, 0x28, 0x28, 0x230, 0x190);
        for (int i = 0; i < 20; i++)
            if (rows_7e8[i])
                rows_7e8[i]->slot_05(0);
    }
}

MATCH_FUNC(0x51E050)
void C_vt62694C::M_51E050()
{
    ((T4A1160*)this)->Init_4A1160();
}
