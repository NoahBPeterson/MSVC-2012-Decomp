// Global optimisation: equivalence classes, reaching definitions and flow-arc/tuple deletion.
// build: /Oi
#include "tuple.h"
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(field_24)

CHECKED_READ(kind)

CHECKED_READ(flags)
CHECKED_READ(field_a)
CHECKED_READ(field_20)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord g_100013b4[];

struct tagLOOP;

enum tagMEMPOOL : int { Mempool_8 = 8, Mempool_13 = 13 };

struct tagSBV {
    unsigned long firstBit;             // +0
    unsigned low;                       // +4
    unsigned high;                      // +8
    tagSBV *next;                       // +c
};

struct tagBV {
    tagSBV *head;                       // +0
    unsigned char pool;                 // +8, bit fields
    unsigned bitCount;                  // +8, bits 8..31
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagBV *__fastcall SbvCreateFrom(tagBV *src);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);

struct tagGOPTLIST;
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *head, tagGOPTLIST *node, void *extra);
void __fastcall GoptRemove(Tuple *t);
void __fastcall GdfNoteDeadStore(Tuple *t);
struct tagGRAPH;
struct tagFLOWGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
void __fastcall FgCorrectDominatorsGraph(tagFLOWGRAPH *graph);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
void __fastcall SymFree(tagSYM *sym);
void __fastcall GdfUpdateRangeAvail(tagBLOCK *a, tagBLOCK *b);
void __fastcall GdfAvailableExpressions(tagBLOCK *a, tagBLOCK *b);
tagBLOCK *__fastcall LoptGetLastBlock(void *loop);
tagBV *__fastcall GoptCountLoopAvailOut(void *loop);
void __fastcall GoptOptimizeLoopHelper(void *loop, void *func);
void __fastcall GoptDeleteTuples(tagBLOCK *blk, int flag);
unsigned __fastcall MapOpcode(unsigned op);
int __fastcall HasVolatile(Tuple *t);
unsigned char __fastcall GoptLocalForwardCopyPropagation(Tuple *t);
unsigned char __fastcall GoptLocalReverseCopyPropagation(Tuple *t);
int __fastcall IsCompatibleWith(void *type, void *other);
Tuple *__fastcall ReplaceDst(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall ChangeLeafType(Tuple *a, Tuple *b, TupleType type);
Tuple *__fastcall ChangeToSym(Tuple *a, Tuple *b);

struct TupleRemove {
    static void Remove(Tuple *t, int flag);
    static void RemoveBranch(Tuple *t);
    static void RemoveSwitch(Tuple *t);
    static void RemoveLabel(Tuple *t);
};

struct GloboptTls {
    char pad_0[0xde10];
    tagBV *candidates;                  // +0xde10, bit set of equiv-class candidates
    char pad_1[0xde3c - 0xde14];
    tagBV *singleUseList;               // +0xde3c
    Tuple *nextTuple;                   // +0xde40
    char pad_2[0xde48 - 0xde44];
    unsigned char domValid;             // +0xde48
    char pad_3[0xde50 - 0xde49];
    unsigned char rebuildFlowGraph;     // +0xde50
    char pad_4[0xde58 - 0xde51];
    unsigned char localFlag;            // +0xde58
    char pad_5[0xde74 - 0xde59];
    tagGOPTLIST *goptList;              // +0xde74
};
extern __declspec(thread) GloboptTls tls_0;

// An expression is compromised when a value in its class was defined by a store that the compiler marked as writing
// through a pointer.
// @ 0x100592b0 open other: the build keeps the TLS base in a stack slot and uses different registers for the two inner walks
bool __fastcall GoptIsCompromisedExpression(Tuple *t)
{
    GloboptTls *tls = &tls_0;
    if (tls->localFlag)
        return false;
    tagSYM *sym = (tagSYM *)t->dst->field_24;
    Tuple *def = (Tuple *)sym->field_1c;
    if (!def)
        return false;
    Tuple *list = *(Tuple **)((char *)sym + 0x44);
    if (!list)
        return false;
    if (*(int *)list != 0)
        return false;
    if (def->opcode == 0x51a || def->opcode == 0x510)
        return false;
    if (SbvTestBit(tls->candidates, sym->field_20))
        return t->opcode == 0x510;
    if (t->opcode == 0x510)
        return true;
    for (Tuple *p = list;;) {
        tagSYM *s = (tagSYM *)p->next->field_24;
        if (SbvTestBit(tls->candidates, s->field_20))
            return true;
        tagSYM *s2 = (tagSYM *)t->dst->field_24;
        if (s2->field_20 == s->field_20)
            return true;
        p = p->next;
        if (!p)
            return false;
    }
}

// Build the conservative set of expressions reaching the end of a loop.
// @ 0x101564e0 open 92% other: the build rotates the block and sparse-word tests, uses a different kind register and omits four bytes of stack padding
void __fastcall GoptBuildConservativeReaching(tagLOOP *loop)
{
    struct Block {
        Block *next;
        char field_4[0x18];
        Tuple *first, *end;
        char field_24[0x44];
        tagBV *reaching;
    };
    struct Loop { char field_0[0x14]; Block *first, *last; };

    Loop *l = (Loop *)loop;
    for (Block *b = l->first; ; b = b->next) {
        if (b == l->last->next)
            return;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *dst = t->dst;
            if (!dst || Read_kind(dst) != 2)
                continue;
            if (!((1u << Read_kind(dst)) & 6) || !dst->sym->field_1c)
                continue;
            tagSYM *sym = t->indirectSym;
            if (!sym)
                sym = (tagSYM *)Read_field_24(dst);

            unsigned bit = sym->field_20;
            tagBV *set = l->last->reaching;
            unsigned chunk = bit & ~63u;
            // Walk links so a missing word can be inserted before the first greater one.
            tagSBV **slot = &set->head;
            tagSBV *node;
            for (;;) {
                node = *slot;
                if (node) {
                    if (node->firstBit < chunk) {
                        slot = &node->next;
                        continue;
                    }
                    if (node->firstBit == chunk)
                        break;
                }
                node = SbvAlloc(set);
                node->firstBit = chunk;
                node->next = *slot;
                *slot = node;
                break;
            }

            node->low |= (unsigned)BIT_masks[bit & 63];
            node->high |= (unsigned)g_100013b4[bit & 63];
        }
    }
}

struct tagGRAPHEDGE {
    void *field_0;
    tagGRAPHEDGE *next;             // 0x04
};
struct tagGRAPHNODE {
    tagGRAPHNODE *next;
    tagGRAPHNODE *prev;             // 0x04
    tagGRAPHEDGE *preds;            // 0x08
    tagGRAPHEDGE *succs;            // 0x0c
};
// A block as the flow graph sees it.
struct FlowBlock : tagGRAPHNODE {
    char field_10[8];
    unsigned flags;                 // 0x18: 0x2000000 when its tuples are deleted
    char field_1c[0x80];
    BitWord **dominators;           // 0x9c: a bit for every block that dominates this one
    char field_a0[0x18];
    unsigned long number;           // 0xb8
};
struct tagGRAPH { tagGRAPHNODE *first; };
struct tagFLOWGRAPH : tagGRAPH {};
struct FlowFunc {
    char field_0[8];
    tagFLOWGRAPH *graph;             // 0x08
};

struct FlowTls {
    char field_0[0xde48];
    unsigned char changed;          // arcs were deleted since the graph was built
};
extern __declspec(thread) FlowTls tls_8;
CHECKED_READ(changed)

// Delete a flow arc. When the block it led to is left without predecessors, delete the tuples and arcs of every block
// that it dominates.
// @ 0x10156f10 forced 0,1,2,3,4,5,6,16,7,8,9,14,15,11,12,13,17,10; reg _arc$1 edx
void __fastcall GoptDeleteFlowArc(tagBLOCK *from, tagBLOCK *to, tagFUNC *f, int flag)
{
    FlowFunc *func = (FlowFunc *)f;
    FlowBlock *target = (FlowBlock *)to;
    if (from) {
        if (Read_changed(&tls_8) && !target->preds->next)
            FgCorrectDominatorsGraph(func->graph);
        GrDeleteEdge(func->graph, GrFindEdge((tagGRAPHNODE *)from, target));
    }
    if (!target->preds) {
        for (FlowBlock *block = (FlowBlock *)func->graph->first; block; block = (FlowBlock *)block->next) {
            if (block->flags & 0x2000000)
                continue;
            unsigned long number = target->number;
            if (((*block->dominators)[number >> 6] & BIT_masks[number & 63]) || (!block->preds && block->prev)) {
                block->flags |= 0x2000000;
                GoptDeleteTuples((tagBLOCK *)block, flag);
                while (tagGRAPHEDGE *arc = block->succs)
                    GrDeleteEdge(func->graph, arc);
            }
        }
    }
    tls_8.changed = 1;
}

// Remove all tuples of a block, handling the special tuple kinds on the way.
// @ 0x10157000 open other: the compiler uses a different register for the tuple list and places the cold dead-store path out of line
void __fastcall GoptDeleteTuples(tagBLOCK *blk, int flag)
{
    Tuple *end = (Tuple *)((char *)blk + 0x20);
    for (Tuple *t = ((Tuple *)((char *)blk + 0x1c))->next; t != end;) {
        Tuple *next = t->next;
        GloboptTls *tls = &tls_0;
        if (flag) {
            if (t->flags & 1)
                GdfNoteDeadStore(t);
        } else if (tls->goptList) {
            tls->goptList = GoptListRemove(tls->goptList, (tagGOPTLIST *)t, 0);
        }
        switch (t->kind) {
        case 0x11:
            TupleRemove::RemoveBranch(t);
            break;
        case 0x13:
            TupleRemove::RemoveSwitch(t);
            break;
        case 0x16:
        case 0x1a:
            if (!t->src)
                TupleRemove::RemoveLabel(t);
            break;
        default:
            if (t->opcode == 0x528)
                TupleRemove::RemoveBranch(t);
            else
                TupleRemove::Remove(t, 0);
            break;
        }
        Tuple *sym = t->src ? *(Tuple **)((char *)t->src + 0x24) : 0;
        if (sym) {
            unsigned char k = sym->kind;
            if (((1u << k) & 6) != 0) {
                if (*(void **)((char *)sym + 0x18)) {
                    if (*(int *)((char *)*(void **)((char *)sym + 0xc) + 0x10) != 0)
                        SymSetSyDef((tagSYM *)*(void **)((char *)sym + 0xc), 0);
                    else {
                        *(Tuple **)((char *)sym + 0x18) = 0;
                        ChangeToSym(sym, t->src);
                    }
                }
            }
        }
        t = next;
    }
}

// Reverse copy propagation: replace a copy's destination with its source when the two are compatible.
// @ 0x10064210 open 81% other: the compiler keeps the source and destination in different registers and merges the two failure tails
unsigned char __fastcall GoptLocalReverseCopyPropagation(Tuple *t)
{
    Tuple *src = t->src;
    if (Read_kind(src) != 1)
        return 0;
    Tuple *old = t->dst;
    if (((1u << Read_kind(old)) & 6) == 0)
        return 0;
    tagSYM *sym = (tagSYM *)old->field_24;
    if (!sym || !*(int *)((char *)sym + 0x18))
        return 0;
    Tuple *prev = (Tuple *)sym->field_24;
    if (!prev)
        return 0;
    if (!(*(int *)((char *)prev + 0x18) && *(int *)((char *)*(void **)((char *)prev + 0xc) + 0x10)))
        return 0;
    if (!IsCompatibleWith(&t->type, &prev->type))
        return 0;
    if (Read_kind(prev) != 0xc)
        return 0;
    Tuple *use = (Tuple *)prev->dst;
    Tuple *s2 = (Tuple *)use->field_24;
    if (Read_kind(s2) == 1 && (void *)s2 == *(void **)((char *)use + 0x28) && use == (Tuple *)s2) {
        Tuple *r = ReplaceDst(prev, use, old);
        Tuple *base = (Tuple *)r->field_24;
        if (*(int *)((char *)base + 0x18)) {
            if (*(int *)((char *)*(void **)((char *)base + 0xc) + 0x10) != 0)
                SymSetSyDef((tagSYM *)*(void **)((char *)base + 0xc), prev);
            else
                *(Tuple **)((char *)base + 0x18) = prev;
            ChangeLeafType(prev, r, t->type);
        }
        TupleRemove::Remove(t, 0);
        if (!*(int *)((char *)s2 + 0x3c) && !*(int *)((char *)s2 + 0x48))
            SymFree((tagSYM *)s2);
        return 1;
    }
    return Tuple::FindPrevInstrBB(t) == prev ? 1 : 0;
}

// IndirMap::AddIndir: record the bit vector of indirect definitions for a tuple.
// @ 0x100cee50 open layout: the original moves the insertion of a fresh map entry to the cold area
struct IndirMap {
    void AddIndir(Tuple *t);
    void *table;
};

void IndirMap::AddIndir(Tuple *t)
{
    tagSYM *sym = (tagSYM *)t->src;
    unsigned bit = sym->field_20;
    unsigned chunk = bit & ~63u;
    tagBV *bv = 0;
    void *entry = *(void **)table;
    while (entry && *(unsigned char *)((char *)entry + 0xd) != 0 && *(unsigned *)((char *)entry + 0x10) < bit)
        entry = *(void **)((char *)entry + 8);
    if (entry && *(unsigned *)((char *)entry + 0x10) == bit)
        bv = *(tagBV **)((char *)entry + 0x10);
    else {
        bv = BvAllocPbv(Mempool_13);
        *(unsigned char *)((char *)bv + 4) = 0xd;
    }
    if (!bv)
        return;
    tagSBV *node = bv->head;
    if (node) {
        while (node->firstBit < chunk)
            node = node->next;
        if (node && node->firstBit == chunk) {
            node->low |= (unsigned)BIT_masks[bit & 63];
            node->high |= (unsigned)g_100013b4[bit & 63];
        }
    } else {
        node = SbvAlloc(bv);
        node->firstBit = chunk;
        node->next = bv->head;
        node->low |= (unsigned)BIT_masks[bit & 63];
        node->high |= (unsigned)g_100013b4[bit & 63];
        bv->head = node;
    }
}
