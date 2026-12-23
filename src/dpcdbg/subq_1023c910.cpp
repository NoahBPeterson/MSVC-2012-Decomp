// @ 0x1023c910 exact
// build: ltcg /EHs-c-
// std::_Alloc_construct::_Fn for the LocalSymInfo map from dpcdbg.obj. The std classes are declared here
// by hand so that the pair constructor stays an out-of-line call, as in the original.
#include <new>

struct LocalSymInfo {
    unsigned field_0;
    void *ranges[3];
    LocalSymInfo();
    LocalSymInfo(const LocalSymInfo &);
};

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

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

typedef UTCPoolAllocator<8, std::_Tree_node<std::pair<const unsigned char * const, LocalSymInfo>, void *> > LocalSymNodeAlloc;

template void std::_Alloc_construct::_Fn<LocalSymNodeAlloc,
    std::pair<const unsigned char * const, LocalSymInfo>,
    std::pair<const unsigned char *, LocalSymInfo> >(std::_Wrap_int,
    LocalSymNodeAlloc &, std::pair<const unsigned char * const, LocalSymInfo> *,
    std::pair<const unsigned char *, LocalSymInfo> &&);
