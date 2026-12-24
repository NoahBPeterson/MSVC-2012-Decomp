// Recognising and matching destructor calls.
#include "accessors.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
static __forceinline Tuple *Read_next(Tuple *leaf) { return *(Tuple *volatile *)&leaf->next; }
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(src)

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

// A symbol or a register: the operands whose symbol field_24 names.
static __forceinline int IsSymLeaf(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The constant or address that the operand's symbol was given.
static __forceinline Tuple *DefOf(Tuple *leaf) { return Read_def(Read_sym(leaf)); }
static __forceinline Tuple *ValueOf(Tuple *leaf) { return Read_src(DefOf(leaf)); }

static __forceinline Tuple *NextOf(Tuple *leaf) { Tuple *next = leaf->next; __assume(leaf != 0); return next; }

// t when its operands are those of a destructor's call: an address, and then nothing or a constant, a constant and an
// address. The result meets in one place, so c2 can save ebx and edi around this part only, as in the original.
static __forceinline Tuple *MatchOperands(Tuple *t)
{
    Tuple *arg = t->src;
    do {
        if (!Read_next(arg))
            break;
        if (!IsSymLeaf(NextOf(arg)) || !Read_sym(NextOf(arg))->def || KindOf(ValueOf(NextOf(arg))) != 3 || !ValueOf(NextOf(arg))->sym)
            break;
        arg = NextOf(arg);
        if (!Read_next(arg))
            return t;
        if (!IsSymLeaf(NextOf(arg)) || !DefOf(NextOf(arg)) || KindOf(ValueOf(NextOf(arg))) != 7)
            break;
        arg = NextOf(arg);
        if (!Read_next(arg))
            break;
        Tuple *third = Read_next(arg);
        if (!IsSymLeaf(third) || !Read_sym(third)->def || KindOf(ValueOf(Read_next(arg))) != 7)
            break;
        arg = Read_next(arg);
        if (!Read_next(arg))
            break;
        Tuple *fourth = Read_next(arg);
        if (!IsSymLeaf(fourth) || !Read_sym(fourth)->def || KindOf(ValueOf(Read_next(arg))) != 4 ||
            !ValueOf(Read_next(arg))->sym)
            break;
        if (!Read_next(Read_next(arg)))
            return t;
    } while (0);
    return 0;
}

// @ 0x10166c10 open 95% regalloc: the source gives the original's saves (ebx and edi only around the operand tests), its reads and both copies of the step once c2 is forced: counts entry=1000000000 bi@5.0=0:0:0 fill (the top loop's test first, 0x50d as an immediate), speed off, cse L13#14 off, copyprop L13#157, #225 and #229 off, reg k0#5 eax, recalc k0#5 off. Left then: c2 merges the result with t in esi (xor esi, esi and mov eax, esi where the original has xor eax, eax), so the zero's range is longer and does not get ecx in the first step, and a second test of the mask. With the tests in the function itself and one return 0 after them, all instructions agree (counts, cse L19#2, copyprop L24#3 and L20#1, ftail L40#1 off, and the block order), but ebx and edi are saved at the entry: the early return's block then stands before the exit block
Tuple *MatchDestructor(Tuple *t, Tuple *&out)
{
    if (t->opcode != 0x545)
        return 0;
    Tuple *p = t->prev;
    for (;;) {
        out = p;
        if (p->opcode != 0x50d)
            break;
        p = p->prev;
    }
    if (p->opcode != 0x591 || !Tuple::GetCallFeSym(t))
        return 0;
    return MatchOperands(t);
}
