// The optimisations of one loop.
#include "loop.h"
#include "block.h"
#include "context.h"

struct tagFUNC;
class ValidateNoWorkerWrite;
template <class T, class Check> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> GoptLoopOptimizeThreshold;

void __fastcall GoptCheckLoop(tagLOOP *loop, tagFUNC *func);
void __fastcall GoptCalcLoopDataFlow(tagLOOP *loop, int again);
void __fastcall GoptListInit();
void __fastcall GoptListTerm();
void __fastcall LoptOptimizeBlocks(tagLOOP *loop, tagFUNC *func, int arg);
void __fastcall LoptDeadStores(tagLOOP *loop, int arg);
void __fastcall LoptUpdateLoopAltered(tagLOOP *loop);
void __fastcall LoptOptimizeLoop(tagLOOP *loop, tagFUNC *func);
void __fastcall GoptOptimizeLoop(tagLOOP *loop, tagFUNC *func);
void __fastcall GoptCodeMotionBlock(tagBLOCK *block, tagLOOP *loop, tagFUNC *func);

// The state is asked for anew at each use, as an accessor would.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline int CountBlocks(tagLOOP *loop)
{
    return loop->last->number - loop->first->number + 1;
}

static __forceinline void CalcDataFlow(tagLOOP *loop, int again)
{
    GoptCalcLoopDataFlow(loop, again);
    ((void *&)State()->headerSet) = loop->preheader->available;
    ((void *&)State()->exitSet) = loop->sinkPad ? loop->sinkPad->available : 0;
    ((void *&)State()->initializerPlace) = loop->preheader->last;
}

// Optimise a loop after the loops inside it: first within its blocks, then by moving code out of it, then as a whole.
// A loop with too many blocks only gets the code motion.
// @ 0x1015c4c0 forced speed off; conv ?GoptCheckLoop@@YIXPAUtagLOOP@@PAUtagFUNC@@@Z dead=1; counts entry=10000000 fill @3=9236912 @4=763088 L5#1=9893523/106477 L8#1=35492/9858031 L17#1=9873736/19787 @75=19747 @76=9853989 L22#1=87882/43852952 @73=9853989 @74=34086845 L26#1=35421/9838315 @1=763088 @2=212955 L32#1=6594960/13136807; shrinkwrap off; frame align pad
void __fastcall GoptOptimizeLoopHelper(tagLOOP *loop, tagFUNC *func)
{
    for (tagLOOP *inner = loop->inner; inner; inner = inner->next)
        GoptOptimizeLoop(inner, func);
    GoptCheckLoop(loop, func);
    if (loop->flags_4c & 5)
        return;
    State()->storeDied = 0;
    if (CountBlocks(loop) <= GoptLoopOptimizeThreshold.value) {
        CalcDataFlow(loop, 0);
        GoptListInit();
        LoptOptimizeBlocks(loop, func, 0);
        LoptDeadStores(loop, 0);
        LoptUpdateLoopAltered(loop);
        GoptListTerm();
    }
    GoptCheckLoop(loop, func);
    if (loop->flags_4c & 1)
        return;
    CalcDataFlow(loop, State()->storeDied);
    State()->inCodeMotion = 1;
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        if (!(block->flags & 0x2000000))
            GoptCodeMotionBlock(block, loop, func);
    }
    State()->inCodeMotion = 0;
    if (CountBlocks(loop) <= GoptLoopOptimizeThreshold.value)
        LoptOptimizeLoop(loop, func);
}
