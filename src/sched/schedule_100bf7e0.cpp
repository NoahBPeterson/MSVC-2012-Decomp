// build: ltcg /Ob1
// The top-level scheduler: cut the function into blocks, build a dependency graph for each, schedule it, then splice
// the new instruction order back into the tuple chain.
#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;
    int field_14;
    Tuple *prev;                // 18
    int field_1c;
    unsigned short line;        // 20, source line within the function
};

struct Block {
    char pad[0x1c];
    Tuple *first;               // 1c
};

struct BlockHolder {
    Block *first;               // 0
};

struct tagFUNC {
    int field_0;
    int field_4;
    BlockHolder *blocks;        // 8
    char rest[0x3c];
    unsigned long firstLine;    // 48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;             // e4
};

struct tagDAGNODE;
struct tagDAGEDGE;
struct tagDAGGRAPH {
    tagDAGNODE *first, *last;
    int field_8, field_c;
    unsigned pool, nodeSize, edgeSize;
    tagDAGNODE *freeNodes;
    tagDAGEDGE *freeEdges;
};
struct InlinedFrame;
enum tagMEMPOOL { MEMPOOL_SCHED = 8 };

struct tagLINERANGE {
    int field_0;
    int field_4;
    unsigned long firstVirtual; // 8
    int field_c;
    unsigned long firstLine;    // 10
};

struct tagMOD {
    char field_0[0x394];
    unsigned flags;             // 394
};

typedef void (__fastcall *DagWalkFn)(tagDAGNODE *);
typedef void (__fastcall *DagDepFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall SchmdInitialize(tagFUNC *func);
void __fastcall SchmdAdjustProEpi(tagFUNC *func);
void __fastcall DagInitializeGraph(tagDAGGRAPH *g, int flag);
void __fastcall DagBuildGraph(tagDAGGRAPH *g, Tuple *start, Tuple *end);
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g);
void __fastcall SchSchedGraph(tagDAGGRAPH *g);
tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long line);
int __fastcall SchNeedSchedule(Tuple *first, Tuple *last);
InlinedFrame *__fastcall TupGetInlinedFrame(Tuple *t);
void __fastcall SchmdRestoreProEpi(tagFUNC *func);
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall MscClean(tagFUNC *func);
void __fastcall LoFinalRunAtEnd(tagFUNC *func);
extern "C" void __fastcall ExitPass(unsigned long code);
extern volatile long AbortInProgress;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// Neither parameter is read, so nothing is passed for the second one of Schedule.
__declspec(noinline) int __fastcall SchmdFuncNeedSchedule(tagFUNC *func, int flag)
{
    return tlsContext.profileMode != 1;
}

// Neither callback is read, so Schedule does not load them.
__declspec(noinline) tagDAGGRAPH *__fastcall DagCreateGraph(DagWalkFn walk, DagDepFn dep)
{
    tagDAGGRAPH *g = (tagDAGGRAPH *)getmem(8, 0x38);
    g->first = 0;
    g->last = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->freeNodes = 0;
    g->freeEdges = 0;
    g->pool = 8;
    g->nodeSize = 0x44;
    g->edgeSize = 0x18;
    ((int &)tlsContext.nodeFn) = 0;
    ((int &)tlsContext.edgeFn) = 0;
    return g;
}

// SchBlockTail keeps the walked tuple in ecx over this call: the body, which only reads ecx, has to be known.
__declspec(noinline) Tuple *__fastcall SchmdTupEndsSchBlock(Tuple *first)
{
    Tuple *t = first;
    for (int i = 0; i < 2; i++) {
        switch ((unsigned)t->opcode) {
        case 0x1f:
        case 0xe7: case 0xe8: case 0xe9: case 0xea:
        case 0xf2: case 0xfd: case 0x116: case 0x11a:
        case 0x11e: case 0x11f: case 0x120: case 0x121: case 0x122: case 0x123:
        case 0x125: case 0x126: case 0x127: case 0x135: case 0x158: case 0x1a8:
        case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc:
        case 0x204: case 0x205: case 0x207:
        case 0x21f: case 0x220: case 0x221: case 0x222: case 0x223: case 0x224:
        case 0x225: case 0x226: case 0x227: case 0x228: case 0x229: case 0x22a: case 0x22b:
        case 0x22c: case 0x22d: case 0x22e: case 0x22f: case 0x230:
        case 0x286: case 0x28e: case 0x29a:
        case 0x2a7: case 0x2af: case 0x2b0: case 0x2b1:
        case 0x2c4: case 0x2c5: case 0x2c6: case 0x2c7: case 0x2c8:
        case 0x2c9: case 0x2ca: case 0x2cb: case 0x2cc:
        case 0x4e8: case 0x4e9: case 0x4ea: case 0x4eb: case 0x4ec: case 0x4ed: case 0x4ee:
        case 0x4ef: case 0x4f0: case 0x4f2: case 0x4f3: case 0x577:
            return first;
        default:
            t = t->next;
            break;
        }
    }
    return 0;
}

// Its second parameter is not read, so SchBlockTail does not load it.
__declspec(noinline) Tuple *__fastcall SchmdBlockTailForPreSched(Tuple *start, Tuple *second)
{
    Tuple *tail = 0;
    int count = 0;
    Tuple *t = start;
    while (t) {
        unsigned char kind = t->kind;
        switch (kind) {
        case 0x11:
            return t;
        case 0x16:
            if (t->opcode == 0x599)
                return t->prev;
            break;
        case 0x1a:
            return t;
        }
        if (count >= 0x50) {
            tail = t;
            break;
        }
        t = t->next;
        count++;
    }
    return tail;
}

// The last tuple of the scheduling block that begins at `start`, or null when no block does.
// @ 0x10188910 forced 0,2,3,4,5,6,7,8,9,10,12,13,15,14,19,11,18,1/16,17; reg t205 ecx
__declspec(noinline) Tuple *__fastcall SchBlockTail(Tuple *start)
{
    Tuple *last = 0;
    Tuple *first = start;
    if (start->opcode == 0x597) {
        last = start;
        first = start->next;
    }
    int steps = 0;
    for (Tuple *t = first; t; t = t->next) {
        if (steps > 0x50)
            break;
        Tuple *tail = SchmdTupEndsSchBlock(t);
        if (tail)
            return tail;
        switch (t->kind) {
        case 0x11:
        case 0x13:
        case 0x1a:
            return t;
        case 0x18:
            return last;
        case 0x16:
            if (t->opcode == 0x597)
                return last;
            break;
        }
        last = t;
        steps++;
    }
    if (tlsContext.beforeRegalloc && last)
        return SchmdBlockTailForPreSched(first, last);
    return last;
}

// The thread state through a pointer that is known to be good. Schedule tests the block's head and tail this way just
// after it stored them: c2 then forwards the stored register into the compare too late to fold it (cmp ebx, ebx).
static __forceinline CContext *SchState()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// @ 0x100bf7e0 forced 0,1,3,2,4,10,11,12,13,20,24,25,27,28,5,7,9,26,14,15,16,17,18,19,21,22,23,29,30/6,8; conv ?SchmdInitialize@@YIXPAUtagFUNC@@@Z dead=0; prio _cur$1 30; spill k1429; reg t580 ecx; reg t582 ecx
void __fastcall Schedule(tagFUNC *func, int flag)
{
    if (!SchmdFuncNeedSchedule(func, flag))
        return;

    tlsContext.beforeRegalloc = 0;
    tlsContext.tls_11410 = DagCreateGraph(0, 0);      // what is passed cannot be seen: neither argument is loaded
    SchmdInitialize(func);
    SchmdAdjustProEpi(func);

    Tuple *t;
    for (t = func->blocks->first->first;; t = t->next) {
        tlsContext.scheduledTail = t;
        if (t->opcode == 0x595)
            break;
    }

    Tuple *cur = t->next;
    while (cur->opcode != 0x593) {
        tlsContext.blockHead = cur;
        if (SchState()->blockHead != cur) {
            tlsContext.scheduledTail->next = cur;
            cur->prev = tlsContext.scheduledTail;
            tlsContext.scheduledTail = tlsContext.blockHead->prev;
        }
        tlsContext.blockTail = SchBlockTail(tlsContext.blockHead);
        if (!SchState()->blockTail) {
            cur = tlsContext.blockHead;
            continue;
        }
        Tuple *nextBlock = tlsContext.blockTail->next;
        if (SchNeedSchedule(tlsContext.blockHead, tlsContext.blockTail)) {
            DagInitializeGraph(tlsContext.tls_11410, 1);
            Tuple *prevTail = tlsContext.scheduledTail;
            DagBuildGraph(tlsContext.tls_11410, tlsContext.blockHead, tlsContext.blockTail);
            SchComputeStaticPriority(tlsContext.tls_11410);
            SchSchedGraph(tlsContext.tls_11410);

            // The instructions have moved: give each one a line that does not run backwards.
            int firstTuple = 1;
            tlsContext.scheduledTail->next = 0;
            for (Tuple *p = prevTail->next; p; p = p->next) {
                unsigned long line = p->line + tlsContext.func->firstLine;
                tagLINERANGE *range = LinVirtualToLineRange(line);
                if (range && range->firstLine - range->firstVirtual + line == 0xfeefee)
                    continue;
                Tuple *donor = 0;
                if (firstTuple) {
                    firstTuple = 0;
                    if (p->line < p->prev->line) {
                        donor = p->next;
                        while (donor && donor->line == 0)
                            donor = donor->next;
                        if (!donor)
                            continue;
                    }
                } else {
                    if (p->line < p->prev->line)
                        donor = p->prev;
                }
                if (donor) {
                    InlinedFrame *a = TupGetInlinedFrame(donor);
                    if (TupGetInlinedFrame(p) == a)
                        p->line = donor->line;
                }
            }
        } else {
            tlsContext.scheduledTail->next = tlsContext.blockHead;
            tlsContext.blockHead->prev = tlsContext.scheduledTail;
            tlsContext.scheduledTail = tlsContext.blockTail;
        }
        cur = nextBlock;
    }

    tlsContext.scheduledTail->next = cur;
    cur->prev = tlsContext.scheduledTail;
    SchmdRestoreProEpi(func);
    freemem(MEMPOOL_SCHED);
}
