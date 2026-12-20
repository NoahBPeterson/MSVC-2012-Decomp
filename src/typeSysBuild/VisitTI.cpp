// build: ltcg /Ob1
// The type-index mapping visitor: renames one type index through the old-to-new map.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::unordered_map<unsigned long, unsigned long, std::hash<unsigned long>,
                           std::equal_to<unsigned long>,
                           UTCPoolAllocator<0x25, std::pair<unsigned long, unsigned long> > >
    TIMapBase;

// Same spelled-out bucket walk as typeSysInterface/GetType.cpp (this build keeps lower_bound and
// the FNV-1a hash as calls otherwise).
struct TIMap : TIMapBase {
    __forceinline iterator Find(const unsigned long &key)
    {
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

namespace TypeSystem {

enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };

class TIMappingVisitor {
public:
    void VisitTI(unsigned long &ti, TIDependencyFlags flags);
    TIMap *map; // 0x0
};

// @ 0x10131710 open 96% schedule: block order follows the profile in the original (bucket wrap-around and the not-found path out of line, hot path straight); FNV hash and bucket walk spelled out in Find as in GetType.cpp; the rest matches
void TIMappingVisitor::VisitTI(unsigned long &ti, TIDependencyFlags flags)
{
    if (!(flags & FLAG_1)) {
        if (ti >= 0x1000) {
            unsigned long key = ti;
            ti = map->Find(key)->second;
        }
    } else
        ti = 0;
}
}
