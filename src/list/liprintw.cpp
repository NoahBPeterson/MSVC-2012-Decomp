// build: /GS
// Prints a formatted wide string to the listing, in UTF-8 or the current code page.
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
typedef unsigned short wchar;
struct _iobuf {
    char *next;
    int count;
    char *base;
};
extern "C" {
__declspec(dllimport) int __cdecl strcpy_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl strcat_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl _snprintf_s(char *to, unsigned size, unsigned count, const char *format, ...);
__declspec(dllimport) int __cdecl _vsnwprintf_s(wchar *to, unsigned size, unsigned count, const wchar *format, char *args);
__declspec(dllimport) int __cdecl fprintf(_iobuf *file, const char *format, ...);
__declspec(dllimport) int __cdecl fgetc(_iobuf *file);
__declspec(dllimport) int __cdecl ungetc(int c, _iobuf *file);
__declspec(dllimport) char *__cdecl fgets(char *to, int size, _iobuf *file);
__declspec(dllimport) int __cdecl fseek(_iobuf *file, long offset, int origin);
__declspec(dllimport) long __cdecl ftell(_iobuf *file);
__declspec(dllimport) char *__cdecl strchr(const char *text, int c);
__declspec(dllimport) void __cdecl free(void *memory);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned codepage, unsigned long flags, const wchar *from, int count, char *to, int size, const char *, int *);
unsigned __cdecl strlen(const char *text);
}
#pragma intrinsic(strlen)
struct tagMOD {
    char field_0[0x394];
    unsigned char flags;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
struct THREAD {
    char field_0[0x6e4];
    void *buffer;
    char field_6e8[0x848 - 0x6e8];
    tagMOD *module;
};
extern __declspec(thread) THREAD tls_8;
#include "accessors.h"
CHECKED_READ(module)
_iobuf *sub_101ce7e0(tagMOD *module);
void *p2malloc(unsigned size);
int UncMaxStrLenInCodepage(const wchar *text, int codepage);
int PrintToBuffer(char *text);
static __forceinline tagMOD *Module(THREAD *state)
{
    if (Read_module(&tls_8))
        return state->module;
    return ModListHead.value;
}
static __forceinline bool IsUtf8(tagMOD *module)
{
    return (module->flags & 0x40) != 0;
}
// @ 0x101d0400 exact
int __cdecl LiPrintW(const wchar *format, ...)
{
    wchar local[512];
    wchar *text = local;
    wchar *heap = 0;
    char *args = (char *)(&format + 1);
    int count = _vsnwprintf_s(local, 512, (unsigned)-1, format, args);
    if (count == -1) {
        unsigned size = 512;
        do {
            size *= 2;
            free(heap);
            heap = (wchar *)p2malloc(size * 2);
            text = heap;
            args = (char *)(&format + 1);
            count = _vsnwprintf_s(heap, size, (unsigned)-1, format, args);
        } while (count == -1);
    }
    THREAD *state = &tls_8;
    tagMOD *module = Module(state);
    int codepage = IsUtf8(module) ? 65001 : 0;
    int size = UncMaxStrLenInCodepage(text, codepage);
    char *bytes = (char *)p2malloc(size);
    WideCharToMultiByte(codepage, 0, text, -1, bytes, size, 0, 0);
    if (state && state->buffer && SymbolEmission::DeferSymbolEmission.value)
        count = PrintToBuffer(bytes);
    else
        count = fprintf(sub_101ce7e0(module), "%s", bytes);
    free(bytes);
    free(heap);
    return count;
}
