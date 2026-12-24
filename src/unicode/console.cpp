// Console detection.
struct _iobuf { char filler[0x20]; };
int __fastcall IsConsoleInternal(_iobuf *);
extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func(void);

extern int g_103f3894;
extern volatile int g_103f389c;

// @ 0x101e7c30 open 57% other: one byte, and no C gives it: the original's barrier between the result and the flag exchanges eax with a stack slot. A scratch build with the barrier as inline assembly (a local and `xchg` on it, the shape of the x86 MemoryBarrier) and plain globals is byte-exact, so the source is `result = IsConsoleInternal(...); barrier; flag = 1`; the rules forbid inline assembly. The volatile local here stands in for it with a plain store; _InterlockedExchange and its relatives take the slot's address into ecx (stderrconsole.cpp)
int __fastcall IsStdoutConsole()
{
    volatile int r;
    if (!g_103f3894) {
        int t = IsConsoleInternal(__iob_func() + 1);
        g_103f389c = t;
        r = t;
        g_103f3894 = 1;
    }
    return g_103f389c;
}
