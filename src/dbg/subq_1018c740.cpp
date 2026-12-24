// build: ltcg
// @ 0x1018c740 forced 0,4,5,6,7/1,2,3; frame align pad; ftail L9#1 off
// std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> >::push_back(tagMOD *const &)
// from dbg.obj. The std pieces are declared by hand so the calls keep the original's
// ICF-folded names: vector<Tuple *, UTCPoolAllocator<8, ...> >::_Inside and
// allocator<unsigned int>::construct; _Reserve's count is a dead argument (constant-count clone).
#include <new>
#include <utility>
#include <memory>

struct tagMOD;
class Tuple;

template <int Pool, class T> class UTCPoolAllocator;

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

// The original's construct call carries this name; the pool allocators share the body.
template<> __declspec(noinline) void allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{ new ((void *)_Ptr) unsigned int(_Val); }

} // namespace std

template <int Pool, class T> class UTCPoolAllocator : public std::allocator<unsigned int> {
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

void std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> >::push_back(tagMOD *const &_Val)
{
    if (((const vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *)this)->_Inside((Tuple *const *)&_Val))
        {	// push back an element
        unsigned _Idx = (unsigned)(&_Val - _Myfirst);
        if (_Mylast == _Myend)
            _Reserve(1);
        static_cast<allocator<unsigned int> *>(this)->construct((unsigned int *)_Mylast, *(const unsigned int *)&_Myfirst[_Idx]);
        }
    else
        {	// push back a non-element
        if (_Mylast == _Myend)
            _Reserve(1);
        static_cast<allocator<unsigned int> *>(this)->construct((unsigned int *)_Mylast, *(const unsigned int *)&_Val);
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
