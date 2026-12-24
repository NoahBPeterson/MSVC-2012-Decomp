// build: /GS
// Pack the memory operand from each column into a single vector.
#include <string.h>
#include "tuple.h"
#include "accessors.h"

struct Chaintbl {
    int chains, length;
    Tuple *entries[4][10];
    TupleType vectorType;
    int width, elementSize;
    int row;
    int field_b8;
    Tuple *first[10], *last[10];
    Tuple *packed[10];
};
struct tagMOD {
    char field_0[0x364];
    unsigned char field_364;
};
union tagYMMVALTYPE {
    unsigned char bytes[32];
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
};

extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern __declspec(thread) tagMOD *tls_850;

Tuple *PpSsaHasMemLeaf(Tuple *, long *);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
int MscIsMisAligned(Tuple *, int);
Tuple *PpSsaCreatePackedMemLeafHelper(Tuple *, TupleType);
int PpSsaIsMemLeaf(Tuple *, long *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
int MscGetMaximumVectorSize(int);
int MscIsTupCopy(Tuple *, int);
int PpSsaCanSwapSrc2WithSrc1Def(Tuple *, int);

CHECKED_READ(kind)
CHECKED_READ(reg)

static __forceinline unsigned KindMask(unsigned kind, unsigned mask)
{
    unsigned bits = (1u << (kind & 31)) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline bool HasDefinition(Tuple *src)
{
    unsigned kind = Read_kind(src);
    if (!KindMask(kind, 6) && !KindMask(kind, 0x60))
        return false;
    if (kind == KIND_REG && Read_reg(src) && src->reg->kind == 1 &&
        (RegAttrib[src->reg->number] & 4))
        return false;
    return src->ud_link != 0;
}

static __forceinline bool CanSwapColumn(Chaintbl &table, int column)
{
    if (column + 1 >= table.length)
        return false;
    for (int i = 0; i < table.chains; ++i) {
        Tuple *op = table.entries[i][column];
        Tuple *next = table.entries[i][column + 1];
        if (PpSsaIsMemLeaf(op->src->next, 0)) {
            if (!MscIsTupCopy(next, 0))
                return false;
            Tuple *src = next->src;
            if (Read_kind(src) != KIND_REG || !src->reg || src->reg->kind != 1 ||
                !HasDefinition(src) || !PpSsaCanSwapSrc2WithSrc1Def(op, 0))
                return false;
        }
    }
    return true;
}

// @ 0x10171ad0 open 88% layout: constant collection and misaligned operand checks are cold
int PpSsaCanCreatePackedMemLeavesChainTable(Chaintbl &table)
{
    for (int col = 0; col < table.length; ++col) {
        Tuple *t = table.entries[table.row][col];
        Tuple *mem = PpSsaHasMemLeaf(t, 0);
        if (!mem)
            continue;
        tagYMMVALTYPE value;
        if (MscIsFloatOrVectorConstant(mem, &value)) {
            // Store offsets set the byte positions, irrespective of row order.
            long base;
            PpSsaIsMemLeaf(table.entries[table.row][0]->dst, &base);
            for (int i = 0; i < table.chains; ++i) {
                if (i == table.row)
                    continue;
                Tuple *leaf = PpSsaHasMemLeaf(table.entries[i][col], 0);
                if (!leaf)
                    return 0;
                long offset;
                PpSsaIsMemLeaf(table.entries[i][0]->dst, &offset);
                tagYMMVALTYPE other;
                if (!MscIsFloatOrVectorConstant(leaf, &other))
                    return 0;
                memcpy(value.bytes + (offset - base), other.bytes, leaf->type.bits & 0xfff);
            }
            table.packed[col] = MscMakeVectorConstTuple(table.vectorType, value.bytes);
        } else {
            if (MscIsMisAligned(mem, table.width)) {
                if (table.width > MscGetMaximumVectorSize(0))
                    return 0;
                if (!tls_850->field_364 &&
                    (!(Opcode_dope[t->opcode] & 0x800) || Opcode_oprnum[t->opcode] != 2) &&
                    !CanSwapColumn(table, col))
                    return 0;
            }
            table.packed[col] = PpSsaCreatePackedMemLeafHelper(mem, table.vectorType);
        }
    }
    return 1;
}
