// Conversion and resizing in the late size pass.
enum TyBaseType { TyUnsigned = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    explicit __forceinline TupleType(unsigned b) : bits(b) {}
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

// Invented, and never called: the address of a local goes to it in a branch that folds away. c2 then keeps the local in
// its stack slot, also where a register still holds the value.
int IsKept(const volatile int *, int);
static __forceinline void KeepInSlot(const volatile int *local, int op)
{
    if (op == 0)
        IsKept(local, op);
}

// @ 0x10142170 forced 0,1,7,8,9,10,11,12,19,20,21,27,3,4,5,6,13,2,15,16,22,26,24,14,17,18,25,23; speed off; frame align on; counts entry=100000 fill; copyprop L23#6 off; reg t344 esi; prio _bits$1 first; corder _restore < _size
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int offset)
{
    int restore = 0;
    if (t->type.bits == type.bits)
        return t;
    // volatile, and its address taken: the original stores the size once and reads the stack slot at every later use.
    volatile int size = type.bits & 0xfff;
    KeepInSlot(&size, 1);
    if (t->kind <= 2) {
        tagSYM *base = t->sym->base;
        // Carry the old base's extent across SymMakeEquiv only when the
        // widened symbol runs past a flagged base.
        int oldSize;
        if ((base->flags & 0x20) && t->sym->offset + (int)(type.bits & 0xfff) > base->size) {
            base->flags &= ~0x20;
            oldSize = base->kind == 3 ? base->field_2c : size;
            restore = 1;
        } else {
            oldSize = *(int *)&size;    // not a volatile read: after one c2 loads type again
        }
        Tuple *definition = t->sym->definition;
        unsigned bits = type.bits;      // read before the size, as in the original
        int newSize = size;
        t->sym = SymMakeEquiv(t->sym, TupleType(bits), newSize, offset);
        t->sym->definition = definition;
        if (restore) {
            tagSYM *newBase = t->sym->base;
            newBase->flags |= 0x20;
            if (newBase->kind == 3)
                newBase->field_2c = oldSize - offset;
        }
        if (t->kind == 1) {
            tagSYM *reg = t->reg;
            if (reg && reg->kind == 1)
                t->reg = RegGetSubReg(reg, size * 8, offset * 8);
        }
    } else if (t->kind <= 6) {
        t->field_38 += offset;
    } else {
        t->value = Tuple::FixIval(t->value, TupleType(type.bits));
    }
    t->type = type;
    return t;
}
