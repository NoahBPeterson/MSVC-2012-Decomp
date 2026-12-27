// build: ltcg
// std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Reserve from fgopt.obj.
// The _Grow_to / _Reallocate / _Xlen calls go to other vector instantiations with
// identical bodies: one COMDAT kept by the original link.

class Tuple;

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {

template <class T> class allocator {};
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char *);

template <class T, class A>
class vector {
public:
    typedef T *pointer;
    typedef unsigned size_type;
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    A _Alval;

    size_type _Unused_capacity() const { return _Myend - _Mylast; }
    size_type _Grow_to(size_type _Count) const;
    void _Reallocate(size_type _Count);
    __declspec(noreturn) void _Xlen() const;
    template <class U, class B> friend class vector;
    void _Reserve(size_type _Count);

public:
    size_type size() const { return _Mylast - _Myfirst; }
    size_type max_size() const { return (size_type)(-1) / sizeof(T); }
};

// @ 0x10166550 exact
template <class T, class A>
void vector<T, A>::_Reserve(size_type _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            reinterpret_cast<vector<char, allocator<char> > *>(this)->_Xlen();
        reinterpret_cast<vector<unsigned long, UTCPoolAllocator<8, unsigned long> > *>(this)->_Reallocate(
            reinterpret_cast<vector<unsigned int, UTCPoolAllocator<8, unsigned int> > *>(this)->_Grow_to(size() + _Count));
    }
}

template <class T, class A>
__declspec(noinline) void vector<T, A>::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

} // namespace std

template void std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Reserve(unsigned);
