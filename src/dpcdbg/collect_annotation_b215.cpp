// build: ltcg /EHs-c-
// dpcdbg.obj: the line annotations of the functions that were inlined into a shader.
#include "containers_b215.h"

struct tagMOD;
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;                                 // +0x5c
};
extern "C" int __fastcall sub_102349a0(tagSYMBOL *symbol);       // a function call operator?

struct InlinedFrame {
    InlinedFrame *outer;
    tagSYMBOL *function;                            // +4
    unsigned long line;                             // +8
    int index;                                      // +0xc: from 1, once it has an emitter
    bool userCode;                                  // +0x10
};
struct tagLOCBLK {
    char field_0[0xc];
    tagLOCBLK *next;                                // +0xc
    InlinedFrame *frame;                            // +0x10
};
struct tagFUNC {
    char field_0[0x28];
    tagLOCBLK *blocks;                              // +0x28
};
class Tuple {
public:
    char field_0[0xd];
    unsigned char flags;                            // +0xd
    char field_e[0x12];
    unsigned short line;                            // +0x20
};
struct tagLINERANGE {
    tagLINERANGE *next;
    tagLINERANGE *prev;
    unsigned start;                                 // +8
    unsigned end;                                   // +0xc
    unsigned physical;
    unsigned short *filename;
    void *sourceHash;
    InlinedFrame *frame;                            // +0x1c
};
struct ThreadState {
    char field_0[0x1153c];
    tagLINERANGE *firstRange;                       // +0x1153c
    tagLINERANGE *recentRange;                      // +0x11540
    char field_11544[4];
    unsigned long lastLine;                         // +0x11548
};
__declspec(thread) ThreadState tls_0;

// Its body is in vlines/ranges.cpp. The caller relies on this one keeping the line in ecx and changing edx.
__declspec(noinline) tagLINERANGE *LinVirtualToLineRange(unsigned long line)
{
    if (!line || line > tls_0.lastLine)
        return 0;
    tagLINERANGE *range = tls_0.recentRange ? tls_0.recentRange : tls_0.firstRange;
    while (line < range->start || line > range->end) {
        if (line < range->start)
            range = range->prev;
        else if (line > range->end)
            range = range->next;
    }
    tls_0.recentRange = range;
    return range;
}

__forceinline void *operator new(unsigned size, int pool) { return getmem(pool, size); }

namespace OptDbg {
class BinaryAnnotationEmitter {
public:
    char field_0[0x34];
    InlinedFrame *frame;                            // +0x34
    char field_38[0x24];
    BinaryAnnotationEmitter(tagFUNC *func, int index, InlinedFrame *frame);
    void VisitingStart();
    void VisitingTuple(Tuple *t, unsigned long line, int offset, int size);
    void CollectBinaryAnnotation(bool emit);
};
}

namespace DebugInfoClasses {
struct BytecodeRange {
    unsigned first;
    unsigned last;
};
class DebugSOptimizedCodeSymbols;

class CDPCDbgInfoGenerator {
public:
    struct TupleBytecodeInfo {
        BytecodeRange range;
        Tuple *tuple;
    };
    typedef std::set<TupleBytecodeInfo, std::less<TupleBytecodeInfo>, UTCPoolAllocator<8, TupleBytecodeInfo> > TupleSet;
protected:
    DebugSOptimizedCodeSymbols *syms;               // +4
    std::vector<OptDbg::BinaryAnnotationEmitter *,
                UTCPoolAllocator<8, OptDbg::BinaryAnnotationEmitter *> > emitters;   // +8
    tagFUNC *func;                                  // +0x14
    char field_18[0x2c];
    TupleSet *tuples;                               // +0x44
    char field_48[0x10];
    unsigned entry;                                 // +0x58: where the shader's own code starts
    char field_5c[8];
    std::vector<BytecodeRange *, UTCPoolAllocator<8, BytecodeRange *> > ranges;      // +0x64
    virtual void CollectBinaryAnnotation();
};

static __forceinline bool IsCallOperator(tagSYMBOL *function)
{
    return (function->flags & 0x20000000) || sub_102349a0(function);
}

// @ 0x1023df40 forced counts entry=0 fill; conv ?VisitingTuple@BinaryAnnotationEmitter@OptDbg@@QAEXPAVTuple@@KHH@Z dead=1; speed off; frame align on
void CDPCDbgInfoGenerator::CollectBinaryAnnotation()
{
    int count = 0;
    for (tagLOCBLK *blk = func->blocks; blk; blk = blk->next) {
        InlinedFrame *frame = blk->frame;
        if (frame && frame->userCode && !frame->index) {
            ++count;
            frame->index = count;
            emitters.push_back(new (8) OptDbg::BinaryAnnotationEmitter(func, count, frame));
            emitters[count - 1]->VisitingStart();
            ranges.push_back(Allocate<8, BytecodeRange>());
        }
    }

    for (TupleSet::iterator it = tuples->begin(); it != tuples->end(); ++it) {
        Tuple *t = it->tuple;
        if (!(t->flags & 1))
            continue;
        unsigned long virtualLine = t->line;
        if (!virtualLine)
            continue;
        InlinedFrame *frame = LinVirtualToLineRange(virtualLine)->frame;
        unsigned long line = virtualLine;
        for (; frame; frame = frame->outer) {
            if (frame->index) {
                BytecodeRange range = it->range;
                if (ranges[frame->index - 1]->first > range.first)
                    ranges[frame->index - 1]->first = range.first;
                if (ranges[frame->index - 1]->last < range.last)
                    ranges[frame->index - 1]->last = range.last;
                emitters[frame->index - 1]->VisitingTuple(t, line, range.first, range.last - range.first);
            }
            line = frame->line;
        }
    }

    int outermost = -1;
    for (int i = count - 1; i >= 0; --i) {
        InlinedFrame *frame = emitters[i]->frame;
        if (frame) {
            if (frame->function && IsCallOperator(frame->function))
                entry = ranges[i]->first;
            if (!frame->outer && IsCallOperator(frame->function))
                outermost = i;
        }
        emitters[i]->CollectBinaryAnnotation(true);
    }
    if (!entry && outermost != -1)
        entry = ranges[outermost]->first;
}

} // namespace DebugInfoClasses
