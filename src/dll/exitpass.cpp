// build: ltcg
// Compiler DLL pass-exit handling.
#include "context.h"

extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long, unsigned long, unsigned long, void *);
extern "C" __declspec(dllimport) void *__stdcall SetEvent(void *);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void *, ValidateNoWorkerWrite> g_103e7080;

// Stand-in for ExitCleanup (0x100fad00): cdecl taking int, which LTCG passes in ecx.
void ExitCleanupHelper(int);
__declspec(noinline) void __cdecl ExitCleanup(int code)
{
    ExitCleanupHelper(code);
}

// @ 0x101c0b70 exact
extern "C" void __fastcall ExitPass(unsigned long code)
{
    CContext *state = &tlsContext;
    if (!state || state->tls_6ec == 0) {
        ExitCleanup(code);
        SetEvent(g_103e7080.value);
    }
    RaiseException(0xe06d5032, 1, 1, &code);
}
