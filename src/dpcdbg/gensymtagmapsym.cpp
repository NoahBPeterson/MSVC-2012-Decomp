// build: ltcg
// dpcdbg.obj: CDPCDbgInfoGenerator::GenSymTagMapSym, the S_ record of the symbol-to-tag map.
// The std classes are declared here by hand: what the original calls (the iterator's != and ++) has no inline
// body, what it inlines (size, begin, end, the dereference) is __forceinline.
#include "fleet/optdbg_s038.h"

template <int Pool, class T> class UTCPoolAllocator;

namespace std {

template <class Val> struct _Tree_simple_types { typedef Val value_type; };
template <class Types> class _Tree_val {
public:
    typedef typename Types::value_type value_type;
    struct _Node {
        _Node *_Left, *_Parent, *_Right;
        char _Color, _Isnil;
        value_type _Myval;
    };
};

template <class Mytree, class Base> class _Tree_unchecked_const_iterator : public Base {
public:
    typedef typename Mytree::_Node *_Nodeptr;
    __forceinline _Tree_unchecked_const_iterator(_Nodeptr pnode) : _Ptr(pnode) {}
    __forceinline const typename Mytree::value_type &operator*() const { return _Ptr->_Myval; }
    _Tree_unchecked_const_iterator &operator++();
    _Nodeptr _Ptr;
};

template <class Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<Mytree, _Iterator_base0> {
public:
    __forceinline _Tree_const_iterator(typename Mytree::_Node *pnode)
        : _Tree_unchecked_const_iterator<Mytree, _Iterator_base0>(pnode) {}
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &right) const
    {
        return this->_Ptr != right._Ptr;
    }
};

template <class K, class V, class Pr, class Alloc> class map {
public:
    typedef pair<const K, V> value_type;
    typedef _Tree_val<_Tree_simple_types<value_type> > _Myval_t;
    typedef _Tree_const_iterator<_Myval_t> const_iterator;
    __forceinline unsigned size() const { return _Mysize; }
    __forceinline const_iterator begin() const { return const_iterator(_Myhead->_Left); }
    __forceinline const_iterator end() const { return const_iterator(_Myhead); }
private:
    typename _Myval_t::_Node *_Myhead;
    unsigned _Mysize;
};
} // namespace std

namespace CPPCollectionClasses {
template <>
struct Array<unsigned char, 1024, PooledMemoryAllocator<0> >
    : GrowableBuffer<PooledMemoryAllocator<0> > {
    unsigned char storage[1024];
    unsigned count;
    void Append(const unsigned char *const, unsigned);
};
}

namespace DebugInfoClasses {

typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > SymTagMap;
typedef CPPCollectionClasses::Array<unsigned char, 1024,
    CPPCollectionClasses::PooledMemoryAllocator<0> > SymbolBuffer;

struct SymbolStream : DebugSOptimizedCodeSymbols {
    unsigned field_4;
    SymbolBuffer buffer;
};

class DPCDebugSSymbols {
public:
    void UpdateOffset();
};

class CDPCDbgInfoGenerator : public OptDbg::CDbgInfoGenerator {
    DPCDebugSSymbols *dpcSymbols;                   // +0x40
    unsigned field_44, field_48;
    SymTagMap *symTags;                             // +0x4c
    __forceinline void AppendSymbolBytes(const void *data, unsigned size)
    {
        static_cast<SymbolStream *>(syms)->buffer.Append(static_cast<const unsigned char *>(data), size);
    }
protected:
    void GenSymTagMapSym();
};

// @ 0x1023ead0 forced frame align on; counts entry=0 bi@37.0=0:0:0 fill; speed off
void CDPCDbgInfoGenerator::GenSymTagMapSym()
{
    if (symTags->size() != 0) {
        // the record header: its length and kind, two bytes of each
        unsigned kind = 0x1158;
        unsigned length = static_cast<unsigned short>(symTags->size() * sizeof(SymTagMap::value_type) + sizeof(unsigned short));
        AppendSymbolBytes(&length, sizeof(unsigned short));
        AppendSymbolBytes(&kind, sizeof(unsigned short));
        for (SymTagMap::const_iterator it = symTags->begin(); it != symTags->end(); ++it) {
            SymTagMap::value_type entry = *it;
            AppendSymbolBytes(&entry, sizeof(entry));
        }
        dpcSymbols->UpdateOffset();
    }
}

} // namespace DebugInfoClasses
