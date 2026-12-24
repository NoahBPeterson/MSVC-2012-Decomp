// build: ltcg
// Moves a length-changing convert below the operation it converts.
enum tagMEMPOOL { Pool0, MEMPOOL_ONE, POOL_TWO };

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(unsigned base, unsigned size)
    {
        // The field first and the assertion after it: c2 then widens the size in the register of the result.
        unsigned field = (base & 0x1f) << 12;
        __assume(size <= 8);
        bits = (size & 0xfff) | field;
    }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple;

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;               // +0x0c
    char field_10[8];
    Tuple *definition;          // +0x18
    char field_1c[0xc];
    long offset;                // +0x28
};

class Tuple {
public:
    void *vtable;               // +0x00
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d
    unsigned char field_e;      // +0x0e
    unsigned char condition;    // +0x0f
    TupleType type;             // +0x10
    int field_14;               // +0x14
    int field_18;               // +0x18
    int field_1c;               // +0x1c
    unsigned short line;        // +0x20
    unsigned short field_22;    // +0x22
    union {
        tagSYM *sym;            // +0x24 of a leaf
        unsigned char field_24; // +0x24 of an instruction
    };
    int field_28;               // +0x28
    int field_2c;               // +0x2c
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34
    int field_38;               // +0x38

    static void DetachInstrMemRefRegs(Tuple *t);
};

Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
void OptChangeDstType(Tuple *t, TupleType type);

enum {
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OP_CONDSET = 0x552,
};

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)

// The compiler's thread-local state, from offset 0x40 on, where this file's link puts it.
struct ThreadState {
    char field_40[0xf6ec - 0x40];
    int treeChanged;            // 0xf6ec
    char field_f6f0[0x1073c - 0xf6f0];
    int field_1073c;            // 0x1073c
};
extern __declspec(thread) ThreadState tls_40;
#define TREE_CHANGED (tls_40.treeChanged)


__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return ((a.bits ^ b.bits) & 0x1ffff) == 0;
}

// @ 0x10170d30 forced 0,37,1,2,3,4,5,6,7,18,19,20,21,22,23,24,27,28,29,31,32,33,34,35,36,8,9,10,15,16,17,11,12,13,14,25,26,30~; frame align pad; prio _next$1 last; reg _c$1 esi; reg s526 eax
Tuple *__fastcall OptPushLengthConvert(Tuple *t, Tuple *parent, int force)
{
    if (t->opcode != OPCONVERT)
        return t;
    TupleType srcType = t->src->type;
    TupleType type = t->type;
    unsigned short srcSize = srcType.bits & 0xfff;
    unsigned short dstSize = type.bits & 0xfff;
    if (dstSize <= srcSize)
        return t;
    unsigned srcBase = srcType.BaseType();
    if (!((1 << srcBase) & 0x1e))
        return t;
    unsigned dstBase = type.BaseType();
    if (!((1 << dstBase) & 0x1e) || dstSize > 8)
        return t;
    TupleType newType(srcBase, dstSize);
    switch (t->src->opcode) {
    case OPNEG:
    case OPADD:
    case OPADD + 1:
    case OPMUL:
        if (!force)
            return t;
        if (srcBase != 1)
            return t;
        if (dstBase != srcBase)
            return t;
        if (srcSize != 4)
            return t;
        if (t->src->field_38 & 1)
            return t;
        break;
    case OPAND:
    case OPOR:
    case OPXOR:
        break;
    case OPSHR:
        if (srcBase == 1 && dstBase == 2)
            return t;
        break;
    case OP_CONDSET: {
        Tuple *a = t->src->src->next;
        if (a->kind != 7 || a->next->kind != 7)
            return t;
        break;
    }
    default:
        return t;
    }
    if (dstSize == 2)
        return t;
    t = OptLiftSrc(t, parent);
    Tuple *dst = t->dst;
    t->type = newType;
    OptChangeDstType(dst, newType);
    Tuple *instr = t;
    if (!TupleType::EquivType(newType, type)) {
        t = OptInsertConvert(instr, parent, type);
        if (!IS_LEAF(t)) {
            Tuple::DetachInstrMemRefRegs(t);
            t->field_24 = 2;
        }
    }
    Tuple *next;
    for (Tuple *s = instr->src; s; s = next) {
        next = s->next;
        if (instr->opcode == OP_CONDSET && s == instr->src)
            continue;
        Tuple *c = OptInsertConvert(s, instr, newType);
        if (!IS_LEAF(c)) {
            Tuple::DetachInstrMemRefRegs(c);
            c->field_24 = 2;
        }
    }
    TREE_CHANGED = 1;
    return t;
}
