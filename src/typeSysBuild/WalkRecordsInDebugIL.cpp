// build: /Ob1
// Walks the debug IL of a module record by record, giving each one to ProcessILRecord.
#include "pool.h"
#include <unordered_map>
#include <utility>
#include <vector>

struct tagMOD;
struct tagILMAP {
    unsigned limit; // 0x0
    unsigned field_4;
    unsigned field_8;
};
struct tagBV {
    void *head;
    int pool : 8;
    unsigned bitCount : 24;
};
enum INIT_TYPE { INIT_NONE = -1, INIT_F = 15 };

tagBV *__fastcall BvAllocPbv(unsigned pool);

template <unsigned int Pool, class T>
T *__fastcall Allocate();

template <unsigned int Pool, class T, class A1>
T *__fastcall Allocate(A1 &&a1);

namespace TypeSystem {
struct OriginalTR {};

typedef std::vector<OriginalTR, UTCPoolAllocator<0x26, OriginalTR> > OriginalVec;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                           UTCPoolAllocator<0x23, std::pair<unsigned int, unsigned int> > >
    IndexMap;
typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>, std::equal_to<unsigned int>,
                           UTCPoolAllocator<0x24, std::pair<unsigned int, std::pair<int, long> > > >
    SizeMap;

class Builder {
public:
    void WalkRecordsInDebugIL(tagILMAP *, tagMOD *);
    INIT_TYPE ProcessILRecord(tagILMAP *, OriginalVec *, IndexMap *, unsigned int &, SizeMap *, tagBV *, int, int &,
                              int &, int &, tagMOD *);
};

// @ 0x10134440 open 88% frame: the original keeps the pool-0x24 map pointer in the same stack slot as the int 0x11 temp (frame 0x1c, ours 0x20), and adds the +8 field before +4; ours loads +4 first however it is written
void Builder::WalkRecordsInDebugIL(tagILMAP *map, tagMOD *mod)
{
    OriginalVec *originals = Allocate<0x26, OriginalVec>();
    IndexMap *indices = Allocate<0x23, IndexMap>(0x11);
    unsigned int count = 0;
    int a, b, c;
    SizeMap *sizes = Allocate<0x24, SizeMap>();
    tagBV *seen = BvAllocPbv(0x24);
    seen->pool = 0x24;
    a = 0;
    b = 0;
    c = 0;
    while (map->field_4 + map->field_8 > map->limit) {
        INIT_TYPE result = ProcessILRecord(map, originals, indices, count, sizes, seen, 1, a, b, c, mod);
        if (result == INIT_F || result == INIT_NONE)
            break;
    }
}
}
