// Finds the variables a function has to keep in memory for its exception handlers.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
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
static __forceinline unsigned char UseKind(Tuple *leaf)
{
    unsigned kind = leaf->field_14 & 3;
    __assume(kind <= 3);
    return (unsigned char)kind;
}
struct tagBV;
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    tagBV *used;
    tagBV *writtenThrough;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SsaBasedGnarlyEhDefTD(Tuple *, Tuple *, tagBLOCK *);
static __forceinline bool IsLocal(tagSYM *sym)
{
    if (sym->owner->field_10)
        return false;
    volatile unsigned char &kind = sym->kind;
    return (kind == 3 || kind == 4 || kind == 5 || kind == 6) &&
           (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}
// Whether the leaf is a scalar variable whose address is not taken.
static __forceinline bool IsScalar(Tuple *leaf)
{
    if (leaf->kind != 2 && !(In(leaf->kind, 6) && leaf->sym->kind == 3 && !leaf->sym->def))
        return false;
    return IsLocal(leaf->sym);
}
static __forceinline bool IsScalarSource(Tuple *leaf)
{
    if (leaf->kind != 2 && !(1 << leaf->kind & 6 && leaf->sym->kind == 3 && !leaf->sym->def))
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->owner->field_10)
        return false;
    unsigned char kind = sym->kind;
    return (kind == 3 || kind == 4 || kind == 5 || kind == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}
// @ 0x101e5160 forced conv ?SsaBasedGnarlyEhDefTD@@YIXPAVTuple@@0PAUtagBLOCK@@@Z dead=2; frame align pad
void SsaDeriveWriteThroughScalarsTD(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(t->flags & 1) || t->opcode == 0x529 || t->opcode == 0x577 || t->kind == 0x17)
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (IsScalar(dst) && UseKind(dst) == 2 && t->opcode != 0x577) {
                    SsaBasedGnarlyEhDefTD(dst, t, block);
                    SbvSetBit(block->writtenThrough, dst->sym->number);
                    SbvClrBit(block->used, dst->sym->number);
                }
            }
            for (Tuple *src = t->src; src; src = src->next)
                if (IsScalarSource(src))
                    SbvSetBit(block->used, src->sym->number);
        }
    }
}
