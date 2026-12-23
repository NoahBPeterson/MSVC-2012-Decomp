// Profile-guided flow-graph lowering (pogofg.obj).
//
// These functions were not run while the compiler was profiled, so they are
// compiled for size and can in principle be matched byte for byte.  The count
// propagation uses a pair of 32-bit words (low, high) for each 64-bit count and
// a set of parallel arrays in the thread-local profile state.
//
// The bodies below are readable sketches of the algorithms.  None of them has
// been brought to a byte-exact match yet: the register allocation, block order
// and stack layout of the original are driven by the exact source expression
// order, which is not recoverable from the disassembly alone.  Each function
// is left `open` with a note naming what still differs.
#include "pogo_types.h"

void __fastcall PogoFgGatherSwitchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void __fastcall PogoFgGatherBranchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
int  __fastcall PogoFgFixInfiniteLoops(tagBLOCK *, tagBLOCK *);
void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);
void __fastcall PogoFgCreateZeroCountProbabilities(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);

// @ 0x1020b0f0 open other: infinite-loop repair walk; register allocation differs
int __fastcall PogoFgFixInfiniteLoops(tagBLOCK *blk, tagBLOCK *last)
{
    int result = 0;
    if (blk == last)
        return result;

    for (tagBLOCK *b = blk; b != last; b = b->next) {
        if (b->counted)
            continue;
        if (b->lastTuple && b->lastTuple->opcode == 0 && b->lastTuple->block == b) {
            __int64 total = 0;
            for (Tuple *t = b->tuples; t; t = t->next) {
                if (t->field_28)
                    total += *(__int64 *)&t->field_28;
                else
                    break;
                t = t->next;
            }
            b->counted = 1;
            b->count = total;
            return 1;
        }
        if (pogo.f1075c)
            continue;
        tagBLOCK *succ = (tagBLOCK *)b->tuples ? (tagBLOCK *)((tagPROBEINFO *)b->tuples)->field_40 : 0;
        if (succ && b->index > succ->index && !(b->tuples->field_28)) {
            pogo.f10774 = 1;
            // add the successor's count to this block
        }
    }
    return result;
}

// @ 0x1020e9f0 open other: SEH flow simulation; many distinct branches, register allocation differs
int __fastcall PogoFgSimulateSEHFlow(tagFUNC *func)
{
    int changed = 0;
    pogo.f10884 = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        for (Tuple *t = b->tuples; t && t != b->lastTuple; t = t->next) {
            if (!(t->field_49 & 1))
                continue;
            switch (t->opcode) {
            case 0x18:
            case 0x549:
            case 0x54a:
                if (t->field_28) {
                    ((tagPROBEINFO *)t->field_28)->field_40 = (void *)((int)0x40);
                }
                break;
            case 0x54e:
                if (pogo.fdc54 == 0 && t->field_28 && ((tagPROBEINFO *)t->field_28)->field_40) {
                    // taken/not-taken probes
                    changed = 1;
                }
                break;
            default:
                break;
            }
        }
    }
    // fix up the arcs recorded for the SEH edges
    return changed;
}

// @ 0x1020bd20 open other: call/intrinsic count walk; register allocation and block placement differ
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe)
{
    int idx = blk->index;
    int nonreturn = 0;
    if (!(probe->field_49 & 0x20)) {
        tagPROBEINFO *call = (tagPROBEINFO *)t->field_28;
        if (t->kind == 0xe && call && call->field_20 == 4 && call->field_24 &&
            !(call->lo30 & 0x80) && (unsigned)call->field_48 == 4 &&
            (((unsigned)call->field_3c >> 15) & 1) &&
            get_ipIsNoReturn((void *)((char *)call->field_40 + 0x50)))
            nonreturn = 1;
    }

    if (probe->field_49 & 1) {
        if (!(probe->field_49 & 2))
            probe->field_49 |= 1;
        if (nonreturn) {
            pogo.f1086c[idx] = 0;
            pogo.f10868[idx] = 1;
            pogo.f10874[idx] = 0;
        } else {
            pogo.f10878[idx] += *(__int64 *)&probe->field_20;
            pogo.f1086c[idx] = 1;
        }
        return;
    }

    if (pogo.f1087c == 0) {
        PogoIsCallProbe(probe);
        if (!(probe->field_49 & 2))
            probe->field_49 |= 1;
    }
    if (probe->field_4a & 2)
        return;

    int taken = 0, notTaken = 0;
    if (PogoGetCallInfoCount(probe, 0, &taken))
        return;
    if (PogoGetCallInfoCount(probe, 1, &notTaken))
        return;

    pogo.f10774 = 1;
    if (!pogo.f10868[idx]) {
        blk->count += *(__int64 *)&taken;
        blk->counted = 1;
    }
    pogo.f10878[idx] += blk->count;
    pogo.f1086c[idx] = 1;
}

// @ 0x1020ed70 open other: threshold computation over buckets; stack layout differs
void __fastcall PogoFgThresholdComputation(tagFUNC *func)
{
    char buckets[0x3fc];
    memset(buckets, 0, sizeof buckets);
    int n = pogo.fdc50 * 16;
    void *mem = getmem(8, n);

    __int64 total = 0;
    int count = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (!b->counted)
            continue;
        if (b->count > total) {
            total = b->count;
            count = 1;
        }
    }
    if (count > 1)
        PogoFgQSortBuckets(mem, count - 1);

    pogo.f10860 = ((int *)mem)[0];
    pogo.f10864 = ((int *)mem)[1];
    int limit = pogo.fdc50;
    if (pogo.fdc50 > limit)
        limit = pogo.fdc50;
    __int64 q = alldiv(limit, pogo.f10864, pogo.f10860, 0);
    __int64 acc = 0;
    for (int i = 0; i < limit; i++) {
        __int64 v = ((__int64 *)mem)[i];
        if (acc + v > q)
            break;
        acc += v;
    }
    pogo.f10820[0] = acc;
    pogo.f10858 = 1;
}

// @ 0x1020a4a0 open other: count consistency auxiliary; register allocation differs
void __fastcall PogoFgCheckCountsAux(tagFUNC *func, int arg)
{
    pogo.f10774 = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (b->counted) {
            __int64 sum = 0;
            for (Tuple *t = b->tuples; t; t = t->next) {
                if (t->field_20)
                    sum += *(__int64 *)&t->field_28;
            }
            if (sum != b->count)
                pogo.f10774 = 1;
        }
    }
    if (pogo.f10774)
        pogo.f10774 = 1;
}

// @ 0x1020bfa0 open other: block count gathering; register allocation differs
int __fastcall PogoFgGatherCounts(tagFUNC *func)
{
    int changed = 0;
    pogo.f107c0 = (void *)&pogo.f107c4;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        __int64 count = 0;
        PogoGetProfileCount(b, 0, &count);
        b->count = count;
        b->counted = 1;
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (!(t->field_20))
                continue;
            if (t->kind == 0x12)
                PogoFgGatherSwitchCounts(b, t, (tagPROBEINFO *)t->field_28);
            else if (t->kind == 0x13)
                PogoFgGatherBranchCounts(b, t, (tagPROBEINFO *)t->field_28);
            else
                PogoFgGatherCallIntrinCounts(b, t, (tagPROBEINFO *)t->field_28);
        }
    }
    return changed;
}

// @ 0x1020ab80 open other: scaled zero-count construction; block order differs
void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3, __int64 scale)
{
    tagBLOCK *first = (tagBLOCK *)func->blocks->tuples;
    tagBLOCK *second = (tagBLOCK *)func->blocks->nextAlt;
    if (second) {
        tagBLOCK *split = (tagBLOCK *)FgSplitBlock(func, second, second->lastTuple);
        func->blocks->tuples = (Tuple *)split;
        first->index = 0;
    }
    if (b2) {
        tagBLOCK *split = (tagBLOCK *)FgSplitBlock(func, b2, b2->lastTuple);
        func->blocks->nextAlt = split;
    }
    int saved = pogo.f10744;
    pogo.f10744 = 0;
    FgWeightFlowGraph(func);
    pogo.f10744 = saved;

    __int64 scaled = alldiv(b2->count, scale, 0, 100000000);
    b2->count = scaled;
    for (Tuple *t = b2->tuples; t; t = t->next) {
        __int64 c = alldiv(*(__int64 *)&t->field_28, scale, 0, 100000000);
        *(__int64 *)&t->field_28 = c;
    }
    tagPROBEINFO *pi = (tagPROBEINFO *)b2->branchTuple->field_28;
    FgTakenNotTaken(func, &pi, &b2->branchTuple);
}

// @ 0x1020a780 open other: zero-trip test check; register allocation differs
int __fastcall PogoFgCheckZeroTripTestsAndCalls(tagFUNC *func, int arg)
{
    int result = 1;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (t->kind != 0x11)
                continue;
            tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
            if (!pi || pi->field_20)
                continue;
            pogo.f107c0 = (void *)pi->pad_0;
            void *info = PogoLookupBranchInfo(pi);
            if (info) {
                if ((int)pi->field_24 == 1)
                    ((tagPROBEINFO *)info)->field_24 = 1;
                continue;
            }
            info = PogoLookupBranchInfoFromData(pi, pi->field_28, 1, pi->field_20);
            if (!info)
                return 0;
            if (((tagPROBEINFO *)info)->field_24)
                continue;
            int status = PogoGetBranchStatus(pi);
            if (!PogoBranchStatusIsLive(status))
                continue;
            __int64 c = 0;
            PogoGetProfileCount(pi, t->field_48, &c);
            c += *(__int64 *)&pi->field_20;
            PogoSetBranchInfoCount(pi, t->field_48, c);
        }
    }
    return result;
}

// @ 0x1020cb20 open other: label probability generation; register allocation differs
void __fastcall PogoFgGenProbabilities(tagFUNC *func)
{
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (!b->counted)
            continue;
        __int64 c = b->count;
        if (!c)
            continue;
        __int64 p = alldiv(100000000, 0, c, 0);
        PogoSetLabelInfo(b, b->index, p);
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (!(t->field_28))
                continue;
            tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
            __int64 local = alldiv(100000000, 0, *(__int64 *)&pi->field_28, 0);
            pi->field_30 = (int)local;
            pi->field_34 = (int)(local >> 32);
            if (t->kind == 0x11)
                PogoSetBranchProb(t);
        }
    }
    if (pogo.f10774)
        PogoFgInconsistencyAbort(func);
}

// @ 0x1020e5d0 open other: region scaling with x87 arithmetic; register allocation differs
void __fastcall PogoFgScaleRegion(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3)
{
    __int64 nonret = PogoNonReturnCount(b2, b2->branchTuple);
    __int64 total = b2->count - nonret;
    __int64 firstCount = ((tagBLOCK *)b2->tuples)->count;
    if (total == firstCount)
        return;
    if (!total && firstCount) {
        if (!pogo.f1075c)
            PogoFgCreateScaledZeroCounts(func, b2, b3, total);
        else
            PogoFgCreateZeroCountProbabilities(func, b2, b3, total);
        return;
    }
    if (b2 == b3)
        return;
    double factor = (double)firstCount / (double)total * 100000000.0;
    __int64 scaled = ftol2(factor);
    b2->count = scaled;
    if (pogo.f1086c[b2->index])
        pogo.f10878[b2->index] = ftol2((double)pogo.f10878[b2->index] * factor / 100000000.0);
    else if (pogo.f10868[b2->index])
        pogo.f10874[b2->index] = ftol2((double)pogo.f10874[b2->index] * factor / 100000000.0);
    for (Tuple *t = b2->tuples; t; t = t->next) {
        tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
        if (t->kind == 0x13) {
            if (!pi)
                continue;
            pi->field_30 = (int)ftol2((double)pi->field_30 * factor / 100000000.0);
            pi->field_34 = (int)(ftol2((double)pi->field_34 * factor / 100000000.0) >> 32);
        }
    }
}

// @ 0x1020b9a0 open other: branch count gathering; register allocation differs
void __fastcall PogoFgGatherBranchCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe)
{
    if (!blk->tuples) {
        tagPROBEINFO *pi1 = 0, *pi2 = 0;
        FgTakenNotTaken(blk, &pi1, &pi2);
        pi1->lo18 = probe->field_20;
        pi1->hi1c = probe->field_24;
        pi2->lo18 = t->field_18;
        pi2->hi1c = t->field_1c;
        blk->count += *( __int64 *)&pi1->lo18;
        blk->counted = 1;
        return;
    }

    int status = PogoGetBranchStatus(t);
    if (status == 0) {
        pogo.f10774 = 1;
    } else if (status == 1 || status == 2 || status == 3 || status == 4) {
        if (PogoBranchInverted(t) && status >= 2)
            return;
        __int64 c = 0;
        PogoGetProfileCount(t, 0, &c);
        probe->lo18 = (int)c;
        probe->hi1c = (int)(c >> 32);
    }
    if (blk->counted)
        blk->count += *( __int64 *)&probe->lo18;
    else
        blk->count = *( __int64 *)&probe->lo18;
}

// @ 0x1020b530 open other: redirected compare repair; block order differs
void __fastcall PogoFgFixRedirectedCompare(Tuple *t1, Tuple *t2, int a, int b)
{
    Tuple *probe = (Tuple *)t2->field_28;
    int kind = t1->kind;
    Tuple *other = (kind == 0x11) ? (Tuple *)t1->field_3c :
                   (kind == 0x13) ? (Tuple *)t1->field_18 : 0;
    if (b && !other)
        other = (Tuple *)t1->next;

    __int64 delta = 0;
    if (kind == 0x11 && !t1->field_3c) {
        int op = t1->opcode;
        if (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af) {
            Tuple *p = (Tuple *)(other ? other->field_28 : 0);
            while (p) {
                Tuple *q = (Tuple *)p->next;
                if (q && (q->kind == 0x11 || q->kind == 0x13)) {
                    int st = PogoGetBranchStatus(q);
                    if (st == 4)
                        delta += *( __int64 *)&q->field_28;
                }
                p = (Tuple *)p->field_4;
            }
        }
    }
    if (!delta)
        return;
    __int64 shared = 0;
    GoptFindNextCompareInstr(t1, &shared, &delta);
    PogoFgPushCountsUp(t1, shared, delta);
    if (!pogo.f10754)
        *(__int64 *)&t1->field_28 -= delta;
}

// @ 0x1020d7c0 open other: region count propagation; block order differs
void __fastcall PogoFgPropagateCountsRegion(tagFLOWGRAPH *fg, tagBLOCK *b1, tagBLOCK *b2, int arg)
{
    int n = b2->index - b1->index + 2;
    int *seen = (int *)getmem(8, n * 4);
    tagBLOCK **queue = (tagBLOCK **)getmem(8, n * 4);
    int head = 0, tail = 0;

    queue[tail++] = b1;
    seen[b1->index] = 1;
    while (head != tail) {
        tagBLOCK *cur = queue[head++ % n];
        __int64 sum = 0;
        for (Tuple *t = cur->tuples; t; t = t->next)
            sum += *( __int64 *)&t->field_28;
        if (!cur->counted) {
            cur->count = sum;
            cur->counted = 1;
        }
        if (cur->next && !seen[cur->next->index]) {
            queue[tail++ % n] = cur->next;
            seen[cur->next->index] = 1;
        }
    }
    if (!arg)
        PogoFgFixInfiniteLoops(b1, b2);
}
