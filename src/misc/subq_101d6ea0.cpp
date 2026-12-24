// build: ltcg
// @ 0x101d6ea0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::assign(
//     const _Myt&, size_type, size_type) from misc.obj.
#include "pool.h"
#include <string>

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > PoolString;

// _Xran is a call of its own in the original, and the original does not treat it as a
// no-return call (the call stays in line). Going through a plain pointer keeps c2 from
// proving it never returns; at run time it throws.
extern void (__cdecl *g_xran_throw)(const char *);
template <> __declspec(noinline) void PoolString::_Xran() const
{
    g_xran_throw("invalid string position");
}

template <>
PoolString& PoolString::assign(const PoolString& _Right, size_type _Roff, size_type _Count)
{
    if (_Right.size() < _Roff)
        _Xran();
    size_type _Num = _Right.size() - _Roff;
    if (_Count < _Num)
        _Num = _Count;    // trim _Num to _Count
    if (this == &_Right)
        erase(_Roff + _Num), erase(size_type(0), _Roff);
    else if (_Grow(_Num))
        {   // make room and assign new stuff
        std::char_traits<char>::copy(_Myptr(), _Right._Myptr() + _Roff, _Num);
        _Eos(_Num);
        }
    return (*this);
}

// the address of the specialization keeps it in the object
PoolString& (PoolString::*subq_101d6ea0_assign_fn)(const PoolString&,
    PoolString::size_type, PoolString::size_type) = &PoolString::assign;
