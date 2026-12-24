// build: ltcg
// Counting the uses and definitions of every variable before the SSA peepholes.
#include "peep_types.h"

struct ThreadState {
    char field_0[8];
    struct State { char field_0[0x1152c]; tagSYMTABLE *syms; } state;
};
extern __declspec(thread) ThreadState tls_0;

__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

// The original was linked knowing that these two leave ecx and edx alone.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// PpDstUsedInAddr, which the original inlines here.
static __forceinline int DstUsedInAddr(Tuple *t, Tuple *dst)
{
    tagSYM *sym = dst->sym;
    for (Tuple *p = t->next; p->flags & 1; p = p->next) {
        Tuple *use = Tuple::FindSrcSym(p, sym);
        if (use) {
            if (!(use->operandFlags & 0x80))
                break;
            return 1;
        }
    }
    return 0;
}

// @ 0x1017b110 forced 0,7,1,2,3,4,6,5,8,9,10,14,15,20,25,26,33,34,35,22,23,16,17,18,19,27,28,29,24,11,12,13,21,30,31,32,36,37,38,40,41,39; counts entry=1000 bi@1.0=0:0:0 bi@5.0=0:0:0 bi@21.0=0:0:0 bi@69.0=0:0:0 fill; speed off
void PpGatherInfo(tagFUNC *func)
{
    ThreadState::State *state = &tls_0.state;
    __assume(state != 0);
    for (tagSYMCHUNK *chunk = state->syms->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind != 0x10) {
                sym->uses = 0;
                sym->defs = 0;
                sym->field_48 = sym->base->size;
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
                else {
                    Tuple *dst = t->dst;
                    if (dst && dst->get_kind() == KIND_REG && DstUsedInAddr(t, dst))
                        base->uses++;
                }
            } else if (IsRegOrSym(src->kind)) {
                tagSYM *sym = src->sym;
                if (sym->kind == 3 && !sym->field_18) {
                    tagSYM *base = sym->base;
                    base->use = t;
                    base->uses++;
                }
            }
        }
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if ((1 << dst->kind) & 6) {
                tagSYM *sym = dst->sym;
                if (sym->kind == 3 && !sym->field_18) {
                    tagSYM *base = sym->base;
                    base->defs++;
                    base->def = t;
                }
            }
        }
    }
}
