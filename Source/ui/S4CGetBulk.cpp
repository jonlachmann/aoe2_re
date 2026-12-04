#include "S4CGetBulk.hpp"

// 0x499C40 — replace `*p` with a heap copy of s (freeing the old string).
extern void __cdecl sub_499C40(char** p, char* s);
// 0x499BC0 — append s to the existing string *p while preserving it.
extern void __cdecl sub_499BC0(char** p, char* old, char* s);

// 0x4CE380 — copy s into the +0x1050 owned string; a null s writes an empty
// string through the existing buffer (no allocation).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CE380)
void S4CGetBulk::M_4CE380(char* s)
{
    if (s != 0)
        strcpy(str_1050, s);
    else
        *str_1050 = 0;
}
#pragma function(strcpy)

// 0x4CF700 — set the +0x1054 owned string: an existing value is appended to,
// otherwise a fresh heap copy replaces it. The address of the field is passed.
MATCH_FUNC(0x4CF700)
void S4CGetBulk::M_4CF700(char* s)
{
    if (str_1054 == 0)
        sub_499C40(&str_1054, s);
    else
        sub_499BC0(&str_1054, str_1054, s);
}
