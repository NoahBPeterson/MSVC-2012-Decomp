// build: ltcg
// The driver of the new register allocator: clear the per-thread state, run the analysis passes over
// the function's candidates, then free the scratch storage.
#include "context.h"

struct tagFLOWGRAPH;
struct tagNCOLLIFETIME;
struct tagBLOCK;

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned position;                              // 0x4
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *reach;                            // 0x8
};

enum tagMEMPOOL {
    MP_8 = 8,
    MP_9 = 9,
    MP_15 = 15,
};

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct Symbol {
    char pad[8];
    unsigned char kind;                             // 0x8
    char pad_9[0x2f];
    unsigned field_38;                              // 0x38
    unsigned field_3c;                              // 0x3c
    unsigned field_40;                              // 0x40
    unsigned field_44;                              // 0x44
    char pad_48[0x64 - 0x48];
};

struct SymBlock {
    SymBlock *next;                                 // 0x0
    char *end;                                      // 0x4
    char pad_8[4];
    Symbol symbols[1];                              // 0xc
};

struct tagBESYMTAB {
    char pad[0x10];
    SymBlock *blocks;                               // 0x10
};

char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);

int NColAddingLoopBodyToCluster(tagBLOCK *, unsigned);
int NColAddingHotTraceToCluster(tagBLOCK *, unsigned);
void NColBlockInfo(tagFUNC *);
void NColCanon(tagFUNC *);
void NColMdPerFuncInit(tagFUNC *);
unsigned NColInitializeSyms(tagFUNC *, unsigned *, unsigned *);
void NColDoLiveness(tagFUNC *, unsigned, unsigned);
void NColBuildTraces(tagFUNC *);
void NColBuildInfo(tagFUNC *, unsigned, unsigned);
void NColSubsumption(unsigned);
void NColFoldTooCheap(unsigned);
void NColBuildSpillAvoid(unsigned);
tagNCOLLIFETIME **NColPrioritizeCandidates(unsigned, unsigned);
void NColProcessCandidate(tagNCOLLIFETIME *);
void NColPostspill();
void NColInsertPhysregSpills(tagFUNC *);
void NColRewriteCandidate(tagNCOLLIFETIME *, tagFUNC *);
void NColSinkStores();
void NColAdjustTransferSpills(tagFUNC *);
void NColRemovePlaceholders(tagFUNC *);
void NColDetectDuplicateSpills(tagFUNC *);

// The body of zerosym.cpp (0x10179100, built for speed there too), so that the link knows that it leaves edx alone:
// NColor keeps its zero there over the call.
#pragma optimize("t", on)
__declspec(noinline) void NColZeroSymScratch(void)
{
    for (SymBlock *b = tlsContext.symtab->blocks; b; b = b->next) {
        for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
            if (s->kind == 0x10)
                continue;
            s->field_38 = 0;
            s->field_3c = 0;
            s->field_40 = 0;
            s->field_44 = 0;
        }
    }
}
#pragma optimize("", on)

// @ 0x10066390 forced 0,5,6,11,14,15,19,20,21,22,24,27,16,17,18,12,13,25,26/1,2,3,4,7,8,9,10,23; shrinkwrap off
void NColor(tagFUNC *func)
{
    unsigned nregions;
    unsigned ntuples;

    freemem(MP_8);
    freemem(MP_9);
    tlsContext.nothingToColor = 0;
    tlsContext.tls_f660 = 0;
    tlsContext.tls_f664 = 0;
    tlsContext.tls_f694 = 0;
    tlsContext.entryEnd = 0;
    tlsContext.tls_f6a8 = 0;
    tlsContext.zones = 0;
    tlsContext.sinkList = 0;
    tlsContext.extraRegs = 0;
    tlsContext.otherCount = 0;

    if (tlsContext.profileMode == 2 && tlsContext.optimizing && !FWvmSafe.value && tlsContext.favorSpeed)
        tlsContext.clusterCallback = NColAddingHotTraceToCluster;
    else
        tlsContext.clusterCallback = NColAddingLoopBodyToCluster;

    NColZeroSymScratch();
    tlsContext.tls_1196c = 0;
    NColBlockInfo(func);
    NColCanon(func);
    NColMdPerFuncInit(func);
    unsigned ncandidates = NColInitializeSyms(func, &nregions, &ntuples);

    tlsContext.candidateCount = ncandidates;
    ((void *&)tlsContext.candidates) = getmem(8, (ncandidates + 1) * 0x5c);
    ((void *&)tlsContext.tls_f644) = getmem(8, (nregions + 1) * 0xc);
    unsigned regionBytes = ntuples * 0x18;
    ((void *&)tlsContext.tls_f668) = getmem(8, regionBytes);
    ((void *&)tlsContext.tls_f66c) = getmem(8, regionBytes);
    unsigned tupleCount = ntuples;
    unsigned symBytes = tupleCount * 4;
    tlsContext.tls_f678 = getmem(8, symBytes);
    tlsContext.tupleCount = tupleCount;
    ((void *&)tlsContext.tls_f6d0) = getmem(8, 0x5b0);

    NColDoLiveness(func, ncandidates, tupleCount);
    if (tlsContext.profileMode == 2 && tlsContext.optimizing && !FWvmSafe.value && tlsContext.favorSpeed)
        NColBuildTraces(func);
    NColBuildInfo(func, ntuples, ncandidates);

    if (tlsContext.optimizing && !FWvmSafe.value) {
        NColSubsumption(ncandidates);
        NColFoldTooCheap(ncandidates);
        ((void *&)tlsContext.tls_f688) = getmem(8, symBytes);
        NColBuildSpillAvoid(nregions);
        ((void *&)tlsContext.tls_f6a0) = getmem(8, 0x5b0);
    } else {
        tlsContext.tls_f688 = 0;
    }

    tagNCOLLIFETIME **ordered = NColPrioritizeCandidates(ncandidates, ntuples);
    for (tagNCOLLIFETIME **p = ordered; *p; ++p)
        NColProcessCandidate(*p);

    NColPostspill();
    tlsContext.line = 0;
    NColInsertPhysregSpills(func);

    for (tagNCOLLIFETIME **p = ordered; *p; ++p)
        NColRewriteCandidate(*p, func);

    NColSinkStores();
    if (((unsigned &)tlsContext.tls_f694))
        NColAdjustTransferSpills(func);
    if (tlsContext.optimizing && !FWvmSafe.value)
        NColRemovePlaceholders(func);
    NColDetectDuplicateSpills(func);

    freemem(MP_8);
    freemem(MP_15);
    LgFreeReachInfoGraph(func->reach);
}
