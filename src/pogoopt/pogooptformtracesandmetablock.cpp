// Forms traces over the blocks between two blocks, lays them out and merges them and the last block into the first.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
struct tagSYMBOL;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *sink;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10[3];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int order;
    char pad_bc[0xd0 - 0xbc];
    __int64 count;
};
struct tagGRAPH;
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    char pad_c[0x48 - 0xc];
    int lineBase;
    char pad_4c[0xe4 - 0x4c];
    int flags;
};
struct TRACEBLOCK {
    TRACEBLOCK *next;
    tagBLOCK *block;
};
struct tagTRACE {
    tagTRACE *next;
    TRACEBLOCK *blocks;
};
struct tagREGION {
    int field_0;
    int kind;
    int field_8[2];
    tagREGION *parent;
    char pad_14[0x5c - 0x14];
    Tuple *begin;
};
tagBLOCK *PogoOptFormTracesAndMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);
void PogoOptSplitTraces(tagTRACE *, tagTRACE **, tagTRACE **);
void PogoOptCombineTraces(tagTRACE *, tagTRACE *);
tagBLOCK *PogoOptReorderTrace(tagBLOCK *, tagTRACE *, tagFUNC *, int);
tagBLOCK *PogoOptFormMetaBlock(tagFUNC *, tagTRACE *);
tagBLOCK *PogoOptMergeForMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
typedef tagTRACE *(__fastcall *FORMTRACES)(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int);
typedef tagTRACE *(__fastcall *TRACEORDER)(tagFUNC *, tagTRACE *, tagBLOCK *);
extern const FORMTRACES g_1001d510;
extern const TRACEORDER g_1001d518;
// @ 0x102148a0 forced conv ?PogoOptReorderTrace@@YIPAUtagBLOCK@@PAU1@PAUtagTRACE@@PAUtagFUNC@@H@Z dead=2
tagBLOCK *PogoOptFormTracesAndMetaBlock(tagFUNC *func, tagBLOCK *first, tagBLOCK *last, tagBLOCK **blocks)
{
    if (first == last)
        return first;
    if (first->next != last) {
        tagTRACE *traces = g_1001d510(
            0, first->next, last->prev, blocks, 1);
        if (!traces)
            return 0;
        tagTRACE *live, *dead;
        PogoOptSplitTraces(traces, &live, &dead);
        tagTRACE *t = g_1001d518(0, live, first->prev);
        if (t) {
            PogoOptCombineTraces(t, t->next);
            PogoOptCombineTraces(t, dead);
        } else {
            t = dead;
            PogoOptCombineTraces(t, t->next);
        }
        t->next = 0;
        PogoOptReorderTrace(first, t, 0, 0);
        PogoOptMergeForMetaBlock(func, first, PogoOptFormMetaBlock(func, t));
    }
    return PogoOptMergeForMetaBlock(func, first, last);
}
