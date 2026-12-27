// build: ltcg
// Global data-flow: remove dead stores (globdf.obj).
//
// The blocks are walked backwards with two sets, the symbols that are live and those that are dead (a later store
// overwrites them before any read). GdfInstrLiveDead, called for each instruction, deletes one whose result is dead and
// updates both sets.
//
// The number that the small templates take (At) means nothing: uses with different numbers are functions of their own
// and can have their own profile counts.
#include "accessors.h"      // CHECKED_READ

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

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

enum tagMEMPOOL { GlobalPool = 9 };

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct CallSummary {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};

// The front end's symbol.
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    void *field_4;
    char field_8[0x18];
    unsigned flags;                 // +0x20
    char field_24[4];
    unsigned pas;
    char field_2c[8];
    unsigned char storage;          // +0x34
    char field_35[6];
    unsigned field_3b;
    unsigned char field_3f;
    unsigned char field_40;
    char field_41[0x17];
    CallSummary *summary;           // +0x58
};
#pragma pack(pop)

class TupleType {
public:
    union {
        unsigned bits;              // bits 12..16: the base type
        unsigned short low;
    };
    __forceinline unsigned long Size() const { return low & 0xfff; }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagSYM;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};
struct tagINDIRADDRESS {
    int field_0, opcode, field_8;
    tagSYM *base;
};
#pragma pack(push, 1)
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char storage, field_9[2], field_b;
    tagSYM *root, *nextEquiv;       // the symbols that share storage: the first one and the next one
    int field_14;
    Tuple *def;
    tagINDIRADDRESS *address;       // +0x1c
    unsigned long bitIndex;
    int size, offset;
    tagSYM *nextDead;               // +0x2c
    char field_30[7];
    union {
        Tuple *label;               // +0x37, of a label
        struct {
            char field_37;
            union {
                tagSYMLIST *members;                // +0x38, of a group of symbols
                struct { unsigned char live, dead; unsigned short flags; };
            };
        };
    };
};
#pragma pack(pop)

struct tagBLOCK;
struct tagPROBEINFO { int field_0, code; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    unsigned char field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; unsigned pas; struct { char field_24, field_25; }; };
    union { unsigned indirectPas; tagPROBEINFO *probe; __int64 value; struct { int offset; tagSYM *assigned; }; };
    Tuple *src, *dst;
    int field_38, field_3c, field_40, field_44;
    unsigned short intrinsic;

    unsigned char get_kind();
    unsigned long get_opcode();
    static Tuple *FindUse(Tuple *, Tuple **);
    static int CmpLeafs(Tuple *, Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static unsigned char QuerySideEffectDst(Tuple *);
    static int QueryCallSideEffect(Tuple *);
    static unsigned long CallSideEffectCardinality(Tuple *);
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
    static void FreeList(Tuple *);
};

struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
};
struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned flags;                 // +0x18
    Tuple *marker, *last;
    tagBV *liveGen, *liveKill, *liveIn, *liveOut;       // +0x24
    tagBV *deadGen, *deadKill, *deadIn, *deadOut;       // +0x34
    char field_44[0x68];
    tagLOOP *loop;                  // +0xac
    int field_b0, field_b4;
    int number;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;                 // +0xe4
};
struct tagGOPTLIST;
struct AliasIndex {
    unsigned index;
    char field_4[12];
};
struct GdfState {
    char field_8[0x450 - 8];
    VectorPools pools;
    char field_684[0xdccc - 0x684];
    tagFUNC *function;              // +0xdccc
    char field_dcd0[0xdd2c - 0xdcd0];
    int field_dd2c;
    char field_dd30[0xdd4c - 0xdd30];
    tagBV *liveAtExit;              // +0xdd4c
    int field_dd50;
    tagBV *liveGen, *liveKill, *deadGen, *deadKill;     // +0xdd54, the sets of the block at hand
    tagBV *live, *dead, *killed;    // +0xdd64
    int field_dd70;
    tagBV *deadAtExit;              // +0xdd74
    int field_dd78, field_dd7c;
    tagSYM *deadIndirs;             // +0xdd80
    unsigned char keepsResult;      // +0xdd84
    unsigned char inLoop;           // +0xdd85
    char field_dd86[0xdd90 - 0xdd86];
    tagBV *field_dd90;
    char field_dd94[0xde04 - 0xdd94];
    unsigned char field_de04;
    char field_de05[0xde44 - 0xde05];
    tagGOPTLIST *worklist;          // +0xde44
    int field_de48;
    int instructions;               // +0xde4c
    unsigned char changed;          // +0xde50
    char field_de51[0x10];
    unsigned char field_de61, field_de62;
    char field_de63;
    unsigned char field_de64, field_de65, field_de66;
    char field_de67[0xe29c - 0xde67];
    tagBV **directAliases, **indirectAliases;           // +0xe29c, for each set of locations
    char field_e2a4[0xebf0 - 0xe2a4];
    tagSYMLIST **aliasLists;        // +0xebf0
    tagBV **aliasSets;              // +0xebf4
    char field_ebf8[0xec1c - 0xebf8];
    AliasIndex *extraAliases;       // +0xec1c
    char field_ec20[0xec48 - 0xec20];
    unsigned aliasCount;            // +0xec48
    char field_ec4c[0xecdc - 0xec4c];
    tagBV *field_ecdc;
    char field_ece0[0x123f4 - 0xece0];
    int field_123f4;
};
struct ThreadBlock {
    char field_0[8];
    GdfState state;
};
__declspec(thread) ThreadBlock tls_0;

CHECKED_READ(intrinsic)
CHECKED_READ(symbol)
CHECKED_READ(root)
CHECKED_READ(field_25)
static __forceinline unsigned KindOf(tagSYM *sym)
{
    __assume(sym != 0);
    unsigned kind = sym->root->symbol->field_3f >> 1 & 7;
    __assume(kind < 8);
    return kind;
}
static __forceinline void *TypeOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->root->symbol->field_4;
}

static __forceinline GdfState *State()
{
    GdfState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
tagSBV *SbvAddNode(tagBV *, tagSBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFreeRemaining(tagBV *, tagSBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
int WvmIsMBSpecialOverlap(tagSYM *, tagSYM *);
void GdfUpdateDeadKillForAliasedSyms();
// A stand-in for the function in nonequiv.cpp: this build has to see that the pool is not read, for then the call
// passes no argument, as in the original.
__declspec(noinline) tagBV *GdfCalcUserNonEquivBaseSyms(tagMEMPOOL)
{
    return BvAllocPbv(GlobalPool);
}
tagBLOCK *GdfFindStartOfLoop(tagBLOCK *);
void GdfCalcLiveDead(tagBLOCK *, tagBLOCK *);
void GdfModifyLoopBottomLiveOut(tagBLOCK *);
void GdfInstrLiveDead(Tuple *, tagBV *, tagBV *, Tuple **);

void GdfTermGenKillForAvail(unsigned char);
void GdfKillSymList(tagSYM *);
void GdfGenAliases(unsigned);
tagSBV *SbvGetNode(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long FbvCount(tagBV *);
unsigned char GdfIsSymLive(tagSYM *, tagBV *);
unsigned char GdfIsSymDead(tagSYM *, tagBV *);
void GdfSetSymDead(Tuple *, tagBV *, tagBV *);
void GdfHandleExitGoto(Tuple *, int);
void GdfZeroGenKillForAvail();
void GdfUpdateGenKillForAvail(Tuple *);
void GdfKillExpr(tagSYM *, tagSYM *);
void GdfUpdateDeadIndirList(tagSYM *, unsigned);
Tuple *GoptFindPrevTupNoArgPopState(Tuple *, Tuple *);
void GoptRewriteDeadPopState(Tuple *);
void GoptRehashMemRefs(Tuple *);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *, void *);
unsigned char GoptWvmCanCopyPropValue(tagSYM *, tagSYM *, Tuple *);
tagSYM *HshEnterAssign(Tuple *, unsigned char);
void HshRemoveFromAssignList(tagSYM *, tagSYM *);
tagSYM *ItfSimplePasIndex(unsigned);
int ItfPasInterf(unsigned, unsigned);
int ItfPartialInterf(Tuple *, Tuple *);
Tuple *ItfUseInRange(Tuple *, Tuple *, Tuple *);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeTmpReg(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void SymSetSyDef(tagSYM *, Tuple *);
unsigned long MapOpcode(unsigned long);
enum FPMOperation { FPM_OP_15 = 0x15 };
unsigned char FPMOperationIsAllowed(FPMOperation);
__declspec(noreturn) void assert(const unsigned short *, int);

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(GlobalPool);
    set->pool = GlobalPool;
    return set;
}

// SbvAlloc, in line: an empty free list is filled with ten nodes at once, and the first of them is returned.
static __forceinline tagSBV *TakeNode(tagBV *set)
{
    int pool = set->pool;
    tagSBV *node = State()->pools.first[pool];
    if (node) {
        State()->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        State()->pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        State()->pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvFreeList, in line: all nodes go to the end of the free list.
template<int At> static __forceinline void ReturnNodes(tagBV *set)
{
    if (set->head) {
        int pool = set->pool;
        if (State()->pools.first[pool])
            State()->pools.last[pool]->next = set->head;
        else
            State()->pools.first[pool] = set->head;
        for (tagSBV *node = set->head; node; node = node->next) {
            if (!node->next) {
                State()->pools.last[pool] = node;
                break;
            }
        }
        set->head = 0;
    }
}

// SbvFreeNode, in line.
template<int At> static __forceinline void ReturnNode(tagBV *set, tagSBV *node)
{
    int pool = set->pool;
    tagSBV *before = set->head;
    while (before && before->next != node)
        before = before->next;
    if (before)
        before->next = node->next;
    else
        set->head = node->next;
    node->next = 0;
    if (State()->pools.first[pool])
        State()->pools.last[pool]->next = node;
    else
        State()->pools.first[pool] = node;
    State()->pools.last[pool] = node;
}

// A copy fills the nodes that the set has, adds new ones when they run out and frees those that are left over.
template<int At, bool InLine> static __forceinline void CopySet(tagBV *set, tagBV *other)
{
    tagSBV *unused = set->head;
    tagSBV *copy = unused;
    for (tagSBV *from = other->head; from; from = from->next) {
        if (!unused) {
            if (InLine) {
                tagSBV *added = TakeNode(set);
                if (!copy) {
                    added->next = set->head;
                    set->head = added;
                } else {
                    added->next = copy->next;
                    copy->next = added;
                }
                copy = added;
            } else {
                copy = SbvAddNode(set, copy);
            }
        } else {
            copy = unused;
            unused = unused->next;
        }
        copy->firstBit = from->firstBit;
        copy->bits = from->bits;
    }
    while (unused) {
        tagSBV *rest = unused->next;
        SbvFreeNode(set, unused);
        unused = rest;
    }
}

// The set gets every bit of the other one.
template<int At> static __forceinline void IncludeSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        SbvCopy(set, other);
        return;
    }
    tagSBV **slot = &set->head;
    tagSBV *entry = *slot;
    tagSBV *included = other->head;
    do {
        if (!included)
            return;
        unsigned long wanted = included->firstBit;
        if (entry->firstBit >= wanted) {
            if (entry->firstBit > wanted) {
                tagSBV *inserted = SbvAlloc(set);
                inserted->firstBit = wanted;
                inserted->next = entry;
                *slot = inserted;
                entry = inserted;
            }
            entry->bits |= included->bits;
            included = included->next;
        }
        slot = &entry->next;
        entry = *slot;
    } while (entry);
    for (; included; included = included->next) {
        tagSBV *appended = SbvAlloc(set);
        appended->firstBit = included->firstBit;
        appended->bits = included->bits;
        *slot = appended;
        slot = &appended->next;
    }
}

// IncludeSet for the walk over a block's successors. The new node becomes the current one before it is linked, not after:
// the original has the two orders in the two places.
template<int At> static __forceinline void JoinSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        SbvCopy(set, other);
        return;
    }
    tagSBV **slot = &set->head;
    tagSBV *entry = *slot;
    tagSBV *included = other->head;
    do {
        if (!included)
            return;
        unsigned long wanted = included->firstBit;
        if (entry->firstBit >= wanted) {
            if (entry->firstBit > wanted) {
                tagSBV *inserted = SbvAlloc(set);
                inserted->firstBit = wanted;
                inserted->next = entry;
                entry = inserted;
                *slot = inserted;
            }
            entry->bits |= included->bits;
            included = included->next;
        }
        slot = &entry->next;
        entry = *slot;
    } while (entry);
    for (; included; included = included->next) {
        tagSBV *appended = SbvAlloc(set);
        appended->firstBit = included->firstBit;
        appended->bits = included->bits;
        *slot = appended;
        slot = &appended->next;
    }
}

// Every bit of the other set leaves the set.
template<int At> static __forceinline void ExcludeSet(tagBV *set, tagBV *other)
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

// Only the bits that both sets have stay.
template<int At, bool InLine> static __forceinline void IntersectSet(tagBV *set, tagBV *other)
{
    tagSBV *common = other->head;
    tagSBV *current = set->head;
    if (!common) {
        if (InLine)
            ReturnNodes<At>(set);
        else
            SbvFreeList(set);
        return;
    }
    while (current) {
        if (!common) {
            SbvFreeRemaining(set, current);
            return;
        }
        tagSBV *following;
        unsigned long right = common->firstBit;
        unsigned long left = current->firstBit;
        if (left == right) {
            current->bits &= common->bits;
            following = current->next;
            if (!current->bits)
                SbvFreeNode(set, current);
            common = common->next;
        } else if (left < right) {
            following = current->next;
            SbvFreeNode(set, current);
        } else {
            following = current;
            common = common->next;
        }
        current = following;
    }
}

// SbvSetBit, in line.
template<int At> static __forceinline void AddBit(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *found = *link;
    while (found) {
        if (found->firstBit >= first)
            break;
        link = &found->next;
        found = *link;
    }
    if (!found || found->firstBit != first) {
        found = TakeNode(set);
        found->firstBit = first;
        found->next = *link;
        *link = found;
    }
    found->bits |= BIT_masks[bit & 63];
}

// SbvGetNode, in line.
template<int At> static __forceinline tagSBV *NodeOf(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = set->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

// SbvClrBit, in line.
template<int At> static __forceinline void RemoveBit(tagBV *set, unsigned long bit)
{
    tagSBV *victim = NodeOf<121>(set, bit);
    if (victim) {
        victim->bits &= BIT_clear_masks[bit & 63];
        if (!victim->bits)
            ReturnNode<At>(set, victim);
    }
}

// A symbol operand: a register or a variable. The mask in a local keeps the full-width `and` of the original.
template<int At> static __forceinline int IsSymbol(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The kind of an operand; the loops ask only for operands that exist.
static __forceinline unsigned char CheckedKind(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->kind;
}

// The operand names a symbol with one known definition; such symbols keep their state in the symbol, not in the sets.
template<int At> static __forceinline bool HasDefinition(Tuple *leaf)
{
    return IsSymbol<At>(leaf) && leaf->sym->def;
}

static __forceinline bool Covers(tagSYM *sym, tagSYM *part)
{
    return sym->offset <= part->offset && sym->offset + sym->size >= part->offset + part->size;
}

static __forceinline bool Overlaps(tagSYM *part, tagSYM *sym)
{
    return part->offset < sym->offset + sym->size && sym->offset < part->offset + part->size;
}

// A variable that keeps its value in memory whatever the function does.
template<int At> static __forceinline bool IsExcluded(tagSYM *sym)
{
    return sym->root->symbol && sym->symbol && (sym->symbol->flags & 0x400);
}

// The marks that an earlier pass left on the operands' symbols.
template<int At> static __forceinline void ClearMarks(Tuple *leaf)
{
    for (; leaf; leaf = leaf->next) {
        if (IsSymbol<At>(leaf)) {
            tagSYM *sym = leaf->sym;
            sym->flags &= 0xff9f;
            sym->live = 0;
            sym->dead = 0;
            leaf->operandFlags &= ~0x4000u;
        } else if (leaf->kind == 6) {
            tagSYM *base = leaf->sym;
            if (base) {
                base->live = 0;
                base->dead = 0;
            }
        }
    }
}

static __forceinline void ClearSymbolMarks(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *stop = first->prev;
    for (tagBLOCK *block = last; block != stop; block = block->prev) {
        for (Tuple *t = block->marker->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->opcode == 0x553 && Read_intrinsic(t) == 0xde) {
                Tuple *use = Tuple::FindUse(t, 0);
                if (use->opcode == 0x510 && IsSymbol<0>(use->dst)) {
                    tagSYM *sym = use->dst->sym;
                    if (Read_symbol(sym->root) && Read_symbol(sym->root)->storage == 1 && KindOf(use->dst->sym) == 1 && !TypeOf(use->dst->sym))
                        sym->symbol->field_40 |= 2;
                }
            }
            ClearMarks<1>(t->src);
            ClearMarks<2>(t->dst);
        }
    }
}

static __forceinline int IsInLoop(tagBLOCK *block)
{
    return block->loop != 0;
}

static __forceinline bool ClosesLoop(tagBLOCK *block)
{
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
        if (arc->destination->number <= block->number)
            return 1;
    return 0;
}

// The next instruction of the block, or 0.
static __forceinline Tuple *FindInstruction(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

static __forceinline void SetsOfAliases(unsigned index)
{
    tagBV *direct = tls_0.state.directAliases[index];
    tagBV *indirect = tls_0.state.indirectAliases[index];
    IncludeSet<1>(State()->liveGen, direct);
    ExcludeSet<1>(State()->liveKill, direct);
    IncludeSet<2>(State()->deadKill, indirect);
    ExcludeSet<1>(State()->deadGen, indirect);
}

// What a block does to the two sets, worked out again from its instructions, last one first.
//
// The two switches name every kind of operand that can come, so their defaults are never reached: a destination is a
// register, a variable, an indirection or a set of locations. A source can also be a constant or an address, but not an
// operand of kind 10 (GdfInstrLiveDead asserts that); the original's jump table for the sources has a null address there
// and the code in front of it does not test the range.
static __forceinline void BlockLiveDead(tagBLOCK *block)
{
    tls_0.state.liveGen = block->liveGen;
    tls_0.state.liveKill = block->liveKill;
    tls_0.state.deadGen = block->deadGen;
    tls_0.state.deadKill = block->deadKill;
    ReturnNodes<11>(State()->liveGen);
    ReturnNodes<11>(State()->liveKill);
    ReturnNodes<11>(State()->deadGen);
    ReturnNodes<11>(State()->deadKill);
    ReturnNodes<15>(block->liveIn);
    ReturnNodes<15>(block->liveOut);
    ReturnNodes<11>(block->deadIn);
    ReturnNodes<11>(block->deadOut);
    if (!block->next)
        SbvCopy(block->liveOut, tls_0.state.liveAtExit);

    for (Tuple *t = block->last->prev; t != block->marker; t = t->prev) {
        if (!(t->flags & 1) || t->opcode == 0x529)
            continue;
        if (tls_0.state.field_de62 && Read_field_25(t) == 4)
            continue;
        if (t->field_25 == 1 || t->field_25 == 2)
            continue;
        if (t->field_25 == 0x12 && !tls_0.state.field_de65)
            continue;

        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            switch (CheckedKind(dst)) {
            case 1:
            case 2: {
                if (HasDefinition<3>(dst))
                    break;
                tagSYM *written = dst->sym;
                if (IsExcluded<1>(written->root))
                    break;
                for (tagSYM *part = written->root; part; part = part->nextEquiv) {
                    if (Covers(written, part)) {
                        unsigned long bit = part->bitIndex;
                        AddBit<21>(State()->liveKill, bit);
                        RemoveBit<31>(State()->liveGen, bit);
                        AddBit<21>(State()->deadGen, bit);
                        RemoveBit<31>(State()->deadKill, bit);
                    }
                }
                if (written->address && written->address->opcode == 0x4fe)
                    GdfKillSymList(written);
                break;
            }
            case 6: case 11:
                break;
            default:
                __assume(0);
            }
        }
        for (Tuple *src = t->src; src; src = src->next) {
            switch (CheckedKind(src)) {
            case 1:
            case 2: {
                if (HasDefinition<3>(src))
                    break;
                tagSYM *read = src->sym;
                if (IsExcluded<2>(read->root))
                    break;
                unsigned long used = read->bitIndex;
                AddBit<23>(State()->liveGen, used);
                RemoveBit<33>(State()->liveKill, used);
                for (tagSYM *member = read->root; member; member = member->nextEquiv) {
                    if (member == read || Overlaps(member, read)) {
                        used = member->bitIndex;
                        RemoveBit<33>(State()->deadGen, used);
                        AddBit<23>(State()->deadKill, used);
                    }
                    if (tls_0.state.field_123f4 && WvmIsMBSpecialOverlap(member, read)) {
                        SbvSetBit(State()->liveGen, used);
                        SbvClrBit(State()->liveKill, used);
                    }
                }
                break;
            }
            case 6:
                SetsOfAliases(src->indirectPas);
                break;
            case 11:
                GdfGenAliases(src->pas);
                break;
            case 3: case 4: case 5: case 7: case 8: case 9:
                break;
            default:
                __assume(0);
            }
        }
    }
    IntersectSet<1, false>(State()->deadGen, tls_0.state.deadAtExit);
}

// @ 0x1009ea20 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,117,33,34,35,36,37,38,91,92,93,94,95,96,97,98,99,100,51,39,52,53,54,55,56,57,116,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,80,81,82,83,84,85,86,87,40,41,42,106,88,89,90,107,32,102,58,108,109,110,111,112,113,114,115,103,104,105,411,74,75,76,77,78,79,43,363,364,358,359,360,361,362,365,387,388,389,390,391,401,334,335,353,354,355,396,463,398,399,404,467,406,407,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,336,337,134,135,136,137,138,139,140,338,339,141,142,143,144,145,146,147,148,149,150,151,152,153,154,156,157,158,159,160,161,162,163,290,291,238,239,240,164,165,241,242,294,295,243,244,245,246,303,304,247,248,249,250,251,252,292,293,254,166,167,168,175,176,177,180,181,182,183,184,185,186,187,188,189,190,191,192,195,196,197,215,216,217,218,219,220,288,289,224,225,226,227,228,229,286,287,234,202,203,204,205,206,207,208,209,210,340,341,342,343,344,345,346,230,231,232,233,198,235,199,200,201,221,222,223,236,237,315,316,317,394,253,169,170,296,297,171,172,173,174,305,306,155~,193,194~,298,299,313,314,255,256,257,258,259,260,261,262,504,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,509,347,212,213,214,300,301,302,393,178,179,445,446,447,448,491,492,449,450,427,428,429,430,482,483,431,432,433,434,435,436,485,486,437,438,318,319,320,321,322,323,324,325,326,327,328,329,330,331,311,312,211,350,351,352,375,307,308,309,310,410,451,452,453,454,455,456,332,333,400,384,385,386,496,497,457,458,459,460,461,462,416,470,471,405,397,408,409,419,420,421,422,423,424,348,349,395,376,377,366,367,368,369,392,413,412,356,357,439,440,441,442,443,444,473,506,507,370,371,372,373,374,378,379,380,44,101,45,46,47,48,49,50,417,418,381,382,383,488,489,472,503~,415,465,466,508,511,513,464,505,468,425,426,512,514,414,481,493/474,475,476,477,478,479,480,484,487,490,494,495,469,498,402,403,499,500,501,502,510; lines docs/forced/1009ea20b.txt
void GdfRemoveDeadStores(tagBLOCK *first, tagBLOCK *last)
{
    if (!last->next)
        SbvCopy(last->liveOut, State()->liveAtExit);
    ClearSymbolMarks(first, last);
    GdfUpdateDeadKillForAliasedSyms();
    tls_0.state.deadIndirs = 0;
    tls_0.state.live = NewSet();
    tls_0.state.dead = NewSet();
    tls_0.state.killed = NewSet();
    tls_0.state.deadAtExit = GdfCalcUserNonEquivBaseSyms(GlobalPool);

    tagBLOCK *stop = first->prev;
    for (tagBLOCK *block = last; block != stop; block = block->prev) {
        tls_0.state.inLoop = block->loop ? 1 : 0;
        bool closesLoop = ClosesLoop(block);
        if (closesLoop) {
            tagBLOCK *start = GdfFindStartOfLoop(block);
            tagLOOP *loop = start->loop;
            if (loop && loop->last == start && loop->first)
                start = loop->first;
            tagBLOCK *before = start->prev;
            for (tagBLOCK *body = block; body != before; body = body->prev)
                BlockLiveDead(body);
            GdfCalcLiveDead(start, block);
        }
        tagARC *arc = block->outgoing;
        if (arc && !(block->flags & 0x200000)) {
            tagBLOCK *successor = arc->destination;
            CopySet<1, true>(block->liveOut, successor->liveIn);
            CopySet<2, false>(block->deadOut, successor->deadIn);
            for (arc = arc->nextOut; arc; arc = arc->nextOut) {
                tagBLOCK *other = arc->destination;
                JoinSet<3>(block->liveOut, other->liveIn);
                IntersectSet<2, true>(block->deadOut, other->deadIn);
            }
            if (closesLoop && tls_0.state.field_de61)
                GdfModifyLoopBottomLiveOut(block);
        }

        tagBV *live = block->liveIn;
        tagBV *dead = block->deadIn;
        CopySet<1, true>(live, block->liveOut);
        CopySet<2, false>(dead, block->deadOut);
        while (tagSYM *indir = tls_0.state.deadIndirs) {
            tls_0.state.deadIndirs = State()->deadIndirs->nextDead;
            indir->dead = 0;
        }

        bool hasCall = false;
        Tuple *previous;
        for (Tuple *t = block->last->prev; t != block->marker; t = previous) {
            previous = t->prev;
            if (t->flags & 1) {
                if (t->kind == 12)
                    hasCall = true;
                GdfInstrLiveDead(t, live, dead, &previous);
            }
        }
        IntersectSet<3, true>(dead, tls_0.state.deadAtExit);
        if (hasCall && !FindInstruction(block->marker))
            tls_0.state.changed = 1;
    }

    if (tagBV *set = tls_0.state.deadAtExit) {
        SbvFreeList(set);
        int pool = set->pool;
        set->nextFree = tls_0.state.pools.vectors[pool];
        tls_0.state.pools.vectors[pool] = set;
    }
    GdfTermGenKillForAvail(0);
}

#define VERIFY(line, condition) if (!(condition)) assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globdf.c", line)

CHECKED_READ(next)
CHECKED_READ(dst)
CHECKED_READ(kind)
CHECKED_READ(live)
CHECKED_READ(def)

CHECKED_READ(src)
CHECKED_READ(sym)
CHECKED_READ(line)

template<int At> static __forceinline unsigned char TestBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = NodeOf<At>(set, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// SbvSetBit and SbvClrBit, in line, with calls for the allocation and the release of a node.
static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *found = *link;
    while (found && found->firstBit < first) {
        link = &found->next;
        found = *link;
    }
    if (!found || found->firstBit != first) {
        found = SbvAlloc(set);
        found->firstBit = first;
        found->next = *link;
        *link = found;
    }
    found->bits |= BIT_masks[bit & 63];
}

template<int At> static __forceinline void ClearBit(tagBV *set, unsigned long bit)
{
    tagSBV *victim = NodeOf<At>(set, bit);
    if (victim) {
        victim->bits &= BIT_clear_masks[bit & 63];
        if (!victim->bits)
            SbvFreeNode(set, victim);
    }
}

template<int At> static __forceinline unsigned char IsLive(tagSYM *sym, tagBV *live)
{
    if (!sym->def)
        return TestBit<At>(live, sym->bitIndex);
    return sym->live;
}

template<int At> static __forceinline unsigned char IsDead(tagSYM *sym, tagBV *dead)
{
    if (!sym->def)
        return TestBit<At>(dead, sym->bitIndex);
    return sym->dead;
}

// Whether nothing reads the symbol: it is dead, or no symbol that shares memory with it is live. The three functions
// differ in what the compiler took in line.
template<int At> static __forceinline bool IsUnusedInLine(Tuple *leaf, tagBV *live, tagBV *dead)
{
    if (IsDead<106>(leaf->sym, dead))
        return true;
    for (tagSYM *part = leaf->sym->root; part; part = part->nextEquiv)
        if ((part == leaf->sym || Overlaps(part, leaf->sym)) && IsLive<122>(part, live))
            return false;
    return true;
}

CHECKED_READ(offset)
CHECKED_READ(size)

template<int At> static __forceinline bool IsUnusedTest(tagSYM *sym, tagSYM *part, tagBV *live, tagBV *dead)
{
    if (sym->def ? sym->dead : SbvTestBit(dead, sym->bitIndex))
        return true;
    for (; part; part = part->nextEquiv)
        if ((part == sym || Overlaps(part, sym)) && (part->def ? part->live : SbvTestBit(live, part->bitIndex)))
            return false;
    return true;
}

template<int At> static __forceinline bool IsUnused(tagSYM *sym, tagBV *live, tagBV *dead)
{
    if (GdfIsSymDead(sym, dead))
        return true;
    for (tagSYM *part = sym->root; part; part = part->nextEquiv)
        if ((part == sym || Overlaps(part, sym)) && GdfIsSymLive(part, live))
            return false;
    return true;
}

// GdfSetAliasSymsLive, in line: every symbol of a set of locations is read.
template<int At> static __forceinline void SetAliasSymsLive(unsigned index, tagBV *live, tagBV *dead)
{
    if (index >= tls_0.state.aliasCount)
        index = tls_0.state.extraAliases[index - State()->aliasCount].index;

    tagSYMLIST *link = tls_0.state.aliasLists[index];
    tagSYMLIST *parent = 0;
    while (link) {
        tagSYM *sym = link->sym;
        if (sym->storage == 0xc) {
            parent = link;
            link = sym->members;
            // The path of an empty group goes on through the parent.
            if (!link) {
                link = parent->next;
                continue;
            }
            sym = link->sym;
        }
        if (!IsExcluded<120>(sym->root)) {
            if (!IsLive<120>(sym, live)) {
                if (At == 120)
                    SbvSetBit(live, sym->bitIndex);
                else
                    SetBit(live, sym->bitIndex);
            }
            for (tagSYM *part = sym->root; part; part = part->nextEquiv)
                ClearBit<121>(dead, part->bitIndex);
        }
        link = link->next;
        if (!link && parent) {
            link = parent->next;
            parent = 0;
        }
    }
}

// GdfUpdateDeadIndirList, in line: indirect variables that the locations may touch come off the list of dead ones.
static __forceinline void KeepDeadIndirs(unsigned pas)
{
    if (!pas) {
        while (tagSYM *indir = tls_0.state.deadIndirs) {
            tls_0.state.deadIndirs = tls_0.state.deadIndirs->nextDead;
            indir->dead = 0;
        }
    } else {
        tagSYM *kept = 0;
        while (tagSYM *indir = tls_0.state.deadIndirs) {
            tls_0.state.deadIndirs = State()->deadIndirs->nextDead;
            if (ItfPasInterf(pas, indir->address->base->symbol->pas))
                indir->dead = 0;
            else {
                indir->nextDead = kept;
                kept = indir;
            }
        }
        tls_0.state.deadIndirs = kept;
    }
}

static __forceinline bool IsFloat(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

// Tuples that the search for the instruction after a branch passes over.
static __forceinline bool IsNote(Tuple *t)
{
    if (t->field_25 == 1 || t->field_25 == 2 || t->field_25 == 0x12)
        return true;
    if (t->kind == 0x14 && t->opcode == 0x58f && t->probe->code == 5)
        return true;
    return t->opcode == 0x5a0;
}

template<int At> static __forceinline Tuple *NextLabelOrInstruction(Tuple *t, int *passed)
{
    for (t = t->next; t; t = t->next) {
        if (IsNote(t)) {
            if (passed)
                *passed = 1;
            continue;
        }
        if ((t->flags & 1) || t->kind == 0x1a)
            break;
    }
    return t;
}

// A conditional branch: one to the exit or around nothing goes away.
static __forceinline bool IsConditional(Tuple *t)
{
    return t->field_3c || t->opcode == 0x54d ||
           ((unsigned)t->opcode > 0x5bb && !((unsigned)t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f ||
                                            t->opcode == 0x6ae || t->opcode == 0x6af));
}

// Whether the code at a label starts with the way out of the function.
static __forceinline bool LeadsToExit(Tuple *label)
{
    do {
        label = NextLabelOrInstruction<1>(label, 0);
        if (!label)
            return false;
        if (label->opcode == 0x54e || label->opcode == 0x54c)
            return true;
    } while (!(label->flags & 1));
    return false;
}

static __forceinline unsigned IsDefined(tagSYMBOL *symbol)
{
    unsigned defined = symbol->field_3b >> 15 & 1;
    __assume(defined < 2);
    return defined;
}

static __forceinline unsigned IsPure(tagSYMBOL *symbol)
{
    unsigned flags = symbol->field_3f;
    return flags & 4;
}

// A call may change something besides its operands, unless its function is known to be pure.
static __forceinline unsigned char CallHasSideEffect(Tuple *t)
{
    if (Read_kind(t) != 0xe)
        return 1;
    tagSYMBOL *callee = Tuple::GetCallFeSym(t);
    if (callee) {
        if (callee->flags & 0x80)
            return 1;
        if (callee->storage == 4 && IsDefined(callee)) {
            CallSummary *summary = callee->summary;
            if (summary->bottomUp.get_ipIsNoReturn())
                return 1;
        }
    }
    if (!tls_0.state.field_dd2c && callee && callee->storage == 4 && IsPure(callee))
        return 0;
    return Tuple::QueryCallSideEffect(t);
}

// The result of a call or an intrinsic function is dead, but it cannot go away.
static __forceinline void ForgetDefinition(Tuple *dst)
{
    if (IsSymbol<116>(dst) && dst->sym->storage == 3) {
        tagSYM *sym = dst->sym;
        if (!sym->root->nextEquiv)
            sym->def = 0;
        else
            SymSetSyDef(sym, 0);
        if (Read_kind(dst) == 1)
            Tuple::ChangeToSym(dst);
    }
}

// A move for the exception tables that reads a live symbol.
static __forceinline bool MovesLiveSymbol(Tuple *t, tagBV *live)
{
    if (tls_0.state.field_de62 && t->opcode == 0x510 && Read_field_25(t) == 4) {
        if (Read_field_25(t) != 4)
            return false;
        Tuple *src = t->src;
        if (IsSymbol<116>(src))
            return GdfIsSymLive(src->sym, live) ? true : false;
        VERIFY(0xb69, src->get_kind() == 7);
        VERIFY(0xb6a, !src->next);
    }
    return false;
}

static __forceinline bool IsArgumentList(Tuple *t)
{
    return Read_intrinsic(t) == 0xdf || Read_intrinsic(t) == 0xde;
}

static __forceinline bool IsBlockFill(Tuple *t)
{
    return Read_intrinsic(t) == 0xad || Read_intrinsic(t) == 0xac;
}

// A store through a pointer whose variable is dead: nothing before the next store there may read it.
static __forceinline bool IsStoreRemovable(Tuple *t, Tuple *dst)
{
    if (!dst->sym->dead)
        return false;
    Tuple *base = dst->src;
    if (IsSymbol<116>(base) && base->sym->def)
        return false;
    Tuple *found = 0;
    Tuple *end = 0;
    unsigned long available = base->sym->bitIndex;
    GdfZeroGenKillForAvail();
    GdfUpdateGenKillForAvail(t);
    for (Tuple *last = t->next; last; last = last->next) {
        if (!(last->flags & 1))
            continue;
        for (Tuple *leaf = last->dst; leaf; leaf = leaf->next) {
            if (leaf->kind == 6) {
                if (!Tuple::CmpLeafs(leaf, dst)) {
                    if (SbvTestBit(tls_0.state.killed, available))
                        return false;
                    found = leaf;
                    end = last;
                    break;
                }
            } else if (IsSymbol<116>(leaf))
                GdfKillExpr(leaf->sym, 0);
        }
        if (found)
            break;
        GdfUpdateGenKillForAvail(last);
    }
    if (ItfUseInRange(t->next, end, found))
        return false;
    if (Tuple::QuerySideEffectHelper(t, 1))
        return false;
    return true;
}

// A call whose results are sets of locations: each has to be one symbol that nobody reads.
static __forceinline bool IsCallRemovable(Tuple *t, tagBV *live, tagBV *dead)
{
    for (Tuple *src = t->src->next; src; src = src->next) {
        Tuple *def;
        if (IsSymbol<116>(src) && src->sym->def && (def = Read_def(src->sym))->opcode == 0x524) {
            Tuple *address = def->src;
            if (IsSymbol<116>(address) && address->sym->def && Read_kind(Read_def(address->sym)) == 0x12 &&
                Read_intrinsic(Read_def(address->sym)) == 0xdf)
                return false;
        }
    }
    Tuple *next;
    for (Tuple *dst = t->dst; dst; dst = next) {
        next = dst->next;
        if (Read_kind(dst) != 0xb)
            return false;
        unsigned index = dst->pas;
        if (index >= tls_0.state.aliasCount)
            index = tls_0.state.extraAliases[index - State()->aliasCount].index;
        if (tls_0.state.field_ecdc && TestBit<114>(State()->field_ecdc, index))
            return false;
        if (!tls_0.state.aliasSets[index])
            return false;
        tagSYMLIST *list = tls_0.state.aliasLists[index];
        if (!list || list->next)
            return false;
        tagSYM *sym = list->sym;
        if (sym->storage == 0xc || FbvCount(State()->aliasSets[index]) != 1 || Tuple::CallSideEffectCardinality(t) > 1)
            return false;
        if (!IsUnused<2>(sym, live, dead))
            return false;
    }
    Tuple::FreeList(t->dst);
    t->dst = 0;
    return true;
}

// An instruction that writes no symbol.
static __forceinline bool IsWriteRemovable(Tuple *t, Tuple *dst, tagBV *live, tagBV *dead)
{
    if (dst->kind == 6 && dst->sym)
        return IsStoreRemovable(t, dst) ? true : false;
    // Read again on purpose: with one variable for both tests the compiler jumps over this one, which the original does not.
    unsigned char kind = dst->kind;
    if (kind == 0xb && Read_kind(t) == 0x12 && IsBlockFill(t)) {
        tagSYM *sym = ItfSimplePasIndex(dst->pas);
        // memset or memcpy: it can go away when nobody reads the symbol.
        if (sym) {
            if (!IsUnused<1>(sym, live, dead)) {
                tls_0.state.keepsResult = 1;
                return false;
            }
            for (Tuple *src = t->src; src; src = src->next)
                if (IsSymbol<116>(src) && src->sym->def && Tuple::QuerySideEffectHelper(Read_def(src->sym), 1))
                    return false;
            return true;
        }
    }
    if (Read_kind(t) == 0xe && kind == 0xb)
        return IsCallRemovable(t, live, dead) ? true : false;
    return false;
}

static __forceinline unsigned IsForwarded(tagSYM *sym)
{
    __assume(sym != 0);
    unsigned forwarded = sym->root->symbol->field_40 >> 1 & 1;
    __assume(forwarded < 2);
    return forwarded;
}

// The variable itself, when the operand reaches a local one through its address.
static __forceinline Tuple *DirectOperand(Tuple *dst)
{
    if (dst->kind == 6) {
        Tuple *base = dst->src;
        if (IsSymbol<116>(base)) {
            tagSYM *sym = base->sym;
            if (Read_symbol(sym->root) && Read_symbol(sym->root)->storage == 1 && KindOf(Read_sym(base)) == 1 &&
                !TypeOf(Read_sym(base)) && IsForwarded(Read_sym(base)))
                dst = base;
        }
    }
    return dst;
}

// `tmp = value; variable = tmp;` where nothing else reads tmp: the first instruction gets the result of the second.
static __forceinline bool JoinCopy(Tuple *t, tagBV *live, tagBV *dead)
{
    Tuple *before = t->prev;
    if (before->opcode != 0x510)
        return false;
    Tuple *result = before->dst;
    Tuple *src = t->src;
    if (Read_kind(result) != 2 || Read_kind(src) != 2)
        return false;
    if (IsSymbol<116>(Read_dst(t)) && Read_dst(t)->sym->def)
        return false;
    if (Read_field_25(before) || Read_field_25(t))
        return false;
    tagSYM *sym = src->sym;
    tagSYM *written = result->sym;
    tagSYM *part = sym->root;
    // The two offsets are read through the operands again, though `sym` and `written` hold the symbols: the original loads
    // them anew.
    if (written->root != part ||
        !(Read_offset(src->sym) <= Read_offset(result->sym) && sym->offset + sym->size >= written->offset + written->size) ||
        sym->size != written->size)
        return false;
    if (!IsUnusedTest<1>(sym, part, live, dead))
        return false;
    if (Tuple::QuerySideEffectDst(result) || Tuple::QuerySideEffectHelper(t, 1))
        return false;
    if (tls_0.state.field_123f4 && !GoptWvmCanCopyPropValue(sym, written, before->src))
        return false;
    for (Tuple *other = t->src->next; other; other = other->next)
        if ((other->operandFlags & 0x80) && other->sym == sym)
            return false;
    if (tls_0.state.field_de04 && IsSymbol<116>(t->dst) &&
        SbvTestBit(tls_0.state.field_dd90, t->dst->sym->bitIndex))
        return false;
    if (IsFloat(written->type) && written->root->symbol && before->src->kind == 6 && t->dst->kind == 6 &&
        ItfPartialInterf(before->src, t->dst))
        return false;

    TupleType type = result->type;
    Tuple *joined = Tuple::ReplaceAndUnlinkDst(before, result, t->dst);
    Tuple::Free(result);
    if (joined->kind == 2) {
        tagSYM *old = joined->sym;
        tagSYM *equiv = SymMakeEquiv(old, type, joined->type.Size(), 0);
        joined->sym = equiv;
        if (equiv != old) {
            if (equiv->storage == 3 && !equiv->def) {
                equiv->field_b |= 4;
                old->field_b |= 4;
            }
        } else if (equiv->storage == 3 && !equiv->def &&
                   (Read_sym(t->src)->root->symbol ||
                    (t->src->sym->storage == 3 && !t->src->sym->def && (t->src->sym->field_b & 4))) &&
                   !FPMOperationIsAllowed(FPM_OP_15)) {
            equiv->field_b |= 4;
        }
        joined->type.bits = type.bits;
    } else {
        joined->type.bits = type.bits;
        if (joined->kind == 6 && joined->sym)
            GoptRehashMemRefs(before);
    }
    if (before->assigned)
        HshEnterAssign(before, 1);
    if (t->assigned && IsSymbol<116>(Read_dst(t)))
        HshRemoveFromAssignList(Read_dst(t)->sym, t->assigned);
    if (IsSymbol<116>(joined) && joined->sym->storage == 3)
        return true;
    before->line = Read_line(t);
    return true;
}

static __forceinline bool WritesGlobal(Tuple *t)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (IsSymbol<116>(dst)) {
            unsigned long bit = dst->sym->bitIndex;
            tagSBV *node = SbvGetNode(tls_0.state.field_dd90, bit);
            if (node && (node->bits & BIT_masks[bit & 63]))
                return true;
        }
    return false;
}

static __forceinline void RemoveInstruction(Tuple *t, Tuple **next)
{
    if (tls_0.state.inLoop)
        tls_0.state.field_de66 = 1;
    tls_0.state.field_de64 = 1;
    if ((tls_0.state.function->flags & 0x200000) && t->kind == 0x12 && Read_intrinsic(t) == 0xba4) {
        *next = GoptFindPrevTupNoArgPopState(t, *next);
        GoptRewriteDeadPopState(t);
    }
    if (tls_0.state.worklist)
        tls_0.state.worklist = GoptListRemove(State()->worklist, t);
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

static __forceinline bool CoversKnown(tagSYM *whole, tagSYM *part)
{
    if (whole->offset > Read_offset(part))
        return false;
    int end = whole->offset + whole->size;
    return end >= part->offset + part->size;
}

// A destination is a register, a variable, an indirection or a set of locations; the default is never reached.
static __forceinline void KillResults(Tuple *t, tagBV *live, tagBV *dead)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        switch (dst->kind) {
        case 1:
        case 2: {
            tagSYM *sym = dst->sym;
            if (!IsLive<122>(sym, live) && !tls_0.state.keepsResult)
                dst->operandFlags |= 0x4000;
            if (sym->def) {
                for (tagSYM *part = sym->root; part; part = part->nextEquiv)
                    if (CoversKnown(sym, part)) {
                        part->live = 0;
                        part->dead = 1;
                    }
            } else {
                for (tagSYM *part = sym->root; part; part = part->nextEquiv)
                    if (Covers(sym, part)) {
                        unsigned long bit = part->bitIndex;
                        RemoveBit<123>(live, bit);
                        AddBit<128>(dead, bit);
                    }
            }
            if (tls_0.state.deadIndirs && t->opcode == 0x510)
                GdfUpdateDeadIndirList(dst->sym, 0);
            break;
        }
        case 6: {
            tagSYM *indir = dst->sym;
            if (indir && !indir->dead) {
                indir->dead = 1;
                indir->nextDead = tls_0.state.deadIndirs;
                tls_0.state.deadIndirs = indir;
            }
            break;
        }
        case 11:
            if (t->get_kind() == 0x12 && IsBlockFill(t)) {
                tagSYM *filled = ItfSimplePasIndex(dst->pas);
                if (filled) {
                    Tuple *whole = t->src->sym->def->src;
                    tagSYM *sym = whole->sym;
                    if (sym->root == filled->root) {
                        Tuple *length = Read_src(t)->next->next->sym->def->src;
                        if (Read_kind(length) == 7 && length->offset == sym->size)
                            GdfSetSymDead(whole, live, dead);
                    }
                }
            }
            break;
        default:
            __assume(0);
        }
    }
    // Two halves of one 8-byte symbol, written together, kill the whole symbol.
    if (t->kind == 0x15 && t->opcode == 0x555 && t->dst) {
        Tuple *low = t->dst;
        if (IsSymbol<116>(low) && IsFloat(low->type) && t->dst->next && IsSymbol<116>(Read_next(low)) && IsFloat(Read_next(low)->type)) {
            tagSYM *sym = low->sym;
            tagSYM *high = Read_next(low)->sym;
            tagSYM *root = sym->root;
            if (root == high->root && sym->offset == 0 && sym->size == 4 && high->offset == 4 && high->size == 4 &&
                root->size == 8) {
                low->operandFlags &= ~0x4000u;
                low->sym = root;
                GdfSetSymDead(low, live, dead);
                low->sym = sym;
            }
        }
    }
}

// The switch names every kind of source operand that there is: the original has neither a range test nor an empty entry in
// its jump table.
static __forceinline void ReadOperands(Tuple *t, tagBV *live, tagBV *dead)
{
    for (Tuple *src = t->src; src; src = src->next) {
        switch (src->kind) {
        case 1:
        case 2: {
            tagSYM *sym = src->sym;
            if (!sym->def) {
                if (!IsLive<120>(sym, live)) {
                    src->operandFlags |= 0x4000;
                    AddBit<128>(live, sym->bitIndex);
                }
                for (tagSYM *part = sym->root; part; part = part->nextEquiv) {
                    unsigned long bit = part->bitIndex;
                    if (part == sym || Overlaps(part, sym))
                        ClearBit<121>(dead, bit);
                    if (tls_0.state.field_123f4 && WvmIsMBSpecialOverlap(part, sym))
                        SbvSetBit(live, bit);
                }
            } else {
                if (!IsLive<120>(sym, live)) {
                    src->operandFlags |= 0x4000;
                    sym->live = 1;
                }
                for (tagSYM *part = sym->root; part; part = part->nextEquiv)
                    if (part == sym || Overlaps(part, sym))
                        part->dead = 0;
            }
            break;
        }
        case 6:
            SetAliasSymsLive<120>(src->indirectPas, live, dead);
            KeepDeadIndirs(src->indirectPas);
            break;
        case 11:
            SetAliasSymsLive<130>(src->pas, live, dead);
            KeepDeadIndirs(src->pas);
            break;
        case 10:
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globdf.c", 0xe9e);
        case 3: case 4: case 5: case 7: case 8: case 9:
            break;
        default:
            __assume(0);
        }
    }
}

// The bodies tell this build which registers the two calls leave alone.
__declspec(noinline) unsigned char SbvTestBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = NodeOf<99>(set, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) unsigned long Tuple::get_opcode()
{
    return opcode;
}

// @ 0x100a0490 forced 0,1,2,3,4,5,6,7,8,9,10,11,361,12,13,14,15,16,17,18,19,24,25,26,27,28,29,196,197,30,31,32,33,34,35,36,37,38,645,646,160,161,162,249,252,253,251,163,164,165,250,166,167,168,169,170,171,172,173,53,54,55,56,58,39,40,41,90,91,92,93,441,94,95,96,44,45,59,60,22,73,74,75,176,177,23,46,47,48,102,103,104,105,106,107,389,390,108,109,116,117,315,318,319,317,118,119,120,316,121,122,123,97,98,158,159,99,100,101,349,350,42,43,558,559,335,336,337,80,81,82,83,84,85,86,87,88,89,391,392,393,394,466,449,450,486,511,487,521,489,490,491,451,452,453,454,458,459,492,616,462,463,464,465,494,495,496,497,498,499,500,110,111,387,388,628,112,113,114,115,49,50,51,52,179,180,181,182,186,187,188,189,256,257,258,184,185,259,260,261,262,263,264,265,266,267,277,278,279,338,339,269,272,273,274,275,276,198,199,200,201,227,228,229,202,203,204,647,648,232,205,206,207,233,234,235,236,237,238,240,241,242,243,244,245,246,247,248,382,383,239,386,230,231,20,76,77,351,407,408,352,353,354,355,356,124,126,156,385,127,128,129,130,131,132,133,134,135,136,137,138,139,140,226,141,142,143,144,145,515,516,517,518,540,557,550,551,542,543,519,520,254,255,62,63,64,65,66,212,213,67,68,69,652,653,214,70,71,72,215,216,217,218,219,220,222,223,224,467,468,469,470,471,472,473,369,370,208,209,221,374,345,346,347,348,545,546,284,285,309,286,287,288,289,290,292,293,57,193,194,195,332,333,334,371,372,373,586,125,146,147,148,149,150,151,152,375,376,377,378,379,380,381,433,434,21,78,79,210,211,330,331,480,357,190,191,192,359,360~,283,358,291,295,296,297,414,415,522,225~,301,302,303,304,305,306,313,314,529,530,270,268,271,365,366,367,368,438,298,299,300,307,308~,340,418,503,402,403,404,405,406,419,420,421,422,423,439,440~,183,157,323,384,324,413,178,474,475,476,477,343,344,506,507,508,523,524,395,396,397,398,442,443,444,445,446,447,526,527,528,553,554,555,320,321,322,325,326,327,605,328,329,424,425,426,427,428,429,430,280,153,154,155,435,436,437,479,493,460,461,614,615~,431,432,525,504,512,539,505,399,400,401,603,604~,455,456,457~,531,532,533,552,548,549,547,478,509,510~,541,556~,564,565,566,513,514,538~,448,488,560,561,562,501,502,620,624,481,482,621,622,623,544,409,410,617,626,627,588,589/590,591,411,412,592,593,594,595,596,597,598,599,483,484,485,534,535,536,537,567,568,569,570,572,573,574,576,577,579,581,582,584,600,601,602,585,583,580,578,575,571,563,606,607,608,609,310,311,312,362,363,364,416,417,281,282,610,341,342,611,612,613,618,619,625,294,629,630,631,632,633,634,635,636,637,638,639,640,641,642,643,644,587,174,175,649,650,651,654,655,656,61; lines docs/forced/100a0490.txt
void GdfInstrLiveDead(Tuple *t, tagBV *live, tagBV *dead, Tuple **next)
{
    if (t->field_25 == 1 || t->field_25 == 2)
        return;
    ++tls_0.state.instructions;
    bool remove;
    if (tls_0.state.field_de62 && Read_field_25(t) == 3) {
        remove = false;
    } else {
        for (;;) {
            Tuple *dst = Read_dst(t);
            if (!dst) {
                if (t->opcode == 0x577 && !t->src && !t->dst)
                    remove = true;
                else if (Read_kind(t) == 0x11 && IsConditional(t) && !(t->flags & 8)) {
                    remove = false;
                    int passed = 0;
                    Tuple *after = t;
                    do {
                        after = NextLabelOrInstruction<1>(after, &passed);
                        if (!after)
                            break;
                        if (after->kind == 0x1a && t->src->sym->label == after) {
                            GdfHandleExitGoto(t, passed);
                            if (passed)
                                return;
                            remove = true;
                            break;
                        }
                        if (after->opcode == 0x54e || after->opcode == 0x54c) {
                            GdfHandleExitGoto(t, 1);
                            return;
                        }
                    } while (!(after->flags & 1));
                    if (!remove && LeadsToExit(t->src->sym->label)) {
                        GdfHandleExitGoto(t, 0);
                        remove = true;
                    }
                }
                else
                    remove = false;
                break;
            }
            if (t->opcode == 0x510 && !Tuple::CmpLeafs(dst, t->src) && !Tuple::QuerySideEffectHelper(t, 1)) {
                remove = true;
                break;
            }
            tls_0.state.keepsResult = 0;
            dst = DirectOperand(dst);
            if (!IsSymbol<116>(dst)) {
                remove = IsWriteRemovable(t, dst, live, dead);
                break;
            }
            if (!IsUnusedInLine<106>(dst, live, dead)) {
                tls_0.state.keepsResult = 1;
                remove = false;
                break;
            }
            if (MovesLiveSymbol(t, live)) {
                remove = false;
                break;
            }
            if (!(Read_kind(t) == 0xe ? CallHasSideEffect(t) : Tuple::QuerySideEffectHelper(t, 1))) {
                remove = true;
                break;
            }

            // The instruction does something else as well: only the result can go away.
            if (t->opcode == 0x583 || (t->opcode == 0x553 && IsArgumentList(t))) {
                if (Tuple::QuerySideEffectDst(dst)) {
                    remove = false;
                    break;
                }
                // va_start whose list is only passed on: the list gets a variable of its own.
                if (t->opcode == 0x553 && Read_intrinsic(t) == 0xdf) {
                    VERIFY(0xb9a, IsSymbol<116>(t->src) && t->src->sym->def);
                    Tuple *address = Read_def(t->src->sym);
                    VERIFY(0xb9e, address->opcode == 0x50d);
                    if (IsSymbol<115>(address->src) && address->src->sym->def) {
                        Tuple *call = Read_def(address->src->sym);
                        if (call->opcode == 0x545 && Tuple::QuerySideEffectHelper(call, 1)) {
                            VERIFY(0xbad, call->src->next);
                            Tuple *argument = Read_next(call->src);
                            VERIFY(0xbae, IsSymbol<116>(argument) && argument->sym->def);
                            Tuple *load = Read_def(argument->sym);
                            VERIFY(0xbb2, load->opcode == 0x50d);
                            VERIFY(0xbb3, IsSymbol<116>(load->src) && load->src->sym->def);
                            Tuple *start = Read_def(load->src->sym);
                            VERIFY(0xbb7, start->opcode == 0x553);
                            VERIFY(0xbb8, Read_intrinsic(start) == 0xde);
                            __int64 size = start->src->sym->def->src->value;
                            tagSYM *list = SymMakeUserVar(newname(6, (long)size, 1, (tagMEMPOOL)0, 4, 0));
                            Tuple *old = load->src;
                            Tuple::ReplaceSrc(load, old, Tuple::MakeDataAddr(0x4fc, list));
                        }
                    }
                }
                remove = true;
                break;
            }
            // Except for a call and the like, a dead result goes to a register that is only clobbered.
            unsigned char kind = t->get_kind();
            if (!(kind == 0xe || kind == 0x12 || (kind == 0x15 && t->get_opcode() == 0x555))) {
                if (!Tuple::QuerySideEffectDst(dst) && (t->kind == 0xd || t->kind == 0xc)) {
                    tagSYM *unused = SymMakeTmpReg(dst->type);
                    unused->def = t;
                    Tuple::RemoveDst(t, dst);
                    dst = Tuple::MakeReg(0x4fb, unused->type, unused, unused);
                    Tuple::AppendDst(t, dst);
                }
                if (Read_kind(dst) == 1 && dst->offset) {
                    tagSYM *sym = dst->sym;
                    if (sym->storage == 3 && sym->def) {
                        Tuple *clobber = Tuple::MakeExcept(0x577, dst->type);
                        Tuple::AppendSrc(clobber, dst);
                        Tuple::InsertAfter(t, clobber);
                        if (t->opcode == 0x53d)
                            t->opcode = MapOpcode(0x52d);
                    }
                }
                remove = false;
                break;
            }
            if (Tuple::QuerySideEffectDst(dst)) {
                ForgetDefinition(dst);
                remove = false;
                break;
            }
            Tuple::RemoveDst(t, dst);
            if (!t->dst) {
                remove = false;
                break;
            }
        }
    }
    // In the original this loop has two ways in: an instruction that stays enters at the top, with the test for a copy to
    // join, and one that goes away enters at the bottom, with the test for a write to a global. The labels in the loop say
    // just that. (A flag in place of the second entry stays in a register and is tested on every round.)
    switch (remove) {
    case false:
        do {
            if (t->opcode != 0x510 || !JoinCopy(t, live, dead)) {
                KillResults(t, live, dead);
                ReadOperands(t, live, dead);
                return;
            }
    default:
            ;
        } while (tls_0.state.field_de04 && WritesGlobal(t));
    }
    RemoveInstruction(t, next);
}
