// Functions of warn.obj, except.obj and encode.obj, gathered in one file for batch 86.
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "bitvector.h"
#include "context.h"

struct tagSYM;

extern const unsigned __int64 BIT_masks[];

static __forceinline tagSYM **&SymTab()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->syms;
}

int WrnQuestionIsC4701(tagBLOCK *, tagSYM *);
int WrnHasDefOfAutoSym(Tuple *, tagSYM *);

// @ 0x100f9ed0 forced 0,12,14,15,16,1,2,3,4,5,10,11,6,9,7,8,17,18,19,13~
int False4700(tagFUNC *func, tagBLOCK *block, unsigned long k)
{
    tagSYM *sym = SymTab()[k];
    for (tagBLOCK *b = func->blocks->head; b; b = b->next) {
        if (b->id_u == -1)
            continue;
        if (!(block->field_a8->words[b->id_u >> 6] & BIT_masks[b->id_u & 0x3f]))
            continue;
        if (b != block) {
            if (b->bv_9c->words[block->id_u >> 6] & BIT_masks[block->id_u & 0x3f])
                continue;
            for (Tuple *t = b->marker->next; t != b->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                if (t->field_25 == 0)
                    continue;
                if (WrnHasDefOfAutoSym(t, sym))
                    return 1;
            }
        } else if (b->loop_b0 && WrnQuestionIsC4701(b, sym)) {
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// except.obj
// ---------------------------------------------------------------------------

