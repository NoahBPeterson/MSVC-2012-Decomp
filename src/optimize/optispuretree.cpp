// Whether an expression tree reads only registers, so that it can be computed again anywhere.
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
    tagBLOCK *block;
    int line;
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
CHECKED_READ(def)
// Whether the leaf is a temporary that has a single definition.
static __forceinline bool HasDef(Tuple *leaf) { return (1 << leaf->kind & 6) && Read_def(leaf->sym); }
static __forceinline bool HasTree(Tuple *leaf)
{
    return (leaf->src && HasDef(leaf->src)) || (leaf->dst && HasDef(leaf->dst));
}
// @ 0x101accd0 forced 0,1,2,5,9,26,10,11,18,21,22,19,20,24,25,6,7,8,4,3,23/12,13,14,15,16,17; reg t381 ebx
int OptIsPureTree(Tuple *t)
{
    if (In(t->kind, 0xffe)) {
        if ((1 << (signed char)t->kind & 6) && Read_def(t->sym))
            return OptIsPureTree(Read_def(t->sym));
        if ((1 << (signed char)t->kind & 0x60) && t->src && HasDef(t->src))
            return OptIsPureTree(Read_def(t->src->sym));
        return 1;
    }
    if (t->size != 2)
        return 0;
    if ((1 << t->dst->kind & 0x60) && HasTree(t->dst))
        return 0;
    for (Tuple *src = t->src; src; src = src->next)
        if (!OptIsPureTree(src))
            return 0;
    return 1;
}
