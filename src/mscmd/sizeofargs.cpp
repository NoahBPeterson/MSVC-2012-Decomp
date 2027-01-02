// Adds up the stack space that the arguments of a call need.
#include "tuple.h"
struct tagSYMBOL;
#include "symbol.h"
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline unsigned GetSize(Tuple *t) { return *(unsigned short *)&t->type & 0xfff; }
// The definition is read as volatile, as the compiler does it.
static __forceinline Tuple *DefOf(tagSYM *s) { return *(Tuple *volatile *)&s->def; }
// @ 0x101c8e80 forced reg t284 ebx
unsigned SizeOfArgs(Tuple *t)
{
    unsigned size = 0;
    for (Tuple *arg = t->src; arg; arg = arg->next) {
        if (!In(arg->kind, 6))
            continue;
        tagSYM *result = arg->sym;
        if (!DefOf(result))
            continue;
        Tuple *def = DefOf(result);
        if (def->opcode == 0x524) {
            size += GetSize(def);
        } else if (def->opcode == 0x50d) {
            Tuple *src = def->src;
            tagSYM *sym;
            Tuple *call;
            if (In(src->kind, 6) && DefOf(sym = src->sym) && IsKind(DefOf(sym)->kind, 0x12) && (call = DefOf(sym))->intrinNum == 0xba0)
                size += (int)DefOf(call->src->next->sym)->src->reg;
            else
                size += GetSize(def);
        }
    }
    return size;
}
