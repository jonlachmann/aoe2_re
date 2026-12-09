// C_cluster_4DF990 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_4DF990.hpp"
#include "matched_mem.h"


// 0x4DF990 — clear the word at +0x1232 and forward to 0x4E8180.
class T4E8180 {
public:
    void Other_4E8180();
};
MATCH_FUNC(0x4DF990)
void C_cluster_4DF990::M_4DF990()
{
    *(unsigned short*)((char*)this + 0x1232) = 0;
    ((T4E8180*)this)->Other_4E8180();
}
