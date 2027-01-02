// The probes of branches: placing one on an arc, binding the ones that are lowered late, and the counts of branches the
// compiler makes itself.
#include "probe_info.h"
#include "context.h"

CHECKED_READ(line)
CHECKED_READ(kind)

static __forceinline Tuple *NewLabel() { return Tuple::MakeLabel(newlabel()); }

// Jumps out of the function that were left open now go to a label at its end.
// @ 0x10203d20 forced reg t311 eax; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void __fastcall PogoFixOPEXITGOTOs(tagFUNC *func)
{
    int changed = 0;
    tagBLOCK *exitBlock;
    Tuple *label = Tuple::FindPrevLabelOrInstr(func->graph->last->last);
    if (label && label->kind == KIND_LABEL) {
        exitBlock = BlockOf(label);
    } else {
        label = NewLabel();
        exitBlock = func->graph->last;
        *(tagBLOCK **)&label->field_28 = exitBlock;
        Tuple::InsertBefore(func->graph->last->last->prev, label);
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *t = block->last->prev;
        if (t->opcode == OP_EXITGOTO) {
            FgChangeSink(block->succs, exitBlock, func);
            Tuple::ReplaceBranchTarget(t, label, 0);
            changed = 1;
        }
    }
    if (changed) {
        tlsContext.rebuilding = 1;
        FgFreeExistingGraph(func);
        Tuple *first = func->graph->first->first;
        for (Tuple *t = func->graph->last->last->prev, *prev; t != first; t = prev) {
            prev = t->prev;
            if (t->opcode == OP_EXITGOTO) {
                FgRemoveDeadCodeAfterBranchOrReturn(func, t);
            } else if (t->kind == KIND_LABEL) {
                if (FgCanRemoveLabel(t))
                    Tuple::RemoveLabel(t);
            }
        }
        FgBuildFlowGraph(func, 0);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        FgFindDominatorsGraph(func->graph);
        LgBuildLoopGraph(func, LG_NONE);
        tlsContext.rebuilding = 0;
        PogoFgAnnotateFlowGraph(func);
    }
}

// Counter numbers are kept in 16 bits.
static __forceinline unsigned short CounterNumber(unsigned number)
{
    __assume(number <= 0xffff);
    return (unsigned short)number;
}
static __forceinline unsigned char StorageOf(Tuple *label)
{
    unsigned char storage = *(unsigned char *)(label->field_2c + 0x35);
    __assume(storage < 0x80);
    return storage;
}

// @ 0x10205dd0 forced reg t483 edx; reg t473 ecx; reg _id$1 ecx; reg _info$1 eax; conv ?PogoPlaceMultiProbeAssignments@@YIXPAUtagLOOP@@PAVTuple@@11@Z dead=0
void __fastcall PogoProbeArc(tagFUNC *func, tagBLOCK *block, Tuple *branch, POGOARCTYPES arc)
{
    tagPROBEINFO *info = ProbeOf(branch);
    tlsContext.line = Read_line(branch);
    if (Read_line(branch))
        ((unsigned &)tlsContext.sourceLine) = Read_line(branch) + func->firstLine;
    Tuple *probe = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_CALL, 0));
    Tuple *where;
    if (arc == ARC_FALLTHROUGH) {
        where = PogoMdFallThroughProbeLoc(branch);
    } else {
        Tuple *reference = branch->src;
        Tuple *label = ((tagSYMBOL *)reference->sym)->label;
        tagARC *edge = (tagARC *)GrFindEdge((tagGRAPHNODE *)block, (tagGRAPHNODE *)BlockOf(label->prev));
        tagBLOCK *sink = edge->destination;
        if (sink->preds && !sink->preds->nextIn && StorageOf(label) != 0x53) {
            where = ((tagSYMBOL *)reference->sym)->label;
        } else {
            // Others reach the target too: the probe gets a place of its own in front of it.
            Tuple *end = sink->prev->last->prev;
            Tuple *first = sink->first;
            Tuple *before = first->prev;
            if (!(before->kind == KIND_BRANCH && !IsRealBranch(before)) && before->kind != 0xf)
                before = FgMakeGoto(label, first);
            where = NewLabel();
            Tuple::InsertAfter(before, where);
            Tuple::ReplaceBranchTarget(branch, where, 0);
            end = end->next;
            sink->prev->last = end;
        }
    }
    Tuple::InsertAfter(where, probe);
    ProbeOf(probe)->id = ProbeOf(branch)->id + ProbeOf(branch)->branch.copy * 2 + arc;
    if (info->branch.isLoopBranch) {
        ProbeOf(probe)->kind = PROBE_ASSIGNED;
        ProbeOf(probe)->placed.flags = arc == ARC_TAKEN ? ((int *)&info->branch.taken)[0] : ((int *)&info->branch.taken)[1];
        unsigned id = info->id;
        ProbeOf(probe)->placed.path.number = CounterNumber(id + (arc + 2));
        PogoPlaceMultiProbeAssignments(0, where, branch, probe);
    }
}

// What a conditional branch depends on.
static __forceinline int ConditionOf(Tuple *t)
{
    int condition = t->field_3c;
    __assume(condition >= 0);
    return condition;
}
static __forceinline int IsConditional(Tuple *t)
{
    unsigned op;
    return Read_kind(t) == KIND_BRANCH
        && (ConditionOf(t) || (op = t->opcode) == OP_BRANCH || (op > 0x5bb && !IsUnconditionalOp(op)));
}

// Gives the branches of a loop the compiler made for an intrinsic their counts: the loop is entered `count` times and
// runs ten times each. The branches that leave it share `count` when `allLeaveEarly`, 5 percent of it otherwise.
// @ 0x10206840 exact
void __fastcall PogoProbeIntrinsicLoop(tagBLOCK *first, tagBLOCK *last, __int64 count, int allLeaveEarly)
{
    Tuple *label = first->first->next;
    Tuple *latch = last->last->prev;
    int exits = 0;
    for (tagBLOCK *b = first; b != last; b = b->next) {
        Tuple *t = b->last->prev;
        Tuple *target = TargetOf(t);
        if (IsConditional(t) && !target->field_28)
            exits++;
    }
    __int64 total = count * 10;
    __int64 rest = count;
    if (exits) {
        __int64 leaving = allLeaveEarly ? count : count * 5 / 100;
        __int64 each = leaving / exits;
        rest -= leaving;
        for (tagBLOCK *b = first; b != last; b = b->next) {
            Tuple *t = b->last->prev;
            Tuple *target = TargetOf(t);
            if (IsConditional(t) && !target->field_28) {
                if (exits-- == 1)
                    each = leaving;
                tagPROBEINFO *probe = ProbeOf(t);
                leaving -= each;
                total -= each;
                probe->branch.taken = each;
                probe->branch.notTaken = total;
                probe->branch.hasCounts = 1;
                PogoSetBranchProb(t);
            }
        }
    }
    if (IsConditional(latch)) {
        tagPROBEINFO *probe = ProbeOf(latch);
        probe->branch.notTaken = rest;
        probe->branch.taken = total - rest;
        probe->branch.hasCounts = 1;
        PogoSetBranchProb(latch);
    }
    PogoSetLabelInfo(label, 1000000000);
}

static __forceinline unsigned CounterOf(Tuple *branch)
{
    return ProbeOf(branch)->id + ProbeOf(branch)->branch.copy * 2;
}

// Branches that were split off a probed one after its probes were placed go through the same probes.
// @ 0x102025a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,49,39,40,41,42,43,44,45,46,47,48,50,51,52; headmerge L22#3 off; frame align pad
void __fastcall PogoBindLateBranchProbes(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (!(t->kind == KIND_BRANCH && IsRealBranch(t) && t->opcode != OP_BRANCH))
            continue;
        tagPROBEINFO *info = ProbeOf(t);
        if (!info->branch.wasSplit || info->branch.type != 0)
            continue;
        Tuple *next = Tuple::FindNextLabelOrInstr(t);
        if (next->kind != KIND_LABEL) {
            next = NewLabel();
            Tuple::InsertAfter(t, next);
        }
        Tuple *target = TargetOf(t);
        Tuple *branch = t;
        do {
            branch = Tuple::FindPrev(branch, KIND_BRANCH);
            if (branch) {
            tagPROBEINFO *other = ProbeOf(branch);
            if (!other || other->id != info->id)
                break;
            int taken;
            switch (other->branch.copy - 0x5a) {
            case 0: taken = 1; break;
            case 1: taken = 0; break;
            case 2: taken = 1; break;
            default: taken = 0; break;
            }
            int inverted = PogoBranchInverted(branch);
            if (PogoBranchInverted(t) != inverted) {
                if (!taken)
                    taken = 1;
                else
                    taken = 0;
            }
            int arc;
            if (taken)
                arc = 0;
            else
                arc = 1;
            Tuple *where = 0;
            if (info->branch.isLoopBranch) {
                if (!taken) {
                    Tuple *probe = Tuple::FindNextInstr(target);
                    if (IsProbe(probe) && ProbeOf(probe)->id == CounterOf(t) && ProbeOf(probe)->placed.path.branch == t) {
                        where = NewLabel();
                        Tuple::InsertAfter(ProbeOf(probe)->placed.path.branch, where);
                        ProbeOf(probe)->placed.path.branch = where;
                        Tuple::ReplaceBranchTarget(branch, where, 0);
                        continue;
                    }
                }
            }
            if (taken)
                where = target;
            else
                where = next;
            Tuple *probe = Tuple::FindNextInstr(where);
            if (IsProbe(probe) && (Read_kind(ProbeOf(probe)) == PROBE_CALL || Read_kind(ProbeOf(probe)) == PROBE_ASSIGNED)
                && ProbeOf(probe)->id == CounterOf(t) + arc) {
                Tuple *old = TargetOf(branch);
                if (Read_kind(ProbeOf(probe)) == PROBE_CALL) {
                    ProbeOf(probe)->placed.flags |= 4;
                    Tuple *copy = Tuple::Copy(probe, (tagMEMPOOL)0);
                    FgMakeGoto(old, old);
                    Tuple::InsertBefore(old, copy);
                    where = NewLabel();
                    Tuple::InsertBefore(copy, where);
                }
                Tuple::ReplaceBranchTarget(branch, where, 0);
            }
            }
        } while (branch);
    }
    FgRemoveAllDeadCodeAfterBranchOrReturn(func);
}
