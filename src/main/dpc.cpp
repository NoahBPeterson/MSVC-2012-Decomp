// DPC invocation helpers.
#include "context.h"
struct tagFUNC;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(int);
void __fastcall UseDwordAddressingMode(tagFUNC *);
void __fastcall EmitHLSL(tagFUNC *);

// @ 0x101d45a0 exact
void __fastcall ProcessDPCInvocation(tagFUNC *func)
{
    if (tlsContext.tls_11598)
        return;
    if (tlsContext.optimizing) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        UseDwordAddressingMode(func);
        tlsContext.line = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    EmitHLSL(func);
    tlsContext.line = 0;
}
