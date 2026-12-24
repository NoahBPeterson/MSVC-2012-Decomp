// Conversion and resizing in the late size pass.
enum TyBaseType { TyUnsigned = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short n) { Init(base, n, TyAlignDefault); }
    TyBaseType base() const { return TyBaseType((bits >> 12) & 0x1f); }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *base;
    char field_10[8];
    Tuple *definition;
    char field_1c[8];
    int size;
    int offset;
    int field_2c;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned flags;
    int field_20;
    tagSYM *sym;
    union { tagSYM *reg; __int64 value; };
    Tuple *src;
    Tuple *dst;
    int field_38;

    static __int64 FixIval(__int64, TupleType);
};

tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYM *RegGetSubReg(tagSYM *, int, int);
int SzoFindHighZero(tagSYM *, unsigned);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
void SzoResetLeafHiZero(Tuple *);
int SmdOpcodeIsShift(Tuple *);
extern const unsigned g_103f337c;

// @ 0x101422a0 forced 0,1,14,15,2,7,8,10,11,13,12,9/3,4,5,6; prio _t$1 last; reg _t$1#1 ebx; reg _to$1 ebx; cse L22#2 off; order 2 7 < 4 < 8 < 6
int __fastcall SzoUnnecessaryConvert(Tuple *t)
{
    Tuple *src = t->src;
    if (!((1u << src->kind) & 6) || !src->sym->definition)
        return 0;

    // A narrow conversion tests the destination signedness. A widening
    // conversion tests the source. The larger width is at least four bytes.
    unsigned short outType = (unsigned short)t->type.bits;
    unsigned short inType = (unsigned short)src->type.bits;
    unsigned short to = outType & 0xfff;
    unsigned short from = inType & 0xfff;
    unsigned bits;
    if (to < from) {
        bits = ((from > 4 ? inType & 0xfff : 4) - (outType & 0xfff)) * 8;
        if (t->dst->type.base() != TyUnsigned)
            ++bits;
    } else {
        bits = ((to > 4 ? outType & 0xfff : 4) - (inType & 0xfff)) * 8;
        if (src->type.base() != TyUnsigned)
            ++bits;
    }
    return SzoFindHighZero(src->sym, bits) != 0;
}

// @ 0x10142070 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _next$1 ecx
void __fastcall SzoResizeInstr(Tuple *t, int n)
{
    t->type = TupleType(t->type.base(), n);
    TupleType type = t->type;
    // A sentinel destination is left alone. Its sources can still change.
    if (t->dst->type.bits != g_103f337c) {
        int defined = t->dst->sym->definition != 0;
        SzoRetypeLeaf(t->dst, TupleType(type.base(), n), 0);
        SzoResetLeafHiZero(t->dst);
        if (defined)
            t->dst->sym->definition = t;
    }
    if (t->kind == 0xe)
        return;
    for (Tuple *src = t->src, *next; src; src = next) {
        next = src->next;  // Retyping can change the operand list.
        if (src->kind == 0xb)
            continue;
        if ((src->flags & 0x80) || src->type.size() == n)
            break;
        SzoRetypeLeaf(src, type, 0);
        if (((1u << src->kind) & 6) && src->sym->definition)
            SzoResetLeafHiZero(src->sym->definition->dst);
        if (t->opcode == 0x537 || t->opcode == 0x530 || SmdOpcodeIsShift(t))
            break;
    }
}

// @ 0x10142170 open 87% regalloc: with frame align on, prio _size$1 last, prio t316 first, reg t316 dl, reg t315, t317 and t337 ecx and corder _restore < _size every instruction agrees and only one place differs: the volatile read in the else branch makes ours load `type` again at the join, where the original loads it only in the branch that writes the base. With a plain read there the type is right, but the size is copied from its register instead of its slot; no single or paired reg, prio, spill, cse or copyprop line changes either
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int offset)
{
    int restore = 0;
    if (t->type.bits == type.bits)
        return t;
    int size = type.bits & 0xfff;
    if (t->kind <= 2) {
        tagSYM *base = t->sym->base;
        // Carry the old base's extent across SymMakeEquiv only when the
        // widened symbol runs past a flagged base. The original reads the size from its stack slot for both copies.
        int oldSize;
        if ((base->flags & 0x20) && t->sym->offset + size > base->size) {
            base->flags &= ~0x20;
            oldSize = base->kind == 3 ? base->field_2c : *(volatile int *)&size;
            restore = 1;
        } else {
            oldSize = *(volatile int *)&size;
        }
        Tuple *definition = t->sym->definition;
        t->sym = SymMakeEquiv(t->sym, type, size, offset);
        t->sym->definition = definition;
        if (restore) {
            tagSYM *newBase = t->sym->base;
            newBase->flags |= 0x20;
            if (newBase->kind == 3)
                newBase->field_2c = oldSize - offset;
        }
        if (t->kind == 1 && t->reg && t->reg->kind == 1)
            t->reg = RegGetSubReg(t->reg, size * 8, offset * 8);
    } else if (t->kind <= 6) {
        t->field_38 += offset;
    } else {
        t->value = Tuple::FixIval(t->value, type);
    }
    t->type = type;
    return t;
}
