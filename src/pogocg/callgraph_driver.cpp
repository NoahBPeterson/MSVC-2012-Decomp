// Drives the work on the call graph for a profiled build: what is instrumented, and the order the functions go in.
struct tagMOD;
struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    public: T value;
public:
    __forceinline operator T() const { return value; }
    __forceinline T operator=(T other) { return value = other; }
    __forceinline T *address() { return &value; }
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                                     // 0x8
    char field_c[0x2f];
    unsigned field_3b : 10;                             // 0x3b
    unsigned isImported : 1;
    unsigned field_3c_3 : 21;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0x24];
    tagSYMBOL *next;                                    // 0x80  the next function
    char field_84[0xa];
    int field_8e;                                       // 0x8e
    char field_92[0x1c];
    union {
        unsigned flags;                                 // 0xae
        struct {
            unsigned field_ae : 5;
            unsigned inlining : 2;                      // how the source asks for it
        };
    };
};
#pragma pack(pop)
enum { INLINE_NEVER = 2 };           // tagSYMBOL::inlining
enum { INLINE_ASKED = 0x60, INLINE_ALWAYS_BIT = 0x20, NOT_PROBED = 0x100, NO_CODE = 0x800 };           // in tagSYMBOL::flags
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;                           // 0xc
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;                                  // 0x4
    char field_8[4];
    tagCALLGRAPHEDGE *callees;                          // 0xc
    char field_10[0xaf];
    unsigned order;                                     // 0xbf  its place in the order the profile gives
    unsigned paths;                                     // 0xc3  how many ways lead here
    unsigned field_c7;                                  // 0xc7
    char field_cb[0x10];
    unsigned liveInstructions;                          // 0xdb
    unsigned field_df;                                  // 0xdf
    char field_e3[0x19];
    union {
        unsigned flags;                                 // 0xfc
        struct {
            unsigned short field_fc;
            unsigned char field_fe;
        };
    };
};
#pragma pack(pop)
enum { NODE_INTERNAL_COPY = 0x1000 };                   // in tagCALLGRAPHNODE::flags

enum { PROFILE_INSTRUMENT = 1, PROFILE_OPTIMIZE = 2 };  // PogoMasterFlag

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> g_103fa200;                    // the root of the call graph
extern __declspec(thread) tagMOD *tls_850;              // the module at work
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_1073c;                // this thread's copy of PogoMasterFlag

char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
int PogoAlwaysInline(tagSYMBOL *);
void PogoCgPrePassNoLTCG(tagSYMBOL *);
void PogoCgDontProbe(tagSYMBOL *);
void PogoCgCreateThunk(tagSYMBOL *);
tagSYMBOL *PogoCgDuplicateInternalSymbol(tagSYMBOL *);
void PogoCgReadPGDCallgraphInfo();
void PogoCgEnumCallGraphPaths();
void PogoCgDetermineAttributes();
void PogoSetPogoInstMemoryReservationMode(int);
void CgRemoveCallees(tagCALLGRAPHNODE *);
void CgIdentifyRecursion();
void CgBottomUpOrder(int);
class MTDependencyGraph {
public:
    void MarkForInstantiation(tagSYMBOL *);
};

// Reserves more memory for the counters when a few functions have most of the paths.
// @ 0x10208630 exact
void PogoCgEstimateRunTimeConstraints()
{
    int uneven = 0;
    if (!Ltcg)
        return;
    unsigned most = 0;
    __int64 functions = 0;
    __int64 paths = 0;
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        if (node->symbol->flags & NO_CODE)
            continue;
        unsigned here = node->paths;
        if (here > most)
            most = here;
        paths += here;
        functions++;
    }
    if (paths) {
        __int64 share = most * 100 / paths;
        bool few = functions < 1000;
        if (few && share > (OptRef ? 95 : 89))
            uneven = 1;
    }
    PogoSetPogoInstMemoryReservationMode(uneven);
}

static __forceinline int Imported(tagSYMBOL *symbol)
{
    unsigned imported = symbol->isImported;
    __assume(imported <= 1);
    return imported != 0;
}

// @ 0x102086e0 forced conv ?MarkForInstantiation@MTDependencyGraph@@QAEXPAUtagSYMBOL@@@Z dead=0; frame align pad; order 0 10 < 3
void PogoCgExamineCallGraph()
{
    tls_dd08 = 1;
    tls_1073c = PogoMasterFlag;
    for (tagSYMBOL *symbol = Eentry_list; symbol; symbol = symbol->next) {
        if (!Ltcg)
            PogoCgPrePassNoLTCG(symbol);
        if (symbol->inlining == INLINE_NEVER && !(symbol->flags & NOT_PROBED)) {
            tagCALLGRAPHNODE *node = symbol->node;
            if (node->callees && PogoAlwaysInline(node->callees->callee->symbol)) {
                PogoPrint(0x86, "INF:\t%s (redirector) is always inline by transitivity\n", und_name_aux(symbol, 0, 1));
                unsigned flags = symbol->flags & ~INLINE_ASKED;
                __assume(flags != INLINE_ASKED);
                symbol->flags = flags | INLINE_ALWAYS_BIT;
                PogoCgDontProbe(symbol);
                CgRemoveCallees(node);
            }
        }
    }
    if (!Ltcg) {
        CgIdentifyRecursion();
        CgBottomUpOrder(PogoMasterFlag == PROFILE_INSTRUMENT || !FPogoAnyVirtualCallees);
    }
    CGnodes = 0;
    tagCALLGRAPHNODE **link = CGnodes.address();
    for (tagSYMBOL *symbol = Eentry_list; symbol; symbol = symbol->next) {
        tagCALLGRAPHNODE *node = symbol->node;
        if (node) {
            *link = node;
            link = &node->next;
        }
    }
    *link = 0;
    if (PogoMasterFlag == PROFILE_OPTIMIZE && (Ltcg || PogoIncrementalAllowed))
        PogoCgReadPGDCallgraphInfo();
    if (PogoIncrementalAllowed && PogoMasterFlag != PROFILE_INSTRUMENT)
        return;
    PogoCgEnumCallGraphPaths();
    if (!PogoMasterFlag)
        return;
    int instrument = PogoMasterFlag == PROFILE_INSTRUMENT;
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        tagSYMBOL *symbol = node->symbol;
        tls_850 = symbol->module;
        if (symbol->flags & NO_CODE)
            continue;
        if (!symbol->field_8e) {
            symbol->flags |= NOT_PROBED;
        } else if (!(symbol->flags & NOT_PROBED)) {
            int kind = Imported(symbol) + 1;
            __assume(kind >= 1);
            if (instrument) {
                node->flags |= NODE_INTERNAL_COPY;
                if (kind == 1) {
                    PogoCgCreateThunk(symbol);
                } else {
                    PogoPrint(0x86, "\t%s (IMPORT) to be instantiated for internal calls\n", und_name_aux(symbol, 0, 1));
                    symbol = PogoCgDuplicateInternalSymbol(symbol);
                    ((MTDependencyGraph *)0)->MarkForInstantiation(symbol);
                    node->field_c7 = -1;
                    node->symbol = symbol;
                    symbol->isImported = 0;
                }
            }
        }
    }
    PogoPrint(0x86, "\n%u call graph paths after duplication\n\n", g_103fa200.value->paths);
    PogoCgDetermineAttributes();
}
