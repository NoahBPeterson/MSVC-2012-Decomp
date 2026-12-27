// DPC invocation helpers.
#include "context.h"
struct tagFUNC;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(int);
void __fastcall WriteHLSLByteCode(tagFUNC *);
void __fastcall UseDwordAddressingMode(tagFUNC *);
void __fastcall EmitHLSL(tagFUNC *);
void __fastcall PublishFrame(void *);

class TlsState {
public:
    char pad[0xdcbc];
    int field_dcbc;
    char pad2[0xdcf4 - 0xdcbc - 4];
    int field_dcf4;
    char pad3[0x11598 - 0xdcf4 - 4];
    int field_11598;
};

void __fastcall startproc(void *);
void __fastcall ModStartFunction(void *);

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
