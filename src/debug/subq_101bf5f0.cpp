// @ 0x101bf5f0 exact
// build: ltcg /EHs-c-
// std::_Alloc_construct::_Fn for the debug stream map from debug.obj. The std classes are
// declared here by hand so that the pair constructor stays an out-of-line call, as in the original.
#include <new>

struct _iobuf;

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

template<class _Elem> struct char_traits;

template<class _Elem, class _Traits, class _Alloc> class basic_stringstream {
public:
    basic_stringstream() {}
    basic_stringstream(const basic_stringstream &) {}
};

template<class _Value, class _Void> struct _Tree_node;

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
    template<class _Other1, class _Other2>
    __declspec(noinline) __declspec(nothrow) pair(pair<_Other1, _Other2> &&, void ** = 0);
};

template<class _Ty1, class _Ty2>
template<class _Other1, class _Other2>
__declspec(noinline) pair<_Ty1, _Ty2>::pair(pair<_Other1, _Other2> &&_Right, void **)
    : first(_Right.first), second(_Right.second)
{
}

struct _Alloc_construct {
    template<class _Ty, class _Objty, class _Uty>
    static void _Fn(_Wrap_int, _Ty &, _Objty *, _Uty &&);
};

template<class _Ty, class _Objty, class _Uty>
void _Alloc_construct::_Fn(_Wrap_int, _Ty &, _Objty *_Ptr, _Uty &&_Val)
{
    ::new ((void *)_Ptr) _Objty(static_cast<_Uty &&>(_Val));
}

}

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

typedef UTCPoolAllocator<48, std::_Tree_node<std::pair<_iobuf * const, Stream>, void *> > StreamNodeAlloc;

template void std::_Alloc_construct::_Fn<StreamNodeAlloc,
    std::pair<_iobuf * const, Stream>,
    std::pair<_iobuf *, Stream> >(std::_Wrap_int,
    StreamNodeAlloc &, std::pair<_iobuf * const, Stream> *,
    std::pair<_iobuf *, Stream> &&);
