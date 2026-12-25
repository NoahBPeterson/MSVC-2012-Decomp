// build: /EHs-c-
// DataDependence::DD_RuntimeChecks (vect_dd.obj): plans the checks a vectorised loop makes at run time. For each
// group of references with a subscript it notes the base and the range of offsets, and it lists the pairs of
// groups that must not overlap. False (with a diagnostic) when a group cannot be checked.
#include "pool.h"
#include <list>
#include <map>
#include <utility>

struct tagBV;
struct Subscript;
enum tagMEMPOOL { DependencePool = 8 };
enum LUR_ANALYSIS_RESULT { LUR_OK = 0 };

struct tagSYM {
    char field_0[0x20];
    int number;                     // 0x20
};
struct tagDDSortedReferences;
class Tuple;
struct LoopInfo {
    char field_0[0x70];
    Tuple *parent;                  // 0x70
    char field_74[0x30];
    tagDDSortedReferences *references;  // 0xa4
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;             // 0x0c
    char field_d[0x17];
    tagSYM *sym;                    // 0x24
    char field_28[0x14];
    LoopInfo *loop;                 // 0x3c
};
struct tagBV {
    char field_0[4];
    unsigned char pool;             // 0x04
};
struct Coefficient {
    char field_0[0xc];
    Tuple *base;                    // 0x0c
    char field_10[9];
    char level;                     // 0x19
    char field_1a[2];
};
struct SubscriptList {
    Subscript *first;               // 0x00
    char field_4[0x2c];
    unsigned char field_30;         // 0x30
};
struct DependenceInfo {
    char field_0[0x14];
    SubscriptList *subscripts;      // 0x14
};
struct tagDDReference {
    tagDDReference *next;           // 0x00
    int field_4;
    DependenceInfo *info;           // 0x08
    char field_c[0xc];
    int dimensions;                 // 0x18
};
struct tagDDSortedReferences {      // 0x20 bytes; the first two are not used
    tagDDReference *list;           // 0x00
    Tuple *base;                    // 0x04
    tagBV *reads;                   // 0x08
    tagBV *writes;                  // 0x0c
    int field_10;
    int field_14;
    bool written;                   // 0x18
    int field_1c;
};

typedef std::pair<int, int> OffsetRange;
typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> ReferencePair;
typedef std::list<ReferencePair, UTCPoolAllocator<33, ReferencePair> > PairList;
typedef std::map<tagDDSortedReferences *, OffsetRange, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, OffsetRange> > > RangeMap;
typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > > CoefficientMap;
typedef std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, OffsetRange, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, OffsetRange> >, false> > RangeTree;
typedef std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> >, false> > CoefficientTree;

// The first node whose key is not smaller, if that is the key itself.
template <class Tree>
static __forceinline typename Tree::iterator findNode(Tree *tree, tagDDSortedReferences *const &key)
{
    typename Tree::_Nodeptr found = tree->_Myhead;
    typename Tree::_Nodeptr node = found->_Parent;
    while (!node->_Isnil) {
        if (node->_Myval.first < key) {
            node = node->_Right;
        } else {
            found = node;
            node = node->_Left;
        }
    }
    if (found != tree->_Myhead && key < found->_Myval.first)
        found = tree->_Myhead;
    return typename Tree::iterator(found, tree);
}

// Calls in the original. The first four have a body here so that c2 sees that they keep no address: with declarations
// alone the frame is 16 bytes larger, and the second iterator is read again after a store.
namespace std {
template <> __declspec(noinline) RangeTree::iterator RangeTree::find(tagDDSortedReferences *const &key)
{
    return findNode(this, key);
}
template <> __declspec(noinline) CoefficientTree::iterator CoefficientTree::find(tagDDSortedReferences *const &key)
{
    return findNode(this, key);
}
template <> __declspec(noinline) bool
_Tree_const_iterator<_Tree_val<_Tree_simple_types<pair<tagDDSortedReferences *const, OffsetRange> > > >::
    operator==(const _Tree_const_iterator &other) const
{
    return this->_Ptr == other._Ptr;
}
template <> __declspec(noinline) bool
_Tree_const_iterator<_Tree_val<_Tree_simple_types<pair<tagDDSortedReferences *const, Coefficient *> > > >::
    operator==(const _Tree_const_iterator &other) const
{
    return this->_Ptr == other._Ptr;
}
template <> template <> RangeTree::_Pairib RangeTree::insert(pair<tagDDSortedReferences *, OffsetRange> &&);
template <> template <> CoefficientTree::_Pairib
CoefficientTree::insert(pair<tagDDSortedReferences *, Coefficient *> &&);
template <> template <> void PairList::_Insert(PairList::_Unchecked_const_iterator, ReferencePair &&);
}

struct DDRuntimeChecks {
    PairList *pairs;                // 0x00
    RangeMap *ranges;               // 0x04
    CoefficientMap *coefficients;   // 0x08
};

class VectorizerDiagnosticManager {
public:
    void QueueVectorizationDiagnostic(Tuple *, LUR_ANALYSIS_RESULT);
};
extern __declspec(thread) VectorizerDiagnosticManager *tls_f5b0;

class DataDependence {
    static bool DD_RuntimeChecksParseSubscript(Tuple *, Subscript *, int *, Tuple **, char *);
    static bool addSubscript(Tuple *, tagDDSortedReferences *, Subscript *, DDRuntimeChecks *);
public:
    static bool DD_RuntimeChecks(Tuple *, DDRuntimeChecks *);
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned long SbvCount(tagBV *);
bool DD_SomeReferenceAppearsInLoop(Tuple *, tagDDSortedReferences &);
bool DD_ReferenceInLoop(Tuple *, tagDDReference *);
bool VECT_ScalarIsInvariantUserVar(Tuple *, Tuple *);

// The assertion keeps this read apart from the next: the original copies the loop first and tests the parent in memory.
static __forceinline LoopInfo *infoOf(Tuple *loop)
{
    __assume(loop != 0);
    return loop->loop;
}

// Two returns, here and in `exists`: with one, c2 turns the loop round and tests at its end.
static __forceinline bool hasParent(Tuple *loop)
{
    if (infoOf(loop)->parent)
        return true;
    return false;
}

static __forceinline Tuple *outermostLoop(Tuple *loop)
{
    while (hasParent(loop))
        loop = infoOf(loop)->parent;
    return loop;
}

static __forceinline bool exists(tagDDReference *reference)
{
    if (reference)
        return true;
    return false;
}

static __forceinline bool refuse(Tuple *t, int reason)
{
    tls_f5b0->QueueVectorizationDiagnostic(t, (LUR_ANALYSIS_RESULT)reason);
    return false;
}

// Copies the map pointer before the call, as the second lookup of the original does.
template <class Map> static __forceinline typename Map::iterator findIn(Map *map, tagDDSortedReferences *key)
{
    return map->find(key);
}

// Notes the base and the offset of one subscript for its group; false when it contradicts what is known already.
// A function of its own: the variables whose address is taken share their stack slots with those of the caller.
__forceinline bool DataDependence::addSubscript(Tuple *t, tagDDSortedReferences *group, Subscript *first,
                                                DDRuntimeChecks *checks)
{
    int offset = 0;
    Tuple *base = 0;
    char level = 0;
    if (!DD_RuntimeChecksParseSubscript(t, first, &offset, &base, &level))
        return false;
    tagDDSortedReferences *key = group;         // named before the map is read, which is the order of the original
    CoefficientMap *coefficients = checks->coefficients;
    CoefficientMap::iterator known = coefficients->find(key);
    if (known == coefficients->end()) {
        Tuple *variable = base;
        if (variable && !VECT_ScalarIsInvariantUserVar(variable, t))
            return refuse(t, 0x5f);
        Coefficient *coefficient = (Coefficient *)getmem(33, sizeof(Coefficient));
        char depth = level;
        coefficient->base = variable;
        coefficient->level = depth;
        checks->coefficients->insert(std::make_pair(group, coefficient));
    } else {
        Coefficient *coefficient = known->second;
        if (coefficient->base || base) {
            if (!coefficient->base || !base)
                return refuse(t, 0x64);
            if (coefficient->base->sym->number != base->sym->number || coefficient->level != level)
                return refuse(t, 0x63);
        }
    }
    RangeMap::iterator range = findIn(checks->ranges, group);
    if (range == checks->ranges->end()) {
        checks->ranges->insert(std::make_pair(group, std::make_pair(offset, -offset)));
    } else {
        int value = offset;
        if (value > range->second.first)
            range->second.first = value;
        value = -value;
        if (value > range->second.second)
            range->second.second = value;
    }
    return true;
}

// @ 0x10167aa0 forced 0,1,3,4,5,6,7,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,27,35,36,41,8,64,65,42,54,55,43,44,45,46,47,48,49,51,52,53,2,28,29,34,37,39,40,50~,26,56,59,61,62,60,38,63/30,31,32,33,57,58; frame align pad; conv ?DD_RuntimeChecksParseSubscript@DataDependence@@CI_NPAVTuple@@PAUSubscript@@PAHPAPAV2@PAD@Z dead=0; prio _reference$1 42; csplit _i$1; csplit _known$1; corder _references$1 < _i$1
bool DataDependence::DD_RuntimeChecks(Tuple *t, DDRuntimeChecks *checks)
{
    tagDDSortedReferences *references = infoOf(outermostLoop(t))->references;
    if (!references)
        return true;
    // Worth checking only when something is written and there are two different bases.
    bool written = false;
    bool indirect = false;
    tagBV *bases = BvAllocPbv(DependencePool);
    bases->pool = DependencePool;
    for (int i = 2; references[i].base; i++) {
        if (DD_SomeReferenceAppearsInLoop(t, references[i])) {
            if (references[i].written)
                written = true;
            if (references[i].base->kind == 2)
                indirect = true;
            SbvSetBit(bases, references[i].base->sym->number);
        }
    }
    if (!written || !indirect || SbvCount(bases) <= 1)
        return true;
    int count = 0;
    for (int index = 2; references[index].base; index++) {
        tagDDSortedReferences *group = &references[index];
        if (DD_SomeReferenceAppearsInLoop(t, *group)) {
            for (tagDDReference *reference = group->list; exists(reference); reference = reference->next) {
                if (!DD_ReferenceInLoop(t, reference))
                    continue;
                if (reference->dimensions > 1)
                    return refuse(t, 0x5d);
                SubscriptList *subscripts = reference->info->subscripts;
                if (subscripts->field_30)
                    return refuse(t, 0x5e);
                if (!addSubscript(t, group, subscripts->first, checks))
                    return false;
            }
            if (group->written) {
                for (int j = 2; references[j].base; j++) {
                    if (index == j || (j < index && references[j].written))
                        continue;
                    if (DD_SomeReferenceAppearsInLoop(t, references[j]) &&
                        (group->base->kind == 2 || references[j].base->kind == 2)) {
                        checks->pairs->push_back(ReferencePair(group, &references[j]));
                        if (++count > 0x55)
                            return refuse(t, 0x65);
                    }
                }
            }
        }
    }
    return true;
}
