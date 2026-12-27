// build: ltcg /Ob1 /GS /Zc:wchar_t-
// The end of a compilation: clean up and free what the main pass holds.
#include <excpt.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
extern volatile long AbortInProgress;
struct _EXCEPTION_POINTERS;
int ExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
__declspec(noreturn) void assert(const unsigned short *, int);
void CoffCleanupTmpFile();
void CoffDeleteSections();

// Stand-in for ExitCleanup (0x100fad00): cdecl taking int, which LTCG passes in ecx.
void ExitCleanupHelper(int);
__declspec(noinline) void __cdecl ExitCleanup(int code) { ExitCleanupHelper(code); }
void FreeContext();
void destroy_locks();

// @ 0x100f9a50 forced 0,1,3,7,2/4,5,6
void MainFinal()
{
    if (AbortInProgress)
        return;
    __try {
        if (P2IsCOM.value) {
            CoffCleanupTmpFile();
            CoffDeleteSections();
        }
    } __except (ExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0x299);
    }
    ExitCleanup(0);
    FreeContext();
    destroy_locks();
}

// ExitPass (0x101c0b70, src/dll/exitpass.cpp) passes a code it was given, so the link cannot fold MainFinal's zero.
extern "C" void ExitPass(unsigned long code)
{
    ExitCleanup(code);
}
