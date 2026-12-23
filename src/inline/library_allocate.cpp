// std::_Allocate<_Container_proxy> from inline.obj.
#pragma warning(disable: 4483)
extern void *(__cdecl *g_103fc9c8)(unsigned);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl __identifier("?_Xbad_alloc@std@@YAXXZ")();

namespace std {

struct _Container_proxy {
    void *_Mycont;
    void **_Myfirstiter;
};

template<class _Ty>
_Ty *__fastcall _Allocate(unsigned int, _Ty *);

// @ 0x101c9a40 exact
template<>
_Container_proxy *__fastcall _Allocate<_Container_proxy>(unsigned int, _Container_proxy *)
{
    _Container_proxy *_Ptr = (_Container_proxy *)g_103fc9c8(sizeof(_Container_proxy));
    if (_Ptr == 0)
        __identifier("?_Xbad_alloc@std@@YAXXZ")();
    return _Ptr;
}

}
