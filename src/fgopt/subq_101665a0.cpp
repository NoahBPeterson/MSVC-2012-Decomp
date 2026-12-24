// build: ltcg
// @ 0x101665a0 forced 0,4,5,6,7/1,2,3; frame align pad; ftail L7#1 off
// std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >::push_back(Tuple *const &) from fgopt.obj.
// The std pieces are declared by hand so the calls keep the original's ICF-folded names:
// vector<Tuple *>::_Inside, vector<Tuple *>::_Reserve, allocator<unsigned int>::construct.
#include "tuple.h"
#include "pool.h"

namespace std {

template<class _Ty, class _Alloc> class vector {
protected:
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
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

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;

__declspec(noinline) void std::allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

void DtorVec::push_back(Tuple *const &_Val)
{
    if (_Inside(&_Val)) {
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
