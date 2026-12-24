// build: ltcg
// Trying to improve an allocation by using a gap in a physical register's availability.
#include "tuple.h"

struct tagBV;
struct tagBLOCK;
struct ZoneExit;

struct tagSYM {
    unsigned bits;
    char pad_4[8];
    void *base;                                     // 0xc
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    char pad_4[0xc];
    unsigned block;                                 // 0x10
    unsigned position;                              // 0x14
    int field_18;
    unsigned char flags;                            // 0x1c
};
struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
    char pad_14[8];
    tagSYM *reg;                                    // 0x1c
    tagNCOLLOAD *loads;                             // 0x20
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    char pad_4[8];
    tagBLOCK *first, *last;                         // 0xc, 0x10
};
struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    Arc *preds, *succs;                             // 0x8, 0xc
    char pad_10[0xb4 - 0x10];
    tagHOTZONE *zone;                               // 0xb4
    unsigned cluster;                               // 0xb8
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;                                 // 0x24
    char pad_28[0xc];
};
struct AllocatorState {
    char pad_0[0xdcf4];
    int optimize;                                   // 0xdcf4
    char pad_dcf8[0xf648 - 0xdcf8];
    BlockData *blockData;                           // 0xf648
    tagBLOCK **blocks;                              // 0xf64c
    unsigned *blockOf;                              // 0xf650, the number of the block a tuple is in
    Tuple **tuples;                                 // 0xf654
    char pad_f658[0xf670 - 0xf658];
    unsigned *loopDepth;                            // 0xf670, at a tuple
};
__declspec(thread) AllocatorState tls_0;

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

tagNCOLREGION *NColSearchForRegionWithGap(unsigned, unsigned, unsigned, tagBV *, tagNCOLLIFETIME **, unsigned *, unsigned *, tagSYM *);
int NColUsesInWindow(tagNCOLREGION *, unsigned, unsigned);
void NColAddWindowToRegAvail(tagSYM *, unsigned, unsigned);
void NColNewTupleRangesFromWindow(unsigned, unsigned, tagNCOLLIFETIME *, tagNCOLREGION *, int *);
tagSYM *NColDesiredReg(tagSYM *, unsigned, tagBV *);

int NColZoneIsProblematic(tagHOTZONE *);
unsigned char FgHasBackArc(tagBLOCK *);
int NColBlDominatesBl(unsigned, unsigned);
int NColBlPostDominatesBl(unsigned, unsigned);
char *getmem(unsigned, unsigned);
void NColCleanupLoad(tagNCOLLOAD *);
void NColExtraLoad(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, unsigned, tagNCOLLIFETIME *);
void NColAddTransferLoads(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, tagNCOLLIFETIME *, unsigned, unsigned);

// Two callees' bodies, as in adjust_window.cpp and subtract_window.cpp. With them the link sees that neither keeps the
// address of `last`, so that the search below cannot change it.
__declspec(noinline) void NColAdjustWindow(unsigned *first, unsigned *last, unsigned gapStart, unsigned gapEnd)
{
    unsigned end = *last;
    unsigned begin = *first;
    unsigned *blockOf = tls_0.blockOf;
    // The gap's blocks. The register allocator repeats these two loads at most of their uses.
    unsigned limit = blockOf[gapEnd];
    unsigned lower = blockOf[gapStart];
    tagBLOCK **blocks = tls_0.blocks;

    for (tagHOTZONE *zone = blocks[blockOf[begin]]->zone; zone; zone = zone->parent) {
        if (NColZoneIsProblematic(zone))
            break;
        unsigned a = zone->first->cluster;
        unsigned b = zone->last->cluster;
        if (lower >= a || limit <= b)
            break;
        begin = tls_0.blockData[a].start - 1;
        end = tls_0.blockData[b + 1].start;
    }

    unsigned hi = blockOf[end];
    while (hi < limit) {
        tagBLOCK *block = blocks[hi];
        Arc *arc = block->succs;
        while (arc && !arc->to->preds->nextIn)
            arc = arc->nextOut;
        if (arc || FgHasBackArc(block))
            break;
        tagHOTZONE *zone = block->zone;
        if (zone && !NColBlPostDominatesBl(zone->last->cluster, hi))
            break;
        unsigned j = hi + 1;
        if (j > limit)
            break;
        tagBLOCK **next = &blocks[j];
        do {
            if ((*next)->zone == zone) {
                if (NColBlPostDominatesBl(j, hi)) {
                    if (NColBlDominatesBl(hi, j))
                        break;
                } else if (FgHasBackArc(*next)) {
                    j = limit + 1;
                    break;
                }
            }
            j++;
            next++;
        } while (j <= blockOf[gapEnd]);         // read again: `limit` would make one test of this and the next
        if (j > limit)
            break;
        hi = j;
    }

    unsigned lo = blockOf[begin];
    while (lo > lower) {
        Arc *arc = blocks[lo]->preds;
        while (arc && !arc->from->succs->nextOut)
            arc = arc->nextIn;
        if (arc)
            break;
        // The unsigned search assumes a positive lower block or a reachable dominator.
        unsigned j = lo - 1;
        if (j < lower)
            break;
        do {
            if (NColBlDominatesBl(j, lo) && NColBlPostDominatesBl(lo, j))
                break;
        } while (--j >= lower);
        if (j < lower)
            break;
        lo = j;
    }

    unsigned finalFirst = lo == lower ? gapStart : tls_0.blockData[lo].start;
    unsigned finalLast = hi == limit ? gapEnd : tls_0.blockData[hi + 1].start - 1;
    *first = finalFirst;
    *last = finalLast;
}

__declspec(noinline) void NColSubtractWindowFromRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                  tagNCOLLIFETIME *other, unsigned first, unsigned *lastPos)
{
    unsigned last = *lastPos;
    Tuple *t = tls_0.tuples[last];
    unsigned reload;
    if ((1u << t->kind) & 0xa0000) {
        if (Tuple::FindSrcSym(t, other->sym) || Tuple::FindDstSym(t, other->sym)) {
            reload = 0;
        } else {
            reload = last;
            *lastPos = --last;
        }
    } else {
        reload = last + 1;
    }

    tagNCOLTUPRGN *prev = 0;
    for (tagNCOLTUPRGN *r = region->ranges, *next; r; r = next) {
        next = r->next;
        if (r->start > last)
            break;
        if (r->end >= first) {
            if (r->start >= first) {
                if (r->end > last) {
                    r->start = last + 1;
                } else {
                    if (prev)
                        prev->next = next;
                    else
                        region->ranges = next;
                    if (next)
                        next->prev = prev;
                    continue;
                }
            } else if (r->end > last) {
                tagNCOLTUPRGN *tail = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                tail->start = last + 1;
                tail->end = r->end;
                r->end = first - 1;
                tail->next = r->next;
                if (r->next)
                    r->next->prev = tail;
                r->next = tail;
                tail->prev = r;
                r = tail;
            } else {
                r->end = first - 1;
            }
        }
        prev = r;
    }

    tagNCOLLOAD *prior = 0;
    for (tagNCOLLOAD *load = region->loads, *after; load; load = after) {
        after = load->next;
        unsigned pos = load->position;
        if (load->flags & 1) {
            unsigned finish = tls_0.blockOf[last];
            unsigned block = load->block;
            if (finish != block && !NColBlPostDominatesBl(finish, block)) {
                prior = load;
                continue;
            }
            pos = tls_0.blockData[block].start;
        }
        if (pos >= first && pos <= last) {
            NColCleanupLoad(load);
            if (prior)
                prior->next = after;
            else
                region->loads = after;
        } else {
            prior = load;
        }
    }

    if (!reload) {
        NColAddTransferLoads(life, region, last, other, 0, 0);
    } else {
        tagNCOLTUPRGN *r;
        for (r = region->ranges; r; r = r->next)
            if (r->start <= reload && r->end >= reload)
                break;
        if (r)
            NColExtraLoad(life, region, reload, tls_0.blockOf[last], other);
    }

    unsigned finish = tls_0.blockOf[last];
    unsigned start = tls_0.blockOf[first];
    for (unsigned block = start; block < finish; ++block)
        NColAddTransferLoads(life, region, tls_0.blockData[block].start, other, start, finish);
}

// Takes a register away from a value that does not use it in [first, last]. Unless `always`, only when that spares a use
// in the window and the window reaches another loop depth. Returns the register, in the size of life's symbol, or 0.
// @ 0x100c6940 forced 0,3,4,5,6,1,2,7,8,10,9; speed off; counts entry=1000 fill
tagSYM *NColTryToImproveAllocation(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable,
                                   unsigned first, unsigned last, int *cost, int always)
{
    if (!tls_0.optimize || FWvmSafe)
        return 0;
    tagSYM *sym = life->sym;
    unsigned size = sym->size;
    tagNCOLLIFETIME *owner;
    unsigned gapStart;
    unsigned gapEnd;
    tagNCOLREGION *found = NColSearchForRegionWithGap(first, last, size, useable, &owner, &gapStart, &gapEnd, sym);
    unsigned wantedLast = last;
    if (!found)
        return 0;
    NColAdjustWindow(&first, &last, gapStart, gapEnd);
    if (!always && (tls_0.loopDepth[last] == tls_0.loopDepth[wantedLast] || !NColUsesInWindow(region, first, last)))
        return 0;
    NColSubtractWindowFromRegion(owner, found, life, first, &last);
    tagSYM *reg = found->reg;
    NColAddWindowToRegAvail(reg, first, last);
    NColNewTupleRangesFromWindow(first, last, life, region, cost);
    if (((unsigned short)reg->bits & 0xfff) != size)
        reg = NColDesiredReg(reg, size, useable);
    return reg;
}
