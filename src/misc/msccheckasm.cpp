// Whether any inline assembly block of the function branches to a label outside it or touches what the optimizer cannot follow.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "accessors.h"
#include "tuple.h"
CHECKED_READ(next)
struct tagSWITCHINFO {
    char field_0[0x47];
    unsigned char flags;
};
struct tagSEGINFO {
    char field_0[8];
    unsigned char kind;
};
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
CHECKED_READ(kind)
// @ 0x101d5590 exact
int MscCheckAsm(tagFUNC *f)
{
    int result = 0;
    for (Tuple *t = f->blocks_block[0]->first; t; t = t->next) {
        if (Read_kind(t) != 0x15 || t->opcode_u32 != 0x555)
            continue;
        for (Tuple *u = t->list; u; u = u->next) {
            if (u->kind == 0x11) {
                if (Read_kind(u->src) != 4)
                    result = 1;
                else if (Tuple::HasBranchLabel(u)) {
                    Tuple *l = t->list;
                    if (!l)
                        result = 1;
                    else {
                        Tuple *label = u->src->symbol->label;
                        for (; l; l = Read_next(l))
                            if (l == label)
                                break;
                        if (!l)
                            result = 1;
                    }
                }
            } else if (u->kind == 0x1a) {
                for (Tuple *c = u->src; c; c = c->next) {
                    Tuple *l;
                    for (l = t->list; l; l = l->next)
                        if (l == (Tuple *)c->type.bits)
                            break;
                    if (!l) {
                        result = 1;
                        break;
                    }
                }
                if (((tagSWITCHINFO *)u->indirectSym)->flags & 1) {
                    result = 1;
                    break;
                }
            } else if (u->flags & 1) {
                for (Tuple *s = u->src; s; s = s->next) {
                    if (s->kind == 5 ? s->seg && s->seg->kind == 0xb : s->kind == 4 && s->symbol && s->symbol->storage == 3) {
                        result = 1;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
