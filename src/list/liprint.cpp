// build: /GS
// Prints formatted text to the listing, or to the buffer of the current symbol while symbols are put off.
#include <stdarg.h>
#include "context.h"
struct _iobuf;
struct tagMOD;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, unsigned, unsigned, const char *, va_list);
extern "C" __declspec(dllimport) int __cdecl vfprintf(_iobuf *, const char *, va_list);
extern "C" __declspec(dllimport) void __cdecl free(void *);
void *p2malloc(unsigned);
int PrintToBuffer(char *);
_iobuf *sub_101ce7e0(tagMOD *);
// @ 0x101cee10 forced frame align pad
int __cdecl LiPrint(const char *format, ...)
{
    char buffer[0x200];
    int count;
    va_list args;
    CContext *state = &tlsContext;
    if (state && state->tls_6ec && SymbolEmission::DeferSymbolEmission.value) {
        char *heap = 0;
        char *text = buffer;
        int size = 0x200;
        for (;;) {
            va_start(args, format);
            if (_vsnprintf_s(text, size, (unsigned)-1, format, args) != -1)
                break;
            size *= 2;
            free(heap);
            heap = (char *)p2malloc(size);
            text = heap;
        }
        count = PrintToBuffer(text);
        free(heap);
    } else {
        va_start(args, format);
        count = vfprintf(sub_101ce7e0(tlsContext.module), format, args);
    }
    return count;
}
