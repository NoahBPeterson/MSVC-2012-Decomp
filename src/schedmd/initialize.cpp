// Initialise functional units and select the architecture's scheduling callbacks.
#include "context.h"
struct tagFUNC;
struct tagMOD { char pad[0x398]; unsigned flags_398; };

struct FuncUnit { short first, second, busy, pad; int avail; };
struct tagDAGNODE;
struct tagOPSCHEDINFO;
typedef short (__fastcall *PickUnit)(tagDAGNODE *, tagDAGNODE **, int);

extern const short g_1001080c[], g_1000657c[], g_10009fc4[];
extern char g_10006194[], g_10021cac[];

struct Pair16 { short first, second; };
extern const Pair16 g_10016310[];
extern const tagOPSCHEDINFO OpSchedInfoK8[], OpSchedInfoAtom[];
short SchmdGetK8FuncUnit(tagDAGNODE *, tagDAGNODE **, int);
short SchAtomGetFuncUnit(tagDAGNODE *, tagDAGNODE **, int);

// @ 0x10191ec0 forced 0,2,4,5,6,7,8,10,11/1,3,9
void SchmdInitialize(tagFUNC *)
{
    ((volatile short &)tlsContext.tls_11c48) = 0;
    if (tlsContext.module->flags_398 & 0x40)
        ((volatile short &)tlsContext.tls_11c48) = 1;
    tlsContext.issueWidth = g_1001080c[((volatile short &)tlsContext.tls_11c48)];
    tlsContext.tls_11c3e = g_1000657c[((volatile short &)tlsContext.tls_11c48)];
    tlsContext.unitCount = g_10009fc4[((volatile short &)tlsContext.tls_11c48)];
    tlsContext.tls_11c42 = 0;
    ((void *&)tlsContext.tls_1140c) = tlsContext.beforeRegalloc ? &g_10021cac[((volatile short &)tlsContext.tls_11c48) * 0x12] : &g_10006194[((volatile short &)tlsContext.tls_11c48) * 0x12];
    for (int i = 0; i < tlsContext.unitCount; ++i) {
        ((FuncUnit *)tlsContext.functionalUnits)[i].first = g_10016310[((volatile short &)tlsContext.tls_11c48) * 5 + i].first;
        ((FuncUnit *)tlsContext.functionalUnits)[i].second = g_10016310[((volatile short &)tlsContext.tls_11c48) * 5 + i].second;
        ((FuncUnit *)tlsContext.functionalUnits)[i].busy = 0;
        ((FuncUnit *)tlsContext.functionalUnits)[i].avail = 0;
    }
    tlsContext.separateIndex = 0;
    if (tlsContext.module->flags_398 & 0x40) {
        tlsContext.opInfo = OpSchedInfoAtom;
        ((PickUnit &)tlsContext.getFuncUnit) = SchAtomGetFuncUnit;
    } else {
        tlsContext.opInfo = OpSchedInfoK8;
        ((PickUnit &)tlsContext.getFuncUnit) = SchmdGetK8FuncUnit;
    }
}
