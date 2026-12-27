// The ways of laying out the blocks of a function by its profile that are in use. Each stands in a pointer, so that another could be tried.
struct tagBLOCK;
struct tagFUNC;
struct tagTRACE;
typedef tagTRACE *(__fastcall *FORMTRACES)(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int);
typedef tagBLOCK *(__fastcall *BESTNEIGHBOUR)(tagBLOCK *, tagBLOCK *, tagBLOCK *, unsigned);
typedef tagTRACE *(__fastcall *TRACEORDER)(tagFUNC *, tagTRACE *, tagBLOCK *);

tagTRACE *PogoOptFormTracesCoreImpact(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int);
tagBLOCK *PogoOptFindBestPredecessorFull(tagBLOCK *, tagBLOCK *, tagBLOCK *, unsigned);
tagBLOCK *PogoOptFindBestSuccessorFull(tagBLOCK *, tagBLOCK *, tagBLOCK *, unsigned);
tagTRACE *PogoOptReorderTracesImpactAffinityMod(tagFUNC *, tagTRACE *, tagBLOCK *);

extern const FORMTRACES g_1001d510;
extern const BESTNEIGHBOUR g_1001d514, g_1001d51c;
extern const TRACEORDER g_1001d518;

// @ 0x1001d510 data
const FORMTRACES g_1001d510 = PogoOptFormTracesCoreImpact;
// @ 0x1001d514 data
const BESTNEIGHBOUR g_1001d514 = PogoOptFindBestPredecessorFull;
// @ 0x1001d518 data
const TRACEORDER g_1001d518 = PogoOptReorderTracesImpactAffinityMod;
// @ 0x1001d51c data
const BESTNEIGHBOUR g_1001d51c = PogoOptFindBestSuccessorFull;
