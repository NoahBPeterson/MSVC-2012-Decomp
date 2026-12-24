// Makes a memory-reference leaf address the bytes [offset, offset + size) of what it addressed.
enum TyBaseType {};
enum TyFEAlign {};
struct tagSYM;

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    unsigned operandFlags;         // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union {
        tagSYM *sym;               // 0x24, of an operand
        unsigned char tree;        // 0x24, of an instruction: 2 while it is part of an expression tree
    };
    unsigned pas;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    unsigned char align;           // 0x3c

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *UseLeaf(Tuple *t);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
};

struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                    // 0x18
};

unsigned ItfNewPAS(unsigned pas, long offset, unsigned size);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
Tuple *OptCleanupHelper(Tuple *t, Tuple *parent, int);
extern __declspec(thread) int tls_f6f8;   // the optimisation phase

enum { OPASSIGN = 0x510, OPADD = 0x52c };

// The kind as one bit of a mask, by value.
static __forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned bit = (1 << t->kind) & kinds;
    __assume(bit <= kinds);
    return bit;
}

static __forceinline bool isLeaf(Tuple *t)
{
    return KindIn(t, 0xffe) != 0;
}

// These are read from memory at every use.
static __forceinline tagSYM *SymOf(Tuple *t)
{
    return *(tagSYM *volatile *)&t->sym;
}

static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    return *(Tuple *volatile *)&sym->def;
}

static __forceinline unsigned char TreeState(Tuple *t)
{
    unsigned char state = *(volatile unsigned char *)&t->tree;
    __assume(state <= 2);
    return state;
}

// Whether the symbol of an operand is defined by an instruction of an expression tree.
static __forceinline bool isDefinedInTree(Tuple *t)
{
    tagSYM *sym = SymOf(t);
    return DefinitionOf(sym) && TreeState(DefinitionOf(sym)) == 2;
}

// The number of the highest set bit.
static __forceinline int Log2(unsigned n)
{
    int log = 0;
    while ((n >>= 1) != 0)
        log++;
    return log;
}

static __forceinline void FinishTree(Tuple *t)
{
    if (!isLeaf(t)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->tree = 2;
    }
}

// @ 0x10171010 forced 0,1,2,3,12,13,14,15,16,17,18,19,21,23,20,4,5,9,10,11,22/6,7,8; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; reg t558 ecx; reg t559 ecx
void OptModifyAddr(Tuple *leaf, int size, long offset)
{
    switch (leaf->kind) {
    case 2:
        leaf->sym = SymMakeEquiv(leaf->sym, TupleType(leaf->type.BaseType(), size, (TyFEAlign)0), size, offset);
        break;
    case 6: {
        Tuple *address;
        Tuple *source = leaf->src;
        TupleType type = source->type;
        if (KindIn(source, 6) && isDefinedInTree(source)) {
            // The symbol is read twice before either definition, as in the original.
            tagSYM *sym = SymOf(source);
            tagSYM *again = SymOf(source);
            Tuple *definition = DefinitionOf(sym);
            type = DefinitionOf(again)->type;
            Tuple *tree;
            if (definition->opcode == OPASSIGN) {
                Tuple *value = definition->src;
                Tuple::UnlinkSrc(definition, value);
                Tuple *sum = Tuple::MakeTmpBinary(OPADD, type, value, Tuple::MakeIntConst(type, offset), 0, 0);
                FinishTree(sum);
                Tuple::AppendSrc(definition, sum);
                tree = definition;
            } else {
                tree = Tuple::MakeTmpBinary(OPADD, type, leaf->src->sym->def, Tuple::MakeIntConst(type, offset), 0, 0);
                FinishTree(tree);
            }
            int phase = tls_f6f8;
            tls_f6f8 = 3;
            address = OptCleanupHelper(tree, 0, 1);
            tls_f6f8 = phase;
        } else {
            address = Tuple::MakeTmpBinary(OPADD, type, leaf->src, Tuple::MakeIntConst(type, offset), 0, 0);
            FinishTree(address);
        }
        if (!isLeaf(address))
            address = Tuple::UseLeaf(address->dst);
        leaf->pas = ItfNewPAS(leaf->pas, offset, size);
        address->operandFlags |= 0x80;
        leaf->src = address;
        unsigned bits = (unsigned)((__int64)1 << (unsigned char)(leaf->align - 1)) | offset;
        leaf->align = (unsigned char)(Log2(bits & ~(bits - 1)) + 1);
        break;
    }
    }
    Tuple::ChangeLeafType(leaf, TupleType(leaf->type.BaseType(), size, (TyFEAlign)0));
}
