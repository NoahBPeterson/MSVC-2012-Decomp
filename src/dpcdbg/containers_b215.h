// The library containers of dpcdbg.obj, declared by hand. The original's link had a profile in which none of these
// functions ever ran: it still expanded the small members in place, and called the rest. A guessed profile (`counts`)
// expands only what is __forceinline, so what the original expands is that here, and what it calls has no body, or is
// __declspec(noinline) where the caller depends on what the callee leaves alone.
#pragma once

template <int Pool, class T> class UTCPoolAllocator;
template <int Pool, class T> T *__fastcall Allocate();
char *getmem(unsigned pool, unsigned size);

namespace std {

template <class T> struct less {
    __forceinline bool operator()(const T &a, const T &b) const { return a < b; }
};
template <class T> class allocator;
struct _Iterator_base0 {};

template <class T> struct remove_reference { typedef T type; };
template <class T> struct remove_reference<T &> { typedef T type; };
template <class T> __forceinline T &&forward(typename remove_reference<T>::type &arg) { return (T &&)arg; }

template <class A, class B> struct pair {
    A first;
    B second;
    template <class C, class D> __forceinline pair(C &&a, D &&b, void ** = 0) : first(forward<C>(a)), second(forward<D>(b)) {}
    template <class C, class D> __forceinline pair(pair<C, D> &&other, void ** = 0)
        : first(forward<C>(other.first)), second(forward<D>(other.second)) {}
};

template <class A, class B> __forceinline
pair<typename remove_reference<A>::type, typename remove_reference<B>::type> make_pair(A &&a, B &&b)
{
    return pair<typename remove_reference<A>::type, typename remove_reference<B>::type>(forward<A>(a), forward<B>(b));
}

// trees
template <class Vt> struct _Tree_simple_types { typedef Vt value_type; };

template <class Types> class _Tree_val {
public:
    typedef typename Types::value_type value_type;
    struct _Node {
        _Node *_Left, *_Parent, *_Right;
        char _Color, _Isnil;
        value_type _Myval;                          // +0x10
    };
    _Node *_Myhead;
    unsigned _Mysize;
};

template <class Mytree, class Base> class _Tree_unchecked_const_iterator : public Base {
public:
    typedef typename Mytree::_Node *_Nodeptr;
    __forceinline _Tree_unchecked_const_iterator(_Nodeptr node) : _Ptr(node) {}
    __forceinline const typename Mytree::value_type &operator*() const { return _Ptr->_Myval; }
    __forceinline const typename Mytree::value_type *operator->() const { return &_Ptr->_Myval; }
    __declspec(noinline) _Tree_unchecked_const_iterator &operator++()
    {
        if (_Ptr->_Isnil)
            return *this;
        if (!_Ptr->_Right->_Isnil) {
            _Nodeptr node = _Ptr->_Right;
            while (!node->_Left->_Isnil)
                node = node->_Left;
            _Ptr = node;
        } else {
            _Nodeptr node;
            while (!(node = _Ptr->_Parent)->_Isnil && _Ptr == node->_Right)
                _Ptr = node;
            _Ptr = node;
        }
        return *this;
    }
    _Nodeptr _Ptr;
};

template <class Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<Mytree, _Iterator_base0> {
public:
    typedef typename Mytree::_Node *_Nodeptr;
    __forceinline _Tree_const_iterator(_Nodeptr node) : _Tree_unchecked_const_iterator<Mytree, _Iterator_base0>(node) {}
    __forceinline _Tree_const_iterator &operator++()
    {
        _Tree_unchecked_const_iterator<Mytree, _Iterator_base0>::operator++();
        return *this;
    }
    __declspec(noinline) bool operator==(const _Tree_const_iterator &other) const { return this->_Ptr == other._Ptr; }
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &other) const { return this->_Ptr != other._Ptr; }
};

template <class Mytree> class _Tree_iterator : public _Tree_const_iterator<Mytree> {
public:
    typedef typename Mytree::_Node *_Nodeptr;
    __forceinline _Tree_iterator(_Nodeptr node) : _Tree_const_iterator<Mytree>(node) {}
    __forceinline _Tree_iterator &operator++()
    {
        _Tree_const_iterator<Mytree>::operator++();
        return *this;
    }
    __forceinline typename Mytree::value_type &operator*() const { return this->_Ptr->_Myval; }
    __forceinline typename Mytree::value_type *operator->() const { return &this->_Ptr->_Myval; }
};

template <class K, class T, class Pr, class Alloc, bool Multi> class _Tmap_traits {
public:
    typedef K key_type;
    typedef Pr key_compare;
    typedef pair<const K, T> value_type;
    static __forceinline const K &key(const value_type &value) { return value.first; }
};

template <class K, class Pr, class Alloc, bool Multi> class _Tset_traits {
public:
    typedef K key_type;
    typedef Pr key_compare;
    typedef K value_type;
    static __forceinline const K &key(const value_type &value) { return value; }
};

template <class Traits> class _Tree : public _Tree_val<_Tree_simple_types<typename Traits::value_type> > {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef _Tree_val<_Tree_simple_types<value_type> > _Myval_t;
    typedef _Tree_iterator<_Myval_t> iterator;
    typedef _Tree_const_iterator<_Myval_t> const_iterator;
    __forceinline iterator begin() { return iterator(this->_Myhead->_Left); }
    __forceinline iterator end() { return iterator(this->_Myhead); }
    // these have bodies: the callers rely on the key staying as it is, and on nobody keeping its address
    __declspec(noinline) iterator find(const key_type &key)
    {
        typename Traits::key_compare less;
        typename _Myval_t::_Node *where = this->_Myhead;
        for (typename _Myval_t::_Node *node = where->_Parent; !node->_Isnil; ) {
            if (less(Traits::key(node->_Myval), key)) {
                node = node->_Right;
            } else {
                where = node;
                node = node->_Left;
            }
        }
        if (where == this->_Myhead || less(key, Traits::key(where->_Myval)))
            return iterator(this->_Myhead);
        return iterator(where);
    }
    __declspec(noinline) pair<iterator, iterator> equal_range(const key_type &key)
    {
        typename Traits::key_compare less;
        typename _Myval_t::_Node *low = this->_Myhead, *high = this->_Myhead;
        for (typename _Myval_t::_Node *node = low->_Parent; !node->_Isnil; ) {
            if (less(Traits::key(node->_Myval), key)) {
                node = node->_Right;
            } else {
                if (high->_Isnil && less(key, Traits::key(node->_Myval)))
                    high = node;
                low = node;
                node = node->_Left;
            }
        }
        for (typename _Myval_t::_Node *node = high->_Isnil ? high->_Parent : high->_Left; !node->_Isnil; ) {
            if (less(key, Traits::key(node->_Myval))) {
                high = node;
                node = node->_Left;
            } else {
                node = node->_Right;
            }
        }
        return pair<iterator, iterator>(iterator(low), iterator(high));
    }
    __declspec(noinline) unsigned erase(const key_type &key)
    {
        pair<iterator, iterator> range = equal_range(key);
        unsigned count = 0;
        for (iterator it = range.first; it != range.second; ++it)
            ++count;
        erase(range.first, range.second);
        return count;
    }
    iterator erase(const_iterator first, const_iterator last);
    void clear();
    template <class V> pair<iterator, bool> insert(V &&value);
};

template <class K, class T, class Pr, class Alloc> class map
    : public _Tree<_Tmap_traits<K, T, Pr, Alloc, false> > {};

template <class K, class T, class Pr, class Alloc> class multimap
    : public _Tree<_Tmap_traits<K, T, Pr, Alloc, true> > {
public:
    template <class V> typename _Tree<_Tmap_traits<K, T, Pr, Alloc, true> >::iterator insert(V &&value);
};

template <class K, class Pr, class Alloc> class set
    : public _Tree<_Tset_traits<K, Pr, Alloc, false> > {
public:
    typedef typename _Tree<_Tset_traits<K, Pr, Alloc, false> >::const_iterator iterator;
    __forceinline iterator begin() { return iterator(this->_Myhead->_Left); }
    __forceinline iterator end() { return iterator(this->_Myhead); }
    pair<iterator, bool> insert(K &&value);
    template <class It> void insert(It first, It last);
};

// vectors
template <class T> struct _Simple_types { typedef T value_type; };

template <class Types> class _Vector_val {
public:
    typedef typename Types::value_type value_type;
    value_type *_Myfirst;
    value_type *_Mylast;
    value_type *_Myend;
};

template <class Myvec> class _Vector_const_iterator {
public:
    __forceinline _Vector_const_iterator(typename Myvec::value_type *p) : _Ptr(p) {}
    __declspec(noinline) bool operator==(const _Vector_const_iterator &other) const { return _Ptr == other._Ptr; }
    __declspec(noinline) bool operator!=(const _Vector_const_iterator &other) const { return _Ptr != other._Ptr; }
    typename Myvec::value_type *_Ptr;
};

template <class Myvec> class _Vector_iterator : public _Vector_const_iterator<Myvec> {
public:
    __forceinline _Vector_iterator(typename Myvec::value_type *p) : _Vector_const_iterator<Myvec>(p) {}
    __forceinline typename Myvec::value_type &operator*() const { return *this->_Ptr; }
    __forceinline _Vector_iterator &operator++() { ++this->_Ptr; return *this; }
};

template <class T, class Alloc> class vector : public _Vector_val<_Simple_types<T> > {
public:
    typedef _Vector_iterator<_Vector_val<_Simple_types<T> > > iterator;
    __forceinline vector() { this->_Myfirst = 0; this->_Mylast = 0; this->_Myend = 0; }
    __forceinline ~vector() { _Tidy(); }
    __forceinline iterator begin() { return iterator(this->_Myfirst); }
    __forceinline iterator end() { return iterator(this->_Mylast); }
    __forceinline unsigned size() const { return this->_Mylast - this->_Myfirst; }
    __forceinline bool empty() const { return this->_Myfirst == this->_Mylast; }
    __forceinline T &operator[](unsigned i) { return this->_Myfirst[i]; }
    __forceinline const T &operator[](unsigned i) const { return this->_Myfirst[i]; }
    void push_back(const T &value);
    void push_back(T &&value);
protected:
    void _Tidy();
};

} // namespace std
