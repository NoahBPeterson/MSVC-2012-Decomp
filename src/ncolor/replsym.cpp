// build: ltcg
// Choosing a replacement symbol for a value that spans two ranges.
#include "tuple.h"                                  // TupleType with its copy constructor: passed by value as a copy

// The fields of a symbol this function reads: its type, the first symbol of its overlay chain, the chain link, and
// the size and offset of the piece it covers.
struct tagSYM {
    TupleType type;                                 // 0x0
    char pad[8];
    tagSYM *first;                                // 0xc
    tagSYM *next;                                 // 0x10
    char pad2[0x10];
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

// The body of ncolormd/regclass.cpp (0x101ab430), here so the whole-program link knows that the call leaves edx alone:
// the original keeps the walk pointer `p` in edx over it.
__declspec(noinline) int NColMdCanEnregType(TupleType type)
{
    unsigned short kind = (unsigned short)type.bits & 0xfff;
    if (kind > 4 || kind == 3)
        return 0;
    return (type.bits & 0x1f000) != 0x5000;
}
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);

// @ 0x1008f7b0 forced 0,1,12,2,9,10,3,4,5,6,7,8,11
tagSYM *NColGetReplacementSym(tagSYM *a, tagSYM *b)
{
    if (a->size == b->size)
        return b;
    tagSYM *best = a;
    for (tagSYM *p = a->first; p; p = p->next) {
        if (a != p) {
            if (a->offset >= p->size + p->offset)
                continue;
            if (p->offset >= a->size + a->offset)
                continue;
        }
        if (p->size > best->size && NColMdCanEnregType(p->type))
            best = p;
    }
    return SymMakeEquiv(b, a->type, a->size, a->offset - best->offset);
}
