// @ 0x1023cea0 exact
// build: ltcg /D_HAS_EXCEPTIONS=0
// std::multimap insert without hint (_Insert_nohint) for tagSYM * to tagSYMBOL *, from dpcdbg.obj. The
// only caller passes _Leftish == false, which the link folds into the function.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYM;
struct tagSYMBOL;

typedef std::multimap<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> > > SymbolMap;

namespace std {
// A call of its own in the original.
template <> __declspec(noinline) bool less<tagSYM *>::operator()(
    tagSYM *const &left, tagSYM *const &right) const
{
    return left < right;
}
}

void InsertSymbol(SymbolMap &map, SymbolMap::value_type &value)
{
    map.insert(value);
}
