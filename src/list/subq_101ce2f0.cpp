// std::map<tagMOD *, ListerSet>::operator[](tagMOD *const &) from list.obj.
// build: /EHs-c-
// The library classes are declared here with the members this function uses. The original calls the comparator, the
// iterators' operator==, the allocator's constructor, pair's constructor, insert and _Tidy, and expands the rest, so the
// rest is __forceinline: c2 does not expand ordinary inline members in a function whose profile says that it never ran.
struct tagMOD;
template<int Pool, class T> class UTCPoolAllocator {
public:
    __forceinline UTCPoolAllocator() {}
};

class LISTER_BUFFER {
public:
    struct ListBufferSorter {
        bool operator()(LISTER_BUFFER *, LISTER_BUFFER *) const;
    };
};

namespace std {
template<class T> struct less {
    __declspec(noinline) bool operator()(const T &left, const T &right) const { return left < right; }
};
template<class T> struct _Tree_simple_types;
template<class Types> class _Tree_val;
template<class T, class A> struct _Tree_base_types;
template<class K, class Less, class A, bool Multi> class _Tset_traits;
template<class K, class V, class Less, class A, bool Multi> class _Tmap_traits;

template<class T, class Link> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    char _Color, _Isnil;
    T _Myval;
};

template<bool Any, class Types> class _Tree_alloc;
template<class T, class A> class _Tree_alloc<false, _Tree_base_types<T, A> > {
public:
    _Tree_alloc(const A &);
    _Tree_node<T, void *> *_Myhead;
    unsigned _Mysize;
};

template<class Traits> class _Tree;
template<class K, class Less, class A> class _Tree<_Tset_traits<K, Less, A, false> >
    : public _Tree_alloc<false, _Tree_base_types<K, A> > {
public:
    __forceinline _Tree(const A &al) : _Tree_alloc<false, _Tree_base_types<K, A> >(al) {}
    __forceinline ~_Tree() { _Tidy(); }
protected:
    void _Tidy();
};

template<class K, class Less, class A> class set : public _Tree<_Tset_traits<K, Less, A, false> > {
public:
    __forceinline set() : _Tree<_Tset_traits<K, Less, A, false> >(A()) {}
    __forceinline ~set() {}
};

template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
    template<class U1, class U2> pair(U1 &&, U2 &&, void ** = 0);
    __forceinline ~pair() {}
};

template<class Val> class _Tree_const_iterator;
template<class T> class _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
public:
    _Tree_node<T, void *> *_Ptr;
    __forceinline _Tree_const_iterator(_Tree_node<T, void *> *node) : _Ptr(node) {}
    __declspec(noinline) bool operator==(const _Tree_const_iterator &right) const { return _Ptr == right._Ptr; }
};
template<class Val> class _Tree_iterator;
template<class T> class _Tree_iterator<_Tree_val<_Tree_simple_types<T> > >
    : public _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
public:
    __forceinline _Tree_iterator(_Tree_node<T, void *> *node)
        : _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > >(node) {}
    __forceinline T *operator->() const { return &this->_Ptr->_Myval; }
};

template<class K, class V, class Less, class A> class _Tree<_Tmap_traits<K, V, Less, A, false> > {
public:
    typedef _Tree_val<_Tree_simple_types<pair<K const, V> > > Val;
    typedef _Tree_const_iterator<Val> const_iterator;
    typedef _Tree_iterator<Val> iterator;
    typedef _Tree_node<pair<K const, V>, void *> *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
    __forceinline iterator end() { return iterator(_Myhead); }
    __forceinline iterator lower_bound(const K &key) { return iterator(_Lbound(key)); }
    template<class P> iterator insert(const_iterator, P &&);
protected:
    __forceinline Less _Getcomp() const { return Less(); }
    _Nodeptr _Lbound(const K &);
};

template<class K, class V, class Less, class A> class map : public _Tree<_Tmap_traits<K, V, Less, A, false> > {
public:
    V &operator[](const K &key)
    {
        iterator where = this->lower_bound(key);
        if (where == this->end() || this->_Getcomp()(key, where->first))
            where = this->insert(where, pair<K, V>(key, V()));
        return where->second;
    }
};
}

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;

// @ 0x101ce2f0 forced conv ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@PAVLISTER_BUFFER@@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@Z dead=1; conv ??R?$less@PAUtagMOD@@@std@@QBE_NABQAUtagMOD@@0@Z dead=0; conv ??$?0ABQAUtagMOD@@V?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@?$pair@PAUtagMOD@@V?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@std@@QAE@ABQAUtagMOD@@$$QAV?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@1@PAPAX@Z dead=3; counts entry=0 fill; speed off; frame align pad
template ListerSet &ListerMap::operator[](tagMOD *const &);
