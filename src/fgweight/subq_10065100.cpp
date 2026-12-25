// build: ltcg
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
    tagLOOP **backArcs;             // 0xdc74: by arc: the loop it is a back arc of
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

// The body of queries.cpp: the link sees that it keeps neither of the two addresses.
__declspec(noinline) void __fastcall FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = block->outgoing;
    tagARC *second = first->next;
    *taken = first;
    tagBLOCK *destination = second->to;
    *notTaken = second;
    if (destination != block->next) {
        *taken = second;
        *notTaken = first;
    }
}

static __forceinline bool IsLast(const ExitArc *e)
{
    return e->isLast != 0;
}

// Through the state's address: c2 then reads the field again at every use, as the original does.
static __forceinline ThreadState *GetState()
{
    return &tls_0;
}

static __forceinline bool IsBackArc(const tagARC *arc)
{
    return GetState()->backArcs[arc->id] != 0;
}

enum { ENTRY_COUNT = 100000000 };

// @ 0x10065100 forced 0,1,3,4,5,6,7,8,2,9,10,11,12,14,15,16,56,58,59,61,62,63,64,65,66,67,69,72,73,74,75,76,77,85,86,87,88,89,90,91,102,60,13,17,18,44,45,46,47,48,49,50,51,54,55,57,78,79,80,81,84,19,20,21,22,26,27,28,29,32,33,34,35,36,37,38,39,40,41,42,43,23,24,25,92,93,94,95,96,100,97,98,99,101,68,52,53,82,83,31/30,70,71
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
            unsigned open;                  // arcs that still lack a count
            for (tagARC *a = b->incoming; a; a = a->nextIncoming) {
                if (a->hasCount)
                    total += a->count;
                else
                    missing = 1;
            }
            if (GetState()->loopEntries[b->id]) {
                LoopExitStruct *exits = WGFindLoop(b->loop);
                if (exits && !(b->loop->flags & 1)) {
                    ExitArc *list = exits->arcs;
                    ExitArc *e = list;
                    open = 0;
                    __int64 rest = total;
                    do {
                        if (IsLast(e) && !e->arc->hasCount)
                            open++;
                        else if (!IsLast(e) && e->arc->hasCount)
                            rest -= e->arc->count;
                        e = e->next;
                    } while (e);
                    if (rest < 0)
                        rest = 0;
                    if (open) {
                        __int64 share = rest / open;
                        for (; list; list = list->next) {
                            if (IsLast(list) && !list->arc->hasCount) {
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
                        if (!IsLast(e) && e->arc->hasCount)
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
            if (zeroTrip && GetState()->zeroTripTests[b->id]) {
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
                    if (IsBackArc(a)) {
                        tagARC *next = a;
                        while (next->to->outgoing) {
                            next = next->to->outgoing;
                            if (next->next || !IsBackArc(next))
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
