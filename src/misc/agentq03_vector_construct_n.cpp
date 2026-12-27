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
    T *_Ufill(T *, unsigned, const T *);        // does not read `this`: the original leaves it out of the call
};

// @ 0x1014ebc0 forced frame align pad; conv ?_Ufill@?$vector@EV?$UTCPoolAllocator@$07E@@@std@@IAEPAEPAEIPBE@Z dead=0
template<class T, class Alloc>
void vector<T, Alloc>::_Construct_n(unsigned count, const T *pval)
{
    if (_Buy(count))
        _Mylast = _Ufill(_Myfirst, count, pval);
}

template class vector<unsigned char, UTCPoolAllocator<8, unsigned char> >;

}
