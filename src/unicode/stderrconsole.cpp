// unicode.obj: cached stderr console detection.

struct _iobuf {
    char field_0[0x20];
};

extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func(void);
int __fastcall IsConsoleInternal(_iobuf *file);

extern int g_103f3890;              // set once stderr has been checked
extern int g_103f3898;              // the cached result

// Whether stderr is a console; the answer is computed once and cached.
// @ 0x101944f0 open 57% other: one byte: the build writes the stack temp with mov, the original with xchg (as in
// IsStdoutConsole 0x101e7c30); the interlocked intrinsic gives lea ecx / xchg [ecx], four bytes more
int IsStderrConsole()
{
    volatile int r;
    if (!g_103f3890) {
        int t = IsConsoleInternal(&__iob_func()[2]);
        g_103f3898 = t;
        r = t;
        g_103f3890 = 1;
    }
    return g_103f3898;
}
