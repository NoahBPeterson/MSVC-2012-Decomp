// Copying the PAS sets of the sources and destinations of a call.
#include "fleet/decls_s032.h"

// The thread's state from offset 8 on. Reached through its address, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char pad_0[0xdcec];
    int field_dcec;                                 // 0xdcf4 of the thread's block
};
extern __declspec(thread) unsigned char tls_0[0xdcf4];

// @ 0x1024f1c0 forced frame align pad
void CgiTransferDestinationPAS(Tuple *to, Tuple *from)
{
    ThreadState *state = (ThreadState *)&tls_0[8];
    __assume(state != 0);
    if (state->field_dcec && !FWvmSafe) {
        for (Tuple *t = from->dst; t != 0; t = t->next) {
            if (t->kind == 0xb)
                Tuple::AppendDst(to, Tuple::Copy(t, (tagMEMPOOL)0));
        }
    }
}

// @ 0x1024f240 forced frame align pad
void CgiTransferSourcePAS(Tuple *to, Tuple *from)
{
    ThreadState *state = (ThreadState *)&tls_0[8];
    __assume(state != 0);
    if (state->field_dcec && !FWvmSafe) {
        for (Tuple *t = from->src; t != 0; t = t->next) {
            if (t->kind == 0xb)
                Tuple::AppendSrc(to, Tuple::Copy(t, (tagMEMPOOL)0));
        }
    }
}
