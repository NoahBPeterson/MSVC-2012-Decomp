// Adds this run's counts of functions to the ones in the ratio file and writes them back.
struct _iobuf { char field_0[0x20]; };
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **, const wchar_t *, const wchar_t *);
extern "C" __declspec(dllimport) int __cdecl fscanf_s(_iobuf *, const char *, ...);
extern "C" __declspec(dllimport) int __cdecl fprintf(_iobuf *, const char *, ...);
extern "C" __declspec(dllimport) void __cdecl rewind(_iobuf *);
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf *);
extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func();
extern "C" __declspec(dllimport) __int64 __stdcall InterlockedCompareExchange64(volatile __int64 *, __int64, __int64);
extern wchar_t *g_103e7868;
extern volatile __int64 g_103e8020;
extern volatile __int64 g_103e8028;
extern const wchar_t g_100288f4[];
extern const wchar_t g_10028918[];
extern const char g_100288fc[];
extern const char g_1002891c[];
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
    if (g_103e7868) {
        if (!_wfopen_s(&file, g_103e7868, g_100288f4)) {
            __int64 native = 0;
            __int64 total = 0;
            fscanf_s(file, g_100288fc, &total, &native);
            Add(&g_103e8020, total);
            Add(&g_103e8028, native);
            rewind(file);
        } else if (_wfopen_s(&file, g_103e7868, g_10028918)) {
            fprintf(&__iob_func()[2], g_1002891c);
            return;
        }
        fprintf(file, g_100288fc, Get(g_103e8020), Get(g_103e8028));
        fclose(file);
    }
}
