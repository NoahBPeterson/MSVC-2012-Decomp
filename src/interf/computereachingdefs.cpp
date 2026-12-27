// build: ltcg
// ComputeReachingDefs: the GEN, KILL, IN and OUT sets of every block and the table of all definitions. The helpers are
// the sparse bit vector operations that the original has in line.
#include "context.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
enum tagMEMPOOL { DefinitionPool = 8, GlobalPool = 9 };

struct tagSYM {
    unsigned type;
    int field_4;
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *root, *nextEquiv;
    char field_14[0x10];
    int size, offset;
    char field_2c[0xc];
    struct SymbolDefSets { tagBV *definitions; } *sets;
    char field_3c[0x28];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    unsigned definition;
    char field_1c[8];
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;
};

struct DEFINFO {
    tagSYM *sym;
    int field_4[3];
    Tuple *instruction;
    int field_14;
};

struct tagBLOCK;
struct PredEdge {
    int field_0;
    PredEdge *next;
    tagBLOCK *from;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    PredEdge *preds;
    char field_c[8];
    tagBLOCK *nextDfo;
    int field_18;
    Tuple *first, *last;
    char field_24[8];
    tagBV *gen;
    int field_30;
    tagBV *kill, *in, *out;
    char field_40[8];
    tagBV *initialIn, *initialOut;
    char field_50[0x68];
    int order;
};
struct tagGRAPH {
    tagBLOCK *first;
    char field_4[8];
    tagBLOCK *firstDfo;
};
struct tagFUNC { char field_0[8]; tagGRAPH *graph; };

struct SymbolChunk {
    SymbolChunk *next;
    tagSYM *end;
    int field_8;
    __forceinline tagSYM *Symbols() { return (tagSYM *)(this + 1); }
};
struct tagBESYMTAB { char field_0[0x10]; SymbolChunk *chunks; };

struct VectorPools {
    tagSBV *first[47], *last[47];
    tagBV *vectors[47];
};

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFree(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void GrInitDFOWalk(tagGRAPH *);

static __forceinline tagBV *NewSet(int pool)
{
    tagBV *set = (*(VectorPools *)State()->firstFreeNode).vectors[pool];
    if (set) {
        (*(VectorPools *)State()->firstFreeNode).vectors[pool] = set->nextFree;
        set->head = 0;
    } else {
        set = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    set->pool = pool;
    return set;
}

static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)State()->firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)State()->firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        (*(VectorPools *)State()->firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)State()->firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline void EmptySet(tagBV *bv)
{
    if (bv->head) {
        int listPool = bv->pool;
        if ((*(VectorPools *)State()->firstFreeNode).first[listPool])
            (*(VectorPools *)State()->firstFreeNode).last[listPool]->next = bv->head;
        else
            (*(VectorPools *)State()->firstFreeNode).first[listPool] = bv->head;
        for (tagSBV *tail = bv->head; tail; tail = tail->next) {
            if (!tail->next) {
                (*(VectorPools *)State()->firstFreeNode).last[listPool] = tail;
                break;
            }
        }
        bv->head = 0;
    }
}

// The original calls the allocator for the first copy of GEN and has it in line in the other copies.
struct CalledAllocator {
    static __forceinline tagSBV *NewNode(tagBV *bv) { return SbvAlloc(bv); }
};
struct InlinedAllocator {
    static __forceinline tagSBV *NewNode(tagBV *bv) { return allocateNode(bv); }
};

template <class Allocator> __forceinline void CopySet(tagBV *dst, tagBV *src)
{
    tagSBV *available = dst->head;
    tagSBV *out = available;
    for (tagSBV *copied = src->head; copied; copied = copied->next) {
        if (!available) {
            tagSBV *fresh = Allocator::NewNode(dst);
            if (out) {
                fresh->next = out->next;
                out->next = fresh;
            } else {
                fresh->next = dst->head;
                dst->head = fresh;
            }
            out = fresh;
        } else {
            out = available;
            available = available->next;
        }
        out->firstBit = copied->firstBit;
        out->bits = copied->bits;
    }
    while (available) {
        tagSBV *after = available->next;
        SbvFreeNode(dst, available);
        available = after;
    }
}

template <class Allocator> __forceinline tagBV *CloneSet(tagBV *original)
{
    tagBV *clone = NewSet(original->pool);
    CopySet<Allocator>(clone, original);
    return clone;
}

// AtEntry is no part of the source: it gives the two copies profiles of their own. The definitions at the
// entry come in ascending order and stay in one word for 64 of them, a write steps over the words before its own.
template <bool AtEntry> __forceinline void AddBit(tagBV *set, unsigned bit)
{
    unsigned base = bit & ~63u;
    tagSBV **link = &set->head;
    tagSBV *word = *link;
    while (word && word->firstBit < base) {
        link = &word->next;
        word = *link;
    }
    if (!word || word->firstBit != base) {
        word = SbvAlloc(set);
        word->firstBit = base;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[bit & 63];
}

static __forceinline void ExcludeSet(tagBV *set, tagBV *other)
{
    tagSBV *kept = set->head, *removed = other->head;
    while (kept && removed) {
        unsigned long right = removed->firstBit;
        unsigned long left = kept->firstBit;
        if (left < right) {
            kept = kept->next;
        } else if (left > right) {
            removed = removed->next;
        } else {
            kept->bits &= ~removed->bits;
            removed = removed->next;
            if (!kept->bits) {
                tagSBV *emptied = kept;
                kept = kept->next;
                SbvFreeNode(set, emptied);
            } else {
                kept = kept->next;
            }
        }
    }
}

static __forceinline void IncludeSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        CopySet<InlinedAllocator>(set, other);
        return;
    }
    tagSBV **slot = &set->head;
    tagSBV *entry = set->head;
    tagSBV *added = other->head;
    while (entry && added) {
        unsigned long wanted = added->firstBit;
        if (entry->firstBit >= wanted) {
            if (entry->firstBit > wanted) {
                tagSBV *inserted = SbvAlloc(set);
                inserted->next = entry;
                inserted->firstBit = wanted;
                *slot = inserted;
                entry = inserted;
            }
            entry->bits |= added->bits;
            added = added->next;
        }
        slot = &entry->next;
        entry = *slot;
    }
    while (added) {
        tagSBV *appended = SbvAlloc(set);
        appended->firstBit = added->firstBit;
        appended->bits = added->bits;
        *slot = appended;
        slot = &appended->next;
        added = added->next;
    }
}

static __forceinline bool SameSet(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return false;
        right = right->next;
    }
    return right == 0;
}

// @ 0x100561f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,32,33,34,35,36,37,38,44,45,46,47,19,20,21,22,23,24,25,26,31,27,28,39,40,41,42,43~,29,30,243,244,55,56,57,58,59,60,100,101,61,62,63,64,65,66,67,68,69,70,71,72,73,74,102,76,77,78,79,80,81,82,83,103,85,86,87,88,89,99,90,94,97,98,91,92,93,104,105,106,107,108,109,110,111,112,113,175,115,116,117,118,119,120,121,122,123,124,176,126,127,128,129,130,131,132,133,134,135,136,172,173,125,75,114,95,96,245,84,250,199,200,201,202,203,205,206,207,208,209,194,195,196,197,198,210,211,212,213,214,216,137,138,139,140,141,142,143,144,145,146,147,174,149,150,151,152,153,154,155,156,157,158,159,160,162,163,182,183,184,185,186,187,188,189,190,191,192,148,193,164,165,166,167,168,169,170,171,219,220,221,161,215,49,50,51,217,218,204,52,53,54,247,246,48,241,242,236,237,238,233,234,235,177,178,179,180,181,227,230,222,248,225,226,249,239,240,251,228,229,252,231,232,253,223,224,254; lines docs/forced/100561f0.txt
DEFINFO *ComputeReachingDefs(tagFUNC *func, unsigned firstDef, unsigned count)
{
    tagBLOCK *entry = func->graph->first;
    DEFINFO *defs = (DEFINFO *)getmem(DefinitionPool, count * sizeof(DEFINFO));
    for (tagBLOCK *block = entry; block; block = block->next) {
        block->gen = NewSet(GlobalPool);
        block->kill = NewSet(GlobalPool);
        if (block == entry) {
            for (unsigned i = 1; i < firstDef; ++i)
                AddBit<true>(block->gen, i);
        }

        // A write removes earlier definitions only for ranges it covers completely.
        for (Tuple *t = block->first; ; t = t->next) {
            if (t->flags & 1) {
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (!dst->definition)
                        continue;
                    tagSYM *sym = dst->sym;
                    for (tagSYM *member = sym->root; member; member = member->nextEquiv) {
                        if (sym->offset <= member->offset &&
                            sym->offset + sym->size >= member->offset + member->size) {
                            tagBV *killed = member->sets->definitions;
                            SbvMinus(block->gen, killed);
                            SbvOr(block->kill, killed);
                        }
                    }
                    AddBit<false>(block->gen, dst->definition);
                    defs[dst->definition].instruction = t;
                    defs[dst->definition].sym = sym;
                }
            }
            if (t == block->last)
                break;
        }
    }

    GrInitDFOWalk(func->graph);
    int order = 0;
    for (tagBLOCK *numbered = func->graph->firstDfo; numbered; numbered = numbered->nextDfo)
        numbered->order = order++;
    for (tagBLOCK *started = func->graph->first; started; started = started->next) {
        started->in = NewSet(GlobalPool);
        started->out = CloneSet<CalledAllocator>(started->gen);
    }

    // Seed the solution using only predecessors earlier in depth-first order.
    tagBV *incoming = BvAllocPbv(GlobalPool);
    incoming->pool = GlobalPool;
    for (tagBLOCK *seeded = func->graph->firstDfo; seeded; seeded = seeded->nextDfo) {
        int here = seeded->order;
        EmptySet(incoming);
        for (PredEdge *edge = seeded->preds; edge; edge = edge->next) {
            if (edge->from->order < here)
                SbvOr(incoming, edge->from->out);
        }
        tagBV *seedIn = seeded->in;
        if (!SbvCmp(incoming, seedIn)) {
            CopySet<InlinedAllocator>(seedIn, incoming);
            tagBV *seedGen = seeded->gen;
            tagBV *seedKill = seeded->kill;
            tagBV *seedOut = seeded->out;
            CopySet<InlinedAllocator>(seedOut, incoming);
            ExcludeSet(seedOut, seedKill);
            SbvOr(seedOut, seedGen);
        }
    }

    for (tagBLOCK *saved = func->graph->first; saved; saved = saved->next) {
        saved->initialIn = CloneSet<InlinedAllocator>(saved->in);
        saved->initialOut = CloneSet<InlinedAllocator>(saved->out);
    }

    // Include back edges until the incoming sets stabilize.
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *visited = func->graph->firstDfo; visited; visited = visited->nextDfo) {
            EmptySet(incoming);
            for (PredEdge *pred = visited->preds; pred; pred = pred->next)
                IncludeSet(incoming, pred->from->out);
            if (!SameSet(incoming, visited->in)) {
                SbvCopy(visited->in, incoming);
                tagBV *ownGen = visited->gen;
                tagBV *ownKill = visited->kill;
                tagBV *ownOut = visited->out;
                SbvCopy(ownOut, incoming);
                SbvMinus(ownOut, ownKill);
                SbvOr(ownOut, ownGen);
                changed = 1;
            }
        }
    } while (changed == 1);
    SbvFree(incoming);

    unsigned index = 1;
    for (SymbolChunk *chunk = State()->symtab->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *symbol = chunk->Symbols(); symbol < chunk->end; ++symbol) {
            if (symbol->kind != 0x10 && (symbol->flags & 8))
                defs[index++].sym = symbol;
        }
    }
    return defs;
}
