// VECT_CgMdGenErrorTerm from vect_cg_md.obj: one Newton-Raphson step behind an approximate reciprocal (rcpps) or
// reciprocal square root (rsqrtps). The operand x of the approximation y is copied to a variable first, and its
// result is copied from another, so that both can be read again:
//   1/x:       y = (y + y) - y * y * x
//   1/sqrt(x): y = y * (x * y * y - 3) * -0.5
struct s_realt;

class TupleType {
public:
    unsigned bits;
    unsigned Size() const { return bits & 0xfff; }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

struct tagSYMOWNER {
    char field_0[0x10];
    void *nextEquiv;                                // +0x10
};

struct tagSYM {
    char field_0[0xc];
    tagSYMOWNER *owner;                             // +0xc
    char field_10[8];
    Tuple *def;                                     // +0x18
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // +0x10
    char field_14[0x10];
    tagSYM *sym;                                    // +0x24
    char field_28[8];
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    char field_38[0x10];
    unsigned short intrinsic;                       // +0x48

    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *__fastcall MakeIntrinsic(unsigned short intrinsic, TupleType type, Tuple *dst, Tuple *a, Tuple *b,
        InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b,
        InsertFn insert, Tuple *where);
};

enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

extern const TupleType g_103fa874;                  // the scalar float type
extern s_realt Flthree, Flnegzeropointfive;
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

// Not zero for a temporary or a register. The mask is kept in a variable, which is what keeps the original's `and`.
static __forceinline int IsRegOrTmp(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Reads with an assertion, as in accessors.h: the original loads the symbol again for every use.
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }

// The two forms every new instruction here takes. Written as inline functions they give the original's registers;
// the same calls written out in place do not.
static __forceinline Tuple *Copy(TupleType type, Tuple *src, Tuple *where)
{
    return Tuple::MakeTmpUnary(0x50d, type, src, Tuple::InsertBefore, where);
}

static __forceinline Tuple *Intrinsic(unsigned short number, TupleType type, Tuple *a, Tuple *b, Tuple *where)
{
    return Tuple::MakeTmpIntrinsic(number, type, a, b, Tuple::InsertBefore, where);
}

// @ 0x102548b0 forced conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align pad
void __fastcall VECT_CgMdGenErrorTerm(Tuple *t, Tuple *where, ISA_AVAILABILITY isa)
{
    TupleType type = t->type;
    int width = type.Size() * 8;

    Tuple *x = Tuple::MakeTmpVar(type);
    Tuple *y = Tuple::MakeTmpVar(type);
    Tuple *load = t->src->sym->def;
    Tuple *operand = Tuple::UnlinkSrc(load, load->src);
    Tuple::MakeUnary(0x510, type, x, operand, Tuple::InsertBefore, load);
    Tuple::AppendSrc(load, x);
    Tuple *result = Tuple::UnlinkDst(t, t->dst);
    Tuple *copy = Tuple::MakeUnary(0x510, type, result, y, Tuple::InsertAfter, t);
    Tuple::AppendDst(t, y);
    if (IsRegOrTmp(copy->dst) && SymOf(copy->dst)->def) {
        if (!SymOf(copy->dst)->owner->nextEquiv)
            SymOf(copy->dst)->def = copy;
        else
            SymSetSyDef(SymOf(copy->dst), copy);
    }

    unsigned short mul = vectorOpcodeTable.match(0x52e, g_103fa874, width, isa);
    unsigned short add = vectorOpcodeTable.match(0x52c, g_103fa874, width, isa);
    unsigned short sub = vectorOpcodeTable.match(0x52d, g_103fa874, width, isa);
    unsigned short splat = vectorOpcodeTable.match(0x56b, g_103fa874, width, isa);

    switch (t->intrinsic) {
    case 0x1c1:                                     // the reciprocal, 128 and 256 bits
    case 0x81b: {
        Tuple *a1 = Copy(type, y, where);
        Tuple *b1 = Copy(type, y, where);
        Tuple *twice = Intrinsic(add, type, a1->dst, b1->dst, where);
        Tuple *a2 = Copy(type, y, where);
        Tuple *b2 = Copy(type, y, where);
        Tuple *square = Intrinsic(mul, type, a2->dst, b2->dst, where);
        Tuple *a3 = Copy(type, square->dst, where);
        Tuple *b3 = Copy(type, x, where);
        Tuple *product = Intrinsic(mul, type, a3->dst, b3->dst, where);
        Tuple *p = Copy(type, twice->dst, where);
        Tuple *q = Copy(type, product->dst, where);
        Tuple::MakeIntrinsic(sub, type, y, p->dst, q->dst, Tuple::InsertBefore, where);
        break;
    }
    case 0x1c3:                                     // the reciprocal square root
    case 0x81d: {
        Tuple *a4 = Copy(type, x, where);
        Tuple *b4 = Copy(type, y, where);
        Tuple *product = Intrinsic(mul, type, a4->dst, b4->dst, where);
        Tuple *a5 = Copy(type, product->dst, where);
        Tuple *b5 = Copy(type, y, where);
        Tuple *square = Intrinsic(mul, type, a5->dst, b5->dst, where);
        Tuple *threeConst = Tuple::MakeFloatConst(g_103fa874, &Flthree);
        Tuple *threeCopy = Copy(g_103fa874, threeConst, where);
        Tuple *three = Tuple::MakeTmpIntrinsic(splat, type, threeCopy->dst, Tuple::InsertBefore, where);
        Tuple *a6 = Copy(type, square->dst, where);
        Tuple *b6 = Copy(type, three->dst, where);
        Tuple *difference = Intrinsic(sub, type, a6->dst, b6->dst, where);
        Tuple *a7 = Copy(type, y, where);
        Tuple *b7 = Copy(type, difference->dst, where);
        Tuple *scaled = Intrinsic(mul, type, a7->dst, b7->dst, where);
        Tuple *halfConst = Tuple::MakeFloatConst(g_103fa874, &Flnegzeropointfive);
        Tuple *halfCopy = Copy(g_103fa874, halfConst, where);
        Tuple *half = Tuple::MakeTmpIntrinsic(splat, type, halfCopy->dst, Tuple::InsertBefore, where);
        Tuple *p = Copy(type, scaled->dst, where);
        Tuple *q = Copy(type, half->dst, where);
        Tuple::MakeIntrinsic(mul, type, y, p->dst, q->dst, Tuple::InsertBefore, where);
        break;
    }
    default:
        __assume(0);
    }
}
