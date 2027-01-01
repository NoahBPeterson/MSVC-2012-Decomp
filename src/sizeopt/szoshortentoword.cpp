// Makes the wide instructions of a block 16 or 32 bits wide where the upper bits do not matter.
#include "symbol.h"
#include "block.h"
#include "func.h"
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(line)
struct tagPROBEINFO;

int SzoInstrChangeable(Tuple *, int);
int SmdResizeWorthIt(Tuple *, int);
void SzoResizeInstr(Tuple *, int);
static __forceinline bool IsWideOrFloat(const TupleType &type)
{
    unsigned base = type.Base();
    return base == 5 || base == 0xf || base == 0xc && type.Size() <= 16 || base == 0xd && type.Size() <= 16 || base == 0xe && type.Size() <= 16;
}
static __forceinline void Shorten(Tuple *t, int size)
{
    if (1 << t->dst->kind & 6 && t->dst->sym->def && t->type.Size() > size && SzoInstrChangeable(t, size) && SmdResizeWorthIt(t, size))
        SzoResizeInstr(t, size);
}
// @ 0x10143870 forced 0,1,2,3,5,6,7,9,11,13,14,15,16,17,18,19,20,21,22,23,26,27,28,29,32,33,34,35,4,24,30,12,10,8/25,31
void SzoShortenToWord(tagBLOCK *block)
{
    for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
        unsigned char kind = t->kind;
        if (kind == 0xd || kind > 0x10 && kind <= 0x1b)
            continue;
        if (IsWideOrFloat(t->type) || t->type.Size() > 8)
            continue;
        Tuple *src = t->src;
        if (src && (src->type.Size() > 8 || (src->type.bits & 0x1f000) == 0x5000))
            continue;
        ((unsigned &)tlsContext.line) = t->line;
        unsigned short line = Read_line(t);
        if (line)
            ((unsigned &)tlsContext.sourceLine) = line + tlsContext.func->firstLine;
        if (!t->dst)
            continue;
        Shorten(t, 2);
        Shorten(t, 4);
    }
}
