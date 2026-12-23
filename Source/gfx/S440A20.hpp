#include "ptrint.h"
#ifndef S440A20_HPP
#define S440A20_HPP
// Growable list of object ids: data/count/cap; 0x440A20 grows it to at least n.
class S440A20 {
public:
    int* data_00;                 // +0x00
    int count_04;                 // +0x04
    int pad_08;
    int cap_0c;                   // +0x0C
    int Grow_440A20(int n);
    int At(int i)
    {
        if (i > cap_0c - 1)
            Grow_440A20(i + 1);
        return data_00[i];
    }
};
#endif
