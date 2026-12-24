// build: /O2
// Vectoriser (vect_vnf.obj, vect.obj): dead store elimination over the tuple lists, and the scalar promotion
// done before a loop is committed.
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

// The record behind the loop tuple's field_3c, as scalar promotion reads it.
struct VectInfo3 {
    char field_0[0x24];
    Tuple *field_24;                // 0x24
    char field_28[4];
    Tuple *field_2c;                // 0x2c
    char field_30[0x30];
    tagBV *field_60;                // 0x60
    tagBV *field_64;                // 0x64
};

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class VectorOpcodeTable {
public:
    bool exists(unsigned long key, TupleType type, int x, ISA_AVAILABILITY &isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

void *__fastcall sub_10168c70();
unsigned char __fastcall VECT_IsAddressInstruction(Tuple *);
unsigned char __fastcall VECT_ScalarIsInvariantUserVar(Tuple *, Tuple *);
unsigned char __fastcall VECT_CgMdUseSetIntrinsic(Tuple *, Tuple *, Tuple *);
void __fastcall VECT_CgVectorizeType(TupleType *out, int x, TupleType type, int zero);
void *__fastcall sub_10174f40(void *, int *, int *, int *);
unsigned char __fastcall sub_1004ebb0(void *);
void *__fastcall sub_10174630(void *, int *, int *);

// @ 0x101749d0 open 71% other: the leaf analysis condition chain and the calls around the thread maps are reconstructed approximately
void __fastcall VECT_ScalarPromote_BeforeCommit(tagFUNC *func, Tuple *t, int a3, ISA_AVAILABILITY &isa)
{
    tls_0.field_f5c8 = sub_10168c70();
    tls_0.field_f5cc = sub_10168c70();
    tagBV *bv = BvAllocPbv(POOL_0);
    bv->pool = 0x21;
    tls_0.field_f5d0 = bv;

    VectInfo3 *info = (VectInfo3 *)t->field_3c;
    tagBLOCK *endBlock = (tagBLOCK *)info->field_2c->field_28;
    tagBLOCK *block = (tagBLOCK *)info->field_24->field_28;
    for (;;) {
        if (block == endBlock)
            return;
        Tuple *x = block->marker->next;
        while (x != block->end) {
            if ((x->flags & TUPLE_IS_INSTR) && x->opcode != 0x529 && !VECT_IsAddressInstruction(x)) {
                for (Tuple *s = x->src; s; s = s->next) {
                    if (s->kind != 2)
                        continue;
                    if (s->sym->field_18) {
                        Tuple *def = s->ud_link;
                        if (def && def->ud_link && *(unsigned char *)(def->ud_link + 0xc) == 0x1f) {
                            Tuple *p = (Tuple *)(def->ud_link + 0x3c);
                            if ((Tuple *)def->ud_link == (Tuple *)(*(int *)(p) + 0x20))
                                continue;
                            continue;
                        }
                    }
                    if (s->sym->field_18)
                        continue;
                    Tuple *def = s->ud_link;
                    if (!def || !(def->field_14 & 0xfffffffc) || !def->ud_link)
                        continue;
                    if (!vectorOpcodeTable.exists(0x56b, s->type, a3, isa))
                        continue;
                    unsigned typeBits = s->type.bits;
                    if (s->type.BaseType() == 6 || s->type.BaseType() == 7)
                        continue;
                    if (def->type.BaseType() == 6 || def->type.BaseType() == 7)
                        continue;
                    bool inv = VECT_ScalarIsInvariantUserVar(s, t);
                    tagSYM *sym = (tagSYM *)s->sym;
                    VectInfo3 *ti = (VectInfo3 *)t->field_3c;
                    bool b1 = SbvTestBit(ti->field_60, sym->field_c->field_20) != 0;
                    bool b2 = SbvTestBit(ti->field_64, sym->field_c->field_20) != 0;
                    if (!inv && !b1 && !b2)
                        continue;
                    if (!inv && b1)
                        continue;
                    int key = def->field_14 >> 2;
                    void *map;
                    if (VECT_CgMdUseSetIntrinsic(def, s, x))
                        map = tls_0.field_f5cc;
                    else
                        map = tls_0.field_f5c8;
                    int node = *(int *)map;
                    int kk = key;
                    int found = (int)sub_10174f40(map, &node, &kk, (int *)&typeBits);
                    if (!sub_1004ebb0((void *)found))
                        continue;
                    TupleType vt;
                    VECT_CgVectorizeType(&vt, a3, s->type, 0);
                    Tuple *tmp = Tuple::MakeTmpVar(vt);
                    int a = key, b = (int)def;
                    sub_10174630(map, &a, &b);
                    SbvSetBit(tls_0.field_f5d0, key);
                }
            }
            x = x->next;
        }
        Tuple *last = block->end->prev;
        if (last->kind == 0x1f)
            block = (tagBLOCK *)last->next->field_28;
        else
            block = block->next;
    }
}

