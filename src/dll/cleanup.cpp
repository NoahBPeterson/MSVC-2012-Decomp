// build: ltcg /Zc:wchar_t- /GS
void DestroyThreadPool();
void assert(const unsigned short *, int);
// The 42 wide characters end immediately before another string in the image.
typedef void (__cdecl *ExitFunction)();
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7084;
extern AccessControlled<ExitFunction, ValidateNoWorkerAccess> g_103e7088[128];

// @ 0x100f2360 exact
extern "C" int __stdcall CloseTypeServerPDB()
{
    DestroyThreadPool();
    return 0;
}

// @ 0x101a60e0 forced 0,1,3/2; reg index edx
extern "C" int __cdecl OurAtExit(ExitFunction fn)
{
    if (g_103e7084.value < 128) {
        int index = g_103e7084.value;
        ++g_103e7084.value;
        g_103e7088[index].value = fn;
        return 0;
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dll.cpp", 242);
    __assume(0);
}

// @ 0x100fb520 forced 0,1,2,6,7/3,4,5
int DoAtExitFuncs()
{
    int failed = 0;
    while (g_103e7084.value > 0) {
        __try {
            ExitFunction fn = g_103e7088[--g_103e7084.value].value;
            fn();
        } __except (0) {
            failed = 1;
        }
    }
    return failed;
}
