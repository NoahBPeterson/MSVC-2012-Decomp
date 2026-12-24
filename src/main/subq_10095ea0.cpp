// build: ltcg
// @ 0x10095ea0 forced 0,1,2,3,5,6,7,11,4,8,9,10; frame align on
// std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
//     UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > >::operator[]
// from main.obj. The timing map of the compiler, keyed by symbol. operator[] is written
// out so lower_bound and _Buynode inline while _Buynode0 and _Insert_hint stay calls,
// as in the original.
#define _HAS_EXCEPTIONS 0
#include <map>
#include <utility>
#include <new>

struct tagSYMBOL;
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };

char *getmem(unsigned pool, unsigned size);

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> __declspec(noinline) void construct(pointer const p, U &&value) const
    { new ((void *)p) T(std::forward<U>(value)); }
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
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
};

typedef std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > TimingMap;

template <>
std::pair<_LARGE_INTEGER, _LARGE_INTEGER> &
TimingMap::operator[](tagSYMBOL *const &_Keyval)
{   // find element matching _Keyval or insert with default mapped
    _Nodeptr _Pnode = _Root();
    _Nodeptr _Wherenode = _Myhead;
    while (!_Isnil(_Pnode))
        if (_Getcomp()(_Key(_Pnode), _Keyval))
            _Pnode = _Right(_Pnode);
        else
            {
            _Wherenode = _Pnode;
            _Pnode = _Left(_Pnode);
            }
    iterator _Where(_Wherenode, this);
    if (_Where == end() || _Getcomp()(_Keyval, _Key(_Where._Mynode())))
        {
        tagSYMBOL *const _Key = _Keyval;
        _Nodeptr _Newnode = this->_Buynode0();
        _Color(_Newnode) = _Red;
        _Isnil(_Newnode) = false;
        ::new ((void *)&_Myval(_Newnode)) value_type(_Key, mapped_type());
        iterator _Inserted = _Insert_hint(_Where, _Myval(_Newnode), _Newnode);
        _Where = _Inserted;
        }
    return ((*_Where).second);
}

// odr-use so the specialization is emitted
std::pair<_LARGE_INTEGER, _LARGE_INTEGER> &(TimingMap::*g_operator_index)(tagSYMBOL *const &) =
    &TimingMap::operator[];
