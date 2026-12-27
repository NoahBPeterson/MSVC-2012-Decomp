// Mark definitions whose values have to be stored before a reload.
// A block that needs the value on entry propagates that requirement
// to its predecessors, stopping at the last definition on each path.
#include <string.h>
#include "tuple.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    int field_c;
    unsigned block;
    unsigned position;
    unsigned defPosition;
    unsigned flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    tagNCOLLOAD *loads;
    char pad_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    int field_c;
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs;
    char pad_18[8];
    tagBV *stores;
    char pad_24[0x28];
    unsigned flags;
};
enum { AT_START = 1, BEFORE = 2, RECALC = 4 };

struct Arc {
    Arc *next;
    char pad_4[8];
    tagBLOCK *to;
};
struct tagBLOCK {
    char pad_0[0xc];
    Arc *successors;
    char pad_10[0xa8];
    unsigned number;
};
struct tagNCOLMINLIVE {
    unsigned firstDef;
    unsigned lastDef;
    char pad_8[3];
    unsigned char onExit;
    char field_c;
    unsigned char onEntry;
    char pad_e[2];
};

void SbvSetBit(tagBV *, unsigned long);

// The state by its own address. A table read through it is a value of its own: the original reads the table again.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// @ 0x10189e50 forced 0,1,2,3,4,5,6,22,23,24,25,7,8,9,10,11,20,13,14,15,16,17,18,19,41,42,43,51,52,53,54,55,56,57,58,44,45,46,47,48,49,50,59,60,61,62,12,26,27,63,66,67,68,69,70,71,72,65,28,29,30,31,32,33,34,35,36,37,38,39,40,64,21,77,73/74,75,76; speed off; prio t1070 first; counts entry=1048 fill bi@29.0=0:0:0 L4#1=1048/22978 L9#1=998/50 L11#1=30/70 L12#1=99/1 L16#1=1/99 L29#1=2/996 L29#2=995/1 L35#1=1034/652 L42#1=1048/1707 L43#1=2072/4004 L44#1=6065/11 L50#1=1943/0 L52#1=5948/117 L52#2=11/106 L60#1=1/99 L62#3=20/80 L62#4=70/30 L76#1=2648/376400 L77#1=173982/205066 L79#1=51990/210675 L81#1=9653/201022 L81#2=4/201018 L81#3=79026/121992 L83#1=5294/116698 L83#2=1432/115266 L91#1=1600/1048 L92#1=1048/133137 L93#1=132560/1625; reg t1017 edx; reg t1018 eax; reg _block$1 ebx; prio _block$1 22; swap 322; swap 331; swap 335
void NColDetermineStores(tagNCOLLIFETIME *life)
{
    tagNCOLTUPRGN *range = life->ranges;
    unsigned first = State()->blockOf[range->start];
    while (range->next)
        range = range->next;
    unsigned last = tlsContext.blockOf[range->end];
    tagBV *stores = life->stores;

    if (first == last) {
        for (tagNCOLREGION *r = life->regions; r; r = r->next) {
            for (tagNCOLLOAD *l = r->loads; l; l = l->next) {
                if (l->flags & RECALC)
                    continue;
                tagNCOLTUPNUMLIST *d = life->defs;
                unsigned pos = l->position;
                if (d) {
                    for (;;) {
                        tagNCOLTUPNUMLIST *next = d->next;
                        if (!next || next->position >= pos)
                            break;
                        d = next;
                    }
                    SbvSetBit(stores, d->position);
                }
            }
        }
        return;
    }
    if (!tlsContext.optimizing || FWvmSafe) {
        for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next)
            SbvSetBit(stores, d->position);
        return;
    }
    memset(&tlsContext.tls_f68c[first], 0, (last - first + 1) * sizeof(tagNCOLMINLIVE));
    for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next) {
        unsigned pos = d->position;
        unsigned defBlock = tlsContext.blockOf[pos];
        if (!State()->tls_f68c[defBlock].firstDef)
            State()->tls_f68c[defBlock].firstDef = pos;
        State()->tls_f68c[defBlock].lastDef = pos;
    }
    for (tagNCOLREGION *r = life->regions; r; r = r->next) {
        for (tagNCOLLOAD *l = r->loads; l; l = l->next) {
            if (l->flags & RECALC)
                continue;
            unsigned pos = l->position;
            unsigned block = tlsContext.blockOf[pos];
            if (l->flags & AT_START)
                ++pos;
            else if (l->flags & BEFORE)
                --pos;
            if (!tlsContext.tls_f68c[block].firstDef || tlsContext.tls_f68c[block].firstDef >= pos) {
                tlsContext.tls_f68c[block].onEntry = 1;
            } else {
                if (State()->tls_f68c[block].firstDef == State()->tls_f68c[block].lastDef) {
                    SbvSetBit(stores, State()->tls_f68c[block].lastDef);
                } else {
                    unsigned start = State()->tls_f68c[block].firstDef;
                    tagNCOLTUPNUMLIST *d = life->defs;
                    while (d) {
                        tagNCOLTUPNUMLIST *next = d->next;
                        if (d->position >= start && d->position < pos && (!next || next->position >= pos))
                            break;
                        d = next;
                    }
                    SbvSetBit(stores, d->position);
                }
            }
        }
    }

    // Block numbers start at one. Only a new entry demand needs another pass.
    int changed;
    do {
        changed = 0;
        for (unsigned b = last; b >= first; --b) {
            if (tlsContext.tls_f68c[b].onExit)
                continue;
            for (Arc *arc = tlsContext.blocks[b]->successors; arc; arc = arc->next) {
                unsigned succ = arc->to->number;
                if (succ <= last && succ >= first && tlsContext.tls_f68c[succ].onEntry) {
                    tlsContext.tls_f68c[b].onExit = 1;
                    if (!tlsContext.tls_f68c[b].onEntry && !tlsContext.tls_f68c[b].firstDef) {
                        tlsContext.tls_f68c[b].onEntry = 1;
                        changed = 1;
                    }
                    break;
                }
            }
        }
    } while (changed);
    for (unsigned b = last; b >= first; --b)
        if (tlsContext.tls_f68c[b].lastDef && tlsContext.tls_f68c[b].onExit)
            SbvSetBit(stores, tlsContext.tls_f68c[b].lastDef);
}
