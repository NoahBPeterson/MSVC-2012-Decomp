// build: ltcg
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
    __forceinline Point() : position(0), kind(0) {}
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
extern const unsigned long RegAttrib[];
struct LsraState {
    VectorPools pools;
    char pad_67c[0xed2c - sizeof(VectorPools)];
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
struct ThreadState {
    char pad_0[8];
    LsraState state;
};
__declspec(thread) ThreadState tls_0;           // defined here: the whole-program link knows its place

static __forceinline LsraState *State()
{
    LsraState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// Stand-ins for two callees whose bodies the whole-program link has to see, each with a second caller: the first ignores
// its bool, so that no caller passes it, and the second leaves edx alone.
__declspec(noinline) void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    func->graph = 0;
}
void __fastcall BuildOther(tagFUNC *func, bool full)
{
    FgBuildFlowGraphMinimal(func, full);
}
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void NColCanon(tagFUNC *);
void NColMdPerFuncInit(tagFUNC *);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
tagSBV *SbvAlloc(tagBV *);
__declspec(noinline) unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining, high = (unsigned long)(pos->remaining >> 32);
    unsigned long bit, word;
    if (low) {
        bit = 0;
        word = low;
    } else {
        bit = 32;
        word = high;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word)) {
        offset += bit;
        bit = pos->node->firstBit;
        bit += offset;
        pos->remaining &= BIT_clear_masks[bit & 63];
        return bit;
    }
    return ~0UL;
}
unsigned long __fastcall NextOther(tagBV *bv)
{
    tagSBVNEXTPOS pos;
    unsigned long bit = SbvNextEx(bv, &pos);
    return bit + SbvNextEx(0, &pos);
}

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

static __forceinline unsigned char testAndSet(tagBV *bv, unsigned long bit)
{
    tagSBV *node = getOrAdd(bv, bit);
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits |= mask;
    if (old & mask)
        return 1;
    return 0;
}

// SbvNextEx initializes the cursor. Subsequent steps consume its remaining bits inline.
static __forceinline unsigned long nextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining, high = (unsigned long)(pos->remaining >> 32);
    unsigned long bit, word;
    if (low) {
        bit = 0;
        word = low;
    } else {
        bit = 32;
        word = high;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word)) {
        offset += bit;
        bit = pos->node->firstBit;
        bit += offset;
        pos->remaining &= BIT_clear_masks[bit & 63];
        return bit;
    }
    return ~0UL;
}

CHECKED_READ(kind)
CHECKED_READ(reg)

// An existing register assignment is eligible only when it names a machine register.
static __forceinline bool hasMachineRegister(Tuple *dst)
{
    return Read_kind(dst) == KIND_REG && Read_reg(dst) && Read_reg(dst)->kind == 1;
}

// @ 0x100911b0 forced 0,1,2,3,4,5,6,7,8,20,21,22,36,37,38,39,47,40,41,42,10,11,12,13,14,15,16,17,18,19,43,44,23,24,25,26,27,28,29,30,31,9,32,33,34,35,45,46; lines docs/forced/100911b0.txt
void LsraInitialize(tagFUNC *func)
{
    // The callee ignores the bool: nothing sets edx for it.
    FgBuildFlowGraphMinimal(func, true);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    tls_0.state.field_1196c = 0;
    NColCanon(func);
    NColMdPerFuncInit(func);
    // Count instructions, distinct virtual registers and individual hard-register definitions.
    tls_0.state.instructionCount = 0;
    tls_0.state.symbolCount = 0;
    tls_0.state.physicalDefs = 0;
    tls_0.state.field_ed4c = 0;
    tls_0.state.symbols = 0;

    tagBV *seen = BvAllocPbv((tagMEMPOOL)8);
    seen->pool = 8;
    for (Tuple *t = func->graph->head->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        ++tls_0.state.instructionCount;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (Read_kind(dst) == KIND_REG && (!Read_reg(dst) || hasMachineRegister(dst))) {
                tagSYM *sym = dst->sym;
                if (sym->kind == 1) {
                    if (!(RegAttrib[sym->number] & 2))
                        ++tls_0.state.physicalDefs;
                } else if (!dst->reg || !(RegAttrib[dst->reg->number] & 2)) {
                    tagSYM *base = sym->base;
                    if (!testAndSet(seen, base->number)) {
                        ++tls_0.state.symbolCount;
                        base->next = tls_0.state.symbols;
                        tls_0.state.symbols = base;
                    }
                }
            } else if (dst->kind == 0xa) {
                tagSBVNEXTPOS pos;
                for (unsigned long bit = SbvNextEx((tagBV *)dst->sym, &pos);
                     bit != ~0UL; bit = nextBit(&pos))
                    ++tls_0.state.physicalDefs;
            }
        }
    }
    SbvFreeList(seen);
    int pool = seen->pool;
    seen->nextFree = State()->pools.vectors[pool];
    State()->pools.vectors[pool] = seen;

    for (tagSYM *sym = tls_0.state.symbols; sym; sym = sym->next) {
        sym->index = 0;
        tagLSRAINTERVAL *iv = (tagLSRAINTERVAL *)getmem(8, sizeof(tagLSRAINTERVAL));
        iv->sym = sym;
        iv->start = Point();
        iv->end = Point();
        sym->interval = iv;
    }
    if (tls_0.state.instructionCount > 0) {
        tls_0.state.instructions = (Tuple **)getmem(8, tls_0.state.instructionCount * sizeof(Tuple *));
        // The global interval pass indexes the block number by instruction position.
        tls_0.state.blockByPosition = (unsigned *)getmem(8, tls_0.state.instructionCount * sizeof(unsigned));
    }
}
