// Invoking a compiler pass with its arguments as bytes: they are widened and handed to the pass's own main.
// build: /GS /Zc:wchar_t-
#include <excpt.h>
#include <string.h>
#pragma intrinsic(strlen)

struct _EXCEPTION_RECORD {
    unsigned long code, flags;
    _EXCEPTION_RECORD *next;
    void *address;
    unsigned long parameterCount;
    unsigned long parameters[15];
};
struct _EXCEPTION_POINTERS {
    _EXCEPTION_RECORD *record;
    void *context;
};
extern "C" __declspec(dllimport) unsigned __stdcall GetACP();
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int, unsigned short *, int);
void *__cdecl operator new[](unsigned);
// operator delete comes from the runtime library through the import table: its slot is called directly.
extern void (__cdecl *const g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

int DoStartupInits();
int context_main(int, unsigned short **);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x101c0d20 forced prio _wideArgs$1 last; reg t173 edx
extern "C" int __stdcall InvokeCompilerPass(int argc, char **argv, int)
{
    int result = DoStartupInits();
    if (result)
        return result;
    _EXCEPTION_POINTERS *info;
    unsigned short **wideArgs;
    int converted;                              // nobody looks at it
    __try {
        wideArgs = new unsigned short *[argc + 1];
        unsigned codePage = GetACP();
        for (int i = 0; i < argc; ++i) {
            int size = strlen(argv[i]) + 1;     // with the terminator
            wideArgs[i] = new unsigned short[size];
            wideArgs[i][size - 1] = 0;
            converted = MultiByteToWideChar(codePage, 0, argv[i], -1, wideArgs[i], size - 1) > 0;
        }
        wideArgs[argc] = 0;
        result = context_main(argc, wideArgs);
        for (int j = 0; j < argc; ++j)
            delete wideArgs[j];
        delete wideArgs;
    } __except (info = (_EXCEPTION_POINTERS *)GetExceptionInformation(),
                GetExceptionCode() == 0xe06d5032 ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {   // ExitPass
        if (info->record->parameterCount == 1)
            result = info->record->parameters[0];
        else
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dll.cpp", 0x146);
    }
    return result;
}
