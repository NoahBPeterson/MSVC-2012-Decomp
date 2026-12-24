// build: ltcg /O2
// Remove a region from the free intervals of every overlapping physical register.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(sym)

struct tagSYM {
    char pad_0[0xc];
    tagSYM *widest;
    tagSYM *nextAlias;
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;
    int offset;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;
};
struct NColLoad {
    NColLoad *next;
    char pad_4[0x10];
    unsigned position;                              // 0x14
    char pad_18[4];
    unsigned char flags;                            // 0x1c
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;
    char pad_14[0xc];
    struct NColLoad *loads;                         // 0x20
    char pad_24[0x10];
    unsigned weight;                                // 0x34
};
struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;
    tagSYM *sym;
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;
    char pad_28[0xc];
};

enum { NUM_REGS = 364 };
extern const unsigned long RegAttrib[];
struct ThreadState {
    char pad_0[0xf648];
    BlockData *blocks;
    char pad_f64c[4];
    unsigned *blockOf;
    Tuple **tuples;
    char pad_f658[4];
    tagNCOLTUPRGN **avail;
    char pad_f660[0x30];
    unsigned blockCount;
    char pad_f694[0x3c];
    unsigned *usage;
};
__declspec(thread) ThreadState tls_0;

// The accessors tell the compiler what their callers rely on: the tables exist, there is at least one block.
template<class T> static __forceinline T *Table(T *table) { __assume(table != 0); return table; }
static __forceinline unsigned BlockCount() { unsigned n = tls_0.blockCount; __assume(n > 0); return n; }

static __forceinline unsigned *UsageTable() { unsigned *p = tls_0.usage; __assume(p != 0); return p; }
static __forceinline unsigned *Usage(unsigned i) { unsigned *p = &tls_0.usage[i]; __assume(p != 0); return p; }

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
char *getmem(unsigned pool, unsigned size);

// Here for the link to see that it leaves edx alone; the function itself is in ncolor/uses.cpp.
__declspec(noinline) int NColIsLoadPoint(tagNCOLREGION *region, unsigned position)
{
    for (NColLoad *load = region->loads; load; load = load->next)
        if (load->position == position && (load->flags & 1))
            return 1;
    return 0;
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
        if (avail->start > last)
            return 0;
        if (avail->end >= first)
            return avail;
        avail = avail->next;
    } while (avail);
    return 0;
}

// The place of use: a profiled build counts every inlined copy of a helper by itself, so each place has its own.
enum Place { ALIASES, SOURCES_AT_START, RESULTS_AT_START, RESULTS_AT_END };

template<Place P> static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// Whether an operand is a register or symbol that shares storage with `sym`, subregisters included.
static __forceinline int IsLeaf(Tuple *p)
{
    unsigned char kind = p->kind;
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
template<Place P> static __forceinline int SharesStorage(tagSYM *a, tagSYM *b)
{
    return a->widest == b->widest;
}
static __forceinline Tuple *FindSrc(Tuple *p, tagSYM *sym)
{
    for (; p; p = p->next)
        if (IsLeaf(p) &&
            (Read_sym(p) == sym || (SharesStorage<SOURCES_AT_START>(Read_sym(p), sym) &&
                                    Overlap<SOURCES_AT_START>(Read_sym(p), sym))))
            return p;
    return 0;
}
template<Place P> static __forceinline Tuple *FindDst(Tuple *p, tagSYM *sym)
{
    for (; p; p = p->next)
        if (IsLeaf(p) && SharesStorage<P>(Read_sym(p), sym) && Overlap<P>(Read_sym(p), sym))
            return p;
    return 0;
}

template<Place P> static __forceinline int Control(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1u << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void InsertBetween(tagNCOLTUPRGN *node, tagNCOLTUPRGN *before, tagNCOLTUPRGN *after)
{
    before->next = node;
    node->prev = before;
    node->next = after;
    after->prev = node;
}

// Each block points to the predecessor of its first free interval.
static __forceinline void Reindex(tagNCOLTUPRGN *before, tagNCOLTUPRGN *after, unsigned reg)
{
    while (before != after) {
        tagNCOLTUPRGN *next = before->next;
        unsigned last = tls_0.blockOf[next->start];
        for (unsigned block = tls_0.blockOf[before->start] + 1; block <= last; ++block)
            Table(&tls_0)->avail[block * NUM_REGS + reg] = before;
        before = next;
    }
}

// @ 0x1006b120 forced lines docs/forced/1006b120.txt
void NColUpdatePhysregAvail(tagSYM *reg, tagNCOLREGION *region, tagNCOLLIFETIME *life, int reserveStart, int)
{
    unsigned index = MscGetCorrespondingXMMRegister(reg, 0)->index;
    // A saturated use weight remains saturated on subsequent allocations.
    if ((RegAttrib[index] & 1) && UsageTable()[index] != 0x7fffffff) {
        if (region->weight == 0x7fffffff)
            UsageTable()[index] = region->weight;
        else
            *Usage(index) += region->weight;
    }
    tagSYM *sym = life->sym;
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next) {
        unsigned last = range->end;
        unsigned first = range->start;
        for (tagSYM *alias = reg->widest; alias; alias = alias->nextAlias) {
            if (!Overlap<ALIASES>(alias, reg))
                continue;
            tagNCOLTUPRGN *free = FirstOverlapping(alias, first, last);
            if (!free)
                continue;
            for (;;) {
                unsigned start = free->start;
                unsigned end = free->end;
                tagNCOLTUPRGN *left = free->prev;
                tagNCOLTUPRGN *before = left;
                tagNCOLTUPRGN *after = free->next;
                left->next = after;
                after->prev = left;
                // Reuse the removed node for either fragment. Only a split needs a new node.
                if (start < first) {
                    free->start = start;
                    Tuple *at = tls_0.tuples[first];
                    if (!reserveStart && (at->flags & TUPLE_IS_INSTR) && !FindSrc(at->src, sym) &&
                        !Control<RESULTS_AT_START>(at) &&
                        (!FindDst<RESULTS_AT_START>(at->dst, sym) || NColIsNoLoadDef(life, first)) &&
                        !NColIsLoadPoint(region, first))
                        free->end = first;
                    else
                        free->end = first - 1;
                    InsertBetween(free, left, after);
                    left = free;
                    free = 0;
                }
                if (end > last) {
                    if (!free)
                        free = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                    Tuple *t = tls_0.tuples[last];
                    if ((t->flags & TUPLE_IS_INSTR) && !FindDst<RESULTS_AT_END>(t->dst, sym) && !Control<RESULTS_AT_END>(t) &&
                        (!range->next || range->next->start > last + 1 ||
                         tls_0.blocks[tls_0.blockOf[last + 1]].firstPosition != last + 1))
                        free->start = last;
                    else
                        free->start = last + 1;
                    free->end = end;
                    InsertBetween(free, left, after);
                }
                Reindex(before, after, alias->index);
                if (after->start > last)
                    break;
                free = after;
            }
        }
    }
}
