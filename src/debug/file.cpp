// build: /Zc:wchar_t-
// Debug output to a file, with a guard for output before modules are loaded.
#include <intrin.h>

struct _iobuf;
struct tagMOD;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> g_103e707c;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern __declspec(thread) int tls_850;          // flag for printing the warning

int __cdecl LiPrintW(unsigned short const *, ...);
int __fastcall OutputToFile(_iobuf *, unsigned short const *);

// @ 0x101bfd00 forced shrinkwrap off
int __fastcall DbOutputToFile(_iobuf *file, unsigned short const *s)
{
    if (g_103e707c.value && (ModListHead.value || tls_850))
        return LiPrintW((unsigned short const *)L"%s", s);
    return OutputToFile(file, s);
}
