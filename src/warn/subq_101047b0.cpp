// build: ltcg /O2
// Warning passes (warn.obj): WrnUninitGenKill computes, for each block, which symbols it assigns and which it reads
// before it assigns them. It walks the instructions backwards.
#include "accessors.h"

enum tagMEMPOOL { MEMPOOL_9 = 9 };
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                             // 0x00
    BitWord bits;                                       // 0x04
    tagSBV *next;                                       // 0x0c
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };           // 0x00
    signed char pool;                                   // 0x04
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
extern unsigned g_103f9834;                             // the type "nothing"

#pragma pack(push, 1)
struct _WPAANALYSIS;
struct WpaHolder {
    char field_0[0xaa];
    _WPAANALYSIS *wpa;                                  // 0xaa
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                                 // 0x34
    char field_35[6];
    unsigned attributes;                                // 0x3b
    char field_3f[0x19];
    WpaHolder *holder;                                  // 0x58
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0x0c];
    tagSYM *root;                                       // 0x0c: the first of the symbols that share storage
    tagSYM *next;                                       // 0x10
    char field_14[0x10];
    int size;                                           // 0x24
    int offset;                                         // 0x28
    char field_2c[0x0c];
    unsigned long index;                                // 0x38
};

enum { TUPLE_IS_INSTR = 1 };
enum { KIND_SYM = 2, KIND_ADDR = 3, KIND_SYMBOL = 4, KIND_MEMREF = 0x0e, KIND_INTRINSIC = 0x12, KIND_CALL = 0x15 };
enum { OP_ASSIGN_ADDR = 0x50d, OP_CALL_ARGS = 0x52b, OP_INTRINSIC = 0x553, OP_ASM = 0x555, OP_CATCH = 0x57e,
       OP_REGION_BEGIN = 0x5a3, OP_REGION_END = 0x5a4, OP_REGION = 0x5ae };

struct TARGETLIST;
struct tagBLOCK;
struct CatchInfo {
    char field_0[0x14];
    tagSYMBOL *symbol;                                  // 0x14
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    char field_e[2];
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    char field_1c[8];
    union {
        tagSYM *sym;                                    // 0x24: of an operand
        tagSYMBOL *symbol;
        struct {
            unsigned char usesUndefined;                // 0x24: of an instruction
            unsigned char assigns;                      // 0x25
        };
    };
    tagSYMBOL *callee;                                  // 0x28
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    union { CatchInfo **handler; TARGETLIST *targets; };  // 0x3c
    char field_40[8];
    unsigned short intrinNum;                           // 0x48

    static tagBLOCK *FindBlock(Tuple *);
    static Tuple *FindNextOpcode(Tuple *, unsigned long);
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
};
struct TARGETLIST {
    Tuple *call;
    TARGETLIST *next;
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;                                     // 0x04
    char field_8[0x10];
    unsigned char flags;                                // 0x18
    char field_19[3];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char field_24[8];
    tagBV *kill;                                        // 0x2c: the symbols the block assigns
    tagBV *gen;                                         // 0x30: those it reads before
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                                // 0x08
};

struct WRNSYMLIST {
    WRNSYMLIST *next;
    tagSYM *sym;
};
struct _WPAANALYSIS {
    tagBV *escaping;                                    // 0x00: the parameters the callee may keep, by number
};

struct ThreadState {
    char field_0[0x5c8];
    tagBV *freeSets[(0x11558 - 0x5c8) / 4];             // 0x5c8: by pool
    tagSYM **symbols;                                   // 0x11558: by index
};
extern __declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
bool SSGetIsOutlined(tagSYMBOL *);
_WPAANALYSIS *SSGetWpaAnalysis(tagSYMBOL *);
WRNSYMLIST *WrnFindOnSymList(WRNSYMLIST *, tagSYM *);
void WrnRemoveFromSymList(WRNSYMLIST **, tagSYM *);
void WrnUninitGenKillSrcDataAddr(Tuple *, Tuple *, tagBV *kill, tagBV *gen);
void WrnUninitGenKillSrcSym(Tuple *, Tuple *, tagBV *kill, tagBV *gen, int depth);
void WrnUninitGenKillDefAll(Tuple *, tagBV *kill, tagBV *gen, unsigned long count);
int WrnUninitGenKillIntrinsic(Tuple *, tagBV *kill, tagBV *gen, unsigned long count, WRNSYMLIST **uses);
void WrnUninitGenKillCatch(Tuple *, tagBV *kill, tagBV *gen);

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x40);
    return kind;
}

static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short number = t->intrinNum;
    __assume(number < 0x4000);
    return number;
}

static __forceinline tagSYMBOL *SymbolOf(Tuple *t)
{
    __assume(t != 0);
    return t->symbol;
}

static __forceinline unsigned IsOutlineable(tagSYMBOL *symbol)
{
    unsigned bit = symbol->attributes >> 15 & 1;
    __assume(symbol != 0);
    return bit;
}

static __forceinline void SetUsesUndefined(Tuple *t)
{
    unsigned char flags = t->usesUndefined;
    __assume(t != 0);
    t->usesUndefined = flags | 1;
}

static __forceinline void SetAssigns(Tuple *t)
{
    unsigned char flags = t->assigns;
    __assume(t != 0);
    t->assigns = flags | 1;
}

static __forceinline tagBV *AllocSet(int pool)
{
    tagBV *set = tls_0.freeSets[pool];
    if (set) {
        tls_0.freeSets[pool] = set->nextFree;
        set->nextFree = 0;
    } else {
        set = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    set->pool = pool;
    return set;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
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
    node = SbvAlloc(set);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(set, bit);
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline tagSBV *GetNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = set->head; node; node = node->next) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
    }
    return 0;
}

static __forceinline void ClearBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = GetNode(set, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(set, node);
    }
}

static __forceinline bool Overlaps(tagSYM *sym, tagSYM *part)
{
    return sym == part
        || (sym->offset < part->size + part->offset && part->offset < sym->size + sym->offset);
}

static __forceinline bool IsEmptyClass(tagSYM *sym, TupleType type)
{
    unsigned bits = type.bits;
    __assume(sym != 0);
    return sym->root == sym
        && (bits == g_103f9834
            || (((bits >> 12 & 0x1f) == 6 || (bits >> 12 & 0x1f) == 7) && (bits & 0xfff) == 1));
}

// WrnUninitGenKillSrcSym, inlined.
static __forceinline void MarkUse(Tuple *t, Tuple *src, tagBV *gen, int depth)
{
    if (depth != 0)
        return;
    tagSYM *sym = src->sym;
    if (IsEmptyClass(sym, src->type))
        return;
    unsigned long index = sym->index;
    if (index) {
        tls_0.symbols[index] = sym;
        sym = sym->root;
        tls_0.symbols[sym->index] = sym;
        SetBit(gen, index);
        SetUsesUndefined(t);
    }
}

// Is the address that `t` takes used only by something that cannot store through it?
static __forceinline bool IsHarmlessUse(Tuple *t)
{
    Tuple *operand;
    Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &operand);
    if (KindOf(use) == KIND_MEMREF && KindOf(use->src) == KIND_SYMBOL && SymbolOf(use->src)
        && IsOutlineable(SymbolOf(use->src)) && SSGetIsOutlined(SymbolOf(use->src)))
        return true;
    return use->opcode == OP_INTRINSIC && IntrinsicOf(use) == 0x5fd;
}

static __forceinline bool SharesStorage(tagSYM *s, tagSYM *sym)
{
    return s == sym
        || (s->root == sym->root && s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset);
}

// Tuple::FindUseSym (tuple.obj, tuple/subq_100621d0.cpp) as the whole-program build sees it:
// it does not keep the address of its last argument, so `operand` shares a stack slot (frame 0x30).
__declspec(noinline) Tuple *Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (((1 << leaf->kind) & 6) && SharesStorage(leaf->sym, sym)) {
                    if (out)
                        *out = leaf;
                    return t;
                }
            }
        } else if ((1 << t->kind) & 0xffe) {
            if (((1 << t->kind) & 6) && SharesStorage(t->sym, sym)) {
                if (out)
                    *out = t;
                return 0;
            }
        }
    }
    return 0;
}

// WrnFindOnSymList (warn.obj, warn/findsym.cpp): leaves edx alone across the call into WrnRemoveFromSymList.
__declspec(noinline) WRNSYMLIST *WrnFindOnSymList(WRNSYMLIST *list, tagSYM *sym)
{
    while (list && list->sym != sym)
        list = list->next;
    return list;
}

// SsrGetKind / SSGetWpaAnalysis (p2symtab-accessors/wpa.cpp): leaves ecx and edx alone across the call.
__declspec(noinline) unsigned char SsrGetKind(tagSYMBOL *sym)
{
    return sym->kind;
}

__declspec(noinline) _WPAANALYSIS *SSGetWpaAnalysis(tagSYMBOL *sym)
{
    if (SsrGetKind(sym) != 14)
        return 0;
    return sym->holder ? sym->holder->wpa : 0;
}

// WrnUninitGenKillSrcSym (warn.obj, warn/genkill.cpp): ignores its third argument (`kill`).
void SbvSetBit(tagBV *, unsigned long);
__declspec(noinline) void WrnUninitGenKillSrcSym(Tuple *t, Tuple *src, tagBV *, tagBV *gen, int depth)
{
    if (depth != 0)
        return;
    tagSYM *sym = src->sym;
    if (IsEmptyClass(sym, src->type))
        return;
    unsigned long index = sym->index;
    if (index) {
        tls_0.symbols[index] = sym;
        sym = sym->root;
        tls_0.symbols[sym->index] = sym;
        SbvSetBit(gen, index);
        SetUsesUndefined(t);
    }
}

// @ 0x101047b0 open 87% regalloc: LTCG callee bodies match frame 0x30 and all 4 call-site effects (operand shares a slot, edx preserved across WrnFindOnSymList, ecx/edx across SSGetWpaAnalysis, dead push ecx in WrnUninitGenKillSrcSym); remaining diffs are NColor/PGO cold split (block order, _t/_operand/_call/_index sharing -0x2c, TARGETLIST _otherKill/_where split across BvAllocPbv)
void WrnUninitGenKill(tagFUNC *func, unsigned long count)
{
    int depth = 0;
    for (tagBLOCK *block = func->graph->last; block; block = block->prev) {
        tagBV *kill = block->kill;
        if (!kill) {
            kill = AllocSet(9);
            block->kill = kill;
        }
        tagBV *gen = block->gen;
        if (!gen) {
            gen = AllocSet(9);
            block->gen = gen;
        }
        if (!(block->flags & 1))
            continue;
        WRNSYMLIST *uses = 0;
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            int op = t->opcode;
            int level = depth;
            if (op == OP_REGION_BEGIN) {
                level = depth - 1;
            } else if (op == OP_REGION_END) {
                level = depth + 1;
            } else if (op == OP_REGION) {
                if (t->callee)
                    level = depth - 1;
                else
                    level = depth + 1;
            }
            depth = level;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            t->usesUndefined = 0;
            t->assigns = 0;
            if (t->kind == KIND_CALL && op == OP_ASM) {
                WrnUninitGenKillDefAll(t, kill, gen, count);
                continue;
            }
            if (op == OP_CATCH && (*t->handler)->symbol) {
                WrnUninitGenKillCatch(t, kill, gen);
                continue;
            }
            if (t->kind == KIND_INTRINSIC && WrnUninitGenKillIntrinsic(t, kill, gen, count, &uses) == 1)
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (KindOf(dst) != KIND_SYM)
                    continue;
                tagSYM *sym = dst->sym;
                if (!sym->index)
                    continue;
                for (tagSYM *part = sym->root; part; part = part->next) {
                    unsigned long index = part->index;
                    if (Overlaps(sym, part)) {
                        SetBit(kill, index);
                        ClearBit(gen, index);
                    }
                }
                SetAssigns(t);
            }
            bool done = false;
            if (t->opcode == OP_ASSIGN_ADDR) {
                Tuple *src = t->src;
                if (KindOf(src) == KIND_ADDR) {
                    if (src->sym->index && WrnFindOnSymList(uses, src->sym)) {
                        WrnUninitGenKillSrcSym(t, src, kill, gen, level);
                        done = true;
                    }
                } else if (KindOf(src) == KIND_SYM) {
                    done = IsHarmlessUse(t);
                }
            }
            if (!done) {
                for (Tuple *src = t->src; src; src = src->next) {
                    if (KindOf(src) == KIND_SYM) {
                        MarkUse(t, src, gen, level);
                    } else if (KindOf(src) == KIND_ADDR) {
                        if (t->opcode != OP_CALL_ARGS)
                            WrnUninitGenKillSrcDataAddr(t, src, kill, gen);
                    }
                }
            }
            if (t->opcode == OP_ASSIGN_ADDR) {
                Tuple *src = t->src;
                if (KindOf(src) == KIND_ADDR && src->sym->index && WrnFindOnSymList(uses, src->sym))
                    WrnRemoveFromSymList(&uses, src->sym);
            } else if (t->opcode == OP_CALL_ARGS) {
                TARGETLIST *targets = 0;
                _WPAANALYSIS *analysis = 0;
                Tuple *region = Tuple::FindNextOpcode(t, OP_REGION_BEGIN);
                tagSYMBOL *callee = region ? region->callee : 0;
                if (callee && SSGetWpaAnalysis(callee)) {
                    TARGETLIST *list = t->targets;
                    if (list != (TARGETLIST *)-1) {
                        analysis = SSGetWpaAnalysis(callee);
                        targets = list;
                    }
                }
                int number = 1;
                for (Tuple *src = t->src; src; src = src->next, ++number) {
                    if (src->kind != KIND_ADDR)
                        continue;
                    if (analysis && SbvTestBit(analysis->escaping, number)) {
                        for (TARGETLIST *item = targets; item; item = item->next) {
                            Tuple *call = item->call;
                            tagBLOCK *where = Tuple::FindBlock(call);
                            tagBV *otherKill = where->kill;
                            if (!otherKill) {
                                otherKill = BvAllocPbv(MEMPOOL_9);
                                otherKill->pool = 9;
                                where->kill = otherKill;
                            }
                            tagBV *otherGen = where->gen;
                            if (!otherGen) {
                                otherGen = BvAllocPbv(MEMPOOL_9);
                                otherGen->pool = 9;
                                where->gen = otherGen;
                            }
                            WrnUninitGenKillSrcDataAddr(call, src, otherKill, otherGen);
                        }
                    } else {
                        WrnUninitGenKillSrcDataAddr(t, src, kill, gen);
                    }
                }
            }
        }
    }
}
