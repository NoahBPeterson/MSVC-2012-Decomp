// unicode.obj: cached stderr console detection.

struct _iobuf {
    char field_0[0x20];
};

extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func(void);
int __fastcall IsConsoleInternal(_iobuf *file);

extern "C" long __cdecl _InterlockedExchange(long volatile *, long);
#pragma intrinsic(_InterlockedExchange)

extern int g_103f3890;              // set once stderr has been checked
extern int g_103f3898;              // the cached result

// Lets the result be seen before the flag.
static __forceinline void FullBarrier(long value)
{
    long barrier;
    _InterlockedExchange(&barrier, value);
}

// Whether stderr is a console; the answer is computed once and cached.
// @ 0x101944f0 open 57% other: the full barrier between the result and the flag exchanges with the stack temporary directly in the original; the intrinsic takes its address into ecx first
int IsStderrConsole()
{
    if (!g_103f3890) {
        int console = IsConsoleInternal(&__iob_func()[2]);
        g_103f3898 = console;
        FullBarrier(console);
        g_103f3890 = 1;
    }
    return g_103f3898;
}
