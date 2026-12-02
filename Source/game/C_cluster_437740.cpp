#include "C_cluster_437740.hpp"
#include <string.h>
#include "globals.hpp"
extern void __cdecl Hook_4378C0_V(int a1, ...);


class S437710 {
public:
    char pad_00[0x980];
    void Get_437710(int* a, int* b, int* c);
};

class S4373F0 {
public:
    S4373F0* Init_4373F0();
};
MATCH_FUNC(0x4373F0)
S4373F0* S4373F0::Init_4373F0()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    *(int*)((char*)this + 4) = zero;
    *(unsigned char*)((char*)this + 8) = zero;
    *(int*)((char*)this + 0x10) = zero;
    *(int*)((char*)this + 0x14) = zero;
    *(int*)((char*)this + 0x18) = zero;
    *(int*)((char*)this + 0x1c) = -1;
    *(int*)((char*)this + 0xc) = zero;
    return this;
}
MATCH_FUNC(0x437710)
void S437710::Get_437710(int* a, int* b, int* c)
{
    *a = *(int*)((char*)this + 0x980);
    *b = *(int*)((char*)this + 0x984);
    *c = *(int*)((char*)this + 0x988);
}

// 0x437740 — when the index is below count, mark dword +28 in the 36-byte
// record and return the byte index times nine; invalid indices pass through.
MATCH_FUNC(0x437740)
int C_cluster_437740::MarkRecord_437740(unsigned index)
{
    int result = index;
    if (index < this->count) {
        result = 9 * index;
        *(int*)((char*)this->records + 4 * result + 28) = 1;
    }
    return result;
}

// 0x437490 — for every record whose key matches, whose count is nonzero and
// whose state is still -1, report the entry through the empty 0x4378C0 logger
// and mark it through 0x437740.
// Indexed records[i] in every use (no row-pointer local) and one && test:
// a local row pointer makes VC6 hoist the key into a register.
MATCH_FUNC(0x437490)
void C_cluster_437740::M_437490(int key)
{
    Hook_4378C0_V(g_669558, 0x650EAC, key);
    for (unsigned int i = 0; i <= field_4; i++)
    {
        if (records[i].field_10 == key && records[i].field_14 > 0 && records[i].field_1c == -1)
        {
            Hook_4378C0_V(g_669558, 0x650E64, i, records[i].field_8, records[i].field_4,
                          records[i].field_10, records[i].field_14, records[i].field_18,
                          records[i].field_0);
            this->MarkRecord_437740(i);
        }
    }
}

// 0x437100 — initializer: clamp the first argument to at least 0x14 and store
// it at +0x08; clear +0x00/+0x04/+0x10C/+0x8E8/+0x8EC/+0x8F0, set +0x110 = 1,
// fill the 0x1F4-int table at +0x118 with -1 and the 0x20-int table at +0x8FC
// with 0, invoke 0x437210(count), then set +0x984/+0x988 = -1, clear
// +0x980/+0x97C/+0x98C/+0x114 and return this. The fills are plain loops
// (VC6 turns them into rep stosd with the lea edi first; memset puts it last).
MATCH_FUNC(0x437100)
C_cluster_437740* C_cluster_437740::Init_437100(int a1)
{
    if (a1 < 0x14)
        a1 = 0x14;
    count = a1;
    field_0 = 0;
    field_4 = 0;
    field_10c = 0;
    field_8ec = 0;
    field_8f0 = 0;
    field_110 = 1;
    field_8e8 = 0;
    for (int i = 0; i < 0x1f4; i++)
        table_118[i] = -1;
    for (int j = 0; j < 0x20; j++)
        table_8fc[j] = 0;
    field_984 = -1;
    field_980 = 0;
    field_988 = -1;
    field_97c = 0;
    field_98c = 0;
    records = 0;
    Resize_437210(count);
    return this;
}

// 0x437210 — grow the record array to n+1 rows (fails when n < count):
// new[] of 36-byte rows (ctor 0x4373F0, dtor 0x4371D0), copy every live row
// (count +0x14 nonzero) with a fresh copy of its +0xC buffer, delete[] the old
// array, then records = new, count = n (+4 = n too).
struct T437210Row {
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    unsigned char field_8;        // +0x08
    char pad_9[3];
    char* field_c;                // +0x0C owned buffer, field_14 bytes
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    T437210Row();                 // 0x4373F0
    ~T437210Row();                // 0x4371D0
};
MATCH_FUNC(0x437210)
int C_cluster_437740::Resize_437210(unsigned n)
{
#ifdef MATCHED_NATIVE
    // ponytail: native boot keeps the pre-match stub result; the rows' ctor
    // (0x4373F0) is still a weak stub, so new[] here faults. Drop when it's native.
    return 0;
#endif
    if (n < count)
        return 0;
    T437210Row* p = new T437210Row[n + 1];
    if (p == 0)
        return 0;
    field_4 = n;
    if (records != 0)
    {
        for (unsigned i = 0; i <= count; i++)
        {
            if (((T437210Row*)records)[i].field_14 != 0)
            {
                p[i].field_0 = 0;
                p[i].field_4 = 0;
                p[i].field_8 = 0;
                p[i].field_10 = 0;
                p[i].field_14 = 0;
                p[i].field_18 = 0;
                p[i].field_1c = -1;
                p[i].field_0 = ((T437210Row*)records)[i].field_0;
                p[i].field_4 = ((T437210Row*)records)[i].field_4;
                p[i].field_8 = ((T437210Row*)records)[i].field_8;
                int len = ((T437210Row*)records)[i].field_14;
                char* src = ((T437210Row*)records)[i].field_c;
                p[i].field_c = new char[len + 1];
                if (p[i].field_c != 0)
                    memcpy(p[i].field_c, src, len);
                p[i].field_10 = ((T437210Row*)records)[i].field_10;
                p[i].field_14 = ((T437210Row*)records)[i].field_14;
                p[i].field_18 = ((T437210Row*)records)[i].field_18;
            }
        }
        delete[] (T437210Row*)records;
    }
    records = (R437490Row*)p;
    count = n;
    return 1;
}
