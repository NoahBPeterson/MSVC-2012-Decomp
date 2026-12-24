// build: ltcg
#include <intrin.h>
// Whether a block can belong to a group of tests of one variable that branch tuning turns into a switch.
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, 0..11: the size
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;                            // 1: an instruction
    unsigned char field_e;
    unsigned char condition : 5;
    unsigned char field_f_5 : 3;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    tagSYM *sym;
    Tuple *profile;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *FindPrevInstrBB(Tuple *);
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *FindUse(Tuple *, Tuple **);
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *def;                                     // 0x18
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
    char field_24[0x94];
    int number;                                     // 0xb8
};

class btopt {
    char field_0[0x24];
    Tuple *where;                                   // 0x24: the new code goes behind it
    int field_28;
    tagSYM *sym;                                    // 0x2c: the variable that the group tests
    char field_30[8];
    TupleType type;                                 // 0x38: its type
    char field_3c[0x18];
    Tuple *conversion;                              // 0x54: that gives the first test its operand
    char field_58[0x2da8 - 0x58];
    int hasProfile;
    int BtCheckBlock(tagBLOCK *);
};

// Defined in tuple/instrbb.cpp; it stands here because BtCheckBlock relies on the registers it leaves alone.
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & 1)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int KindIn(Tuple *leaf, int kinds)
{
    int found = 1 << leaf->kind & kinds;
    if (!found)
        return 0;
    return found;
}

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline unsigned TypeOf(Tuple *leaf)
{
    unsigned bits = leaf->type.bits;
    __assume(leaf != 0);
    return bits;
}

static __forceinline Tuple *NextAfter(Tuple *t)
{
    Tuple *next = t->next;
    __assume(t != 0);
    return next;
}

static __forceinline Tuple *SourceOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline Tuple *LoadNext(Tuple *t)
{
    return *(Tuple *volatile *)&t->next;
}

static __forceinline tagSYM *SymAfter(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(t != 0);
    return sym;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

// Gives what the block costs in tuples, or -1 when it does not fit into the group.
// @ 0x10102e80 forced 0,1,2,3,4,5,6,7,75,76,16,17,18,20,21,22,23,24,25,26,27,30,46,47,59,60,61,67,62,8,14,9,10,11,12,28,29,63,64,68,69,71,72,73,74,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,15,65,66~,13,48,49,50,51,52,53,54,56,55,57,58,70/19; cse L44#2 off
int btopt::BtCheckBlock(tagBLOCK *block)
{
    int arcs = 0;
    tagARC *arc = block->outgoing;
    if (!arc)
        return -1;
    int cost = 2;
    do {
        if (++arcs > 2)
            return -1;
        if (arc->destination->number <= block->number)
            return -1;
        arc = arc->nextOut;
    } while (arc);
    if (arcs == 0)
        return -1;
    int first = sym == 0;
    if (arcs == 1) {
        if (first)
            return -1;
        // A block without a test may only pass control on.
        int jumps = 0;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == 0x547 || t->opcode == 0x103)
                jumps = 1;
            else if (t->flags & 1)
                return -1;
        }
        return jumps;
    }

    Tuple *branch = Tuple::FindPrevInstrBB(block->last);
    if (!branch || branch->opcode != 0x546)
        return -1;
    if (hasProfile && branch->profile->opcode == 0)
        return -1;
    Tuple *compare = Tuple::FindPrevInstrBB(branch);
    if (!compare || compare->opcode != 0x53d)
        return -1;
    if (TypeOf(compare->src) != TypeOf(compare->src->next))
        return -1;
    Tuple *result = compare->dst;
    if (!result || !KindIn(result, 6) || !result->sym->def)
        return -1;
    if (branch != Tuple::FindUseSym(compare, result->sym, 0))
        return -1;
    Tuple *value;
    if (KindOf(NextAfter(compare->src)) == 7)
        value = compare->src;
    else if (KindOf(compare->src) == 7)
        value = compare->src->next;
    else
        return -1;
    if (value->kind != 2) {
        // value - low <= high - low, a range of values. One test per return: a return behind an || is placed after
        // the whole branch, and `compare = offset` then ends in a jump, which keeps its spill from being stored from
        // offset's register.
        if (!KindIn(value, 6))
            return -1;
        if (value->sym->kind != 3)
            return -1;
        if ((compare->type.bits & 0x1f000) != 0x2000)
            return -1;
        if (branch->condition != 4)
            return -1;
        Tuple *offset;
        offset = Tuple::FindPrevInstrBB(compare);
        if (!offset)
            return -1;
        if (offset->opcode != 0x52d)
            return -1;
        Tuple *minuend = offset->src;
        if (minuend->kind != 2)
            return -1;
        if (KindOf(NextOf(minuend)) != 7)
            return -1;
        if (TypeOf(minuend) != TypeOf(SourceOf(offset)->next))
            return -1;
        Tuple *difference = offset->dst;
        if (!difference)
            return -1;
        if (!KindIn(difference, 6))
            return -1;
        if (!difference->sym->def)
            return -1;
        if (compare != Tuple::FindUse(offset, 0))
            return -1;
        if (offset->dst->sym != value->sym)
            return -1;
        cost = 3;
        value = offset->src;
        _ReadWriteBarrier();
        compare = offset;
    }

    Tuple *convert = Tuple::FindPrevInstrBB(compare);
    if (convert && convert->opcode == 0x514) {
        if (conversion)
            return -1;
        TupleType to = convert->dst->type;
        TupleType from = convert->src->type;
        if (KindOf(convert->src) == 2 && convert->dst->kind == 2 && compare == Tuple::FindUse(convert, 0) &&
            (to.bits == from.bits ||
             ((to.bits & 0xfff) > (from.bits & 0xfff) &&
              ((to.bits & 0x1f000) != 0x2000 || (from.bits & 0x1f000) != 0x1000)))) {
            compare = convert;
            conversion = convert;
        } else if (!first) {
            return -1;
        }
    }
    tagSYM *tested = value->sym;
    TupleType testedType = value->type;
    if (first) {
        sym = tested;
        type = testedType;
        where = compare->prev;
        return cost;
    }
    if (Tuple::FindPrevInstrBB(compare))
        return -1;
    if (tested == sym) {
        if (testedType.bits != type.bits)
            return -1;
        return cost;
    }
    if (!conversion)
        return -1;
    Tuple *from = conversion->src;
    Tuple *to = conversion->dst;
    if (tested == from->sym) {
        if (testedType.bits != from->type.bits)
            return -1;
        return cost;
    }
    if (tested != to->sym || sym != from->sym || type.bits != from->type.bits)
        return -1;
    sym = to->sym;
    type = to->type;
    return cost;
}
