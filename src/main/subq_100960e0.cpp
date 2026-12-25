// build: ltcg
// @ 0x100960e0 forced 0,4,8,11,12,13,14,15,3,25,16,2,9,10,7,5,6,1,17/18,19,20,21,22,23,24; inline ??R?$less@PAUtagSYMBOL@@@std@@QBE_NABQAUtagSYMBOL@@0@Z#7 no; inline ??R?$less@PAUtagSYMBOL@@@std@@QBE_NABQAUtagSYMBOL@@0@Z#8 no; inline ??R?$less@PAUtagSYMBOL@@@std@@QBE_NABQAUtagSYMBOL@@0@Z#11 no; inline ??R?$less@PAUtagSYMBOL@@@std@@QBE_NABQAUtagSYMBOL@@0@Z#12 no; inline ??8?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@@std@@@std@@@std@@@std@@QBE_NABV01@@Z#6 no
// std::_Tree::_Insert_hint for the symbol timing map (main.obj).
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>
#include <stdlib.h>

struct tagSYMBOL;
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };
typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> TimeSpan;
typedef std::_Tree_node<std::pair<tagSYMBOL *const, TimeSpan>, void *> TimingNode;

// Pool 48 is the ordinary heap: its nodes are freed one by one.
template<>
inline void UTCPoolAllocator<48, TimingNode>::deallocate(TimingNode *node, size_type) const
{
    free(node);
}

typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagSYMBOL *const, TimeSpan> > > TimingVal;
typedef std::_Tree_unchecked_const_iterator<TimingVal, std::_Iterator_base0> TimingPosition;

// The original stores the null of the default-constructed _Next, although nothing reads it before the next store. c2 keeps
// such a store when the iterator's address goes to a function, also from a branch it later folds away. This check on the
// iterator's tree is a guess that does it; for the null tree given below it leaves no code and no call.
void RegisterPosition(const TimingVal *tree, const TimingPosition *position);
static __forceinline void Adopt(const TimingVal *tree, const TimingPosition *position)
{
    if (tree)
        RegisterPosition(tree, position);
}

namespace std {

template<>
inline TimingPosition::_Tree_unchecked_const_iterator() : _Ptr(0)
{
    Adopt(0, this);
}

// The original link folded our calls into these, so the names have to exist.
template class _String_const_iterator<_String_val<_Simple_types<char> > >;
template struct less<unsigned int>;

}

template class std::map<tagSYMBOL *, TimeSpan, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, TimeSpan> > >;
