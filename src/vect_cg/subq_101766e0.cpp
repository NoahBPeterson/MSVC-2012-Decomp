enum ISA_AVAILABILITY { ISA_NONE = 0 };
enum TyBaseType { VectorFloat = 12, VectorDouble, VectorInteger };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    __forceinline void Init(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    __forceinline unsigned Kind() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple;
struct tagSYMLINK {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[0xc];
    tagSYMLINK *owner;              // 0x0c
    char field_10[8];
    Tuple *def;                     // 0x18
};
class Tuple {
public:
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned long opcode;           // 8
    unsigned char kind;             // c
    unsigned char flags;            // d
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; bool field_24; };  // 0x24
    tagSYM *reg;                    // 0x28
    tagSYM *indirect;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[0x10];
    unsigned short intrinNum;       // 0x48
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void Remove(Tuple *t, int how);
};
Tuple *__fastcall VECT_CgGetVectorSource(Tuple *);
TupleType VECT_CgUnvectorizeType(TupleType);
TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, TupleType, int, ISA_AVAILABILITY) const;
};
extern VectorOpcodeTable g_10304000;
extern TupleType g_103e7368, g_103e736c, g_103e7370;

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline const TupleType &typeOf(Tuple *t) { __assume(t != 0); return t->type; }
static __forceinline tagSYM *symOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline Tuple *definition(tagSYM *sym) { __assume(sym != 0); return sym->def; }

static __forceinline void setDefinition(tagSYM *sym, Tuple *def)
{
    if (sym->owner->field_10)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}

// volatile: the original reads the symbol again at each use
static __forceinline tagSYM *symbolOf(Tuple *t) { return *(tagSYM *volatile *)&t->sym; }

static __forceinline void setDefinition(Tuple *leaf, Tuple *def)
{
    if (symbolOf(leaf)->owner->field_10)
        SymSetSyDef(symbolOf(leaf), def);
    else
        symbolOf(leaf)->def = def;
}

static __forceinline bool isVector(unsigned base, const TupleType &type, unsigned kind)
{
    return base == kind && type.Size() <= 16;
}

// Replaces a conversion by the vector intrinsic for it. When the two element sizes differ, the vector of the smaller
// elements fills only a part of its register.
// @ 0x101766e0 open 92% frame: one byte differs with layout 0,1,2,3,5,7,9,11,15,17,18,23,24,25,26,28,29,19,21,22,16/4,12,13,14,6,8,10,20,27, counts entry=0 fill, frame align pad, reg t658 ecx, speed off, conv match dead=0,5, conv Remove dead=1 and conv Init dead=3 forced: the temporary for the result of VECT_CgVectorizeType shares the stack slot of toSize and the second narrow in the original, and here it cannot (slot is refused: overlap; cjoin: LiveOnDef). Tried for it: braces, a const reference, a named local, inline helpers with a result or an out parameter, the assignment inside the MakeTmpReg argument, other types and orders of toSize and fromSize
Tuple *VECT_GenConvertIntrinsic(Tuple *t, int size, ISA_AVAILABILITY isa)
{
    Tuple *where = t;
    Tuple *src = VECT_CgGetVectorSource(t->src);
    TupleType srcType = src->type;
    Tuple *dst = t->dst;
    TupleType type = dst->type;
    if (TupleType::EquivType(typeOf(dst), g_103e7370) || TupleType::EquivType(typeOf(dst), g_103e736c) ||
        TupleType::EquivType(typeOf(dst), g_103e7368) || isVector(type.Kind(), typeOf(dst), 0xc) ||
        isVector(type.Kind(), typeOf(dst), 0xd) || isVector(type.Kind(), typeOf(dst), 0xe)) {
        Tuple::UnlinkDst(t, dst);
        if (src == t->src)
            Tuple::UnlinkSrc(t, src);
        where = t->next;
        Tuple::Remove(t, 0);
    } else {
        type = VECT_CgVectorizeType(t->type, size, 0);
        dst = Tuple::MakeTmpReg(type);
        setDefinition(dst->sym, dst);
    }
    TupleType from;
    {
        TupleType element = VECT_CgUnvectorizeType(srcType);
        from = element;
    }
    TupleType to;
    {
        TupleType element = VECT_CgUnvectorizeType(type);
        to = element;
    }
    unsigned short toSize = to.Size(), fromSize = from.Size();
    if (fromSize < toSize) {
        TupleType narrow;
        int bytes = from.Size() * size / to.Size() / 8;
        narrow.Init(srcType.BaseType(), bytes);
        src = Tuple::MakeTmpUnary(0x514, narrow, src, Tuple::InsertBefore, where)->dst;
    }
    unsigned short number = g_10304000.match(0x514, to, from, size, isa);
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, src->type, src, Tuple::InsertBefore, where);
    Tuple *result = Tuple::MakeIntrinsic(number, dst->type, dst, copy->dst, Tuple::InsertAfter, copy);
    if (fromSize > toSize) {
        TupleType narrow;
        int bytes = to.Size() * size / from.Size() / 8;
        narrow.Init(type.BaseType(), bytes);
        result->type = narrow;
        Tuple::ReplaceAndUnlinkDst(result, result->dst, Tuple::MakeTmpReg(narrow));
        setDefinition(result->dst, result);
        result = Tuple::MakeUnary(0x514, type, dst, result->dst, Tuple::InsertBefore, where);
    }
    if (kindMask(dst->kind) && definition(symOf(dst)))
        setDefinition(symOf(dst), result);
    return result;
}
