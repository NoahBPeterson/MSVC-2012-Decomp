// A peephole of the pure-expression optimizer (optimize.obj): a conditional value that only repeats its own test.
class TupleType {
public:
    unsigned bits;                  // bits 0..11 the size in bytes, 12..16 the base type
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c: 7 for an integer constant
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // +0x10
    int field_14;
    int field_18;
    int field_1c;
    int line;
    int field_24;
    __int64 ival;                   // +0x28: an integer constant's value
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;
    unsigned char relation;         // +0x3c: how the first two operands compare: 1 equal, 2 not equal

    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static void Free(Tuple *t);
};

int OptAreEqualTrees(Tuple *a, Tuple *b);
int OptHoistOutSideEffect(Tuple *t);

static __forceinline bool IsZero(Tuple *t) { return t->kind == 7 && t->ival == 0; }

// The original reads the link again for each test of the second operand, and its kind into a register; the volatile
// read and the assertion keep the compiler from sharing the one and folding the other.
static __forceinline Tuple *Next(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline unsigned char Kind(Tuple *t) { unsigned char k = t->kind; __assume(k < 32); return k; }
// Whether the type is one of the integer or pointer base types 1 to 4.
static __forceinline int IsIntegral(TupleType type)
{
    int mask = (1 << ((type.bits >> 12) & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// `x == 0 ? 0 : x` and its variants are x. `t` has the comparison and its two values as sources; the value that stays
// takes the place of `t` in `parent`. Returns it, or 0 when nothing could be done.
// @ 0x10170a60 forced 0,1,3,4,6,7,9,12,13,14,15,18,19,20,25,26,8~,2,16,17,10,11,5,21,22,24,23; frame align pad; reg t316 ecx; prio _cmp$1 first; order 2 4 < 2; reg _cmp$1 ebx; reg _value$1 ebx
Tuple *OptSimpleQopPeeps(Tuple *t, Tuple *parent)
{
    Tuple *cmp = t->src;
    if (cmp->opcode != 0x53d)
        return 0;
    unsigned char relation = t->relation;
    Tuple *same;                    // the value when the operands are equal
    Tuple *other;                   // the value when they are not
    int differ;                     // compared in both branches: the original sets up the call in each
    if (relation == 2) {
        other = cmp->next;
        same = other->next;
        differ = Tuple::CmpInstrs(other, same);
    } else {
        same = cmp->next;
        other = same->next;
        differ = Tuple::CmpInstrs(other, same);
    }
    if (differ == 0) {
        OptHoistOutSideEffect(t);
    } else {
        if (!IsIntegral(t->type))
            return 0;
        if (relation != 1 && relation != 2)
            return 0;
        Tuple *value = cmp->src;
        if (IsZero(value))
            value = value->next;
        else if (!(Kind(Next(value)) == 7 && Next(value)->ival == 0))
            return 0;
        if (!(IsZero(same) && OptAreEqualTrees(value, other))
            && !(IsZero(other) && OptAreEqualTrees(value, same)))
            return 0;
    }
    Tuple::UnlinkSrc(t, other);
    if (parent)
        Tuple::ReplaceSrc(parent, t, other);
    else
        Tuple::Free(t);
    return other;
}
