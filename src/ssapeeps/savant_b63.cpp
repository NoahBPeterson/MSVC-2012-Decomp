// SSA peepholes of ssapeeps.obj, ssapeepscommon.obj and peeps.obj reconstructed in this batch.
#include "tuple.h"

// The compiler's symbols, as far as these peepholes read them.
struct tagSYM {
    unsigned field_0;               // 0x00: the type
    int field_4;                    // 0x04
    unsigned char kind;             // 0x08: 1: register, 3: ...
    char pad_9[3];
    union { tagSYM *field_c; unsigned char byte_c; }; // 0x0c
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    int field_18;                   // 0x18
    int field_1c;                   // 0x1c
    union { unsigned number; Tuple *definition; };  // 0x20: register number, or the defined tuple
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    int field_30;                   // 0x30
    int field_34;                   // 0x34
    int field_38;                   // 0x38
    void *field_3c;                 // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44
    int field_48;                   // 0x48
};

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

unsigned long __fastcall MapOpcode(unsigned long op);

// The bit position an operand covers is a small integer, kept where a Tuple has its reg pointer.
static __forceinline unsigned BitPos(Tuple *t)
{
    return reinterpret_cast<unsigned>(t->reg);
}
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall SsaRemoveAllUses(Tuple *t);

// Loads that the original repeats at every use.
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { __assume(t != 0); return t->dst; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline unsigned SizeOf(Tuple *t) { __assume(t != 0); return (unsigned short)t->type.bits & 0xfff; }
// An integer constant holds its value where other operands have the register and the symbol.
static __forceinline __int64 ValueOf(Tuple *t) { return reinterpret_cast<const __int64 &>(t->field_28); }
static __forceinline SsaDefUses *AllUses() { SsaDefUses *all = tls_114cc; __assume(all != 0); return all; }
static __forceinline SsaDefUses &UsesOf(Tuple *def) { return AllUses()[(unsigned)def->field_14 >> 2]; }

static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsIndirect(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsIntegral(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}
// A register the attributes mark as not to be touched.
static __forceinline bool IsReservedReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4);
}

// `width` ones, `shift` bits up.
static __forceinline unsigned __int64 BitRange(unsigned width, unsigned shift)
{
    return ~0ui64 >> (64 - width) << shift;
}

// @ 0x10077a30 open 91% regalloc: the same instructions with the padding forced but for the use table, which the original loads again from the thread block at every use, the source size loaded twice, and the shared last call; fit found no register set
int __fastcall PpSsaForwardHighZero(Tuple *t, Tuple **out)
{
    if (!IsIntegral(t->type))
        return 0;
    if (tls_1073c == 1)
        return 0;
    int changed = 0;
    if ((unsigned)t->opcode < 0x160 || (unsigned)t->opcode > 0x162)
        return 0;

    Tuple *src = t->src;
    Tuple *dst = t->dst;
    int added = ((int)SizeOf(dst) - (int)SizeOf(src)) * 8;
    unsigned __int64 other = ~BitRange(added, (*reinterpret_cast<const unsigned short *>(&src->type) & 0xfff) * 8);
    unsigned number = (unsigned)dst->field_14 >> 2;
    for (unsigned i = 0; i < AllUses()[number].count; ++i) {
        Tuple *use = AllUses()[number].list[i].use;

        if (use->opcode == 0x114) {
            Tuple *s = use->src;
            if (s->opcode != 0x501 || s->src || s->field_38)
                continue;
            if (Tuple::CmpLeafs(dst, s->dst))
                continue;
            unsigned pos = s->operandFlags & 0xf;
            if (pos <= 0)
                continue;
            Tuple *d = use->dst;
            if (!IsRegOrSym(d) && !IsIndirect(d))
                continue;
            if (IsReservedReg(d))
                continue;
            if (!d->prev)
                continue;
            if (UsesOf(d).count != 1)
                continue;
            Tuple *second = UsesOf(d).list[0].use;
            if (second->opcode != 0x28a)
                continue;
            if (KindOf(NextOf(second->src)) != 7)
                continue;
            if (ValueOf(NextOf(second->src)) > pos)
                continue;
            unsigned bits = pos;
            pos = BitPos(NextOf(second->src));
            if (pos != bits)
                continue;
            if (UsesOf(second->dst->next).count != 0)
                continue;
            if (BitRange(pos, SizeOf(second) * 8 - pos) & other)
                continue;

            *out = t->indirectSym->definition;
            changed = 1;
            SsaRemoveAllUses(second);
            second->opcode = MapOpcode(0x13b);
            Tuple::RemoveSrc(second, second->src->next);
            Tuple::RemoveDst(second, second->dst->next);
            SsaAddAllUses(second);
            SsaRemoveAllUses(use);
            use->opcode = MapOpcode(0x13b);
            Tuple::ReplaceSrc(use, use->src, use->src->dst);
            SsaAddAllUses(use);
        } else if (use->opcode == 0x288) {
            Tuple *d = use->dst;
            if (!IsRegOrSym(d) && !IsIndirect(d))
                continue;
            if (IsReservedReg(d))
                continue;
            if (!d->prev)
                continue;
            if (UsesOf(d).count != 1)
                continue;
            if (KindOf(NextOf(use->src)) != 7)
                continue;
            __int64 value = ValueOf(NextOf(use->src));
            unsigned pos = (unsigned)value;
            Tuple *second = UsesOf(d).list[0].use;
            if (second->opcode != 0x28a)
                continue;
            if (KindOf(NextOf(second->src)) != 7)
                continue;
            if (BitPos(NextOf(second->src)) != pos)
                continue;
            if (UsesOf(d->next).count != 0)
                continue;
            if (UsesOf(second->dst->next).count != 0)
                continue;
            if (BitRange(pos, SizeOf(second) * 8 - pos) & other)
                continue;

            *out = t->indirectSym->definition;
            changed = 1;
            SsaRemoveAllUses(second);
            second->opcode = MapOpcode(0x13b);
            Tuple::RemoveSrc(second, second->src->next);
            Tuple::RemoveDst(second, second->dst->next);
            SsaAddAllUses(second);
            SsaRemoveAllUses(use);
            use->opcode = MapOpcode(0x13b);
            Tuple::RemoveSrc(use, use->src->next);
            Tuple::RemoveDst(use, use->dst->next);
            SsaAddAllUses(use);
        }
    }
    return changed;
}

extern __declspec(thread) unsigned char tls_113f4[];
extern __declspec(thread) int tls_115ac;

tagSYM *__fastcall RegGetSubReg(tagSYM *set, int bit, int n);
void __fastcall PpSsaTupRemove(Tuple *t);
Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);

// Turn a mov/add or lea of a value whose 32-bit offset is known into a lea.
// @ 0x100e7380 open 79% regalloc: reconstructed from the control flow; locals, spills and the cold split differ
int __fastcall PpSsaMovAddToLea(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    if (t->opcode == 0x29e) {
        unsigned char k = t->src->next->kind;
        if (k != 7)
            return 0;
    }

    Tuple *def = Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + 0x89e4));
    if (tls_114cc[((unsigned)def->field_14 >> 2)].count != 0)
        return 0;

    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (dst->reg->field_c != src->reg->field_c)
        return 0;

    if (src->next) {
        unsigned char k = src->next->kind;
        if (k != 7) {
            if (k != 1)
                return 0;
            if (!src->next->reg || src->next->reg->kind != 1)
                return 0;
        }
    }

    unsigned char kind = src->kind;
    if (((1 << kind) & 6) == 0 && ((1 << kind) & 0x60) == 0)
        return 0;
    if (kind == 1) {
        tagSYM *reg = src->reg;
        if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
            return 0;
    }
    if (!src->prev)
        return 0;

    Tuple *p = src->prev;
    if ((p->field_14 & 3) != 2)
        p = 0;
    else
        p = p->prev;
    if (!p || p->opcode != 0x13b)
        return 0;

    if (p->dst->next)
        return 0;
    Tuple *ps = p->src;
    if (ps->kind != 1 || !ps->reg || ps->reg->kind != 1)
        return 0;
    if (ps->reg->field_28 - ps->reg->field_c->field_28)
        return 0;
    if (p->field_2c != t->field_2c)
        return 0;
    if (tls_114cc[((unsigned)p->dst->field_14 >> 2)].count > 1)
        return 0;

    if (tls_115ac != 0 && src->next != 0 && src->next->kind == 1) {
        tagSYM *ar = src->next->reg;
        if (ar && ar->kind == 1) {
            unsigned a = ps->reg->number;
            unsigned b = ar->number;
            if (a != b && (a == 0x1e || a == 6 || a == 0x16 || a == 0xe)) {
                if (b == 0x16 || b == 0x1e || b == 6 || b == 0xe)
                    return 0;
            }
        }
    }

    if (p != t->prev) {
        if (PpSsaDefInRange(p->next, t->prev, (Tuple *)1)) {
            if (t->src->next) {
                Tuple *nd = t->src->next;
                if (nd->kind != 1 || !nd->reg || nd->reg->kind != 1)
                    return 0;
                if (PpSsaDefInRange(p->next, t->prev, nd))
                    return 0;
            }
            Tuple::MoveAfter(p, t);
        }
    }

    int off;
    int hi;
    int check = 1;
    switch (t->opcode) {
    case 3: {
        Tuple *n = t->src->next;
        if (n->kind == 7) {
            off = n->field_28;
            hi = n->field_2c;
        } else {
            off = 0;
            hi = 0;
        }
        break;
    }
    case 0x75:
        off = -1;
        hi = -1;
        check = 0;
        break;
    case 0xf7:
        off = 1;
        hi = 0;
        check = 0;
        break;
    case 0x29e: {
        Tuple *n = t->src->next;
        off = n->field_28;
        hi = n->field_2c;
        off = -off;
        hi = -(hi + (off != 0));
        break;
    }
    default:
        off = 0;
        hi = 0;
        break;
    }

    if (check) {
        if (hi < -1 || (hi == -1 && (unsigned)off < 0x80000000))
            return 0;
        if (hi > 0 || (hi == 0 && (unsigned)off > 0x7fffffff))
            return 0;
    }

    SsaRemoveAllUses(t);
    unsigned typeBits = t->type.bits;
    if ((typeBits & 0xfff) < 4) {
        unsigned base = (typeBits >> 12) & 0x1f;
        typeBits = (base << 12) | 4;
    }
    unsigned newSize = typeBits & 0xfff;

    Tuple *pf = p->src;
    if (newSize != ((unsigned short)pf->type.bits & 0xfff)) {
        pf->type.bits = typeBits;
        pf = p->src;
        pf->reg = RegGetSubReg((tagSYM *)(tls_113f4 + pf->reg->field_c->number * 0x64), newSize << 3, 0);
    }

    TupleType ty;
    ty.bits = typeBits;
    Tuple *ea;
    Tuple *ns = t->src->next;
    if (ns && (unsigned char)ns->kind != 7) {
        if (newSize != ((unsigned short)ns->type.bits & 0xfff)) {
            ns->type.bits = typeBits;
            ns->reg = RegGetSubReg((tagSYM *)(tls_113f4 + ns->reg->field_c->number * 0x64), newSize << 3, 0);
        }
        ea = Tuple::MakeEa(0x4ff, ty, 0, off, t->src->next, p->src);
        ea->src->field_14 &= ~3;
        ea->src->set_ssa_DefNo(0);
        ea->src->prev = t->src->next->prev;
        ea->dst->field_14 &= ~3;
        ea->dst->set_ssa_DefNo(0);
        ea->dst->prev = p->src->prev;
    } else {
        ea = Tuple::MakeEa(0x4fe, ty, 0, off, p->src, 0);
        ea->src->field_14 &= ~3;
        ea->src->set_ssa_DefNo(0);
        ea->src->prev = p->src->prev;
    }

    if (t->src->next)
        Tuple::RemoveSrc(t, t->src->next);
    Tuple::ReplaceSrc(t, t->src, ea);

    Tuple *d = t->dst;
    if (newSize != ((unsigned short)d->type.bits & 0xfff)) {
        d->type.bits = typeBits;
        d->reg = RegGetSubReg((tagSYM *)(tls_113f4 + d->reg->field_c->number * 0x64), newSize << 3, 0);
    }
    t->type.bits = typeBits;
    Tuple::RemoveDst(t, def);
    t->opcode = MapOpcode(0x114);
    SsaAddAllUses(t);
    PpSsaTupRemove(p);
    *out = t->next->prev;
    return 1;
}

struct tagFUNC {
    char pad_0[0x398];
    unsigned field_398;             // 0x398
};

extern __declspec(thread) tagFUNC *tls_850;
extern __declspec(thread) int tls_b950;

int __fastcall PpCanDeleteDefMov(Tuple *t, Tuple *b);
int __fastcall PpCanDeleteUseMov(Tuple *t, Tuple *b);
int __fastcall PpAddrFold(Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x10080b40 open 81% layout: the shared tails and the cold block are not reproduced, and the locals differ
void __fastcall PpEliminateMoves(Tuple *t)
{
    if ((tls_850->field_398 & 0x78000000) != 0 && tls_b950 != 0)
        return;

    Tuple *dst = t->dst;
    do {
        if (dst->kind != 1 || dst->reg != 0)
            break;
        tagSYM *d = (tagSYM *)dst->sym;
        if (d->kind != 3 || d->field_18 != 0)
            break;
        tagSYM *s = d->field_c;
        if (s->field_44 == 0) {
            Tuple::Remove(t, 0);
            return;
        }
        if (s->field_40 != 1 || s->field_44 != 1)
            break;
        if (!PpCanDeleteDefMov(t, (Tuple *)s->field_3c))
            break;
        Tuple *sl = t->src;
        unsigned char k = sl->kind;
        if (k != 1 || sl->reg != 0)
            break;

        Tuple *found = Tuple::FindSrcSym((Tuple *)s->field_3c, s);
        unsigned ftype = found->type.bits;
        tagSYM *op = (tagSYM *)sl->sym;
        int tail = (((1 << k) & 6) != 0 || op->kind == 3);
        if (!tail) {
            unsigned sh = op->field_30;
            if (sh != 0) {
                unsigned v = 1u << (sh - 1);
                if (v >= (t->type.bits & 0xfff) && v < (((Tuple *)s->field_3c)->type.bits & 0xfff))
                    break;
            }
        }
        tagSYM *osym = op->field_c;
        if (op->kind == 3 && op->field_18 == 0) {
            unsigned base = (op->field_0 >> 12) & 0x1f;
            if ((1 << base) & 0x1e) {
                if (osym->field_3c == (void *)t)
                    osym->field_3c = (void *)s->field_3c;
                if (ftype == dst->type.bits) {
                    Tuple::ReplaceAndUnlinkSrc((Tuple *)s->field_3c, found, sl);
                    Tuple::Free(found);
                    if (t->opcode == 3)
                        PpAddrFold((Tuple *)t->field_38);
                    Tuple::Remove(t, 0);
                    return;
                }
                Tuple *x = (Tuple *)sl->reg;
                if (x && x->kind == 1)
                    x = (Tuple *)RegGetSubReg((tagSYM *)x, (int)(ftype & 0xfff) << 3, 0);
                TupleType ty;
                ty.bits = ftype;
                tagSYM *eq = SymMakeEquiv(op, ty, ftype & 0xfff, 0);
                Tuple *mr = Tuple::MakeReg(0x4fb, ty, eq, (tagSYM *)x);
                Tuple::ReplaceSrc((Tuple *)s->field_3c, found, mr);
                if (osym->kind == 3 && osym->field_18 == 0 && osym->field_c != osym) {
                    eq->field_38 = osym->field_38;
                    eq->field_3c = osym->field_3c;
                    eq->field_40 = osym->field_40;
                    eq->field_44 = osym->field_44;
                    eq->field_48 = osym->field_48;
                }
                Tuple::Remove(t, 0);
                return;
            }
        }
        if (op->kind != 1) {
            if (op->field_24 >= (int)(ftype & 0xfff))
                break;
        }
        // The dst move is rewritten into the equivalent src form.
        Tuple *x = (Tuple *)sl->reg;
        if (x && x->kind == 1)
            x = (Tuple *)RegGetSubReg((tagSYM *)x, (int)(ftype & 0xfff) << 3, 0);
        TupleType ty;
        ty.bits = ftype;
        tagSYM *eq = SymMakeEquiv(op, ty, ftype & 0xfff, 0);
        Tuple *mr = Tuple::MakeReg(0x4fb, ty, eq, (tagSYM *)x);
        Tuple::ReplaceDst((Tuple *)s->field_3c, found, mr);
        if (osym->kind == 3 && osym->field_18 == 0 && osym->field_c != osym) {
            eq->field_38 = osym->field_38;
            eq->field_3c = osym->field_3c;
            eq->field_40 = osym->field_40;
            eq->field_44 = osym->field_44;
        }
        Tuple::Remove(t, 0);
        return;
    } while (0);

    Tuple *src = t->src;
    if (src->kind != 1 || src->reg != 0)
        return;
    tagSYM *sd = (tagSYM *)src->sym;
    if (sd->kind != 3 || sd->field_18 != 0)
        return;
    tagSYM *s2 = sd->field_c;
    if (s2->field_40 != 1 || s2->field_44 != 1)
        return;
    Tuple *saved = (Tuple *)s2->field_38;
    if (!PpCanDeleteUseMov(saved, t))
        return;
    unsigned char k2 = dst->kind;
    if (k2 != 1)
        return;
    Tuple *found2 = Tuple::FindDstSym(saved, ((tagSYM *)t->src->sym)->field_c);
    unsigned ftype2 = found2->type.bits;
    tagSYM *op2 = (tagSYM *)dst->sym;
    unsigned mask2 = (1 << k2) & 6;
    if (mask2 != 0 && op2->kind == 3) {
        // hot
    } else {
        unsigned sh = op2->field_30;
        if (sh != 0) {
            unsigned v = 1u << (sh - 1);
            if (v >= (t->type.bits & 0xfff) && v < (((Tuple *)saved)->type.bits & 0xfff))
                return;
        }
    }
    tagSYM *osym2 = op2->field_c;
    if (op2->kind == 3 && op2->field_18 == 0) {
        unsigned base = (op2->field_0 >> 12) & 0x1f;
        if ((1 << base) & 0x1e) {
            if (osym2->field_3c == (void *)t)
                osym2->field_3c = (void *)saved;
            if (ftype2 == dst->type.bits) {
                Tuple::ReplaceAndUnlinkDst(saved, found2, dst);
                Tuple::Free(found2);
                if (t->opcode == 3)
                    PpAddrFold((Tuple *)t->field_38);
                Tuple::Remove(t, 0);
                return;
            }
            Tuple *x2 = (Tuple *)dst->reg;
            if (x2 && x2->kind == 1)
                x2 = (Tuple *)RegGetSubReg((tagSYM *)x2, (int)(ftype2 & 0xfff) << 3, 0);
            TupleType ty2;
            ty2.bits = ftype2;
            tagSYM *eq2 = SymMakeEquiv(op2, ty2, ftype2 & 0xfff, 0);
            Tuple *mr2 = Tuple::MakeReg(0x4fb, ty2, eq2, (tagSYM *)x2);
            Tuple::ReplaceDst(saved, found2, mr2);
            if (osym2->kind == 3 && osym2->field_18 == 0 && osym2->field_c != osym2) {
                eq2->field_38 = osym2->field_38;
                eq2->field_3c = osym2->field_3c;
                eq2->field_40 = osym2->field_40;
                eq2->field_44 = osym2->field_44;
            }
            Tuple::Remove(t, 0);
            return;
        }
    }
    if (op2->kind != 1) {
        if (op2->field_24 >= (int)(ftype2 & 0xfff))
            return;
    }
    Tuple *x3 = (Tuple *)dst->reg;
    if (x3 && x3->kind == 1)
        x3 = (Tuple *)RegGetSubReg((tagSYM *)x3, (int)(ftype2 & 0xfff) << 3, 0);
    TupleType ty3;
    ty3.bits = ftype2;
    tagSYM *eq3 = SymMakeEquiv(op2, ty3, ftype2 & 0xfff, 0);
    Tuple *mr3 = Tuple::MakeReg(0x4fb, ty3, eq3, (tagSYM *)x3);
    Tuple::ReplaceDst(saved, found2, mr3);
    if (osym2->kind == 3 && osym2->field_18 == 0 && osym2->field_c != osym2) {
        eq3->field_38 = osym2->field_38;
        eq3->field_3c = osym2->field_3c;
        eq3->field_40 = osym2->field_40;
        eq3->field_44 = osym2->field_44;
    }
    Tuple::Remove(t, 0);
}
