// storecombine.obj: puts one more instruction into the table of the chains that may become one packed operation.
#include "tuple.h"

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
extern const signed char Opcode_oprnum[];

int PpSsaIsMemLeaf(Tuple *leaf, long *offset);
int MscIsTupCopy(Tuple *t, int);
int PpSsaAreSrcsCompatible(Tuple *a, Tuple *b, long distance, Chaintbl &table);
int PpSsaAreBinaryOpsMatched(Tuple *a, Tuple *b, Chaintbl &table);
int PpSsaTup1Dominates2(Tuple *a, Tuple *b);

// @ 0x101718e0 open 94%
int PpSsaAddTupleToChaintbl(Chaintbl &table, Tuple *t, int chain, int index)
{
    Tuple *store = table.entries[chain][0];
    long firstOffset;
    PpSsaIsMemLeaf(table.entries[0][0]->dst, &firstOffset);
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
    long offset;
    PpSsaIsMemLeaf(store->dst, &offset);
    Tuple *other = table.entries[0][index];
    long distance = firstOffset - offset;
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
            if (!PpSsaAreSrcsCompatible(table.entries[0][index + 1]->src, t->src->next, distance, table))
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
