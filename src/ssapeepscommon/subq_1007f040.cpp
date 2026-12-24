// Folds an add of a constant into the instructions that use its result: their immediates, their addresses, or a copy
// that becomes a lea. An add of 1 or -1 becomes an inc or a dec first.
#include "immediates_b263.h"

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

static __forceinline bool IsStackPointer(Tuple *leaf)
{
    return IsReg(leaf) && leaf->reg->number == 5;
}

// @ 0x1007f040 open 88% regalloc: whole body; the first tests keep the value and the sizes in other registers and slots
int PpSsaAddImmed(Tuple *t, Tuple **out)
{
    Tuple *flags = FlagsOf(t);
    if ((t->opcode == 3 || t->opcode == 0x29e) && t->type.Size() == 1) {
        if (KindOf(t->dst) == 1 && t->dst->reg && t->dst->reg->kind == 1)
            return 0;
    }
    if (t->opcode == 3) {
        Tuple *first = t->src;
        if (IsIntConst(NextOf(first))) {
            __int64 value = NextOf(first)->value;
            if (value == 0x80 && !UseCount(flags) && !IsStackPointer(t->dst)) {
                NextOf(first)->value = -0x80;
                t->opcode = MapOpcode(0x29e);
            } else if (PpSsaNotUseCarryOverflow(t, flags, 1)) {
                if (value == 1) {
                    t->opcode = MapOpcode(0xf7);
                    PpSsaTupRemoveSrc(t, t->src->next);
                } else if (value == -1 || t->type.Size() == 1 && value == 0xff ||
                           t->type.Size() == 2 && value == 0xffff || t->type.Size() == 4 && value == 0xffffffff) {
                    t->opcode = MapOpcode(0x75);
                    PpSsaTupRemoveSrc(t, t->src->next);
                }
            }
        }
    }
    if (t->opcode == 0x29e) {
        Tuple *first = t->src;
        if (IsIntConst(NextOf(first))) {
            __int64 value = NextOf(first)->value;
            if (value == 0x80 && !UseCount(flags) && !IsStackPointer(t->dst)) {
                NextOf(first)->value = -0x80;
                t->opcode = MapOpcode(3);
            } else if (PpSsaNotUseCarryOverflow(t, flags, 1)) {
                if (value == 1) {
                    t->opcode = MapOpcode(0x75);
                    PpSsaTupRemoveSrc(t, t->src->next);
                } else if (value == -1 || t->type.Size() == 1 && value == 0xff ||
                           t->type.Size() == 2 && value == 0xffff || t->type.Size() == 4 && value == 0xffffffff) {
                    t->opcode = MapOpcode(0xf7);
                    PpSsaTupRemoveSrc(t, t->src->next);
                }
            }
        }
    }
    if (UseCount(flags))
        return 0;
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (RegOf(dst)->base != RegOf(src)->base)
        return 0;
    unsigned op = t->opcode;
    if (op == 3 && !IsIntConst(NextOf(src)))
        return 0;
    if (op == 0x29e && !IsIntConst(NextOf(src)))
        return 0;
    if (!HasDef(src))
        return 0;
    if (dst->reg->number == 5)
        return 0;

    unsigned id = dst->ssa;
    __int64 delta;
    if (op == 3)
        delta = NextOf(src)->value;
    else if (op == 0xf7)
        delta = 1;
    else if (op == 0x75)
        delta = -1;
    else
        delta = -NextOf(src)->value;
    if (tls_0.field_115ac && tls_0.uses[id].count > 5 && (signed char)delta != (long)delta)
        return 0;

    // Whether every use can take the constant.
    unsigned copies = 0;
    for (unsigned i = 0; i < tls_0.uses[id].count; ++i) {
        Tuple *leaf = *tls_0.uses[id].list[i].link;
        _ReadWriteBarrier();
        Tuple *use = tls_0.uses[id].list[i].instr;
        if (leaf->type.Size() > t->type.Size())
            return 0;
        if (!(1 << leaf->type.Base() & 0x1e))
            return 0;
        __int64 total;
        if (leaf->isMemRefReg) {
            Tuple *found;
            Tuple *ref = Tuple::FindMemRef(use, leaf, &found);
            if (leaf == ref->src)
                total = ref->offset + delta;
            else
                total = (delta << ref->scale) + ref->offset;
            if (tls_0.field_115ac && use->opcode == 0x114 && ref->opcode == 0x4ff && total != 0 && !ref->offset &&
                !ref->symbol)
                return 0;
        } else {
            unsigned useOp = use->opcode;
            switch (useOp) {
            case 3:
            case 0x29e:
                if (!(1 << KindOf(use->src->next) & 0x180))
                    return 0;
            case 0x75:
            case 0xf7:
                if (!IsReg(use->dst))
                    return 0;
                if (!IsReg(use->src))
                    return 0;
                if (use->dst->reg->base != use->src->reg->base)
                    return 0;
                if (UseCount(FlagsOf(use)))
                    return 0;
                break;
            case 0x13b:
                if (t->type.Size() < use->type.Size())
                    return 0;
                if (KindOf(use->dst) != 1 || !use->dst->reg || use->dst->reg->kind != 1)
                    return 0;
                if (use->type.Size() != 8 && use->type.Size() != 4)
                    return 0;
                if (use->dst->next)
                    return 0;
                if (++copies > 2)
                    return 0;
                break;
            default:
                return 0;
            }
            switch (useOp) {
            case 3:
                total = use->src->next->value + delta;
                break;
            case 0x75:
                total = 1 - delta;
                break;
            case 0xf7:
                total = delta + 1;
                break;
            case 0x13b:
                total = delta;
                break;
            default:
                total = use->src->next->value - delta;
                break;
            }
        }
        if (total < (int)0x80000000 || total > 0x7fffffff)
            return 0;
    }

    Tuple *def = src->def;
    for (unsigned i = 0; i < tls_0.uses[id].count;) {
        Tuple **link = tls_0.uses[id].list[i].link;
        _ReadWriteBarrier();
        Tuple *use = tls_0.uses[id].list[i].instr;
        SsaRemoveAllUses(use);
        Tuple *leaf = use->dst;
        int pass = 0;
        for (;;) {
            while (leaf) {
                Tuple *next = leaf->next;
                if (MemRefKind(leaf)) {
                    if (leaf->src && leaf->src->def == dst)
                        leaf->offset += (long)delta;
                    if (leaf->dst && leaf->dst->def == dst)
                        leaf->offset += (long)(delta << leaf->scale);
                } else if (HasDef(leaf) && leaf->def == dst) {
                    TupleType type = leaf->type;
                    if (!leaf->isMemRefReg) {
                        if (use->opcode == 0x13b) {
                            use->opcode = MapOpcode(0x114);
                            Tuple *ea = Tuple::MakeEa(0x4fe, use->type, 0, (long)delta, t->src, 0);
                            Tuple *base = ea->src;
                            SetDef(base, t->src->def);
                            Tuple::ReplaceSrc(use, use->src, ea);
                            if (base->type.Size() != 8) {
                                TupleType wide(base->type.Base(), 8);
                                SzoRetypeLeaf(base, wide, 0);
                                NarrowReg(base, wide);
                            }
                            leaf = next;
                            continue;
                        }
                        switch (use->opcode) {
                        case 3:
                            use->src->next->value += delta;
                            break;
                        case 0x75:
                            use->opcode = MapOpcode(0x29e);
                            Tuple::InsertAfterLeaf(use, use->src, Tuple::MakeIntConst(type, 1 - delta));
                            break;
                        case 0xf7:
                            use->opcode = MapOpcode(3);
                            Tuple::InsertAfterLeaf(use, use->src, Tuple::MakeIntConst(type, delta + 1));
                            break;
                        default:
                            use->src->next->value -= delta;
                            break;
                        }
                        FlagsOf(use)->reg = &tls_0.regs[REG_FLAGS];
                        if (use->src->next->value == 0) {
                            use->opcode = MapOpcode(0x13b);
                            if (next == use->src->next)
                                next = next->next;
                            Tuple::RemoveSrc(use, use->src->next);
                            if (t->type.Size() == 8 && use->type.Size() == 4) {
                                use->opcode = MapOpcode(0xa);
                                Tuple::AppendSrc(use, leaf);
                                Tuple::ChangeLeafType(use->src->next, type);
                                NarrowReg(use->src->next, type);
                                SetDef(use->src->next, def);
                            }
                        }
                    }
                    Tuple *copy = Tuple::ReplaceSrc(use, leaf, t->src);
                    if (((unsigned short)copy->type.bits ^ (unsigned short)type.bits) & 0xfff) {
                        Tuple::ChangeLeafType(copy, type);
                        NarrowReg(copy, type);
                    }
                    SetDef(copy, def);
                }
                leaf = next;
            }
            if (pass++)
                break;
            leaf = use->src;
        }
        SsaAddAllUses(use);
        // Removing the uses may have moved another one into this place.
        if (tls_0.uses[id].list[i].link == link)
            ++i;
    }
    Tuple *next = t->next;
    PpSsaTupRemove(t);
    *out = next->prev;
    return 1;
}
