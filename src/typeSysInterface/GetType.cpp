// build: ltcg /Ob1
// Looks a type up by id in the module's id-to-type map.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
                           std::equal_to<unsigned int>,
                           UTCPoolAllocator<0x25, std::pair<unsigned int, tagRICHTYPE *> > >
    TypeIdMapBase;

// The original has the whole bucket walk of lower_bound inline in its caller; the library's own
// lower_bound stays a call in this build, so the same walk is spelled out here.
struct TypeIdMap : TypeIdMapBase {
    __forceinline iterator Find(const unsigned &key)
    {
        // std::_Hash_seq over the four bytes of the key (FNV-1a)
        unsigned hash = 2166136261U;
        for (unsigned i = 0; i < sizeof(key); ++i) {
            hash ^= ((const unsigned char *)&key)[i];
            hash *= 16777619U;
        }
        size_type bucket = hash & _Mask;
        if (_Maxidx <= bucket)
            bucket -= (_Mask >> 1) + 1;
        for (_Unchecked_iterator where = _Begin(bucket); where != _End(bucket); ++where)
            if (!((_Mytraits &)*this)(this->_Kfn(*where), key))
                return ((_Mytraits &)*this)(key, this->_Kfn(*where)) ? end() : _Make_iter(where);
        return end();
    }
};

struct tagMOD {
    char field_0[0x3a0];
    TypeIdMap *typeMap; // 0x3a0
};

namespace TypeSystem {

// @ 0x10135190 open 98% regalloc: the original keeps the result in esi, the hash in ebx and the bucket in edi (ours ebx/edi/esi), and moves the bucket wrap-around out of line (profile order); lower_bound and the FNV hash are spelled out in Find because this build keeps them as calls
tagRICHTYPE *__fastcall GetType(tagMOD *mod, unsigned id)
{
    tagRICHTYPE *type = 0;
    TypeIdMap *map = mod->typeMap;
    if (map) {
        TypeIdMap::iterator it = map->Find(id);
        if (it != map->end())
            type = it->second;
    }
    return type;
}
}
