// std::_Allocate<char> from debug.obj.
#pragma warning(disable: 4483)
extern void *(__cdecl *g_103fc9c8)(unsigned);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl __identifier("?_Xbad_alloc@std@@YAXXZ")();

namespace std {

template<class _Ty>
_Ty *__fastcall _Allocate(unsigned int, _Ty *);

// @ 0x101bf5a0 exact
template<>
char *__fastcall _Allocate<char>(unsigned int _Count, char *)
{
    void *_Ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / sizeof(char) < _Count)
        || (_Ptr = g_103fc9c8(_Count * sizeof(char))) == 0)
        __identifier("?_Xbad_alloc@std@@YAXXZ")();
    return (char *)_Ptr;
}

}
