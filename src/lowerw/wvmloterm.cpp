// Termination of a lowering pass.
#include "fleet/lowerw_s007.h"
#include "context.h"

enum tagMEMPOOL { MEMPOOL_NINE = 9 };

void __fastcall LoClearWarnBVs();
void __fastcall freemem(tagMEMPOOL);
void __fastcall FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);

struct tagBLOCK { char field_0[0x1c]; Tuple *tuples; };
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; tagFLOWGRAPH *graph; char field_c[0xd8]; unsigned flags; };

// @ 0x101ae2e0 forced reg t174 edx; reg t172 ecx
void __fastcall WvmLoTerm(tagFUNC *func)
{
    LoClearWarnBVs();
    freemem(MEMPOOL_NINE);
    unsigned flags = func->flags;
    Tuple *list = func->graph->first->tuples;
    FgBuildNullFlowGraph(func, tlsContext.tls_12434, tlsContext.insertPlace, flags & 0x80000 ? 0 : 3);
    tlsContext.tls_12434 = 0;
    tlsContext.insertPlace = 0;
    tlsContext.tls_12428 = 1;
    Tuple::FreeList(list);
    tlsContext.tls_12428 = 0;
}
