// DebugInfoClasses DPC debug-info lookups: std::map finds with the pool allocator (dpcdbg.obj).
#include "pool.h"
#include "sym.h"
#include <utility>
#include <functional>
#include <vector>

extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;

// LocalSymInfo holds the debug range list of a local symbol (see local_sym_info.cpp).
struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
};

struct DATASYMHLSL;
struct HLSLCodeSegLoc;
// Compares UTF-8 names; its call operator is defined elsewhere (0x1022a9e0).
class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};

// The compiler's own <xtree> defines the iterator operators inline, and this build then inlines them at the
// call sites, while the original calls them out of line. These declarations of the same classes shape the
// identical mangled names but leave find and the operators undefined, so the calls stay calls. Only the
// names and the tree layout matter; nothing here runs beyond end() and operator->.
namespace std {

template<class _Vt> struct _Tree_simple_types {
    typedef _Vt value_type;
};

template<class _Ty> class _Tree_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    void *_Myhead;
    unsigned _Mysize;
};

template<class _Mytree> class _Tree_const_iterator {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef typename _Mytree::value_type value_type;
    _Tree_const_iterator() {}
    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Ptr = _Pnode; }                          // unchecked iterators do not adopt the tree
    bool operator==(const _Myiter &) const;
    bool operator!=(const _Myiter &) const;
    value_type *operator->() const
        { return (value_type *)((char *)_Ptr + 0x10); }     // the value pair sits at node + 0x10
    _Nodeptr _Ptr;
};

template<class _Mytree> class _Tree_iterator : public _Tree_const_iterator<_Mytree> {
public:
    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Tree_const_iterator<_Mytree>(_Pnode, _Plist)
        {
        }
};

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
};

template<class _Traits> class _Tree : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Myt;
    typedef _Tree_iterator<_Myt> iterator;
    typedef _Tree_const_iterator<_Myt> const_iterator;
    iterator find(const typename _Traits::key_type &);
    iterator end()
        {
        iterator it(_Myhead, this);
        return it;
        }
};

} // namespace std

// The maps are allocated objects; these classes keep pointers to them.
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > SymTagMap;
typedef std::_Tree<std::_Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
                 UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> >, false> > LocalSymMap;
typedef std::_Tree<std::_Tmap_traits<const unsigned char *, const DATASYMHLSL *, CompareUTFStrings,
                 UTCPoolAllocator<8, std::pair<const unsigned char *, const DATASYMHLSL *> >, false> > GlobalSymMap;
typedef std::_Tree<std::_Tmap_traits<const unsigned char *, tagSYM *, CompareUTFStrings,
                 UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> >, false> > GroupSharedMap;

class TupleToHLSLCodeSegLocMap {
public:
    const HLSLCodeSegLoc *GetTupleHLSLCodeLoc(Tuple *tuple);
    char filler[0x10];
    SymTagMap *field_10;                            // tuple address -> HLSL code segment location
};

class GroupSharedSymMap {
public:
    tagSYM *FindGroupSharedSym(unsigned char *name);
    GroupSharedMap *field_0;                        // shared group symbols by UTF name
};

namespace DebugInfoClasses {

class HLSLDbgInfo {
public:
    const LocalSymInfo *GetLocalSymInfo(const unsigned char *name);
    const DATASYMHLSL *GetGlobalSymInfo(const unsigned char *name);
    char filler[0x20];
    LocalSymMap *field_20;                          // local symbols by UTF name
    GlobalSymMap *field_24;                         // global symbols by UTF name
};

class CDPCDbgInfoGenerator {
public:
    char filler[0x4c];
    SymTagMap *field_4c;
    char filler2[0xc];
    char *field_5c;                                 // the generated symbol name buffer
    unsigned field_60;                              // its capacity in bytes
private:
    bool SymTagMappingExists(unsigned symTag);
    const char *GetSymName(tagSYM *sym);
};

} // namespace DebugInfoClasses

// Is a mapping recorded for the symbol tag?
// @ 0x102404c0 exact
bool DebugInfoClasses::CDPCDbgInfoGenerator::SymTagMappingExists(unsigned symTag)
{
    return field_4c->find(symTag) != field_4c->end();
}

// The code-segment location recorded for a tuple, by its address, and nothing when there is none.
// @ 0x1023fab0 open frame: only the end() temporary's slot differs, a second local at [ebp-8]; the original gives it the dead argument's home [ebp+8], where the build still counts the argument as live
const HLSLCodeSegLoc *TupleToHLSLCodeSegLocMap::GetTupleHLSLCodeLoc(Tuple *tuple)
{
    SymTagMap *m = field_10;
    SymTagMap::iterator it = m->find((unsigned &)tuple);    // the key is the tuple's address as unsigned
    return it == m->end() ? 0 : (const HLSLCodeSegLoc *)it->second; // the map stores the location as long
}

// The symbol a group-shared variable is known by, and nothing when there is none.
// @ 0x1023e700 open regalloc: the original keeps this in edi and the found node in esi, and gives the end() temporary the dead argument's home [ebp+8]; the build keeps this in esi, reloads the node from [ebp-4] and takes a second local for the temporary
tagSYM *GroupSharedSymMap::FindGroupSharedSym(unsigned char *name)
{
    GroupSharedMap::const_iterator it = field_0->find(name);
    if (it != field_0->end())
        return it->second;
    return 0;
}

// The debug info of a local symbol, by name, and nothing when there is none.
// @ 0x1023fa00 open regalloc: the original keeps this in edi and the found node in esi, and gives the end() temporary the dead argument's home [ebp+8]; the build keeps this in esi, reloads the node from [ebp-4] and takes a second local for the temporary
const LocalSymInfo *DebugInfoClasses::HLSLDbgInfo::GetLocalSymInfo(const unsigned char *name)
{
    LocalSymMap::const_iterator it = field_20->find(name);
    if (it == field_20->end())
        return 0;
    return &it->second;
}

// The debug info of a global symbol, by name, and nothing when there is none.
// @ 0x1023f9b0 open regalloc: the original keeps this in edi and the found node in esi, and gives the end() temporary the dead argument's home [ebp+8]; the build keeps this in esi, reloads the node from [ebp-4] and takes a second local for the temporary
const DATASYMHLSL *DebugInfoClasses::HLSLDbgInfo::GetGlobalSymInfo(const unsigned char *name)
{
    GlobalSymMap::const_iterator it = field_24->find(name);
    if (it == field_24->end())
        return 0;
    return it->second;
}

// The name made for a symbol in the generator's buffer, "v" and its number. The buffer is grown four
// times over, and the name made again, until it fits.
// @ 0x1023fa50 exact
const char *DebugInfoClasses::CDPCDbgInfoGenerator::GetSymName(tagSYM *sym)
{
    if (sprintf_s(field_5c, field_60, "%s%u", "v", sym->field_20) == -1) {
        do {
            field_60 <<= 2;                         // the capacity counts bytes, grow by four
            field_5c = getmem(8, field_60);
        } while (sprintf_s(field_5c, field_60, "%s%u", "v", sym->field_20) == -1);
    }
    return field_5c;
}
