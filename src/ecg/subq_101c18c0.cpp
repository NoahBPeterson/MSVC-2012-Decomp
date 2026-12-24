// build: ltcg
// @ 0x101c18c0 exact
// std::_Tree erase(const_iterator) for the call graph node/symbol set (ecg.obj).
#include "pool.h"
#include <set>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CallGraphNodeSymbolPair;

class CallGraphNodeSymbolPairLess
{
public:
    bool operator()(const CallGraphNodeSymbolPair &left, const CallGraphNodeSymbolPair &right) const;
};

namespace std {
// The original calls these two instead of inlining them.
typedef _Tree_node<CallGraphNodeSymbolPair, void *> CallGraphNodeSymbolNode;
typedef _Tree_val<_Tree_simple_types<CallGraphNodeSymbolPair> > CallGraphNodeSymbolTreeVal;
template <> __declspec(noinline) CallGraphNodeSymbolNode *CallGraphNodeSymbolTreeVal::_Min(CallGraphNodeSymbolNode *_Pnode)
{
    while (!_Isnil(_Left(_Pnode)))
        _Pnode = _Left(_Pnode);
    return _Pnode;
}
template <> __declspec(noinline) CallGraphNodeSymbolNode *CallGraphNodeSymbolTreeVal::_Max(CallGraphNodeSymbolNode *_Pnode)
{
    while (!_Isnil(_Right(_Pnode)))
        _Pnode = _Right(_Pnode);
    return _Pnode;
}
}

template class std::set<CallGraphNodeSymbolPair, CallGraphNodeSymbolPairLess, UTCPoolAllocator<8, CallGraphNodeSymbolPair> >;
