// build: ltcg /O2
// @ 0x10134ad0 forced 0,4,6,7,5/1,2,3; frame align pad; codemotion L12 off
// std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, OriginalTR> >::push_back(const OriginalTR &)
// from typeSysBuild.obj. The std pieces are declared by hand so the calls keep the original's
// ICF-folded names: vector<unsigned long, UTCPoolAllocator<4, ...> >::_Inside, this vector's
// _Reserve, and the allocator's construct, which stays out of line and does not read `this`.
#include <new>
#include <utility>

namespace TypeSystem { struct OriginalTR { int field_0; int field_4; }; }

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> __declspec(noinline) void construct(pointer const p, U &&value) const
    { new ((void *)p) T(std::forward<U>(value)); }
    __declspec(noinline) void construct(pointer const p, const T &value) const
    { new ((void *)p) T(value); }
    void destroy(pointer p) const { p->~T(); }
};

template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {

template<class _Ty, class _Alloc> class vector : public _Alloc {
    template<class, class> friend class vector;
protected:
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(const _Ty &);
};

}

typedef std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > TRVec;

void TRVec::push_back(const TypeSystem::OriginalTR &_Val)
{
    if (((const std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *)this)->_Inside((const unsigned long *)&_Val))
    {   // push back an element
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        this->construct(_Mylast, _Myfirst[_Idx]);
    }
    else
    {   // push back a non-element
        if (_Mylast == _Myend)
            _Reserve(1);
        this->construct(_Mylast, _Val);
    }
    ++_Mylast;
}

template<class _Ty, class _Alloc>
__declspec(noinline) void std::vector<_Ty, _Alloc>::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    _Ty *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}
