// build: /O2
// Set up linear scan's instruction arrays and one interval for each distinct virtual register.
#include "tuple.h"
#include "accessors.h"
// Inlined operations on the sparse bit vectors from bitvect/storage.h.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL : int;
char *getmem(unsigned pool, unsigned bytes);
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    int pool : 8;
    unsigned bitCount : 24;
};
struct VectorPools { char pad_0[0x5c0]; tagBV *vectors[47]; };
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

struct tagBLOCK { char pad_0[0x1c]; Tuple *first; };
struct tagFLOWGRAPH { tagBLOCK *head; };
struct tagFUNC {
    tagSYMBOL *symbol;
    char pad_4[4];
    tagFLOWGRAPH *graph;
};

// See alloc.cpp. An endpoint's kind occupies only the low byte of its second word.
struct Point {
    unsigned position;
    unsigned char kind;
    Point() : position(0), kind(0) {}
};
struct tagLSRAINTERVAL {
    tagSYM *sym;
    Point start, end;
    char pad_14[0x1c];
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;
    char pad_10[0x10];
    unsigned long number;
    char pad_24[0x10];
    tagSYM *next;
    unsigned index;
    tagLSRAINTERVAL *interval;
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

extern const BitWord BIT_clear_masks[];
extern unsigned RegAttrib[];
struct ThreadState {
    char pad_0[8];
    VectorPools pools;
    char pad_684[0xed34 - 8 - sizeof(VectorPools)];
    int physicalDefs;
    int instructionCount;
    Tuple **instructions;
    unsigned *blockByPosition;
    int symbolCount;
    tagSYM *symbols;
    int field_ed4c;
    char pad_ed50[0x1196c - 0xed50];
    int field_1196c;
};
extern __declspec(thread) ThreadState tls_0;

void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void NColCanon(tagFUNC *);
void NColMdPerFuncInit(tagFUNC *);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
tagSBV *SbvAlloc(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// The sparse-vector search and insertion from bitvect/insert.cpp.
static __forceinline tagSBV *getOrAdd(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline bool testAndSet(tagBV *bv, unsigned long bit)
{
    tagSBV *node = getOrAdd(bv, bit);
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old | mask;
    if (old & mask)
        return true;
    return false;
}

// SbvNextEx initializes the cursor. Subsequent steps consume its remaining bits inline.
static __forceinline unsigned long nextBit(tagSBVNEXTPOS *pos)
{
    while (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long half = 0;
    if (!word) {
        word = (unsigned long)(pos->remaining >> 32);
        half = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit = pos->node->firstBit + (bit + half);
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

static __forceinline VectorPools *getState()
{
    VectorPools *state = &tls_0.pools;
    __assume(state != 0);
    return state;
}

CHECKED_READ(kind)
CHECKED_READ(reg)

// An existing register assignment is eligible only when it names a machine register.
static __forceinline bool hasMachineRegister(Tuple *dst)
{
    return Read_kind(dst) == KIND_REG && Read_reg(dst) && Read_reg(dst)->kind == 1;
}

// @ 0x100911b0 open 94% layout: with the unused bool of FgBuildFlowGraphMinimal dead, shrinkwrap off and about fifteen registers forced, what is left is the loop over the words of a sparse set, which c2 rotates here and not in the original (counts that make it cold stop that, but then the registers change), and the order of old and mask in the 64-bit or
void LsraInitialize(tagFUNC *func)
{
    // The target omits the unused bool. Use the same source argument as fg/natloop.cpp.
    FgBuildFlowGraphMinimal(func, true);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    tls_0.field_1196c = 0;
    NColCanon(func);
    NColMdPerFuncInit(func);
    // Count instructions, distinct virtual registers and individual hard-register definitions.
    tls_0.instructionCount = 0;
    tls_0.symbolCount = 0;
    tls_0.physicalDefs = 0;
    tls_0.field_ed4c = 0;
    tls_0.symbols = 0;

    tagBV *seen = BvAllocPbv((tagMEMPOOL)8);
    seen->pool = 8;
    for (Tuple *t = func->graph->head->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        ++tls_0.instructionCount;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (Read_kind(dst) == KIND_REG && (!Read_reg(dst) || hasMachineRegister(dst))) {
                tagSYM *sym = dst->sym;
                if (sym->kind == 1) {
                    if (!(RegAttrib[sym->number] & 2))
                        ++tls_0.physicalDefs;
                } else if (!dst->reg || !(RegAttrib[dst->reg->number] & 2)) {
                    tagSYM *base = sym->base;
                    if (!testAndSet(seen, base->number)) {
                        ++tls_0.symbolCount;
                        base->next = tls_0.symbols;
                        tls_0.symbols = base;
                    }
                }
            } else if (dst->kind == 0xa) {
                tagSBVNEXTPOS pos;
                for (unsigned long bit = SbvNextEx((tagBV *)dst->sym, &pos);
                     bit != ~0UL; bit = nextBit(&pos))
                    ++tls_0.physicalDefs;
            }
        }
    }
    SbvFreeList(seen);
    int pool = seen->pool;
    seen->nextFree = getState()->vectors[pool];
    getState()->vectors[pool] = seen;

    for (tagSYM *sym = tls_0.symbols; sym; sym = sym->next) {
        sym->index = 0;
        tagLSRAINTERVAL *iv = (tagLSRAINTERVAL *)getmem(8, sizeof(tagLSRAINTERVAL));
        iv->sym = sym;
        iv->start = Point();
        iv->end = Point();
        sym->interval = iv;
    }
    if (tls_0.instructionCount > 0) {
        tls_0.instructions = (Tuple **)getmem(8, tls_0.instructionCount * sizeof(Tuple *));
        // The global interval pass indexes the block number by instruction position.
        tls_0.blockByPosition = (unsigned *)getmem(8, tls_0.instructionCount * sizeof(unsigned));
    }
}
