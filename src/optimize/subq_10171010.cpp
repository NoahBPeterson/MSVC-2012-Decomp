// Makes a memory-reference leaf address the bytes [offset, offset + size) of what it addressed.
#include "tuple.h"
#include "context.h"
enum TyBaseType {};
enum TyFEAlign {};
struct tagSYM;



struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                    // 0x18
};

unsigned ItfNewPAS(unsigned pas, long offset, unsigned size);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
Tuple *OptCleanupHelper(Tuple *t, Tuple *parent, int);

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

// @ 0x10171010 forced 0,1,2,3,12,13,14,15,16,17,18,19,21,23,20,4,5,9,10,11,22/6,7,8; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; reg t563 ecx; reg t564 ecx
void OptModifyAddr(Tuple *leaf, int size, long offset)
{
    switch (leaf->kind) {
    case 2:
        leaf->sym = SymMakeEquiv(leaf->sym, TupleType((TyBaseType)leaf->type.BaseType(), size, (TyFEAlign)0), size, offset);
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
            int phase = tlsContext.round;
            tlsContext.round = 3;
            address = OptCleanupHelper(tree, 0, 1);
            tlsContext.round = phase;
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
    Tuple::ChangeLeafType(leaf, TupleType((TyBaseType)leaf->type.BaseType(), size, (TyFEAlign)0));
}
