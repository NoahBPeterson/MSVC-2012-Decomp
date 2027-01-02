// build: ltcg /O2
// Vectoriser: can a loop be split between two statements without breaking a scalar dependence?
#include "statements_b163.h"

extern const unsigned long RegAttrib[];
int ItfPartialInterf(Tuple *a, Tuple *b);

// Their bodies stand in tuple/instrblock.cpp and vect/address.cpp. They are here because the caller keeps
// values in registers over the calls.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

__declspec(noinline) bool VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

bool VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}

// Read again at every use in the original.
static __forceinline Tuple *InstrOf(Tuple *leaf) { return *(Tuple *volatile *)&leaf->prev; }
static __forceinline Tuple *InductionOf(DoLoop *info) { return *(Tuple *volatile *)&info->iv; }

// Is the operand of one of these kinds? 6: a symbol or register, 0x60: memory.
static __forceinline int IsKindIn(Tuple *leaf, int kinds)
{
    int mask = (1 << KindOf(leaf)) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsSymbolLeaf(Tuple *leaf) { return IsKindIn(leaf, 6); }
static __forceinline bool HasDefinition(Tuple *leaf) { return IsSymbolLeaf(leaf) && SymOf(leaf)->def; }

static __forceinline bool IsFixedReg(Tuple *leaf)
{
    return KindOf(leaf) == KIND_REG && leaf->reg && leaf->reg->regClass == KindOf(leaf) && (RegAttrib[leaf->reg->number] & 4);
}

// Is the leaf a use, without a definition of its own, of the induction variable of this DO loop?
static __forceinline bool IsInductionUse(Tuple *leaf, DoLoop *info)
{
    if (!IsSymbolLeaf(leaf))
        return false;
    if (HasDefinition(leaf))
        return false;
    Tuple *use = leaf->prev;
    if (!use || !InstrOf(use))
        return false;
    return KindOf(InstrOf(use)) == 0x1f && use == LoopOf(InstrOf(use))->iv && InductionOf(info) == use;
}

// Does no source operand of the instruction stand in the way of the split?
static __forceinline bool SourcesAreDistributable(Tuple *t, Tuple *loop, tagBLOCK *from, tagBLOCK *to)
{
    for (Tuple *src = t->src; src; src = src->next) {
        unsigned char kind = KindOf(src);
        if (HasDefinition(src))
            continue;
        if (IsKindIn(src, 0x180))
            continue;
        if (IsKindIn(src, 0x18))
            continue;
        if (!IsSymbolLeaf(src) && !IsKindIn(src, 0x60))
            return false;
        if (IsFixedReg(src))
            return false;
        if (HasDefinition(src))
            return false;
        DoLoop *info = LoopOf(loop);
        if (src == info->iv)
            continue;
        if (IsInductionUse(src, info))
            continue;
        if (kind == 6)
            continue;
        Tuple *def = src->prev;
        if (!def) {
            // Nothing in the loop may write a part of it.
            for (Tuple *s = info->body; s; s = s->next) {
                if (s->flags & TUPLE_IS_INSTR) {
                    for (Tuple *dst = s->dst; dst; dst = dst->next) {
                        if (ItfPartialInterf(dst, src))
                            return false;
                    }
                }
            }
        } else {
            // A definition in this loop has to stand between the two statements.
            if (!def->prev)
                return false;
            tagBLOCK *block = Tuple::FindBlock(def->prev);
            if (block->loop_tuple != loop)
                continue;
            if (block->order < from->order || block->order > to->order)
                return false;
        }
    }
    return true;
}

// @ 0x101eabe0 forced reg _cur$1 ebx
bool VECT_ScalarDependenceDistributable(Tuple *loop, tagBLOCK *from, tagBLOCK *to)
{
    // `cur` and `stmt` always hold the same block. The original keeps two copies: it saves the first one from the
    // register of `from`, and reads the saved one again only when the loop over the tuples has run. With one variable
    // everything else is the same, but the first block is saved from the copy (10 bytes differ).
    tagBLOCK *cur = from;
    tagBLOCK *stmt = from;
    while (cur != to->next) {
        Tuple *t = cur->first->next;
        Tuple *last = cur->last;
        if (t != last) {
            for (; t != last; t = t->next) {
                if (!(t->flags & TUPLE_IS_INSTR) || VECT_IsAddressInstruction(t))
                    continue;
                if (!SourcesAreDistributable(t, loop, from, to))
                    return false;
            }
            cur = stmt;
        }
        stmt = cur = cur->next;
    }
    return true;
}
