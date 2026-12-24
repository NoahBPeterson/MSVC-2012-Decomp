// A unique-key lifetime map. Iterator comparisons and movement use the names of
// the instantiations retained by the link, as in the range erase beside it.
#include "pool.h"
#include <utility>

struct RefLifetimeInfo;

class LISTER_BUFFER;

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

    _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;

    void *_Ptr;
    };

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

    _Nodeptr _Myhead;
    size_type _Mysize;
    };

template<class _Mytree, class _Base = _Iterator_base0> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }

    _Myiter &operator++();
    _Myiter &operator--();
    };

typedef _Tree_unchecked_const_iterator<_Tree_val<_Tree_simple_types<LISTER_BUFFER *> > > _FoldedIter;
typedef _Tree_unchecked_const_iterator<_Tree_val<_Tree_simple_types<unsigned long> > > _FoldedPrev;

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
        { ++(*(_FoldedIter *)this); return (*this); }

    _Myiter &operator--()
        { --(*(_FoldedPrev *)this); return (*this); }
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

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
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
    typedef typename _Traits::key_compare key_compare;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::iterator iterator;
    typedef typename _Mybase::const_iterator const_iterator;

    iterator begin()
        { return (iterator(this->_Myhead->_Left, this)); }

    iterator end()
        { return (iterator(this->_Myhead, this)); }

protected:
    template<class V, class Node>
    iterator _Insert_at(bool left, _Nodeptr parent, V &&value, Node node);

    template<class V, class Node>
    pair<iterator, bool> _Insert_nohint(bool left, V &&value, Node node);

// @ 0x1004ead0 open 93% regalloc: different lifetime of the zero and hint key, with the predecessor and successor checks unsplit and dead insertion arguments still passed
    template<class V, class Node>
    iterator _Insert_hint(const_iterator where, V &&value, Node node)
    {
        const_iterator other;
        key_compare less;
        if (!this->_Mysize)
            return _Insert_at(true, this->_Myhead, value, node);

        _Nodeptr head = this->_Myhead;
        if (where == const_iterator(head->_Left, this)) {
            if (less(value.first, where._Mynode()->_Myval.first))
                return _Insert_at(true, where._Mynode(), value, node);
        } else if (where == const_iterator(head, this)) {
            if (less(head->_Right->_Myval.first, value.first))
                return _Insert_at(false, head->_Right, value, node);
        } else if (less(value.first, where._Mynode()->_Myval.first) &&
                   less((--(other = where))._Mynode()->_Myval.first, value.first)) {
            if (other._Mynode()->_Right->_Isnil)
                return _Insert_at(false, other._Mynode(), value, node);
            return _Insert_at(true, where._Mynode(), value, node);
        } else if (less(where._Mynode()->_Myval.first, value.first) &&
                   (++(other = where) == end() || less(value.first, other._Mynode()->_Myval.first))) {
            if (where._Mynode()->_Right->_Isnil)
                return _Insert_at(false, where._Mynode(), value, node);
            return _Insert_at(true, other._Mynode(), value, node);
        }
        return _Insert_nohint(false, value, node).first;
    }
};

} // namespace std

template<>
__declspec(noinline) bool std::less<int>::operator()(int const &left, int const &right) const
{
    return left < right;
}

typedef std::_Tree<std::_Tmap_traits<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> >, false> > RefLifetimeTree;

template RefLifetimeTree::iterator RefLifetimeTree::_Insert_hint(
    RefLifetimeTree::const_iterator, RefLifetimeTree::value_type &, RefLifetimeTree::_Nodeptr);
