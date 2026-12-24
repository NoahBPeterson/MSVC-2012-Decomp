// build: /O2
// What a split region keeps of its pieces: the per-block marks NColRangesToMinTupleRegions turns into tuple ranges.

// A piece of a lifetime (NColBestCoverage's f668 entries, 0x18 bytes).
struct tagNCOLRANGE {
    unsigned begin;                                 // 0x0, first tuple
    unsigned end;                                   // 0x4, last tuple
    unsigned firstAppear;                           // 0x8, 0 when none lies inside
    unsigned lastAppear;                            // 0xc
    unsigned weight;                                // 0x10
    int stopsInside;                                // 0x14, the value is not live on past end
};

// A definition or use of the lifetime, in order of position.
struct tagNCOLAPPEAR {
    tagNCOLAPPEAR *next;
    unsigned position;
};

struct tagNCOLLIFETIME {
    char field_0[0x14];
    tagNCOLAPPEAR *defs;                            // 0x14
    tagNCOLAPPEAR *uses;                            // 0x18
};

struct tagBLOCK;

// A flow edge: on its source's successor list and its target's predecessor list.
struct tagEDGE {
    tagEDGE *nextSucc;                              // 0x0
    tagEDGE *nextPred;                              // 0x4
    tagBLOCK *from;                                 // 0x8
    tagBLOCK *to;                                   // 0xc
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                                // 0x8
    char field_c[8];
    tagBLOCK *header;                               // 0x14
    tagBLOCK *last;                                 // 0x18
};

struct tagBLOCK {
    char field_0[8];
    tagEDGE *preds;                                 // 0x8
    tagEDGE *succs;                                 // 0xc
    char field_10[0x9c];
    tagLOOP *loop;                                  // 0xac, the innermost loop holding the block
    char field_b0[8];
    unsigned cluster;                               // 0xb8, the block's number
};

// Per-block data of the allocator (TLS 0xf648, 0x34 bytes a block).
struct tagNCOLBLOCKDATA {
    char field_0[0x24];
    unsigned start;                                 // 0x24, the block's first tuple
    int depth;                                      // 0x28, loop depth
    char field_2c[8];
};

// What NColMinimizeRangeLiveness marks per block (TLS 0xf68c, 0x10 bytes a block).
struct tagNCOLMINLIVE {
    unsigned first;                                 // 0x0, the first boundary inside the block
    unsigned last;                                  // 0x4, the last one
    unsigned char entered;                          // 0x8, a piece comes in at the block's entry
    unsigned char left;                             // 0x9, a piece goes out at its exit
    unsigned char entryKept;                        // 0xa
    unsigned char exitKept;                         // 0xb
    unsigned char exitTouched;                      // 0xc, the value at exit is defined or used in the block
    unsigned char entryUsed;                        // 0xd, the value at entry is used in the block
    char field_e[2];
};

struct tagNCOLTUPINFO {
    char field_0[0xd];
    unsigned char flags;                            // 0xd, bit 0: an instruction
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) tagBLOCK **tls_f64c;
extern __declspec(thread) unsigned *tls_f650;      // tuple -> block
extern __declspec(thread) tagNCOLTUPINFO **tls_f654;
extern __declspec(thread) tagNCOLMINLIVE *tls_f68c;
extern __declspec(thread) int tls_dcf4;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

extern __declspec(thread) unsigned *tls_f670;       // tuple -> loop depth

// The first tuple of the loop that a tuple is in (its own marker is in loopstart.cpp).
// Its body has to be here: that it stores nothing lets the compiler keep tls_f68c over the call.
__declspec(noinline) unsigned NColGetLoopStart(unsigned tup)
{
    tagNCOLBLOCKDATA *blocks = tls_f648;
    unsigned *levels = tls_f670;
    unsigned res = blocks[tup].start;
    --tup;
    __assume(tup != (unsigned)-1);
    tagNCOLBLOCKDATA *cur = &blocks[tup];
    unsigned best = levels[res];
    unsigned at = cur->start;
    while (best <= levels[at]) {
        res = at;
        cur--;
        at = cur->start;
    }
    return res;
}

// @ 0x100c7f00 forced 0,1,2,3,4,5,9,10,11,12,13,14,15,16,17,18,19,21,22,23,24,25,121,122,123,131,109,110,111,112,113,26,27,28,29,30,31,32,33,34,37,38,35,36,49,50,51,52,53,56,57,58,59,60,61,62,64,65,66,67,68,69,39,6,7,8,20,40,41,42,43,88,89,84,85,86,87,114,115,54,70,71,72,73,74,55,78,79,80,81,98,99,118,119,120,133,134,63,75,76,77,95,96,97,116,117,82,83,124,125,126,44,45,90,91,92,127,128,129,103,104,105,106,107,108,136,137,100,130,93,94,132,46,47,48,101,102,135; lines docs/forced/100c7f00.txt
tagNCOLRANGE *NColMinimizeRangeLiveness(tagNCOLLIFETIME *life, tagNCOLRANGE *ranges, int n, unsigned first,
                                        unsigned last, unsigned b0, unsigned b1)
{
    tagNCOLRANGE *best = 0;
    unsigned maxWeight = 0;
    int i;
    for (i = 0; i < n; i++) {
        tagNCOLRANGE *p = &ranges[i];
        if (p->weight > maxWeight) {
            maxWeight = p->weight;
            best = p;
        }
        unsigned lo = p->begin;
        unsigned bb = tls_f650[lo];
        unsigned hi = p->end;
        unsigned be = tls_f650[hi];
        if (lo > tls_f648[bb].start) {
            if (!tls_f68c[bb].first)
                tls_f68c[bb].first = lo - 1;
            tls_f68c[bb].last = lo - 1;
        }
        if (hi < tls_f648[be + 1].start - 1) {
            if (!tls_f68c[be].first)
                tls_f68c[be].first = hi + 1;
            tls_f68c[be].last = hi + 1;
        }
        for (unsigned b = bb + 1; b < be; b++) {
            tls_f68c[b].entered = 1;
            tls_f68c[b].left = 1;
        }
        if (bb != be) {
            tls_f68c[bb].left = 1;
            tls_f68c[be].entered = 1;
        }
        if (lo == tls_f648[bb].start)
            tls_f68c[bb].entered = 1;
        if (hi == tls_f648[be + 1].start - 1 && !p->stopsInside)
            tls_f68c[be].left = 1;
        // A piece after which the value is not live on, inside a loop it entered through the header: when no
        // appearance lies in the loop, the value waits in memory over it.
        if (tls_dcf4 && !FWvmSafe.value && (p->stopsInside || i + 1 == n || ranges[i + 1].begin > hi + 1)) {
            for (tagLOOP *loop = tls_f64c[be]->loop; loop; loop = loop->parent) {
                unsigned lastT = tls_f648[loop->last->cluster + 1].start - 1;
                if (lastT == hi)
                    continue;
                unsigned header = loop->header->cluster;
                if (!tls_f68c[header].entered)
                    break;
                unsigned hfirst = tls_f648[header].start;
                int j;
                for (j = i; ; j--) {
                    tagNCOLRANGE *q = &ranges[j];
                    if (!q->lastAppear) {
                        if (j == 0)
                            break;
                        continue;
                    }
                    if (q->lastAppear <= hfirst)
                        break;
                    if (tls_f650[q->begin] != tls_f650[q->end] || !(tls_f654[q->begin]->flags & 1)) {
                        j = i + 1;
                        break;
                    }
                    if (j == 0)
                        break;
                }
                if (j > i)
                    break;
                int k;
                for (k = i + 1; k < n; k++) {
                    tagNCOLRANGE *q = &ranges[k];
                    if (q->firstAppear) {
                        if (q->firstAppear <= lastT)
                            break;
                        if (tls_f650[q->begin] != tls_f650[q->end] || !(tls_f654[q->begin]->flags & 1)) {
                            k = n;
                            break;
                        }
                    }
                }
                if (k != n)
                    break;
                unsigned hb = tls_f650[hfirst];
                tls_f68c[hb].first = hfirst;
                unsigned lb = tls_f650[lastT];
                for (unsigned b = hb; b <= lb; b++)
                    tls_f68c[b].entered = 0;
            }
        }
    }
    for (tagNCOLAPPEAR *d = life->defs; d; d = d->next) {
        unsigned pos = d->position;
        if (pos < first)
            continue;
        if (pos > last)
            break;
        unsigned b = tls_f650[pos];
        if (tls_f68c[b].last < pos) {
            tls_f68c[b].last = pos;
            if (tls_f68c[b].left)
                tls_f68c[b].exitTouched = 1;
        }
        tagNCOLMINLIVE *e = &tls_f68c[b];
        if (!e->first || e->first > pos + 1)
            e->first = pos + 1;
    }
    for (tagNCOLAPPEAR *u = life->uses; u; u = u->next) {
        unsigned pos = u->position;
        if (pos < first)
            continue;
        if (pos > last)
            break;
        unsigned b = tls_f650[pos];
        if (tls_f68c[b].entered) {
            unsigned f = tls_f68c[b].first;
            if (!f || f > pos)
                tls_f68c[b].entryUsed = 1;
        }
        if (tls_f68c[b].left && tls_f68c[b].last < pos)
            tls_f68c[b].exitTouched = 1;
    }
    // Backward: a left block a successor of which uses its entry value keeps its exit value.
    int changed;
    do {
        changed = 0;
        for (unsigned b = b1; b >= b0; b--) {
            if (tls_f68c[b].exitKept || !tls_f68c[b].left)
                continue;
            for (tagEDGE *s = tls_f64c[b]->succs; s; s = s->nextSucc) {
                if (tls_f68c[s->to->cluster].entryUsed) {
                    tls_f68c[b].exitKept = 1;
                    if (tls_f68c[b].entered && !tls_f68c[b].entryUsed && !tls_f68c[b].first) {
                        tls_f68c[b].entryUsed = 1;
                        changed = 1;
                    }
                    break;
                }
            }
        }
    } while (changed);
    // Forward: an entered block a predecessor of which touched its exit value keeps its entry value.
    do {
        changed = 0;
        for (unsigned b = b0; b <= b1; b++) {
            if (tls_f648[b].depth == 1) {
                if (!tls_f68c[b].exitTouched && !tls_f68c[b].last && tls_f68c[b].exitKept && b < b1
                    && tls_f648[b + 1].depth == 0 && tls_f68c[b + 1].entryUsed) {
                    unsigned start = tls_f650[NColGetLoopStart(b)];
                    if (tls_f68c[start].entryKept && tls_f68c[start].entryUsed)
                        tls_f68c[b].exitTouched = 1;
                }
            }
            if (tls_f68c[b].entryKept || !tls_f68c[b].entered)
                continue;
            for (tagEDGE *pr = tls_f64c[b]->preds; pr; pr = pr->nextPred) {
                if (tls_f68c[pr->from->cluster].exitTouched) {
                    tls_f68c[b].entryKept = 1;
                    if (tls_f68c[b].left && !tls_f68c[b].exitTouched && !tls_f68c[b].first) {
                        tls_f68c[b].exitTouched = 1;
                        changed = 1;
                    }
                    break;
                }
            }
        }
    } while (changed);
    for (unsigned b = b0; b <= b1; b++) {
        tls_f68c[b].entryKept &= tls_f68c[b].entryUsed;
        tls_f68c[b].exitKept &= tls_f68c[b].exitTouched;
    }
    return best;
}
