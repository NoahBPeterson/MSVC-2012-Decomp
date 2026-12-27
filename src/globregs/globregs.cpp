// The global-register pass: set up the thread's state and run the sub-passes in order.
#include <stddef.h>
#include "context.h"
struct tagBV {
    void *head;                                 // 0x00
    signed char pool;                           // 0x04
};

struct tagBLOCK {
    tagBLOCK *next;                             // 0x00
    char pad_4[0x54];
    tagBV *field_58;                            // 0x58
};

struct tagFG {
    tagBLOCK *blocks;                           // 0x00
    tagBLOCK *entryBlock;                       // 0x04
};

struct tagLOOP;
struct tagFUNC {
    char pad_0[8];
    tagFG *fg;                                  // 0x08
    tagLOOP *loops;                             // 0x0c
    char pad_10[0xd4];
    unsigned flags;                             // 0xe4
};

struct tagSYM;
enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_9 = 9 };
enum FPMOperation { FPM_OP_10 = 10 };

class ValidateNoWorkerWrite {};
template <typename T, typename Validator> class AccessControlled {
public:
    T value;
};

// The compiler's per-thread state begins 8 bytes into the thread block.

extern "C" void *__cdecl memset(void *, int, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freemem(tagMEMPOOL pool);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall CmdIdentifyImmedCandidates(tagFUNC *func);
int __fastcall EnumerateSymbols(unsigned long immedCount);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
void __fastcall GrgCollectEnterKilledLocal(tagFUNC *func);
void __fastcall ReachingOccurGenKill(tagFUNC *func, int count);
void __fastcall GrgAvoidFpEnterloads(tagFUNC *func);
void __fastcall GrgAvoidLousyLoadsInLoops(tagFUNC *func, tagLOOP *loops);
void __fastcall GrgPropagateSetsBackwards(tagFUNC *func);
void __fastcall GrgPropagateSetsForwards(tagFUNC *func, int forward);
void __fastcall GrgComputeMinimalSets(tagFUNC *func);
void __fastcall AvoidAirlocks(tagFUNC *func);
void __fastcall Enterloads(tagFUNC *func);
void __fastcall InitLoopRefdSyms(tagLOOP *loops, unsigned long count);
int __fastcall ComputeLifetimes(tagBLOCK *entryBlock, int count);
void __fastcall PropagateRefsUp(tagLOOP *loops);
void __fastcall CreateGlobregs(tagSYM **result);
void __fastcall RewriteAsGlobregs(tagFUNC *func, tagSYM **globregs);
void __fastcall NColHandleWorthlessCandidates(tagFUNC *func);
void __fastcall GrgAvoidFpConstantLoads(tagFUNC *func);
void __fastcall MscVolatileCleanup(tagFUNC *func);
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;

static __forceinline tagBV *AllocBvPool9()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    return bv;
}

// @ 0x1016a6e0 forced 0,1,2,3,4,21,6,8,9,10,22,11,12,13,15,16,17,18,19,20/5,7,14; counts entry=1000 fill bi@101.0=0:0:0; speed off
void __fastcall Globregs(tagFUNC *func)
{
    freemem(MEMPOOL_8);
    freemem(MEMPOOL_9);
    char *state = (char *)&tlsContext;
    for (int off = (int)offsetof(CContext, globregsOfClass);
         off < (int)(offsetof(CContext, globregsOfClass) + sizeof(tlsContext.globregsOfClass));
         off += sizeof(tagBV *))
        *(tagBV **)(state + off) = AllocBvPool9();

    ((int &)tlsContext.counter) = 1;
    tlsContext.freeGlobreg = 0;
    if (!tlsContext.tls_e0a0)
        tlsContext.tls_e0a0 = 1;
    memset(((char *)tlsContext.globregs), 0, 0x1000);
    memset(((char *)tlsContext.immediates), 0, 0x100);

    unsigned long candidates = CmdIdentifyImmedCandidates(func);
    tlsContext.tls_df28 = AllocBvPool9();
    unsigned char fp = FPMOperationIsAllowed(FPM_OP_10);
    if (fp) {
        tlsContext.tls_df2c = AllocBvPool9();
        tlsContext.tls_df30 = 1;
    } else {
        tlsContext.tls_df30 = fp;
    }

    int symbols = EnumerateSymbols(candidates);
    GrgCollectEnterKilledLocal(func);
    ((void *&)tlsContext.tls_df9c) = getmem(MEMPOOL_8, symbols * 4);
    ReachingOccurGenKill(func, symbols);
    if (tlsContext.tls_df30)
        GrgAvoidFpEnterloads(func);
    if (tlsContext.tls_df28->head)
        GrgAvoidLousyLoadsInLoops(func, func->loops);
    GrgPropagateSetsBackwards(func);
    GrgPropagateSetsForwards(func, 1);
    GrgComputeMinimalSets(func);
    if (!(func->flags & 0x4800000))
        AvoidAirlocks(func);

    for (tagBLOCK *block = func->fg->blocks; block; block = block->next) {
        if (block->field_58) {
            SbvFree(block->field_58);
            block->field_58 = 0;
        }
    }

    Enterloads(func);
    tlsContext.loops = 0;
    InitLoopRefdSyms(func->loops, symbols);
    int lifetimes = ComputeLifetimes(func->fg->entryBlock, candidates);
    PropagateRefsUp(func->loops);
    GrgPropagateSetsBackwards(func);
    tagSYM **globregs = (tagSYM **)getmem(MEMPOOL_8, lifetimes * 4);
    CreateGlobregs(globregs);
    RewriteAsGlobregs(func, globregs);
    if (UseNewColor.value)
        NColHandleWorthlessCandidates(func);
    GrgAvoidFpConstantLoads(func);
    if (((int &)tlsContext.aliasSym))
        MscVolatileCleanup(func);
}
