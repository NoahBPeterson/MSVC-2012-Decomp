// build: ltcg
#include "operand_lists.h"

void GCSetPtrRefTuple(Tuple *);

// Keep the mask full-width: a bare condition narrows it to `test dl, 0x60`.
static __forceinline unsigned MemRefMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static unsigned IsMemRef(const Tuple *t)
{
    return (1u << t->kind) & 0x60;
}

// FindLeafPrev leaves its second argument in edx, so the original passes dst on to
// RemoveMemRefRegs without reloading it after the call. The walk is tuple/list.cpp (0x1004cd00).
__declspec(noinline) Tuple *Tuple::FindLeafPrev(Tuple *list, Tuple *leaf)
{
    Tuple *prev = 0;
    while (list && list != leaf) {
        prev = list;
        list = list->next;
    }
    return prev;
}

// The only caller, MscQuestionRemoveBranch, uses the InsertBefore specialization.
// @ 0x101817d0 forced 0,1,2,4,5,6/3
int Tuple::TransferAnnotationsInRange(Tuple *first, Tuple *last, Insert, Tuple *where)
{
    Tuple *end = last->next;
    int moved = 0;
    while (first != end) {
        Tuple *next = first->next;
        if (IsAnnotation(first)) {
            moved = 1;
            Unlink(first);
            InsertBefore(where, first);
        }
        first = next;
    }
    return moved;
}

// @ 0x101578b0 forced 0,3,1,2
Tuple *Tuple::PrependDst(Tuple *t, Tuple *dst)
{
    dst = UseLeaf(dst);
    dst->next = t->dst;
    t->dst = dst;
    if (MemRefMask(dst) && !(dst->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, dst);
    GCSetPtrRefTuple(t);
    return dst;
}

// Returning the mask by value (rather than a bool) keeps the full-width `and eax, 0xffe`
// instead of letting the compiler narrow it to `test eax, 0xffe`.
static __forceinline unsigned LeafKindMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10142010 forced 0,1,2,5,3,4
Tuple *Tuple::PrependSrc(Tuple *t, Tuple *src)
{
    if (LeafKindMask(src))
        src = UseLeaf(src);
    src->next = t->src;
    t->src = src;
    if (MemRefMask(src) && !(src->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, src);
    return src;
}

// @ 0x101aa6a0 forced 0,1,2,4,5/3
Tuple *Tuple::InsertBeforeSrc(Tuple *t, Tuple *before, Tuple *src)
{
    if (LeafKindMask(src))
        src = UseLeaf(src);
    if (before == t->src)
        return InsertSrc1(t, src);
    Tuple *prev = FindLeafPrev(t->src, before);
    src->next = before;
    prev->next = src;
    return src;
}

// @ 0x10098b30 forced 0,1,2,3,4,6,8,5,7; frame align on
void Tuple::RemoveSrc(Tuple *t, Tuple *src)
{
    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != src; p = p->next)
        prev = p;
    if (prev)
        prev->next = src->next;
    else
        t->src = src->next;
    if (IsMemRef(src))
        RemoveMemRefRegs(t, src);
    Free(src);
}

// @ 0x1004cb70 forced 0,2,3,5,1/4; frame align pad
void Tuple::RemoveDst(Tuple *t, Tuple *dst)
{
    Tuple *prev = FindLeafPrev(t->dst, dst);
    if (prev)
        prev->next = dst->next;
    else
        t->dst = dst->next;
    if (IsMemRef(dst))
        RemoveMemRefRegs(t, dst);
    Free(dst);
}

// @ 0x100b8140 forced 0,1,2,3,6,4,5
void Tuple::UnlinkMemRefRegs(Tuple *t, Tuple *mem)
{
    Tuple *base = mem->src;
    if (base && !(mem->operandFlags & 0x8000)) {
        base->operandFlags &= ~0x80;
        UnlinkSrc(t, base);
        base->operandFlags |= 0xc0;
    }
    Tuple *index = mem->dst;
    if (index && !(mem->operandFlags & 0x8000)) {
        index->operandFlags &= ~0x80;
        UnlinkSrc(t, index);
        index->operandFlags |= 0xc0;
    }
}
