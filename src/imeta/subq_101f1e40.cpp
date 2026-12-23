// std::_Deque_alloc<false, std::_Deque_base_types<unsigned int, std::allocator<unsigned int> > >
// from imeta.obj. Hand-declared scaffolding: the original calls the DLL's
// _Container_base12::_Orphan_all through its import.
namespace std {

template<class T> class allocator;

struct _Container_base12 {
    void *_Myproxy;
    __declspec(dllimport) void _Orphan_all();
};

template<class T, class Alloc> struct _Deque_base_types;

template<bool _Al_has_storage, class Types> class _Deque_alloc;

template<>
class _Deque_alloc<false, _Deque_base_types<unsigned int, allocator<unsigned int> > >
    : public _Container_base12 {
public:
    void _Free_proxy();
};

}

// The global operator delete, called through its import. Its own declaration cannot be repeated as dllimport
// (C2375: the compiler has declared it already), so the function is named here by its public name.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

// @ 0x101f1e40 exact
void std::_Deque_alloc<false, std::_Deque_base_types<unsigned int, std::allocator<unsigned int> > >::_Free_proxy()
{
    _Orphan_all();
    __identifier("??3@YAXPAX@Z")(_Myproxy);
    _Myproxy = 0;
}
