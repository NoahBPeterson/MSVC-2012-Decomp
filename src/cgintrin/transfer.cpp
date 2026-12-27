// Copying the PAS sets of the sources and destinations of a call.
#include "fleet/decls_s032.h"
#include "context.h"

// @ 0x1024f1c0 forced frame align pad
void CgiTransferDestinationPAS(Tuple *to, Tuple *from)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        for (Tuple *t = from->dst; t != 0; t = t->next) {
            if (t->kind == 0xb)
                Tuple::AppendDst(to, Tuple::Copy(t, (tagMEMPOOL)0));
        }
    }
}

// @ 0x1024f240 forced frame align pad
void CgiTransferSourcePAS(Tuple *to, Tuple *from)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        for (Tuple *t = from->src; t != 0; t = t->next) {
            if (t->kind == 0xb)
                Tuple::AppendSrc(to, Tuple::Copy(t, (tagMEMPOOL)0));
        }
    }
}
