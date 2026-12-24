// build: ltcg
// Place reloads at a range's first use, at block entry, or on the
// specific incoming edges where the value is missing.
#include "accessors.h"

#include "tuple.h"
CHECKED_READ(kind)
CHECKED_READ(incoming)
CHECKED_READ(next)
CHECKED_READ(ranges)
CHECKED_READ(start)
CHECKED_READ(sym)

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    char field_0[0x10];
    tagNCOLTUPRGN *ranges;
};
struct tagNCOLLIFETIME {
    unsigned field_0;
    tagSYM *sym;
};

struct InEdge {
    void *field_0;
    InEdge *next;
    tagBLOCK *from;
};
struct tagBLOCK {
    char field_0[8];
    InEdge *incoming;
    char field_c[0xac];
    unsigned number;
};
struct BlockData {
    char field_0[0x24];
    unsigned first;
    char field_28[0xc];
};
struct AllocatorState {
    char pad_0[0xf640];
    BlockData *blocks;
    tagBLOCK **graph;
    unsigned *blockOf;
    Tuple **tuples;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline AllocatorState *State()
{
    AllocatorState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

enum tagMEMPOOL { MP_8 = 8 };
struct tagBV {
    void *head;
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
unsigned NColLoadPoint(unsigned, unsigned, tagSYM *);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, unsigned, unsigned);
int NColLiveOutInRegion(tagNCOLREGION *, unsigned, tagSYM *);
int NColRepositionLoad(tagSYM *, unsigned, unsigned, unsigned,
                       tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLREGION *);

static __forceinline unsigned BlockOf(unsigned tup) { return tls_0.state.blockOf[tup]; }
static __forceinline Tuple *TupleAt(unsigned tup) { return tls_0.state.tuples[tup]; }

// @ 0x100c96a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,32,33,34,35,31,36/37; speed off; counts entry=10000000 fill L7#1=31594803/1979575 @43=67109 @44=33487473 L14#1=1936170/32288485 L15#1=29346266/2942219 @83=0 @84=28397163 L33#1=28397163/0 L38#1=27260192/1136971 L59#1=5955346/2979 L41#1=1542332/1817115 L46#1=1486560/55772 L7#2=1959779/19796 L46#2=55674/98
int NColBuildRegionLoads(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                         tagSYM *reg, tagNCOLREGION *rest)
{
    tagSYM *sym = Read_sym(life);
    int changed = 0;
    tagBV *moved = 0;
    for (tagNCOLTUPRGN *range = Read_ranges(region); range; range = range->next) {
        unsigned start = Read_start(range);
        if (moved && SbvTestBit(moved, start))
            continue;
        unsigned first = BlockOf(start);
        unsigned last = State()->blockOf[range->end];
        int noLoad = NColIsNoLoadDef(life, start);
        for (unsigned b = first; b <= last; ++b) {
            tagBLOCK *block = tls_0.state.graph[b];
            if (b == first) {
                if (noLoad)
                    continue;
                if (Read_kind(TupleAt(start)) != KIND_BLOCK) {
                    unsigned pos = NColLoadPoint(start, range->end, sym);
                    NColAddLoad(region, pos, 0, b, 0);
                    range->start = pos;
                    changed = 1;
                    continue;
                }
            }

            unsigned live = 0;
            unsigned total = 0;
            InEdge *p;
            for (p = Read_incoming(block); p; p = Read_next(p)) {
                ++total;
                live += NColLiveOutInRegion(region, p->from->number, reg);
            }
            if (!live) {
                NColAddLoad(region, tls_0.state.blocks[b].first, 0, b, 8);
                changed = 1;
                continue;
            }
            if (total != live) {
                for (p = block->incoming; p; p = p->next) {
                    unsigned pred = p->from->number;
                    if (NColLiveOutInRegion(region, pred, reg))
                        continue;
                    changed = 1;
                    unsigned pos = tls_0.state.blocks[pred + 1].first - 1;
                    if (pred >= b && reg &&
                        NColRepositionLoad(reg, pos, pred, b, life, region, rest)) {
                        if (!moved) {
                            moved = BvAllocPbv(MP_8);
                            moved->pool = MP_8;
                        }
                        SbvSetBit(moved, pos);
                    } else {
                        NColAddLoad(region, pos, pred, b, 1);
                    }
                }
            }
        }
    }
    if (moved)
        SbvFree(moved);
    return changed;
}
