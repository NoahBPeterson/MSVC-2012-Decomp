// build: ltcg
// ShouldNotInstrument (bgi.obj): which functions the buffer checks leave alone. The whole-program link knows that
// HasEmptyBody only uses eax, so the function and its flags stay in ecx and edx over the call.
#include "tuple.h"
struct tagSYMBOL;


enum { };

struct tagBLOCK {
    int field_0[7];
    Tuple *first;                                   // 0x1c
};

struct Blocks {
    tagBLOCK *first, *last;
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    int field_4;
    Blocks *blocks;                                 // 0x08
    char field_c[0xe4 - 0xc];
    unsigned flags;                                 // 0xe4
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[0x5c - 0x24];
    unsigned field_5c;                              // 0x5c
};

// The real body (bgi/functions.cpp, 0x101c6dd0).
__declspec(noinline) int HasEmptyBody(tagFUNC *func)
{
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return 0;
    }
    return 1;
}

// The tests stand in separate ifs: in one condition the compiler puts the two bits of symbol->flags into one test.
// @ 0x101c8e30 exact
int ShouldNotInstrument(tagFUNC *func)
{
    if ((func->flags & 0x10000) || HasEmptyBody(func))
        return 1;
    if ((func->symbol->flags & 0x40000000) || (func->symbol->field_5c & 0x2000000))
        return 1;
    if (func->symbol->flags & 0x400)
        return 1;
    if (func->flags & 0x40)
        return 1;
    return 0;
}
