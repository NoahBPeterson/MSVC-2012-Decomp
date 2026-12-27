// Aborting the current compiler pass.
extern "C" __declspec(dllimport) void *__stdcall CreateEventW(void *, int, int, const wchar_t *);
extern "C" __declspec(dllimport) unsigned long __stdcall QueueUserAPC(void (__stdcall *)(unsigned long), void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" long __cdecl _InterlockedOr(volatile long *, long);
#pragma intrinsic(_InterlockedOr)

extern "C" void __fastcall WriteMessage(const char *);
__declspec(noreturn) void HardTerminate();
extern "C" void __stdcall AbortCompileAPC(unsigned long);
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void *, ValidateNoWorkerWrite> MainThread;
extern volatile long AbortInProgress;
extern AccessControlled<void *, ValidateNoWorkerWrite> g_103e7080;    // the event that says that the main thread has stopped

enum { TimedOut = 0x102 };

// @ 0x101c0c00 forced 0,1,2,3,4,5,6,7,8,9,10
// Asks the main thread to stop, and waits for it: 0.4 seconds, then ten times 0.2 seconds with a dot for each.
extern "C" void __stdcall AbortCompilerPass(unsigned long)
{
    if (_InterlockedOr(&AbortInProgress, 1))
        return;
    g_103e7080.value = CreateEventW(0, 1, 0, 0);
    if (!g_103e7080.value)
        HardTerminate();
    if (!QueueUserAPC(AbortCompileAPC, MainThread.value, 0))
        HardTerminate();
    unsigned long result = WaitForSingleObject(g_103e7080.value, 400);
    if (result == TimedOut) {
        WriteMessage("Compiler terminating.  Please wait.");
        for (int i = 0; i < 10; ++i) {
            if (result != TimedOut)
                break;
            result = WaitForSingleObject(g_103e7080.value, 200);
            WriteMessage(".");
        }
        WriteMessage(" Abort complete.\n");
    }
    if (result)
        HardTerminate();
}
