// build: /GS
// Write the optimized functions' data sets back into the profile database: the counts of the paths that inlining
// created, which of the old paths were used, and what was inlined where.
#include "datasets.h"

typedef unsigned short Wide;

// One data set as the database keeps it.
struct PgdDataSet {
    unsigned path : 30;                 // +0x00
    unsigned used : 1;
    unsigned created : 1;               // made by an earlier compilation
    int counts;                         // +0x04, offset in the stream of counts
    int field_8;
};
struct PgdValueCount {
    unsigned packed;
    int values;                         // +0x04, index in the stream of values
};
struct PgdFunction {
    char field_0[0xc];
    unsigned short valueProbes;         // +0x0c
    char field_e[4];
    unsigned short dataSetCount;        // +0x12
    unsigned char perPath : 1;          // +0x14
    char field_15;
    unsigned short bit0 : 1;            // +0x16
    unsigned short field_18;            // +0x18
    char field_1a[0x28 - 0x1a];
    int counts;                         // +0x28
    int field_2c;
    int firstDataSet;                   // +0x30
    unsigned long symbol;               // +0x34
    int field_38;
    unsigned short simpleProbes;        // +0x3c
    char field_3e[6];
    int liveInstructions;               // +0x44
};
// The flags of a call graph node, from +0xfc.
struct NodeFlags {
    unsigned : 16;
    unsigned deleted : 1;
    unsigned bit17 : 1;
};
struct History {
    __int64 field_0;
    char field_8[0x18];
    int kind;                           // +0x20
    int field_24;
};
enum { STREAM_FUNCTIONS = 0, STREAM_COUNTS = 0xa, STREAM_VALUES = 0xb, STREAM_DATA_SETS = 0xc,
       STREAM_LINEAR_INLINEES = 0x14, STREAM_PARTIAL_INLINEES = 0x15 };

extern "C" {
__declspec(dllimport) void __stdcall PogoDbOpenFunction(PgdFunction *);
__declspec(dllimport) void __stdcall PogoDbCloseFunction();
__declspec(dllimport) PgdFunction *__stdcall PogoDbReadFunction(PgdFunction *);
__declspec(dllimport) PgdDataSet *__stdcall PogoDbReadDataSet(PgdDataSet *);
__declspec(dllimport) void *__stdcall PogoDbReadValueProbe(void *, PgdValueCount **, int);
__declspec(dllimport) void __stdcall PogoDbStreamReplace(int, void *, int);
__declspec(dllimport) void __stdcall PogoDbStreamTruncate(int, int);
__declspec(dllimport) void __stdcall PogoDbModifiedFunctionData();
__declspec(dllimport) void __stdcall PogoDbModifiedDataSets();
__declspec(dllimport) int __stdcall PogoDbUpdateHistory(History *, const Wide *);
void *__cdecl memset(void *, int, unsigned);
}
#pragma intrinsic(memset)
template <unsigned N> int __cdecl swprintf_s(Wide (&)[N], const Wide *, ...);
void *p2malloc(unsigned);
tagSYMBOL *PogoCgMapPogoSymIdToSsr(unsigned long);
void PogoPrepOutputValueData(tagPGDVALUECOUNTRECORD *, tagPGDVALUEDATARECORD *, tagPGDFUNCRECORD *, unsigned long);
void PogoPrepWriteLinearFlowInlinees(tagCALLGRAPHNODE *, tagPOGODATASET *);
void PogoPrepWritePartialInlinee(tagCALLGRAPHNODE *, tagPOGODATASET *);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoSpeedThreshold;
extern void *g_103fa244;                    // the header of the database
extern char *g_103fa258;                    // the stream of counts
extern tagPGDVALUEDATARECORD *g_103fa25c;   // the stream of values
extern const Wide g_1003cf00[];

static __forceinline unsigned IsFunction(tagSYMBOL *symbol)
{
    unsigned value = *(unsigned *)((char *)symbol + 0x3b) >> 15 & 1;
    __assume(symbol != 0);
    return value;
}

// The node of a function of the database: null for one that is gone.
static __forceinline tagCALLGRAPHNODE *NodeOf(PgdFunction *function)
{
    tagSYMBOL *symbol = PogoCgMapPogoSymIdToSsr(function->symbol);
    if (!symbol)
        return 0;
    if (!IsFunction(symbol))
        return 0;
    return symbol->node;
}

static __forceinline PgdValueCount *ValuesAt(char *base, int offset)
{
    __assume(base != 0);
    return (PgdValueCount *)(base + offset);
}

// Read again after the store to `value`, whose address is taken.
static __forceinline int CountsOf(PgdDataSet *set)
{
    __assume(set != 0);
    return set->counts;
}

static __forceinline NodeFlags *FlagsOf(tagCALLGRAPHNODE *node)
{
    return (NodeFlags *)&node->flags;
}

static __forceinline int IsDeleted(tagCALLGRAPHNODE *node)
{
    return ((unsigned char *)node)[0xfe] & 1;
}

static __forceinline void OutputValues(void *counts, PgdFunction *function, int offset)
{
    PogoPrepOutputValueData((tagPGDVALUECOUNTRECORD *)counts, g_103fa25c, (tagPGDFUNCRECORD *)function, offset);
}

// @ 0x1021a3b0 open 91% regalloc: with frame align pad, swap 146 and swap 193 only the constant 1 differs besides stack slots
// In the first loop over the functions it is in ecx where the original has an immediate, and in the second an immediate where
// the original has edx (and eax, edx; test byte ptr [ebx + 0xfe], dl; mov [rewriteValues], edx). Tried: spill, recalc, reg and
// prio lines on k1 and k0, alone and in pairs; 24 spellings of IsDeleted.
void PogoPrepUpdateProfile()
{
    History history = { 0 };
    int dataSetsModified = 0;
    PgdDataSet *next = 0;
    PgdDataSet *dataSets = 0;
    tagCALLGRAPHNODE *node;                 // not set before the first function

    PogoDbStreamReplace(STREAM_FUNCTIONS, g_103fa244, 0x58);
    if (PogoIncrementalAllowed.value) {
        for (PgdFunction *function = PogoDbReadFunction(0); function; function = PogoDbReadFunction(function)) {
            if (function)
                node = NodeOf(function);
            if (!node || IsDeleted(node))
                continue;
            PogoDbOpenFunction(function);
            tagPOGODATASET *data = node->pogo->dataSets;
            for (PgdDataSet *set = PogoDbReadDataSet(0); set; set = PogoDbReadDataSet(set)) {
                if (set->created)
                    continue;
                unsigned path = set->path;
                if (!path || !data)
                    continue;
                while (data && !data->counts)
                    data = data->next;
                if (!data)
                    continue;
                if (data->path != path) {
                    tagPOGODATASET *into = PogoPrepLocateDataSet(node, path);
                    if (into) {
                        while (data && data != into) {
                            tagPOGODATASET *following = data->next;
                            data->flags &= ~1;
                            PogoPrepCombineDataSetsOnPath(node, node->path, data->path);
                            data = following;
                        }
                        data = into->next;
                    }
                } else {
                    data = data->next;
                }
            }
            PogoDbCloseFunction();
        }
    }

    int countsEnd, valuesEnd;
    int rewriteValues = 0;
    PogoDbStreamQueryCb(STREAM_COUNTS, &countsEnd);
    PogoDbStreamQueryCb(STREAM_VALUES, &valuesEnd);
    valuesEnd = (unsigned)valuesEnd >> 4;
    int kept = 0, added = 0, dropped = 0;
    PgdValueCount *value;                   // one variable for both uses
    for (PgdFunction *function = PogoDbReadFunction(0); function; function = PogoDbReadFunction(function)) {
        PogoDbOpenFunction(function);
        for (PgdDataSet *set = PogoDbReadDataSet(0); set; set = PogoDbReadDataSet(set)) {
            if (set->created) {
                ++dropped;
                if (set->counts < countsEnd)
                    countsEnd = set->counts;
                for (void *probe = PogoDbReadValueProbe(0, &value, set->counts); probe;
                     probe = PogoDbReadValueProbe(probe, &value, set->counts))
                    if (value->values < valuesEnd)
                        valuesEnd = value->values;
            } else {
                ++kept;
            }
        }
        PogoDbCloseFunction();
        if (function)
            node = NodeOf(function);
        if (node && !IsDeleted(node)) {
            for (tagPOGODATASET *data = node->pogo->dataSets; data; data = data->next)
                if (data->counts && data->flags & 2)
                    ++added;
            if (node->pogo->flags & 0x10)
                rewriteValues = 1;
        }
    }

    int inPlace, functionsModified;
    PgdDataSet *end;
    if (dropped + added == 0) {
        inPlace = 1;
        dataSetsModified = 0;
        functionsModified = 0;
    } else {
        unsigned size = (kept + added) * sizeof(PgdDataSet);
        inPlace = 0;
        functionsModified = 1;
        dataSets = (PgdDataSet *)p2malloc(size);
        next = dataSets;
        end = (PgdDataSet *)((char *)dataSets + size);
    }

    if (rewriteValues) {
        PogoDbStreamTruncate(STREAM_VALUES, 0);
        for (PgdFunction *function = PogoDbReadFunction(0); function; function = PogoDbReadFunction(function))
            OutputValues(g_103fa258, function, function->counts);
        for (PgdFunction *function = PogoDbReadFunction(0); function; function = PogoDbReadFunction(function)) {
            if (function->dataSetCount) {
                PogoDbOpenFunction(function);
                for (PgdDataSet *set = PogoDbReadDataSet(0); set; set = PogoDbReadDataSet(set))
                    if (!set->created)
                        OutputValues(g_103fa258, function, set->counts);
                PogoDbCloseFunction();
            }
        }
        PogoDbStreamReplace(STREAM_COUNTS, g_103fa258, countsEnd);
    } else if (dropped) {
        PogoDbStreamTruncate(STREAM_COUNTS, countsEnd);
        PogoDbStreamTruncate(STREAM_VALUES, valuesEnd << 4);
    }

    int countsStart = countsEnd;
    PogoDbStreamTruncate(STREAM_LINEAR_INLINEES, 0);
    PogoDbStreamTruncate(STREAM_PARTIAL_INLINEES, 0);
    for (PgdFunction *function = PogoDbReadFunction(0); function; function = PogoDbReadFunction(function)) {
        PogoDbOpenFunction(function);
        if (function)
            node = NodeOf(function);
        if (node && !FlagsOf(node)->deleted) {
            if (function->bit0 != FlagsOf(node)->bit17) {
                function->bit0 = FlagsOf(node)->bit17;
                functionsModified = 1;
            }
            if (node->liveInstructions != function->liveInstructions) {
                function->liveInstructions = node->liveInstructions;
                functionsModified = 1;
            }
            if (*(int *)((char *)node + 0xbf) != function->field_18) {
                function->field_18 = *(int *)((char *)node + 0xbf);
                functionsModified = 1;
            }
        }
        if (function->perPath) {
            int size = (function->simpleProbes + function->valueProbes) * sizeof(__int64);
            tagPOGODATASET *data = node ? node->pogo->dataSets : 0;
            int first = next - dataSets;
            for (PgdDataSet *set = PogoDbReadDataSet(0); set; set = PogoDbReadDataSet(set)) {
                if (inPlace != 1 && next >= end)
                    break;
                unsigned path = set->path;
                if (!path) {
                    if (!inPlace)
                        *next++ = *set;
                    continue;
                }
                unsigned used = 0;
                while (data && !data->counts)
                    data = data->next;
                if (set->created)
                    continue;
                if (data && data->path == path) {
                    used = data->flags & 1;
                    if (data->flags & 2)
                        --added;
                    data = data->next;
                }
                if (inPlace) {
                    if (set->used != used) {
                        set->used = used;
                        dataSetsModified = 1;
                    }
                    continue;
                }
                set->used = used;
                if (set->counts >= countsStart) {
                    PogoDbStreamAppend(STREAM_COUNTS, g_103fa258 + set->counts, size);
                    set->counts = countsEnd;
                    countsEnd += size;
                }
                if (!rewriteValues && function->valueProbes) {
                    value = (PgdValueCount *)((char *)((PgdValueCount *)g_103fa258 + function->simpleProbes) + CountsOf(set));
                    if (value->values >= valuesEnd)
                        OutputValues(g_103fa258, function, set->counts);
                }
                *next++ = *set;
            }
            if (added) {
                for (; data; data = data->next) {
                    if (next >= end)
                        break;
                    if (data->counts && data->flags & 2) {
                        next->path = data->path;
                        next->used = data->flags;
                        next->created = 1;
                        next->counts = countsEnd;
                        ++next;
                        OutputValues(data->counts, function, 0);
                        PogoDbStreamAppend(STREAM_COUNTS, data->counts, size);
                        countsEnd += size;
                        --added;
                    }
                }
            }
            if (!inPlace) {
                function->firstDataSet = first;
                function->dataSetCount = (next - dataSets) - function->firstDataSet;
            }
        }
        if (node) {
            if (node->pogo->data)
                PogoPrepWriteLinearFlowInlinees(node, node->pogo->data);
            for (tagPOGODATASET *each = node->pogo->dataSets; each; each = each->next) {
                if (each->counts) {
                    PogoPrepWriteLinearFlowInlinees(node, each);
                    if (node->flags & 0x100 && each->callers->field_0)
                        PogoPrepWritePartialInlinee(node, each);
                }
            }
        }
        PogoDbCloseFunction();
    }
    if (functionsModified)
        PogoDbModifiedFunctionData();
    if (inPlace) {
        if (dataSetsModified)
            PogoDbModifiedDataSets();
    } else {
        PogoDbStreamReplace(STREAM_DATA_SETS, dataSets, (next - dataSets) * sizeof(PgdDataSet));
        free(dataSets);
    }

    Wide message[31];
    swprintf_s(message, g_1003cf00, PogoSpeedThreshold.value, PogoInlineThreshold.value);
    memset(&history, 0, sizeof history);
    history.kind = 4;
    PogoDbUpdateHistory(&history, message);
}
