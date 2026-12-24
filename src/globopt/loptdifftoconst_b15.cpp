// build: ltcg
// The difference of two operands as a value that is constant in the loop, if there is one.
#include "accessors.h"
struct tagBV;
struct tagSYM;
class Tuple;

enum tagMEMPOOL { MEMPOOL_HEAP };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    int field_0;
    Tuple *next;                  // 0x04
    unsigned long opcode;         // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e[2];
    TupleType type;               // 0x10
    int field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    int field_20;
    tagSYM *sym;                  // 0x24
    __int64 value;                // 0x28
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b);
    static Tuple *ReplaceDst(Tuple *t, Tuple *dst, Tuple *by);
    static __int64 FixIval(__int64 value, TupleType type);
};

struct tagSYM {
    char field_0[0x1c];
    void *defs;                   // 0x1c
    unsigned long key;            // 0x20
    char field_24[0x16];
    unsigned short flags;         // 0x3a: 6 marks a value of the loop's preheader
};

struct ThreadState {
    char field_d0[0xdd94 - 0xd0];
    tagBV *regionConstants;       // 0xdd94
    char field_dd98[0xde28 - 0xdd98];
    tagBV *preheaderSyms;         // 0xde28
    char field_de2c[0xde54 - 0xde2c];
    Tuple *preheaderEnd;          // 0xde54: new code goes in front of this instruction
};
extern __declspec(thread) ThreadState tls_d0;

Tuple *LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op);
unsigned char LoptIsRegionConstant(Tuple *t);
unsigned char LoptIsTreeRegionConstant(Tuple *t);
unsigned long MapOpcode(unsigned long op);
tagSYM *HshLookUp(unsigned long op, TupleType type, Tuple *a, Tuple *b);
void SymFree(tagSYM *sym);
void SduMoveTreeBefore(Tuple *where, Tuple *t);
void SbvSetBit(tagBV *bv, unsigned long bit);
void GoptRehashLexicalRange(Tuple *first, Tuple *last, unsigned char c, unsigned char d);

// The assertion after the read keeps the byte in a register for the test that follows.
static __forceinline unsigned char Read_kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Whether the leaf is a symbol or a register.
static __forceinline int HasSym(Tuple *t)
{
    int kinds = 1 << t->kind & 6;
    if (!kinds)
        return 0;
    return kinds;
}

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_d0;
    __assume(state != 0);
    return state;
}

// The symbol of a leaf that is one.
static __forceinline tagSYM *SymOf(Tuple *t)
{
    __assume(1 << t->kind & 6);
    return t->sym;
}

static __forceinline void MarkRegionConstant(tagSYM *sym)
{
    sym->flags |= 6;
    unsigned long key = sym->key;
    SbvSetBit(State()->regionConstants, key);
    SbvSetBit(State()->preheaderSyms, key);
}

static __forceinline __int64 NegatedValue(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return -value;
}

static __forceinline __int64 NegatedRight(Tuple *t, Tuple *&left)
{
    left = t->src;
    return NegatedValue(left->next);
}

// a - c becomes a + -c. Returns the operation that is left.
static __forceinline unsigned long NegateConstant(Tuple *diff)
{
    if (Read_kind(diff->src->next) != 7)
        return 0x52d;
    diff->opcode = MapOpcode(0x52c);
    Tuple *left;
    __int64 value = Tuple::FixIval(NegatedRight(diff, left), diff->type);
    left->next->value = value;
    return 0x52c;
}

// @ 0x10159e10 forced 0,1,18,16,9,20,10,11,12,13,25,26,27,28,29,30,31,33,2,3,14,21,19~,4,5,6,7,8,22,34,35,24,17,32,15,36/23; conv ?GoptRehashLexicalRange@@YIXPAVTuple@@0EE@Z dead=2,3; counts entry=1000 bi@109.0=0:0:0 bi@137.0=0:0:0 bi@141.0=0:0:0 fill; speed off; frame align pad; reg _oldDst$1 ecx
Tuple *LoptDiffToConst(Tuple *a, Tuple *b, unsigned char aIsConst, unsigned char bIsConst)
{
    Tuple *diff = LoptCalcBinary(a, b, 0x52d);
    unsigned long opcode = diff->opcode;
    if (opcode == 0x510) {
        Tuple *src = diff->src;
        if (LoptIsRegionConstant(src))
            return src;
    } else {
        unsigned long op = 0x52c;
        if ((opcode == 0x52d || opcode == op) &&
            (aIsConst || LoptIsRegionConstant(diff->src)) &&
            (bIsConst || LoptIsRegionConstant(diff->src->next))) {
            if (opcode == 0x52d)
                op = NegateConstant(diff);
            if ((aIsConst || bIsConst) && HshLookUp(op, diff->type, diff->src, diff->src->next))
                return 0;
            Tuple *copy = Tuple::Copy(diff, MEMPOOL_HEAP);
            Tuple *left = copy->src;
            Tuple *right = left->next;
            Tuple *oldDst = copy->dst;
            tagSYM *old = oldDst->sym;
            Tuple *dst = Tuple::MakeHshSym(op, copy->type, left, right);
            SymFree(old);
            dst = Tuple::ReplaceDst(copy, copy->dst, dst);
            SduMoveTreeBefore(State()->preheaderEnd, copy);
            MarkRegionConstant(dst->sym);
            return dst;
        }
    }
    for (Tuple *leaf = diff->src; leaf; leaf = leaf->next) {
        if (!LoptIsTreeRegionConstant(leaf))
            return 0;
    }
    Tuple *tree = Tuple::Copy(diff, MEMPOOL_HEAP);
    Tuple *where = State()->preheaderEnd;
    Tuple *before = where->prev;
    SduMoveTreeBefore(where, tree);
    Tuple *t = before->next;
    GoptRehashLexicalRange(t, tree, 0, 0);
    Tuple *result = tree->dst;
    for (; t != tree->next; t = t->next) {
        for (Tuple *def = t->dst; def; def = def->next) {
            if (!HasSym(def) || !def->sym->defs)
                return tree->src;
            MarkRegionConstant(SymOf(def));
        }
    }
    return result;
}
