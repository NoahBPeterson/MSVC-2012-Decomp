// build: /O2
// Insert assertions while walking the blocks of a function. A memory operand can
// establish a non-null address only if no destination interferes with that address.
#include <string.h>
#include "context.h"

class Tuple;
struct tagBLOCK { char pad[0x1c]; Tuple *first; };
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
    char field_c[0x3c];
    int baseLine;
};
struct Expression {
    int field_0;
    unsigned opcode;
    int field_8;
    Tuple *src;
};
struct tagSYM {
    int field_0;
    void *symbol;
    int field_8;
    tagSYM *base;
    char field_10[0xc];
    Expression *expression;
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    char field_14[0xc];
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;
        struct { unsigned char field_24, useKind; };
    };
    tagBLOCK *block;

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UseLeaf(Tuple *t);
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};
struct Instruction : Tuple {
    int field_2c;
    Tuple *src;
    Tuple *dst;
    char field_38[8];
};

// The tables of virtual functions of other tuples, by their addresses: C++ has no name for one.
extern void *g_1002bad0, *g_1002baa8;
#pragma comment(linker, "/alternatename:?g_1002bad0@@3PAXA=??_7SymTuple@@6B@")
#pragma comment(linker, "/alternatename:?g_1002baa8@@3PAXA=??_7OpTuple@@6B@")

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

char *getmem(unsigned pool, unsigned size);
int ItfPartialInterf(Tuple *a, Tuple *b);
unsigned long MapOpcode(unsigned long opcode);
tagSYM *HshEnterAssertion(unsigned long op, TupleType type, Tuple *left, Tuple *right);
void HshUpdateKillLists(tagSYM *sym);
void GdfInsertAssertion(tagFUNC *func, Tuple *t, tagBLOCK *block);

template<class T>
static __forceinline T *TakeTuple(Tuple *&head)
{
    Tuple *item = head;
    if (item) {
        head = item->next;
        memset(item, 0, sizeof(T));
    } else {
        item = (Tuple *)getmem(0, sizeof(T));
    }
    item->field_e |= 1;
    return (T *)item;
}

static __forceinline Expression *ExpressionOf(tagSYM *sym)
{
    Expression *expression = sym->expression;
    __assume(sym != 0);
    return expression;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The leaf that names what the operand's address is, when its base has a symbol.
static __forceinline bool AddressLeaf(Tuple *operand, Tuple *&address)
{
    address = ((Instruction *)operand)->src;
    if (address->kind != 2)
        return false;
    tagSYM *sym = address->sym;
    if (sym->base->symbol)
        return true;

    // A temporary address may stand for a named base plus a constant.
    if (!ExpressionOf(sym) || ExpressionOf(sym)->opcode != 0x52c)
        return false;
    address = sym->expression->src;
    return address->kind == 2 && address->sym->base->symbol && KindOf(address->next) == 7;
}

typedef void InsertFunction(Tuple *where, Tuple *t);

static __forceinline void InsertNonNull(tagFUNC *func, Tuple *t, Tuple *address, InsertFunction *insert)
{
    tlsContext.line = t->line;
    if (t->line)
        tlsContext.sourceLine = func->baseLine + t->line;

    Tuple *zero = Tuple::MakeIntConst(address->type, 0);
    TupleType type = address->type;
    tagSYM *assertion = HshEnterAssertion(0x540, type, address, zero);
    Tuple *leaf = TakeTuple<Tuple>(tlsContext.freeTuples[0x2c]);
    leaf->kind = 2;
    leaf->vtable = &g_1002bad0;
    leaf->opcode = MapOpcode(0x4fc);
    leaf->type = type;
    leaf->sym = assertion;
    HshUpdateKillLists(assertion);

    Instruction *op = TakeTuple<Instruction>(tlsContext.freeTuples[0x40]);
    op->kind = 0xc;
    op->vtable = &g_1002baa8;
    _ReadWriteBarrier();         // the original's scheduler leaves the flag behind the stores above
    op->flags |= 1;
    op->opcode = MapOpcode(0x540);
    op->type = type;
    op->dst = Tuple::UseLeaf(leaf);
    op->src = Tuple::UseLeaf(address);
    op->src->next = Tuple::UseLeaf(zero);
    Tuple::AppendSrcInstrMemRefRegs(op);
    if (insert)
        insert(t, op);
    op->line = (unsigned short)tlsContext.line;
    op->useKind = 2;
}

// @ 0x100c0280 forced 0,1,3,4,6,7,8,35,36,9,34,37,38,39,2,10,11,12,13,14,15,16,17,18,19,20,22,23,24,26,27,28,30,31,32,33,5,25,29,21; lines docs/forced/100c0280.txt
void GdfInsertAssertions(tagFUNC *func)
{
    tagBLOCK *block = 0;
    for (Tuple *t = func->blocks[0]->first; t; t = t->next) {
        if (t->kind == 0x19)
            block = t->block;
        unsigned opcode = t->opcode;
        if (opcode == 0x53d || opcode == 0x58d)
            GdfInsertAssertion(func, t, block);
        if (t->flags & 1) {
            Instruction *instr = (Instruction *)t;
            Tuple *operand = instr->src;
            unsigned pass = 0;
            for (;;) {
                if (operand) {
                    if (operand->kind == 6) {
                        Tuple *address;
                        if (AddressLeaf(operand, address)) {
                            Tuple *dst;
                            for (dst = instr->dst; dst; dst = dst->next)
                                if (ItfPartialInterf(address, dst))
                                    break;
                            if (!dst)
                                InsertNonNull(func, t, address, &Tuple::InsertAfter);
                        }
                    }
                    operand = operand->next;
                } else {
                    unsigned old = pass;
                    pass++;
                    if (old)
                        break;
                    operand = instr->dst;
                    if (!operand)
                        break;
                }
            }
        }
    }
}
