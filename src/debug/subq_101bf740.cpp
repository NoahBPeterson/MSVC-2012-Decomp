// @ 0x101bf740 open 95% regalloc: esi is saved in the prologue (original: after the empty-tree test), so the two _Insert_at calls share one tail, and _Next after operator-- is in esi (original: edi); the name is too long for forcing (c2force stops at 1023 characters); tried without gain: bodies for operator-- and operator++, seen or escaping, and comparisons that use edx
// Library tree member from debug.obj.
// build: ltcg /Zc:wchar_t- /D_HAS_EXCEPTIONS=0
#include <map>
#include <sstream>
#include <ostream>
#include "pool.h"

struct _iobuf;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<48, wchar_t> > WStream;

namespace std {

typedef _Tree_val<_Tree_simple_types<std::pair<_iobuf *const, WStream> > > StreamVal;
typedef _Tree_unchecked_const_iterator<StreamVal, _Iterator_base0> StreamUncheckedIt;
typedef _Tree_const_iterator<StreamVal> StreamConstIt;
typedef _Tree_iterator<StreamVal> StreamIt;
typedef _Tree_node<std::pair<_iobuf *const, WStream>, void *> StreamNode;
typedef _Tmap_traits<_iobuf *, WStream, less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, WStream> >, false> StreamTraits;
typedef _Tree<StreamTraits> StreamTree;

// The original calls these out of line; their bodies are in the file so that the
// whole-program build knows they leave the tree alone.
template<> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &_Left, const unsigned int &_Right) const
{
    return _Left < _Right;
}

template<> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

// less<_iobuf *> and the tree iterator's compare were folded with the two above.
template<> __forceinline bool less<_iobuf *>::operator()(_iobuf *const &_Left, _iobuf *const &_Right) const
{
    return ((const less<unsigned int> *)this)->operator()((const unsigned int &)_Left, (const unsigned int &)_Right);
}

template<> __forceinline bool StreamConstIt::operator==(const StreamConstIt &_Right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)_Right);
}

// Declared only: the original passes the iterator's address to it out of line.
template<> StreamUncheckedIt &StreamUncheckedIt::operator--();

template<> __declspec(noinline) StreamUncheckedIt &StreamUncheckedIt::operator++()
{
    if (StreamTree::_Isnil(_Ptr))
        ;
    else if (!StreamTree::_Isnil(StreamTree::_Right(_Ptr)))
        _Ptr = StreamTree::_Min(StreamTree::_Right(_Ptr));
    else
        {
        _Nodeptr _Pnode;
        while (!StreamTree::_Isnil(_Pnode = StreamTree::_Parent(_Ptr))
            && _Ptr == StreamTree::_Right(_Pnode))
            _Ptr = _Pnode;
        _Ptr = _Pnode;
        }
    return *this;
}

// The instantiation the original keeps as its own function.
template StreamIt StreamTree::_Insert_hint<std::pair<_iobuf *const, WStream> &, StreamNode *>(
    StreamConstIt, std::pair<_iobuf *const, WStream> &, StreamNode *);

}

typedef std::map<_iobuf *, WStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, WStream> > > StreamMap;

void use_insert_hint(StreamMap &m, StreamMap::const_iterator where, StreamMap::value_type &v)
{
    m.insert(where, static_cast<StreamMap::value_type &&>(v));
}
