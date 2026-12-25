// Notes how an address computation uses a variable, and whether its result is used in yet another address.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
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
    union { tagBLOCK *block; unsigned char useFlags; };
    union { int line; unsigned short lineOffset; };
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindUse(Tuple *, Tuple **);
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
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "accessors.h"
CHECKED_READ(next)
static __forceinline bool IsKind(Tuple *t, unsigned char kind)
{
    unsigned char copy = t->kind;
    __assume(copy <= 0x7f);
    return copy == kind;
}
// The assertion after the read is invented: with it, the constant 0x114 gets the original's register.
static __forceinline Tuple *DefOf(tagSYM *sym)
{
    Tuple *def = sym->def;
    __assume(sym != 0);
    return def;
}
struct tagWVMUNDOINFO {
    char field_0[0x2c];
    unsigned flags;
};
// @ 0x101f9640 exact
int WvmUndoUsedInAddr(Tuple *t, Tuple *leaf, tagWVMUNDOINFO *info)
{
    Tuple *use = 0;
    switch (t->opcode) {
    case 0x52d:
        if (leaf != t->src || !IsKind(t->src->next, 7))
            return 0;
        break;
    case 0x52c:
        if (leaf == t->src) {
            if (!IsKind(Read_next(t->src), 7) && !IsKind(Read_next(t->src), 3))
                info->flags |= 2;
        } else if (!IsKind(t->src, 7) && !IsKind(t->src, 3))
            info->flags |= 2;
        break;
    case 0x114: {
        Tuple *address = t->src;
        if (leaf == address->src) {
            if (address->dst)
                info->flags |= 2;
        } else if (address->src)
            info->flags |= 2;
        if (address->useFlags & 0xf)
            info->flags |= 4;
        break;
    }
    default:
        return 0;
    }
    Tuple *dst = t->dst;
    if (!dst || !In(dst->kind, 6) || !DefOf(dst->sym))
        return 0;
    Tuple *user = Tuple::FindUse(t, &use);
    if (!(use->useFlags & 0x80) || user->opcode == 0x114)
        return 0;
    return 1;
}
