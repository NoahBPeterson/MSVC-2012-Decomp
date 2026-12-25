// @ 0x101bf740 exact
// Library tree member from debug.obj.
// build: ltcg /Zc:wchar_t- /D_HAS_EXCEPTIONS=0
#include <map>
#include <sstream>
#include <ostream>
#include "pool.h"

struct _iobuf;

// Written by the stand-in store in operator++ below.
extern const void *lastAdvanced;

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

// A step to the previous node, or from the end to the last one. With a body here the link knows that the caller's
// locals stay as they are over the call.
template<> __declspec(noinline) StreamUncheckedIt &StreamUncheckedIt::operator--()
{
    if (StreamTree::_Isnil(_Ptr)) {
        _Ptr = StreamTree::_Right(_Ptr);
        return *this;
    }
    if (!StreamTree::_Isnil(StreamTree::_Left(_Ptr))) {
        _Ptr = StreamTree::_Max(StreamTree::_Left(_Ptr));
        return *this;
    }
    StreamNode *node = _Ptr;
    StreamNode *parent = StreamTree::_Parent(node);
    while (!StreamTree::_Isnil(parent) && node == StreamTree::_Left(parent)) {
        node = parent;
        parent = StreamTree::_Parent(node);
    }
    _Ptr = StreamTree::_Isnil(parent) ? node : parent;
    return *this;
}

// A step to the next node, and one store: the caller keeps the store of the default-constructed _Next only when the
// link sees that _Next's address gets out; what let it out in the original is not known.
template<> __declspec(noinline) StreamUncheckedIt &StreamUncheckedIt::operator++()
{
    lastAdvanced = this;    // stand-in: lets the address out
    if (StreamTree::_Isnil(_Ptr))
        return *this;
    if (!StreamTree::_Isnil(StreamTree::_Right(_Ptr))) {
        _Ptr = StreamTree::_Min(StreamTree::_Right(_Ptr));
        return *this;
    }
    StreamNode *node = _Ptr;
    StreamNode *parent = StreamTree::_Parent(node);
    while (!StreamTree::_Isnil(parent) && node == StreamTree::_Right(parent)) {
        node = parent;
        parent = StreamTree::_Parent(node);
    }
    _Ptr = parent;
    return *this;
}

// Out of line as in the original (0x101bff60). _Insert_hint calls it in its catch part, which is dead code without
// exceptions; inlined there, it still leaves a mark on _Insert_hint that makes c2 save esi in the prologue, where the
// original saves it after the empty-tree test.
template<> __declspec(noinline) void StreamTree::_Destroy_if_not_nil(StreamNode *node)
{
    this->_Getal().destroy(&this->_Myval(node));
    this->_Getal().deallocate(node, 1);
}

// The instantiation the original keeps as its own function.
template StreamIt StreamTree::_Insert_hint<std::pair<_iobuf *const, WStream> &, StreamNode *>(
    StreamConstIt, std::pair<_iobuf *const, WStream> &, StreamNode *);

}
