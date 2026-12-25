// build: ltcg /O2 /Oy
// TypeSystem::Builder::CreateLocalTI2TypeMap (typeSysBuild.obj): for every type index of a set, looks up the
// index it was merged to and that one's rich type, and enters the type into the type record provider's own map.
#include "inline_hash_b269.h"
#include <intrin.h>

struct tagRICHTYPE;
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
extern const BitWord BIT_clear_masks[];

// SbvNextEx(0, pos) as the original has it inline: the next member of the set.
static __forceinline unsigned long NextMember(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node || !(pos->node = pos->node->next))
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word, base;
    if ((unsigned long)pos->remaining) {
        base = 0;
        word = (unsigned long)pos->remaining;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base;
    unsigned long member = pos->node->firstBit + bit;
    pos->remaining &= BIT_clear_masks[member & 63];
    return member;
}

// A stand-in for 0x100d8c80, whose matched body is in src/bitvect/iterate.cpp; this one shares NextMember, and unlike that
// one steps on from a first node without bits. With a body here the link knows that the address of the caller's position is
// not kept, and both halves of a node's bits can be loaded before the first is stored.
__declspec(noinline) unsigned long SbvNextEx(tagBV *set, tagSBVNEXTPOS *pos)
{
    if (set) {
        pos->node = set->head;
        pos->remaining = pos->node ? pos->node->bits : 0;
    }
    return NextMember(pos);
}

namespace std {
// The map that is filled here reads its two counts for the load factor through checked accessors. That `__assume` is
// what keeps the element count in a variable of its own: the original stores it before it converts it to float.
typedef _Hash<_Umap_traits<unsigned int, tagRICHTYPE *, _Uhash_compare<unsigned int, hash<unsigned int>,
    equal_to<unsigned int> >, UTCPoolAllocator<35, pair<unsigned int, tagRICHTYPE *> >, false> > _Local_type_hash;
template<> __forceinline unsigned int _Local_type_hash::size() const
{
    unsigned int count = _List._Mysize;
    __assume(this != 0);
    return count;
}
template<> __forceinline unsigned int _Local_type_hash::bucket_count() const
{
    unsigned int count = _Maxidx;
    __assume(this != 0);
    return count;
}
}

namespace TypeSystem {

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > IndexMap;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > LocalTypeMap;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > TypeMap;
}
template<int Pool, class T, class Arg> T *Allocate(Arg &&);

namespace TypeSystem {
class TRP {
public:
    virtual void slot_0() = 0;
    virtual void Begin() = 0;
    virtual void slot_8() = 0;
    virtual void End() = 0;
    IndexMap *merged;                           // 4: type index -> the index it was merged to
    tagBV *indices;
    LocalTypeMap *types;                        // c
};

class LookupContext {
public:
    TypeMap *types;
};

class Builder {
public:
    void CreateLocalTI2TypeMap(tagBV *, LookupContext *, TRP *, IndexMap *);
};

// @ 0x10135880 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,53,66,54,47,48,49,67,50,51,59,57,55,76,77,58,56,60,61,62,63,64,65,68/69,70,71,52,72,73,74,75,78; lines docs/forced/10135880.txt
void Builder::CreateLocalTI2TypeMap(tagBV *set, LookupContext *context, TRP *trp, IndexMap *)
{
    IndexMap *merged = trp->merged;
    if (!trp->types)
        trp->types = Allocate<35, LocalTypeMap>(merged->size());
    LocalTypeMap *types = trp->types;

    tagSBVNEXTPOS pos;
    for (unsigned index = SbvNextEx(set, &pos); index != ~0u; index = NextMember(&pos)) {
        IndexMap::iterator it = merged->lower_bound_inline(index);
        if (!(it == merged->end())) {
            unsigned target = it._Ptr->_Myval.second;
            TypeMap::iterator found = context->types->lower_bound_inline(target);
            if (!(found == context->types->end())) {
                tagRICHTYPE *type = found._Ptr->_Myval.second;
                if (type)
                    types->_Insert_inline(std::pair<const unsigned, tagRICHTYPE *>(index, type), std::_Nil());
            }
        }
    }
}
}
