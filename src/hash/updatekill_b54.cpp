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

// The same, inlined. (`Place` numbers the places that call an inlined helper, so that each one can have
// its own profile counts.)
template<int Place> static __forceinline unsigned long NextBit(tagBV *bv, tagSBVNEXTPOS *pos)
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
    unsigned long word, base, bit, next;
    if ((unsigned long)pos->remaining) {
        base = 0;
        word = (unsigned long)pos->remaining;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    if (_BitScanForward(&bit, word)) {
        bit += base;
        next = pos->node->firstBit + bit;
        pos->remaining &= BIT_clear_masks[next & 63];
    } else
        next = ~0UL;
    return next;
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
template<int Place> static __forceinline tagSBV *AllocateNode(tagBV *bv)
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
// The do / while (0) gives both loops one common end, as the original's jumps show it.
template<int Place> static __forceinline void Or(tagBV *dst, tagBV *src, bool many)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    do {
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
                p->bits |= s->bits;
                s = s->next;
            }
            link = &p->next;
            p = *link;
        } while (p);
        while (s) {
            tagSBV *node = many ? AllocateNode<1>(dst) : SbvAlloc(dst);
            node->firstBit = s->firstBit;
            node->bits = s->bits;
            *link = node;
            s = s->next;
            link = &node->next;
        }
    } while (0);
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
            BitWord old = p->bits, merged = old | s->bits;
            p->bits = merged;
            changed |= (merged ^ old) != 0;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    if (s) {
        changed = 1;
        do {
            tagSBV *node = AllocateNode<0>(dst);
            node->firstBit = s->firstBit;
            node->bits = s->bits;
            *link = node;
            s = s->next;
            link = &node->next;
        } while (s);
    }
    return changed;
}

static __forceinline tagPASBVPAIR *FindPair(tagPASBVPAIR *list, unsigned pas)
{
    for (; list && list->index != pas; list = list->next)
        ;
    return list;
}

// ItfAddBvToPasBvPairs, inlined.
static __forceinline tagPASBVPAIR *AddToPairs(tagPASBVPAIR *list, unsigned pas, tagBV *bv)
{
    tagPASBVPAIR *pair = FindPair(list, pas);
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

static __forceinline PasNode *FindPas(tagSYM *sym)
{
    PasNode *node = tls_0.state.pasOfSym[sym->offset & 0x3ff];
    for (; node && node->sym != sym; node = node->next)
        ;
    return node;
}
static __forceinline unsigned PasOfSym(tagSYM *sym)
{
    PasNode *node = FindPas(sym);
    return node ? node->pas : 0;
}

static __forceinline tagBV *SymbolsOf(HashState *state, unsigned pas)
{
    tagBV **vectors = state->symbolsOfPas;
    __assume(vectors != 0);
    return vectors[pas];
}

static __forceinline tagBV *KillsOfValue(HashState *state, unsigned long value)
{
    tagBV **vectors = state->killsOfValues;
    __assume(vectors != 0);
    return vectors[value];
}

static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->offset + b->size && b->offset < a->size + a->offset;
}

// Stand-ins for the two functions of itf.obj: with a body in this file c2 knows which registers they leave alone.
__declspec(noinline) int ItfIsTooBigPasIndex(unsigned index)
{
    return tls_0.state.manySymbols >= index;
}
__declspec(noinline) tagPASBVPAIR *ItfAddBvToPasBvPairs(tagPASBVPAIR *list, unsigned pas, tagBV *bv, tagMEMPOOL pool)
{
    return AddToPairs(list, pas, bv);
}

// @ 0x10138eb0 forced 0,1,2,3,4,5,6,23,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,7,24,25,26,27,83,84,85,86,87,88,89,90,91,92,93,96,97,98,99,100,101,102,103,104,105,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,56,52,53,54,55,49,50,48,51,57,58,59,60,63,64,65,66,61,62,67,68,69,70,71,72,73,74,75,110,111,112,113,76,77,78,114,115,94,95,106,107,108,109,121,79,80,81,128,129,123,140,116,117,118,119,120,126,127,82,130,168,124,125,132,133,134,135,136,139,122,151,141,142,143,144,145,146,147,148,149,150,137,138,153,154,155,156,157,158,159,160,161,162,164,165,163,152,169,166,167,131/170,171,172,173,174,175,176,177,178,179; frame align on; counts entry=505572000 fill @3=183025000 @4=322547000 L4#1=55658000/331558000 @1=322547000 @2=64669000 L9#1=134927000/370645000 L9#2=370098000/547000 L28#1=120039000/385533000 L29#1=14888000/370645000 L30#1=297517000/73128000 L44#1=0/297517000 L44#2=296442000/1075000 L63#1=1802000/118237000 L63#2=0/118237000 L63#3=107602000/10635000 L65#1=6000/12431000 @263=0 @264=12431000 @261=12431000 @262=44773000 L33#1=38024000/35104000 L35#1=0/52018000 @123=0 @124=52018000 L38#1=610165000/129636000 @121=52018000 @122=687783000 L33#2=13994000/21110000 L44#3=1044000/31000 @155=0 @156=31000 L46#1=27000/85000 @153=31000 @154=81000 L11#1=547000/547000 L13#1=419000/128000 L19#1=241000/306000 L21#1=547000/0 L10#1=547000/547000 L49#1=9000/18000 L49#2=18000/0 L52#1=0/27000 @199=0 @200=27000 L55#1=54000/54000 @197=27000 @198=81000 L11#2=547000/0; cse L39#4 off; slot @0 -40; slot @1 -44; slot @3 -28; slot @4 -32; slot @6 -32; slot @7 -24; slot @8 -28; slot @9 -32; slot @10 -36; slot @11 -20; slot @12 -20; slot @13 -20; slot @14 -16; slot @15 -32; slot @18 -28; slot @19 -20; slot @20 -24; slot @22 -36; slot @25 -16; prio _p$1#3 2; prio _pas$1#1 77; prio _s$1#3 84; prio _base$1#4 85; prio _bit$1#4 87; prio _node$1#8 89; prio _word$1#3 90; prio _pos$3 91; prio _base$1#8 92; prio s2527 93; prio _pos$7 94; prio _pos$4 110; prio t2193 113; prio _base$1#7 114; prio t2221 170; reg _old$1#1 edx; reg _old$2#1 esi; reg _pos$7#1 edi; reg _pos$5#1 esi; reg t2202#1 ecx; reg _leaf$1#1 ebx; reg _pas$1#2 esi; lines docs/forced/10138eb0.txt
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
    // The definition's arm stands last: its loop then ends the function, as in the original.
    if (!base->definition) {
        if (tagHASHENTRY *entry = base->entry) {
            if (entry->opcode == 0x4fe) {
                unsigned pas = entry->src->next->offset;
                HashState *state = &tls_0.state;
                if (tls_0.state.massive && pas <= state->manySymbols) {
                    tls_0.state.pending = AddToPairs(state->pending, pas, sym->killVector);
                } else if (SymbolsOf(state, pas)) {
                    for (unsigned long bit = NextBit<1>(SymbolsOf(state, pas), &pos); bit != ~0UL;
                         bit = NextBit<2>(0, &pos)) {
                        if (KillsOfValue(state, bit))
                            Or<1>(state->killsOfValues[bit], sym->killVector, false);
                        Or<2>(state->kills[bit], sym->killVector, true);
                    }
                }
            } else if (entry->opcode == 0x545
                       || (entry->opcode == 0x553 && (Intrin_attrs[entry->src->offset].flags & 0x100000000))) {
                for (Leaf *leaf = entry->src; leaf; leaf = leaf->next) {
                    if (leaf->kind != 0xb)
                        continue;
                    unsigned pas = leaf->pas;
                    if (tls_0.state.massive && ItfIsTooBigPasIndex(pas)) {
                        tls_0.state.pending =
                            ItfAddBvToPasBvPairs(tls_0.state.pending, pas, sym->killVector, MEMPOOL_12);
                    } else if (tagBV *symbols = SymbolsOf(State(), pas)) {
                        for (unsigned long bit = SbvNextEx(symbols, &pos); bit != ~0UL;
                             bit = SbvNextEx(0, &pos)) {
                            if (tls_0.state.killsOfValues[bit])
                                SbvOr(tls_0.state.killsOfValues[bit], sym->killVector);
                            SbvOr(State()->kills[bit], sym->killVector);
                        }
                    }
                }
            }
        }
    } else if (base->kind == 7 || base->kind == 8 || (base->field_9 & 2)) {
        unsigned pas = PasOfSym(base->definition);
        if (SymbolsOf(State(), pas)) {
            for (unsigned long bit = SbvNextEx(SymbolsOf(State(), pas), &pos); bit != ~0UL;
                 bit = NextBit<0>(0, &pos))
                Or<0>(tls_0.state.kills[bit], sym->killVector, false);
        }
    }
}
