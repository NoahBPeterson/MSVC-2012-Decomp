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
struct tagBV;
extern const BitWord BIT_clear_masks[];

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// SbvNextEx(0, pos) as the original has it inline: the next member of the set.
static __forceinline unsigned long NextMember(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base;
    unsigned long member = pos->node->firstBit + bit;
    pos->remaining &= BIT_clear_masks[member & 63];
    return member;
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

// @ 0x10135880 open 91% regalloc: built for speed, with an aligned frame and esp addressing (/O2 /Oy and `frame align on`); with `counts entry=1000 L3#1=1/9 L8#1=1/20 L10#1=1/3 L13#1=1/3 L15#1=1/9 fill` too, what differs is registers, stack slots and block order: the original loads context->types again for each test of the second lookup and keeps index in a stack slot over the insertion. A checked accessor for context->types or trp->types changes nothing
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
