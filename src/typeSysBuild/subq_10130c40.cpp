// build: ltcg
// TypeSystem::Merger::MergeTypes from typeSysBuild.obj: merges the type records of a set of indices into the common
// ones, notes which declarations now have a definition, and has the types of the merged records created.
#include "inline_hash_b269.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    __forceinline unsigned size() const { return _Mylast - _Myfirst; }
    __forceinline _Ty &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    void push_back(const _Ty &);
};
}

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL { POOL_WPA = 0x26 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;          // bits not returned yet
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
struct tagMOD;

tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);

static __forceinline tagSBV *GetOrAddNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(set);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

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

// Its body (0x100d8c80, src/bitvect/iterate.cpp) writes *pos and nothing else and keeps no address. The original's
// whole-program link knew that: both halves of a new node's bits are loaded before the first is stored in the position.
__declspec(noalias) unsigned long SbvNextEx(tagBV *set, tagSBVNEXTPOS *pos);

namespace std {
// The map that is filled here reads its element count into a variable for the load factor. The `__assume` keeps c2 from
// folding that away: the original stores the count before it converts it to float.
typedef _Hash<_Umap_traits<unsigned int, unsigned int, _Uhash_compare<unsigned int, hash<unsigned int>,
    equal_to<unsigned int> >, UTCPoolAllocator<37, pair<unsigned int, unsigned int> >, false> > _Merged_index_hash;
template<> __forceinline unsigned int _Merged_index_hash::size() const
{
    unsigned int count = _List._Mysize;
    __assume(this != 0);
    return count;
}
}

namespace TypeSystem {

struct MergedDec2Def {
    unsigned declaration;       // merged index
    unsigned definition;        // the module's index, and later the merged one
};
struct MergedTR;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > IndexMap;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<38, std::pair<unsigned, unsigned> > > DeclarationMap;
typedef std::vector<MergedDec2Def, UTCPoolAllocator<38, MergedDec2Def> > MergedDeclarations;
typedef std::vector<MergedTR, UTCPoolAllocator<37, MergedTR> > MergedRecords;

class TRP {
public:
    void *vftable;
    IndexMap *merged;           // +4: to the merged indices, for its module
};
class MergedTRP : public TRP {
public:
    static MergedTRP *New(MergedRecords *);
};
class LookupContext {
public:
    static LookupContext *New(MergedDeclarations *, TRP *, tagMOD *);
    void CreateTypes(tagBV *);
private:
    void MergeDeclarationToDefinitionMap(MergedDeclarations *, tagMOD *, tagBV *);
    friend class Merger;
};

class Merger {
public:
    MergedRecords *records;     // +0
    LookupContext *context;     // +4
    void *hashes;               // +8
    char *buffer;               // +c: for a record being mapped
    unsigned bufferSize;        // +10
    void MergeTypes(tagBV *, unsigned, DeclarationMap *, TRP *, tagMOD *);
private:
    unsigned MergeRecord(TRP *, unsigned, IndexMap *);
};

} // namespace TypeSystem
template<int Pool, class T> T *Allocate();
template<int Pool, class T, class A> T *Allocate(A &&);

namespace TypeSystem {
// @ 0x10130c40 forced 0,1,82,2,3,13,14,5,6,61,8,9,16,17,18,19,20,21,22,23,24,25,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,60,48,49,50,51,52,53,54,55,56,59,57,44,58,10,11,12,15,7,26,27,77,45,46,47,75,76,78,62,63,70,4,71,72,73,65,66,67,68,69,64,79,80,74/81,83,84,85,86,87,88,89,90; lines docs/forced/10130c40.txt
void Merger::MergeTypes(tagBV *types, unsigned maxSize, DeclarationMap *definitions, TRP *trp, tagMOD *mod)
{
    unsigned size = maxSize + 4;
    if (size > bufferSize) {
        size = (size + 0xffff) & ~0xffff;
        buffer = getmem(0x25, size);
        bufferSize = size;
    }
    tagBV *created = BvAllocPbv(POOL_WPA);
    created->pool = POOL_WPA;
    if (!trp->merged)
        trp->merged = Allocate<37, IndexMap>(17);
    IndexMap *merged = trp->merged;
    MergedDeclarations *declarations = Allocate<38, MergedDeclarations>();

    tagSBVNEXTPOS pos;
    for (unsigned index = SbvNextEx(types, &pos); index != ~0U; index = NextMember(&pos)) {
        unsigned to;            // the index among the merged records
        if (index < 0x1000) {
            to = index;
        } else {
            to = MergeRecord(trp, index, merged);
            if (!to)
                continue;
        }
        merged->_Insert_inline(std::pair<const unsigned, unsigned>(index, to), std::_Nil());
        tagSBV *node = GetOrAddNode(created, to);
        node->bits |= BIT_masks[to & 63];
        DeclarationMap::iterator it = definitions->lower_bound_keyeq(index);
        if (it._Ptr != definitions->end()._Ptr && it._Ptr->_Myval.second != index) {
            MergedDec2Def entry;
            entry.declaration = to;
            entry.definition = it._Ptr->_Myval.second;
            declarations->push_back(entry);
        }
    }
    for (unsigned i = 0; i < declarations->size(); ++i) {
        MergedDec2Def entry = (*declarations)[i];
        IndexMap::iterator it = merged->lower_bound(entry.definition);
        entry.definition = it._Ptr->_Myval.second;
        (*declarations)[i] = entry;
    }
    if (context) {
        context->MergeDeclarationToDefinitionMap(declarations, mod, created);
    } else {
        MergedTRP *mergedRecords = MergedTRP::New(records);
        context = LookupContext::New(declarations, mergedRecords, mod);
    }
    context->CreateTypes(created);
}

} // namespace TypeSystem
