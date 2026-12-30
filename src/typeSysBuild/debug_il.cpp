#include "bitvector.h"
#include "pool.h"
#include <vector>
#include <unordered_map>
struct tagMOD;
struct tagILMAP {
    unsigned char *cursor, *base;
    unsigned length;
};
enum INIT_TYPE { EndRecords = 15, InvalidRecord = -1 };
enum tagMEMPOOL { RecordPool = 36 };
tagBV *BvAllocPbv(tagMEMPOOL);
template<int Pool, class T> T *Allocate();
template<int Pool, class T, class Arg> T *Allocate(Arg &&);
namespace TypeSystem {
struct OriginalTR;
typedef std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > Records;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<35, std::pair<unsigned, unsigned> > > TypeMap;
typedef std::unordered_map<unsigned, std::pair<int, long>, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<36, std::pair<unsigned, std::pair<int, long> > > > VftableMap;
class Builder {
public:
    INIT_TYPE ProcessILRecord(tagILMAP *, Records *, TypeMap *, unsigned &, VftableMap *,
                              tagBV *, int, int &, int &, int &, tagMOD *);
    void WalkRecordsInDebugIL(tagILMAP *, tagMOD *);
};

// @ 0x10134440 forced swap 2; swap 3
void Builder::WalkRecordsInDebugIL(tagILMAP *map, tagMOD *module)
{
    Records *records = Allocate<38, Records>();
    // The initial bucket count and the later vftable map occupy the same word.
    union { int buckets; VftableMap *volatile vftables; };
    buckets = 17;
    TypeMap *types = Allocate<35, TypeMap>(std::move(buckets));
    unsigned index = 0;
    vftables = Allocate<36, VftableMap>();
    tagBV *seen = BvAllocPbv(RecordPool);
    seen->pool = RecordPool;
    int state1 = 0, state2 = 0, state3 = 0;
    while (map->length + map->base > map->cursor) {
        INIT_TYPE kind = ProcessILRecord(map, records, types, index, vftables, seen, 1,
                                         state1, state2, state3, module);
        if (kind == EndRecords || kind == InvalidRecord)
            break;
    }
}
}
