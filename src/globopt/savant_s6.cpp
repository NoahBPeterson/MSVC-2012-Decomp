// build: /O2
// Insert assertions while walking the blocks of a function. A memory operand can
// establish a non-null address only if no destination interferes with that address.
#include <string.h>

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
    TupleType(const TupleType &other) : bits(other.bits) {}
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

extern __declspec(thread) Tuple *tls_7ac;
extern __declspec(thread) Tuple *tls_7fc;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern void *g_1002bad0;
extern void *g_1002baa8;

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

static __forceinline Tuple *AddressLeaf(Tuple *operand)
{
    Tuple *address = ((Instruction *)operand)->src;
    if (address->kind != 2)
        return 0;
    tagSYM *sym = address->sym;
    if (sym->base->symbol)
        return address;

    // A temporary address may stand for a named base plus a constant.
    Expression *expr = sym->expression;
    if (!expr || expr->opcode != 0x52c)
        return 0;
    address = expr->src;
    if (address->kind != 2 || !address->sym->base->symbol || address->next->kind != 7)
        return 0;
    return address;
}

static __forceinline void InsertNonNull(tagFUNC *func, Tuple *t, Tuple *address)
{
    tls_dcbc = t->line;
    if (t->line)
        tls_dcb0 = func->baseLine + t->line;

    Tuple *zero = Tuple::MakeIntConst(address->type, 0);
    TupleType type = address->type;
    tagSYM *assertion = HshEnterAssertion(0x540, type, address, zero);
    Tuple *leaf = TakeTuple<Tuple>(tls_7ac);
    leaf->kind = 2;
    leaf->vtable = &g_1002bad0;
    leaf->opcode = MapOpcode(0x4fc);
    leaf->type = type;
    leaf->sym = assertion;
    HshUpdateKillLists(assertion);

    Instruction *op = TakeTuple<Instruction>(tls_7fc);
    op->kind = 0xc;
    op->vtable = &g_1002baa8;
    op->flags |= 1;
    op->opcode = MapOpcode(0x540);
    op->type = type;
    op->dst = Tuple::UseLeaf(leaf);
    op->src = Tuple::UseLeaf(address);
    op->src->next = Tuple::UseLeaf(zero);
    Tuple::AppendSrcInstrMemRefRegs(op);
    Tuple::InsertAfter(t, op);
    op->line = (unsigned short)tls_dcbc;
    op->useKind = 2;
}

// @ 0x100c0280 open 87% layout: register lifetimes across the two operand lists and the recycled-tuple branches differ
void GdfInsertAssertions(tagFUNC *func)
{
    tagBLOCK *block = 0;
    for (Tuple *t = func->blocks[0]->first; t; t = t->next) {
        if (t->kind == 0x19)
            block = t->block;
        if (t->opcode == 0x53d || t->opcode == 0x58d) {
            GdfInsertAssertion(func, t, block);
        } else if (t->flags & 1) {
            Instruction *instr = (Instruction *)t;
            Tuple *operand = instr->src;
            unsigned pass = 0;
            for (;;) {
                if (operand) {
                    if (operand->kind == 6) {
                        Tuple *address = AddressLeaf(operand);
                        if (address) {
                            Tuple *dst;
                            for (dst = instr->dst; dst; dst = dst->next)
                                if (ItfPartialInterf(address, dst))
                                    break;
                            if (!dst)
                                InsertNonNull(func, t, address);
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
