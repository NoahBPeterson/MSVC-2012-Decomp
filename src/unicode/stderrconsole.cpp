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
// @ 0x101944f0 open 57% other: no C gives the original's barrier, an exchange of eax with a stack slot: a scratch build with the barrier as inline assembly (a local and `xchg` on it, the shape of the x86 MemoryBarrier) is byte-exact, and the rules forbid that. _InterlockedExchange takes the slot's address into ecx first, for globals too, and so do Or, And, ExchangeAdd and Increment on the local (volatile, initialised, in a struct, union or array; helper forced inline, inline, macro or none; result named, unused or cast to void; ltcg, /O2, /Ox, /Ot)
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
