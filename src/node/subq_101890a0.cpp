// build: ltcg
// @ 0x101890a0 forced 0,1,5,7,8,9,6/2,3,4; frame align pad
// std::vector<tagILTREE *, UTCPoolAllocator<28, tagILTREE *> >::push_back from node.obj.
// The std pieces are declared by hand so the calls keep the original's ICF-folded
// names: vector<tagILTREE *, ...>::_Reserve and allocator<unsigned int>::construct.
#include <new>

struct tagILTREE;

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    void construct(pointer const p, const T &value) const
    { if (p) new ((void *)p) T(value); }
};

template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {
public:
    typedef T value_type;
    typedef T *pointer;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {

template<class _Ty, class _Alloc> class vector : public _Alloc {
protected:
    bool _Inside(const _Ty *_Ptr) const
    { return (_Ptr < _Mylast && _Myfirst <= _Ptr); }
    void _Reserve(unsigned);
public:
    template<class _Ty2, class _Alloc2> friend class vector;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(const _Ty &);
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

}

typedef std::vector<tagILTREE *, UTCPoolAllocator<28, tagILTREE *> > TreeVec;

__declspec(noinline) void TreeVec::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    _Ty *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}

__declspec(noinline) void std::allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

void TreeVec::push_back(tagILTREE *const &_Val)
{
    if (_Inside(&_Val)) {
        unsigned _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)this)->construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[_Idx]);
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}

