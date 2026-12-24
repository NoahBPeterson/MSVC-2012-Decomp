// build: /Ob1 /EHs-c-
#include "pool.h"
#include "accessors.h"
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

struct RefLifetimeInfo { char field_0[0x24]; };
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

// @ 0x1004e8f0 forced conv ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@$$CBHPAURefLifetimeInfo@@@std@@V?$UTCPoolAllocator@$07U?$pair@HPAURefLifetimeInfo@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07U?$pair@HPAURefLifetimeInfo@@@std@@@@@Z dead=1
RefCounting::RefCounting() : field_8(false), lifetimeCount(0), field_10(false)
{
}

// @ 0x1004ecb0 exact
RefLifetimeInfo *RefLifetimeInfoArray::AddRefLifetime(int id)
{
    RefLifetimeInfo *info = (RefLifetimeInfo *)getmem(LifetimePool, sizeof(RefLifetimeInfo));
    entries[id] = info;
    return info;
}

// @ 0x1004e810 exact
void RefOptimizeLifetimes(tagFUNC *func)
{
    freemem(LifetimePool);
    {
        RefCountingOpt opt;
        opt.OptimizeLifetimes(func);
    }
    freemem(LifetimePool);
}

// @ 0x100ba600 forced 0,1,5,2,3,4; speed off
bool RefCountingOpt::IsEnabled()
{
    return tls_dcf4 && (tls_850->flags & 8) && !NoWinRTOpts.value && !tls_1073c;
}

// @ 0x1004eab0 forced 0,3,4,1,2
bool RefCounting::CanCreateLifetime(Tuple *operand)
{
    return operand->kind == 2 || operand->kind == 3;
}

// @ 0x10194c20 forced 0,3,1,2,4,6,7,5; reg end eax
bool RefCountingOpt::NumberInstrsPerBlock(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *end = block->end;
        if (Tuple::NumberTuplesInRange(block->first, end->prev) < 0)
            return false;
    }
    return true;
}

// Explicit bool casts keep the comparison results byte-sized in both tests.
// @ 0x101aabd0 forced 0,1,3,2
bool RefCountingOpt::Instr1PostDominatesInstr2(Tuple *a, Tuple *b)
{
    if (a->block == b->block)
        return static_cast<bool>(b->number <= a->number);
    return static_cast<bool>(FbvTestBit(b->block->postDominators, a->block->number));
}

// @ 0x1017bb10 forced 0,1,3,2
bool RefCountingOpt::Instr1ReachesInstr2(Tuple *a, Tuple *b)
{
    if (a->block == b->block)
        return static_cast<bool>(b->number >= a->number);
    return static_cast<bool>(FbvTestBit(b->block->reachingBlocks, a->block->number));
}

// RefCounting::RemoveRefInstr (0x1008d4b0) is in removerefinstr_ltcg.cpp.

// @ 0x1008d370 forced 0,2,5,6,1/3,4
Tuple *RefCounting::DefinedByRefBirth(Tuple *operand)
{
    if (!operand->definition)
        return 0;
    Tuple *instr = operand->definition->prev;
    if (instr->opcode == 0x510 && instr->src->definition)
        instr = instr->src->definition->prev;
    return instr->opcode == 0x520 ? instr : 0;
}

CHECKED_READ(opcode)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// @ 0x1004e970 forced 0,1,2,3,4,5,6,11,12,13,7,8,10,9
void RefCounting::FindRefPtrLifetimes(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        int op = Read_opcode(t);
        if (op == 0x521 || op == 0x520 || op == 0x522 || op == 0x523) {
            // Keep all four edges on the shared opcode test. Without the barrier
            // c2 sends 0x521 straight to the source load.
            _ReadWriteBarrier();
            CreateRefLifetime(t, op == 0x521 ? t->src : t->dst);
        }
    }
}

// @ 0x1008c2d0 forced conv ?PropagateRefLifetimesBB@RefCounting@@AAEXPAUtagFUNC@@PAUtagBLOCK@@@Z dead=1
void RefCounting::PropagateRefLifetimes(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        PropagateRefLifetimesBB(func, block);
}

// @ 0x1008b810 forced 0,1,5,2,4,3; conv ?SsaOptimize@@YIXPAUtagFUNC@@HHH@Z dead=1
bool RefCounting::BuildRefPtrLifetimes(tagFUNC *func)
{
    FindRefPtrLifetimes(func);
    if (!lifetimeCount)
        return false;
    FindRefPtrEHInfo(func);
    SsaOptimize(func, 0, 1, 0);
    SsaPrunePhis(func);
    if (!FixupLifetimes(func)) {
        SsaOptimizeEnd(func);
        return false;
    }
    PropagateRefLifetimes(func);
    return true;
}
