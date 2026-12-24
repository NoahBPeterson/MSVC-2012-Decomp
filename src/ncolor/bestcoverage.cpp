// build: ltcg /GS /O2
// Which register covers the most of a region when none is free over all of it.
#include "tuple.h"
#include <malloc.h>
#include <string.h>
#pragma intrinsic(memset)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL { MP_8 = 8 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    union {
        tagSBV *head;                               // a sparse set
        BitWord *words;                             // a full one
    };
    signed char pool;                               // 0x4
};

struct tagSYM {
    char pad_0[0x20];
    unsigned index;                                 // 0x20
    char pad_24[0x40];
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
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    char pad_1c[8];
    unsigned first;                                 // 0x24, where the candidate first appears in it
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x14];
    tagNCOLTUPNUMLIST *appears;                     // 0x1c, definitions and uses in order
};

struct tagBLOCK;
struct Arc {
    Arc *nextSuccessor;
    Arc *nextPredecessor;                           // 0x4
    tagBLOCK *from;                                 // 0x8
    tagBLOCK *to;                                   // 0xc
};
struct tagBLOCK {
    char pad_0[8];
    Arc *predecessors;                              // 0x8
    Arc *successors;                                // 0xc
    char pad_10[0xa8];
    unsigned number;                                // 0xb8
    char pad_bc[0x14];
    __int64 count;                                  // 0xd0, how often it ran in the recorded profile
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};

// Blocks in which one register is free, joined along the arcs between them.
struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;
    unsigned id;                                    // 0x4
    unsigned firstBlock;                            // 0x8
    unsigned lastBlock;                             // 0xc
    unsigned start;                                 // 0x10
    unsigned end;                                   // 0x14
    int benefit;                                    // 0x18, the weight of the appearances it covers
    int cost;                                       // 0x1c, the weight of the loads on the way in
};
// What the clusters have of a block.
struct BlockCluster {
    unsigned entry;                                 // the cluster that has its entry
    unsigned exit;                                  // 0x4, the one that goes on out of it
    unsigned start;                                 // 0x8
    unsigned stop;                                  // 0xc
    int marked;                                     // 0x10, still to be visited
    int passThrough;                                // 0x14, joined though the candidate does not appear in it
};
struct tagNCOLRANGE;
enum { NUM_REGS = 364, MANY_APPEARANCES = 1000 };

// The back end's variables of one thread, as far as they are known here.
struct ThreadState {
    char pad_8[0xdcec];
    int optimize;                                   // 0xdcf4
    char pad_dcf8[0x10];
    int speed;                                      // 0xdd08, favour speed over size
    char pad_dd0c[0x193c];
    BlockData *blocks;                              // 0xf648
    tagBLOCK **flowBlocks;                          // 0xf64c
    unsigned *blockOf;                              // 0xf650, the number of the block a tuple is in
    Tuple **tuples;                                 // 0xf654, the tuple at a position
    char pad_f658[0x4];
    tagNCOLTUPRGN **freeRanges;                     // 0xf65c, for each block and register, the free range to start at
    char pad_f660[0x8];
    tagNCOLRANGE *pieces;                           // 0xf668
    char pad_f66c[0x8];
    unsigned *depth;                                // 0xf674, the depth at a position
    tagNCOLTUPRGN **rangeAt;                        // 0xf678, the region's range that a block or an appearance starts in
    unsigned tupleCount;                            // 0xf67c
    BlockCluster *blockClusters;                    // 0xf680, one for each block
    tagNCOLTUPNUMLIST **appearsIn;                  // 0xf684, a block's appearances
    char pad_f688[0x8];
    unsigned blockCount;                            // 0xf690
    char pad_f694[0x1c];
    int (*mayPass)(tagBLOCK *, unsigned);           // 0xf6b0, may a block without an appearance join
    char pad_f6b4[0x1088];
    int profileUse;                                 // 0x1073c, 2: a recorded profile is in use
    char pad_10740[0xcb4];
    tagSYM *physregs;                               // 0x113f4, the physical registers
};
struct ThreadBlock {
    int field_0;
    int field_4;
    ThreadState state;                              // 0x8
};
__declspec(thread) ThreadBlock tls_0;

// The address is never null; saying so keeps every read a read of its own.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
unsigned char FbvTestBit(tagBV *, unsigned long);
void BvFreePbv(tagBV *);
const unsigned long *NColMdGetRegOrder(tagSYM *);
void NColGetPhysregAvail(tagBV *, tagSYM *, unsigned, unsigned);
int NColCanUsePhysregAtStartPoint(unsigned, tagSYM *, tagNCOLLIFETIME *);
int NColCanUsePhysregAtEndPoint(unsigned, tagSYM *, tagNCOLLIFETIME *);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
int NColRegAvailAtExit(tagSYM *, unsigned);
unsigned NColMarkSuccessors(unsigned, tagSYM *, unsigned, unsigned, unsigned);
tagNCOLCLUSTER *NColMergeClusters(tagNCOLCLUSTER *, tagNCOLCLUSTER *, unsigned, int);
int NColCopyClusterToRangesArray(tagNCOLRANGE *, tagNCOLCLUSTER *);
unsigned NColFillInRangesAppears(tagNCOLTUPNUMLIST *, tagNCOLRANGE *, int);

// The tables below are never null; saying so where a reader takes one keeps its load at the reading.
static __forceinline unsigned FirstPosition(unsigned block)
{
    BlockData *data = State()->blocks;
    __assume(data != 0);
    return data[block].firstPosition;
}

static __forceinline int TestSparse(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= base) {
            if (node->firstBit != base)
                return 0;
            return (node->bits & BIT_masks[bit & 63]) != 0;
        }
    return 0;
}
static __forceinline int TestFull(tagBV *bv, unsigned long bit)
{
    return (bv->words[bit >> 6] & BIT_masks[bit & 63]) != 0;
}
static __forceinline void SetFull(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] |= BIT_masks[bit & 63];
}
static __forceinline void ClearFull(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] &= BIT_clear_masks[bit & 63];
}
static __forceinline int FavorSpeed()
{
    return State()->optimize && !FWvmSafe && State()->speed;
}

static __forceinline tagNCOLTUPRGN *FreeRangeAt(unsigned row)
{
    tagNCOLTUPRGN **table = State()->freeRanges;
    __assume(table != 0);
    return table[row];
}

// The first free range of a register that overlaps [first, last].
static __forceinline tagNCOLTUPRGN *FirstOverlapping(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned inBlock = State()->blockOf[first];
    unsigned row = inBlock * NUM_REGS + reg->index;
    tagNCOLTUPRGN *candidate = FreeRangeAt(row);
    for (;;) {
        ++inBlock;
        row += NUM_REGS;
        if (inBlock >= State()->blockCount)
            break;
        tagNCOLTUPRGN *later = State()->freeRanges[row];
        if (later && first <= later->end) {
            if (first > (later->end + candidate->start) / 2) {
                tagNCOLTUPRGN *found = 0;
                for (; later && later->end >= first; later = later->prev)
                    if (later->start <= last)
                        found = later;
                return found;
            }
            break;
        }
    }
    do {
        if (candidate->start > last)
            return 0;
        if (candidate->end >= first)
            return candidate;
        candidate = candidate->next;
    } while (candidate);
    return 0;
}

// Whether the instruction at a position writes the register.
static __forceinline int Writes(unsigned position, tagSYM *reg)
{
    Tuple *t = State()->tuples[position];
    return (t->flags & TUPLE_IS_INSTR) && NColPhysregInOprList(t->dst, position, reg);
}
static __forceinline int CanUseAtEnd(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = State()->tuples[position];
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!NColPhysregInOprList(t->dst, position, reg))
        return 1;
    if (Tuple::FindDstSym(t, life->sym))
        return 0;
    return 1;
}

// How often the block runs, as far as a profile tells; 1 without one.
static __forceinline __int64 TimesRun(tagBLOCK *block)
{
    return State()->profileUse == 2 && FavorSpeed() ? block->count : 1;
}

// For each register of the candidate's order that is usable, the blocks in which it is free grow into clusters from the
// places where the candidate appears. The register whose best cluster saves the most wins, the first one on a tie; that
// cluster's pieces go to State()->pieces, their number to *pieces.
// @ 0x1006a030 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,35,25,26,27,28,29,30,31,32,33,34,36,38,39,40,41,42,43,44,45,46,47,48,49,57,58,59,60,61,62,63,64,65,203,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,200,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,162,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,104,105,106,209,210,269,156,157,158,159,160,161,177,178,236,163,164,165,166,167,168,169,267,268,53,54,55,56,250,251,272,196,197,187,171,172,173,174,175,176,181,182,183,184,185,186,50,248,205,206,207,208,179,180,204,198,199,235,216,188,189,190,191,192,193,194,195,211,215,217,254,255,213,214,257,258,259,231,232,51,52,221,218,219,201,202,220,234,37,262,237,238,239,240,243,244,245,246,247,241,242,256,260,261,263,264,265,266,252,253,222,223,224,225,226,227,228,229,230,233,270,271,273,170,274,275,66,276,212,129,249/277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292; lines docs/forced/1006a030.txt
tagSYM *NColBestCoverage(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable, unsigned first, unsigned last,
                         int *pieces)
{
    memset(&State()->rangeAt[first], 0, (last - first + 1) * sizeof(*State()->rangeAt));
    for (tagNCOLTUPRGN *piece = region->ranges; piece; piece = piece->next) {
        State()->rangeAt[piece->start] = piece;
        unsigned lastOfRange = State()->blockOf[piece->end];
        for (unsigned inRange = State()->blockOf[piece->start] + 1; inRange <= lastOfRange; ++inRange)
            State()->rangeAt[FirstPosition(inRange)] = piece;
    }
    tagNCOLTUPNUMLIST *appears = life->appears;
    while (appears->position != region->first)
        appears = appears->next;

    unsigned firstBlock = State()->blockOf[first];
    unsigned lastBlock = State()->blockOf[last];
    tagBV *uncovered = FbvCreate(MP_8, State()->tupleCount);   // the appearances that no cluster has yet
    tagBV *avail = FbvCreate(MP_8, last - first + 3); // where the register is free, from first - 1 on
    tagSYM *best = 0;
    int listed = 0;
    unsigned count = 0;
    int bestScore = 0x80000000;
    const unsigned long *order = NColMdGetRegOrder(life->sym);
    for (unsigned i = 0, number; (number = order[i]) != 0; ++i) {
        if (!TestSparse(useable, number))
            continue;
        tagSYM *reg = &State()->physregs[number];
        memset(&State()->blockClusters[firstBlock], 0, (lastBlock - firstBlock + 1) * sizeof(*State()->blockClusters));
        for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next)
            SetFull(uncovered, def->position);
        for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next)
            SetFull(uncovered, use->position);
        NColGetPhysregAvail(avail, reg, first - 1, last + 1);

        if (!listed) {
            memset(&State()->appearsIn[firstBlock], 0, (lastBlock - firstBlock + 1) * sizeof(*State()->appearsIn));
            tagNCOLTUPRGN *itemRange = region->ranges;
            tagNCOLTUPNUMLIST *tail = 0;
            unsigned tailBlock = 0;
            for (tagNCOLTUPNUMLIST *item = appears; item; item = item->next) {
                unsigned itemPosition = item->position;
                if (itemPosition > last)
                    break;
                if (!FbvTestBit(uncovered, itemPosition))
                    continue;
                while (itemRange->end < itemPosition)
                    itemRange = itemRange->next;
                State()->rangeAt[itemPosition] = itemRange;
                tagNCOLTUPNUMLIST *node = (tagNCOLTUPNUMLIST *)_alloca(sizeof(*node));
                node->position = itemPosition;
                node->next = 0;
                unsigned itemBlock = State()->blockOf[itemPosition];
                if (itemBlock == tailBlock)
                    tail->next = node;
                else
                    State()->appearsIn[itemBlock] = node;
                ++count;
                tailBlock = itemBlock;
                tail = node;
            }
            listed = 1;
        }

        unsigned nextId = 1;
        tagNCOLCLUSTER *clusters = 0;
        for (tagNCOLTUPNUMLIST *a = appears; a; a = a->next) {
            unsigned position = a->position;
            if (position > last)
                break;
            if (!TestFull(uncovered, position))
                continue;
            unsigned offset = position - first;
            if (!TestFull(avail, offset + 1))
                continue;
            if (!TestFull(avail, offset) && !NColCanUsePhysregAtStartPoint(position, reg, life))
                continue;
            if (!TestFull(avail, offset + 2) && !NColCanUsePhysregAtEndPoint(position, reg, life))
                continue;
            tagNCOLTUPRGN *free = FirstOverlapping(reg, position, position);
            if (free->start == position && !NColCanUsePhysregAtStartPoint(position, reg, life))
                continue;
            if (free->end == position && !NColCanUsePhysregAtEndPoint(position, reg, life))
                continue;

            tagNCOLCLUSTER *cluster = (tagNCOLCLUSTER *)_alloca(sizeof(*cluster));
            cluster->next = clusters;
            unsigned id = nextId++;
            cluster->id = id;
            clusters = cluster;
            unsigned block = State()->blockOf[position];
            cluster->firstBlock = block;
            cluster->lastBlock = block;
            tagNCOLTUPRGN *range = State()->rangeAt[position];
            unsigned start;
            if (NColIsNoLoadDef(life, position)) {
                start = position;
                cluster->cost = 0;
            } else {
                start = FirstPosition(block);
                if (start < range->start)
                    start = range->start;
                if (start <= free->start) {
                    start = free->start;
                    if (!NColCanUsePhysregAtStartPoint(start, reg, life))
                        ++start;
                }
                cluster->cost = FavorSpeed() ? 1 << 2 * State()->depth[position] : 1;
            }
            cluster->start = start;
            if (start == FirstPosition(block))
                State()->blockClusters[block].entry = id;

            unsigned end = range->end;
            unsigned freeEnd = free->end;
            unsigned blockEnd = FirstPosition(block + 1) - 1;
            int goesOn;
            if (blockEnd <= end) {
                goesOn = 1;
                end = blockEnd;
            } else {
                goesOn = 0;
            }
            if (freeEnd <= end) {
                end = freeEnd;
                if (!NColCanUsePhysregAtEndPoint(end, reg, life)) {
                    end = freeEnd - 1;
                    goesOn = 0;
                } else if (freeEnd == blockEnd) {
                    if (Writes(freeEnd, reg))
                        goesOn = 0;
                } else {
                    goesOn = 0;
                }
            }
            cluster->end = end;
            tagNCOLTUPNUMLIST *u = State()->appearsIn[block];
            while (u && u->position < start)
                u = u->next;
            int benefit = 0;
            for (; u && u->position <= end; u = u->next) {
                ClearFull(uncovered, u->position);
                ++benefit;
            }
            if (FavorSpeed())
                benefit <<= 2 * State()->depth[end];
            cluster->benefit = benefit;

            if (goesOn && State()->optimize && !FWvmSafe) {
                State()->blockClusters[block].exit = id;
                State()->blockClusters[block].start = start;
                unsigned next;
                for (unsigned b = NColMarkSuccessors(block, reg, id, first, last); b <= lastBlock; b = next) {
                    next = b + 1;
                    if (!State()->blockClusters[b].marked)
                        continue;
                    State()->blockClusters[b].marked = 0;
                    if (State()->blockClusters[b].entry && State()->blockClusters[b].entry != id) {
                        clusters = NColMergeClusters(clusters, cluster, b, 1);
                        continue;
                    }
                    unsigned blockStart = FirstPosition(b);
                    tagNCOLTUPRGN *freeHere = FirstOverlapping(reg, blockStart, blockStart);
                    unsigned stop = State()->rangeAt[blockStart]->end;
                    unsigned freeStop = freeHere->end;
                    unsigned blockStop = FirstPosition(b + 1) - 1;
                    int leaves;
                    if (blockStop <= stop) {
                        leaves = 1;
                        stop = blockStop;
                    } else {
                        leaves = 0;
                    }
                    if (freeStop <= stop) {
                        stop = freeStop;
                        if (!CanUseAtEnd(freeStop, reg, life)) {
                            stop = freeStop - 1;
                            leaves = 0;
                        } else if (freeStop == blockStop) {
                            if (Writes(freeStop, reg))
                                leaves = 0;
                        } else {
                            leaves = 0;
                        }
                    }
                    if (!leaves) {
                        if (!State()->appearsIn[b] || State()->appearsIn[b]->position > stop)
                            continue;
                    }

                    // How the block is reached: from outside the cluster, by a load, or from other clusters.
                    tagBLOCK *blk = State()->flowBlocks[b];
                    __int64 entryCount = 0;
                    int passThrough = 0;
                    int entries = 0;
                    int others = 0;
                    Arc *predecessors = blk->predecessors;
                    for (Arc *arc = predecessors; arc; arc = arc->nextPredecessor) {
                        tagBLOCK *from = arc->from;
                        unsigned n = from->number;
                        if (n < firstBlock || n > lastBlock) {
                            entryCount += TimesRun(from);
                            ++entries;
                        } else if (State()->blockClusters[n].exit == id) {
                            if (State()->blockClusters[n].passThrough)
                                passThrough = 1;
                        } else if (State()->blockClusters[n].exit) {
                            ++others;
                        } else if (n < b || !NColRegAvailAtExit(reg, n)) {
                            entryCount += TimesRun(from);
                            ++entries;
                        }
                    }
                    int loads;
                    if (entryCount) {
                        __int64 blockCount = TimesRun(blk);
                        loads = blockCount <= entryCount || !State()->appearsIn[blk->number];
                    } else {
                        loads = 0;
                    }
                    if (others || loads) {
                        if (others && !loads && !passThrough) {
                            for (Arc *other = predecessors; other; other = other->nextPredecessor) {
                                unsigned from = other->from->number;
                                if (from >= firstBlock && from <= lastBlock && State()->blockClusters[from].exit && State()->blockClusters[from].exit != id)
                                    clusters = NColMergeClusters(clusters, cluster, from, 0);
                            }
                        } else {
                            if (others)
                                entries += others;
                            if (passThrough)
                                continue;
                            if (!State()->appearsIn[b]) {
                                if (State()->mayPass(blk, id))
                                    continue;
                                passThrough = 1;
                            }
                        }
                    } else if (passThrough) {
                        if (State()->appearsIn[b])
                            passThrough = 0;
                    }

                    State()->blockClusters[b].entry = id;
                    if (b > cluster->lastBlock)
                        cluster->lastBlock = b;
                    if (b < cluster->firstBlock)
                        cluster->firstBlock = b;
                    tagNCOLTUPNUMLIST *covered = State()->appearsIn[b];
                    while (covered && covered->position < start)
                        covered = covered->next;
                    int gain = 0;
                    for (; covered && covered->position <= stop; covered = covered->next) {
                        FbvClrBit(uncovered, covered->position);
                        ++gain;
                    }
                    if (State()->speed) {
                        gain <<= 2 * State()->depth[stop];
                        entries <<= 2 * State()->depth[stop];
                    }
                    cluster->benefit += gain;
                    if (gain)
                        cluster->cost += entries;
                    if (!leaves) {
                        State()->blockClusters[b].stop = stop;
                        continue;
                    }
                    State()->blockClusters[b].exit = id;
                    State()->blockClusters[b].passThrough = passThrough;
                    for (Arc *out = State()->flowBlocks[b]->successors; out; out = out->nextSuccessor) {
                        unsigned to = out->to->number;
                        unsigned toStart = FirstPosition(to);
                        if (toStart > last || toStart < first || !State()->rangeAt[toStart])
                            continue;
                        if (State()->blockClusters[to].entry == id)
                            continue;
                        if (!FirstOverlapping(reg, toStart, toStart))
                            continue;
                        if (to < next)
                            next = to;
                        State()->blockClusters[to].marked = 1;
                    }
                }
                if (count > MANY_APPEARANCES)
                    break;
            } else if (State()->blockClusters[block].entry == id) {
                State()->blockClusters[block].stop = end;
            }
        }

        int score = 0x80000000;
        tagNCOLCLUSTER *bestCluster = 0;
        for (tagNCOLCLUSTER *c = clusters; c; c = c->next) {
            if (c->benefit - c->cost > score) {
                score = c->benefit - c->cost;
                bestCluster = c;
            }
        }
        if (score > bestScore) {
            best = reg;
            bestScore = score;
            *pieces = NColCopyClusterToRangesArray(State()->pieces, bestCluster);
            if (count > MANY_APPEARANCES)
                break;
        }
    }
    BvFreePbv(uncovered);
    BvFreePbv(avail);
    if (best)
        NColFillInRangesAppears(appears, State()->pieces, *pieces);
    return best;
}
