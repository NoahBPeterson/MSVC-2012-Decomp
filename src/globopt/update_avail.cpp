// build: ltcg /O2
// GoptUpdateAvail (globopt.obj): carries the global optimiser's set of available values over one instruction. The operands
// it writes kill what depends on them, then its own values become available. The layouts are the field offsets read off
// c2.dll 17.00.61030; the sparse bit-vector steps that the original has in line are the library's (src/bitvect).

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
struct tagOPTIONS {
    char field_0[0xe8];
    unsigned char field_e8;                // 0xe8: bit 1: a call leaves nothing available
};
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;                        // 0x5c
};
struct ThreadBlock {
    char field_0[0x450];
    VectorPools pools;                     // 0x450
    char field_684[0xdccc - 0x684];
    tagOPTIONS *options;                   // 0xdccc
    char field_dcd0[0xdd24 - 0xdcd0];
    tagSYMBOL *function;                   // 0xdd24
    char field_dd28[0xde08 - 0xdd28];
    tagBV *available;                      // 0xde08: the symbols whose values are available
    tagBV *killed;                         // 0xde0c: the symbols that were killed, when somebody asks for them
    tagBV *compromised;                    // 0xde10: the expressions whose value cannot be trusted
    char field_de14[0xde4c - 0xde14];
    unsigned generation;                   // 0xde4c: one number for each instruction
    char field_de50[8];
    unsigned char trackCompromised;        // 0xde58
    char field_de59;
    unsigned char killOnly;                // 0xde5a: nothing becomes available
    char field_de5b[0xe298 - 0xde5b];
    tagBV **aliasSets;                     // 0xe298: the symbols that a set of memory locations covers
    char field_e29c[0xe2ac - 0xe29c];
    tagBV *killedByCalls;                  // 0xe2ac
    char field_e2b0[0x123f4 - 0xe2b0];
    int managed;                           // 0x123f4
    char field_123f8[0xc08];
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

enum { OP_ASSIGN = 0x510, OP_DIV = 0x534, OP_REM = 0x535, OP_CALL = 0x548 };
enum { ASSIGN_COPY = 1, ASSIGN_NONE = 0x12 };    // Tuple::assignKind
enum { KIND_REG = 1, KIND_SYM = 2, KIND_INDIR = 6, KIND_PAS_A = 0xa, KIND_PAS = 0xb, KIND_CALL = 0x14 };
enum { MASK_SYMBOLS = 6 };                       // KIND_REG and KIND_SYM, as 1 << kind

struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;                         // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    explicit __forceinline TupleType(unsigned value) : bits(value) {}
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

    static Tuple *__fastcall MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
};

char *__fastcall getmem(unsigned pool, unsigned size);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
void __fastcall GoptKillExpr(tagSYM *sym, tagSYM *parent);
void __fastcall GoptKillAssigns(tagSYM *sym, tagSYM *parent);
void __fastcall GoptKillExprSym(tagSYM *sym);
void __fastcall GoptKillAliasesSym(tagSYM *sym);
void __fastcall GoptGenSym(tagSYM *sym);
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym);
bool __fastcall GoptIsCompromisedExpression(Tuple *t);
int __fastcall LoSpecialDivRem(Tuple *t);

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

// `Site` numbers the places where the original has the body in line: each place is a function of its own to the compiler,
// so the forced lines in docs/forced can give each its own profile.
template <int Site>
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
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

__declspec(noinline) tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit)
{
    return SbvGetOrAddNodeInl<0>(bv, bit);
}

// The node that holds the bit, or 0.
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
    tagSBV *node = GetNode(bv, bit);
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

__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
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

template <int Site>
static __forceinline void SbvOrInl(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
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
                tagSBV *made = SbvAlloc(dst);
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
    SbvOrInl<0>(dst, src);
}

// SbvSetBit twice: the original has the search for the node in line at some places and as a call at others.
template <int Site>
static __forceinline void SbvSetBitInl(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNodeInl<Site>(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

template <int Site>
static __forceinline void SbvSetBitCalled(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// ---- the steps of the optimiser that the original has in line ----

// The original loads the kind into a register before it compares it.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

static __forceinline unsigned char AssignKindOf(Tuple *t)
{
    unsigned char kind = t->assignKind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

static __forceinline int IsSymRef(Tuple *t)
{
    int mask = 1 << t->kind;
    mask &= MASK_SYMBOLS;
    return mask;
}

template <int Site>
static __forceinline void GoptGenSymInl(tagSYM *sym)
{
    if (!State()->killOnly)
        SbvSetBitInl<Site>(State()->available, sym->number);
}

template <int Site>
static __forceinline void GoptGenSymCalled(tagSYM *sym)
{
    if (!State()->killOnly)
        SbvSetBitCalled<Site>(State()->available, sym->number);
}

template <int Site>
static __forceinline unsigned char GoptIsSymAvailInl(tagSYM *sym)
{
    unsigned long bit = sym->number;
    if (!sym->definition && SbvTestBit(State()->available, bit))
        return 1;
    return 0;
}

template <int Site>
static __forceinline void KillSet(tagBV *set)
{
    SbvMinus(State()->available, set);
    if (State()->killed)
        SbvOr(State()->killed, set);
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

static __forceinline void GoptKillExprInl(tagSYM *sym, tagSYM *parent)
{
    if (sym->generation == State()->generation)
        return;
    if (sym->expressions) {
        SbvMinusInl<1>(State()->available, sym->expressions);
        if (State()->killed)
            SbvOrInl<1>(State()->killed, sym->expressions);
        sym->generation = State()->generation;
    }
    tagSYM *first = sym->overlaps;
    if (first == parent)
        return;
    for (tagSYM *s = first; s; s = s->nextOverlap)
        if (s != sym && Overlap(s, sym))
            GoptKillExpr(s, first);
}

static __forceinline void GoptKillAssignsInl(tagSYM *sym, tagSYM *parent)
{
    tagBV *assignments = sym->assignments;
    if (assignments) {
        SbvMinusInl<2>(State()->available, assignments);
        if (State()->killed)
            SbvOrInl<2>(State()->killed, assignments);
    }
    tagSYM *first = sym->overlaps;
    if (first == parent)
        return;
    for (tagSYM *s = first; s; s = s->nextOverlap)
        if (s != sym && Overlap(s, sym))
            GoptKillAssigns(s, first);
}

// The value that t computes is compromised from here on, and no other value of its symbol is.
static __forceinline void MarkCompromised(Tuple *t)
{
    tagSYM *sym = t->dst->sym;
    for (ValueUse *use = sym->uses; use; use = use->next)
        SbvClrBit(State()->compromised, use->sym->number);
    SbvClrBitInl<1>(State()->compromised, sym->number);
    SbvSetBitInl<1>(State()->compromised, (t->loadedSym ? t->loadedSym : sym)->number);
}

static __forceinline void KillAcrossCall()
{
    if (State()->trackCompromised)
        SbvFreeList(State()->available);
    else
        SbvMinus(State()->available, State()->killedByCalls);
}

// @ 0x10059380 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,63,64,65,66,67,68,82,71,72,73,74,75,76,79,77,78,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,51,52,53,54,55,56,57,58,59,60,61,170,62,80,81,119,120,121,122,123,124,227,86,87,88,205,19,20,21,22,23,24,25~,69,70,48,49,50,95,180,181,83,84,85,157,158,159,160,161,162,163,164,169,165,166,167,168,103,104,105,106,107,171,172,173,174,108,109,229,239,240,245,175,176,89,90,91,92,93,94,125,126,127,128,141,142,129,130,131,132,133,134,135,136,137,138,139,140,194,150,151,144,145,146,147,148,149,178,110,111,112,113,114,115,116,189,117,188,118,177,179,196,96,97,98,99,100,101,102,230,231,232,233,234,236,237,238,182,183,184,185,186,187,210,211,212,226,191,192,193,198,199,218,195,235,143,190,197,200,201,214,153,154,155,156,215,216,217,152,202,203,204,219,220,221,241,242,243,244,206,207,208,209,213,222,224,225,223/246,228; lines docs/forced/10059380.txt
void __fastcall GoptUpdateAvail(Tuple *t, int killOnly)
{
    tagSYM *loadedFrom = 0;
    unsigned char valid;
    unsigned char srcAvail;
    unsigned char dstAvail;

    State()->generation++;
    if (t->assignKind == ASSIGN_NONE)
        return;
    tagSYM *storedTo = 0;

    if (t->opcode == OP_ASSIGN && t->assignKind != ASSIGN_COPY) {
        Tuple *dst = t->dst;
        if (KindOf(dst) == KIND_INDIR && !(IsSymRef(dst->src) && dst->src->sym->definition)) {
            storedTo = dst->src->sym;
            dstAvail = GoptIsSymAvailInl<1>(storedTo);
            if (!killOnly)
                GoptGenSymCalled<1>(storedTo);
        }
        Tuple *src = t->src;
        if (KindOf(src) == KIND_INDIR && !(IsSymRef(src->src) && src->src->sym->definition)) {
            loadedFrom = src->src->sym;
            srcAvail = GoptIsSymAvail(loadedFrom);
            if (!killOnly)
                GoptGenSym(loadedFrom);
        }
    }

    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        switch (leaf->kind) {
        case KIND_REG:
        case KIND_SYM: {
            if (Read_assignKind(t) == ASSIGN_COPY)
                break;
            tagSYM *sym = leaf->sym;
            if (sym->value && !(sym->flags & 1) && t->assignKind != 0xe && !GoptIsCompromisedExpression(t))
                GoptKillAssignsInl(sym, 0);
            else
                GoptKillExprInl(sym, 0);
            if (IsStorage(leaf->sym, 7) || IsStorage(leaf->sym, 8) || (leaf->sym->field_9 & 2))
                GoptKillAliasesSym(leaf->sym);
            if (State()->trackCompromised && leaf->sym->value)
                MarkCompromised(t);
            break;
        }
        case KIND_INDIR:
            if (AssignKindOf(t) != ASSIGN_COPY) {
                KillSet<1>(State()->aliasSets[leaf->aliasSet]);
                GoptKillExpr(leaf->sym, 0);
            }
            if (!killOnly)
                GoptGenSymCalled<2>(leaf->sym);
            break;
        case KIND_PAS:
            KillSet<2>(State()->aliasSets[leaf->locations]);
            break;
        case KIND_PAS_A:
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globopt.c", 0x333a);
        default:
            __assume(0);
        }
    }

    if (!killOnly) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            if (KindOf(leaf) == KIND_INDIR && leaf->sym)
                GoptGenSymInl<2>(leaf->sym);
    }

    valid = 1;
    Tuple *dst = t->dst;
    if (dst) {
        if (IsSymRef(dst) && dst->sym->value) {
            tagSYM *sym = dst->sym;
            if (Read_assignKind(t) == ASSIGN_COPY) {
                if (!(sym->flags & 1) && IsSymRef(t->src) && t->src->sym->value && GoptIsSymAvail(t->src->sym) && !killOnly)
                    GoptGenSymCalled<3>(sym);
            } else if (!(sym->flags & 1) && !killOnly) {
                GoptGenSymInl<3>(sym);
            }
        } else if (storedTo) {
            unsigned char avail = GoptIsSymAvailInl<2>(storedTo);
            if (!avail)
                valid = 0;
            if (!dstAvail && avail)
                GoptKillExprSym(storedTo);
        }
    }
    if (t->src && loadedFrom) {
        unsigned char avail = GoptIsSymAvail(loadedFrom);
        if (!avail)
            valid = 0;
        if (!srcAvail && avail)
            GoptKillExprSym(loadedFrom);
    }
    if (t->opcode == OP_ASSIGN && valid && t->loadedSym && !killOnly)
        GoptGenSymInl<4>(t->loadedSym);

    if (t->kind == KIND_CALL || t->opcode == OP_CALL) {
        switch (Read_opcode(t)) {
        case OP_CALL:
        case 0x587:
        case 0x589:
            if (State()->options->field_e8 & 2)
                SbvFreeList(State()->available);
            // fall through
        case 0x56f:
        case 0x570:
        case 0x571:
        case 0x573:
        case 0x575:
        case 0x576:
        case 0x57e:
        case 0x586:
            KillAcrossCall();
            break;
        }
    }

    // A division makes its remainder available, and the other way round.
    if (State()->managed)
        return;
    if (State()->function && (State()->function->flags & 0x8000000))
        return;
    if (!State()->trackCompromised)
        return;
    unsigned long opcode = t->opcode;
    if (opcode != OP_DIV && opcode != OP_REM)
        return;
    if (!IsSymRef(t->dst) || !t->dst->sym->value)
        return;
    unsigned typeBits = t->type.bits;
    int typeMask = 1 << ((typeBits >> 12) & 0x1f);
    typeMask &= 0x1e;
    if (!typeMask)
        return;
    unsigned char assignKind = t->assignKind;
    if (assignKind == 3 || assignKind == ASSIGN_NONE)
        return;
    if (LoSpecialDivRem(t))
        return;
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
        if (IsSymRef(leaf) && leaf->sym->definition)
            return;
    Tuple *other = Tuple::MakeHshBinary(opcode == OP_DIV ? OP_REM : OP_DIV, TupleType(typeBits), t->src, t->src->next, Tuple::InsertAfter, t);
    if (!killOnly)
        GoptGenSym(other->dst->sym);
}
