// build: ltcg
// @ 0x100f2fa0 forced 0,1,3,4,7,8,10,11,12,14,5,6,2,13/9; conv ?_Xlen@?$deque@PAUtagSYMBOL@@V?$UTCPoolAllocator@$0DA@PAUtagSYMBOL@@@@@std@@IBEXXZ dead=0
// std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::_Growmap(unsigned) from workqueue.obj.
// The original's _Growmap is the LTCG clone for the constant 1 that push_back passes.
#include <cstdlib>
#include <deque>

struct tagSYMBOL;

// The pool allocator here gets its memory from p2malloc, not from a pool (the original calls it directly),
// and gives it back with free.
void *p2malloc(unsigned);
template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)p2malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)p2malloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~T(); }
};
template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

typedef std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > SymbolDeque;

// The original keeps this call out of line.
template<> void SymbolDeque::_Xlen() const;

typedef std::_Nonscalar_ptr_iterator_tag Tag;

// The body of <deque>, spelled so that each value is computed where the original computes it: the
// copy stands inside the fill's arguments (the original pushes the fill's arguments first), the
// pointers it takes are locals of their own, and the size test comes before the test of the growth.
// The __assume lines keep the compiler from folding those locals back into their one use.
template<> void SymbolDeque::_Growmap(size_type _Count)
{   // grow map by at least _Count pointers, _Mapsize a power of 2
    typedef _Alpty::pointer _Blockptr;
    _Alpty _Almap(this->_Getal());
    size_type _Newsize = 0 < this->_Mapsize ? this->_Mapsize : 1;
    for (;;)
        {   // scale _Newsize to 2^N >= _Mapsize + _Count
        size_type _Added = _Newsize - this->_Mapsize;
        __assume(_Added <= _Newsize);
        if (_DEQUEMAPSIZ <= _Newsize && _Count <= _Added)
            break;
        if (max_size() / _DEQUESIZ - _Newsize < _Newsize)
            _Xlen();    // result too long
        _Newsize *= 2;
        }
    _Count = _Newsize - this->_Mapsize;

    size_type _Myboff = this->_Myoff / _DEQUESIZ;
    _Mapptr _Newmap = _Almap.allocate(this->_Mapsize + _Count);
    _Mapptr _Myptr = _Newmap + _Myboff;

    _Myptr = std::_Uninitialized_copy(this->_Map + _Myboff, this->_Map + this->_Mapsize,
        _Myptr, _Almap);     // copy initial to end
    _Mapptr _Old = this->_Map;
    if (_Myboff <= _Count)
        {   // increment greater than offset of initial block
        _Mapptr _End = _Old + _Myboff;
        size_type _Rest = _Count - _Myboff;
        __assume(_End != 0);
        std::_Uninit_def_fill_n(
            std::_Uninit_copy(_Old, _End, _Myptr, _Almap, Tag()),
            _Rest, _Almap, (_Mapptr)0, Tag());   // copy rest of old, clear suffix of new
        std::_Uninitialized_default_fill_n(_Newmap, _Myboff, _Almap);   // clear prefix of new
        }
    else
        {   // increment not greater than offset of initial block
        std::_Uninitialized_copy(_Old, _Old + _Count,
            _Myptr, _Almap);     // copy more old
        _Mapptr _Last = this->_Map + _Myboff;
        _Mapptr _First = this->_Map + _Count;
        __assume(_First != 0);
        std::_Uninit_def_fill_n(
            std::_Uninit_copy(_First, _Last, _Newmap, _Almap, Tag()),
            _Count, _Almap, (_Mapptr)0, Tag());     // copy rest of old, clear rest to initial block
        }

    std::_Destroy_range(this->_Map + _Myboff, this->_Map + this->_Mapsize, _Almap);
    if (this->_Map != _Mapptr())
        _Almap.deallocate(this->_Map, this->_Mapsize);  // free storage for old

    this->_Map = _Newmap;   // point at new
    this->_Mapsize += _Count;
}
template void SymbolDeque::push_back(tagSYMBOL *const &);
