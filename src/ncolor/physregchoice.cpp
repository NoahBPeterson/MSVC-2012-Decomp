// build: ltcg
// Which of the registers a region may use is free over the whole region.
#include "tuple.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const unsigned long RegAttrib[];             // bit 0: the callee saves it
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

// A candidate or a physical register. Registers that share bits hang on one chain from the widest of them.
struct tagSYM {
    TupleType type;                                 // the low 12 bits: its size
    char pad_4[8];
    tagSYM *widest;                                 // 0xc
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[8];
    tagSYM *nextPreferred;                          // 0x34
    char pad_38[0xc];
    tagBV *avoid;                                   // 0x44, registers that make a longer encoding
    char pad_48[0x1c];
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x30];
    tagSYM *window;                                 // 0x38, the register this lifetime has a window of its own on
};

enum { NUM_REGS = 364 };

struct ThreadState {
    char pad_0[0xdccc];
    char pad_dccc[0x28];
    int field_dcf4;
    char pad_dcf8[0xf650 - 0xdcf8];
    unsigned *blockOf;                            // 0xf650
    Tuple **tuples;
    char pad_f658[4];
    tagNCOLTUPRGN **avail;                        // one free-range link per block and register
    char pad_f660[0x30];
    unsigned blockCount;
    char pad_f694[0xc];
    tagNCOLTUPRGN **windows;                      // ranges preferred by other candidates
    char pad_f6a4[0x113f4 - 0xf6a4];
    tagSYM *physregs;
};
__declspec(thread) ThreadState tls_0;

// The accessors tell the compiler what their callers rely on: the tables exist, there is at least one block.
template<class T> static __forceinline T *Table(T *table) { __assume(table != 0); return table; }
static __forceinline unsigned BlockCount() { unsigned n = tls_0.blockCount; __assume(n > 0); return n; }
static __forceinline Tuple *TupleAt(unsigned position) { return Table(&tls_0)->tuples[position]; }

unsigned char SbvTestBit(tagBV *, unsigned long);
const unsigned long *NColMdGetRegOrder(tagSYM *);
tagSYM *NColBestCoverage(tagNCOLLIFETIME *, tagNCOLREGION *, tagBV *, unsigned, unsigned, int *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColDetermineCovered(tagNCOLTUPRGN *, tagNCOLTUPRGN *, tagNCOLLIFETIME *, tagSYM *);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);

static __forceinline tagSBV *FindChunk(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63;
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            return 0;
        }
    }
    return 0;
}
static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = FindChunk(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline int CanUseAtStart(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = TupleAt(position);
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!Tuple::FindSrcSym(t, life->sym) && NColIsNoLoadDef(life, position))
        return 1;
    if (NColPhysregInOprList(t->src, position, reg))
        return 0;
    return 1;
}
static __forceinline int CanUseAtEnd(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = TupleAt(position);
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!NColPhysregInOprList(t->dst, position, reg))
        return 1;
    if (Tuple::FindDstSym(t, life->sym))
        return 0;
    return 1;
}

// Whether each of the ranges lies within one of the register's free ranges.
// life: 0 when the instructions at the ends do not matter.
static __forceinline int Covered(tagNCOLTUPRGN *range, tagNCOLTUPRGN *avail, tagNCOLLIFETIME *life, tagSYM *reg)
{
    for (; range; range = range->next) {
        unsigned start = range->start;
        unsigned end = range->end;
        for (;; avail = avail->next) {
            if (avail->start > end)
                return 0;
            if (avail->start >= start || (start >= avail->start && start <= avail->end))
                break;
        }
        for (; avail->start <= end; avail = avail->next) {
            unsigned from = avail->start;
            // Two tests, not one ||: the lower bound is checked before avail->end is loaded.
            if (start < from)
                return 0;
            unsigned to = avail->end;
            if (end > to)
                return 0;
            if (start == from && life && !CanUseAtStart(from, reg, life))
                return 0;
            if (to == end && life && !CanUseAtEnd(to, reg, life))
                return 0;
            if (to >= end)
                break;
        }
    }
    return 1;
}

// The first free range of a register that overlaps [first, last].
static __forceinline tagNCOLTUPRGN *FirstOverlapping(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tls_0.blockOf[first];
    unsigned row = block * NUM_REGS + reg->index;
    tagNCOLTUPRGN *avail = Table(&tls_0)->avail[row];
    for (;;) {
        ++block;
        row += NUM_REGS;
        if (block >= BlockCount())
            break;
        tagNCOLTUPRGN *later = Table(&tls_0)->avail[row];
        if (!later || first > later->end)
            continue;
        if (first > (later->end + avail->start) / 2) {
            // Nearer from behind.
            tagNCOLTUPRGN *found = 0;
            do {
                if (later->end < first)
                    break;
                if (later->start <= last)
                    found = later;
                later = later->prev;
            } while (later);
            return found;
        }
        break;
    }
    do {
        if (avail->start > last) {
            avail = 0;
            break;
        }
        if (avail->end >= first)
            return avail;
        avail = avail->next;
    } while (avail);
    return 0;
}

// Whether another candidate would like the register somewhere in the range.
static __forceinline int WantedByAnother(tagNCOLTUPRGN *range, tagSYM *reg)
{
    unsigned start = range->start;
    unsigned end = range->end;
    for (tagNCOLTUPRGN *window = tls_0.windows[reg->widest->index]; window; window = window->next) {
        if (window->start > end)
            return 0;
        if (start < window->end && window->start < end)
            return 1;
    }
    return 0;
}

static __forceinline int CalleeSaves(tagSYM *reg)
{
    return (RegAttrib[MscGetCorrespondingXMMRegister(reg, 0)->index] & 1) != 0;
}

// The register for a region that spans [first, last]: a preferred one when it is free, else the first free one in the
// order of its class; one that came free only just before goes behind the others.
// @ 0x10069570 forced lines docs/forced/10069570.txt
tagSYM *NColDeterminePhysregAvail(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable, unsigned first,
                                  unsigned last, tagSYM *preferred, int *covered, int *pieces)
{
    unsigned tried = 0;
    *covered = 0;
    tagNCOLTUPRGN *ranges = region->ranges;
    unsigned triedToo = 0;
    for (tagSYM *reg = preferred; reg; reg = reg->nextPreferred) {
        if (life->sym->avoid && SbvTestBit(life->sym->avoid, reg->index))
            continue;
        if (!tried)
            tried = reg->index;
        else
            triedToo = reg->index;
        tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(reg, first, last);
        if (avail && NColDetermineCovered(ranges, avail, life, reg)) {
            *covered = 1;
            return reg;
        }
    }
    if (life->sym->avoid) {
        for (tagSYM *reg = preferred; reg; reg = reg->nextPreferred) {
            if (!SbvTestBit(life->sym->avoid, reg->index))
                continue;
            if (!tried)
                tried = reg->index;
            else
                triedToo = reg->index;
            tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(reg, first, last);
            if (avail && NColDetermineCovered(ranges, avail, life, reg)) {
                covered[0] = 1;                     // as *covered = 1, but c2 would join this return with the first loop's
                return reg;
            }
        }
    }

    tagSYM *lastChoice = 0;                         // saved by the callee and wanted by another, or ymm6 to ymm15
    tagSYM *wanted = 0;                             // another candidate would like it
    tagSYM *recent = 0;                             // came free only just before
    unsigned recentGap = ~0u;
    const unsigned long *order = NColMdGetRegOrder(life->sym);
    unsigned number;
    for (int i = 0; (number = order[i]) != 0; ++i) {
        if (!TestBit(useable, number))
            continue;
        if (number == tried || number == triedToo)
            continue;
        tagSYM *reg = &tls_0.physregs[number];
        tagNCOLTUPRGN *avail = FirstOverlapping(reg, first, last);
        if (!avail || !Covered(ranges, avail, life, reg))
            continue;
        // Ymm6 to ymm15 and what the callee saves although another candidate wants it: the last choice.
        // The store to *covered stands in both arms, so that the first test reads the index before it.
        int isLast = 0;
        if (reg->index >= 0x76) {
            *covered = 1;
            isLast = reg->index <= 0x7f;
        } else {
            *covered = 1;
        }
        int isWanted = 0;
        if (!isLast) {
            isWanted = tls_0.field_dcf4 && !FWvmSafe.value && reg->widest != life->window && WantedByAnother(ranges, reg);
            isLast = isWanted && CalleeSaves(reg);
        }
        if (isLast) {
            if (!lastChoice)
                lastChoice = reg;
            continue;
        }
        if (isWanted) {
            if (!wanted)
                wanted = reg;
            continue;
        }
        int isInteger = (1 << ((reg->type.bits >> 12) & 0x1f)) & 0x1e;      // reg->type.BaseType()
        if (CalleeSaves(reg)) {
            if (recent)
                reg = recent;
            return reg;
        }
        unsigned gap = first - avail->start;
        if (gap >= (isInteger ? 1u : 3u))
            return reg;
        if (recentGap == ~0u || gap > recentGap) {
            recent = reg;
            recentGap = gap;
        }
    }
    if (recent)
        return recent;
    if (wanted)
        return wanted;
    if (lastChoice)
        return lastChoice;
    return NColBestCoverage(life, region, useable, first, last, pieces);
}
