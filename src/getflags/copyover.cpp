// build: /Zc:wchar_t-
// Copies the argument vector into a buffer of its own and returns the end of the copy.
typedef unsigned short WChar;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<WChar **, ValidateNoWorkerWrite> Argv;
extern AccessControlled<WChar *, ValidateNoWorkerWrite> g_103f98a0[50];                       // room for the arguments and what the flags add
__declspec(noreturn) void assert(const WChar *, int);

// @ 0x101edbc0 exact
WChar **copyover()
{
    WChar **from = Argv.value;
    WChar **to = &g_103f98a0[0].value;
    while ((*to = *from) != 0) {
        ++to;
        ++from;
        if (to - &g_103f98a0[0].value >= 50)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\getflags.c", 0x178);
    }
    Argv.value = &g_103f98a0[0].value;
    return to;
}
