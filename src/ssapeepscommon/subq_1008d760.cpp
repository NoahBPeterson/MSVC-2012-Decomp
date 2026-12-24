// Folds a lea into the instruction that adds a constant to its result, turns it into an add or a mov, or moves its
// address into the instructions that use the result.
#include "immediates_b263.h"

static __forceinline unsigned OpOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->opcode;
}

// The tests of the kind of an operand once more. Two returns keep the mask as a value, as in LeafKind; the two types
// of the kind keep c2 from sharing the shift between the tests, which the original does not do either.
static __forceinline int IsLeafKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRefKind(signed char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The same test in the spelling that c2 does not share with the one above: the original shifts again.
static __forceinline int IsMemRefKindToo(signed char kind)
{
    int mask = 0x60 & (1 << (unsigned short)kind);
    if (!mask)
        return 0;
    return mask;
}

// HasDef with these.
static __forceinline bool IsDefined(Tuple *t)
{
    if (!IsLeafKind(t->kind) && !IsMemRefKindToo(t->kind))
        return false;
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!t->def)
        return false;
    return true;
}

// Gives a register operand its old width again.
static __forceinline void NarrowReg(Tuple *leaf, TupleType type)
{
    leaf->reg = RegGetSubReg(&tls_0.regs[leaf->reg->base->number], type.Size() * 8, 0);
}

static __forceinline void SetDef(Tuple *leaf, Tuple *def)
{
    leaf->ssaKind = 0;
    leaf->set_ssa_DefNo(0);
    leaf->def = def;
}

// Whether the lea writes the register that it reads through this operand.
static __forceinline bool WritesReg(Tuple *t, tagSYM *r)
{
    unsigned full = r->base->number;
    tagSYM *reg = t->dst->reg;
    if (reg->number == r->number)
        return true;
    return 4 == t->type.Size() && reg->number == RegGetSubReg(&tls_0.regs[full], 32, 0)->number;
}

// The original tests the halves one after the other.
static __forceinline bool IsZero(__int64 v)
{
    union { __int64 whole; struct { unsigned low; long high; }; } value;
    value.whole = v;
    if (value.low)
        return false;
    if (value.high)
        return false;
    return true;
}

// Whether the target wants an address computation to stay a lea.
static __forceinline bool KeepLea(Tuple *t)
{
    return PpSsaIsAGUOperationCandidate(t) && (tls_0.options->flags & 0x40);
}

// @ 0x1008d760 open 94% regalloc: whole body, the branches compared one by one. With the original's branch counts, the inlined helpers' too, TupleType's constructors __forceinline, conv dead=1 of Remove and dead=3 of Init and some 50 reg/prio/spill lines, and with a volatile copy of id for the loops (not in this source; the original computes id * 12 three times), about 64 instructions still differ, before slots and block order; 0xfff of the first size test is also kept in memory
int PpSsaLea(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    _ReadWriteBarrier();
    if (!IsDefined(dst))
        return 0;
    Tuple *ea = t->src;
    if (!MemRefKind(ea))
        return 0;
    tagSYM *symbol = ea->symbol;
    unsigned id = dst->ssa;
    Tuple *base = ea->src;
    Tuple *index = ea->dst;
    if (!base)
        return 0;
    unsigned char kind = base->kind;
    // The original reads this copy back later although the kind can only be 1 there, hence volatile.
    volatile unsigned char keptKind = kind;
    if (kind != 1)
        return 0;
    tagSYM *baseReg = base->reg;
    if (!baseReg || baseReg->kind != 1)
        return 0;
    if (baseReg->number == 5)
        return 0;

    // The only use adds a constant: take that into the address.
    if (tls_0.uses[id].count == 1) {
        Tuple *use = tls_0.uses[id].list[0].instr;
        Tuple *useDst;
        if (use->type.Size() <= t->type.Size() && (useDst = use->dst) != 0 && IsReg(useDst)) {
            __int64 total = ea->offset;
            if (!index || !tls_0.field_115ac || total || symbol) {
                bool folds = false;
                if (OpOf(use) == 3) {
                    Tuple *first = use->src;
                    if (IsIntConst(NextOf(first))) {
                        total += NextOf(first)->value;
                        folds = true;
                    }
                } else if (OpOf(use) == 0xf7) {
                    total += 1;
                    folds = true;
                } else if (OpOf(use) == 0x75) {
                    total += -1;
                    folds = true;
                } else if (OpOf(use) == 0x29e) {
                    Tuple *first = use->src;
                    if (IsIntConst(NextOf(first))) {
                        total -= NextOf(first)->value;
                        folds = true;
                    }
                }
                if (folds && total >= (int)0x80000000 && total <= 0x7fffffff) {
                    Tuple *flags = FlagsOf(use);
                    if (!flags || !tls_0.uses[flags->ssa].count) {
                        TupleType type = use->type;
                        if (type.Size() < 4)
                            type = TupleType(type.Base(), 4);
                        Tuple::UnlinkDst(use, useDst);
                        Tuple::ReplaceDst(t, dst, useDst);
                        useDst->def = t;
                        PpSsaRetypeReg(useDst, type);
                        Tuple::Remove(use, 0);
                        ea->offset = (long)total;
                        *out = t;
                        if (IsZero(total) && !index && !symbol) {
                            Tuple *copy = Tuple::Copy(base, MP_DEFAULT);
                            PpSsaTupReplaceSrc(t, ea, copy);
                            PpSsaRetypeReg(copy, type);
                            t->type = type;
                            t->opcode = MapOpcode(0x13b);
                        }
                        return 1;
                    }
                }
            }
        }
    }

    unsigned char baseKind = keptKind;
    if (!IsLeafKind(baseKind) && !IsMemRefKind(baseKind))
        return 0;
    if (baseKind == 1 && baseReg && baseReg->kind == 1 && (RegAttrib[baseReg->number] & 4))
        return 0;
    Tuple *baseDef = base->def;
    if (!baseDef)
        return 0;
    if (ea->scale > 0)
        return 0;
    __int64 offset = ea->offset;
    if (!symbol) {
        TupleType type = dst->type;
        if (!index) {
            if (IsZero(offset) && !PpSsaIsAGUOperationCandidate(t)) {
                PpSsaTupReplaceSrc(t, ea, base);
                t->opcode = MapOpcode(0x13b);
                PpSsaRetypeReg(t->src, type);
                *out = t;
                return 1;
            }
            if (WritesReg(t, baseReg) && !PpCcLiveAtTuple(t) && !PpSsaIsAGUOperationCandidate(t)) {
                PpSsaTupReplaceSrc(t, ea, base);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
                PpAddCcDst(t);
                t->opcode = MapOpcode(3);
                PpSsaRetypeReg(t->src, type);
                *out = t;
                return 1;
            }
        } else {
            if (!IsZero(offset))
                return 0;
            Tuple *copy;
            if (WritesReg(t, baseReg) && !PpCcLiveAtTuple(t) && !KeepLea(t)) {
                copy = Tuple::Copy(index, MP_DEFAULT);
                PpSsaTupReplaceSrc(t, ea, base);
            } else {
                if (!WritesReg(t, index->reg))
                    return 0;
                if (PpCcLiveAtTuple(t))
                    return 0;
                if (KeepLea(t))
                    return 0;
                copy = Tuple::Copy(base, MP_DEFAULT);
                PpSsaTupReplaceSrc(t, ea, index);
            }
            PpSsaTupAppendSrc(t, copy);
            PpAddCcDst(t);
            t->opcode = MapOpcode(3);
            PpSsaRetypeReg(t->src, type);
            Tuple **second = &t->src->next;
            PpSsaRetypeReg(*second, type);
            *out = t;
            return 1;
        }
    } else if (index)
        return 0;

    // Is the lea cheaper than a longer address in each use?
    if (!tls_0.field_dd08 && tls_0.uses[id].count > 1) {
        Tuple *last = 0;
        unsigned added = 0;
        unsigned leaCost = MdmDefCost(t);
        unsigned eaCost = MdmOprEncodeCost(ea);
        for (unsigned i = 0; i < tls_0.uses[id].count; ++i) {
            Tuple **link = LinkOf(id, i);
            Tuple *use = InstrOf(id, i);
            if (use->opcode != 0x529 && use->opcode != 0x52a && last != use) {
                Tuple *leaf = *link;
                if (leaf->isMemRefReg) {
                    Tuple *found;
                    Tuple *ref = Tuple::FindMemRef(use, leaf, &found);
                    if (ref->kind == 2 || ref->kind == 3 || ref->kind == 6 || ref->kind == 5) {
                        unsigned cost = MdmOprEncodeCost(ref);
                        unsigned more;
                        if (eaCost > cost)
                            more = eaCost - cost;
                        else
                            more = 0;
                        added += more;
                    }
                } else
                    added += eaCost;
                if (leaCost <= added)
                    return 0;
                last = use;
            }
        }
    }

    int changed = 0;
    if (tls_0.field_115ac && tls_0.uses[id].count > 5) {
        if ((signed char)offset != (long)offset)
            return 0;
        if (symbol)
            return 0;
    }

    // Whether every use can take the address.
    for (unsigned i = 0; i < tls_0.uses[id].count; ++i) {
        Tuple **link = LinkOf(id, i);
        Tuple *use = InstrOf(id, i);
        Tuple *leaf = *link;
        if (leaf->type.Size() > t->type.Size())
            return 0;
        if (leaf->isMemRefReg) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(use, leaf, &found);
            if (symbol && ref->symbol)
                return 0;
            if (tls_0.field_115ac && use->opcode == 0x114) {
                switch (ea->opcode) {
                case 0x4fe:
                case 0x501:
                    if (ref->opcode == 0x4ff && !ref->offset && !ref->symbol) {
                        if (ea->offset)
                            return 0;
                        if (ea->symbol)
                            return 0;
                    }
                    break;
                case 0x4ff:
                    if (!ea->offset && !ea->symbol) {
                        if (ref->offset)
                            return 0;
                        if (ref->symbol)
                            return 0;
                    }
                    break;
                }
            }
        } else {
            if (use->opcode != 0x13b)
                return 0;
            if (!IsReg(use->dst))
                return 0;
            if (use->type.Size() < 4)
                return 0;
        }
        if (!PpCanPropagateForward(base, t, use))
            return 0;
    }

    for (unsigned i = 0; i < tls_0.uses[id].count;) {
        Tuple **link = LinkOf(id, i);
        Tuple *use = InstrOf(id, i);
        SsaRemoveAllUses(use);
        Tuple *leaf = use->dst;
        int pass = 0;
        for (;;) {
            if (!leaf) {
                if (pass++)
                    break;
                leaf = use->src;
                if (!leaf)
                    break;
            }
            Tuple *next = leaf->next;
            if (IsMemRefKind(leaf->kind)) {
                if (leaf->src && leaf->src->def == dst) {
                    leaf->offset += (long)offset;
                    if (symbol)
                        leaf->symbol = symbol;
                }
                if (leaf->dst && leaf->dst->def == dst) {
                    leaf->offset += (long)(offset << leaf->scale);
                    if (symbol)
                        leaf->symbol = symbol;
                }
            } else if (IsDefined(leaf) && leaf->def == dst) {
                TupleType type = leaf->type;
                if (leaf->isMemRefReg) {
                    Tuple *copy = Tuple::ReplaceSrc(use, leaf, base);
                    if (((unsigned short)copy->type.bits ^ (unsigned short)type.bits) & 0xfff) {
                        Tuple::ChangeLeafType(copy, type);
                        NarrowReg(copy, type);
                    }
                    SetDef(copy, baseDef);
                } else {
                    use->opcode = MapOpcode(0x114);
                    Tuple *ref = Tuple::ReplaceSrc(use, leaf, ea);
                    if (((unsigned short)ref->type.bits ^ (unsigned short)type.bits) & 0xfff) {
                        ref->type.bits ^= (ref->type.bits ^ type.bits) & 0x1ffff;
                        Tuple::ChangeLeafType(ref->src, type);
                        NarrowReg(ref->src, type);
                    }
                    ref->src->ssaKind = 0;
                    ref->src->set_ssa_DefNo(0);
                    ref->src->def = baseDef;
                }
                changed = 1;
            }
            leaf = next;
        }
        SsaAddAllUses(use);
        // Removing the uses may have moved another one into this place.
        if (LinkOf(id, i) == link)
            ++i;
    }
    if (changed) {
        *out = t->next;
        if (!tls_0.uses[id].count)
            PpSsaTupRemove(t);
    }
    return changed;
}
