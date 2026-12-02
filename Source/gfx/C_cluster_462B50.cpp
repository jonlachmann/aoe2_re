// C_cluster_462B50 — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x462B50 — initialize the two +0x00/+0x104 name pointers from the shared
// allocator, then copy the embedded name at +0x108 into the +0x04 buffer.
// strcpy becomes VC6's scan/copy intrinsic under the scoped pragma.
extern char* __cdecl Hook_5FF0A3();
class T462BA0 {
public:
    int Other_462BA0();
};
class S462B50 {
public:
    char* field_00;               // +0x00 name pointer
    char name_04[0x104 - 0x04];   // +0x04 inlined name buffer
    char* field_104;              // +0x104 same pointer
    char src_108[1];              // +0x108 embedded source name
    S462B50* M_462B50();
};

// 0x462BA0 — rebuild the +0x108 embedded name into a full path. It clears the
// 260-byte local path, splits the source through 0x5FF0E6 into drive/dir/
// filename/ext (dir is this+264), and sprintf's "%s%s%s" of dir/filename/ext
// back into this+264 through 0x5FCE14. Declared by the matched 0x462B50 caller
// as T462BA0::Other_462BA0. The original defers one `add esp, 0x30` for all
// three calls; a variadic sprintf prototype would flush pops in two steps.
extern void __cdecl sub_5FF22D(int a1, int a2);
extern void __cdecl sub_5FF0E6(char* full, char* drive, char* dir, char* file, char* ext);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
// MATCHED: calling sprintf through a fixed-arity typedef keeps the pops deferred.
typedef int(__cdecl* Sprintf5_462BA0)(char*, char*, char*, char*, char*);

#pragma intrinsic(strcpy)
MATCH_FUNC(0x462B50)
S462B50* S462B50::M_462B50()
{
    char* p = Hook_5FF0A3();
    field_00 = p;
    field_104 = p;
    ((T462BA0*)this)->Other_462BA0();
    strcpy(name_04, src_108);
    return this;
}
#pragma function(strcpy)
MATCH_FUNC(0x462BA0)
int T462BA0::Other_462BA0()
{
    char Drive[4];
    char Ext[256];
    char Filename[256];
    char FullPath[260];
    sub_5FF22D((int)(size_t)FullPath, 260);
    char* dir = (char*)this + 264;
    sub_5FF0E6(FullPath, Drive, dir, Filename, Ext);
    return ((Sprintf5_462BA0)sub_5FCE14)(dir, (char*)ADDR(0x652a28), dir, Filename, Ext);
}
