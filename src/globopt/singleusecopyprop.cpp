// Folding a copy into its only use: the pass over the whole function (globopt.obj).
// build: ltcg /O2 /Ob1
//
// One walk over the blocks, in order. For every candidate symbol in hand ("active") two lists are kept: the assignments
// that reach this point and the uses seen since. GoptSingleUseCpropUse decides at each use whether one of those
// assignments can be folded into it, marks it COPY_FOLDS and puts it on the symbol's `folds`. Whatever makes a fold
// wrong or useless afterwards marks the assignment COPY_STAYS, and that is final.
#include "cse_cprop.h"
#include "accessors.h"

CHECKED_READ(sym)
CHECKED_READ(opcode)
CHECKED_READ(definition)

// Tuple::cseState during this pass.
enum {
    COPY_FOLDS = 0xa,                               // a use was found that this assignment can be folded into
    COPY_STAYS = 0xb,
};

enum { FIRST_OPCODE_TABLE = 0x528 };

struct tagARC {
    tagARC *nextSucc;                               // 0x00
    tagARC *nextPred;                               // 0x04
    tagBLOCK *from;                                 // 0x08
    tagBLOCK *to;                                   // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    int field_4;
    tagARC *preds;                                  // 0x08
    tagARC *succs;                                  // 0x0c
    char field_10[0xc];
    Tuple *first;                                   // 0x1c: its KIND_BLOCK tuple
    Tuple *last;                                    // 0x20
    char field_24[8];
    tagBV *liveIn;                                  // 0x2c
    tagBV *liveOut;                                 // 0x30
    char field_34[0x84];
    int number;                                     // 0xb8: in the order of the walk
    char field_bc[8];
    tagGOPTLIST *copyState;                         // 0xc4: the active symbols at its end, with their lists
    int copyStateUsers;                             // 0xc8: successors that still have to read it
};

struct tagFLOW {
    tagBLOCK *first;
};

struct tagFUNC {
    char field_0[8];
    tagFLOW *flow;                                  // 0x08
};

struct tagSYMBOL {
    char field_0[0x49];
    unsigned char field_49;
};

struct tagSBVNEXTPOS {
    int field_0[3];
};

#define END_OF_ACTIVE ((tagSYM *)-1)                // ends the list through tagSYM::nextActive

struct ThreadState {
    char field_0[0xde3c];
    tagBV *candidates;                              // 0xde3c: the candidate symbols
    char field_de40[0xde68 - 0xde40];
    tagBLOCK *instrBlock;                           // 0xde68: the block GoptSetInstrBlock gives to an expression
    char field_de6c[4];
    tagGOPTLIST *freeNodes;                         // 0xde70: free list nodes
    tagGOPTLIST *changed;                           // 0xde74: the statements to optimise again
    char field_de78[0xec14 - 0xde78];
    tagBV *liveOutside;                             // 0xec14: symbols that are live outside the function's normal flow
    char field_ec18[0x1073c - 0xec18];
    int probeKind;                                  // 0x1073c
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103e7930;                        // the type of a block copy's size

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvFree(tagBV *bv);
tagSYM *SymKeyToSym(unsigned long key);
void SymSetSyDef(tagSYM *sym, Tuple *def);
int WpaSymIsUserRestrict(tagSYM *sym);
int WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *symbol);
int ItfTotalInterf(Tuple *a, Tuple *b);
unsigned long MapOpcode(unsigned long op);
Tuple *OptInstrExpr(Tuple *t);
void SduMoveTreeBefore(Tuple *where, Tuple *tree);
int SduWalkTree(Tuple *tree, unsigned char (__fastcall *visit)(Tuple *, int *));

void GoptListInit();
void GoptListTerm();
void GoptListAlloc();
void GoptListFree(tagGOPTLIST **list);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item);
tagGOPTLIST *GoptListAddUnique(tagGOPTLIST *list, Tuple *item);
void GoptRemove(Tuple *t);
Tuple *GoptFindTreeTop(Tuple *t);
Tuple *GoptConstantFold(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void GoptCheckTooCheapCse(Tuple *t);
void GoptCheckTooCheapCseTree(Tuple *t);
unsigned char GoptSetInstrBlock(Tuple *t, int *);
unsigned char GoptSingleUseCopyPropLegal(Tuple *def, Tuple *use, tagSYM *sym);
unsigned char GoptSingleUseCopyPropOptimizeExprOk(Tuple *t, tagSYM *sym);
void GoptSingleUseCpropAliasRefIndex(unsigned pas);
void GoptSingleUseCpropAliasRefSym(tagSYM *sym);
void GoptSingleUseCpropDef(tagSYM *sym, Tuple *def, Tuple *instr, unsigned char unique);
void GoptSingleUseCpropUse(tagSYM *sym, Tuple *use, Tuple *instr, unsigned char merged);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The helpers that this function has in line. `At` only numbers the uses: the original was built with a profile, which
// weighs each inlined copy on its own, and a copy with a name of its own can be given its own counts.
template<int At> static __forceinline tagGOPTLIST *ListPush(tagGOPTLIST *list, void *item)
{
    if (!State()->freeNodes)
        GoptListAlloc();
    tagGOPTLIST *node = State()->freeNodes;
    State()->freeNodes = node->next;
    node->tuple = (Tuple *)item;
    node->next = list;
    return node;
}

template<int At> static __forceinline tagGOPTLIST *ListAddUnique(tagGOPTLIST *list, Tuple *item)
{
    for (tagGOPTLIST *n = list; n; n = n->next)
        if (n->tuple == item)
            return list;
    if (!State()->freeNodes)
        GoptListAlloc();
    tagGOPTLIST *node = State()->freeNodes;
    State()->freeNodes = node->next;
    node->next = list;
    node->tuple = item;
    return node;
}

template<int At> static __forceinline void ListFree(tagGOPTLIST **list)
{
    tagGOPTLIST *last = *list;
    if (!last)
        return;
    for (; last->next; last = last->next) {
    }
    last->next = State()->freeNodes;
    State()->freeNodes = *list;
    *list = 0;
}

// SbvTestBit's body, with the word's first bit worked out in front of the search.
template<int At> static __forceinline tagSBVNODE *FindNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBVNODE *n = bv->head; n; n = n->next)
        if (n->firstBit >= first) {
            if (n->firstBit != first)
                return 0;
            return n;
        }
    return 0;
}

template<int At> static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = FindNode<At>(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

// GoptSingleUseCpropDef's body for a definition in the instruction stream.
static __forceinline void CpropDef(tagSYM *sym, Tuple *def, Tuple *instr)
{
    for (tagGOPTLIST *reached = sym->defs; reached; reached = reached->next) {
        Tuple *other = reached->tuple;
        if (!ItfTotalInterf(def, other->dst))
            other->cseState = COPY_STAYS;
    }
    ListFree<4>(&sym->defs);
    ListFree<5>(&sym->uses);
    if (instr->opcode != OP_ASSIGN)
        instr->cseState = COPY_STAYS;
    sym->defs = ListPush<2>(sym->defs, instr);
    sym->defs->def = def;
}

// SymSetSyDef only when the symbol has equivalents.
template<int At> static __forceinline void SetDefinition(Tuple *leaf, Tuple *def)
{
    tagSYM *&sym = leaf->sym;                       // c2 reads the operand's symbol again after the test
    if (leaf->sym->root->nextEquiv)
        SymSetSyDef(sym, def);
    else
        sym->definition = def;
}

static __forceinline int Overlaps(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

template<int At> static __forceinline int IsRef(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    int isRef = (1 << kind) & 6;                    // kinds 1 and 2: the operand names a symbol
    if (!isRef)
        return 0;
    return isRef;
}

template<int At> static __forceinline int IsSingleDefRef(Tuple *leaf)
{
    return IsRef<At>(leaf) && Read_definition(Read_sym(leaf));
}

// Stand-ins for four callees that have files of their own. The original was linked knowing which registers each leaves
// alone: FindSrcSym keeps edx (it is built for size, as in src/tuple/findsrcsym.cpp), FindBlock keeps edx too, and
// nothing reads Remove's second argument.
__declspec(noinline) tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item)
{
    if (list) {
        tagGOPTLIST *rest = list->next;
        *item = list->tuple;
        list->next = State()->freeNodes;
        State()->freeNodes = list;
        return rest;
    }
    *item = 0;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->root == sym->root && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x15)
            return (tagBLOCK *)t->index;
        t = t->prev;
    } while (t);
    return 0;
}

// @ 0x1010c770 forced lines docs/forced/1010c770.txt
void GoptSingleUseCopyProp(tagFUNC *func)
{
    if (!State()->candidates)
        return;

    for (Tuple *instr = func->flow->first->first; instr; instr = instr->next)
        instr->pendingFolds = 0;

    tagSYM *candidates = 0;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(State()->candidates, &pos); key != -1; key = SbvNextEx(0, &pos)) {
        tagSYM *candidate = SymKeyToSym(key);
        candidate->nextCandidate = candidates;
        candidates = candidate;
        candidate->isCandidate = 1;
        candidate->isLiveOutside = TestBit<1>(State()->liveOutside, key);
    }
    SbvFree(State()->candidates);
    State()->candidates = 0;
    if (!candidates)
        return;

    GoptListInit();
    Tuple::SetInstrBlock(func);

    Tuple *def;                                     // both are also written through by GoptListPop
    Tuple *tree;
    tagGOPTLIST *parameterDefs = 0;
    tagBLOCK *nextBlock;
    for (tagBLOCK *blk = func->flow->first; blk; blk = nextBlock) {
        nextBlock = blk->next;
        tagSYM *active = END_OF_ACTIVE;

        // What reaches the block: the lists left at the end of the predecessors already walked.
        for (tagARC *in = blk->preds; in; in = in->nextPred) {
            tagBLOCK *pred = in->from;
            if (pred->number >= blk->number)
                continue;
            for (tagGOPTLIST *reaching = pred->copyState; reaching; reaching = reaching->next) {
                tagSYM *known = reaching->sym;
                if (!known->nextActive) {
                    known->nextActive = active;
                    active = known;
                }
                for (tagGOPTLIST *defNode = reaching->defs; defNode; defNode = defNode->next) {
                    Tuple *operand = defNode->def;
                    def = defNode->tuple;
                    known->defs = ListAddUnique<1>(known->defs, def);
                    known->defs->def = operand;
                }
                for (tagGOPTLIST *useNode = reaching->uses; useNode; useNode = useNode->next)
                    GoptSingleUseCpropUse(known, useNode->use, useNode->tuple, 1);
            }
            if (--pred->copyStateUsers == 0) {
                for (tagGOPTLIST *old = pred->copyState; old; old = old->next) {
                    ListFree<1>(&old->defs);
                    ListFree<2>(&old->uses);
                }
                ListFree<3>(&pred->copyState);
            }
        }

        // Where paths meet, a definition goes on only when it is the only one and has exactly one use so far.
        if (!blk->preds || blk->preds->nextPred) {
            for (tagSYM *joined = active; joined != END_OF_ACTIVE; joined = joined->nextActive) {
                if (joined->uses && !joined->uses->next && joined->defs && !joined->defs->next)
                    continue;
                for (tagGOPTLIST *joinDef = joined->defs; joinDef; joinDef = joinDef->next) {
                    def = joinDef->tuple;
                    if (def->cseState != COPY_FOLDS)
                        def->cseState = COPY_STAYS;
                }
            }
        }

        for (Tuple *t = blk->first->next; t != blk->last; t = t->next) {
            if (t->flags & 1) {
                for (Tuple *src = t->src; src; src = src->next) {
                    switch (src->kind) {
                    case 2: {
                        tagSYM *used = src->sym->root;
                        if (!used->isCandidate || WpaSymIsUserRestrict(used))
                            break;
                        if (WpaSymCanBeRestrict(used) && !SSGetIsWpaNoRestrict(used->root->symbol))
                            break;
                        if (!used->nextActive) {
                            used->nextActive = active;
                            active = used;
                        }
                        GoptSingleUseCpropUse(used, src, t, 0);
                        break;
                    }
                    case 6:
                        GoptSingleUseCpropAliasRefIndex(src->index);
                        break;
                    case 0xb:
                        GoptSingleUseCpropAliasRefIndex(src->pas);
                        break;
                    }
                }
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    switch (dst->kind) {
                    case 2: {
                        tagSYM *defined = dst->sym->root;
                        if (!defined->isCandidate)
                            break;
                        if (!defined->nextActive) {
                            defined->nextActive = active;
                            active = defined;
                        }
                        CpropDef(defined, dst, t);
                        break;
                    }
                    case 6:
                        GoptSingleUseCpropAliasRefIndex(dst->index);
                        break;
                    case 0xb:
                        GoptSingleUseCpropAliasRefIndex(dst->pas);
                        break;
                    }
                }

                // A call (but for two intrinsics) and opcode 0x548 end every copy that has no fold yet, and also those
                // with one whose source is a symbol with a single definition.
                if ((t->kind == 0x14 && Read_opcode(t) != 0x58f && !(Read_opcode(t) == 0x577 && (t->field_3c & 1)))
                    || Read_opcode(t) == 0x548
                    || (State()->probeKind == 1 && t->kind == 0xe && t->callee && (t->callee->field_49 & 8))) {
                    for (tagSYM *held = active; held != END_OF_ACTIVE; held = held->nextActive) {
                        for (tagGOPTLIST *heldDef = held->defs; heldDef; heldDef = heldDef->next) {
                            def = heldDef->tuple;
                            if (def->cseState != COPY_FOLDS || IsSingleDefRef<1>(def->src))
                                def->cseState = COPY_STAYS;
                        }
                    }
                }
            } else {
                unsigned char kind = t->kind;
                if (kind == 0x17) {
                    // The function's entry: give each parameter an assignment of its own, removed again below.
                    tagBLOCK *home = Tuple::FindBlock(t);
                    for (tagSYM *param = candidates; param; param = param->nextCandidate) {
                        if (param->storage != 5)
                            continue;
                        param->nextActive = active;
                        active = param;
                        TupleType type = param->type;
                        Tuple *ref = Tuple::MakeSym(OP_SYMREF, type, param);
                        if (type.BaseType() == 6 || type.BaseType() == 7) {
                            Tuple *size = Tuple::MakeIntConst(g_103e7930, (int)type.Size());
                            def = Tuple::MakeMbUnary(OP_BLOCKCOPY, type, ref, ref, size, Tuple::InsertAfter, t);
                            Tuple::SetKind(def, 0xc);
                            def->opcode = MapOpcode(OP_ASSIGN);
                        } else {
                            def = Tuple::MakeUnary(OP_ASSIGN, type, ref, ref, Tuple::InsertAfter, t);
                        }
                        Tuple *paramRef = def->dst;
                        parameterDefs = GoptListPush(parameterDefs, def);
                        GoptSingleUseCpropDef(param, paramRef, def, 0);
                        def->cseState = COPY_STAYS;
                        def->home = home;
                    }
                }
            }
        }

        // The successors already walked are loops this block closes.
        bool inLoop = false;
        tagBV *liveInLoop = 0;
        int backArcs = 0;
        for (tagARC *out = blk->succs; out; out = out->nextSucc) {
            tagBLOCK *succ = out->to;
            if (succ->number <= blk->number) {
                ++backArcs;
                if (!inLoop) {
                    inLoop = true;
                    liveInLoop = succ->liveIn;
                }
            }
        }

        tagBV *liveOut = blk->liveOut;
        for (tagSYM *live = active; live != END_OF_ACTIVE; live = live->nextActive) {
            // A value that lives on has another use: the fold found here would not be its only one.
            if (TestBit<2>(liveOut, live->number)) {
                for (tagGOPTLIST *liveDef = live->defs; liveDef; liveDef = liveDef->next) {
                    def = liveDef->tuple;
                    if (def->cseState == COPY_FOLDS)
                        def->cseState = COPY_STAYS;
                }
            }
            if (live->isLiveOutside) {
                GoptSingleUseCpropAliasRefSym(live);
                GoptListFree(&live->defs);
                GoptListFree(&live->uses);
            } else if (liveInLoop) {
                for (tagSYM *part = live->root; part; part = part->nextEquiv) {
                    if (part != live && !Overlaps(part, live))
                        continue;
                    if (TestBit<3>(liveInLoop, part->number)) {
                        GoptSingleUseCpropAliasRefSym(live);
                        break;
                    }
                }
            }
        }

        int succs = 0;
        for (tagARC *edge = blk->succs; edge; edge = edge->nextSucc)
            ++succs;
        blk->copyStateUsers = succs - backArcs;
        if (blk->copyStateUsers > 0) {
            tagSYM *kept;
            while ((kept = active) != END_OF_ACTIVE) {
                active = kept->nextActive;
                kept->nextActive = 0;
                if (kept->uses || kept->defs) {
                    tagGOPTLIST *saved = blk->copyState = ListPush<3>(blk->copyState, kept);
                    saved->defs = kept->defs;
                    saved->uses = kept->uses;
                    kept->defs = 0;
                    kept->uses = 0;
                }
            }
        } else {
            tagSYM *dropped;
            while ((dropped = active) != END_OF_ACTIVE) {
                active = dropped->nextActive;
                dropped->nextActive = 0;
                GoptListFree(&dropped->defs);
                GoptListFree(&dropped->uses);
            }
        }
    }

    // Collect the folds that nothing spoiled, and count for every instruction the copies that go into it.
    tagGOPTLIST *folds = 0;
    while (tagSYM *folded = candidates) {
        candidates = folded->nextCandidate;
        while (tagGOPTLIST *fold = folded->folds) {
            folded->folds = fold->next;
            def = fold->def;
            Tuple *user = fold->use;
            Tuple *folding = Tuple::FindSrcSym(user, folded);
            if (def->cseState == COPY_FOLDS && (folding->operandFlags & 0x4000)) {
                fold->next = folds;
                user->pendingFolds++;
                folds = fold;
            }
        }
        folded->folds = 0;
        folded->nextCandidate = 0;
    }
    State()->changed = 0;

    // Fold. A copy that still waits for a fold of its own goes to the next round.
    while (folds) {
        tagGOPTLIST *later = 0;
        while (tagGOPTLIST *todo = folds) {
            folds = todo->next;
            def = todo->def;
            char isWaiting = def->pendingFolds;
            if (isWaiting) {
                todo->next = later;
                later = todo;
                continue;
            }
            tagSYM *copied = def->dst->sym;
            Tuple *use = todo->use;
            use->pendingFolds--;
            if (!GoptSingleUseCopyPropLegal(def, use, copied))
                continue;

            SduMoveTreeBefore(use, def);
            if (use->home != def->home) {
                State()->instrBlock = use->home;
                SduWalkTree(def, GoptSetInstrBlock);
            }

            tree = Tuple::Copy(def->src, Mempool_0);
            Tuple *old = Tuple::FindSrcSym(use, copied);
            if (tree->type.bits != old->type.bits) {
                Tuple *convert = Tuple::MakeTmpUnary(OP_CONVERT, old->type, tree, Tuple::InsertBefore, use);
                tree = convert->dst;
                GoptCheckTooCheapCse(convert);
            }
            if ((old->operandFlags & 0x80) && !IsRef<4>(tree))
                tree = Tuple::MakeTmpUnary(OP_ASSIGN, tree->type, tree, Tuple::InsertBefore, use)->dst;
            const TupleType &type = tree->type;
            if (type.BaseType() == 5
                && (use->opcode != OP_ASSIGN || IsSingleDefRef<2>(use->dst))
                && use->opcode != OP_50D) {
                // the assignment rounded the value; something has to go on doing it
                Tuple *round = Tuple::MakeTmpUnary(OP_FPROUND, type, tree, Tuple::InsertBefore, use);
                unsigned line = use->line;
                round->line = line;
                tree = round->dst;
                GoptCheckTooCheapCse(round);
            }
            Tuple::ReplaceSrc(use, old, tree);
            Tuple::Remove(def, 0);
            State()->changed = GoptListRemove(State()->changed, def);

            if (GoptSingleUseCopyPropOptimizeExprOk(use, copied)) {
                switch ((unsigned)use->opcode) {
                case FIRST_OPCODE_TABLE:
                case OP_CBRANCH:
                case 0x546:
                case 0x550:
                case 0x58d:
                    break;
                default: {
                    // OptInstrExpr may put another instruction in place of this one: the symbol follows it.
                    Tuple *result = use->dst;
                    bool isSingleDef = false;
                    if (result && IsSingleDefRef<3>(result)) {
                        isSingleDef = true;
                        SetDefinition<1>(result, 0);
                    }
                    use = OptInstrExpr(use);
                    if (isSingleDef)
                        SetDefinition<2>(use->dst, use);
                    break;
                }
                }
            }
            tree = GoptFindTreeTop(use);
            State()->changed = GoptListAddUnique(State()->changed, tree);
        }
        folds = later;
    }

    for (;;) {
        State()->changed = GoptListPop(State()->changed, (void **)&tree);
        if (!tree)
            break;
        Tuple *top = tree = OptInstrExpr(tree);
        GoptCheckTooCheapCseTree(top);
        if (top->kind == 0x11)
            top = top->src->next->sym->definition;
        GoptConstantFold(top, Tuple::FindBlock(top), func);
    }

    for (;;) {
        parameterDefs = GoptListPop(parameterDefs, (void **)&def);
        if (!def)
            break;
        GoptRemove(def);
    }

    for (Tuple *last = func->flow->first->first; last; last = last->next) {
        if (last->flags & 1)
            last->home = 0;
        if (last->cseState >= COPY_FOLDS && last->cseState <= COPY_STAYS)
            last->cseState = 0;
    }
    GoptListTerm();
}
