// @ 0x100fd0b0 forced 0,1,3,2
#include <intrin.h>
#include <utility>
#include "cg.h"

typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CallGraphNodeSymbolPair;

class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const CallGraphNodeSymbolPair &, const CallGraphNodeSymbolPair &) const;
};

static __forceinline unsigned IndexOf(tagCALLGRAPHNODE *n)
{
    __assume(n != 0);
    return n->index;
}

bool CallGraphNodeSymbolPairLess::operator()(const CallGraphNodeSymbolPair &left,
    const CallGraphNodeSymbolPair &right) const
{
    tagCALLGRAPHNODE *rightNode = right.first;
    tagCALLGRAPHNODE *leftNode = left.first;
    unsigned leftIndex = IndexOf(leftNode), rightIndex = IndexOf(rightNode);
    if (leftIndex < rightIndex) {
        // The barrier keeps the branch, which would become a setb; the assertion decides the registers.
        __assume(leftIndex < rightIndex);
        _ReadWriteBarrier();
        return true;
    }
    return false;
}
