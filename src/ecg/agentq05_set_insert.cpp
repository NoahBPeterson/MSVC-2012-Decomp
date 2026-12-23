// @ 0x100fcfc0 exact
// Library set members from ecg.obj.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa8fa), which is what the comparison knows it by.
#define _Nil_obj g_103fa8fa
// build: ltcg
#include "pool.h"
#include <set>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &, const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};
template class std::set<std::pair<tagCALLGRAPHNODE *, tagSYMBOL *>, CallGraphNodeSymbolPairLess,
    UTCPoolAllocator<8, std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> > >;
