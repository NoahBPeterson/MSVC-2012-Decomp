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

static __forceinline tagSYM *Reread_sym(Tuple *leaf) { return leaf->sym; }

// The constant or address that the operand's symbol was given.
static __forceinline Tuple *DefOf(Tuple *leaf) { return Read_def(Read_sym(leaf)); }
static __forceinline Tuple *ValueOf(Tuple *leaf) { return Read_src(DefOf(leaf)); }

static __forceinline bool HasNext(Tuple *leaf) { return *(Tuple *volatile *)&leaf->next != 0; }
static __forceinline Tuple *NextOf(Tuple *leaf) { Tuple *next = leaf->next; __assume(leaf != 0); return next; }

// @ 0x10166c10 open 94%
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
    Tuple *arg = t->src;
    if (!HasNext(arg))
        return 0;
    if (!IsSymLeaf(NextOf(arg)) || !DefOf(NextOf(arg)) || KindOf(ValueOf(NextOf(arg))) != 3 || !Read_sym(Read_src(Read_def(Reread_sym(NextOf(arg))))))
        return 0;
    arg = NextOf(arg);
    do {
    if (!HasNext(arg))
        break;
    if (!IsSymLeaf(NextOf(arg)) || !DefOf(NextOf(arg)) || KindOf(ValueOf(NextOf(arg))) != 7)
        return 0;
    arg = NextOf(arg);
    if (!HasNext(arg))
        return 0;
    Tuple *next_c = Read_next(arg);
    if (!IsSymLeaf(next_c) || !DefOf(next_c) || KindOf(ValueOf(Read_next(arg))) != 7)
        return 0;
    arg = Read_next(arg);
    if (!HasNext(arg))
        return 0;
    Tuple *next_d = Read_next(arg);
    if (!IsSymLeaf(next_d) || !DefOf(next_d) || KindOf(ValueOf(Read_next(arg))) != 4 ||
        !Read_sym(ValueOf(Read_next(arg))))
        return 0;
    if (!HasNext(Read_next(arg)))
        break;
    return 0;
    } while (0);
    return t;
}
