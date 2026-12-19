// dbg.obj: the map from a debug string to its offset in the string table.
// build: /Ob1 /EHs-c- /Zp16

// The standard library's unordered map, as far as these two functions use it. What is a call in the original
// is declared here without a body.
namespace Stl {
    class ByteStringHash;                  // the compiler's hash of a byte string
    struct ByteStringEqualTo;              // and its equality
}
template <int Pool, class T> class UTCPoolAllocator;      // the compiler's pool allocator

namespace std {
template <class K, class V> struct pair {
    K first;
    V second;
    pair(K k, V v) : first(k), second(v) {}
    template <class K2, class V2> pair(const pair<K2, V2> &other) : first(other.first), second(other.second) {}
};
template <class K, class V> inline pair<K, V> make_pair(K k, V v) { return pair<K, V>(k, v); }

template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};
template <class Val> struct _List_simple_types { typedef Val value_type; };
template <class Val> struct _List_val;
template <class Val> class _List_iterator;

// The base of the list iterators: a pointer to a node, and the comparisons.
template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &other) const;
    bool operator!=(const _String_const_iterator &other) const;
protected:
    void *_Ptr;                                        // 0x00
};

// A node of the list that holds the elements: the value at 0x08.
template <class Val> struct _List_val : public _List_simple_types<Val> {
    struct _Node {
        _Node *_Next, *_Prev;                          // 0x00, 0x04
        Val _Myval;                                    // 0x08
    };
};
template <class Val> class _List_iterator {};

template <class Val> class _List_const_iterator : public _String_const_iterator<_String_val<_Simple_types<char> > > {
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
public:
    typedef typename _List_val<Val>::_Node *_Nodeptr;
    _List_const_iterator(_Nodeptr node) { _Mybase::_Ptr = node; }
    const Val *operator->() const { return &static_cast<_Nodeptr>(_Mybase::_Ptr)->_Myval; }
};

template <class K, class H, class Keq> class _Uhash_compare {};
template <class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
    typedef _List_const_iterator<pair<const K, T> > const_iterator;
};

template <class Traits> class _Hash {
    typename _List_val<typename Traits::value_type>::_Node *_Myhead;      // 0x00: the node end() points at
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::const_iterator const_iterator;
    const_iterator end() const { return const_iterator(_Myhead); }
    const_iterator lower_bound(const key_type &key) const;
    pair<_List_iterator<typename Traits::value_type>, bool> insert(value_type &&value);
};
}

typedef std::_Hash<std::_Umap_traits<const char *, unsigned, std::_Uhash_compare<const char *, Stl::ByteStringHash,
                                     Stl::ByteStringEqualTo>, UTCPoolAllocator<4, std::pair<const char *, unsigned> >,
                                     false> > StringOffsets;

class StringOffsetMap {
    StringOffsets offsets;                            // 0x00
public:
    unsigned Lookup(const char *text) const;
    void Insert(const char *text, unsigned offset);
};

enum tagMEMPOOL { MEMPOOL_4 = 4 };                 // the pool the copies of the debug strings come from
char *__fastcall pstrdup(const char *text, tagMEMPOOL pool);

// The offset of the string, or ~0u when it is not in the map.
// @ 0x1018d0d0 open 92% frame: the original builds the end() iterator in the dead home of its parameter ([ebp + 8]);
// this build gives it a slot of its own (one more push ecx)
unsigned StringOffsetMap::Lookup(const char *text) const
{
    unsigned offset = ~0u;
    StringOffsets::const_iterator it = offsets.lower_bound(text);
    if (it != offsets.end())
        offset = it->second;
    return offset;
}

// Put the string in the map with its offset. The map keeps a copy of the string of its own.
// @ 0x1018d400 open 95% frame: the original reserves 0x14 bytes of frame and takes the result pair of insert at
// [ebp - 0x10]; this build reserves two pushed slots and passes the dead argument area ([ebp + 0xa]) for the result
void StringOffsetMap::Insert(const char *text, unsigned offset)
{
    char *copy = pstrdup(text, MEMPOOL_4);
    offsets.insert(std::make_pair(copy, offset));
}
