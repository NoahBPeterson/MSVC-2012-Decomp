// build: /EHs-c- /GS
// Writes every buffered debug output to its file and drops the buffers.
#include "context.h"
struct _iobuf;
class LISTER_BUFFER;
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct char_traits;
template<class T, class Traits, class A> class basic_string {
public:
    union Storage { T buffer[16 / sizeof(T)]; T *pointer; char alias[16 / sizeof(T)]; } text;
    unsigned size;
    unsigned capacity;
    basic_string();
    ~basic_string() { _Tidy(true, 0); }
    const T *c_str() const { return capacity >= 16 / sizeof(T) ? text.pointer : text.buffer; }
    void _Tidy(bool, unsigned);
};
}

namespace std {
template<class T> struct less;
template<class A, class B> struct pair;
template<class T> struct _Simple_types;
template<class T> class _String_val;
template<class V> class _String_const_iterator {
public:
    void *node;
    bool operator!=(const _String_const_iterator &) const;
};
template<class T> struct _Tree_simple_types;
template<class T> class _Tree_val;
struct _Iterator_base0;
template<class V, class B> class _Tree_unchecked_const_iterator {
public:
    void *node;
    _Tree_unchecked_const_iterator &operator++();
};
template<class T, class Traits, class A> class basic_stringbuf {
public:
    basic_string<T, Traits, A> str() const;
    char field_0[0x40];
};
template<class T, class Traits, class A> class basic_stringstream {
public:
    char field_0[0x18];
    basic_stringbuf<T, Traits, A> buffer;
};
template<class K, class V, class L, class A, bool Multi> class _Tmap_traits;
template<class Traits> class _Tree;
template<class K, class V, class L, class A, bool Multi> class _Tree<_Tmap_traits<K, V, L, A, Multi> > {
public:
    struct Node {
        Node *left, *parent, *right;
        char color, isNil;
        K key;                              // 0x10
        int field_14;
        V value;                            // 0x18
    };
    Node *head;
    unsigned size;
    void clear();
};
}
typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > WideString;
typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > WideStream;
typedef std::_Tree<std::_Tmap_traits<_iobuf *, WideStream, std::less<_iobuf *>, UTCPoolAllocator<48, std::pair<_iobuf *, WideStream> >, 0> > Buffers;
// The linker shares one comparison and one increment between the iterators of all trees.
typedef std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > StringIterator;
typedef std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> >, std::_Iterator_base0> TreeIterator;
struct Iterator { Buffers::Node *node; };
int DbOutputToFile(_iobuf *, const unsigned short *);
// Whether two positions differ.
__forceinline bool Differs(const Iterator &a, const Iterator &b)
{
    return (const StringIterator &)a != (const StringIterator &)b;
}
// @ 0x101c0430 forced 0,1,2,6,3,4,5,7,8; frame align pad; reg t175 esi
void dbflushbuffers()
{
    Buffers *buffers = ((Buffers *&)tlsContext.streams);
    if (!buffers || !buffers->size)
        return;
    Iterator it = { buffers->head->left };
    for (Buffers::Node *node = it.node; ; node = it.node) {
        Iterator end = { buffers->head };
        if (!Differs(it, end))
            break;
        _iobuf *file = node->key;
        {
            WideString text = node->value.buffer.str();
            DbOutputToFile(file, text.c_str());
        }
        ++(TreeIterator &)it;
    }
    buffers->clear();
}
