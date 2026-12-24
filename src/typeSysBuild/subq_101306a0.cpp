// build: ltcg
// MergeDeclarationToDefinitionMap: folds the declaration -> definition pairs
// into the lookup context's maps, keeping the conflicting type ids in a bit vector.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <unordered_map>
#include <vector>

struct tagMOD;
struct tagBV {
    unsigned field_0;
    unsigned char field_4;
};
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    __forceinline AccessControlled &operator=(T v) { value = v; return *this; }
    T value;
};

namespace TypeSystem {
struct MergedDec2Def {
    unsigned dec;
    unsigned def;
};

typedef std::unordered_map<unsigned, tagRICHTYPE *, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> > > TypeMap;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > MergeMap;
typedef std::vector<MergedDec2Def, UTCPoolAllocator<38, MergedDec2Def> > MergedDec2DefVector;

class LookupContext {
public:
    TypeMap *typeMap;
    MergeMap *mergeMap;
private:
    unsigned short *GetTypeName(unsigned);
    void MergeDeclarationToDefinitionMap(MergedDec2DefVector *, tagMOD *, tagBV *);
};

extern AccessControlled<tagBV *, ValidateNoWorkerWrite> conflictingTypeIDs;
}

enum tagMEMPOOL { MEMPOOL_9 = 9, TypePool = 34 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);

// @ 0x101306a0 forced 0,1,3,4,22,23,2,5,6,7,8,10,11,12,14,16,17,19,20,18,21,15,13,9; lines docs/forced/101306a0.txt
void TypeSystem::LookupContext::MergeDeclarationToDefinitionMap(MergedDec2DefVector *merged, tagMOD *mod, tagBV *bv)
{
    for (unsigned i = 0; i < merged->size(); ++i) {
        MergedDec2Def m = (*merged)[i];
        unsigned def = m.def;
        MergeMap::iterator it = mergeMap->find(m.dec);
        unsigned id = it == mergeMap->end() ? m.dec : it->second;
        if (id == def)
            continue;
        if (id == m.dec) {
            mergeMap->insert(MergeMap::value_type(m.dec, def));
            continue;
        }
        TypeMap::iterator t = typeMap->find(id);
        tagRICHTYPE *type = t != typeMap->end() ? t->second : 0;
        if (!type || type->kind == 1)
            continue;
        tagBV *bits = conflictingTypeIDs.value;
        if (!bits) {
            bits = BvAllocPbv(TypePool);
            bits->field_4 = (unsigned char)TypePool;
            conflictingTypeIDs = bits;
        }
        if (!SbvTestBit(bits, type->id)) {
            SbvSetBit(bits, type->id);
            GetTypeName(id);        // for a message that this build does not print
        }
        TypeMap::iterator u = typeMap->find(m.def);
        tagRICHTYPE *existing = u != typeMap->end() ? u->second : 0;
        if (existing)
            SbvClrBit(bv, def);
        else
            typeMap->insert(TypeMap::value_type(def, type));
    }
}
