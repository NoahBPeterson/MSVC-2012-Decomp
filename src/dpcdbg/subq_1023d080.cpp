// build: ltcg
// @ 0x1023d080 forced frame align pad
// std::set<BytecodeRange, ...>::_Insert_nohint from dpcdbg.obj.
// _Nil_obj is the empty _Nil the insert helper is called with; it has no public
// name, so it is spelled with the address of the original's byte (0x103fa954).
#define _HAS_EXCEPTIONS 0
#define _Nil_obj g_103fa954
#include "pool.h"
#include <set>

namespace DebugInfoClasses {
struct BytecodeRange { unsigned int a, b; bool operator<(const BytecodeRange &) const; };

// A call in the original; its body is here so that the whole-program build knows
// it writes nothing (the tree's head stays in a register across it).
inline __declspec(noinline) bool BytecodeRange::operator<(const BytecodeRange &o) const
{
    if (a != o.a) return a < o.a;
    return b < o.b;
}
}

typedef std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> > RangeSet;
typedef std::_Tree_val<std::_Tree_simple_types<DebugInfoClasses::BytecodeRange> > RangeTree;

namespace std {

// The iterator comparison is a call in the original, under the name of the
// instantiation it was folded with; its body is in the file so that the
// whole-program build knows it leaves the tree alone.
template<> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template<> __forceinline bool _Tree_const_iterator<RangeTree>::operator==(
    const _Tree_const_iterator<RangeTree> &_Right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)_Right);
}

}

template class std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> >;
