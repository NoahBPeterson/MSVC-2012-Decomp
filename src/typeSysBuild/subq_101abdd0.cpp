// typeSysBuild.obj: TypeSystem::ILTRP::New, the factory that fills a fresh ILTRP.
#include "pool.h"
#include <vector>
#include <unordered_map>
#include <utility>

struct tagBV;
struct tagMOD;

namespace TypeSystem {
struct OriginalTR;
class ILTRP;
}

template<int Pool, class T> T *Allocate();   // 0x101abe10, kept out of line

namespace TypeSystem {
class ILTRP {
public:
    char field_0[4];
    void *field_4;
    void *field_8;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    int field_20;
    int field_24;

    __forceinline ILTRP(std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > *types,
        std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
            std::equal_to<unsigned int>,
            UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *map,
        tagBV *bv, int a, int b, tagMOD *mod) : field_4(0), field_8(bv), field_c(0), field_14(types), field_18(map), field_1c(mod), field_20(a), field_24(b) { }
    static ILTRP *__fastcall New(
        std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > *,
        std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
            std::equal_to<unsigned int>,
            UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *,
        tagBV *, int, int, tagMOD *);
};
}

// @ 0x101abdd0 forced reg t183 edx; reg t184 eax; reg t185 edx; reg t186 ecx; reg _types$1 edi; reg _map$1 esi; reg _p$1 ebx
TypeSystem::ILTRP *__fastcall TypeSystem::ILTRP::New(
    std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > *types,
    std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
        std::equal_to<unsigned int>,
        UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > *map,
    tagBV *bv, int a, int b, tagMOD *mod)
{
    ILTRP *p = Allocate<36, ILTRP>();
    __assume(p != 0);
    return new (p) ILTRP(types, map, bv, a, b, mod);
}
