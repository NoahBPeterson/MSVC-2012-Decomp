// build: ltcg
// Synchronising diagnostic output with a mutex.
#include "access.h"

extern "C" {
__declspec(dllimport) void __stdcall ReleaseMutex(void *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
}

// Global mutex handle, or null when diagnostics are not serialised.
extern AccessControlled<void *, ValidateNoWorkerWrite> g_103f9890;
extern "C" __declspec(dllimport) void *__stdcall CreateMutexW(void *, int, const unsigned short *);
extern "C" __declspec(dllimport) unsigned __int64 __cdecl _wcstoui64(const unsigned short *, unsigned short **, int);

// @ 0x100f99f0 forced 0,2,3,1
void __cdecl SetDiagnosticMutex(unsigned short *handle)
{
    if (handle) {
        unsigned short *end = 0;
        g_103f9890.value = (void *)(unsigned)_wcstoui64(handle, &end, 16);
    } else {
        g_103f9890.value = CreateMutexW(0, 0, 0);
    }
}

// @ 0x101ed760 exact
void __cdecl FinishSyncDiagnostic(void)
{
    void *h = g_103f9890.value;
    if (h)
        ReleaseMutex(h);
}

// @ 0x101ed840 exact
void __cdecl StartSyncDiagnostic(void)
{
    void *h = g_103f9890.value;
    if (h)
        WaitForSingleObject(h, 0xffffffff);
}
