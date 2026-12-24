// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree member from dpcdbg.obj: std::map insert without hint (_Insert_nohint).
#include "pool.h"
#include <map>
#include <utility>

struct tagSYM;

extern "C" __declspec(dllimport) int __cdecl _mbscmp(const unsigned char *, const unsigned char *);

// Compares UTF-8 names; the body as in p2dpc.obj, so that the link knows it never reads the functor.
class CompareUTFStrings {
public:
    __declspec(noinline) bool operator()(const unsigned char *left, const unsigned char *right);
};

bool CompareUTFStrings::operator()(const unsigned char *left, const unsigned char *right)
{
    return _mbscmp(left, right) < 0;
}

typedef std::map<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> > > SymbolMap;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolMap::value_type> > SymbolTree;

// The original calls the iterator comparisons out of line instead of inlining them.
namespace std {
template <> __declspec(noinline) bool _Tree_const_iterator<SymbolTree>::operator==(
    const _Tree_const_iterator<SymbolTree> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

// @ 0x1023cf00 exact
template class std::map<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> > >;
