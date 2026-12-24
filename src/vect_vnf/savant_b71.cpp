// build: /O2
// Vectoriser (vect_vnf.obj): dead store elimination over the tuple lists.
#include "tuple.h"

// A sparse bit vector: a sorted list of 64-bit words, and the thread's pool of its nodes.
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
    union {
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

enum tagMEMPOOL { POOL_0 = 0, MEMPOOL_9 = 9 };

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFree(tagBV *);
tagSBV *SbvAlloc(tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
char *getmem(unsigned pool, unsigned size);

struct ThreadState {
    char field_0[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;                                  // +8
    char field_684[0xf5bc - 8 - sizeof(ThreadState)];
    int field_f5bc;                                     // 0xf5bc
    char field_f5c0[8];
    void *field_f5c8;                                   // 0xf5c8
    void *field_f5cc;                                   // 0xf5cc
    tagBV *field_f5d0;                                  // 0xf5d0
    char field_f5d4[0x1073c - 0xf5d4];
    int field_1073c;                                    // 0x1073c
};
extern __declspec(thread) ThreadBlock tls_0;

struct tagFLOWGRAPH;
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;                                      // +0x1c
    Tuple *end;                                         // +0x20
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                                // +8
};

struct SymInfo {
    char field_0[0x20];
    int field_20;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;                                 // 0x08
    char field_9[3];
    SymInfo *field_c;                                   // 0x0c
    char field_10[8];
    Tuple *field_18;                                    // 0x18
    char field_1c[4];
    unsigned long number;                               // 0x20
};

static __forceinline ThreadState *getState()
{
    // The embedded context cannot be null. Stating this keeps the pool
    // accesses relative to the context at TLS + 8.
    ThreadState *s = &tls_0.state;
    __assume(s != 0);
    return s;
}

// Return the nodes of a set to the thread's free lists.
static __forceinline void release(tagBV *set)
{
    if (!set->head)
        return;
    int pool = set->pool;
    if (getState()->first[pool])
        getState()->last[pool]->next = set->head;
    else
        getState()->first[pool] = set->head;
    for (tagSBV *p = set->head; p; p = p->next) {
        if (!p->next) {
            getState()->last[pool] = p;
            break;
        }
    }
    set->head = 0;
}

static __forceinline bool testBit(tagBV *set, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->firstBit >= base) {
            if (p->firstBit == base)
                return (p->bits & BIT_masks[bit & 63]) != 0;
            break;
        }
    }
    return false;
}

static __forceinline tagSBV *findOrAdd(tagBV *set, unsigned long base)
{
    tagSBV **link = &set->head;
    tagSBV *p = *link;
    while (p) {
        if (p->firstBit >= base) {
            if (p->firstBit == base)
                return p;
            break;
        }
        link = &p->next;
        p = *link;
    }
    p = SbvAlloc(set);
    p->firstBit = base;
    p->next = *link;
    *link = p;
    return p;
}

static __forceinline void setBit(tagBV *set, unsigned long bit)
{
    tagSBV *p = findOrAdd(set, bit & ~63UL);
    p->bits |= BIT_masks[bit & 63];
}

// Nonzero for a register or symbol operand (kinds 1 and 2).
static __forceinline int symbolMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101791d0 forced 0,1,2,43,44,45,46,47,3,4,5,6,7,8,9,10,11,12,23,24,25,26,13,14,15,16,17,31,32,33,38,39,40,35,36,37,18,19,20,21,22,41,42,34,27,28,49,50,48,29,30; shrinkwrap off; counts entry=1000 @13=1 @14=99 @27=1 @28=9 @57=1 @58=99 @49=9 @50=1 @21=1 @22=1 @33=1 @34=9 @59=9 @60=1 @25=1 @26=3 @37=1 @38=9 @45=1 @46=99 @15=1 @16=1 @69=1 @70=99 @65=1 @66=3 @5=1 @6=9 bi@33.0=0:2:0 fill
void __fastcall VNF_SimpleDeadStores(tagFUNC *func)
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = MEMPOOL_9;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        release(bv);
        Tuple *marker = block->marker;
        Tuple *end = block->end;
        Tuple *prev;
        for (Tuple *t = end->prev; t != marker; t = prev) {
            prev = t->prev;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            bool dead = t->dst != 0;
            for (Tuple *op = t->dst; op; op = op->next) {
                if (symbolMask(op) && op->sym->field_18) {
                    if (testBit(bv, op->sym->field_c->field_20))
                        dead = false;
                } else {
                    dead = false;
                }
            }
            if (dead) {
                Tuple::RemoveEx(t);
                continue;
            }
            for (Tuple *op = t->src; op; op = op->next) {
                if (symbolMask(op) && op->sym->field_18)
                    setBit(bv, op->sym->field_c->field_20);
            }
        }
    }
    SbvFree(bv);
}
