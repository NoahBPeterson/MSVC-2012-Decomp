// build: ltcg
// @ 0x1017c5b0 forced 0,2,3,5,6,4,7,11,12,13,17,18,19,20,21,22,26,28,30,8,9,10,14,15,16,23,24,25~,1,29/27; frame align pad; prio _this$1 last; reg t591 ecx; reg _this$1#1 edi; order 15 7 < 3; conv ?_Xlen@?$deque@PAUtagNODE@@V?$UTCPoolAllocator@$0BM@PAUtagNODE@@@@@std@@IBEXXZ dead=0
// std::deque<tagNODE *, UTCPoolAllocator<28, tagNODE *> >::_Growmap(unsigned int) from node.obj.
// The original's _Growmap is the LTCG clone for the constant 1 that push_back passes.
#include <deque>
#include "pool.h"

struct tagNODE;
typedef std::deque<tagNODE *, UTCPoolAllocator<28, tagNODE *> > NodeDeque;

// The original keeps this call out of line.
template<> void NodeDeque::_Xlen() const;

// The library's _Uninit_copy and _Uninit_def_fill_n once more: the profile had them inlined in the path that ran and
// called in the one that did not. `dest` stands first so that the caller computes it last.
template <class T, class Al>
static __forceinline T *CopyInline(T *dest, T *first, T *last, Al &al)
{
    for (; first != last; ++dest, ++first)
        al.construct(dest, *first);
    return dest;
}
template <class T, class Al>
static __forceinline void ClearInline(T *first, unsigned count, Al &al)
{
    for (; 0 < count; --count, ++first)
        al.construct(first, (T)0);
}

typedef std::_Nonscalar_ptr_iterator_tag Tag;

// The body of <deque>, spelled so that each value is computed where the original computes it: the
// copy stands inside the fill's arguments (the original pushes the fill's arguments first), the
// pointers it takes are locals of their own, and the size test comes before the test of the growth.
// The __assume lines keep the compiler from folding those locals back into their one use.
template<> void NodeDeque::_Growmap(size_type _Count)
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
    _Mapptr _Myptr = CopyInline(_Newmap + _Myboff, this->_Map + _Myboff, this->_Map + this->_Mapsize, _Almap);     // copy initial to end
    if (_Myboff <= _Count)
        {   // increment greater than offset of initial block
        _Myptr = CopyInline(_Myptr, this->_Map, this->_Map + _Myboff, _Almap);     // copy rest of old
        ClearInline(_Myptr, _Count - _Myboff, _Almap);   // clear suffix of new
        ClearInline(_Newmap, _Myboff, _Almap);           // clear prefix of new
        }
    else
        {   // increment not greater than offset of initial block
        std::_Uninitialized_copy(this->_Map, this->_Map + _Count,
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
template void NodeDeque::push_back(tagNODE *const &);
