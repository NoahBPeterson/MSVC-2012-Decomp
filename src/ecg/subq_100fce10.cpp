// build: /EHs-c-
// @ 0x100fce10 forced 0,1,2,3,4,7,5,6,8,9; conv ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@PAUtagCALLGRAPHNODE@@PAUtagSYMBOL@@@std@@V?$UTCPoolAllocator@$07U?$pair@PAUtagCALLGRAPHNODE@@PAUtagSYMBOL@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07U?$pair@PAUtagCALLGRAPHNODE@@PAUtagSYMBOL@@@std@@@@@Z dead=1; frame align pad; counts entry=1000 bi@29.0=0:0:0 fill; speed off; reg _node$1 ebx; prio _node$1 first; reg t267 edx
// ecg.obj: ECGUniqueizeVirtualCallees - after the virtual-call fan-out grew, keep one
// entry per (caller, callee-symbol) pair: collect them in a set, then rebuild the
// linked list of the affected callgraph slot from it.
//
// The pieces of <set> the function uses are written out here, with the library's names. The members that the original
// inlines are __forceinline: with a profile forced, c2 leaves the library's own inline members as calls. The members
// that the original calls are only declared, but for operator!=: that it changes nothing decides the caller's registers.
template <int Pool, class T> class UTCPoolAllocator {
public:
    __forceinline UTCPoolAllocator() { }
};

struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class CallGraphNodeSymbolPairLess;

namespace std {

template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
};

struct _Iterator_base0 { };

template <class T> struct _Tree_node {
    _Tree_node *_Left;          // 0x00
    _Tree_node *_Parent;        // 0x04
    _Tree_node *_Right;         // 0x08
    char _Color, _Isnil;        // 0x0c
    T _Myval;                   // 0x10
};

template <class T> struct _Tree_simple_types {
    typedef T value_type;
    typedef _Tree_node<T> *_Nodeptr;
};
template <class T, class Alloc> struct _Tree_base_types {
    typedef _Tree_simple_types<T> _Val_types;
    typedef Alloc _Alloc;
};

template <class Types> class _Tree_val {
public:
    typedef typename Types::_Nodeptr _Nodeptr;
    typedef typename Types::value_type value_type;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template <class Tree, class Base = _Iterator_base0> class _Tree_unchecked_const_iterator {
public:
    typedef typename Tree::_Nodeptr _Nodeptr;
    __forceinline _Tree_unchecked_const_iterator(_Nodeptr node) : _Ptr(node) { }
    _Tree_unchecked_const_iterator &operator++();
    _Nodeptr _Ptr;
};

template <class Tree> class _Tree_const_iterator : public _Tree_unchecked_const_iterator<Tree> {
public:
    typedef _Tree_unchecked_const_iterator<Tree> _Mybase;
    typedef typename Tree::_Nodeptr _Nodeptr;
    __forceinline _Tree_const_iterator(_Nodeptr node) : _Mybase(node) { }
    __forceinline const typename Tree::value_type *operator->() const { return &this->_Ptr->_Myval; }
    __forceinline _Tree_const_iterator &operator++() { ++*(_Mybase *)this; return *this; }
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &right) const { return this->_Ptr != right._Ptr; }
};

template <bool, class Types> class _Tree_alloc : public _Tree_val<typename Types::_Val_types> {
public:
    _Tree_alloc(const typename Types::_Alloc &);
};

template <class Key, class Less, class Alloc, bool Multi> class _Tset_traits {
public:
    typedef Key value_type;
    typedef Alloc allocator_type;
};

template <class Traits> class _Tree
    : public _Tree_alloc<false, _Tree_base_types<typename Traits::value_type, typename Traits::allocator_type> > {
public:
    typedef typename Traits::value_type value_type;
    typedef typename Traits::allocator_type allocator_type;
    typedef _Tree_alloc<false, _Tree_base_types<value_type, allocator_type> > _Mybase;
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<value_type> > > iterator;
    __forceinline _Tree(const allocator_type &alloc) : _Mybase(alloc) { }
    __forceinline ~_Tree() { _Tidy(); }
    __forceinline iterator begin() { return iterator(this->_Myhead->_Left); }
    __forceinline iterator end() { return iterator(this->_Myhead); }
protected:
    void _Tidy();
};

template <class Key, class Less, class Alloc> class set : public _Tree<_Tset_traits<Key, Less, Alloc, false> > {
public:
    typedef _Tree<_Tset_traits<Key, Less, Alloc, false> > _Mybase;
    typedef typename _Mybase::iterator iterator;
    __forceinline set() : _Mybase(Alloc()) { }
    __forceinline ~set() { }
    pair<iterator, bool> insert(Key &&);
};

} // namespace std

char *getmem(unsigned pool, unsigned size);

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;         // 0
    void *field_4;                  // 4
    void *field_8;                  // 8
    char field_c[0xe8];
    unsigned short field_f4;        // 0xf4
    char field_f6[2];
    char *field_f8;                 // 0xf8: array of 0x18-byte slots
    unsigned field_fc;              // 0xfc
};

typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CalleePair;
typedef std::set<CalleePair, CallGraphNodeSymbolPairLess, UTCPoolAllocator<8, CalleePair> > CalleeSet;

void __fastcall ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *node, unsigned short index)
{
    tagCALLGRAPHNODE *list = *(tagCALLGRAPHNODE **)(node->field_f8
        + (index - node->field_f4) * 0x18 + 0x10);
    CalleeSet set;
    while (list != 0) {
        CalleePair entry = { (tagCALLGRAPHNODE *)list->field_4, (tagSYMBOL *)list->field_8 };
        set.insert((CalleePair &&)entry);
        list = list->next;
    }

    CalleeSet::iterator it = set.begin();
    tagCALLGRAPHNODE *head = 0;
    for (; it != set.end(); ++it) {
        tagCALLGRAPHNODE *caller = it->first;
        tagSYMBOL *callee = it->second;
        tagCALLGRAPHNODE *n = (tagCALLGRAPHNODE *)getmem(0x2a, 0xc);
        n->field_4 = caller;
        n->field_8 = callee;
        n->next = head;
        head = n;
        if (caller == 0 && callee == 0)
            node->field_fc |= 0x40;
    }
    *(tagCALLGRAPHNODE **)(node->field_f8 + (index - node->field_f4) * 0x18 + 0x10) = head;
}
