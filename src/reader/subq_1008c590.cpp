// RdrOpEq (reader.obj): a op= b: evaluate the lvalue once, then assign (lhs op rhs) to it.
struct tagSYM;
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
};
enum tagMEMPOOL { POOL_0 };
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    tagSYM *sym;
    union {
        __int64 value;
        struct { int low; int high; };
    };
    Tuple *src;
    Tuple *dst;

    static Tuple *CopyList(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *list;
    Tuple *tail;
    unsigned short flags;
    Tuple *pending;             // the scale of a pointer's index hangs here
};
struct tagNODE {
    int field_0;
    TupleType type;
    int field_8;
    unsigned short field_c;
    unsigned long size;         // +0x10
    char field_14[0x1c];
    unsigned char align;        // +0x30
};
enum { ENTRY_SHARED_LIST = 4, ENTRY_ASSIGNED = 0x40, ENTRY_SCALED = 0x100 };

extern TupleType g_103ea4cc, g_103ea4bc;
extern __declspec(thread) unsigned long tls_108c4;      // size of the block type at hand

Tuple *RdrRegenTupVal(tagTUPSTACK *);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
void RdrAssign(tagTUPSTACK **, tagNODE *);

// Swaps the two entries on the top of the stack.
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    top->next = (*stack)->next;
    (*stack)->next = top;
}
static __forceinline Tuple *DstOf(Tuple *t) { __assume(t != 0); return t->dst; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline void AppendList(tagTUPSTACK *entry, Tuple *list)
{
    Tuple::InsertListAfter(entry->tail, list, 0);
    entry->tail = list;
}

// Written with a local: c2 keeps the `and` of the original then, instead of a `test`.
static __forceinline unsigned char Kind(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = 1 << Kind(t) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1008c590 forced 0,3,16,18,4/1,2,5,6,7,8,9,10,11,12,13,14,15,17; cse L25#2 off
void RdrOpEq(tagTUPSTACK **stack, unsigned long op, tagNODE *node)
{
    tagTUPSTACK *value = *stack;
    *stack = value->next;
    RdrTupStackPush(stack, RdrRegenTupVal(*stack));
    if ((*stack)->next->flags & ENTRY_SHARED_LIST) {
        (*stack)->flags = (*stack)->next->flags;
        if ((*stack)->next->pending)
            (*stack)->pending = Tuple::CopyList((*stack)->next->pending);
    }
    SwapTop(stack);
    value->next = *stack;
    *stack = value;
    SwapTop(stack);

    if (node->type.BaseType() == 2 && (*stack)->flags & ENTRY_SCALED) {
        if (op == 0x52c || op == 0x52d) {
            (*stack)->flags &= ~ENTRY_SHARED_LIST;
            if ((*stack)->next->next)
                (*stack)->next->next->flags &= ~ENTRY_SHARED_LIST;
            int shift = (*stack)->pending->next->low;
            SwapTop(stack);
            Tuple *tail = (*stack)->tail;
            if (Kind(tail) == 7) {
                tail->value <<= shift;
            } else if (IsLeaf(tail)) {
                tail = Tuple::Copy(tail, POOL_0);
                (*stack)->tail = Tuple::MakeTmpBinary(0x530, node->type, tail, Tuple::MakeIntConst(g_103ea4bc, shift), Tuple::InsertBefore, (*stack)->tail);
                Tuple::Free(NextOf((*stack)->tail));
                (*stack)->tail->next = 0;
            } else {
                (*stack)->tail = Tuple::MakeTmpBinary(0x530, node->type, DstOf((*stack)->tail), Tuple::MakeIntConst(g_103ea4bc, shift), Tuple::InsertListAfter, tail);
            }
            SwapTop(stack);
        } else {
            (*stack)->flags &= ~ENTRY_SCALED;
        }
    }
    RdrExtract(*stack, node->type, node->size, node->field_c, node->align);
    if ((node->type.bits & 0xffffff00) == 0x8000)
        tls_108c4 = node->size;
    Tuple *address = RdrTopStackDst(*stack, 0, g_103ea4cc);
    SwapTop(stack);
    Tuple *operand = RdrTopStackDst(*stack, 0, g_103ea4cc);
    AppendList((*stack)->next, address);
    AppendList(*stack, operand);
    RdrBinaryOp(stack, op, 0);
    RdrAssign(stack, node);
    (*stack)->flags |= ENTRY_ASSIGNED;
}
