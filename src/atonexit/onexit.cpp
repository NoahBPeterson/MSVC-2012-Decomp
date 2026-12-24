// build: /GS
// The DLL's own table of functions to call when it is unloaded. The pointers to both ends are kept encoded.

typedef int (__cdecl *ExitFunction)();
typedef void (__cdecl *PlainFunction)();

extern "C" {
extern ExitFunction *__onexitbegin;
extern ExitFunction *__onexitend;

__declspec(dllimport) void *__cdecl _calloc_crt(unsigned count, unsigned size);
__declspec(dllimport) void *__stdcall EncodePointer(void *p);
__declspec(dllimport) void *__stdcall DecodePointer(void *p);
ExitFunction __cdecl __dllonexit(ExitFunction f, ExitFunction **begin, ExitFunction **end);
void __cdecl _lock(int number);
void __cdecl _unlock(int number);
extern ExitFunction (__cdecl *_imp___onexit)(ExitFunction f);

// @ 0x101b5474 exact
int __cdecl __atonexitinit()
{
    if (__onexitbegin != 0)
        return 0;
    ExitFunction *table = (ExitFunction *)_calloc_crt(32, sizeof(ExitFunction));
    __onexitend = __onexitbegin = (ExitFunction *)EncodePointer(table);
    if (table == 0)
        return 24;
    *table = 0;
    return 0;
}

// @ 0x101b54b0 exact
ExitFunction __cdecl _onexit(ExitFunction f)
{
    ExitFunction *begin = (ExitFunction *)DecodePointer(__onexitbegin);
    if (begin == (ExitFunction *)-1)
        return _imp___onexit(f);        // no table here: the runtime DLL's

    ExitFunction *end;
    ExitFunction result;
    _lock(8);
    __try {
        begin = (ExitFunction *)DecodePointer(__onexitbegin);
        end = (ExitFunction *)DecodePointer(__onexitend);
        result = __dllonexit((ExitFunction)EncodePointer(f), &begin, &end);
        __onexitbegin = (ExitFunction *)EncodePointer(begin);
        __onexitend = (ExitFunction *)EncodePointer(end);
    } __finally {
        _unlock(8);
    }
    return result;
}

// @ 0x101b5555 exact
int __cdecl atexit(PlainFunction f)
{
    return _onexit((ExitFunction)f) == 0 ? -1 : 0;
}
}
