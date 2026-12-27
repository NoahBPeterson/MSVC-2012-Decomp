// build: ltcg
// Whether a call may be inlined in a function that has a profile.
#include "context.h"
struct tagSYMBOL;
struct tagMOD;
struct tagCALLGRAPHEDGE;
struct tagPGDFUNCRECORD;
struct tagPGDPARTIALINLINEESRECORD;

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x80];
    unsigned stackSize;                                 // 0x80
    char field_84[0xfc - 0x84];
    unsigned flags_fc;                                  // 0xfc
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    tagMOD *module;                                     // 0x8
    char field_c[0x58 - 0xc];
    tagCALLGRAPHNODE *node;                             // 0x58
    unsigned : 13;                                      // 0x5c
    unsigned forceInline : 1;                           //       __forceinline
    unsigned : 18;
    char field_60[0xae - 0x60];
    unsigned : 5;                                       // 0xae
    unsigned flow : 2;                                  //       1: no branches
    unsigned : 1;
    unsigned neverInline : 1;
    unsigned : 23;
};
#pragma pack(pop)
enum { CGN_HAS_PROFILE = 0x2000, CGN_EDITED = 0x4000 };
struct tagCALLGRAPHCALLSITE {
    int field_0[2];
    int path;                                           // 0x8
};
struct tagPOGOCALLSITE {
    int field_0[5];
    int path;                                           // 0x14
};

// What a call tuple carries.
struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;                          // 0x0
    int field_4[3];
    unsigned id;                                        // 0x10: the call's number in its function
    char field_14[0x4a - 0x14];
    unsigned char : 1;                                  // 0x4a
    unsigned char madeDirect : 1;                       //       a virtual call
    unsigned char noCounts : 1;                         //       inlined without counts of its own
    unsigned char : 5;
};
class Tuple {
public:
    char field_0[0x28];
    tagPROBEINFO *probe;                                // 0x28

    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x0
    char field_4[0x70 - 4];
    unsigned stackSize;                                 // 0x70
};
struct PGDFunctionHeader {
    char field_0[0x14];
    unsigned short hasDataSets : 1;                     // 0x14
};

struct InlineData {
    unsigned : 30;
    unsigned inlined : 1;
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
int PogoAlwaysInline(tagSYMBOL *);
tagCALLGRAPHEDGE *PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
tagPGDPARTIALINLINEESRECORD *PogoInlineReadPartialInlinee(tagSYMBOL *, unsigned long);
int PogoLocateDataSet(unsigned long);
tagPGDFUNCRECORD *PogoLocateFunction(tagSYMBOL *, int, tagMOD *);
int PogoQueryLinearFlowInlinee(tagSYMBOL *, tagPROBEINFO *);
enum { LOG_ALL = 0x7f };

// The link looks into these for the registers they leave alone.
__declspec(noinline) int PogoQueryMDSProbes()
{
    return ((PGDFunctionHeader *)tlsContext.tls_10814)->hasDataSets;
}
__declspec(noinline) int PogoQueryInlineDataSet()
{
    return tlsContext.dataSet->inlined;
}
__declspec(noinline) int PogoIsScaledInlinee(tagPROBEINFO *probe, tagSYMBOL *symbol, int)
{
    if (symbol->forceInline && !PogoQueryMDSProbes())
        return 1;
    if (!probe)
        return 0;
    return probe->madeDirect;
}
__declspec(noinline) int PogoShouldNormalInline(tagSYMBOL *symbol, tagPROBEINFO *, int *always)
{
    if (symbol->node && symbol->forceInline) {
        *always = 1;
        return 1;
    }
    return 0;
}

__declspec(noinline) bool SSGetEEAlwaysPartialInline(tagSYMBOL *symbol)
{
    if (!CGnodes.value || tlsContext.tls_dd00 || !symbol->node)
        return false;
    return (symbol->node->flags_fc >> 8) & 1;
}

// @ 0x102015f0 exact
int PogoAllowInline(tagFUNC *func, Tuple *call, int *always, int *partial)
{
    *always = 0;
    tagSYMBOL *inlinee = Tuple::GetCallFeSym(call);
    if (PogoAlwaysInline(inlinee))
        return 1;

    if (!(inlinee->node->flags_fc & CGN_HAS_PROFILE)) {
        if (PogoShouldNormalInline(inlinee, call->probe, always))
            return 1;
        if (PogoLocateFunction(inlinee, 1, inlinee->module) && !(inlinee->node->flags_fc & CGN_EDITED)) {
            inlinee->node->flags_fc |= CGN_EDITED;
            _ReadWriteBarrier();
            if (FPogoDiagnose.value && !NoCodeGenPass.value)
                printf("Former C4953: Inlinee '%s' has been edited since profile data was collected, profile data not used.\n",
                       func->symbol->name);
            PogoPrint(LOG_ALL, "\tERR:\tinline function %s has been edited; Inlinee not inlined\n",
                      und_name_aux(inlinee, 0, 1));
        }
        return 0;
    }

    if (tlsContext.profileMode == 2 && (FPogoNtoskrnl.value || FPogoKmode.value) && !inlinee->forceInline
        && tlsContext.func->stackSize + inlinee->node->stackSize >= 0x1000) {
        PogoLocateFunction(inlinee, 1, inlinee->module);
        return 0;
    }

    tagPROBEINFO *probe = call->probe;
    if (!probe) {
        if (PogoShouldNormalInline(inlinee, probe, always))
            return 1;
        PogoPrint(LOG_ALL, "WRN:\t%s in ", und_name_aux(inlinee, 0, 1));
        PogoPrint(LOG_ALL, "%s not a candidate because the call site wasn't profiled\n", und_name_aux(func->symbol, 0, 1));
        return 0;
    }
    if (inlinee->flow == 1) {
        if (PogoQueryLinearFlowInlinee(func->symbol, probe))
            return 1;
        return *always = inlinee->forceInline;
    }
    if (!PogoLocateFunction(inlinee, 1, inlinee->module)) {
        PogoPrint(LOG_ALL, "ERR:\tinline candidate %s in ", und_name_aux(inlinee, 0, 1));
        const char *caller = und_name_aux(func->symbol, 0, 1);
        PogoPrint(LOG_ALL, "%s (call site %d) was not profiled\n", caller, probe->id);
        return 0;
    }
    if (probe->noCounts && PogoShouldNormalInline(inlinee, probe, always))
        return 1;

    int uncounted = *always = inlinee->forceInline;
    int scaled = PogoIsScaledInlinee(probe, inlinee, uncounted);
    tagCALLGRAPHNODE *caller = func->symbol->node;
    unsigned long path;
    if (!scaled) {
        if (inlinee->neverInline) {
            PogoPrint(LOG_ALL, "WRN:\t%s in ", und_name_aux(inlinee, 0, 1));
            PogoPrint(LOG_ALL, "%s not an inline candidate (EE_POGONEVERINLINE)\n", und_name_aux(func->symbol, 0, 1));
            return 0;
        }
        tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(caller, inlinee);
        tagCALLGRAPHCALLSITE *site;
        if (edge && (site = PogoCgFindCallGraphCallSite(edge, probe->id))) {
            if (site->path == -1) {
                PogoPrint(LOG_ALL, "WRN:\t%s in ", und_name_aux(inlinee, 0, 1));
                PogoPrint(LOG_ALL, "%s is not a Pogo inline candidate (recursion?)\n", und_name_aux(func->symbol, 0, 1));
                uncounted = 1;
                path = 0;
                probe->noCounts = 1;
            } else {
                path = probe->callsite->path + site->path;
            }
        } else {
            PogoPrint(LOG_ALL, "WRN:\t%s in ", und_name_aux(inlinee, 0, 1));
            PogoPrint(LOG_ALL, "%s is not a Pogo inline candidate because the call graph is incomplete (copy prop due to other inlining?)\n",
                      und_name_aux(func->symbol, 0, 1));
            uncounted = 1;
            path = 0;
            probe->noCounts = 1;
        }
    } else {
        path = 0;
    }
    if (uncounted && !PogoShouldNormalInline(inlinee, probe, always)) {
        probe->noCounts = 0;
        return 0;
    }

    if (PogoQueryMDSProbes()) {
        if (!PogoLocateDataSet(path)) {
            if (!*always)
                return 0;
            PogoLocateDataSet(0);
            probe->noCounts = 1;
            return 1;
        }
        *partial = SSGetEEAlwaysPartialInline(inlinee) && PogoInlineReadPartialInlinee(inlinee, path);
        return *always || scaled || PogoQueryInlineDataSet();
    }
    return *always || scaled;
}
