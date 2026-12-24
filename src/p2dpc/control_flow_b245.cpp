// build: ltcg
// What the emitter knows of the flow graph before it writes the blocks of a function: which blocks a block's
// text encloses, how each one is left, and which ones need a flag because they are reached from several places.
struct tagBV;
struct tagFBVNEXTPOS { unsigned field_0, field_4, field_8, field_c; tagBV *bv; };
enum tagMEMPOOL { FunctionPool = 8 };
struct tagBLOCK;
struct tagFUNC;
struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *from, *to;                 // 0x8, 0xc
};
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                     // 0x8
    char field_c[8];
    tagBLOCK *first, *last;              // 0x14, 0x18
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagARC *incoming, *outgoing;         // 0x8, 0xc
    char field_10[0x64];
    tagBLOCK *dominator;                 // 0x74
    char field_78[0x28];
    tagBV *postDominators;               // 0xa0
    char field_a4[8];
    tagLOOP *loop;                       // 0xac
    char field_b0[8];
    int number;                          // 0xb8
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                 // 0x8
    tagLOOP *loops;                      // 0xc
};
void FgFindDominatedGraph(tagFLOWGRAPH *);
void LgFindReachableGraph(tagFLOWGRAPH *);
void FgFindPostDominators(tagFUNC *);
void SsaComputeDomTree(tagFUNC *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
unsigned char FbvTestBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);

// The caller below counts on edx being left alone by these two.
__declspec(noinline) int FgInArcCount(tagBLOCK *block)
{
    int count = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn)
        ++count;
    return count;
}
__declspec(noinline) int FgOutArcCount(tagBLOCK *block)
{
    int count = 0;
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
        ++count;
    return count;
}

template<int N, class T> T *AllocateArray(unsigned);

class DPCCodeEmitter {
public:
    struct CFInfo {
        tagBLOCK *block;
        int parent;                      // the block's dominator
        tagBV *children;                 // the blocks written inside this one
        int loopHead, loopEnd;           // 0xc, 0x10
        int needsFlag;                   // 0x14
        int field_18;
        int predecessors, successors;    // 0x1c, 0x20
        int branchKind;                  // 0x24
        int target;                      // 0x28
        tagBLOCK *closing;
    };
    // How a block that has one or two successors is left.
    enum { FallThrough, Forward, LeavesLoop, Backward, Switch };
    void CollectControlFlowInformation();
    void LoopFastOptCheckNests(tagLOOP *);
protected:
    static int InLoopNest(tagLOOP *, tagBLOCK *);
    char field_0[8];
    tagFUNC *func;                       // 0x8
    char field_c[0xd0];
    CFInfo *flow;                        // 0xdc
};

__declspec(noinline) int DPCCodeEmitter::InLoopNest(tagLOOP *loop, tagBLOCK *block)
{
    for (tagLOOP *l = block->loop; l; l = l->parent) {
        if (l == loop)
            return 1;
    }
    return 0;
}

// @ 0x1022c3b0 open 96% regalloc: with frame align pad, _info$1#2 and t584 in edi, _count$1 in esi, _loop$1 last and _changed$1 split only the start of the inner loop differs: the original moves the number of the child to edx and reads the loop once into eax for its head and for InLoopNest, c2 here keeps the number in eax and reads the loop twice into ecx; forcing those registers is refused, other spellings of the loop and of the entry are further off
void DPCCodeEmitter::CollectControlFlowInformation()
{
    FgFindDominatedGraph(func->graph);
    LgFindReachableGraph(func->graph);
    FgFindPostDominators(func);
    SsaComputeDomTree(func);
    unsigned count = func->graph->last->number + 1;
    flow = AllocateArray<8, CFInfo>(count);
    for (unsigned i = 0; i < count; ++i)
        flow[i].children = FbvCreate(FunctionPool, count);
    LoopFastOptCheckNests(func->loops);

    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int number = block->number;
        if (number) {
            if (!FgInArcCount(block))
                continue;
            if (number > 0) {
                int parent = block->dominator->number;
                flow[number].block = block;
                flow[number].parent = parent;
                FbvSetBit(flow[parent].children, number);
            }
        }
        CFInfo *info = &flow[number];
        if (block->loop && block->loop->first == block) {
            info->loopHead = 1;
            info->needsFlag = 1;
        }
        if (block->loop && block->loop->last == block)
            info->loopEnd = 1;
        unsigned successors = FgOutArcCount(block);
        int kind = FallThrough;
        int target = 0;
        tagARC *arc = block->outgoing;
        if (arc) {
            if (successors > 2) {
                target = 0;
                kind = Switch;
            } else {
                do {
                    tagBLOCK *to = arc->to;
                    if (to->number != number + 1)
                        target = to->number;
                    if (to->number <= number)
                        kind = Backward;
                    else if (to->number != number + 1) {
                        if (block->loop) {
                            if (to->loop)
                                kind = (arc->to->loop != block->loop) + 1;
                            else
                                kind = LeavesLoop;
                        } else
                            kind = Forward;
                    }
                    arc = arc->nextOut;
                } while (arc);
            }
        }
        unsigned predecessors = FgInArcCount(block);
        info->predecessors = predecessors;
        info->successors = successors;
        info->branchKind = kind;
        if (successors == 1 && !target)
            info->target = number + 1;
        else
            info->target = target;
        if (predecessors) {
            int parent = flow[number].parent;
            if (predecessors > 1 && !FbvTestBit(flow[parent].block->postDominators, number))
                info->needsFlag = 1;
        }
    }

    // A block that a loop's block encloses but the loop does not contain goes to the loop's head.
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = func->graph->first; block; block = block->next) {
            CFInfo *info = &flow[block->number];
            for (tagLOOP *loop = block->loop; loop; loop = loop->parent) {
                tagFBVNEXTPOS pos;
                unsigned long child;
                for (tagBV *start = info->children; (child = FbvNextEx(start, &pos)) != (unsigned long)-1; start = 0) {
                    tagBLOCK *head = loop->first;
                    if (!InLoopNest(loop, flow[child].block)) {
                        if (!FbvTestBit(head->postDominators, child))
                            flow[child].needsFlag = 1;
                        if (block != head) {
                            FbvSetBit(flow[head->number].children, child);
                            FbvClrBit(info->children, child);
                            changed = 1;
                        }
                    }
                }
            }
        }
    } while (changed);
}
