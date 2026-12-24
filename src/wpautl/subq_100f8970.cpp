// build: ltcg
// @ 0x100f8970 forced 0,2,5,6,7,21,23,24,1/3,4,8,9,10,11,12,13,14,15,16,17,18,19,20,22; inline ??F?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@@std@@@std@@@std@@QAEAAV01@XZ#1 no
// Library tree member from wpautl.obj: _Tree<...WARNING_TABLE...>::_Insert_hint<const value_type &, _Nil>.
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <xmemory>

// "map/set<T> too long": the original's merged string, named by its address.
extern const char g_1002793c[];
#define _Xlength_error(x) _Xlength_error((const char *)g_1002793c)
#include <map>
#undef _Xlength_error
#include <stdlib.h>
#include <utility>
#include <intrin.h>

extern const char g_1002793c[] = "map/set<T> too long";

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
typedef std::pair<tagMOD *const, WARNING_TABLE> WarningEntry;
typedef std::_Tree_node<WarningEntry, void *> WarningNode;
typedef std::_Tree_val<std::_Tree_simple_types<WarningEntry> > WarningTreeVal;

// Pool 48 is the ordinary heap: its nodes are freed one by one.
template<>
inline void UTCPoolAllocator<48, WarningNode>::deallocate(WarningNode *node, size_type) const
{
    free(node);
}

// The original calls both of these out of line, under the names of the instantiations they were folded with
// (less<unsigned int> and the string iterator's operator==).
namespace std {
template <> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &left, const unsigned int &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &right) const
{
    return this->_Ptr == right._Ptr;
}

template <> __forceinline bool less<tagMOD *>::operator()(tagMOD *const &left, tagMOD *const &right) const
{
    return ((const less<unsigned int> *)this)->operator()((const unsigned int &)left, (const unsigned int &)right);
}

template <> __forceinline bool _Tree_const_iterator<WarningTreeVal>::operator==(
    const _Tree_const_iterator<WarningTreeVal> &right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)right);
}
}

typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> > WarningTree;

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >;

void InsertHintConst(WarningMap &m, WarningMap::const_iterator where, const WarningMap::value_type &v)
{
    m.insert(where, v);
}
