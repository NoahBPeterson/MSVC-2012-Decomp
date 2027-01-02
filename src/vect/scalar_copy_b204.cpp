// Vectoriser: splits a counted loop in two, one that takes `count` iterations at a time and a copy that does the rest, and
// tests in front of the first whether it has anything to do.
// build: ltcg
#include "loop_split_b204.h"
#include "context.h"

extern const unsigned char TupCCInverse[];

char *getmem(unsigned pool, unsigned size);
tagSYMBOL *newlabel();
int FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int);
void SymSetSyDef(tagSYM *sym, Tuple *def);
void VNF_ConstructDoLoopGraphHelper(Tuple *loop);
void VNF_CopyDebugTagsAndRegion(Tuple *to, Tuple *from);
void VNF_IncrementalUpdateFlowGraphForDoLoop(tagFUNC *func, Tuple *loop);

// Its own file: tuple/instrblock.cpp. The body stands here because the caller keeps edx over the call
// (docs/codegen.md, Calls and the whole-program link).
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return t->bb;
        t = t->prev;
    } while (t);
    return 0;
}

// Its own file: tupleType/init.cpp. The body shows that the alignment is not read.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// A second caller with another base type, so that the link does not take the first one's for a constant.
TupleType TypeOfSize(TyBaseType base, unsigned short size)
{
    return TupleType(base, size, TYFE_DEFAULT);
}

// The size of a type, read the way the original reads it (the shared TupleType::Size reads it through unsigned short).
static unsigned short SizeOfType(const TupleType &type) { return type.bits & 0xfff; }

static __forceinline void Link(tagBLOCK *a, tagBLOCK *b)
{
    a->next = b;
    b->prev = a;
}

static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (!((SymBase *)sym->base)->next)
        sym->def = def;
    else
        SymSetSyDef(sym, def);
}

// The record behind a loop tuple, and the profile counts that a tuple carries in its field at 0x28 (the counts of the
// tuple's block-or-counts union in the original).
static __forceinline LoopInfo *&LoopOf(Tuple *t) { return *(LoopInfo **)&t->loop; }
static __forceinline LoopCounts *&CountsOf(Tuple *t) { return *(LoopCounts **)&t->field_28; }

static __forceinline tagBLOCK *LastBlock(Tuple *loop) { return Tuple::FindBlock(((LoopInfo *)loop->loop)->exitEnd->prev); }

// @ 0x101a6a10 forced 0,1,2,3,5,20,23,26/4,6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,22,24,25; frame align pad; reg t1042 ecx; reg t1053 eax; reg t1057 eax; reg t1094 ecx
Tuple *sub_101a6a10(tagFUNC *func, Tuple *loop, int count)
{
    LoopInfo *info = LoopOf(loop);
    info->field_14 = Tuple::Copy(info->upper, MEMPOOL_0);
    tlsContext.tls_114e4 = 0;
    Tuple *copy = Tuple::Copy(loop, MEMPOOL_0);
    LoopOf(loop)->field_44 = true;
    LoopOf(copy)->field_44 = true;
    Tuple::InsertAfter(loop, copy);

    // The copy's blocks go behind the loop's.
    tagBLOCK *block = Tuple::FindBlock(loop);
    tagBLOCK *after = LastBlock(loop)->next;
    tagBLOCK *copyBlock = VNF_InsertStmtBlock(func, block, copy);
    VNF_IncrementalUpdateFlowGraphForDoLoop(func, copy);
    Link(block, LoopOf(loop)->entry->bb);
    Link(LastBlock(loop), copyBlock);
    Link(copyBlock, LoopOf(copy)->entry->bb);
    Link(LastBlock(copy), after);
    copyBlock->last = copy->next;
    LoopOf(copy)->sibling = LoopOf(loop)->sibling;
    LoopOf(loop)->sibling = copy;
    LoopOf(copy)->outer = LoopOf(loop)->outer;
    VNF_ConstructDoLoopGraphHelper(copy);

    // The copy starts where the loop stops.
    if (!loop->dst)
        Tuple::AppendDst(loop, Tuple::Copy(LoopOf(loop)->iv, MEMPOOL_0));
    Tuple *start = Tuple::Copy(loop->dst, MEMPOOL_0);
    LoopOf(copy)->lower = start;

    // The loop's new upper bound: upper - trip / count * stride.
    Tuple *upper = Tuple::Copy(LoopOf(loop)->upper, MEMPOOL_0);
    TupleType type = upper->type;
    Tuple *stride = Tuple::Copy(LoopOf(loop)->stride, MEMPOOL_0);
    Tuple *trip = VNF_GenerateTripCount(loop, type, false, loop);
    __int64 step = count;
    Tuple *divisor = Tuple::MakeIntConst(type, step);
    SetDef(trip->sym, 0);
    Tuple::ChangeToSym(trip);
    Tuple *stepVar = Tuple::MakeTmpVar(type);
    Tuple::MakeUnary(OP_ASSIGN, type, stepVar, divisor, Tuple::InsertBefore, loop);
    Tuple *where = LoopOf(loop)->entryEnd;
    Tuple *rest = Tuple::MakeTmpBinary(OP_DIV, type, trip, stepVar, Tuple::InsertBefore, where);
    Tuple *times = rest->dst;
    rest = Tuple::MakeTmpBinary(OP_MUL, type, times, Tuple::Copy(stride, MEMPOOL_0), Tuple::InsertBefore, where);
    Tuple *bound = Tuple::MakeTmpVar(type);
    bound = Tuple::MakeBinary(OP_SUB, type, bound, upper, rest->dst, Tuple::InsertBefore, where);
    info = LoopOf(loop);
    info->upper = Tuple::Copy(bound->dst, MEMPOOL_0);
    LoopOf(loop)->upperDef = bound;
    LoopOf(loop)->divisor = divisor;
    LoopOf(loop)->tripCount = stepVar;
    LoopOf(loop)->stride = Tuple::MakeIntConst(LoopOf(loop)->upper->type, step);
    VNF_InsertStmtBlock(func, block, loop);
    VNF_InsertStmtBlock(func, Tuple::FindBlock(copy), copy);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);

    if (tlsContext.profileMode == 2 && !tlsContext.tls_1075c) {
        LoopCounts *counts = LoopOf(loop)->counts;
        if (counts->flags & 0x10)
            counts->count /= step;
        LoopCounts *copyCounts = LoopOf(copy)->counts;
        if (copyCounts->flags & 0x10)
            copyCounts->count -= counts->count * step;
        if (LoopOf(copy)->field_38) {
            LoopCounts *branch = LoopOf(copy)->branchCounts;
            if (branch->flags & 0x10 && counts->entries > 0) {
                if (!branch->count)
                    branch->count = 1;
                if (!branch->entries)
                    branch->entries = 1;
            }
        }
    }

    // Straight to the copy when the loop would not run at all.
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(copy, label);
    VNF_InsertStmtBlock(func, Tuple::FindBlock(label), copy);
    tagBLOCK *test = Tuple::FindBlock(loop);
    Tuple *before = VNF_InsertStmtBlock(func, test, test->first->next)->first;
    info = LoopOf(loop);
    Tuple *lower = info->lower;
    TupleType compared = info->type;
    Tuple *a = Tuple::ChangeLeafType(Tuple::Copy(lower, MEMPOOL_0), compared);
    Tuple *b = Tuple::ChangeLeafType(Tuple::Copy(upper, MEMPOOL_0), compared);
    Tuple *compare = Tuple::MakeTmpCompare(OP_COMPARE, compared, a, b, Tuple::InsertBefore, before);
    VNF_CopyDebugTagsAndRegion(compare, LoopOf(loop)->origin);
    Tuple *branch = Tuple::MakeBranch(OP_BRANCH, TupCCInverse[LoopOf(loop)->condition], label, compare->dst, compare,
                                      Tuple::InsertBefore, before);
    VNF_CopyDebugTagsAndRegion(branch, LoopOf(loop)->origin);
    if (tlsContext.profileMode == 2 && LoopOf(loop)->branchCounts) {
        CountsOf(branch) = (LoopCounts *)getmem(0, sizeof(LoopCounts));
        *CountsOf(branch) = *LoopOf(loop)->branchCounts;
    }

    // The same when there are fewer than `count` iterations.
    LoopOf(loop)->scalarCount = trip;
    Tuple *least = LoopOf(loop)->tripCount;
    TupleType wide(TY_2, SizeOfType(LoopOf(loop)->type), TYFE_DEFAULT);
    a = Tuple::ChangeLeafType(Tuple::Copy(trip, MEMPOOL_0), wide);
    b = Tuple::ChangeLeafType(Tuple::Copy(least, MEMPOOL_0), wide);
    compare = Tuple::MakeTmpCompare(OP_COMPARE, wide, a, b, Tuple::InsertBefore, before);
    VNF_CopyDebugTagsAndRegion(compare, LoopOf(loop)->origin);
    branch = Tuple::MakeBranch(OP_BRANCH, 3, label, compare->dst, compare, Tuple::InsertBefore, before);
    branch->src->next->operandFlags |= 0x4000;
    VNF_CopyDebugTagsAndRegion(branch, LoopOf(loop)->origin);
    if (tlsContext.profileMode == 2 && LoopOf(loop)->branchCounts) {
        CountsOf(branch) = (LoopCounts *)getmem(0, sizeof(LoopCounts));
        *CountsOf(branch) = *LoopOf(loop)->branchCounts;
        CountsOf(branch)->field_15 = branch->condition & 0x1f;
    }
    return copy;
}
