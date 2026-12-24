// build: ltcg
// Build the minimal tuple regions from the appearances and the live block boundaries.
#include "accessors.h"
CHECKED_READ(appears)
CHECKED_READ(end)
CHECKED_READ(position)

struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLLIFETIME {
    char pad[0x1c];
    tagNCOLTUPNUMLIST *appears;
};
struct tagNCOLMINLIVE {
    char pad[0xa];
    unsigned char entryKept, exitKept;
    char pad_c[4];
};
struct tagNCOLBLOCKDATA {
    char pad[0x24];
    unsigned start;
    char rest[0xc];
};

struct AllocatorState {
    char pad_0[0xf640];
    tagNCOLBLOCKDATA *blocks;
    char pad_f64c[4];
    unsigned *blockOf;
    char pad_f654[0x1c];
    unsigned *level;
    char pad_f674[0x18];
    tagNCOLMINLIVE *live;
    unsigned count;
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
static __forceinline tagNCOLMINLIVE *Live(unsigned index)
{
    tagNCOLMINLIVE *entry = &tls_0.state.live[index];
    __assume(entry != 0);
    return entry;
}

extern "C" void *__cdecl memset(void *, int, size_t);
char *getmem(unsigned, unsigned);
tagNCOLTUPRGN *NColCheapRangesToMinTupleRegions(tagNCOLRANGE *, int, int);
tagNCOLRANGE *NColMinimizeRangeLiveness(tagNCOLLIFETIME *, tagNCOLRANGE *, int,
                                       unsigned, unsigned, unsigned, unsigned);

// @ 0x100c7bb0 forced 0,1,2,3,4,5,6,8,9,10,11,12,13,15,16,17,18,14,45,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,59,34,35,36,37,38,39,40,41,7,49,50,54,55,56,57,58~,51,47,48,44,46,42,43,52,53; speed off; prio start$1 38; counts entry=10000000 fill @55=520000 @56=5980003 L22#1=99103/32935204 L24#1=7419474/25515730 L26#1=7415764/3710 L34#1=12490427/3352682 L38#1=10784095/1706332 @77=33861 @78=11253136 L36#1=2849780/502902 L45#1=1704718/2083544 L51#1=4912136/1767779 L53#1=2875/5747923 L53#2=4885735/862188 L65#1=58650/19491258 L65#2=18967848/523410 L67#1=569035/18398814 L67#2=13799110/4599703 L76#1=5740382/10416 L76#2=10411/5 L82#1=696943/5053855 L90#1=1476275/4274523 L7#2=3497765/2235 L40#1=938483/767849; prio p$1 52; reg t1153#1 ebx; prio t1161 50; prio block$1 55; frame align pad
tagNCOLTUPRGN *NColRangesToMinTupleRegions(tagNCOLLIFETIME *life, tagNCOLRANGE *ranges, int n, int one)
{
    unsigned first = ranges->begin;
    unsigned firstBlock = State()->blockOf[first];
    unsigned last = ranges[n - 1].end;
    unsigned lastBlock = State()->blockOf[last];
    if (firstBlock == lastBlock &&
        (State()->level[first] == State()->level[first - 1] || State()->level[last] == tls_0.state.level[last + 1]))
        return NColCheapRangesToMinTupleRegions(ranges, n, one);

    memset(tls_0.state.live, 0, State()->count * sizeof(tagNCOLMINLIVE));
    tagNCOLRANGE *best = NColMinimizeRangeLiveness(life, ranges, n, first, last, firstBlock, lastBlock);
    tagNCOLTUPRGN *head = 0, *tail = 0;
    tagNCOLTUPNUMLIST *p = Read_appears(life);
    for (int i = 0; i < n; ++i) {
        tagNCOLRANGE *r = &ranges[i];
        unsigned lo = r->begin;
        unsigned hi = Read_end(r);
        unsigned b0 = tls_0.state.blockOf[lo], b1 = tls_0.state.blockOf[hi];
        for (;;) {
            // Start at the earlier of the next appearance and the first retained boundary.
            unsigned start = 0, block = 0;
            for (; p; p = p->next) {
                unsigned pos = p->position;
                if (pos < lo)
                    continue;
                if (pos <= hi) {
                    start = pos;
                    block = State()->blockOf[pos];
                }
                break;
            }
            for (unsigned b = b0; b <= b1; ++b) {
                unsigned pos;
                if (State()->live[b].entryKept) {
                    pos = tls_0.state.blocks[b].start;
                    if (pos < lo)
                        continue;
                } else if (tls_0.state.live[b].exitKept) {
                    pos = State()->blocks[b + 1].start - 1;
                    if (pos > hi)
                        break;
                } else {
                    continue;
                }
                if (pos < start || !start) {
                    block = b;
                    start = pos;
                }
                break;
            }
            if (!start)
                break;
            if (p && p->position == start)
                p = p->next;

            // Consume the block's appearances and extend across consecutive live boundaries.
            unsigned end = start;
            for (;;) {
                if (p && p->position <= hi && State()->blockOf[p->position] == block) {
                    end = Read_position(p);
                    p = p->next;
                    continue;
                }
                unsigned exitPos = State()->blocks[block + 1].start - 1;
                if (exitPos > hi || !State()->live[block].exitKept)
                    break;
                if (!Live(block + 1)->entryKept || block >= b1) {
                    end = exitPos;
                    break;
                }
                ++block;
                end = State()->blocks[block].start;
            }
            if (one && r != best && r->firstAppear == start && r->lastAppear == end &&
                tls_0.state.blockOf[start] == State()->blockOf[end] &&
                (!State()->live[block].exitKept || end != State()->blocks[block + 1].start - 1))
                break;

            tagNCOLTUPRGN *region = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
            region->start = start;
            region->end = end;
            if (tail) {
                tail->next = region;
                region->prev = tail;
            } else {
                head = region;
            }
            tail = region;
            lo = end + 1;
            if (lo > hi)
                break;
            b0 = tls_0.state.blockOf[lo];
        }
    }
    return head;
}
