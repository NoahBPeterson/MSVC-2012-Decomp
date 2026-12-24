// The optimisations of one loop.

struct tagFUNC;
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x14];
    unsigned flags;              // 0x18
    char pad_1c[4];
    void *field_20;              // 0x20
    char pad_24[0x30];
    void *available;             // 0x54
    char pad_58[0x60];
    int number;                  // 0xb8
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;              // 0x4
    char pad_8[8];
    tagBLOCK *header;            // 0x10
    tagBLOCK *first;             // 0x14
    tagBLOCK *last;              // 0x18
    tagBLOCK *exit;              // 0x1c
    char pad_20[0x2c];
    unsigned char flags;         // 0x4c
};
struct GloboptTls {
    char pad_0[0xde28];
    void *headerSet;             // 0xde28
    void *exitSet;               // 0xde2c
    char pad_1[0xde54 - 0xde30];
    void *field_de54;            // 0xde54
    char pad_2[0xde5a - 0xde58];
    unsigned char inCodeMotion;  // 0xde5a
    char pad_3[0xde64 - 0xde5b];
    unsigned char altered;       // 0xde64
};
extern __declspec(thread) GloboptTls tls_0;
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
static __forceinline GloboptTls *State()
{
    GloboptTls *state = &tls_0;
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
    State()->headerSet = loop->header->available;
    State()->exitSet = loop->exit ? loop->exit->available : 0;
    State()->field_de54 = loop->header->field_20;
}

// Optimise a loop after the loops inside it: first within its blocks, then by moving code out of it, then as a whole.
// A loop with too many blocks only gets the code motion.
// @ 0x1015c4c0 forced speed off; conv ?GoptCheckLoop@@YIXPAUtagLOOP@@PAUtagFUNC@@@Z dead=1; counts entry=10000000 fill @3=9236912 @4=763088 L5#1=9893523/106477 L8#1=35492/9858031 L17#1=9873736/19787 @75=19747 @76=9853989 L22#1=87882/43852952 @73=9853989 @74=34086845 L26#1=35421/9838315 @1=763088 @2=212955 L32#1=6594960/13136807; shrinkwrap off; frame align pad
void __fastcall GoptOptimizeLoopHelper(tagLOOP *loop, tagFUNC *func)
{
    for (tagLOOP *inner = loop->inner; inner; inner = inner->next)
        GoptOptimizeLoop(inner, func);
    GoptCheckLoop(loop, func);
    if (loop->flags & 5)
        return;
    State()->altered = 0;
    if (CountBlocks(loop) <= GoptLoopOptimizeThreshold.value) {
        CalcDataFlow(loop, 0);
        GoptListInit();
        LoptOptimizeBlocks(loop, func, 0);
        LoptDeadStores(loop, 0);
        LoptUpdateLoopAltered(loop);
        GoptListTerm();
    }
    GoptCheckLoop(loop, func);
    if (loop->flags & 1)
        return;
    CalcDataFlow(loop, State()->altered);
    State()->inCodeMotion = 1;
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        if (!(block->flags & 0x2000000))
            GoptCodeMotionBlock(block, loop, func);
    }
    State()->inCodeMotion = 0;
    if (CountBlocks(loop) <= GoptLoopOptimizeThreshold.value)
        LoptOptimizeLoop(loop, func);
}
