// build: ltcg
// Copies a block with the memcpy intrinsic: aligns both addresses, adds the size, and puts the call on the stack.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
};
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
    union { tagSYM *sym; unsigned char size; };
    union {
        unsigned __int64 value;
        struct { tagSYM *reg; tagSYM *indirect; };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *list;
    Tuple *tail;
    unsigned short flags;
    Tuple *pending;
    tagTUPSTACK *prelist;
    tagTUPSTACK *postlist;
};
extern TupleType g_103ea4cc, g_103ea4bc;
// Swaps the two entries on the top of the stack.
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    top->next = (*stack)->next;
    (*stack)->next = top;
}
struct tagNODE {
    int field_0;
    TupleType type;
    int field_8;
    unsigned short field_c;
    char field_e[0x22];
    unsigned char align;
};
struct tagFUNC;
// The real body (0x100bd910): it keeps its second argument in edx, and the caller below goes on using it.
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
// Invented: a second caller, so that the link does not fold the constant 0 into InsertListAfter.
void SpliceWithTail(Tuple *where, Tuple *list, Tuple *tail) { Tuple::InsertListAfter(where, list, tail); }
Tuple *RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *RdrRegenTupVal(tagTUPSTACK *);
void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
void RdrHoistTupStack(tagTUPSTACK *);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
Tuple *MscProcessIntrinsic(tagFUNC *, Tuple *);
// The alignment that a power-of-two code stands for.
static __forceinline int Alignment(unsigned char code) { return (int)(1i64 << (unsigned char)(code - 1)); }
static __forceinline void Append(tagTUPSTACK **stack, TupleType type, Tuple *value)
{
    (*stack)->tail = Tuple::MakeTmpUnary(0x50d, type, value, Tuple::InsertListAfter, (*stack)->tail);
}
// @ 0x10177970 forced frame align pad; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
void RdrMemcpy(tagTUPSTACK **stack, tagNODE *node)
{
    unsigned char align, sign;
    RdrUnextract(*stack, &align, &sign);
    int bytes = Alignment(align);
    Tuple *from = RdrTopStackDst(*stack, 0, g_103ea4cc);
    Tuple *t = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, Tuple::MakeIntConst(g_103ea4bc, bytes), Tuple::InsertListAfter, (*stack)->tail);
    Tuple *fromAlign = t->dst;
    (*stack)->tail = t;
    SwapTop(stack);
    Tuple *copy = RdrRegenTupVal(*stack);
    Tuple *to = RdrTopStackDst(*stack, 0, g_103ea4cc);
    bytes = Alignment(node->align);
    t = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, Tuple::MakeIntConst(g_103ea4bc, bytes), Tuple::InsertListAfter, (*stack)->tail);
    Tuple *toAlign = t->dst;
    (*stack)->tail = t;
    RdrTopStackMerge(stack, 0, 0, 1);
    Tuple *size = Tuple::MakeIntConst(g_103ea4bc, tlsContext.tls_108c4);
    size = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, size, Tuple::InsertListAfter, (*stack)->tail);
    (*stack)->tail = size;
    (*stack)->tail = Tuple::MakeTmpUnary(0x50d, from->type, from, Tuple::InsertListAfter, (*stack)->tail);
    Tuple *source = (*stack)->tail->dst;
    (*stack)->tail = Tuple::MakeTmpUnary(0x50d, to->type, to, Tuple::InsertListAfter, (*stack)->tail);
    Tuple *call = Tuple::MakeIntrinsic(0, ((TupleType &)tlsContext.pointerType), 0, (*stack)->tail->dst, source, size->dst, 0, 0xac, Tuple::InsertListAfter, (*stack)->tail);
    Tuple::AppendSrc(call, toAlign);
    Tuple::AppendSrc(call, fromAlign);
    (*stack)->tail = MscProcessIntrinsic(tlsContext.tls_dcd0, call);
    RdrHoistTupStack(*stack);
    Tuple *last = (*stack)->tail;
    Tuple::InsertListAfter(last, copy, 0);
    (*stack)->tail = Tuple::GetListTail(copy);
    RdrExtract(*stack, node->type, tlsContext.tls_108c4, node->field_c, node->align);
    (*stack)->flags |= 0x20;
}
