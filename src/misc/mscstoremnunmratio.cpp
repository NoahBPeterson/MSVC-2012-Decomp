// Adds this run's counts of functions to the ones in the ratio file and writes them back.
struct _iobuf { char field_0[0x20]; };
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **, const wchar_t *, const wchar_t *);
extern "C" __declspec(dllimport) int __cdecl fscanf_s(_iobuf *, const char *, ...);
extern "C" __declspec(dllimport) int __cdecl fprintf(_iobuf *, const char *, ...);
extern "C" __declspec(dllimport) void __cdecl rewind(_iobuf *);
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf *);
extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func();
extern "C" __declspec(dllimport) __int64 __stdcall InterlockedCompareExchange64(volatile __int64 *, __int64, __int64);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> MnUnmRatioFileName;
template <class T> class InterlockedCounter {
public:
    volatile T value;
};
extern InterlockedCounter<__int64> totalNumberOfFunc, totalNumberOfMnFunc;
static __forceinline __int64 Get(volatile __int64 &counter) { return counter; }
static __forceinline void Add(volatile __int64 *counter, __int64 amount)
{
    __int64 old;
    do {
        old = *counter;
    } while (InterlockedCompareExchange64(counter, old + amount, old) != old);
}
// @ 0x101af0c0 forced 0,13/1,2,3,4,5,6,7,8,11,12,9,10
void MscStoreMnUnmRatio()
{
    _iobuf *file = 0;
    if (((wchar_t *)MnUnmRatioFileName.value)) {
        if (!_wfopen_s(&file, ((wchar_t *)MnUnmRatioFileName.value), L"r+")) {
            __int64 native = 0;
            __int64 total = 0;
            fscanf_s(file, "total %I64d managed %I64d", &total, &native);
            Add(&totalNumberOfFunc.value, total);
            Add(&totalNumberOfMnFunc.value, native);
            rewind(file);
        } else if (_wfopen_s(&file, ((wchar_t *)MnUnmRatioFileName.value), L"w")) {
            fprintf(&__iob_func()[2], "Cannot open managed-unmanaged ratio file\n");
            return;
        }
        fprintf(file, "total %I64d managed %I64d", Get(totalNumberOfFunc.value), Get(totalNumberOfMnFunc.value));
        fclose(file);
    }
}
