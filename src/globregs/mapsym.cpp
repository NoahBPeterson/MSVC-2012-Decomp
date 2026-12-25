// build: ltcg
// Choose a wider, register-eligible member of a symbol's equivalence
// class. The member must start at exactly the source displacement.
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &t) : bits(t.bits) {}
    int GetIndex() const;
    static bool EquivType(const TupleType &, const TupleType &);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 31; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    tagSYM *root;
    tagSYM *nextEquiv;
    char field_14[0x10];
    int size, offset;
    char field_2c[0x14];
    int field_40;
};

extern const int g_10002820[];
extern const TupleType g_103e793c, g_103e7940, g_103e7944, g_103e7948;
unsigned char TyMdCanEnReg(TupleType);

// This equality test leaves both argument registers intact in the linked build.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

static __forceinline int SmallVector(const TupleType &type, unsigned base)
{
    return type.BaseType() == base && type.Size() <= 16;
}

static __forceinline int Ordinary(const TupleType &type)
{
    return type.BaseType() != 5 && type.BaseType() != 15 &&
        type.bits != g_103e793c.bits && type.bits != g_103e7940.bits && type.bits != g_103e7944.bits &&
        !SmallVector(type, 12) && !SmallVector(type, 13) && !SmallVector(type, 14);
}

static __forceinline int Compatible(const TupleType &from, const TupleType &to)
{
    if (!TupleType::EquivType(to, g_103e793c) && !TupleType::EquivType(to, g_103e7940) &&
        !TupleType::EquivType(to, g_103e7944) && !SmallVector(to, 12) &&
        !SmallVector(to, 13) && !SmallVector(to, 14))
        return false;
    unsigned fromBase = from.BaseType();
    unsigned toBase = to.BaseType();
    if (toBase == fromBase)
        return true;
    if ((TupleType::EquivType(to, g_103e7940) || SmallVector(to, 13)) &&
        (TupleType::EquivType(from, g_103e793c) || SmallVector(from, 12)))
        return true;
    return (to.bits == g_103e7948.bits || to.bits == g_103e7940.bits) && fromBase == 5;
}

static __forceinline int CanUseRegister(tagSYM *sym)
{
    int index = sym->type.GetIndex();
    if (TyMdCanEnReg(sym->type) == 1)
        return 1;
    return g_10002820[index];
}

static __forceinline int Covers(tagSYM *p, tagSYM *sym)
{
    if (p->offset > sym->offset) return 0;
    if (p->offset + p->size < sym->offset + sym->size) return 0;
    return 1;
}

// @ 0x100cc340 open 90% regalloc: the branches agree with the original. With speed off, the measured counts of the original and Compatible's first three tests mostly true, the block order comes out almost by itself and one choice differs: after the compare of the two offsets the original has sym in eax, ours in esi (4 instructions). Not decided by: 23 shapes of the last tests, accessors, 110 sets of counts, prio, spill and recalc of every value
tagSYM *FindMapSym(tagSYM *sym, tagSYM *head)
{
    tagSYM *best = 0;
    int ordinary = sym->size < 8 && Ordinary(sym->type);
    int small = sym->size <= 8;
    if ((ordinary || small) && (sym->size < head->size || sym->kind == 3) && !head->field_40) {
        for (tagSYM *p = head; p; p = p->nextEquiv) {
            if (p == sym)
                continue;
            if (!CanUseRegister(p))
                continue;
            if (!(ordinary && Ordinary(p->type)) && !(small && Compatible(sym->type, p->type)))
                continue;
            if (Covers(p, sym) && sym->offset == p->offset && p->size > sym->size &&
                (!best || p->size > best->size))
                best = p;
        }
    }
    return best;
}
