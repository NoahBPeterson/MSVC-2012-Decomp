// SSA peepholes of ssapeeps.obj, ssapeepscommon.obj and peeps.obj reconstructed in this batch.
#include "tuple.h"

// The compiler's symbols, as far as these peepholes read them.
struct tagSYM {
    TupleType type;                 // 0x00
    int field_4;                    // 0x04
    unsigned char kind;             // 0x08: 1: register, 3: ...
    char pad_9[3];
    union { tagSYM *field_c; unsigned char byte_c; }; // 0x0c: the symbol it is a part of, or itself
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    Tuple *field_18;                // 0x18
    int field_1c;                   // 0x1c
    union { unsigned number; Tuple *definition; };  // 0x20: register number, or the defined tuple
    int size;                       // 0x24: in bytes
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    unsigned char alignment;        // 0x30: its logarithm plus one, 0: not known
    char pad_31[3];
    int field_34;                   // 0x34
    Tuple *def;                     // 0x38: with one definition and one use: these
    Tuple *use;                     // 0x3c
    int defCount;                   // 0x40
    int useCount;                   // 0x44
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

static __forceinline unsigned char SymKind(tagSYM *sym) { __assume(sym != 0); return sym->kind; }
static __forceinline int Alignment(tagSYM *sym) { return (int)(1i64 << (unsigned char)(sym->alignment - 1)); }
// A register operand that has no register yet.
static __forceinline bool IsVirtualReg(Tuple *t) { return t->kind == 1 && t->reg == 0; }

static __forceinline int IsRegOrSymKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Whether the symbol on the one side of the move t is aligned for t but not for the wider tuple `other`.
static __forceinline bool IsMisaligned(Tuple *t, unsigned char kind, tagSYM *sym, Tuple *other)
{
    if (IsRegOrSymKind(kind) && sym->kind == 3)
        return false;
    if (!sym->alignment)
        return false;
    int alignment = Alignment(sym);
    return alignment >= (int)SizeOf(t) && alignment < (int)SizeOf(other);
}

static __forceinline tagSYM *PartOfReg(tagSYM *reg, const TupleType &type)
{
    if (reg && reg->kind == 1)
        reg = RegGetSubReg(reg, (type.bits & 0xfff) * 8, 0);
    return reg;
}

// Copy propagation of a plain move t: into the only use of what it sets, or else back into the only definition of what
// it reads.
// @ 0x10080b40 forced 0,2,3,39,40,78,4,5,6,8,9,10,11,12,13,14,19,20,21,23,24,28,29,30,68,76,77,41,42,43,44,45,46,47,48,49,50,51,52,54,59,60,61,62,63,66,67,53,55,56,58,22,38,57~,31,34,35,36,37,69,72,73,74,75,70,71,7/1,15,16,17,18,25,26,27,32,33,64,65; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _from$1#1 ecx; reg _var$1 eax
void __fastcall PpEliminateMoves(Tuple *t)
{
    if ((tls_850->field_398 & 0x78000000) != 0 && tls_b950 != 0)
        return;

    Tuple *dst = t->dst;
    do {
        if (!IsVirtualReg(dst) || dst->sym->kind != 3 || dst->sym->field_18)
            break;
        tagSYM *var = dst->sym->field_c;
        if (var->useCount == 0) {
            Tuple::Remove(t, 0);
            return;
        }
        if (var->defCount != 1 || var->useCount != 1)
            break;
        Tuple *use = var->use;
        if (!PpCanDeleteDefMov(t, use))
            break;
        Tuple *from = t->src;
        unsigned char kind = from->kind;
        if (!IsVirtualReg(from))
            break;
        Tuple *found = Tuple::FindSrcSym(use, var);
        TupleType type = found->type;
        tagSYM *sym = from->sym;
        if (IsMisaligned(t, kind, sym, use))
            break;
        tagSYM *whole = sym->field_c;
        if (SymKind(sym) == 3 && !sym->field_18) {
            if (!((1 << sym->type.BaseType()) & 0x1e) && (int)(type.bits & 0xfff) > sym->size)
                break;
            if (whole->use == t)
                whole->use = use;
        } else if (SymKind(sym) != 1 && (int)(type.bits & 0xfff) > sym->size) {
            break;
        }

        if (type.bits == dst->type.bits) {
            Tuple::ReplaceAndUnlinkSrc(use, found, from);
            Tuple::Free(found);
            if (whole->kind == 3)
                PpAddrFold(whole->def);
        } else {
            tagSYM *reg = PartOfReg(from->reg, type);
            tagSYM *part = SymMakeEquiv(sym, type, type.bits & 0xfff, 0);
            Tuple::ReplaceSrc(use, found, Tuple::MakeReg(0x4fb, type, part, reg));
            if (whole->kind == 3 && !whole->field_18 && whole->field_c != whole) {
                part->def = whole->def;
                part->use = whole->use;
                part->defCount = whole->defCount;
                part->useCount = whole->useCount;
                part->field_48 = whole->field_48;
            }
        }
        Tuple::Remove(t, 0);
        return;
    } while (0);

    Tuple *from = t->src;
    if (!IsVirtualReg(from) || from->sym->kind != 3 || from->sym->field_18)
        return;
    tagSYM *var = from->sym->field_c;
    if (var->defCount != 1 || var->useCount != 1)
        return;
    Tuple *def = var->def;
    if (!PpCanDeleteUseMov(def, t))
        return;
    unsigned char kind = dst->kind;
    if (dst->kind != 1)
        return;
    Tuple *found = Tuple::FindDstSym(def, t->src->sym->field_c);
    TupleType type = found->type;
    tagSYM *sym = dst->sym;
    if (IsMisaligned(t, kind, sym, def))
        return;
    tagSYM *whole = sym->field_c;
    if (SymKind(sym) == 3 && !sym->field_18) {
        if (!((1 << sym->type.BaseType()) & 0x1e) && (int)(type.bits & 0xfff) > sym->size)
            return;
        whole->def = def;
    } else if (SymKind(sym) != 1 && (int)(type.bits & 0xfff) > sym->size) {
        return;
    }

    if (type.bits == dst->type.bits) {
        Tuple::ReplaceAndUnlinkDst(def, found, dst);
        Tuple::Free(found);
        if (dst->reg && dst->reg->kind == 3 && dst->reg->field_18)
            dst->sym->field_18 = def;
        if (whole->kind == 3)
            PpAddrFold(def);
    } else {
        tagSYM *reg = PartOfReg(dst->reg, type);
        tagSYM *part = SymMakeEquiv(sym, type, type.bits & 0xfff, 0);
        Tuple::ReplaceDst(def, found, Tuple::MakeReg(0x4fb, type, part, reg));
        if (whole->kind == 3 && !whole->field_18 && whole->field_c != whole) {
            part->def = whole->def;
            part->use = whole->use;
            part->defCount = whole->defCount;
            part->useCount = whole->useCount;
        }
    }
    Tuple::Remove(t, 0);
}
