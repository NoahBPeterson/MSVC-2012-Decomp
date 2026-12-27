// unicode.obj: cached stderr console detection.

struct _iobuf {
    char field_0[0x20];
};

extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func(void);
int __fastcall IsConsoleInternal(_iobuf *file);

              // set once stderr has been checked
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f3890;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f3898;              // the cached result

// Lets the result be seen before the flag: the original's memory barrier, an exchange of eax with a local. No C gives it,
// and the project allows this one line of inline assembly in this function (AGENTS.md, Rules).
static __forceinline void FullBarrier()
{
    long barrier;
    __asm { xchg barrier, eax }
}

// Whether stderr is a console; the answer is computed once and cached.
// @ 0x101944f0 exact
int __fastcall IsStderrConsole()
{
    if (!g_103f3890.value) {
        g_103f3898.value = IsConsoleInternal(__iob_func() + 2);
        FullBarrier();
        g_103f3890.value = 1;
    }
    return g_103f3898.value;
}
