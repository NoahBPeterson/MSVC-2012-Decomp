// Adds up the stack space that the arguments of a call need.
#include "tuple.h"
struct tagSYMBOL;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;
    char field_10[8];
    Tuple *volatile def;
    char field_1c[0x1c];
    unsigned flags;
    int field_3c;
    unsigned defs;
    unsigned refs;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline unsigned GetSize(Tuple *t) { return *(unsigned short *)&t->type & 0xfff; }
// @ 0x101c8e80 forced reg t284 ebx
unsigned SizeOfArgs(Tuple *t)
{
    unsigned size = 0;
    for (Tuple *arg = t->src; arg; arg = arg->next) {
        if (!In(arg->kind, 6))
            continue;
        tagSYM *result = arg->sym;
        if (!result->def)
            continue;
        Tuple *def = result->def;
        if (def->opcode == 0x524) {
            size += GetSize(def);
        } else if (def->opcode == 0x50d) {
            Tuple *src = def->src;
            tagSYM *sym;
            Tuple *call;
            if (In(src->kind, 6) && (sym = src->sym)->def && IsKind(sym->def->kind, 0x12) && (call = sym->def)->intrinNum == 0xba0)
                size += (int)call->src->next->sym->def->src->reg;
            else
                size += GetSize(def);
        }
    }
    return size;
}
