#include "tuple.h"
#include "context.h"

struct tagSYMBOL {
    char field_0[0x20];
    unsigned attributes;
};
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;
    char field_8;
    unsigned char flags9, flagsA;
    char field_b;
    tagSYM *base;
    char field_10[8];
    Tuple *def;
    char field_1c[0x23];
    unsigned char flags3f;
};
struct TupleList { Tuple *first; };
struct Entry {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    char field_0[8];
    Entry **entry;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x10097750 forced 0,8,1,2,7,3,4,5,6
void MscClearParamUsedAttrib(Tuple *call)
{
    CContext *state = &tlsContext;
    __assume(state != 0);                 // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
    if (state->optimizing && !FWvmSafe.value) {
        for (Tuple *arg = call->parameters; arg; arg = arg->next) {
            tagSYM *sym = arg->sym->base;
            if (!(sym->flags9 & 2) && !(sym->flagsA & 0x10))
                sym->symbol->attributes &= ~0x100;
        }
    }
}

// @ 0x100954f0 forced 0,1,2,3,10,11,4,5,9,6,7,8
void MscRVOCleanup(tagFUNC *function)
{
    Tuple *t = (*function->entry)->first;
    if (!t)
        return;
    do {
        if (t->flags & 1) {
            t->parameters = 0;
            if (t->opcode == 0x579) {
                TupleList *list = (TupleList *)t->inlineList;
                // Preserve the separate empty-list test before loading the first tuple.
                if (((volatile TupleList *)list)->first)
                    for (Tuple *inner = list->first; inner; inner = inner->next)
                        if (inner->flags & 1)
                            inner->parameters = 0;
            }
        }
        t = t->next;
    } while (t);
}

// @ 0x1019ff60 forced 0,11,12,1,2,3,4,5,6,8,9,10,7; reg def eax
int MscIsConstructorForRVO(Tuple *call, tagSYM *result)
{
    if (call->kind != 0xe)
        return 0;
    Tuple *callee = call->src;
    if (callee->kind != 4 || !(callee->sym->flags3f & 1))
        return 0;
    Tuple *arg = callee->next;
    if (!arg || !((1u << arg->kind) & 6))
        return 0;
    Tuple *def = arg->sym->def;
    if (def && (def->opcode == 0x50d || def->opcode == 0x524) &&
        def->src->kind == 3 && def->src->sym->base == result)
        return 1;
    return 0;
}
