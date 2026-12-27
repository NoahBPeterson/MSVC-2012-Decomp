// Instantiations of templates that the original's linker folded into others with the same code: it kept one function for
// all of them, and that one has its marker elsewhere. The files that use these only declare them.
#include <deque>
#include <list>
#include <map>
#include <new>
#include <set>
#include <vector>
#include "pool.h"

char *getmem(unsigned pool, unsigned size);

template <int Pool, class T> T *Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

struct tagCALLGRAPHNODE;
struct tagILTREE;
struct tagNODE;
struct tagSYM;
struct tagSYMBOL;
struct DEFRANGESYMHLSL;
struct HLSLCodeSegLoc;
class Tuple;
namespace DebugInfoClasses { struct BytecodeRange { unsigned from, to; }; }
namespace InterProceduralRestrictAnalysis { class GlobalSideEffectNode; class RestrictToRestrictDependencyEdge; }
namespace OptDbg { class BinaryAnnotationEmitter; }
namespace TypeSystem { class TRP; struct Vftable; struct VftableSlot; struct MergedDec2Def; }
using namespace DebugInfoClasses;
using namespace InterProceduralRestrictAnalysis;
using namespace TypeSystem;

typedef std::map<tagSYMBOL *, tagSYM *, std::less<tagSYMBOL *>, UTCPoolAllocator<0, std::pair<tagSYMBOL *, tagSYM *> > > SymMap;
typedef std::multimap<tagSYM *, tagSYMBOL *, std::less<tagSYM *>, UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> > > SymbolMap;
typedef std::map<Tuple *, HLSLCodeSegLoc *, std::less<Tuple *>, UTCPoolAllocator<0, std::pair<Tuple *, HLSLCodeSegLoc *> > > LocMap;
typedef std::set<BytecodeRange, std::less<BytecodeRange>, UTCPoolAllocator<8, BytecodeRange> > RangeSet;
typedef std::list<tagCALLGRAPHNODE *, UTCPoolAllocator<8, tagCALLGRAPHNODE *> > NodeList;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRanges;
typedef std::vector<Vftable *, UTCPoolAllocator<34, Vftable *> > Vftables;
typedef std::vector<VftableSlot *, UTCPoolAllocator<34, VftableSlot *> > VftableSlots;
typedef std::vector<MergedDec2Def, UTCPoolAllocator<38, MergedDec2Def> > MergedDefs;
typedef std::vector<RestrictToRestrictDependencyEdge *, UTCPoolAllocator<45, RestrictToRestrictDependencyEdge *> > Edges;

template SymMap *Allocate<0, SymMap>();                         // 0x10226870
template SymbolMap *Allocate<0, SymbolMap>();
template RangeSet *Allocate<8, RangeSet>();                     // 0x1023c700
template NodeList *Allocate<8, NodeList>();                     // 0x1018e5e0
template DefRanges *Allocate<8, DefRanges>();                   // 0x10226780
template Vftables *Allocate<34, Vftables>();                    // 0x10134df0
template VftableSlots *Allocate<34, VftableSlots>();
template MergedDefs *Allocate<38, MergedDefs>();                // 0x10135510
template Edges *Allocate<45, Edges>();                          // 0x10137410

template <class Map> struct TreeOf;
template <class K, class V, class L, class A> struct TreeOf<std::map<K, V, L, A> > {
    typedef std::_Tree<std::_Tmap_traits<K, V, L, A, false> > type;
};
typedef TreeOf<SymMap>::type SymTree;
typedef TreeOf<LocMap>::type LocTree;
template std::pair<SymTree::iterator, bool> SymTree::insert(std::pair<tagSYMBOL *, tagSYM *> &&);                 // 0x10229360
template std::pair<LocTree::iterator, bool> LocTree::insert(std::pair<Tuple *, HLSLCodeSegLoc *> &&);

template class std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<TRP *> > >;      // 0x1004ebb0, 0x10054050
template class std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Vftable *> > >;
template class std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<GlobalSideEffectNode *> > >;

template class std::vector<unsigned, UTCPoolAllocator<38, unsigned> >;                          // _Tidy: 0x1014eba0
template class std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> >;                 // 0x101669f0
template class std::vector<tagSYMBOL *, std::allocator<tagSYMBOL *> >;                          // 0x101bebb0, push_back: 0x10240d20
template class std::deque<tagNODE *, UTCPoolAllocator<28, tagNODE *> >;                         // _Xlen: 0x101f1fc0
template class std::vector<tagILTREE *, UTCPoolAllocator<28, tagILTREE *> >;                    // 0x101e70e0, empty: 0x101379d0
template class std::vector<RestrictToRestrictDependencyEdge *, UTCPoolAllocator<45, RestrictToRestrictDependencyEdge *> >;
template class std::vector<BytecodeRange *, UTCPoolAllocator<8, BytecodeRange *> >;             // push_back: 0x10240d80
template class std::vector<OptDbg::BinaryAnnotationEmitter *, UTCPoolAllocator<8, OptDbg::BinaryAnnotationEmitter *> >;
