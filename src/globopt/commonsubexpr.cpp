// Sharing a repeated expression: drop an instruction whose value is already available (globopt.obj).
// build: ltcg /Ob1
#include "cse_cprop.h"
#include "context.h"

unsigned char FPMOperationIsAllowed(FPMOperation op);
unsigned char GoptIsSymAvail(tagSYM *sym);
int GoptCantCse(Tuple *t);
void GoptRemove(Tuple *t);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item);
int GoptDetermineCondition(tagBV *avail, tagSYM *cond);
Tuple *GoptRemoveRedundantCmp(Tuple *t, Tuple *use, Tuple *useSrc, tagBLOCK *blk, tagFUNC *func, int cond);

// Reads that are not shared with an equal read elsewhere, because of the __assume.
static __forceinline tagGOPTLIST *PendingOf(CContext *state)
{
    __assume(state != 0);
    return state->tls_de44;
}

static __forceinline Tuple *PrevOf(Tuple *t)
{
    __assume(t != 0);
    return t->prev;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

// Returning the tested kind, not 1, gives the original's `mov al, [..] / cmp al, 6` (see IsSymRef).
static __forceinline int IsIndirRef(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (kind != 6)
        return 0;
    return kind;
}

// SbvFindNode with the first bit computed ahead of the loop. The result of the search is a variable of its own: a plain
// `return 0` at the end loses the original's `xor edx, edx`.
static __forceinline tagSBVNODE *FindNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBVNODE *found;
    for (tagSBVNODE *n = bv->head; n; n = n->next) {
        if (n->firstBit < first)
            continue;
        if (n->firstBit != first)
            return 0;
        found = n;
        return found;
    }
    found = 0;
    return found;
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = FindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

// GoptIsSymAvail's body, which the last test has in line.
static __forceinline int IsAvail(tagSYM *sym)
{
    unsigned long bit = sym->number;
    if (sym->definition)
        return 0;
    CContext *state = &tlsContext;
    __assume(state != 0);
    return TestBit(state->available, bit);
}

// @ 0x101565b0 forced 0,1,7,15,16,17,26,27,28,38,39,40,51,54,52,53,48,49,5,6,2,3,13,14,23,24,25,35,36,37,44,45,46,59,8,9,10,11,12,66,21,22,31,30,50,55,56,57,63,65,43,4,41,47,18,19,20,32,33,34,42,58,64,29/60,61,62; frame align on; speed off; counts entry=1000000 v@1=1:100000,2:100000 fill; reg _first$1 ecx; reg _sym$1#3 eax
Tuple *GoptCommonSubExpression(Tuple *t, tagBLOCK *blk, tagFUNC *func)
{
    if (t->type.BaseType() == 5 && !FPMOperationIsAllowed(FPMOperationCse))
        return t;

    if (t->opcode == OP_ASSIGN) {
        // a store of the value that the last store to the same place left there
        Tuple *src = t->src;
        if (!IsIndirRef(t->dst))
            return t;
        if (!IsSymRef(src))
            return t;
        tagSYM *sym = src->sym;
        if (!sym->value || !GoptIsSymAvail(sym))
            return t;
        tagHSHENTRY *value = sym->value;
        if (value->opcode != OP_STOREVALUE || Tuple::CmpLeafs(t->dst, value->target))
            return t;
        if (Tuple::QuerySideEffectHelper(t, 1))
            return t;
        // Never true: the destination is of kind 6, as tested above, and the mask has only the kinds 1 and 2. The original
        // has the test all the same.
        if ((t->type.BaseType() == 6 || t->type.BaseType() == 7) && ((1 << t->dst->kind) & 6) && t->dst->sym->storage == 3)
            return t;
        GoptRemove(t);
        return 0;
    }

    if (t->opcode == OP_CBRANCH || t->opcode == OP_CONDSET) {
        unsigned char cond = 1;
        if (t->opcode == OP_CONDSET && IsSymRef(t->dst)) {
            tagSYM *sym = t->dst->sym;
            if (sym->value && GoptIsSymAvail(sym)) {
                if (GoptCantCse(t))
                    return t;
                GoptRemove(t);
                return 0;
            }
        }
        if (!t->conditionSym)
            return t;
        CContext *state = &tlsContext;
        __assume(state != 0);
        switch (GoptDetermineCondition(state->available, t->conditionSym)) {
        case 1:
            break;
        case 2:
            cond = 0;
            break;
        default:
            return t;
        }
        if (t->opcode == OP_CONDSET) {
            Tuple *setter = t->src->sym->definition;
            return GoptRemoveRedundantCmp(setter, t, 0, blk, func, cond);
        }
        Tuple *useSrc;
        Tuple *use = Tuple::FindUse(t, &useSrc);
        return GoptRemoveRedundantCmp(t, use, useSrc, blk, func, cond);
    }

    Tuple *dst = t->dst;
    if (!dst || !IsSymRef(dst))
        return t;
    tagSYM *sym = dst->sym;
    if (!sym->value || !IsAvail(sym))
        return t;
    if (Tuple::QuerySideEffectHelper(t, 1) || t->dst->next)
        return t;
    if (t->cseState == 3) {
        t->flags |= 0x10;
        // The original loads the list here and does not use it.
        volatile CContext *state = &tlsContext;
        state->tls_de44;
        return t;
    }
    if (PendingOf(&tlsContext))
        tlsContext.tls_de44 = GoptListRemove(PendingOf(&tlsContext), t);
    PrevOf(t)->next = NextOf(t);
    NextOf(t)->prev = PrevOf(t);
    Tuple::Free(t);
    return 0;
}
