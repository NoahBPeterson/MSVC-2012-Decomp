// build: ltcg
// storecombine.obj: puts one more instruction into the table of the chains that may become one packed operation.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(dst)
CHECKED_READ(src)
CHECKED_READ(next)

struct Chaintbl {
    int chains;
    int length;                     // 0x04, instructions in each chain
    Tuple *entries[4][10];          // 0x08
    int type;                       // 0xa8
    int minSize;                    // 0xac
    int elementSize;                // 0xb0
    int row;                        // 0xb4
    int field_b8;
    Tuple *first[10];               // 0xbc, by column: the entry that dominates the others
    Tuple *last[10];                // 0xe4, by column: the entry that the others dominate
};

extern const long long Opcode_dope[];
extern const char Opcode_oprnum[];

int PpSsaIsMemLeaf(Tuple *leaf, long *offset);
int PpSsaAreSrcsCompatible(Tuple *a, Tuple *b, long distance, Chaintbl &table);
int PpSsaAreBinaryOpsMatched(Tuple *a, Tuple *b, Chaintbl &table);
int PpSsaTup1Dominates2(Tuple *a, Tuple *b);

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

// The two callees as they are elsewhere in the program (fgopt/equivtype.cpp, misc/istupcopy.cpp): the link sees that
// they change nothing in memory.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

static bool IsVectorType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned base = type.BaseType();
    return base >= 12 && base <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!IsVectorType(t->src->type) || !IsVectorType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

static __forceinline long OffsetOf(Tuple *leaf)
{
    long offset;
    PpSsaIsMemLeaf(leaf, &offset);
    return offset;
}

// @ 0x101718e0 forced 0,1,3,28,29,4,5,6,10,18,19,23,25,26,27,11,12,13,14,15,20,21,2,7,8,9,22,16,17,24; frame align pad
int PpSsaAddTupleToChaintbl(Chaintbl &table, Tuple *t, int chain, int index)
{
    Tuple *store = table.entries[chain][0];
    long distance;
    {
        long firstOffset;
        PpSsaIsMemLeaf(Read_dst(table.entries[0][0]), &firstOffset);
        if (chain == 0) {
            if (table.length >= 10)
                return 0;
            table.first[table.length] = t;
            table.last[table.length] = t;
            table.entries[0][table.length] = t;
            ++table.length;
            return 1;
        }
        if (index >= table.length)
            return 0;
        distance = firstOffset - OffsetOf(store->dst);
    }
    Tuple *other = table.entries[0][index];
    if (other->field_2c != t->field_2c)
        return 0;
    if (other->opcode != t->opcode && (!MscIsTupCopy(other, 0) || !MscIsTupCopy(t, 0)))
        return 0;
    if ((Opcode_dope[t->opcode] & 0x800) && Opcode_oprnum[t->opcode] == 2) {
        if (!PpSsaAreSrcsCompatible(other->src, t->src, distance, table)) {
            // The operands may stand the other way round in the binary operation before this copy.
            if (index - 1 < 0)
                return 0;
            Tuple *before = table.entries[0][index - 1];
            if (!PpSsaAreBinaryOpsMatched(before, table.entries[chain][index - 1], table))
                return 0;
            if (!PpSsaAreSrcsCompatible(before->src->next, t->src, distance, table))
                return 0;
        }
    } else {
        if (!PpSsaAreSrcsCompatible(other->src, t->src, distance, table))
            return 0;
        if (!PpSsaAreSrcsCompatible(other->src->next, t->src->next, distance, table)) {
            if (index + 1 >= table.length)
                return 0;
            if (!PpSsaAreBinaryOpsMatched(other, t, table))
                return 0;
            if (!PpSsaAreSrcsCompatible(Read_src(table.entries[0][index + 1]), t->src->next, distance, table))
                return 0;
        }
    }
    if (PpSsaTup1Dominates2(t, table.first[index]))
        table.first[index] = t;
    if (PpSsaTup1Dominates2(table.last[index], t))
        table.last[index] = t;
    table.entries[chain][index] = t;
    return 1;
}
