// build: ltcg
#include "zero_trip.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(line)

static __forceinline CContext *Block()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block;
}
// The bodies are here so that the link sees which registers they leave alone; the real ones are in the tuple files.
enum { TUPLE_IS_INSTR = 1, KIND_BLOCK = 0x19 };
__declspec(noinline) Tuple *__fastcall Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

__declspec(noinline) Tuple *__fastcall Tuple::FindPrevBB(Tuple *t, unsigned char kind)
{
    unsigned char k = 0;
    for (t = t->prev; t; t = t->prev) {
        k = t->kind;
        if (k == KIND_BLOCK)
            return 0;
        if (k == kind)
            return t;
    }
    return 0;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    Block()->line = Read_line(t);
    if (Read_line(t))
        ((unsigned &)Block()->sourceLine) = Read_line(t) + func->firstLine;
}

void __fastcall PogoSetBranchInfoCount(tagPROBEINFO *, POGOARCTYPES, __int64);

// Its body is in pogo.cpp; here it lets the compiler see, as the whole-program build did, which arguments nobody reads.
__declspec(noinline) void __fastcall PogoSetBranchCount(Tuple *t, POGOARCTYPES, __int64)
{
    tagPROBEINFO *probe = t->probe;
    Block()->callsite = probe->site;
    PogoSetBranchInfoCount(probe, ARC_0, 0);
}

// A loop branch gets its zero-trip counter (copy is null), or the test `branch` has just been copied to `copy`.
// @ 0x10206aa0 forced reg _probe$1 ebx; reg t601 edx
void __fastcall PogoProbeZeroTripTest(tagFUNC *func, Tuple *branch, Tuple *copy)
{
    tagPROBEINFO *probe = branch->probe;
    if (!copy) {
        if (Block()->profileMode == 1) {
            Tuple *start = Tuple::FindPrevBB(branch, 0x1a);
            SetLine(func, branch);
            Tuple *counter = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PPT_LOOP, 0));
            counter->probe->counter = ++Block()->zeroTripCounters;
            Tuple::InsertBefore(start->prev, counter);
            PogoSetBranchStatusDammit(probe, PBS_0);
            probe->values[2] = counter;
            probe->values[0] = PogoMakeProbeTmpVar(g_103fa1f0);
            probe->values[1] = PogoMakeProbeTmpVar(g_103fa1f0);
            probe->flags_16 |= 0x80;
        } else {
            if (!PogoIsProbeableLoopBranch(branch))
                return;
            if (PogoZTripBranchIsDead(branch))
                probe->flags_16 |= 0x80;
        }
        Tuple *t = branch;
        for (;;) {
            tagPROBEINFO *p;
            do {
                t = Tuple::FindPrevInstrBB(t);
                if (!t)
                    return;
                p = t->probe;
            } while (!p);
            if (p->type == PROBE_LOOP) {
                t->probe = 0;
                continue;
            }
            if (Block()->profileMode == 1) {
                if (p->type != PROBE_CALL || (p->flags_49 & 0x20) || !PogoAllowZeroTripTest(t))
                    continue;
                p->values[2] = PogoMakeProbeTmpVar(g_103fa1f0);
                p->values[3] = PogoMakeProbeTmpVar(g_103fa1f0);
            }
            p->values[0] = branch;
        }
    }
    probe->copied = 1;
    tagPROBEINFO *other = copy->probe;
    other->field_15 = probe->field_15;
    if (Block()->profileMode == 1 || !PogoLookupBranchInfoFromData(other->site, other->counter, 1, (POGOBRANCHTYPE)other->number))
        PogoSetBranchStatusDammit(probe, PogoGetBranchStatus(other));
    if (Block()->profileMode == 1) {
        other->flags_16 |= 0x200;
        probe->flags_16 |= 0x404;
        other->flags_16 |= 8;
    } else if (probe->flags_16 & 0x40) {
        PogoSetBranchCount(copy, ARC_0, 0);
    }
    for (;;) {
        tagPROBEINFO *p;
        do {
            branch = Tuple::FindPrevBB(branch, KIND_CALL);
            if (!branch)
                return;
            copy = Tuple::FindPrevBB(copy, KIND_CALL);
            p = branch->probe;
        } while (!p || (p->flags_49 & 0x20));
        Block()->callsite = p->site;
        if (Block()->profileMode == 2 && !PogoIsCallProbe(p->counter + 2 + p->copies * 2))
            copy->probe = 0;
        else
            p->copies = 1;
    }
}
