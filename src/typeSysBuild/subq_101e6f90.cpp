// WalkRecordsInPCHIL from typeSysBuild.obj: walks the records of a PCH IL block,
// one ProcessILRecord per record, until count records were handled.
#include "bitvector.h"
#include "pool.h"
#include <vector>
#include <unordered_map>

struct tagMOD;
struct tagILMAP {
    unsigned char *cursor, *base;
    unsigned length;
};
enum INIT_TYPE { INIT_B = 0xb };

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
    void WalkRecordsInPCHIL(tagILMAP *, Records *, TypeMap *, unsigned &, VftableMap *,
                            tagBV *, int &, int &, int &, tagMOD *, unsigned);
};

// @ 0x101e6f90 exact
void Builder::WalkRecordsInPCHIL(tagILMAP *map, Records *records, TypeMap *types,
    unsigned &index, VftableMap *vftables, tagBV *seen, int &state1, int &state2,
    int &state3, tagMOD *module, unsigned count)
{
    while (count)
        if (ProcessILRecord(map, records, types, index, vftables, seen, 0,
                state1, state2, state3, module) == INIT_B)
            --count;
}
}
