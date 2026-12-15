// S47FE40 — the game map's (C_vt6213C0) load-from-file body 0x47FE40, the
// first function of its TU (see the note on the function).
#include "C_vt6213C0.hpp"
#include "ui/C_cluster_480C20.hpp"

extern void __cdecl sub_4BE980(int fd, char* buf, int n);

#ifndef MATCHED_NATIVE
// 0x47FE40 — load what 0x480180 saved: resize (0x47C270), rebuild the +0x8EEC
// object from fd, the two flag bytes, then the tiles: per tile (data version
// >= 7.0) the projected coordinates/shade (< 10.8), terrain and elevation,
// two dropped bytes (< 10.65) and the border flag (10.69..10.8), else the raw
// tile block; then the extents (>= 9.09, 0x47D2C0), the +0x8EF0 object, and
// from 10.8 on re-derive the elevation shading and repaint the whole map.
class T8eec_47FE40 {
public:
    T8eec_47FE40(int fd, C_vt6213C0* map);   // 0x5EC380
    ~T8eec_47FE40();                         // 0x5EC460
    char pad_00[0xc];
};
struct T8ef0_47FE40 { void Load_5DE690(int fd); };
extern float g_6611fc;
// The `height * width` operand order (imul) is exact only when this is the
// first function compiled in its TU (any earlier function, even an empty one,
// flips it; no spelling of the product does), so it starts a TU of its own:
// the original TU boundary is most likely here.
MATCH_FUNC(0x47FE40)
void C_vt6213C0::Load_47FE40(int fd)
{
    int y, x;
    int h;
    int w;
    char b;
    sub_4BE980(fd, (char*)&w, 4);
    sub_4BE980(fd, (char*)&h, 4);
    ((C_cluster_480C20*)this)->Resize_47C270(w, h);
    delete (T8eec_47FE40*)sub_8eec;
    sub_8eec = (M6213Sub8eec*)new T8eec_47FE40(fd, this);
    sub_4BE980(fd, &f8ecd, 1);
    sub_4BE980(fd, &f8ece, 1);
    if (g_6611fc >= 7.0f) {
        for (y = 0; y < height; y++) {
            M6213Tile* t = rows[y];
            for (x = 0; x < width; x++) {
                if (g_6611fc < 10.8f) {
                    sub_4BE980(fd, (char*)&t->f00, 2);
                    sub_4BE980(fd, (char*)&t->f02, 2);
                    sub_4BE980(fd, (char*)&t->f04, 1);
                }
                sub_4BE980(fd, &b, 1);
                t->terrain = b;
                sub_4BE980(fd, &b, 1);
                t->elev = b;
                t->f00 = (short)((y + x) * tileW_8eb4);
                t->f02 = (short)((y - x) * tileH_8eb2 - t->elev * *(short*)((char*)this + 0x8eb6));
                if (g_6611fc < 10.65f) {
                    sub_4BE980(fd, &b, 1);
                    sub_4BE980(fd, &b, 1);
                }
                if (g_6611fc >= 10.69f && g_6611fc < 10.8f) {
                    sub_4BE980(fd, &b, 1);
                    t->flags = b & 1;
                } else {
                    t->flags = 0;
                }
                t->f07 = 0;
                t->f08 = 0xff;
                t->f09 = 0;
                t->f0a = 0;
                t->link_0c = 0;
                t->f0e = 0xff;
                t->f0f = 0;
                t->f10 = 0;
                t->pad_0d = 0;
                *(int*)t->pad_14 = 0;
                t++;
            }
        }
    } else {
        sub_4BE980(fd, (char*)tiles_04, height * width * 0x1c);
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                rows[y][x].pad_0d = 0;
                *(int*)rows[y][x].pad_14 = 0;
            }
        }
    }
    if (g_6611fc >= 9.09f)
        Load_47D2C0(fd);
    ((T8ef0_47FE40*)sub_8ef0)->Load_5DE690(fd);
    if (g_6611fc >= 10.8f) {
        ((C_cluster_480C20*)this)->Elevate_4817A0(0, 0, width - 1, height - 1, 0, 0, 0);
        ((C_cluster_480C20*)this)->Paint_481BA0(0, (int)world_8ee8, 0, 0, width - 1, height - 1, 0, 0, 0);
    }
}

#endif
