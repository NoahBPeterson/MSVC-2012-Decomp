// build: ltcg
// Propagate a reaching definition through the blocks in the requested interval.
#include "accessors.h"
#include "context.h"
CHECKED_READ(defs)
CHECKED_READ(from)
CHECKED_READ(number)
CHECKED_READ(position)

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;
};
struct tagBLOCK;
struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad_0[8];
    Arc *preds;
    char pad_c[0xb8 - 0xc];
    unsigned number;
};
struct tagNCOLMINLIVE {
    unsigned first, last;
    char pad_8[2];
    unsigned char reachesEntry;
    char pad_b;
    unsigned char reachesExit;
    char pad_d[3];
};

// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline tagNCOLMINLIVE *Def(unsigned index)
{
    tagNCOLMINLIVE *entry = &tlsContext.tls_f68c[index];
    __assume(entry != 0);
    return entry;
}

// @ 0x100ca0d0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,27,28,32,25,26,29,30,31,33/36,37,34,35; speed off; swap 191; swap 177; swap 202; counts entry=10000000 fill L4#1=9969628/30372 L20#1=3628080/6349141 L20#3=6267283/69160 L30#1=116274204/830068624 L32#1=26098036/803970588 L32#2=1607941/802362647 @69=11376694 @70=181214466 @127=941997 @128=5337984
int NColDefReachesPoint(tagNCOLLIFETIME *life, unsigned def, unsigned point,
                        unsigned firstBlock, unsigned lastBlock)
{
    unsigned dest = State()->blockOf[point];
    unsigned src = State()->blockOf[def];
    if (dest == src) {
        if (def < point) {
            if (def == State()->tls_f68c[src].last)
                return 1;
            if (point > tlsContext.tls_f68c[src].last)
                return 0;
            // This is a known definition with a later definition in the same block.
            tagNCOLTUPNUMLIST *d = Read_defs(life);
            while (d && d->position != def)
                d = d->next;
            return Read_position(d->next) >= point;
        }
        if (point > tlsContext.tls_f68c[dest].first)
            return 0;
    }
    if (def != tlsContext.tls_f68c[src].last ||
        (point > tlsContext.tls_f68c[dest].first && tlsContext.tls_f68c[dest].first))
        return 0;

    State()->tls_f68c[src].reachesExit = 1;
    int changed;
    do {
        changed = 0;
        for (unsigned i = firstBlock; i <= lastBlock; ++i) {
            if (tlsContext.tls_f68c[i].reachesEntry)
                continue;
            for (Arc *a = tlsContext.blocks[i]->preds; a; a = a->nextIn) {
                unsigned p = Read_number(Read_from(a));
                if (p >= firstBlock && p <= lastBlock && tlsContext.tls_f68c[p].reachesExit) {
                    tlsContext.tls_f68c[i].reachesEntry = 1;
                    if (!Def(i)->reachesExit && !(tlsContext.tls_f68c + i)->first) {
                        changed = 1;
                        State()->tls_f68c[i].reachesExit = 1;
                    }
                    break;
                }
            }
        }
    } while (changed);

    int result = State()->tls_f68c[dest].reachesEntry;
    for (unsigned i = firstBlock; i <= lastBlock; ++i) {
        tlsContext.tls_f68c[i].reachesExit = 0;
        State()->tls_f68c[i].reachesEntry = 0;
    }
    return result;
}
