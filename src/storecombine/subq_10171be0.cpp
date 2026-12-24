// Builds the packed memory leaf of an SSA store (storecombine.obj).
#include "tuple.h"

struct MemFlags {
    unsigned scale : 4;
    unsigned : 4;
    unsigned isVolatile : 1;
};
static __forceinline MemFlags &Mem(Tuple *t) { return *(MemFlags *)&t->operandFlags; }

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
unsigned __fastcall ItfNewPAS(unsigned pas, long offset, unsigned size);

// @ 0x10171be0 open 96% other: with the block order 0,1,12,2,3,5,7,8,9,10,11,6,4 and conv ?ItfNewPAS@@YIIIJI@Z align forced only the size for SymMakeEquiv differs: the original computes it in ecx and copies it to edx, ours computes it in edx
Tuple *__fastcall PpSsaCreatePackedMemLeafHelper(Tuple *t, TupleType type)
{
    Tuple *mem;
    if (t->kind != 6) {
        unsigned size = type.bits & 0xfff;
        mem = Tuple::MakeSym(t->opcode, type, SymMakeEquiv(t->sym, type, size, 0));
    } else {

    // Neither link is set when the address has no such part; the original leaves them unset too.
    Tuple *basePrev;
    Tuple *indexPrev;
    Tuple *base = t->src;
    if (base)
        basePrev = base->prev;
    Tuple *index = t->dst;
    if (index)
        indexPrev = index->prev;
    unsigned scale = Mem(t).scale;
    long offset = t->field_38;
    unsigned char align = (unsigned char)t->field_3c;
    tagSYM *sym = t->indirectSym;
    mem = Tuple::MakeIndir(t->opcode, type, sym, offset, base, index,
                                  ItfNewPAS(t->field_28, 0, type.bits & 0xfff), align);
    Tuple *newBase = mem->src;
    Mem(mem).scale = scale;
    if (newBase)
        newBase->prev = basePrev;
    if (mem->dst)
        mem->dst->prev = indexPrev;
    }
    return mem;
}
