// build: ltcg /EHs-c-
// IdScopeManager::RecordExtraFile from dbg.obj: remembers another source file that a function symbol has lines from.
// The library classes are declared here with the members this function uses. The original calls the iterator
// comparisons and expands the rest, so the rest is __forceinline. find and the comparisons need their bodies: c2 then
// knows that they do not keep the address of an iterator, and lets `it` and `i` share a stack slot as the original does.
struct tagMOD;
struct tagSYMBOL;
template<int Pool, class T> class UTCPoolAllocator;

namespace std {
template<class T> class allocator;
template<class T> struct less;
template<class T> struct _Simple_types;
template<class T> struct _Tree_simple_types;
template<class Types> class _Vector_val;
template<class Types> class _Tree_val;

template<class Val> class _Vector_const_iterator;
template<class T> class _Vector_const_iterator<_Vector_val<_Simple_types<T> > > {
public:
    const T *_Ptr;
    __forceinline _Vector_const_iterator(const T *ptr, const void *owner) : _Ptr(ptr) { _Adopt(owner); }
    __forceinline void _Adopt(const void *) {}  // empty without iterator debugging
    __forceinline const T &operator*() const { return *_Ptr; }
    __forceinline _Vector_const_iterator &operator++() { ++_Ptr; return *this; }
    __declspec(noinline) bool operator==(const _Vector_const_iterator &right) const { return _Ptr == right._Ptr; }
    __declspec(noinline) bool operator<(const _Vector_const_iterator &right) const { return _Ptr < right._Ptr; }
};

template<class T, class A> class vector {
public:
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
    T *_Myfirst, *_Mylast, *_Myend;
    __forceinline vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    __forceinline ~vector() { _Tidy(); }
    __forceinline const_iterator begin() const { return const_iterator(_Myfirst, this); }
    __forceinline const_iterator end() const { return const_iterator(_Mylast, this); }
    void push_back(const T &);
protected:
    void _Tidy();
};

template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
    __forceinline ~pair() {}
};
template<class T> struct _Unrefwrap { typedef T type; };
template<class T> struct _Unrefwrap<T &> { typedef T type; };
template<class T1, class T2>
pair<typename _Unrefwrap<T1>::type, typename _Unrefwrap<T2>::type> make_pair(T1 &&, T2 &&);

template<class T> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    char _Color, _Isnil;
    T _Myval;
};
template<class Val> class _Tree_const_iterator;
template<class T> class _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
public:
    _Tree_node<T> *_Ptr;
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &right) const { return _Ptr != right._Ptr; }
};
template<class Val> class _Tree_iterator;
template<class T> class _Tree_iterator<_Tree_val<_Tree_simple_types<T> > >
    : public _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
public:
    __forceinline T *operator->() const { return &this->_Ptr->_Myval; }
};

template<class K, class V, class Less, class A, bool Multi> class _Tmap_traits;
template<class Traits> class _Tree;
template<class K, class V, class Less, class A> class _Tree<_Tmap_traits<K, V, Less, A, false> > {
public:
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<pair<K const, V> > > > iterator;
    _Tree_node<pair<K const, V> > *_Myhead;
    unsigned _Mysize;
    __forceinline iterator end()
    {
        iterator it;
        it._Ptr = _Myhead;
        return it;
    }
    __declspec(noinline) iterator find(K const &key)
    {
        _Tree_node<pair<K const, V> > *found = _Myhead, *node = _Myhead->_Parent;
        while (!node->_Isnil) {
            if (node->_Myval.first < key)
                node = node->_Right;
            else {
                found = node;
                node = node->_Left;
            }
        }
        iterator it;
        it._Ptr = found == _Myhead || key < found->_Myval.first ? _Myhead : found;
        return it;
    }
    template<class P> pair<iterator, bool> insert(P &&);
};
}

typedef std::vector<unsigned long, std::allocator<unsigned long> > FileIds;
typedef std::_Tree<std::_Tmap_traits<tagSYMBOL *, FileIds, std::less<tagSYMBOL *>,
                                     UTCPoolAllocator<4, std::pair<tagSYMBOL *, FileIds> >, false> > ExtraFileMap;

class IdScopeManager {
public:
    void RecordExtraFile(tagSYMBOL *sym, unsigned long file);

    tagMOD *module;
    unsigned char field_4[0x38];
    ExtraFileMap extraFiles;    // 0x3c
    bool field_44;
};

// @ 0x101bea10 forced 0,4,5,6,9,7,8,1,2,3; counts entry=1000 bi@33.0=0:0:0 fill; speed off; frame align pad
void IdScopeManager::RecordExtraFile(tagSYMBOL *sym, unsigned long file)
{
    ExtraFileMap::iterator it = extraFiles.find(sym);
    if (it != extraFiles.end()) {
        FileIds::const_iterator i = it->second.begin();
        while (i < it->second.end() && *i != file)
            ++i;
        if (i == it->second.end())
            it->second.push_back(file);
    } else {
        extraFiles.insert(std::make_pair(sym, FileIds()));
        extraFiles.find(sym)->second.push_back(file);
    }
    field_44 = true;
}
