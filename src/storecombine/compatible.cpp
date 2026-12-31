#include "symbol.h"
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(type)

extern const unsigned long RegAttrib[];
int PpSsaIndir1Compatible2(Tuple *, Tuple *);

// The mask in a local, returned by value, keeps the full-width `and`s of this original (docs/codegen.md).
static __forceinline int kindMaskOf(unsigned kind, unsigned mask)
{
    int m = (1u << kind) & mask;
    if (!m)
        return 0;
    return m;
}

// The general definition test survives inlining even after the kind check.
static __forceinline int hasDefinition(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!kindMaskOf(kind, 6) && !kindMaskOf(leaf->kind, 0x60))
        return 0;
    if (kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    return leaf->ud_link != 0;
}

// @ 0x1007ead0 forced 0,1,5,11,12,23,13,14,2,3,4,17,9,10,6,15,16,8,7,18,19/20,21,22; speed off; counts entry=1000 fill L3#1=99/1
int PpSsaIsMemLeaf(Tuple *leaf, long *offset)
{
    unsigned char kind = leaf->kind;
    if (!kindMaskOf(kind, 0xffe))
        return 0;
    if (kind != 6) {
        if (kind != 2 || hasDefinition(leaf))
            return 0;
    }
    if (offset) {
        if (kind == 6)
            *offset = leaf->field_38 + (leaf->indirectSym ? leaf->indirectSym->offset : 0);
        else
            *offset = leaf->sym->offset;
    }
    return 1;
}

// The comparison proper; as a function of its own it also gives the late save of ebx.
static __forceinline int CompareLeafs(Tuple *a, Tuple *b, long distance, long first, long second)
{
    unsigned char kind = Read_kind(a);
    int indirectA = kind == 6;
    int indirectB = Read_kind(b) == 6;
    if (indirectA != indirectB)
        return 0;
    if (kind == 6) {
        if (!PpSsaIndir1Compatible2(a, b))
            return 0;
    } else if (a->sym->id_c != b->sym->id_c)
        return 0;
    if (!distance)
        return 1;
    if (((unsigned short)Read_type(b).bits & 0xfff) != ((unsigned short)Read_type(a).bits & 0xfff))
        return 0;
    return distance > (first > second ? first - second : second - first);
}

// @ 0x1007db50 forced 0,1,2,4,7,8,10,11,13,14,15,17,5,6,3,12,16,9
int PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance)
{
    long first, second;
    if (!PpSsaIsMemLeaf(a, &first) || !PpSsaIsMemLeaf(b, &second))
        return 0;
    return CompareLeafs(a, b, distance, first, second);
}
