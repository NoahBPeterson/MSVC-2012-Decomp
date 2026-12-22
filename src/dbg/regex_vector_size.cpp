// std::vector size and capacity accessors used by the regex match results in dbg.obj.
#include "pool.h"

namespace std {

template<class T> class sub_match {
public:
    const T *_first;
    const T *_last;
    bool _matched;
    char _pad[3];
};

template<class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    unsigned int size() const;
    unsigned int capacity() const;
    unsigned int _Unused_capacity() const;
};

// @ 0x1018c680 exact
template<class T, class Alloc>
unsigned int vector<T, Alloc>::size() const
{
    return (unsigned int)(_Mylast - _Myfirst);
}

// @ 0x1018ca30 exact
template<class T, class Alloc>
unsigned int vector<T, Alloc>::capacity() const
{
    return (unsigned int)(_Myend - _Myfirst);
}

// @ 0x1018ca80 exact
template<class T, class Alloc>
unsigned int vector<T, Alloc>::_Unused_capacity() const
{
    return (unsigned int)(_Myend - _Mylast);
}

template class vector<sub_match<const char *>, UTCPoolAllocator<8, sub_match<const char *> > >;

}
