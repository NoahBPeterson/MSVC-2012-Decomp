// build: ltcg
// Puts the promoted scalars into an instruction of the loop: SymWalkTuples calls this for each of its symbols.
#include <stddef.h>
#include "statements_b163.h"

// Three bodies from vect/address.cpp and tuple/findsrcsym.cpp: the caller keeps values in edx over these calls.
__declspec(noinline) bool VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

__declspec(noinline) bool VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}

__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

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

// The link of this file gives the thread-local names it does not define their places in alphabetical order, so this one
// comes second, at 0x10.
struct ThreadBlock {
    char field_10[0xf5c4 - 0x10];
    PromoteMap *bySymbol;
    PromoteMap *byVersion;
    PromoteMap *forSet;
    tagBV *promoted;               // 0xf5d0
};
extern __declspec(thread) ThreadBlock AllThreadData;

// The original builds the iterator of either branch in the same stack slot.
static __forceinline void *operator new(size_t, PromoteMap::iterator *where) { return where; }

// @ 0x10174e50 forced 0,1,2,14,3,8,9,10,11,13,4,6,7,5/12; speed off; reg _it$1 ecx; corder _it$3207 < _ssa$3174
void __fastcall sub_10174e50(tagSYMWALKDATA *data)
{
    Tuple *instr = data->instr;
    Tuple *leaf = data->leaf;
    Tuple *def;
    if (data->isDst || !(def = leaf->prev) || VECT_IsAddressInstruction(instr))
        return;
    {
        int ssa = (unsigned)def->field_14 >> 2;
        if (SbvTestBit(AllThreadData.promoted, ssa)) {
            Tuple *value;
            PromoteMap::iterator it;
            if (VECT_CgMdUseSetIntrinsic(instr, leaf)) {
                new (&it) PromoteMap::iterator(AllThreadData.forSet->find(ssa));
                value = it->second.second;
            } else {
                new (&it) PromoteMap::iterator(AllThreadData.byVersion->find(ssa));
                value = it->second.second;
            }
            Tuple::ReplaceSrc(instr, leaf, value);
            return;
        }
    }
    if ((1 << leaf->kind) & 6) {
        tagSYM *sym = leaf->sym;
        if (sym->def && Tuple::FindSrcSym(instr, sym)) {
            PromoteMap *map = AllThreadData.bySymbol;
            PromoteMap::iterator it = map->find(sym->number);
            if (it != map->end()) {
                TuplePair value = it->second;
                Tuple::ReplaceAndUnlinkSrc(instr, leaf, value.second);
            }
        }
    }
}
