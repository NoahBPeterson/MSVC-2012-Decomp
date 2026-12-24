// build: ltcg
// @ 0x1023d140 forced frame align pad
// std::_Tree<_Tset_traits<TupleBytecodeInfo, less, UTCPoolAllocator<8, ...>,
// false>>::_Insert_nohint<TupleBytecodeInfo &&, _Nil> from dpcdbg.obj.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <set>
#include <utility>

namespace DebugInfoClasses {
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo {
        unsigned int a, b, c;
        bool operator<(const TupleBytecodeInfo &) const;
    };
};

// A call in the original; its body is here so that the whole-program build knows
// it writes nothing (the tree's head stays in a register across it).
inline __declspec(noinline) bool CDPCDbgInfoGenerator::TupleBytecodeInfo::operator<(
    const TupleBytecodeInfo &o) const
{
    if (a == o.a) {
        if (b == o.b)
            return c < o.c;
        return b < o.b;
    }
    return a < o.a;
}
}

typedef DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo Tbi;
typedef std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> > TbiSet;
typedef std::_Tree_val<std::_Tree_simple_types<Tbi> > TbiTree;

namespace std {

// The iterator comparison is a call in the original, under the name of the
// instantiation it was folded with; its body is in the file so that the
// whole-program build knows it leaves the tree alone.
template<> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template<> __forceinline bool _Tree_const_iterator<TbiTree>::operator==(
    const _Tree_const_iterator<TbiTree> &_Right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)_Right);
}

}

// Instantiates _Insert_nohint through the rvalue insert, as in the original.
void TbiInsert(TbiSet &_Set, Tbi &_Val)
{
    _Set.insert(std::move(_Val));
}

template class std::set<Tbi, std::less<Tbi>, UTCPoolAllocator<8, Tbi> >;
