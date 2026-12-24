// build: ltcg
// @ 0x100fcef0 forced 0,1,2,6/4,3,5
// std::_Tree<std::_Tset_traits<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>,
//     CallGraphNodeSymbolPairLess, UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> >,
//     false> >::erase(first, last) from ecg.obj.
// The original link folded the calls, so the declarations below carry the kept names:
//  - the tree iterators' operator== / operator!= with
//    _String_const_iterator<_String_val<_Simple_types<char>>>'s,
//  - clear with the LISTER_BUFFER set tree's.
#include <utility>
#include "pool.h"

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess;
class LISTER_BUFFER { public: struct ListBufferSorter; };

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
    typedef const _Ty *const_pointer;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;
    typedef typename _Myval::value_type value_type;

    _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (!(*this == _Right));
    }

template<class _Value_type, class _Voidptr> struct _Tree_node {
    _Voidptr _Left;
    _Voidptr _Parent;
    _Voidptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Value_type> struct _Tree_node<_Value_type, void *> {
    typedef _Tree_node<_Value_type, void *> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Ty> struct _Tree_simple_types : public _Simple_types<_Ty> {
    typedef _Tree_node<_Ty, void *> _Node;
    typedef _Node *_Nodeptr;
    };

template<class _Mytree> class _Tree_const_iterator;
template<class _Mytree> class _Tree_iterator;

template<class _Val_types> class _Tree_val {
public:
    typedef _Tree_val<_Val_types> _Myt;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::const_pointer const_pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::const_reference const_reference;
    typedef typename _Val_types::_Nodeptr _Nodeptr;

    typedef _Tree_const_iterator<_Myt> const_iterator;
    typedef _Tree_iterator<_Myt> iterator;

    _Tree_val() : _Myhead(0), _Mysize(0) { }

    _Nodeptr _Myhead;
    size_type _Mysize;
    };

template<class _Mytree, class _Base = _Iterator_base0> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }

    __declspec(noinline) _Myiter &operator++();
    };

template<class _Mytree, class _Base>
__declspec(noinline) _Tree_unchecked_const_iterator<_Mytree, _Base> &
_Tree_unchecked_const_iterator<_Mytree, _Base>::operator++()
    {   // stand-in: the real increment walks the red-black tree
    _Nodeptr _Pnode = _Mynode();
    if (_Pnode->_Right)
        _Pnode = _Pnode->_Right;
    _Mybase::_Ptr = _Pnode;
    return (*this);
    }

template<class _Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree> {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_const_iterator() { }

    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator++()
        { ++(*(_Mybase *)this); return (*this); }
    _Myiter operator++(int)
        { _Myiter _Tmp = *this; ++*this; return (_Tmp); }
    };

template<class _Mytree> class _Tree_iterator
    : public _Tree_const_iterator<_Mytree> {
public:
    typedef _Tree_iterator<_Mytree> _Myiter;
    typedef _Tree_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_iterator() { }

    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }
    };

template<class _Kty, class _Pr, class _Alloc, bool _Mfl> class _Tset_traits {
public:
    typedef _Kty key_type;
    typedef _Kty value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    };

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree<_Traits> _Myt;
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Mybase;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::iterator iterator;
    typedef typename _Mybase::const_iterator const_iterator;

    iterator begin()
        { return (iterator(this->_Myhead->_Left, this)); }

    iterator end()
        { return (iterator(this->_Myhead, this)); }

    __declspec(noinline) void clear()
        {   // stand-in: the real body is a separate function
        this->_Myhead->_Parent = this->_Myhead;
        this->_Myhead->_Left = this->_Myhead;
        this->_Myhead->_Right = this->_Myhead;
        this->_Mysize = 0;
        }

    __declspec(noinline) const_iterator erase(const_iterator _Where)
        {   // stand-in: the real body is a separate function
        _Nodeptr _Pnode = _Where._Mynode();
        if (_Pnode == this->_Myhead)
            return (_Where);
        --this->_Mysize;
        return (const_iterator(_Pnode->_Left, this));
        }

    const_iterator erase(const_iterator _First, const_iterator _Last)
        {   // erase [_First, _Last)
        if (_First == begin() && _Last == end())
            {   // erase all
            ((_Tree<_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                UTCPoolAllocator<8, LISTER_BUFFER *>, false> > *)this)->clear();
            return (begin());
            }
        else
            {   // partial erase, one at a time
            while (_First != _Last)
                erase(_First++);
            return (const_iterator(_First._Mynode(), this));
            }
        }
    };

} // namespace std

typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CallGraphNodeSymbolPair;
typedef std::_Tree<std::_Tset_traits<CallGraphNodeSymbolPair, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, CallGraphNodeSymbolPair>, false> > CallPairSet;

template class std::_Tree<std::_Tset_traits<CallGraphNodeSymbolPair, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, CallGraphNodeSymbolPair>, false> >;
