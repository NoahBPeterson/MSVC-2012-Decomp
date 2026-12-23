// @ 0x10136d50 open 81% inline: _Distance2 stays a call in the original; the tag temporary takes _Num's slot there
// The standard library's tree, as far as count uses it. What is a call in the original is declared here without a body.
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct less;
template<class K, class V> struct pair {
    K first;
    V second;
    pair() {}
    pair(K k, V v) : first(k), second(v) {}
};
template<class T> struct _Tree_simple_types;
template<class T> class _Tree_val;
template<class T> class _Tree_const_iterator { void *_Ptr; };
struct bidirectional_iterator_tag {};
template<class K, class V, class C, class A, bool Multi> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, V> value_type;
};
template<class It, class Diff> void _Distance2(It, It, Diff &, bidirectional_iterator_tag);
template<class Traits> class _Tree {
public:
    typedef typename Traits::key_type key_type;
    typedef unsigned int size_type;
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<typename Traits::value_type> > > const_iterator;
    typedef pair<const_iterator, const_iterator> _Paircc;
    _Paircc equal_range(const key_type &) const;
    size_type count(const key_type &key) const {
        _Paircc ans = equal_range(key);
        size_type num = 0;
        _Distance2(ans.first, ans.second, num, bidirectional_iterator_tag());
        return num;
    }
};
}

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }
template class std::_Tree<std::_Tmap_traits<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> >, false> >;
