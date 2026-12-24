// Puts the promoted scalars into an instruction of the loop: SymWalkTuples calls this for each of its symbols.
#include "statements_b163.h"

bool VECT_IsAddressInstruction(Tuple *);
bool VECT_CgMdUseSetIntrinsic(Tuple *, Tuple *);
unsigned char SbvTestBit(tagBV *, unsigned long);

struct tagSYMWALKDATA {
    int field_0;
    Tuple *leaf;
    Tuple *instr;
    int isDst;
    int field_10;
};

// The parts of <xtree> that the public names need: src/vect/vect_scalarpromote_aftercommit.cpp has the same ones.
template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
struct _Iterator_base0 {};
template<class A, class B> struct pair { A first; B second; };
template<class T> struct less {};
template<class T> struct _Simple_types {};
template<class T> class _String_val {};
template<class V> struct _Tree_node { _Tree_node *left, *parent, *right; char color, isnil; V value; };
template<class Val> class _String_const_iterator {
public:
    void *node;
    bool operator!=(const _String_const_iterator &) const;
};
template<class V> struct _Tree_simple_types { typedef V value_type; };
template<class T> class _Tree_val { public: typedef typename T::value_type value_type; };
template<class Tree> class _Tree_iterator : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    _Tree_iterator() {}
    _Tree_iterator(void *n) { node = n; }
    typename Tree::value_type *operator->() const { return &((_Tree_node<typename Tree::value_type> *)node)->value; }
};
template<class K, class T, class P, class A, bool M> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template<class Traits> class _Tree {
public:
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<typename Traits::value_type> > > iterator;
    void *head;
    iterator end() { return iterator(head); }
    iterator find(const typename Traits::key_type &key);
};
}
typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::_Tree<std::_Tmap_traits<int, TuplePair, std::less<int>, UTCPoolAllocator<33, std::pair<int, TuplePair> >, false> > PromoteMap;

extern __declspec(thread) PromoteMap *tls_f5c4;
extern __declspec(thread) PromoteMap *tls_f5c8;
extern __declspec(thread) PromoteMap *tls_f5cc;
extern __declspec(thread) tagBV *tls_f5d0;

// @ 0x10174e50 open
void __fastcall sub_10174e50(tagSYMWALKDATA *data)
{
    Tuple *instr = data->instr;
    Tuple *leaf = data->leaf;
    Tuple *def;
    if (data->isDst || !(def = leaf->prev) || VECT_IsAddressInstruction(instr))
        return;
    int ssa = (unsigned)def->field_14 >> 2;
    if (SbvTestBit(tls_f5d0, ssa)) {
        PromoteMap::iterator it = VECT_CgMdUseSetIntrinsic(instr, leaf) ? tls_f5cc->find(ssa) : tls_f5c8->find(ssa);
        Tuple::ReplaceSrc(instr, leaf, it->second.second);
    } else if ((1 << leaf->kind) & 6) {
        tagSYM *sym = leaf->sym;
        if (sym->def && Tuple::FindSrcSym(instr, sym)) {
            PromoteMap *map = tls_f5c4;
            PromoteMap::iterator it = map->find(sym->number);
            if (it != map->end()) {
                TuplePair value = it->second;
                Tuple::ReplaceAndUnlinkSrc(instr, leaf, value.second);
            }
        }
    }
}
