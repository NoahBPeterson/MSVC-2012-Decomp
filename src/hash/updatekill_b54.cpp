// build: ltcg
// Carries a change of a symbol's kill vector on to everything that depends on the symbol (hash.obj).
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

// Sparse vectors, as in src/bitvect/storage.h.
typedef unsigned __int64 BitWord;
enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_12 = 12 };
char *getmem(unsigned pool, unsigned bytes);

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
struct tagPASBVPAIR {
    unsigned index;                 // 0x00
    tagBV *data;                    // 0x04
    tagPASBVPAIR *next;             // 0x08
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

struct tagSYM;
struct Leaf {
    char field_0[4];
    Leaf *next;                                     // 0x4
    char field_8[4];
    unsigned char kind;                             // 0xc: 0xb an alias class
    char field_d[0x17];
    unsigned pas;                                   // 0x24
    int offset;                                     // 0x28: of an intrinsic's name: its number
};
struct tagHASHENTRY {
    tagHASHENTRY *next;
    unsigned long opcode;                           // 0x4
    unsigned type;                                  // 0x8
    Leaf *src;                                      // 0xc
};
struct KillNode {
    KillNode *next;
    KillNode *nextKiller;                           // 0x4
    tagSYM *sym;                                    // 0x8
    tagSYM *owner;                                  // 0xc
};
struct tagSYM {
    unsigned type;
    tagSYM *definition;                             // 0x4
    unsigned char kind;                             // 0x8
    unsigned char field_9;
    char field_a[2];
    tagSYM *base;                                   // 0xc: the symbol this one is a piece of
    tagSYM *nextPiece;                              // 0x10
    char field_14[8];
    tagHASHENTRY *entry;                            // 0x1c
    unsigned id;                                    // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[0x14];
    KillNode *killedBy;                             // 0x40
    char field_44[4];
    tagBV *killVector;                              // 0x48
};
// The alias class of a symbol.
struct PasNode {
    PasNode *next;
    tagSYM *sym;
    int field_8;
    unsigned pas;                                   // 0xc
};
struct tagINTR_INFO {
    unsigned __int64 flags;
    char field_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const BitWord BIT_clear_masks[];

// The compiler's per-thread state, which starts 8 bytes into the thread's block.
struct HashState {
    char field_0[0x448];
    VectorPools pools;                              // 0x448
    char field_67c[0x850 - 0x67c];
    PasNode *pasOfSym[0x400];                       // 0x850
    char field_1850[0xe28c - 0x1850];
    tagBV **killsOfValues;                          // 0xe28c
    tagBV **kills;                                  // 0xe290: the kill vector of each symbol, by number
    char field_e294[0xeaac - 0xe294];
    tagPASBVPAIR *pending;                          // 0xeaac: what HshInjectMassiveData adds later
    int massive;                                    // 0xeab0
    char field_eab4[0xebc0 - 0xeab4];
    tagBV **symbolsOfPas;                           // 0xebc0
    char field_ebc4[0xec44 - 0xebc4];
    unsigned manySymbols;                           // 0xec44
};
__declspec(thread) struct {
    char field_0[8];
    HashState state;
} tls_0;
static __forceinline HashState *State()
{
    HashState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

void SbvOr(tagBV *dst, tagBV *src);
unsigned char SbvOrWithChange(tagBV *dst, tagBV *src);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvSetBit(tagBV *bv, unsigned long bit);
tagSBV *SbvAlloc(tagBV *bv);
tagBV *BvAllocPbv(tagMEMPOOL pool);
int ItfIsTooBigPasIndex(unsigned index);
tagPASBVPAIR *ItfAddBvToPasBvPairs(tagPASBVPAIR *list, unsigned pas, tagBV *bv, tagMEMPOOL pool);

// SbvNextEx (bitvect.obj, bitvect/iterate.cpp) as the whole program's build sees it: it does not keep `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}

// SbvNextEx, inlined where a vector is started.
static __forceinline unsigned long FirstBit(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}

// SbvNextEx for a vector that is already being read.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long word, base, bit;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    if (_BitScanForward(&bit, word))
        bit += base;
    else
        bit = ~0UL;
    if (bit == ~0UL)
        return ~0UL;
    bit += pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = State()->pools.first[pool];
    if (node) {
        State()->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        State()->pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        State()->pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->bits = 0;
    node->next = 0;
    return node;
}

// SbvOr, inlined. The nodes after the last one of `dst` come from the free list directly where `many`.
static __forceinline void Or(tagBV *dst, tagBV *src, bool many)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = SbvAlloc(dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    while (s) {
        tagSBV *node = many ? AllocateNode(dst) : SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

// SbvOrWithChange, inlined.
static __forceinline int OrWithChange(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return dst->head != 0;
    }
    int changed = 0;
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            break;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = SbvAlloc(dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            BitWord old = p->bits;
            p->bits |= s->bits;
            changed |= (old ^ p->bits) != 0;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    if (s) {
        changed = 1;
        do {
            tagSBV *node = AllocateNode(dst);
            node->firstBit = s->firstBit;
            node->bits = s->bits;
            *link = node;
            s = s->next;
            link = &node->next;
        } while (s);
    }
    return changed;
}

// ItfAddBvToPasBvPairs, inlined.
static __forceinline tagPASBVPAIR *AddToPairs(tagPASBVPAIR *list, unsigned pas, tagBV *bv)
{
    tagPASBVPAIR *pair;
    for (pair = list; pair; pair = pair->next)
        if (pair->index == pas)
            break;
    if (!pair) {
        pair = (tagPASBVPAIR *)getmem(8, sizeof(tagPASBVPAIR));
        pair->index = pas;
        pair->next = list;
        tagBV *data = BvAllocPbv(MEMPOOL_8);
        data->pool = 8;
        pair->data = data;
        SbvCopy(data, bv);
        return pair;
    }
    SbvOr(pair->data, bv);
    return list;
}

static __forceinline unsigned PasOfSym(tagSYM *sym)
{
    PasNode *node;
    for (node = tls_0.state.pasOfSym[sym->offset & 0x3ff]; node; node = node->next)
        if (node->sym == sym)
            break;
    return node ? node->pas : 0;
}

static __forceinline tagBV *SymbolsOf(unsigned pas)
{
    tagBV **vectors = tls_0.state.symbolsOfPas;
    __assume(vectors != 0);
    return vectors[pas];
}

static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->offset + b->size && b->offset < a->size + a->offset;
}

// The original is compiled for speed: its profile says it is hot.
#pragma optimize("t", on)
// @ 0x10138eb0 open 83% regalloc: whole body with the same calls inlined; with `frame align on; counts entry=1000 fill` 89% of the instructions agree. Without the profile c2 merges the two copies of the next-bit code and chooses other registers for the merged lists
void HshUpdateKillVectors(tagSYM *sym)
{
    for (KillNode *n = sym->killedBy; n; n = n->nextKiller) {
        tagSYM *owner = n->owner;
        if (OrWithChange(owner->killVector, sym->killVector))
            HshUpdateKillVectors(owner);
    }

    tagSYM *base = sym->base;
    if (base->entry && base->base->nextPiece) {
        for (tagSYM *piece = base; piece; piece = piece->nextPiece) {
            if (piece == sym || !Overlap(piece, sym))
                continue;
            if (!piece->killVector) {
                tagBV *bv = BvAllocPbv(MEMPOOL_12);
                bv->pool = MEMPOOL_12;
                piece->killVector = bv;
                SbvSetBit(bv, piece->id);
            }
            if (SbvOrWithChange(piece->killVector, sym->killVector))
                HshUpdateKillVectors(piece);
            if (SbvOrWithChange(sym->killVector, piece->killVector))
                HshUpdateKillVectors(sym);
        }
    }

    tagSBVNEXTPOS pos;
    if (base->definition) {
        if (base->kind == 7 || base->kind == 8 || (base->field_9 & 2)) {
            unsigned pas = PasOfSym(base->definition);
            if (SymbolsOf(pas)) {
                for (unsigned long bit = SbvNextEx(SymbolsOf(pas), &pos); bit != ~0UL; bit = NextBit(&pos))
                    Or(tls_0.state.kills[bit], sym->killVector, false);
            }
        }
        return;
    }
    tagHASHENTRY *entry = base->entry;
    if (!entry)
        return;
    if (entry->opcode == 0x4fe) {
        unsigned pas = entry->src->next->offset;
        if (State()->massive && pas <= State()->manySymbols) {
            tls_0.state.pending = AddToPairs(State()->pending, pas, sym->killVector);
        } else if (State()->symbolsOfPas[pas]) {
            for (unsigned long bit = FirstBit(State()->symbolsOfPas[pas], &pos); bit != ~0UL; bit = NextBit(&pos)) {
                if (State()->killsOfValues[bit])
                    Or(State()->killsOfValues[bit], sym->killVector, false);
                Or(State()->kills[bit], sym->killVector, true);
            }
        }
    } else if (entry->opcode == 0x545
               || (entry->opcode == 0x553 && (Intrin_attrs[entry->src->offset].flags & 0x100000000))) {
        for (Leaf *leaf = entry->src; leaf; leaf = leaf->next) {
            if (leaf->kind != 0xb)
                continue;
            unsigned pas = leaf->pas;
            if (tls_0.state.massive && ItfIsTooBigPasIndex(pas)) {
                tls_0.state.pending = ItfAddBvToPasBvPairs(tls_0.state.pending, pas, sym->killVector, MEMPOOL_12);
            } else if (SymbolsOf(pas)) {
                for (unsigned long bit = SbvNextEx(SymbolsOf(pas), &pos); bit != ~0UL;
                     bit = SbvNextEx(0, &pos)) {
                    if (tls_0.state.killsOfValues[bit])
                        SbvOr(tls_0.state.killsOfValues[bit], sym->killVector);
                    SbvOr(tls_0.state.kills[bit], sym->killVector);
                }
            }
        }
    }
}
