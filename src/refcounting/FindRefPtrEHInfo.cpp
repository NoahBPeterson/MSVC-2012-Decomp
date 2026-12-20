// build: /Ob1 /EHs-c-
#include "pool.h"
#include <map>

struct tagBLOCK;
struct tagBV;
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[10];
    union { Tuple *prev; Tuple *definition; };
    char field_1c[8];
    unsigned short number;
    char field_26[6];
    tagBLOCK *block;
    Tuple *src, *dst;
    static int NumberTuplesInRange(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *end;
    char field_24[0x7c];
    tagBV *postDominators;
    unsigned field_a4;
    tagBV *reachingBlocks;
    char field_ac[12];
    unsigned long number;
};
struct FlowGraph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};
struct Module {
    char field_0[0x398];
    unsigned char flags;
};
extern __declspec(thread) Module *tls_850;
extern __declspec(thread) int tls_dcf4, tls_1073c;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoWinRTOpts;
unsigned char FbvTestBit(tagBV *, unsigned long);
void SsaOptimize(tagFUNC *, int, int, int);
void SsaOptimizeEnd(tagFUNC *);
void SsaPrunePhis(tagFUNC *);
enum tagMEMPOOL { LifetimePool = 8 };
void freemem(tagMEMPOOL);

struct PushList { PushList *next; Tuple *instr; };
struct RefLifetimeInfo { char field_0[0x14]; PushList *pushes; char field_18[0xc]; };
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
// These library members have separate bodies in refcounting.obj.
typedef std::_Tree_alloc<false, std::_Tree_base_types<std::pair<const int, RefLifetimeInfo *>,
    LifetimeAllocator> > LifetimeTreeAlloc;
typedef std::_Tree<std::_Tmap_traits<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator, false> > LifetimeTree;
template<> LifetimeTreeAlloc::_Tree_alloc(const LifetimeAllocator &);
template<> void LifetimeTree::_Tidy();
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class RefLifetimeInfoArray {
    LifetimeMap entries;
public:
    RefLifetimeInfo *AddRefLifetime(int);
    RefLifetimeInfo *Get(int id) { return entries[id]; }
};
class RefCounting {
    RefLifetimeInfoArray lifetimes;
    bool field_8;
    int lifetimeCount;
    bool field_10;
    bool CanCreateLifetime(Tuple *);
    void CreateRefLifetime(Tuple *, Tuple *);
    void FindRefPtrLifetimes(tagFUNC *);
    void FindRefPtrEHInfo(tagFUNC *);
    int GetLifetimeFromPushState(Tuple *);
    bool FixupLifetimes(tagFUNC *);
    void PropagateRefLifetimes(tagFUNC *);
    void PropagateRefLifetimesBB(tagFUNC *, tagBLOCK *);
    Tuple *DefinedByRefBirth(Tuple *);
    static void RemoveEHFromRefInstr(tagFUNC *, Tuple *);
public:
    RefCounting();
    Tuple *RemoveRefInstr(tagFUNC *, Tuple *);
    bool BuildRefPtrLifetimes(tagFUNC *);
};
class RefCountingOpt : public RefCounting {
    bool NumberInstrsPerBlock(tagFUNC *);
    bool Instr1PostDominatesInstr2(Tuple *, Tuple *);
    bool Instr1ReachesInstr2(Tuple *, Tuple *);
public:
    static bool IsEnabled();
    void OptimizeLifetimes(tagFUNC *);
};

// @ 0x1004ece0 layout
void RefCounting::FindRefPtrEHInfo(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->opcode != 0x579)
            continue;
        int id = GetLifetimeFromPushState(t);
        if (!id)
            continue;
        PushList *node = (PushList *)getmem(LifetimePool, sizeof(PushList));
        node->instr = t;
        node->next = lifetimes.Get(id)->pushes;
        lifetimes.Get(id)->pushes = node;
    }
}
