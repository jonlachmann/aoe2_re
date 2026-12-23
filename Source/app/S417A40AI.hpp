// S417A40AI.hpp: TU-local records the files app/unitaimodule.cpp, sim/tribe_player.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class S417A40AI {
public:
    virtual void m_0(); virtual void m_4(); virtual void m_8(); virtual void m_C(); virtual void m_10(); virtual void m_14(); virtual void m_18();
    virtual void V_1C(S417A40Notify* n);   // +0x1C
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int id, int a, int b, int c, int d, int* e);   // +0x3C
    virtual int V_40(int id, int a, int b, int* c);   // +0x40
    virtual int V_44(int* a, int* b, int f);   // +0x44
    virtual void m_48(); virtual void m_4C(); virtual void m_50();
    virtual void V_54(int f);   // +0x54
    virtual int V_58(int id, int f);   // +0x58
    virtual void m_5C(); virtual void m_60();
    virtual int V_64(int id, int f);   // +0x64
    virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78();
    virtual int V_7C(int a, int b, int f);   // +0x7C
    virtual void m_80(); virtual void m_84(); virtual void m_88();
    virtual int V_8C(float x, float y, float z, float range, int a, int b);   // +0x8C
    virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual int V_A0(int a, int b);   // +0xA0
    virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8();
    virtual int V_BC(int id);   // +0xBC
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8(); virtual void m_CC(); virtual void m_D0(); virtual void m_D4();
    virtual int V_D8(int a);   // +0xD8
    void F_412BF0(int v);
    void F_413580(S417A40Notify* n);
    int F_413810(Point3i p);
    void F_4156B0(int a, int b);
    void ClearTarget_416D20();
    void F_417250(int id);
    void F_419700(unsigned long t);
    S417A40Obj* Lookup_419790(int id);
    void F_419820();

    S417A40Obj* unit_04;             // +0x04
    char pad_08[8];
    int field_10;                    // +0x10
    char pad_14[PAD(0x14, 28)];
    int order_28;                    // +0x28
    int field_2c;                    // +0x2c
    int field_30;                    // +0x30
    int target_34;                   // +0x34
    int field_38;                    // +0x38
    float tx_3c, ty_40, tz_44;       // +0x3c
    float range_48;                  // +0x48
    char pad_4c[4];
    int field_50;                    // +0x50
    char pad_54[8];
    int field_5c;                    // +0x5c
    char pad_60[PAD(0x3c, 72)];
    int* arr_9c;                     // +0x9c
    int num_a0;                      // +0xa0
    char pad_a4[4];
    int max_a8;                      // +0xa8
    char pad_ac[PAD(0xc0, 196)];
    float hx_16c, hy_170;            // +0x16c
    char pad_174[PAD(0x18, 32)];
    int field_18c;                   // +0x18c

    int Contains(int v) {
        for (int i = 0; i < num_a0; i++) {
            if (i >= max_a8) return 0;
            if (arr_9c[i] == v) return 1;
        }
        return 0;
    }
    void Add(int v) {
        if (num_a0 > max_a8 - 1) {
            int need = num_a0 + 1;
            int size;
            if (need < max_a8) size = need;
            else size = max_a8 + 32 > need ? max_a8 + 32 : need;
            int* p = new int[size];
            if (p != 0) {
                for (int i = 0; i < max_a8 && i < size; i++)
                    p[i] = arr_9c[i];
                delete[] arr_9c;
                arr_9c = p;
                max_a8 = size;
            }
        }
        arr_9c[num_a0] = v;
        num_a0++;
    }
    void AddUnique(int v) { if (!Contains(v)) Add(v); }
    void Remove(int v) {
        int i;
        for (i = 0; i < max_a8; i++)
            if (arr_9c[i] == v) break;
        if (i < max_a8) {
            for (; i < max_a8 - 1; i++)
                arr_9c[i] = arr_9c[i + 1];
            num_a0--;
            if (num_a0 < 0) num_a0 = 0;
        }
    }
};
