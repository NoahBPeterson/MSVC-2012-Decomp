// Starting the back end inside the compiler driver's process, possibly more than once.
// build: /GS /Zc:wchar_t-
#include <excpt.h>
#include <string.h>
#include "accesscontrolled.h"

struct HINSTANCE__;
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
extern AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> UIHandle;
extern AccessControlled<int, ValidateNoWorkerWrite> DllFirstTime;
extern AccessControlled<void *, ValidateNoWorkerWrite> pInitDataOnHeap;
extern "C" char BackendDataStart[], BackendDataEnd[], BackendBssStart[], BackendBssEnd[];
typedef void (__cdecl *InitFunc)();
extern "C" InitFunc InitFuncStart[], InitFuncEnd[];

int context_main(int, unsigned short **);
__declspec(noreturn) void assert(const unsigned short *, int);
void *p2malloc(unsigned);

// Puts the data back into the state it had when the DLL was loaded, and runs the constructors again. Nonzero: one failed.
// @ 0x100f8c20 forced 0,1,3,4,5,6,10,11,12,2/7,8,9
int DoStartupInits()
{
    int failed = 0;
    if (!DllFirstTime.value) {
        memcpy(BackendDataStart, pInitDataOnHeap.value, BackendDataEnd - BackendDataStart);
        memset(BackendBssStart, 0, BackendBssEnd - BackendBssStart);
    } else {
        unsigned size = BackendDataEnd - BackendDataStart;
        pInitDataOnHeap.value = p2malloc(size);
        memcpy(pInitDataOnHeap.value, BackendDataStart, size);
    }
    DllFirstTime.value = 0;
    for (InitFunc *init = InitFuncStart; init < InitFuncEnd; ++init) {
        if (*init) {
            __try {
                (*init)();
            } __except (failed = 1, EXCEPTION_CONTINUE_SEARCH) {
                failed = 1;
            }
        }
    }
    return failed;
}

// @ 0x100f8bc0 forced 0,1,6,8,10,7/2,3,4,5,9
extern "C" int __stdcall InvokeCompilerPassW(int argc, unsigned short **argv, int, HINSTANCE__ **messages)
{
    int result = DoStartupInits();
    UIHandle.value = *messages;
    if (result)
        return result;
    _EXCEPTION_POINTERS *info;
    __try {
        result = context_main(argc, argv);
    } __except (info = (_EXCEPTION_POINTERS *)GetExceptionInformation(),
                GetExceptionCode() == 0xe06d5032 ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {   // ExitPass
        if (info->record->parameterCount == 1)
            result = info->record->parameters[0];
        else
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dll.cpp", 0x16c);
    }
    if (!*messages)
        *messages = UIHandle.value;
    return result;
}
