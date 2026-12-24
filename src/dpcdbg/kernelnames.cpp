// build: /GS /Zc:wchar_t-
// Names for the kernels of parallel_for_each in the debug information.
#include <stddef.h>

struct _GUID {
    unsigned long data1;
    unsigned short data2, data3;
    unsigned char data4[8];
};
struct tagSYMBOL;
struct callStubInfo {
    char field_0[8];
    unsigned line;                                   // of the parallel_for_each
    wchar_t *GetModuleName();
};
struct ShaderModule {
    char field_0[0x64];
    _GUID id;
};
struct ThreadState {
    char field_0[0x11584];
    ShaderModule *module;
};
extern __declspec(thread) ThreadState tls_8;

extern "C" __declspec(dllimport) wchar_t *__stdcall PathFindFileNameW(const wchar_t *);
extern "C" __declspec(dllimport) int __cdecl swprintf_s(wchar_t *, size_t, const wchar_t *, ...);
extern "C" __declspec(dllimport) int __stdcall StringFromGUID2(const _GUID &, wchar_t *, int);
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char *, const char *, size_t);

callStubInfo *sub_102342d0();
char *und_name_aux(tagSYMBOL *symbol, int, int);
__declspec(noreturn) void assert(const wchar_t *file, int line);

enum { NAME_LENGTH = 1024, GUID_LENGTH = 40 };

// @ 0x1023f8f0 exact
// file_line_N, or a fixed name when that is too long.
void sub_1023f8f0(wchar_t *name)
{
    wchar_t *file = PathFindFileNameW(sub_102342d0()->GetModuleName());
    unsigned line = sub_102342d0()->line;
    if (swprintf_s(name, NAME_LENGTH, L"%s_line_%u", file, line) == -1)
        swprintf_s(name, NAME_LENGTH, L"parallel_for_each");
}

// @ 0x1023f940 exact
// The module's GUID with an underscore for each character that an identifier cannot have.
void sub_1023f940(wchar_t *name)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    ShaderModule *module = state->module;
    if (!module)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.h", 0x4e3);
    unsigned length = StringFromGUID2(module->id, name, GUID_LENGTH);
    for (unsigned i = 0; i < length; ++i) {
        if (name[i] == L'{' || name[i] == L'}' || name[i] == L'-')
            name[i] = L'_';
    }
}

// @ 0x10240400 exact
// Whether a symbol belongs to the implementation of the Concurrency library.
bool sub_10240400(tagSYMBOL *symbol)
{
    char *name = und_name_aux(symbol, 0, 1);
    char details[] = "Concurrency::details::";
    char graphicsDetails[] = "Concurrency::graphics::details::";
    if (_strnicmp(name, details, sizeof(details) - 1) == 0
        || _strnicmp(name, graphicsDetails, sizeof(graphicsDetails) - 1) == 0)
        return true;
    return false;
}
