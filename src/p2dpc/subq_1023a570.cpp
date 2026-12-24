// build: ltcg
// @ 0x1023a570 exact
// std::vector<_Loop_vals_t>::_Reallocate from p2dpc.obj (its body is shared with the
// _Tgt_state_t::_Grp_t vector by identical-code folding). The 17.00.61030 headers had
// _Reallocate call _Uninit_move directly, and _Container_base0::_Orphan_all was an import.
#include <new>

extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

namespace std {

// Element of the loop-value vector (loops.h): 8 bytes, trivially copyable.
struct _Loop_vals_t {
    int field_0;
    int field_4;
};

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

struct _Nonscalar_ptr_iterator_tag {};

template <class T>
class allocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    allocator() {}
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
    void construct(pointer _Ptr, T &&_Val) { ::new ((void *)_Ptr) T(_Val); }
};

template <class A>
struct _Wrap_alloc : A {
    _Wrap_alloc() {}
    _Wrap_alloc(const A &_Al) : A(_Al) {}
};

// The bodies are known (LTCG) but kept out of line, as in the original: the calls stay
// and the arguments nobody reads are dropped.
template <class T>
__declspec(noinline) T *_Allocate(unsigned _Count, T *)
{
    return ((T *)::operator new(_Count * sizeof(T)));
}

template <class _InIt, class _FwdIt, class _Alloc, class _Valty>
__declspec(noinline) _FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Valty &&)*_First);
    return (_Dest);
}

template <class T1, class T2>
_Nonscalar_ptr_iterator_tag _Ptr_cat(T1 &, T2 &)
{   // the tag is an uninitialized local, so no store is made for it
    _Nonscalar_ptr_iterator_tag _Cat;
    return (_Cat);
}

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
    size_type size() const { return size_type(this->_Mylast - this->_Myfirst); }
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    _Wrap_alloc<A> _Alval;

    void _Reallocate(size_type _Count);
};

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = _Allocate(_Count, (pointer)0);

    _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, this->_Alval,
        (T *)0, _Ptr_cat(this->_Myfirst, _Ptr));

    size_type _Size = size();
    if (this->_Myfirst != pointer())
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);

    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

template void std::vector<std::_Loop_vals_t, std::allocator<std::_Loop_vals_t> >::_Reallocate(unsigned);
