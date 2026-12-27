// Profile-guided optimisation of the flow graph: trace formation.
// This file is built without LTCG so that thread-local offsets are encoded as SECREL relocations.
struct tagBLOCK;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char pad[8]; tagFLOWGRAPH *graph; char pad_c[0xe4 - 0xc]; int flags; };
struct tagTRACE;

void __fastcall PogoOptPrepTraceFormation(tagFUNC *);
void __fastcall PogoOptMergeSEHRegions(tagFUNC *);
void __fastcall PogoOptMergeCatchRegions(tagFUNC *);
char *__fastcall getmem(unsigned, unsigned);
extern void *g_1001d510;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dc50;

enum tagMEMPOOL { MEMPOOL_8 = 8 };
void __fastcall freemem(tagMEMPOOL);
__int64 __fastcall PogoOptTotalTaken(tagFUNC *, char *, __int64 &);
void __fastcall PogoOptPeeps(tagFUNC *);
void __fastcall PogoOptBranchPairPeep(tagFUNC *);
tagTRACE *__fastcall PogoOptBuildRuns(tagFUNC *);
extern __declspec(thread) int tls_107c8;

// @ 0x10213fc0 exact
void __fastcall PogoOptCodeMotion(tagFUNC *func)
{
    __int64 total;
    freemem(MEMPOOL_8);
    if (!tls_107c8) {
        PogoOptTotalTaken(func, 0, total);
        PogoOptPeeps(func);
        PogoOptBuildRuns(func);
        if (!tls_1073c)
            return;
        PogoOptTotalTaken(func, "Trace formation", total);
        PogoOptBranchPairPeep(func);
    }
    freemem(MEMPOOL_8);
}

// @ 0x10214820 exact
tagTRACE *__fastcall PogoOptFormTraces(tagFUNC *func, tagBLOCK **blocks)
{
    PogoOptPrepTraceFormation(func);
    if (!tls_1073c)
        return 0;
    char *traces = getmem(8, tls_dc50 * 4);
    int flags = func->flags;
    if (flags & 0x4000000)
        PogoOptMergeSEHRegions(func);
    else if (flags & 0xa00000)
        PogoOptMergeCatchRegions(func);
    return ((tagTRACE *(__fastcall *)(tagTRACE *, tagBLOCK *, tagBLOCK *, char *, int))g_1001d510)(
        0, func->graph->first, func->graph->last, traces, 0);
}
