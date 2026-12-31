// Deletes the definition of a temporary and, to the given depth, the definitions of the temporaries it reads.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x18 - 9];
    int field_18;
};
static __forceinline unsigned char LeafFlags(Tuple *t)
{
    return *(unsigned char *)&t->block;
}
// @ 0x10252be0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align on
void MdmDeleteTmpVarDef(tagSYM *sym, Tuple *t, int depth)
{
    Tuple *def;
    for (def = t->prev; def; def = def->prev) {
        if (!(def->flags & 1))
            return;
        if (Tuple::FindDstSym(def, sym))
            break;
    }
    if (!def)
        return;
    for (Tuple *s = def->src; s; s = s->next) {
        if (s->kind != 1 || s->sym->kind != 3 || s->sym->field_18)
            continue;
        if (LeafFlags(s) & 0x80 && def->src->dst == s) {
            if (depth <= 0)
                continue;
            --depth;
        }
        MdmDeleteTmpVarDef(s->sym, def, depth);
    }
    Tuple::Remove(def, 0);
}
