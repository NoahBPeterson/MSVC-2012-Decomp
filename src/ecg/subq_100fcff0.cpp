// build: ltcg
// @ 0x100fcff0 forced 0,1,2,4,5,6,7,8,9,14,3,10,11,12,13
// Library set member from ecg.obj: _Tree<_Tset_traits<pair<tagCALLGRAPHNODE *, tagSYMBOL *>, ...> >::_Insert_nohint.
// The comparator, and the iterators' operator==, are calls in the original.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa8fa), which is what the comparison knows it by.
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "cg.h"
#include "pool.h"
#include <set>

typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CallGraphNodeSymbolPair;
class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const CallGraphNodeSymbolPair &, const CallGraphNodeSymbolPair &) const;
};
static __forceinline unsigned IndexOf(const tagCALLGRAPHNODE *n) { __assume(n != 0); return n->index; }
__declspec(noinline) bool CallGraphNodeSymbolPairLess::operator()(const CallGraphNodeSymbolPair &left,
    const CallGraphNodeSymbolPair &right) const
{
    if (IndexOf(left.first) < IndexOf(right.first)) return true;
    return false;
}

typedef std::_Tree_val<std::_Tree_simple_types<CallGraphNodeSymbolPair> > CgTreeVal;
namespace std {
template<> __declspec(noinline) bool _Tree_const_iterator<CgTreeVal>::operator==(const _Tree_const_iterator<CgTreeVal> &) const;
}

template class std::set<CallGraphNodeSymbolPair, CallGraphNodeSymbolPairLess, UTCPoolAllocator<8, CallGraphNodeSymbolPair> >;
