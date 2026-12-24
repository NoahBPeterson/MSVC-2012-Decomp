// build: ltcg
// RdrBitAssign: assignment to a bit-field: reads the word, masks in the new bits and writes it back (reader.obj).

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagNODE {
    int field_0;                // 0x00
    TupleType ty;               // 0x04
    int field_8;                // 0x08
    unsigned short ty2;         // 0x0c
    char field_e[0x22];         // 0x0e
    unsigned char f28;          // 0x30
};

struct tagTUPSTACK {
    tagTUPSTACK *next;          // 0x00
    Tuple *head;                // 0x04
    Tuple *tail;                // 0x08
    unsigned short flags;       // 0x0c
    unsigned short field_e;     // 0x0e
    Tuple *freeList;            // 0x10
    tagTUPSTACK *prelist;       // 0x14
    tagTUPSTACK *postlist;      // 0x18
};

enum tagMEMPOOL { DefaultPool = 0 };
enum { TK_ICONST = 7 };
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    int field_24;               // 0x24
    union { __int64 ival; int field_28; };   // 0x28
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static __declspec(noinline) void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Free(Tuple *);
    static __int64 FixIval(__int64, TupleType);
};

extern TupleType g_103ea4bc;

Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *RdrRegenTupVal(tagTUPSTACK *);
void RdrTopStackHoistCalls(Tuple *, tagTUPSTACK *);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrAssign(tagTUPSTACK **, tagNODE *);

// The real body (src/tuple/insert_ranges.cpp): the link sees that it keeps edx.
void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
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

// Exchanges the top two entries of the stack.
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    top->next = (*stack)->next;
    (*stack)->next = top;
}

// Another caller, which names the end of its list: without it the link drops the third argument.
__declspec(noinline) void SpliceRange(tagTUPSTACK *entry, Tuple *first, Tuple *last)
{
    Tuple::InsertListAfter(entry->tail, first, last);
    entry->tail = last;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Reads a variable from its stack slot: the original loads it again at each use.
static __forceinline Tuple *Reload(Tuple *const volatile &variable) { return variable; }

// The value of a constant, which goes to `taken` too. Read as volatile, it is loaded before the mask.
static __forceinline __int64 TakeIval(Tuple *t, Tuple *&taken)
{
    taken = t;
    return *(const volatile __int64 *)&t->ival;
}

// @ 0x10176200 forced 0,3,4,10,11,12,13,14,15,16,17,18,25,26,5,7,8,9,19,20,21,22,24,1,2,23,6; reg _stack$1 ebx; reg _type$1 esi; reg _node$1#1 edi; reg _result$1 edx; reg _entry$1 esi; prio _bits$1 first; reg _bits$1#1 edi; reg _tail$1#1 edi; reg _tail$1#2 ecx; reg _tail$1#3 ecx; reg _value$1#1 edx; reg t575 eax; order 12 2 < 1
void RdrBitAssign(tagTUPSTACK **stack, tagNODE *node)
{
    int isZero = 0;
    TupleType type = node->ty;
    unsigned baseType = type.BaseType();
    int wasMasked;
    if (baseType == 2 && ((*stack)->flags & 0x100))
        wasMasked = 1;
    else
        wasMasked = 0;

    SwapTop(stack);
    RdrTopStackHoistCalls((*stack)->tail, *stack);
    SwapTop(stack);

    Tuple *field = (*stack)->freeList;
    (*stack)->freeList = 0;
    int width = field->field_28;
    int shift = field->next->field_28;
    Tuple *address = RdrRegenTupVal(*stack);
    (*stack)->flags &= ~4;
    (*stack)->flags &= ~0x100;
    RdrExtract(*stack, type, node->ty.Size(), node->ty2, node->f28);

    Tuple *value, *word;
    RdrTopStackMerge(stack, &value, &word, 0);
    RdrAddCvts(&value, type, &(*stack)->tail);
    Tuple *tail = (*stack)->tail;
    __int64 mask = 0xffffffffffffffffULL >> (0x40 - width);

    Tuple *source = value;
    Tuple *bits;
    unsigned char kind = source->kind;
    __assume(kind < 32);
    do {
        if (kind == TK_ICONST) {
            _ReadWriteBarrier();     // the constant is read back from `value`
            Tuple *constant;
            __int64 placed = Tuple::FixIval((TakeIval(value, constant) & mask) << shift, type);
            constant->ival = placed;
            bits = value;
            if (bits->ival == 0)
                isZero = 1;
            else if (bits->ival == mask << shift) {
                // Every bit of the field gets set: no need to clear it first.
                tail = Tuple::MakeTmpBinary(0x532, type, word, bits, Tuple::InsertListAfter, tail);
                break;
            }
        } else {
            if (!wasMasked) {
                tail = Tuple::MakeTmpBinary(0x531, type, Reload(source), Tuple::MakeIntConst(type, mask),
                                            Tuple::InsertListAfter, tail);
                source = tail->dst;
            }
            if (shift) {
                tail = Tuple::MakeTmpBinary(0x530, type, Reload(source), Tuple::MakeIntConst(g_103ea4bc, shift),
                                            Tuple::InsertListAfter, tail);
                bits = tail->dst;
            } else
                bits = Reload(source);
        }
        tail = Tuple::MakeTmpBinary(0x531, type, word, Tuple::MakeIntConst(type, ~(mask << shift)),
                                    Tuple::InsertListAfter, tail);
        Tuple *rest = tail->dst;
        if (!isZero)
            tail = Tuple::MakeTmpBinary(0x532, type, rest, bits, Tuple::InsertListAfter, tail);
    } while (0);
    (*stack)->tail = tail;

    RdrTupStackPush(stack, address);
    SwapTop(stack);
    RdrAssign(stack, node);

    if (value->kind == TK_ICONST) {
        // The constant is the value of the whole expression: undo the shift.
        if (value->operandFlags & 0x40)
            value = Tuple::Copy(value, DefaultPool);
        if (baseType == 1) {
            value->ival <<= 0x40 - shift - width;
            value->ival >>= 0x40 - width;
        } else
            // Unsigned, so that the two shifts share their stores.
            *(unsigned __int64 *)&value->ival = (unsigned __int64)(value->ival >> shift);
        tagTUPSTACK *entry = *stack;
        Tuple *result = value;
        Tuple::InsertListAfter(entry->tail, result, 0);
        entry->tail = result;
        Tuple::Free(field->next);
        Tuple::Free(field);
        (*stack)->flags &= ~4;
        (*stack)->freeList = 0;
    } else {
        (*stack)->flags |= 4;
        (*stack)->freeList = field;
    }
}
