// C_cluster_423670 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// sub_4238D0 (VA 0x4238D0) - member: pointer to entry index (160-byte stride)
// of the table based at +0x220; out of range/null returns global 0x64DB20.
extern char g_64DB20;
class S4238D0 {
public:
    char pad_00[0x218];
    unsigned int count_218;
    char pad_21c[0x220 - 0x21c];
    char* base_220;               // 160-byte entries
    char* Entry(unsigned i) { return base_220 + 160 * i; }
    char* M_4238D0(unsigned a2);
};

// The original recomputes the entry address for the return (inline getter
// called twice); a single local folds the null test into the add's flags.
MATCH_FUNC(0x4238D0)
char* S4238D0::M_4238D0(unsigned a2)
{
    if (Entry(a2) == 0 || a2 > count_218)
        return &g_64DB20;
    return Entry(a2);
}
