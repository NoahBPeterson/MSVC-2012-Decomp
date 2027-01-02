// Compiler DLL entry point.
// build: /O2

#include "accesscontrolled.h"
struct HINSTANCE__;

extern "C" __declspec(dllimport) unsigned long __stdcall DisableThreadLibraryCalls(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall CloseHandle(void *);
extern AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> P2Handle;
extern AccessControlled<void *, ValidateNoWorkerWrite> MainThread;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> MainThreadId;
extern void *GetCurrentThreadRealHandle();

// @ 0x101c0cc0 exact
extern "C" int __stdcall DllMain(void *h, unsigned long reason, void *reserved)
{
    unsigned long r = reason;
    HINSTANCE__ *hh = (HINSTANCE__ *)h;
    P2Handle.value = hh;
    if (r == 1) {
        DisableThreadLibraryCalls(hh);
        MainThread.value = GetCurrentThreadRealHandle();
        MainThreadId.value = GetCurrentThreadId();
    } else if (!r) {
        CloseHandle(MainThread.value);
    }
    return 1;
}
