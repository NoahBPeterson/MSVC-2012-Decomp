// build: ltcg /EHs-c-
// The vector constructor iterator (??_H), emitted for arrays of two element types, and a caller
// of it. They stand in one file so that the link sees calls with different sizes and counts and
// passes all four arguments.
#include "startup.h"

char *__fastcall getmem(unsigned pool, unsigned size);

struct ArrayElementA {
    ArrayElementA();
    char pad[8];
    static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
};

struct ArrayElementB {
    ArrayElementB();
    char pad[12];
    static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
};

// @ 0x100ec960 exact
void *MakeArrays(unsigned n, int which)
{
    return which ? (void *)new ArrayElementA[n] : (void *)new ArrayElementB[n];
}

// The original calls the iterator that constructs the elements. Without the pragma it is inlined here.
#pragma inline_depth(0)
#pragma optimize("t", on)             // the original was compiled for speed

// The sections, by the hash of their name (sections.cpp), and the start-up function of the table.
extern rwlock *global_symtab_lock;
struct section_s;
// @ 0x10255f30 exact
LockedAccess<section_s *, global_symtab_lock> g_103e5f60[16];
