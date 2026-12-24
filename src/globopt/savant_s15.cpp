// Hash table initialisation for the global optimiser's expression hash, and the comparison of the
// operands of a compare in its special cases.
#include "globopt.h"

// A pooled bit vector: its bucket list, or the next free vector when it is free, and the pool it
// belongs to.
struct tagBV {
    void *head;                             // 0x00
    signed char pool;                       // 0x04
};

// A node of a bit vector's bucket list: the 64-bit-aligned key it stands for and the two mask words.
struct tagSBV {
    unsigned base;                          // 0x00
    unsigned bits1;                         // 0x04
    unsigned bits2;                         // 0x08
    tagSBV *next;                           // 0x0c
};

struct tagSBVNEXTPOS {
    int field_0;
};

// The indirect map the hash keeps for indirect operands.
class IndirMap {
public:
    void *head;
    int field_4;
};

// A symbol of the compiler's symbol table, as the hash walk reads it.
struct HshSym {
    char pad_0[0x8];
    unsigned short field_8;                 // 0x08
    char pad_a[0x2];
    void *field_c;                          // 0x0c
    void *field_10;                         // 0x10
    char pad_14[0xc];
    unsigned field_20;                      // 0x20
    char pad_24[0x14];
    void *field_38;                         // 0x38
};

// A node of one of the hash's symbol chains: the next node and the symbol it holds.
struct HshNode {
    HshNode *next;                          // 0x00
    HshSym *sym;                            // 0x04
};

enum tagMEMPOOL { MEMPOOL_HASH = 13 };

// Floating-point model operations, as fpmodel.obj numbers them.

extern __declspec(thread) unsigned char tls_0[0x129c0];
extern int g_100013b0[];
extern int g_100013b4[];

void __fastcall freemem(tagMEMPOOL pool);
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned long __fastcall SbvCount(tagBV *bv);
template <int Pool, class T> T *__fastcall Allocate();
int __fastcall sub_1014e140(unsigned short mask, const void *a, const void *b);

// The floating-point model's state, reached through the compiler's thread block.
struct FpModelState {
    char pad_0[0x394];
    unsigned flags;                       // 0x394
};
struct TlsFpModel {
    char pad_0[0x848];
    FpModelState *state;                  // 0x848
};

// A symbol's definition chain, as the hash walk reads it.
struct HshDef {
    char pad_0[4];
    HshDef *field_4;                      // 0x04
    char pad_8[4];
    HshDef *field_c;                      // 0x0c
    char pad_10[0x10];
    unsigned field_20;                    // 0x20
};

// The fields of a symbol a compare's operands are compared by.
struct CmpSym {
    char pad_0[8];
    unsigned short field_8;               // 0x08
    char pad_a[2];
    CmpSym *field_c;                      // 0x0c
    void *field_10;                       // 0x10
    char pad_14[0x10];
    int field_24;                         // 0x24
    int field_28;                         // 0x28
};

// The hash's part of the compiler's thread state.
struct HashState {
    char pad_0[0x450];
    tagSBV *poolFree[47];                  // 0x450: free nodes of each pool
    tagSBV *poolEnd[47];                   // 0x50c: the end of each pool's chunk
    char pad_5c8[0x34];
    tagBV *freeBvs;                        // 0x5fc: free bit vectors
    char pad_600[0xe0f0 - 0x600];
    tagSBV *buckets[0x65];                 // 0xe0f0: entries by bucket
    unsigned count;                        // 0xe284
    int field_e288;                        // 0xe288
    int field_e28c;                        // 0xe28c
    void *field_e290;                      // 0xe290
    tagBV **field_e294;                    // 0xe294
    tagBV **field_e298;                    // 0xe298
    tagBV **field_e29c;                    // 0xe29c
    tagBV **field_e2a0;                    // 0xe2a0
    tagBV *field_e2a4;                     // 0xe2a4
    tagBV *field_e2a8;                     // 0xe2a8
    tagBV *field_e2ac;                     // 0xe2ac
    tagBV *field_e2b0;                     // 0xe2b0
    char pad_e2b4[0xeabc - 0xe2b4];
    tagBV *field_eabc;                     // 0xeabc
    tagBV *field_eac0;                     // 0xeac0
    IndirMap *field_eac4;                  // 0xeac4
    char pad_eac8[0xebc4 - 0xeac8];
    unsigned field_ebc4;                   // 0xebc4
    char pad_ebc8[0xebf0 - 0xebc8];
    void **field_ebf0;                     // 0xebf0
    void *field_ebf4;                      // 0xebf4
    tagBV *field_ebf8;                     // 0xebf8
    tagBV *field_ebfc;                     // 0xebfc
    tagBV *field_ec00;                     // 0xec00
    char pad_ec04[0xec1c - 0xec04];
    void **field_ec1c;                     // 0xec1c
    char pad_ec20[0xec48 - 0xec20];
    unsigned field_ec48;                   // 0xec48
};

// A free bit vector is taken from the free list, or a new one from the pool; its pool tag is set.
static __forceinline tagBV *AllocBv(HashState *s)
{
    tagBV *bv = s->freeBvs;
    if (bv) {
        s->freeBvs = (tagBV *)bv->head;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(MEMPOOL_HASH, sizeof(tagBV));
    }
    bv->pool = MEMPOOL_HASH;
    return bv;
}

// A bucket node comes from the pool's free list; a new chunk of the pool is cut into nodes when it is
// empty. The chunk's first node is returned, the other nine are threaded onto the free list.
static __forceinline tagSBV *AllocSbv(HashState *s, int pool)
{
    tagSBV *node = s->poolFree[pool];
    if (node) {
        s->poolFree[pool] = node->next;
    } else {
        char *chunk = (char *)getmem(pool, 0xa0);
        node = (tagSBV *)chunk;
        s->poolFree[pool] = (tagSBV *)(chunk + 0x10);
        tagSBV *end = (tagSBV *)(chunk + 0x90);
        for (tagSBV *p = s->poolFree[pool]; p < end; p = p->next)
            p->next = p + 1;
        s->poolEnd[pool] = end;
        end->next = 0;
    }
    return node;
}

// The bucket of `bv` that stands for `value`: found in the sorted list or made, then its two mask
// words get the bit of the value.
static __forceinline void InsertBucketBits(HashState *s, tagBV *bv, unsigned value)
{
    unsigned base = value & 0xffffffc0;
    tagSBV *node = (tagSBV *)bv->head;
    tagSBV *prev = 0;
    while (node && node->base < base) {
        prev = node;
        node = node->next;
    }
    if (!node || node->base != base) {
        tagSBV *fresh = AllocSbv(s, bv->pool);
        fresh->base = base;
        fresh->bits1 = 0;
        fresh->bits2 = 0;
        fresh->next = node;
        if (prev)
            prev->next = fresh;
        else
            bv->head = fresh;
        node = fresh;
    }
    unsigned bit = base & 0x3f;
    node->bits1 |= g_100013b0[bit];
    node->bits2 |= g_100013b4[bit];
}

// One symbol of a hash chain: its value goes into the two bit vectors of the entry's index.
static __forceinline void HashSymbol(HashState *s, tagBV *bv1, tagBV *bv2, HshSym *sym)
{
    HshDef *d = (HshDef *)sym->field_c;
    if (d->field_c && d->field_4 && (d->field_4->field_20 & 0x400))
        return;
    InsertBucketBits(s, bv1, sym->field_20);
    do {
        InsertBucketBits(s, bv2, sym->field_20);
        sym = (HshSym *)sym->field_10;
    } while (sym);
}

// @ 0x101268a0 open 78% regalloc: the walk's inlined allocator and bucket inserts keep the pool constant and node pointers in different registers than the original, which reloads them
void __fastcall HshInit()
{
    freemem(MEMPOOL_HASH);
    HashState *s = (HashState *)(void *)tls_0;
    memset(&s->buckets[0], 0, 0x194);
    s->count = 0;
    s->field_eac4 = Allocate<13, IndirMap>();
    s->field_e288 = 0;
    s->field_e28c = -1;
    unsigned size = s->field_ebc4 * 4 + 4;
    s->field_e298 = (tagBV **)getmem(MEMPOOL_HASH, size);
    s->field_e294 = (tagBV **)getmem(MEMPOOL_HASH, size);
    s->field_e29c = (tagBV **)getmem(MEMPOOL_HASH, size);
    s->field_e2a0 = (tagBV **)getmem(MEMPOOL_HASH, size);

    tagSBVNEXTPOS pos;
    tagBV *bv = s->field_ebfc;
    unsigned id;
    while ((id = SbvNextEx(bv, &pos)) != ~0u) {
        tagBV *v = BvAllocPbv(MEMPOOL_HASH);
        v->pool = MEMPOOL_HASH;
        s->field_e294[id] = v;
        v = BvAllocPbv(MEMPOOL_HASH);
        v->pool = MEMPOOL_HASH;
        s->field_e298[id] = v;
        bv = 0;
    }

    bv = s->field_ec00;
    while ((id = SbvNextEx(bv, &pos)) != ~0u) {
        s->field_e298[id] = AllocBv(s);
        s->field_e29c[id] = AllocBv(s);
        s->field_e2a0[id] = AllocBv(s);

        HshNode *list;
        if (id < s->field_ec48)
            list = (HshNode *)s->field_ebf0[id];
        else
            list = (HshNode *)((HshNode **)s->field_ec1c)[(id - s->field_ec48) * 2];
        tagBV *v1 = s->field_e29c[id];
        tagBV *v2 = s->field_e2a0[id];
        for (HshNode *node = list; node; node = node->next) {
            HshSym *sym = node->sym;
            if (sym->field_8 == 0xc) {
                for (HshNode *alt = (HshNode *)sym->field_38; alt; alt = alt->next)
                    HashSymbol(s, v1, v2, alt->sym);
                continue;
            }
            HashSymbol(s, v1, v2, sym);
        }
        bv = 0;
    }
    if (SbvCount(s->field_ebf8) < 0x15e) {
        s->field_e2a4 = BvAllocPbv(MEMPOOL_HASH);
        s->field_e2a4->pool = MEMPOOL_HASH;
    } else {
        s->field_e2a4 = 0;
    }
    s->field_e2a8 = BvAllocPbv(MEMPOOL_HASH);
    s->field_e2a8->pool = MEMPOOL_HASH;
    s->field_e2ac = BvAllocPbv(MEMPOOL_HASH);
    s->field_e2ac->pool = MEMPOOL_HASH;
    s->field_e2b0 = BvAllocPbv(MEMPOOL_HASH);
    s->field_e2b0->pool = MEMPOOL_HASH;
    s->field_eabc = BvAllocPbv(MEMPOOL_HASH);
    s->field_eabc->pool = MEMPOOL_HASH;
    s->field_eac0 = BvAllocPbv(MEMPOOL_HASH);
    s->field_eac0->pool = MEMPOOL_HASH;
}

// The global optimiser's thread state, as the cleanup pass reads it.
struct GoptTls {
    char pad_0[0xdcb0];
    int lineStart;                       // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned short line;                 // 0xdcbc
    char pad_dcbe[0xdd00 - 0xdcbe];
    int field_dd00;                      // 0xdd00
    char pad_dd04[0xde6c - 0xdd04];
    int field_de6c;                      // 0xde6c
    char pad_de70[0x1073c - 0xde70];
    int field_1073c;                     // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int field_123f4;                     // 0x123f4
};

struct CleanBlock {
    CleanBlock *next;                    // 0x00
    CleanBlock *prev;                    // 0x04
    char pad_8[0x1c - 8];
    Tuple *marker;                       // 0x1c
    Tuple *last;                         // 0x20
};

struct tagFG {
    CleanBlock *first;                   // 0x00
    CleanBlock *last;                    // 0x04
};

struct tagFUNC {
    char pad_0[8];
    tagFG *graph;                        // 0x08
    char pad_c[0x48 - 0xc];
    int lineBase;                        // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;                      // 0xe4
};

extern int g_103e5f30;
extern int tls_index;

int InDPStubProcessing();
int MdmPutShorteningConverts();
unsigned long MapOpcode(unsigned long op);
void GoptRemove(Tuple *t);
void PogoTupRemoveBranch(Tuple *t);
void MscHandleBlockIntrinsic(Tuple *t, TupleType type);
TupleType LoptRemoveBlockMoveInitType(Tuple *t, unsigned char *flag);
tagSYM *SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long n, long off);
__int64 __fastcall sub_100ae740(__int64 value, TupleType type);

// @ 0x100a3260 open 80% layout: the original's profile-ordered blocks and its cold piece run in a different order than this build's, and the source chain keeps more values in registers
void __fastcall GoptCleanUp(tagFUNC *func)
{
    GoptTls *state = (GoptTls *)(void *)tls_0;
    tagFG *graph = func->graph;
    Tuple *end = graph->last->last;
    unsigned char changed = 0;
    state->field_de6c = 0;
    for (Tuple *t = graph->first->marker->next; t != end; t = t->next) {
        Tuple *next = t->next;
        state->line = t->line;
        if (t->line)
            state->lineStart = t->line + func->lineBase;

        unsigned op = t->opcode;
        if (op == 0x510 || op == 0x511) {
            // A copy: drop it when the two ends are the same leaf, else retype it.
            if (Tuple::CmpLeafs(t->src, t->dst) == 0 && !Tuple::QuerySideEffectHelper(t, 1)) {
                GoptRemove(t);
                continue;
            }
            unsigned bt = (t->type.bits >> 12) & 0x1f;
            if (bt == 6 || bt == 7) {
                Tuple::SetKind(t, 0xd);
                if (Tuple::HasVolatile(t))
                    t->opcode = MapOpcode(0x527);
                else
                    t->opcode = MapOpcode(0x525);
                continue;
            }
            if (state->field_1073c && t->reg && *(unsigned *)((char *)t->reg + 4) == 0x13)
                PogoTupRemoveBranch(t);
        }

        if (t->flags & 1) {
            // ---- the source operands ----
            Tuple *src = t->src;
            while (src) {
                Tuple *srcNext = src->next;
                unsigned type = 0;
                src->operandFlags &= 0xfffdffff;
                unsigned char k = src->kind;
                if (k == 7) {
                    if (t->get_kind() == 0xc && t->opcode != 0x514 && !Tuple::IsShiftOp(t)) {
                        type = t->type.bits;
                        __int64 v = sub_100ae740(*(__int64 *)&src->field_28, t->type);
                        src->field_28 = (int)v;
                        src->field_2c = (int)(v >> 32);
                        type ^= src->type.bits;
                        type &= 0x1ffff;
                        src->type.bits ^= type;
                    } else {
                        type = src->type.bits;
                        __int64 v = sub_100ae740(*(__int64 *)&src->field_28, src->type);
                        src->field_28 = (int)v;
                        src->field_2c = (int)(v >> 32);
                        type ^= src->type.bits;
                        type &= 0x1ffff;
                        src->type.bits ^= type;
                    }
                    src = srcNext;
                    continue;
                }
                if (((1u << k) & 6) != 0) {
                    if (t->get_kind() == 0xc && !(src->operandFlags & 0x80) && t->opcode != 0x514
                        && t->opcode != 0x51d && !Tuple::IsShiftOp(t)) {
                        type = t->type.bits;
                        type ^= src->type.bits;
                        type &= 0x1ffff;
                        src->type.bits ^= type;
                    } else {
                        type = src->type.bits;
                    }
                } else {
                    if (((1u << k) & 0x60) != 0 && t->get_kind() == 0xc && t->opcode != 0x514
                        && !Tuple::IsShiftOp(t)) {
                        if (t->src->next == src)
                            type = t->type.bits;
                        else
                            type = src->type.bits;
                        unsigned char bt = (t->type.bits >> 12) & 0x1f;
                        unsigned ntype = bt << 12;
                        type ^= src->type.bits;
                        type &= 0x1f000;
                        src->type.bits ^= type;
                        (void)ntype;
                    }
                }

                // A register operand whose symbol has a definition: the type has to fit.
                Tuple *reg = (Tuple *)src->reg;
                if (src->kind == 1 && reg && src->sym->field_8 == 3 && *(void **)((char *)src->sym + 0x18)) {
                    if (*(unsigned short *)((char *)reg + 8) != src->kind) {
                        if ((src->type.bits & 0xfff) < *(unsigned *)((char *)reg + 0x24)) {
                            if (MdmPutShorteningConverts()) {
                                Tuple *def = *(Tuple **)((char *)src->sym + 0x18);
                                Tuple *made = Tuple::MakeTmpUnary(0x514, src->type, def->dst,
                                                                  Tuple::InsertBefore, t);
                                Tuple::ReplaceSrc(t, src, made->dst);
                                src = srcNext;
                                continue;
                            }
                        }
                    }
                }

                if (!((TupleType *)&src->field_24)->IsCompatibleWith(src->type)) {
                    src->field_24 = (int)SymMakeEquiv((tagSYM *)src->field_24, (tagSYM *)src->field_24,
                                                     *(TupleType *)&type, type & 0xfff, 0);
                }
                src = srcNext;
            }

            // ---- the destination operands ----
            Tuple *dst = t->dst;
            while (dst) {
                dst->operandFlags &= 0xfffdffff;
                if (dst->kind == 2) {
                    TupleType *sym = (TupleType *)dst->field_24;
                    if (*(int *)((char *)sym + 0x1c) && !sym->IsCompatibleWith(dst->type)) {
                        dst->field_24 = (int)SymMakeEquiv((tagSYM *)dst->field_24, (tagSYM *)dst->field_24,
                                                         dst->type, dst->type.bits & 0xfff, 0);
                    }
                }
                dst = dst->next;
            }
        }

        if (t->opcode == 0x577 && (t->type.bits & 0x1f000) == 0x5000 && t->src) {
            // A float conversion of a defined operand: rebuild it from the definition's source.
            Tuple *s = t->src;
            unsigned char k = s->kind;
            Tuple *sym = (Tuple *)s->field_24;
            if (((1u << k) & 6) && *(void **)((char *)sym + 0x18)) {
                Tuple *def = (Tuple *)*(void **)((char *)sym + 0x18);
                if (def->opcode == 0x510) {
                    Tuple *v = def->src;
                    unsigned bits = (v->type.bits & 0xfffe2fff) | 0x2000;
                    if (v->kind == 2)
                        v->field_24 = (int)SymMakeEquiv((tagSYM *)v->field_24, (tagSYM *)v->field_24,
                                                       *(TupleType *)&bits, bits & 0xfff, 0);
                    v->type.bits = bits;
                    Tuple *made = Tuple::MakeTmpUnary(0x510, *(TupleType *)&bits, v,
                                                      Tuple::InsertBefore, t);
                    Tuple::ReplaceSrc(t, t->src, made->dst);
                    t->type.bits = bits;
                    GoptRemove(def);
                }
            }
        }

        if (g_103e5f30 && !state->field_dd00 && t->kind == 0x12) {
            if (t->intrinNum == 0xba4) {
                Tuple::SetKind(t, 0xe);
                t->opcode = MapOpcode(0x545);
            }
        }

        if (t->kind == 0x10) {
            Tuple *dst = t->dst;
            if (dst && (((1u << dst->kind) & 6) == 0 || !*(void **)((char *)dst->sym + 0x18))) {
                TupleType type = dst->type;
                Tuple *tmp = Tuple::MakeTmpReg(type);
                Tuple *un = Tuple::MakeUnary(0x510, type, dst, tmp, Tuple::InsertAfter, t);
                Tuple::ReplaceDst(t, dst, un);
                *(Tuple **)((char *)tmp->sym + 0x18) = t;
                if (t->flags & 0x80)
                    *(unsigned char *)((char *)tmp->sym + 0xa) |= 0x40;
            }
        } else if (t->kind == 0x12) {
            unsigned num = t->intrinNum;
            if (num <= 0xd8) {
                if (num == 0xac) {
                    unsigned char flag = 0;
                    TupleType ty = LoptRemoveBlockMoveInitType(t, &flag);
                    if (!flag) {
                        t->intrinNum = 0x96;
                        MscHandleBlockIntrinsic(t, ty);
                    }
                } else if (num == 0xad) {
                    unsigned char flag = 0;
                    TupleType ty = LoptRemoveBlockMoveInitType(t, &flag);
                    if (!flag) {
                        *(unsigned char *)((char *)t + 0x4b) = 1;
                        t->intrinNum = 0x97;
                        MscHandleBlockIntrinsic(t, ty);
                    }
                } else if (num == 0xd8) {
                    changed = 1;
                }
            }
        }

        if (state->field_123f4 != 0 || InDPStubProcessing())
            continue;
        unsigned op2 = t->opcode;
        if (op2 == 0x535) {
            Tuple *n = t->next;
            if (n->opcode != 0x534)
                continue;
        } else if (op2 == 0x534) {
            Tuple *n = t->next;
            if (n->opcode != 0x535)
                continue;
        } else {
            continue;
        }
        Tuple *n = t->next;
        if (!TupleType::EquivType(t->type, n->type))
            continue;
        if (Tuple::CmpLeafs(t->src, n->src))
            continue;
        if (Tuple::CmpLeafs(t->src->next, n->src->next))
            continue;
        Tuple *d2;
        Tuple *d1;
        if (t->opcode != 0x535) {
            d1 = t->dst;
            d2 = n->dst;
        } else {
            d1 = n->dst;
            d2 = t->dst;
        }
        if (((1u << d2->kind) & 6) && *(void **)((char *)d2->sym + 0x18)) {
            Tuple::ChangeSDSUtoSDMU(*(Tuple **)((char *)d2->sym + 0x18));
        } else {
            *(unsigned char *)((char *)d2->sym + 0xb) |= 4;
        }
        if (((1u << d1->kind) & 6) && *(void **)((char *)d1->sym + 0x18)) {
            Tuple::ChangeSDSUtoSDMU(*(Tuple **)((char *)d1->sym + 0x18));
        } else {
            *(unsigned char *)((char *)d1->sym + 0xb) |= 4;
        }
        t->opcode = MapOpcode(0x536);
        t->dst = d2;
        d2->next = d1;
        d1->next = 0;
        Tuple *tn = t->next;
        next = tn->next;
        tn->dst = 0;
        Tuple::Remove(tn, 0);
    }
    if (!changed)
        func->flags &= 0xffffefff;
}

