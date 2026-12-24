// build: /GS
// Pack the memory operand from each column into a single vector.
#include <string.h>
#include "tuple.h"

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
    unsigned __int64 quads[4];      // not read here; an 8-byte member is needed for the original's 8-aligned stack slots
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
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) ThreadState tls_8;

Tuple *PpSsaHasMemLeaf(Tuple *, long *);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
int MscIsMisAligned(Tuple *, int);
Tuple *PpSsaCreatePackedMemLeafHelper(Tuple *, TupleType);
int PpSsaIsMemLeaf(Tuple *, long *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
int MscGetMaximumVectorSize(int);
int MscIsTupCopy(Tuple *, int);
int PpSsaCanSwapSrc2WithSrc1Def(Tuple *, int);

// The original reads these fields again for each test. The volatile reads keep them apart.
static __forceinline unsigned char KindOf(Tuple *t) { return *(volatile unsigned char *)&t->kind; }
static __forceinline tagSYM *RegOf(Tuple *t) { return *(tagSYM *volatile *)&t->reg; }

static __forceinline int KindMask(unsigned char kind, int mask)
{
    int bits = (1 << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// The asserts keep the state pointer and the flag in registers of their own (docs/codegen.md, "Thread-local state").
static __forceinline bool ModuleFlagIsClear()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    unsigned char flag = state->module->field_364;
    __assume(state->module != 0);
    return !flag;
}

static __forceinline int HasDefinition(Tuple *src)
{
    if (!KindMask(src->kind, 6) && !KindMask(src->kind, 0x60))
        return 0;
    if (src->kind == KIND_REG && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return 0;
    if (!src->ud_link)
        return 0;
    return 1;
}

static __forceinline bool IsPhysical(tagSYM *reg)
{
    return reg && reg->kind == 1;
}

static __forceinline int CanSwapColumn(Chaintbl &table, int column)
{
    if (column + 1 >= table.length)
        return 0;
    for (int i = 0; i < table.chains; ++i) {
        Tuple *op = table.entries[i][column];
        Tuple *next = table.entries[i][column + 1];
        if (PpSsaIsMemLeaf(op->src->next, 0)) {
            if (!MscIsTupCopy(next, 0))
                return 0;
            Tuple *src = next->src;
            if (KindOf(src) != KIND_REG || !IsPhysical(RegOf(src)) ||
                !HasDefinition(src) || !PpSsaCanSwapSrc2WithSrc1Def(op, 0))
                return 0;
        }
    }
    return 1;
}

// @ 0x10171ad0 forced 0,1,2,3,13,35,36,37,38,40,41,14,39/4,5,6,7,8,9,10,11,12,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34; frame align pad; conv ?PpSsaHasMemLeaf@@YIPAVTuple@@PAV1@PAJ@Z dead=1; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; cse L33#14 off; cse L33#13 off; reg t837 eax; reg t840 eax; reg t860 ecx; prio _t$1 last; reg t857 ebx; prio t857 34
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
                memcpy(value.bytes + (offset - base), other.bytes, (unsigned short)leaf->type.bits & 0xfff);
            }
            table.packed[col] = MscMakeVectorConstTuple(table.vectorType, value.bytes);
        } else {
            int width = table.width;
            if (MscIsMisAligned(mem, width)) {
                if (width > MscGetMaximumVectorSize(0))
                    return 0;
                if (ModuleFlagIsClear() &&
                    (!(Opcode_dope[t->opcode] & 0x800) || Opcode_oprnum[t->opcode] != 2) &&
                    !CanSwapColumn(table, col))
                    return 0;
            }
            table.packed[col] = PpSsaCreatePackedMemLeafHelper(mem, table.vectorType);
        }
    }
    return 1;
}
