// build: ltcg /Zc:wchar_t-
// TypeSystem::LookupContext::CreateTypes (typeSysBuild.obj): gives every type index of a set its rich type. A first
// pass makes the types empty, one for an index and the index it was merged to; a second pass fills them in.
#include "inline_hash_b269.h"
#include <intrin.h>

#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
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
unsigned char SbvTestBit(tagBV *, unsigned long);
void assert(const unsigned short *file, int line);
#define FILE_NAME L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\typesysbuild.cpp"

struct tagRICHTYPE {
    unsigned index;
    bool primitive;                             // 4
    int field_8, field_c;
    unsigned field_10;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    __forceinline T Get() const { __assume(this != 0); return value; }
    T value;
};
template<int Pool, class T, class Arg> T *Allocate(Arg &&);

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
typedef std::unordered_map<unsigned, tagRICHTYPE *, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> > > TypeMap;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > MergeMap;

#pragma pack(push, 1)
struct TypeRecord {
    unsigned short leaf;
    unsigned field_2;
    unsigned modified;                          // 6: of an LF_ALIAS-like record (0x1507), the type it stands for
};
#pragma pack(pop)
class TRP {
public:
    virtual const TypeRecord *GetRecord(unsigned index, unsigned *length) = 0;
};
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> conflictingTypeIDs;
void AnnotateIfTypeIsKnownOpen(tagRICHTYPE *);

class LookupContext {
public:
    TypeMap *typeMap;
    MergeMap *mergeMap;
    TRP *trp;
    static AccessControlled<TypeMap *, ValidateNoWorkerWrite> primitiveTI2TypeMap;
    void CreateTypes(tagBV *);
private:
    tagRICHTYPE *CreateEmptyType();
    void FillTypeDetails(unsigned index);

    __forceinline unsigned MergedIndex(const unsigned &index)
    {
        MergeMap::iterator it = mergeMap->lower_bound_keyeq(index);
        return !(it == mergeMap->end()) ? it._Ptr->_Myval.second : index;
    }
    __forceinline tagRICHTYPE *FindType(const unsigned &index)
    {
        TypeMap::iterator it = typeMap->lower_bound_inline(index);
        return !(it == typeMap->end()) ? it._Ptr->_Myval.second : 0;
    }
    __forceinline void Enter(unsigned index, tagRICHTYPE *type)
    {
        typeMap->insert(TypeMap::value_type(index, type));
    }
    void CreatePrimitive(unsigned index);
};

static __forceinline tagRICHTYPE *FindTypeByCall(TypeMap *map, const unsigned &index)
{
    TypeMap::iterator it = map->lower_bound(index);
    return it != map->end() ? it._Ptr->_Myval.second : 0;
}

__forceinline void LookupContext::CreatePrimitive(unsigned index)
{
    if (primitiveTI2TypeMap.Get()) {
        tagRICHTYPE *known = FindTypeByCall(primitiveTI2TypeMap.Get(), index);
        if (known) {
            Enter(index, known);
            return;
        }
    } else {
        primitiveTI2TypeMap.value = Allocate<37, TypeMap>(200);
    }
    tagRICHTYPE *type = CreateEmptyType();
    Enter(index, type);
    primitiveTI2TypeMap.Get()->insert(TypeMap::value_type(index, type));
    type->primitive = true;
    type->field_10 = index;
}
}
extern std::_Nil g_103fa94e;                    // the library's _Nil_obj

namespace TypeSystem {
// @ 0x10132b20 open 85% regalloc: the original is built for speed under a profile; with `speed on` and guessed counts for the function and its inlined hash lookups ours is 1862 bytes against 1860 and nearly the same instructions, but registers, stack slots and block order differ in all four lookups. A hill climb over counts, reg and prio lines did not bring them together
void LookupContext::CreateTypes(tagBV *set)
{
    tagSBVNEXTPOS start;
    unsigned index = SbvNextEx(set, &start);
    if (index != ~0u) {
        // The original walks with a copy of the position that SbvNextEx fills in, made after the test.
        tagSBVNEXTPOS pos = start;
        do {
            unsigned merged = MergedIndex(index);
            tagRICHTYPE *type = FindType(index);
            tagRICHTYPE *mergedType = FindType(merged);
            if (type) {
                if (!mergedType)
                    Enter(merged, type);
            } else if (mergedType) {
                Enter(index, mergedType);
            } else if (index >= 0x1000) {
                unsigned length;
                const TypeRecord *record = trp->GetRecord(index, &length);
                switch (record->leaf) {
                case 0x1201:
                case 0x1203:
                case 0x1205:
                    continue;
                }
                tagRICHTYPE *created;
                if (record->leaf == 0x1507)
                    created = FindTypeByCall(typeMap, record->modified);
                else
                    created = CreateEmptyType();
                typeMap->_Insert(TypeMap::value_type(index, created), g_103fa94e);
                if (index != merged)
                    Enter(merged, created);
            } else {
                if (index != merged) {
                    assert(FILE_NAME, 0xd76);
                    __assume(0);
                }
                CreatePrimitive(merged);
            }
        } while ((index = NextMember(&pos)) != ~0u);
    }

    index = SbvNextEx(set, &start);
    if (index != ~0u) {
        tagSBVNEXTPOS pos = start;
        do {
            tagRICHTYPE *type = FindType(index);
            if (type && MergedIndex(index) == index) {
                if (!type->primitive || (conflictingTypeIDs.Get() && SbvTestBit(conflictingTypeIDs.Get(), type->index))) {
                    FillTypeDetails(index);
                    AnnotateIfTypeIsKnownOpen(type);
                }
            }
        } while ((index = NextMember(&pos)) != ~0u);
    }
}
}
