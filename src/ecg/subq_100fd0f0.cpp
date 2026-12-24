// build: ltcg
// @ 0x100fd0f0 forced 0,2,4,5,6,3,9,21,22,10,11,16,20,7,8,15,17,18,19,12,14,13/1
// Library tree member from ecg.obj: _Tree::_Insert_at for the call graph node/symbol set.
#include "pool.h"
#include <set>
#include <utility>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;

class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &,
                    const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

template class std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > >;

