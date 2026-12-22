// std::vector::_Inside used by threadpool.obj.
#include "pool.h"

namespace std {

template<class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
protected:
    bool _Inside(const T *p) const;
};

// @ 0x100f2560 forced 0,1,3,4,2
template<class T, class Alloc>
bool vector<T, Alloc>::_Inside(const T *p) const
{
    return p < _Mylast && _Myfirst <= p;
}

template class vector<unsigned long, UTCPoolAllocator<4, unsigned long> >;

}
