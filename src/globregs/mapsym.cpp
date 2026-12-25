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
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A stand-in with the meaning of src/fgopt/equivtype.cpp, which compares the two words at once. FindMapSym loads ecx again
// before each call, as if the call changed it. The real body leaves ecx alone; comparing in two parts makes this one use it.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.BaseType() == b.BaseType() && ((a.bits ^ b.bits) & ~0x1f000) == 0;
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

// @ 0x100cc340 forced 0,1,2,3,4,5,6,8,10,12,14,16,18,19,20,21,22,23,24,25,26,27,28,31,30,32,34,60,62,63,64,65,66,68,72,73,74,29,36,37,38,39,40,43,42,44,46,47~,41,48,49,50,56,55,57,58,71,69,70,15~,11,13,35~,17,45,51,52,53,54,61,59~,67,7/9,33; speed off; order 22 7 < 3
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
            if (Covers(p, sym)) {
                // The original has sym in a register already at the compare of the offsets, and loads it back separately where
                // the offsets differ and where p is not larger. So both of these ways used sym, in tests that are gone: their
                // two arms did the same, and c2 merged them after it had given out the registers. What they tested is a
                // guess; the barriers only keep the arms apart until then.
                if (sym->offset == p->offset) {
                    if (p->size > sym->size) {
                        if (!best || p->size > best->size)
                            best = p;
                    } else {
                        if (sym->kind == 3 && best && best->offset == p->offset && sym->offset == best->offset)
                            _ReadWriteBarrier();
                        else
                            _ReadWriteBarrier();
                    }
                } else {
                    if (sym->kind == 3 && best && sym->offset > p->offset)
                        _ReadWriteBarrier();
                    else
                        _ReadWriteBarrier();
                }
            }
        }
    }
    return best;
}
