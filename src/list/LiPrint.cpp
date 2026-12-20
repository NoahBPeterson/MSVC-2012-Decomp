// Formatted listing output: to the in-memory buffer when deferred, else to the listing file.
// build: /GS
#include <stdarg.h>

struct ThreadState {
    char field_0[0x6e4];
    int field_6e4;
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) void *tls_850;
extern unsigned char DeferSymbolEmission;

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, size_t, size_t, const char *, va_list);
extern "C" __declspec(dllimport) int __cdecl vfprintf(void *, const char *, va_list);
extern "C" __declspec(dllimport) void __cdecl free(void *);
void *__fastcall p2malloc(unsigned);
int __fastcall PrintToBuffer(char *);
void *__fastcall sub_101ce7e0(void *);

// @ 0x101cee10 open 82% frame: the original has two more unused 4-byte stack slots (frame 0x210, cookie at ebp-8); also its lea ebx,[stackBuf] is placed after the arg pushes
int LiPrint(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int result;
    char stackBuf[0x208];
    char *buf = stackBuf;
    ThreadState *t = &tls_8;
    if (t && t->field_6e4 && DeferSymbolEmission) {
        char *heap = 0;
        unsigned size = 0x200;
        while (_vsnprintf_s(buf, size, -1, fmt, args) == -1) {
            size += size;
            free(heap);
            heap = (char *)p2malloc(size);
            buf = heap;
        }
        result = PrintToBuffer(buf);
        free(heap);
    } else {
        result = vfprintf(sub_101ce7e0(tls_850), fmt, args);
    }
    return result;
}
