// @ 0x101892a0 forced 0,3,4,9,11,5,16,17,18,33,34,35,36,41,37,6,7,22,23,30,31,24,25,26,52,53,54,63,64,65,66,69,70,13,14,19,8,15,2,1,32,55,56,57,43,42,40~,10,29,20,21,44,45,46,47,48/12,27,28,49,50,51,60,61,62,67,68,38,39,58,59; counts entry=100000 fill; speed off; prio _jmp$1 first; reg _jmp$1 ebx; cse L29#2 off; frame align pad; prio _b$1 20; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
// FgEliminateTailRecursionInBlock (fgopt.obj): a block ending in `call self; [ret]; [goto exit]`
// becomes a jump to the top of the function.
#include "fgopt_internal.h"

unsigned char __fastcall FgBlockHasOnlyFlow(tagBLOCK *b);
unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b);
unsigned char __fastcall FgConvertTailRecursionToLoop(tagFUNC *f, tagBLOCK *b, Tuple *call);

// (1 << kind) & TK_SYMREF_MASK: the tuple kinds that carry a symbol reference.
#define TK_SYMREF_MASK 6

// By value, with the pointer assumed: the original loads the kind again after each loop.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int IsCBranch(Tuple *t)
{
    return t->field_3c != 0 || t->opcode == 0x54d
        || ((unsigned)t->opcode > 0x5bb
            && !((unsigned)t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f
                 || t->opcode == 0x6ae || t->opcode == 0x6af));
}

// The last tuple from t backwards that is not a pragma or line marker to be passed over.
static __forceinline Tuple *SkipBack(Tuple *t)
{
    for (; t != 0; t = t->prev) {
        unsigned char kind = KindOf(t);
        if (!(kind == 0x14 && t->opcode == 0x58f)
            && !(kind == 0x16 && t->opcode != 0x598 && t->opcode != 0x599))
            break;
    }
    return t;
}

// The mask kept in a variable: the original does the `and` of a kind test, not a `test`.
static __forceinline int IsSymRef(Tuple *t)
{
    int mask = (1 << KindOf(t)) & TK_SYMREF_MASK;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsRegisterRef(Tuple *t)
{
    if (!IsSymRef(t))
        return 0;
    return *(unsigned char *)(*(char **)&t->field_24_ptr + 8) == 3;
}

unsigned char __fastcall FgEliminateTailRecursionInBlock(tagFUNC *f, tagBLOCK *b)
{
    Tuple *jmp = 0;
    Tuple *retTup = 0;

    if (FgBlockHasOnlyFlow(b))
        return FgEliminateTailRecursionsInPredecessors(f, b);
    Tuple *call = SkipBack(b->last->prev);
    if (KindOf(call) == 0x11 && !IsCBranch(call)) {
        jmp = call;
        call = SkipBack(call->prev);
    }
    if (KindOf(call) != 0xe) {
        if (KindOf(call) != 0xf)
            return 0;
        retTup = call;
        Tuple *t = SkipBack(call->prev);
        if (KindOf(t) != 0xe)
            return 0;
        Tuple *d = t->dst;
        if (d == 0)
            return 0;
        Tuple *s = call->src;
        if (s == 0)
            return 0;
        if (!IsSymRef(d) || !IsSymRef(s))
            return 0;
        if (d->field_24_ptr != s->field_24_ptr)
            return 0;
        if (!IsRegisterRef(d))
            return 0;
        call = t;
    }
    if (KindOf(call->src) != 4 || call->src->field_24_ptr != f->sym)
        return 0;
    if (FgConvertTailRecursionToLoop(f, b, call) != 1)
        return 0;
    if (retTup)
        Tuple::Remove(retTup, 0);
    if (jmp)
        Tuple::RemoveBranch(jmp);
    return 1;
}
