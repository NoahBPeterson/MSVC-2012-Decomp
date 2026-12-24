// TupleToHLSLCodeSegLocMap::EndTuple: records the source range of a tuple that is finished.
// The library classes are declared here with the members this function uses. The original calls find, insert and the
// iterators' comparison and expands the rest, so the rest is __forceinline. find and the comparison need
// their bodies: c2 then knows that they do not keep the address of the tuple or of an iterator.
#include "tuple.h"

template<int Pool, class T> class UTCPoolAllocator;

namespace std {
template<class T> struct less;
template<class T> struct _Tree_simple_types;
template<class Types> class _Tree_val;

template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
};
template<class T> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    char _Color, _Isnil;
    T _Myval;
};
template<class Val> class _Tree_const_iterator;
template<class T> class _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
public:
    _Tree_node<T> *_Ptr;
    __declspec(noinline) bool operator==(const _Tree_const_iterator &right) const { return _Ptr == right._Ptr; }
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
    template<class Value> pair<iterator, bool> insert(Value &&);
};
template<class K, class V, class Less, class A> class map : public _Tree<_Tmap_traits<K, V, Less, A, false> > {};
}

struct HLSLCodeSegLoc {
    unsigned firstLine;
    short firstColumn;
    unsigned lastLine;
    short lastColumn;
    HLSLCodeSegLoc *next;
    __forceinline HLSLCodeSegLoc(unsigned line, short column, unsigned endLine, short endColumn)
        : firstLine(line), firstColumn(column), lastLine(endLine), lastColumn(endColumn), next(0) {}
    static bool AreCodeSegsAdjacent(HLSLCodeSegLoc &, const HLSLCodeSegLoc &);
};
template<int Pool, class T, class U> T *Allocate(U);
typedef std::map<Tuple *, HLSLCodeSegLoc *, std::less<Tuple *>,
    UTCPoolAllocator<0, std::pair<Tuple *, HLSLCodeSegLoc *> > > SegmentMap;

class TupleToHLSLCodeSegLocMap {
    Tuple *current, *other;
    unsigned startLine;
    short startColumn;
    SegmentMap *segments;
public:
    void EndTuple(Tuple *, unsigned, short);
};

// @ 0x1022d1b0 forced counts entry=0 fill; speed off; frame align pad; reg _p$1 ebx
void TupleToHLSLCodeSegLocMap::EndTuple(Tuple *t, unsigned line, short column)
{
    if (!t || !(t->flags & TUPLE_IS_INSTR) || t != current)
        return;
    if (startLine <= line && (startLine != line || startColumn <= column)) {
        unsigned first = (unsigned short)startColumn;
        __assume(first <= 0xffff);
        HLSLCodeSegLoc loc(startLine, (short)first, line, column);
        SegmentMap *map = segments;
        SegmentMap::iterator it = map->find(t);
        if (it == map->end()) {
            std::pair<Tuple *, HLSLCodeSegLoc *> entry;
            entry.first = t;
            entry.second = Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(loc);
            segments->insert(static_cast<std::pair<Tuple *, HLSLCodeSegLoc *> &&>(entry));
        } else {
            HLSLCodeSegLoc *&head = it->second;
            HLSLCodeSegLoc *p = head;
            do {
                if (HLSLCodeSegLoc::AreCodeSegsAdjacent(*p, loc)) {
                    current = 0;
                    return;
                }
                p = p->next;
            } while (p);
            HLSLCodeSegLoc *tail = head;
            while (tail->next)
                tail = tail->next;
            tail->next = Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(loc);
        }
    }
    current = 0;
}
