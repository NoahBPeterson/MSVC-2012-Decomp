// std::deque<unsigned int>::_Growmap from imeta.obj.
// build: ltcg
// operator delete through its import slot (imp_??3@YAXPAX@Z): the compiler predeclares it, so it cannot be redeclared
// dllimport, and a link with the name itself calls the thunk.
extern void (__cdecl *g_103fc9b0)(void *);
#include <deque>

namespace std {
// The original keeps these calls.
template <> __declspec(noinline)
unsigned **_Fill_n(unsigned **_Dest, unsigned _Count, unsigned *const &_Val)
{
    for (; 0 < _Count; --_Count, ++_Dest)
        *_Dest = _Val;
    return _Dest;
}
template <> __declspec(noinline)
unsigned **_Allocate(unsigned _Count, unsigned **)
{
    void *_Ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / sizeof (unsigned *) < _Count) || (_Ptr = ::operator new(_Count * sizeof (unsigned *))) == 0)
        _Xbad_alloc();
    return (unsigned **)_Ptr;
}
template <> __declspec(noinline)
unsigned **_Uninit_copy(unsigned **_First, unsigned **_Last, unsigned **_Dest,
    _Wrap_alloc<allocator<unsigned *> > &, _Scalar_ptr_iterator_tag)
{
    size_t _Count = (size_t)(_Last - _First);
    return (unsigned **)memmove(_Dest, _First, _Count * sizeof (*_First)) + _Count;
}
template <> __declspec(noinline) void deque<unsigned>::_Xlen() const
{
    _Xlength_error("deque<T> too long");
}
}

typedef std::deque<unsigned> UintDeque;
// @ 0x101f1e60 exact
typedef std::_Scalar_ptr_iterator_tag Tag;

// The body of <deque>, spelled so that each value is computed where the original computes it: the
// copy stands inside the fill's arguments (the original pushes the fill's arguments first), the
// pointers it takes are locals of their own, and the size test comes before the test of the growth.
// The __assume lines keep the compiler from folding those locals back into their one use.
template<> void UintDeque::_Growmap(size_type _Count)
{   // grow map by at least _Count pointers, _Mapsize a power of 2
    typedef _Alpty::pointer _Blockptr;
    _Alpty _Almap(this->_Getal());
    Tag tag;
    size_type _Newsize = 0 < this->_Mapsize ? this->_Mapsize : 1;
    for (;;)
        {   // scale _Newsize to 2^N >= _Mapsize + _Count
        size_type _Added = _Newsize - this->_Mapsize;
        __assume(_Added <= _Newsize);
        if (_Count <= _Added && _DEQUEMAPSIZ <= _Newsize)
            break;
        if (max_size() / _DEQUESIZ - _Newsize < _Newsize)
            _Xlen();    // result too long
        _Newsize *= 2;
        }
    _Count = _Newsize - this->_Mapsize;

    size_type _Myboff = this->_Myoff / _DEQUESIZ;
    _Mapptr _Newmap = _Almap.allocate(this->_Mapsize + _Count);
    _Mapptr _Myptr = _Newmap + _Myboff;

    _Myptr = std::_Uninitialized_copy(this->_Map + _Myboff, this->_Map + this->_Mapsize,
        _Myptr, _Almap);     // copy initial to end
    _Mapptr _Old = this->_Map;
    if (_Myboff <= _Count)
        {   // increment greater than offset of initial block
        _Mapptr _End = _Old + _Myboff;
        __assume(_End != 0);
        std::_Uninit_def_fill_n(
            std::_Uninit_copy(_Old, _End, _Myptr, _Almap, tag),
            _Count - _Myboff, _Almap, (_Mapptr)0, tag);   // copy rest of old, clear suffix of new
        std::_Uninitialized_default_fill_n(_Newmap, _Myboff, _Almap);   // clear prefix of new
        }
    else
        {   // increment not greater than offset of initial block
        std::_Uninitialized_copy(_Old, _Old + _Count,
            _Myptr, _Almap);     // copy more old
        _Mapptr _Last = this->_Map + _Myboff;
        _Mapptr _First = this->_Map + _Count;
        __assume(_First != 0);
        std::_Uninit_def_fill_n(
            std::_Uninit_copy(_First, _Last, _Newmap, _Almap, tag),
            _Count, _Almap, (_Mapptr)0, tag);     // copy rest of old, clear rest to initial block
        }

    std::_Destroy_range(this->_Map + _Myboff, this->_Map + this->_Mapsize, _Almap);
    if (this->_Map != _Mapptr())
        g_103fc9b0(this->_Map);  // free storage for old

    this->_Map = _Newmap;   // point at new
    this->_Mapsize += _Count;
}
template class std::deque<unsigned int, std::allocator<unsigned int> >;
