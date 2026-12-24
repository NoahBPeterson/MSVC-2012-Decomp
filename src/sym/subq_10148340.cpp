// SymMakeEquiv (sym.obj): the symbol for a part of sym's variable with a type, a size and an offset. Finds it, or
// makes it and puts it into the list of the variable's symbols; when the new part reaches beyond the variable's base
// symbol, a larger base symbol is made as well.

enum TyBaseType { TyBlock = 6, TyVector0 = 0xc, TyVector1 = 0xd, TyVector2 = 0xe };
enum TyFEAlign { TyAlignDefault = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

struct tagSYMBOL {
    char field_0[0x1c];
    long size;                                  // 1c
};

struct tagSYM {
    TupleType type;                             // 00
    tagSYMBOL *symbol;                          // 04
    unsigned char storage, flags_9, flags_a, flags_b;
    tagSYM *base, *nextEquiv;                   // 0c, 10
    char field_14[0x10];
    long size, offset;                          // 24, 28
};

int InDPStubProcessing();
void ItfChangePasSymEquivBase(tagSYM *, tagSYM *);
void SSSetBESym(tagSYMBOL *, tagSYM *);
unsigned char MscRestrictAlign(TupleType, unsigned char);
tagSYM *SymFindEquiv(tagSYM *, TupleType, unsigned long, long, tagSYM **);
tagSYM *SymNewEquiv(tagSYM *, TupleType, unsigned long, long);
void SymNewBaseEquiv(tagSYM *, tagSYM *, tagSYM *);
void SymChangeAlignment(tagSYM *, unsigned char);
void SymInsertEquivAt(tagSYM *, tagSYM *, tagSYM *);

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    unsigned short size = (unsigned short)(type.bits & 0xfff);
    __assume(&type != 0);
    return size;
}

static __forceinline int IsVector(const TupleType &type, unsigned short limit = 16)
{
    return (type.BaseType() == 0xc && SizeOf(type) <= limit) || (type.BaseType() == 0xd && SizeOf(type) <= limit)
        || (type.BaseType() == 0xe && SizeOf(type) <= limit);
}

static __forceinline int IsVectorSize(long size)
{
    return (unsigned long)(size - 1) <= 15 && size > 0 && (size & (size - 1)) == 0;
}

static __forceinline int IsBlock(const TupleType &type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

static __forceinline int CanGrow(tagSYM *base, tagSYM *equiv, const TupleType &type, long newSize)
{
    unsigned char storage = equiv->storage;
    if ((storage == 3 || storage == 4 || storage == 5 || storage == 6) && !(IsVector(type) && IsVectorSize(newSize))
        && newSize - base->symbol->size > 4)
        return 0;
    if (InDPStubProcessing()) {
        storage = equiv->storage;
        if (storage == 3 || storage == 4 || storage == 5 || storage == 6 || storage == 8)
            return 0;
    }
    return 1;
}

static __forceinline int Log2(const TupleType &type)
{
    int log = 0;
    unsigned size = type.Size() ? type.Size() * 2 - 1 : 8;
    while (size >>= 1)
        ++log;
    return log;
}

static __forceinline long EndOf(tagSYM *sym)
{
    long size = sym->size;
    __assume(sym != 0);
    return size + sym->offset;
}

// @ 0x10148340 open 83%
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset)
{
    tagSYM *base = sym->base;
    tagSYM *prev;
    offset += sym->offset;
    if (type.bits & 0xfff)
        size = type.bits & 0xfff;
    tagSYM *equiv = SymFindEquiv(sym, type, size, offset, &prev);
    if (equiv)
        return equiv;
    equiv = SymNewEquiv(sym, type, size, offset);
    if ((base->offset > equiv->offset || EndOf(base) < EndOf(equiv)) && base->base->symbol) {
        long newSize = equiv->size - base->offset + equiv->offset;
        if (CanGrow(base, equiv, type, newSize)) {
            if (base->size == 0) {
                base->size = newSize;
            } else if (equiv->offset == 0) {
                tagSYM *made = equiv;
                tagSYM *before;
                if (IsBlock(base->type) && !IsBlock(type)) {
                    SymInsertEquivAt(base, prev, equiv);
                    before = equiv;
                    equiv = SymNewEquiv(base, TupleType(TyBlock, (unsigned short)newSize, TyAlignDefault), newSize, 0);
                } else {
                    before = prev;
                }
                ItfChangePasSymEquivBase(base, equiv);
                equiv->symbol = base->symbol;
                SSSetBESym(equiv->symbol, 0);
                SSSetBESym(equiv->symbol, equiv);
                base->symbol = 0;
                SymNewBaseEquiv(equiv, base, before);
                return made;
            } else {
                TupleType larger;
                if (IsVector(type) && IsVectorSize(newSize))
                    larger = TupleType((TyBaseType)type.BaseType(), (unsigned short)newSize, TyAlignDefault);
                else
                    larger = TupleType(TyBlock, (unsigned long)newSize < 0x1000 ? (unsigned short)newSize : 0, TyAlignDefault);
                if (prev == base && equiv->offset >= 0) {
                    tagSYM *made = SymMakeEquiv(base, larger, newSize, 0);
                    SymInsertEquivAt(made->base, made->base, equiv);
                } else {
                    tagSYM *made = SymMakeEquiv(base, larger, newSize, 0);
                    SymInsertEquivAt(made->base, prev, equiv);
                }
                return equiv;
            }
        }
    }
    if (equiv->storage == 3 && equiv->size > base->size && equiv->offset == 0) {
        SymNewBaseEquiv(equiv, base, prev);
        SymChangeAlignment(equiv, MscRestrictAlign(equiv->type, (unsigned char)(Log2(equiv->type) + 1)));
        return equiv;
    }
    equiv->base = base;
    equiv->nextEquiv = prev->nextEquiv;
    prev->nextEquiv = equiv;
    return equiv;
}
