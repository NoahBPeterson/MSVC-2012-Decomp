// Writes the byte code of a compute shader function unless the thread is only collecting, then publishes its frame summary.
#include "fesymbol.h"
#include "bottomup.h"
#include "func.h"
#include "context.h"
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
#pragma pack(pop)
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void WriteHLSLByteCode(tagFUNC *);
// @ 0x101d44c0 exact
void EmitDPCInvocation(tagFUNC *func)
{
    if (!tlsContext.tls_11598) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        WriteHLSLByteCode(func);
        tlsContext.line = 0;
    }
    tagCALLGRAPHNODE *info = func->sym->node;
    if (info)
        info->bottomUp.PublishFrame();
}
