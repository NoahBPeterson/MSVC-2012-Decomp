// Library vector members from misc.obj.
#include "pool.h"

namespace std {

template<class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;

    void _Construct_n(unsigned, const T *);
protected:
    bool _Buy(unsigned);
};

}

unsigned char *__stdcall sub_1014ebf0(unsigned char *ptr, unsigned count, const unsigned char *val);

namespace std {

// @ 0x1014ebc0 forced frame align pad
template<class T, class Alloc>
void vector<T, Alloc>::_Construct_n(unsigned count, const T *pval)
{
    if (_Buy(count))
        _Mylast = sub_1014ebf0(_Myfirst, count, pval);
}

template class vector<unsigned char, UTCPoolAllocator<8, unsigned char> >;

}
