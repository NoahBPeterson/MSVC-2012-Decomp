// After the vectorizer commits, rewrites the scalar definitions it recorded for promotion.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};
struct tagFUNC;
struct tagSYMWALKDATA { int field_0[5]; };
enum ISA_AVAILABILITY { ISA_NONE };
struct PromoteNode {
    PromoteNode *left, *parent, *right;
    char color, isnil;
    int key;
    Tuple *def;
    Tuple *value;
};
namespace std {
struct _Iterator_base0 {};
template<class A, class B> struct pair;
template<class T> struct _Simple_types {};
template<class T> class _String_val {};
template<class Val> class _String_const_iterator {
public:
    PromoteNode *node;
    bool operator!=(const _String_const_iterator &) const;
};
template<class V> struct _Tree_simple_types {};
template<class T> class _Tree_val {};
template<class Tree, class Base> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    _Tree_unchecked_const_iterator &operator++();
};
}
typedef std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::pair<unsigned long, __int64>, Tuple *> > >, std::_Iterator_base0> Iterator;
struct PromoteMap {
    PromoteNode *head;
    __forceinline void Range(Iterator &first, Iterator &last)
    {
        PromoteNode *end = head;
        last.node = end;
        first.node = end->left;
    }
};
struct Region {
    char field_0[0x24];
    Tuple *first;
};
struct DefInfo {
    char field_0[0xac];
    Tuple *owner;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
void SymWalkTuples(Tuple *, void (__fastcall *)(tagSYMWALKDATA *), tagSYMWALKDATA *);
void __fastcall sub_10174e50(tagSYMWALKDATA *);
void SduMoveTreeBefore(Tuple *, Tuple *);
void VECT_ScalarPromote_CreateDefIntrinsic(Tuple *, Tuple *, Tuple *, bool, int, ISA_AVAILABILITY);
// @ 0x10174670 forced 0,6,7,13,14,16,17,1,2,4,5,3,8,9,11,12,10/15; conv ?VECT_ScalarPromote_CreateDefIntrinsic@@YIXPAVTuple@@00_NHW4ISA_AVAILABILITY@@@Z dead=5
void VECT_ScalarPromote_AfterCommit(tagFUNC *f, Tuple *t, int width, ISA_AVAILABILITY isa)
{
    tagSYMWALKDATA data = {0};
    SymWalkTuples(((Region *)t->field_3c)->first, sub_10174e50, &data);
    Iterator it, end;
    PromoteNode *node;
    for (((PromoteMap *)tlsContext.byVersion)->Range(it, end), node = it.node; it != end; ++it, node = it.node) {
        Tuple *def = node->def;
        Tuple *prev = def->prev;
        if (prev->kind != 0x17 && ((DefInfo *)prev->field_2c)->owner == t)
            Tuple::ReplaceDst(prev, def, node->value);
        else
            VECT_ScalarPromote_CreateDefIntrinsic(t, def, node->value, true, width, isa);
    }
    for (((PromoteMap *)tlsContext.forSet)->Range(it, end), node = it.node; it != end; ++it, node = it.node) {
        Tuple *def = node->def;
        Tuple *prev = def->prev;
        if (prev->kind != 0x17 && ((DefInfo *)prev->field_2c)->owner == t)
            Tuple::ReplaceDst(prev, def, node->value);
        else
            VECT_ScalarPromote_CreateDefIntrinsic(t, def, node->value, false, width, isa);
    }
    for (((PromoteMap *)tlsContext.tls_f5c4)->Range(it, end), node = it.node; it != end; ++it, node = it.node) {
        Tuple *def = node->def;
        Tuple *value = node->value;
        SduMoveTreeBefore(t, ((tagSYM *)def->sym)->def);
        VECT_ScalarPromote_CreateDefIntrinsic(t, def, value, true, width, isa);
    }
}
