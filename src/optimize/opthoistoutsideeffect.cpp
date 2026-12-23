// Hoists the parts of a tree that have side effects; returns whether the tree itself can go.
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
    static void Free(Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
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
CHECKED_READ(src)
// Whether the leaf is a temporary that has a single definition.
static __forceinline bool HasDef(Tuple *leaf) { return (1 << leaf->kind & 6) && Read_def(leaf->sym); }
Tuple *SduRemoveNoEffect(Tuple *, int);
Tuple *OptTreeToTuples(Tuple *);
int OptHoistOutSideEffect(Tuple *);
static __forceinline bool HasTree(Tuple *leaf)
{
    return (leaf->src && HasDef(leaf->src)) || (leaf->dst && HasDef(leaf->dst));
}
static __forceinline void HoistDef(Tuple *leaf)
{
    if (leaf && HasDef(leaf) && OptHoistOutSideEffect(Read_def(leaf->sym)))
        Tuple::Free(Read_def(leaf->sym));
}
// @ 0x1016ffd0 forced 0,1,14,15,24,25,19,21,22,23,16,17,18,2,3,4,8,13,5,9,10/6,7,11,12,20; reg _sym$1 ecx; frame align pad
int OptHoistOutSideEffect(Tuple *t)
{
    if (In(t->kind, 0xffe)) {
        if ((1 << (signed char)t->kind & 0x60) && HasTree(t)) {
            if (t->dst && HasDef(t->dst) && OptHoistOutSideEffect(Read_def(t->dst->sym))) {
                tagSYM *sym = t->dst->sym;
                Tuple::Free(Read_def(sym));
            }
            t = t->src;
        }
        HoistDef(t);
        return 1;
    }
    if (Tuple::QuerySideEffectHelper(t, 1)) {
        t->prev = 0;
        t = SduRemoveNoEffect(t, 0);
        t->size = 1;
        OptTreeToTuples(t);
        return 0;
    }
    for (Tuple *src = t->src; src; src = src->next)
        OptHoistOutSideEffect(src);
    return 1;
}
