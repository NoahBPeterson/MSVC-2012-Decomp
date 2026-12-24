// Counting the uses and definitions of every variable before the SSA peepholes.
#include "peep_types.h"

struct ThreadState { char field_0[0x1152c]; tagSYMTABLE *syms; };
extern __declspec(thread) char tls_8[];

// @ 0x1017b110 open 86% other: rewritten from the listing, being refined
void PpGatherInfo(tagFUNC *func)
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    for (tagSYMCHUNK *chunk = state->syms->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind == 0x10) {
                sym->uses = 0;
                sym->defs = 0;
                sym->field_48 = sym->base->field_24;
            }
        }
    }

    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind == KIND_SYM) {
                tagSYM *sym = src->sym;
                tagSYM *base = sym->base;
                if (sym == base)
                    sym->uses++;
                else if (t->dst && t->dst->get_kind() == KIND_REG && PpDstUsedInAddr(t))
                    base->uses++;
            } else if (IsRegOrSym(src->kind)) {
                tagSYM *sym = src->sym;
                if (sym->kind == 3 && !sym->field_18) {
                    sym->base->use = t;
                    sym->base->uses++;
                }
            }
        }
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if ((1 << dst->kind) & 6) {
                tagSYM *sym = dst->sym;
                if (sym->kind == 3 && !sym->field_18) {
                    sym->base->defs++;
                    sym->base->def = t;
                }
            }
        }
    }
}
