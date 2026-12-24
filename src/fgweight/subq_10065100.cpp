// build: ltcg
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// WGWeightFG: gives the arcs of a flow graph counts, from the entry down. A block passes on what comes in, the entry of
// a loop ten times that; what the loop's exits still lack is shared out between them first. Up to three passes, as an
// arc may be reached before the blocks in front of it are known; the arcs still without a count then get the entry's.
struct tagLOOP {
    char field_0[0x4c];
    unsigned char flags;        // 0x4c: 1: not weighted as a loop
};
struct tagBLOCK;
struct tagARC {
    tagARC *next;               // 0x00
    tagARC *nextIncoming;       // 0x04
    tagBLOCK *from;             // 0x08
    tagBLOCK *to;               // 0x0c
    char field_10[8];
    __int64 count;              // 0x18
    unsigned char hasCount;     // 0x20
    char field_21[3];
    int id;                     // 0x24
};
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *incoming;           // 0x08
    tagARC *outgoing;           // 0x0c
    char field_10[0x9c];
    tagLOOP *loop;              // 0xac
    char field_b0[8];
    int id;                     // 0xb8
    unsigned char hasCount;     // 0xbc
    char field_bd[0x13];
    __int64 count;              // 0xd0
};
struct tagGRAPH {
    tagBLOCK *first;            // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;            // 0x08
};
struct ExitArc {
    ExitArc *next;              // 0x00
    tagARC *arc;                // 0x04
    int isLast;                 // 0x08: the arc leaves no loop further out than this one
};
struct LoopExitStruct {
    LoopExitStruct *next;       // 0x00
    tagLOOP *loop;              // 0x04
    ExitArc *arcs;              // 0x08
};
struct ThreadState {
    char field_0[0xdc6c];
    LoopExitStruct *loopExits;      // 0xdc6c
    unsigned char *loopEntries;     // 0xdc70: by block: an arc from outside the loop enters it
    tagLOOP **volatile backArcs;   // volatile: read again at every use            // 0xdc74: by arc
    unsigned char *lastExits;       // 0xdc78: by arc
    unsigned char *zeroTripTests;   // 0xdc7c: by block
};
__declspec(thread) ThreadState tls_0;

// The body of findloop.cpp: the link sees that it leaves ecx alone.
__declspec(noinline) LoopExitStruct *__fastcall WGFindLoop(tagLOOP *loop)
{
    for (LoopExitStruct *e = tls_0.loopExits; e; e = e->next) {
        if (e->loop == loop)
            return e;
    }
    return 0;
}

void __fastcall FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);

enum { ENTRY_COUNT = 100000000 };

// @ 0x10065100 open 96% regalloc: outside the block that shares out the loop's exits only stack slots differ. There the original keeps rest in ebx:edi (total stays in its slots), last in edx and list in esi, ours last and open in memory. prio/reg lines for these (last=edx, list=esi first) bring the frame to 0x40 of 0x3c, not to a match. Closest: prio _last$1 first, reg _last$1 edx, prio _open$1 2, reg _open$1#1 esi puts rest in ebx:edi, open in esi in the first loop, but then list stays in ecx; with exits->arcs read again in place of list the frame is 0x3c too. 20 spellings of list, open and rest compile the same
void __fastcall WGWeightFG(tagFUNC *func, int zeroTrip)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        b->hasCount = 0;
        for (tagARC *a = b->outgoing; a; a = a->next)
            a->hasCount = 0;
    }
    tagBLOCK *entry = func->graph->first;
    entry->hasCount = 1;
    entry->count = ENTRY_COUNT;
    tagARC *first = entry->outgoing;
    first->count = ENTRY_COUNT;
    first->hasCount = 1;

    int unknown = 1;
    int pass = 0;
    while (unknown && pass++ < 3) {
        unknown = 0;
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            __int64 total = 0;
            int missing = 0;
            unsigned open;
            for (tagARC *a = b->incoming; a; a = a->nextIncoming) {
                if (a->hasCount)
                    total += a->count;
                else
                    missing = 1;
            }
            if (tls_0.loopEntries[b->id]) {
                LoopExitStruct *exits = WGFindLoop(b->loop);
                if (exits && !(b->loop->flags & 1)) {
                    __int64 rest = total;
                    open = 0;
                    ExitArc *list = exits->arcs;
                    ExitArc *e = list;
                    do {
                        int last = e->isLast;
                        if (last && !e->arc->hasCount)
                            open++;
                        else {
                            _ReadWriteBarrier();     // keeps the second test of last, as the original has it
                            if (!last && e->arc->hasCount)
                                rest -= e->arc->count;
                        }
                        e = e->next;
                    } while (e);
                    if (rest < 0)
                        rest = 0;
                    if (open) {
                        __int64 share = rest / open;
                        for (; list; list = list->next) {
                            if (list->isLast && !list->arc->hasCount) {
                                if (open == 1)
                                    share = rest;
                                list->arc->count = share;
                                list->arc->hasCount = 1;
                                rest -= share;
                                open--;
                            }
                        }
                    }
                }
                if (total > 0 && total < 0x80000000000000)
                    total *= 10;
                if (exits && !(b->loop->flags & 1)) {
                    for (ExitArc *e = exits->arcs; e; e = e->next) {
                        if (!e->isLast && e->arc->hasCount)
                            total += e->arc->count;
                    }
                }
            } else if (missing) {
                unknown = 1;
                continue;
            }

            open = 0;
            tagARC *a;
            for (a = b->outgoing; a; a = a->next) {
                if (a->hasCount)
                    total -= a->count;
                else
                    open++;
            }
            b->hasCount = 1;
            if (!open)
                continue;
            if (total < 0)
                total = 0;
            if (zeroTrip && tls_0.zeroTripTests[b->id]) {
                tagARC *taken, *notTaken;
                FgTakenNotTaken(b, &taken, &notTaken);
                __int64 share = total * 10 / 100;
                taken->count = share;
                taken->hasCount = 1;
                total -= share;
                notTaken->count = total;
                notTaken->hasCount = 1;
            } else {
                __int64 share = total / open;
                for (a = b->outgoing; a; a = a->next) {
                    if (a->hasCount)
                        continue;
                    if (open == 1)
                        share = total;
                    a->count = share;
                    a->hasCount = 1;
                    if (tls_0.backArcs[a->id]) {
                        tagARC *next = a;
                        while (next->to->outgoing) {
                            next = next->to->outgoing;
                            if (next->next || !tls_0.backArcs[next->id])
                                break;
                            next->count = share;
                            next->hasCount = 1;
                            if (next == a)
                                break;
                        }
                    }
                    total -= share;
                    open--;
                }
            }
        }
    }
    if (unknown) {
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            if (!b->hasCount) {
                b->hasCount = 1;
                b->count = ENTRY_COUNT;
            }
            for (tagARC *a = b->outgoing; a; a = a->next) {
                if (!a->hasCount) {
                    a->hasCount = 1;
                    a->count = ENTRY_COUNT;
                }
            }
        }
    }
}
