// build: ltcg
// @ 0x10134d00 forced 0,4,6,7,5/1,2,3; frame align pad; ftail L7 off
// std::vector<TypeSystem::Vftable *, UTCPoolAllocator<34, TypeSystem::Vftable *> >::push_back(T *const &)
// from typeSysBuild.obj. The std pieces are declared by hand so the calls keep the
// original's ICF-folded names: vector<unsigned long, UTCPoolAllocator<4, ...> >::_Inside,
// this vector's _Reserve (count-1 clone), and allocator<unsigned int>::construct.
#include "pool.h"

namespace TypeSystem { struct Vftable; }
using TypeSystem::Vftable;

namespace std {

template<class _Ty, class _Alloc> class vector {
protected:
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
    template<class _Ty2, class _Alloc2> friend class vector;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    void push_back(const _Ty &);
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

}

typedef std::vector<Vftable *, UTCPoolAllocator<34, Vftable *> > Vftables;
typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > UlongVec;

__declspec(noinline) void Vftables::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    Vftable **p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}

__declspec(noinline) void std::allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

void Vftables::push_back(Vftable *const &_Val)
{
    if (((const UlongVec *)this)->_Inside((const unsigned long *)&_Val)) {
        unsigned _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast, (const unsigned int &)_Myfirst[_Idx]);
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        ((std::allocator<unsigned int> *)&_Alval)->construct((unsigned int *)_Mylast, (const unsigned int &)_Val);
    }
    ++_Mylast;
}
