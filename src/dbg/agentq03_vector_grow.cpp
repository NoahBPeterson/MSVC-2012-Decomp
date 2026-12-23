// Library vector members from dbg.obj.
#include "pool.h"

namespace std {

template<class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;

    unsigned capacity() const;
    unsigned max_size() const { return (unsigned)-1 / sizeof(T); }
protected:
    unsigned _Grow_to(unsigned) const;
};

// @ 0x1018ca00 forced 0,1,3,4,5,2
template<class T, class Alloc>
unsigned vector<T, Alloc>::_Grow_to(unsigned count) const
{
    unsigned cap = capacity();
    cap = max_size() - cap / 2 >= cap ? cap + cap / 2 : 0;     // try to grow by 50%
    if (cap < count)
        cap = count;
    return cap;
}

template class vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
    UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >;

}
