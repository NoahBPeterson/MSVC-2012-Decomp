// Console detection.
struct _iobuf { char filler[0x20]; };
int __fastcall IsConsoleInternal(_iobuf *);
extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func(void);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f3894;              // set once stdout has been checked
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f389c;              // the cached result

// Lets the result be seen before the flag: the original's memory barrier, an exchange of eax with a local. No C gives it,
// and the project allows this one line of inline assembly in this function (AGENTS.md, Rules).
static __forceinline void FullBarrier()
{
    long barrier;
    __asm { xchg barrier, eax }
}

// Whether stdout is a console; the answer is computed once and cached.
// @ 0x101e7c30 exact
int __fastcall IsStdoutConsole()
{
    if (!g_103f3894.value) {
        g_103f389c.value = IsConsoleInternal(__iob_func() + 1);
        FullBarrier();
        g_103f3894.value = 1;
    }
    return g_103f389c.value;
}
