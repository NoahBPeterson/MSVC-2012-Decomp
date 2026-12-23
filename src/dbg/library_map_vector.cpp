// build: ltcg
// Map from tagSYMBOL to a vector of offsets, from dbg.obj.
#include <map>
#include <vector>
#include "pool.h"

struct tagSYMBOL;
typedef std::vector<unsigned long, std::allocator<unsigned long> > SymVec;
typedef std::map<tagSYMBOL *, SymVec, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymVec> > > SymMap;
template <> __declspec(noinline) void SymVec::_Tidy();

// @ 0x101be770 exact
// @ 0x101beba0 forced inline ??_G?$pair@QAUtagSYMBOL@@V?$vector@KV?$allocator@K@std@@@std@@@std@@QAEPAXI@Z no
template class std::vector<unsigned long, std::allocator<unsigned long> >;
template class std::map<tagSYMBOL *, SymVec, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymVec> > >;
