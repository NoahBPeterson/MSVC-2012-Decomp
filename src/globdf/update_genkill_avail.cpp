// build: ltcg /O2
// GdfUpdateGenKillForAvail (globdf.obj): one instruction's part in the available-expressions sets of its block. What the
// operands it writes kill goes from the "generated" set into "killed" and "altered"; then its own values are generated.
// The layouts are the field offsets read off c2.dll 17.00.61030; the sparse bit-vector steps that the original has in
// line are the library's (src/bitvect).

#include "accessors.h"
CHECKED_READ(assignKind)
CHECKED_READ(kind)
CHECKED_READ(storage)
CHECKED_READ(opcode)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
struct ThreadBlock {
    char field_0[0x450];
    VectorPools pools;                     // 0x450
    char field_684[0xdd64 - 0x684];
    tagBV *generated;                      // 0xdd64: the values that are available at the end of the block
    tagBV *killed;                         // 0xdd68: killed and not computed again
    tagBV *altered;                        // 0xdd6c: killed somewhere in the block
    char field_dd70[0xde4c - 0xdd70];
    unsigned generation;                   // 0xde4c: one number for each instruction
    char field_de50[0xe298 - 0xde50];
    tagBV **aliasSets;                     // 0xe298: the symbols that a set of memory locations covers
    char field_e29c[0xe2b0 - 0xe29c];
    tagBV *killedByCalls;                  // 0xe2b0
    char field_e2b4[0x13000 - 0xe2b4];
};
__declspec(thread) ThreadBlock tls_0;

// The state is asked for anew at each use, as an accessor would.
static __forceinline ThreadBlock *State()
{
    ThreadBlock *state = &tls_0;
    __assume(state != 0);
    return state;
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

enum { OP_ASSIGN = 0x510, OP_CALL = 0x548 };
enum { ASSIGN_COPY = 1, ASSIGN_NONE = 0x12 };    // Tuple::assignKind
enum { KIND_REG = 1, KIND_SYM = 2, KIND_INDIR = 6, KIND_PAS_A = 0xa, KIND_PAS = 0xb, KIND_CALL = 0x14 };
enum { MASK_SYMBOLS = 6 };                       // KIND_REG and KIND_SYM, as 1 << kind

struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;                         // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct ValueUse {
    ValueUse *next;
    tagSYM *sym;
};

struct tagSYM {
    TupleType type;                        // 0x00
    char field_4[4];
    unsigned char storage;                 // 0x08
    unsigned char field_9;
    char field_a[2];
    tagSYM *overlaps;                      // 0x0c: the first of the symbols that share this one's storage
    tagSYM *nextOverlap;                   // 0x10
    char field_14[4];
    Tuple *definition;                     // 0x18
    void *value;                           // 0x1c: the hash entry
    unsigned long number;                  // 0x20: its bit in the vectors
    int size;                              // 0x24
    int offset;                            // 0x28
    char field_2c[0xe];
    unsigned short flags;                  // 0x3a
    char field_3c[8];
    ValueUse *uses;                        // 0x44
    tagBV *expressions;                    // 0x48: the expressions that read this symbol
    tagBV *assignments;                    // 0x4c
    unsigned generation;                   // 0x50: when it was killed last
};

class Tuple {
public:
    void *vtable;                          // 0x00
    Tuple *next;                           // 0x04
    unsigned long opcode;                  // 0x08
    unsigned char kind;                    // 0x0c
    char field_d[3];
    TupleType type;                        // 0x10
    char field_14[0x10];
    union {
        tagSYM *sym;                       // 0x24
        int locations;                     // 0x24, KIND_PAS: the index of the set
        struct {
            char field_24;
            unsigned char assignKind;      // 0x25, an instruction
        };
    };
    int aliasSet;                          // 0x28, KIND_INDIR
    tagSYM *loadedSym;                     // 0x2c, OP_ASSIGN: the symbol that stands for the memory read
    Tuple *src;                            // 0x30
    Tuple *dst;                            // 0x34
};

char *__fastcall getmem(unsigned pool, unsigned size);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
void __fastcall GdfKillExpr(tagSYM *sym, tagSYM *parent);
void __fastcall GdfKillAssigns(tagSYM *sym, tagSYM *parent);
void __fastcall GdfKillAliasesSym(tagSYM *sym);
bool __fastcall GoptIsCompromisedExpression(Tuple *t);

// ---- sparse bit vectors: the callees' bodies as in src/bitvect, which the link-time build of the original knew ----

__declspec(noinline) tagSBV *__fastcall SbvAlloc(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_0.pools.first[pool];
    if (node) {
        tls_0.pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_0.pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

template <int Site>
static __forceinline tagSBV *SbvAllocInl(tagBV *bv)
{
    int nodePool = bv->pool;
    tagSBV *fresh = State()->pools.first[nodePool];
    if (fresh) {
        State()->pools.first[nodePool] = fresh->next;
    } else {
        fresh = (tagSBV *)getmem(nodePool, 10 * sizeof(tagSBV));
        tagSBV *end = fresh + 9;
        tagSBV *item = fresh + 1;
        State()->pools.first[nodePool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        State()->pools.last[nodePool] = end;
        end->next = 0;
    }
    fresh->firstBit = 0;
    fresh->next = 0;
    fresh->bits = 0;
    return fresh;
}

// The original has the allocation in line at some sites and as a call at others.
template <int Site>
struct AllocInline {
    static __forceinline tagSBV *alloc(tagBV *bv) { return SbvAllocInl<Site>(bv); }
};
struct AllocCalled {
    static __forceinline tagSBV *alloc(tagBV *bv) { return SbvAlloc(bv); }
};

__declspec(noinline) tagSBV *__fastcall SbvAddNode(tagBV *bv, tagSBV *prev)
{
    tagSBV *node = SbvAlloc(bv);
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

__declspec(noinline) void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node)
{
    int pool = bv->pool;
    tagSBV *prev = bv->head;
    while (prev && prev->next != node)
        prev = prev->next;
    if (prev)
        prev->next = node->next;
    else
        bv->head = node->next;

    node->next = 0;
    if (tls_0.pools.first[pool])
        tls_0.pools.last[pool]->next = node;
    else
        tls_0.pools.first[pool] = node;
    tls_0.pools.last[pool] = node;
}

__declspec(noinline) void __fastcall SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_0.pools.first[pool])
            tls_0.pools.last[pool]->next = bv->head;
        else
            tls_0.pools.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_0.pools.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

__declspec(noinline) void __fastcall SbvCopy(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = SbvAddNode(dst, prev);
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

template <int Site>
static __forceinline void SbvCopyInl(tagBV *dst, tagBV *src)
{
    tagSBV *from = src->head;
    tagSBV *to = dst->head;
    tagSBV *newest = to;
    while (from) {
        if (to) {
            newest = to;
            to = to->next;
        } else {
            tagSBV *fresh = SbvAllocInl<10 + Site>(dst);
            if (newest) {
                fresh->next = newest->next;
                newest->next = fresh;
            } else {
                fresh->next = dst->head;
                dst->head = fresh;
            }
            newest = fresh;
        }
        newest->firstBit = from->firstBit;
        newest->bits = from->bits;
        from = from->next;
    }
    while (to) {
        tagSBV *next = to->next;
        SbvFreeNode(dst, to);
        to = next;
    }
}
template <int Site>
struct CopyInline {
    static __forceinline void copy(tagBV *dst, tagBV *src) { SbvCopyInl<Site>(dst, src); }
};
struct CopyCalled {
    static __forceinline void copy(tagBV *dst, tagBV *src) { SbvCopy(dst, src); }
};

template <int Site, class Alloc>
static __forceinline tagSBV *SbvGetOrAddNodeInl(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = Alloc::alloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

__declspec(noinline) tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit)
{
    return SbvGetOrAddNodeInl<0, AllocCalled>(bv, bit);
}

// The node that holds the bit, or 0.
template <int Site>
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

template <int Site>
static __forceinline void SbvClrBitInl(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode<Site>(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

__declspec(noinline) void __fastcall SbvClrBit(tagBV *bv, unsigned long bit)
{
    SbvClrBitInl<0>(bv, bit);
}

template <int Site>
static __forceinline unsigned char SbvTestBitInl(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode<Site>(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    return SbvTestBitInl<0>(bv, bit);
}

template <int Site>
static __forceinline void SbvMinusInl(tagBV *dst, tagBV *src)
{
    tagSBV *removed = src->head;
    tagSBV *kept = dst->head;
    while (kept && removed) {
        unsigned long removedBase = removed->firstBit;
        unsigned long keptBase = kept->firstBit;
        if (keptBase < removedBase) {
            kept = kept->next;
        } else if (keptBase > removedBase) {
            removed = removed->next;
        } else {
            kept->bits &= ~removed->bits;
            removed = removed->next;
            if (!kept->bits) {
                tagSBV *emptied = kept;
                kept = kept->next;
                SbvFreeNode(dst, emptied);
            } else {
                kept = kept->next;
            }
        }
    }
}

template <int Site, class Alloc, class Copy>
static __forceinline void SbvOrInl(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        Copy::copy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *entry = *link;
    tagSBV *added = src->head;
    do {
        if (!added)
            return;
        unsigned long base = added->firstBit;
        unsigned long entryBase = entry->firstBit;
        if (entryBase >= base) {
            if (entryBase > base) {
                tagSBV *made = Alloc::alloc(dst);
                made->next = entry;
                made->firstBit = base;
                *link = made;
                entry = made;
            }
            entry->bits |= added->bits;
            added = added->next;
        }
        link = &entry->next;
        entry = *link;
    } while (entry);
    while (added) {
        tagSBV *made = SbvAlloc(dst);
        made->firstBit = added->firstBit;
        made->bits = added->bits;
        *link = made;
        added = added->next;
        link = &made->next;
    }
}

__declspec(noinline) void __fastcall SbvMinus(tagBV *dst, tagBV *src)
{
    SbvMinusInl<0>(dst, src);
}

__declspec(noinline) void __fastcall SbvOr(tagBV *dst, tagBV *src)
{
    SbvOrInl<0, AllocCalled, CopyCalled>(dst, src);
}

template <int Site, class Alloc>
static __forceinline void SbvSetBitInl(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNodeInl<Site, Alloc>(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

__declspec(noinline) void __fastcall SbvSetBit(tagBV *bv, unsigned long bit)
{
    SbvSetBitInl<0, AllocCalled>(bv, bit);
}

// ---- the steps of the optimiser that the original has in line ----

static __forceinline int IsSymRef(Tuple *t)
{
    int mask = 1 << t->kind;
    mask &= MASK_SYMBOLS;
    return mask;
}

// sym is generated here, and no longer killed.
template <int Site, class Alloc>
static __forceinline void GenSym(tagSYM *sym)
{
    unsigned long bit = sym->number;
    SbvSetBitInl<Site, Alloc>(State()->generated, bit);
    SbvClrBitInl<Site>(State()->killed, bit);
}

// Every value of a set is killed.
static __forceinline void KillSet(tagBV *set)
{
    SbvOr(State()->altered, set);
    SbvOr(State()->killed, set);
    SbvMinus(State()->generated, set);
}

static __forceinline int IsStorage(tagSYM *sym, unsigned char storage)
{
    __assume(sym != 0);
    return sym->storage == storage;
}

static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    if (a->offset >= b->size + b->offset)
        return 0;
    if (b->offset >= a->size + a->offset)
        return 0;
    return 1;
}

static __forceinline void GdfKillExprInl(tagSYM *sym, tagSYM *parent)
{
    if (sym->generation == State()->generation)
        return;
    if (sym->expressions) {
        SbvOrInl<1, AllocInline<1>, CopyCalled>(State()->altered, sym->expressions);
        SbvOrInl<2, AllocInline<2>, CopyCalled>(State()->killed, sym->expressions);
        SbvMinusInl<1>(State()->generated, sym->expressions);
        sym->generation = State()->generation;
    }
    tagSYM *first = sym->overlaps;
    if (first == parent)
        return;
    for (tagSYM *s = first; s; s = s->nextOverlap)
        if (s != sym && Overlap(s, sym))
            GdfKillExpr(s, first);
}

static __forceinline void GdfKillAssignsInl(tagSYM *sym, tagSYM *parent)
{
    tagBV *assignments = sym->assignments;
    if (assignments) {
        SbvOrInl<3, AllocCalled, CopyInline<3> >(State()->altered, assignments);
        SbvOrInl<4, AllocCalled, CopyInline<4> >(State()->killed, assignments);
        SbvMinusInl<2>(State()->generated, assignments);
    }
    tagSYM *first = sym->overlaps;
    if (first == parent)
        return;
    for (tagSYM *s = first; s; s = s->nextOverlap)
        if (s != sym && Overlap(s, sym))
            GdfKillAssigns(s, first);
}

// @ 0x10058150 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,49,50,47,40,41,42,43,44,45,46,105,106,97,98,99,38,39,277,16,17,18,19,20,21,278,279,22,51,181,54,55,56,57,58,59,60,61,62,63,64,65,66,76,77,78,81,82,83,154~,100,101,79,80,247,84,85,86,87,107,108,109,110,93,94,95,96,111,112,113,114,120,121,122,123,124,125,131,132,133,134,135,136,137,138,139,140,141,115~,126~,142,143,127,128,129,130,116,117,118,119,88,89,90,91,92,102,103,104,229,67,68,69,70,71,72,73,74,75,291,144,145,146,147,148,149,150,151,152,153,294,218,194,195,52,53,190,191,192,214,184,213,185,186,196,197,193,187,188,189,219,48,157,158,159,160,161,202,203,204,205,206,162,163,164,165,166,167,168,170,171,198,199,172,173,174,175,176,177,178,207,208,209,210,211,212,228,280,224,183,182,235,236,169,233,234,217,200,230,231,232,274,275,221,223,222~,225,227,226~,155,156,220,179,180,201,258,245,246,215,216,276,243,244,242,237,238,239,240,241,248,249,250,251,252,264,265,266,267,268,253,254,255,256,257,259,260,261,262,263,269,270,271,272,273,297,298,299,281,282,283,284,285,286,287,288,289,290,300,301/302,295,296,303,292,293,304; lines docs/forced/10058150.txt
void __fastcall GdfUpdateGenKillForAvail(Tuple *t)
{
    tagSYM *loadedFrom = 0;
    unsigned char valid;
    unsigned char storedGenerated;
    unsigned char storedAltered;
    unsigned char loadedGenerated;
    unsigned char loadedAltered;

    if (t->assignKind == ASSIGN_NONE)
        return;
    tagSYM *storedTo = 0;
    tls_0.generation++;

    if (t->opcode == OP_ASSIGN) {
        Tuple *dst = t->dst;
        if (dst->kind == KIND_INDIR && !(IsSymRef(dst->src) && dst->src->sym->definition)) {
            storedTo = dst->src->sym;
            unsigned long bit = storedTo->number;
            storedGenerated = SbvTestBitInl<1>(State()->generated, bit);
            storedAltered = SbvTestBitInl<2>(State()->altered, bit);
            SbvSetBitInl<1, AllocCalled>(State()->generated, bit);
        }
        Tuple *src = t->src;
        if (src->kind == KIND_INDIR && !(IsSymRef(src->src) && src->src->sym->definition)) {
            loadedFrom = src->src->sym;
            loadedGenerated = SbvTestBit(State()->generated, loadedFrom->number);
            loadedAltered = SbvTestBit(State()->altered, loadedFrom->number);
            SbvSetBit(State()->generated, loadedFrom->number);
        }
    }

    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        switch (Read_kind(leaf)) {
        case KIND_REG:
        case KIND_SYM: {
            if (Read_assignKind(t) == ASSIGN_COPY)
                break;
            tagSYM *sym = leaf->sym;
            if (sym->value && !(sym->flags & 1) && t->assignKind != 0xe && !GoptIsCompromisedExpression(t))
                GdfKillAssignsInl(sym, 0);
            else
                GdfKillExprInl(sym, 0);
            if (IsStorage(leaf->sym, 7) || IsStorage(leaf->sym, 8) || (leaf->sym->field_9 & 2))
                GdfKillAliasesSym(leaf->sym);
            break;
        }
        case KIND_INDIR:
            KillSet(State()->aliasSets[leaf->aliasSet]);
            GenSym<2, AllocCalled>(leaf->sym);
            break;
        case KIND_PAS:
            KillSet(State()->aliasSets[leaf->locations]);
            break;
        case KIND_PAS_A:
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globdf.c", 0x1429);
        default:
            __assume(0);
        }
    }

    valid = 1;
    Tuple *dst = t->dst;
    if (dst) {
        if (IsSymRef(dst) && dst->sym->value) {
            if (!(dst->sym->flags & 1))
                GenSym<3, AllocInline<3> >(dst->sym);
        } else if (storedTo) {
            unsigned long bit = storedTo->number;
            unsigned char available = SbvTestBitInl<3>(State()->generated, bit);
            if (!available)
                valid = 0;
            if (!storedGenerated && available)
                SbvClrBit(State()->generated, bit);
            unsigned char altered = SbvTestBitInl<4>(State()->altered, bit);
            if (!storedAltered && altered)
                SbvClrBit(State()->altered, bit);
        }
    }
    if (t->src && loadedFrom) {
        unsigned long bit = loadedFrom->number;
        unsigned char available = SbvTestBit(State()->generated, bit);
        if (!available)
            valid = 0;
        if (!loadedGenerated && available)
            SbvClrBit(State()->generated, bit);
        if (!loadedAltered && SbvTestBit(State()->altered, bit))
            SbvClrBit(State()->altered, bit);
    }
    if (t->opcode == OP_ASSIGN && valid && t->loadedSym)
        GenSym<4, AllocInline<4> >(t->loadedSym);

    if (t->kind == KIND_CALL || t->opcode == OP_CALL) {
        switch (Read_opcode(t)) {
        case OP_CALL:
        case 0x56f:
        case 0x570:
        case 0x571:
        case 0x573:
        case 0x575:
        case 0x576:
        case 0x57e:
        case 0x586:
        case 0x587:
        case 0x589:
            SbvOr(State()->altered, State()->killedByCalls);
            SbvOr(State()->killed, State()->killedByCalls);
            SbvMinus(State()->generated, State()->killedByCalls);
            break;
        }
    }
}
