// build: ltcg /EHs-c-
// dpcdbg.obj: the constructor of a shader's debug information, which finds the bytecode of every tuple.
#include "containers_b215.h"

struct tagSYMBOL;
struct tagLOCBLK;
struct ptrInfo;
class Tuple {
public:
    int field_0;
    Tuple *next;                                    // +4
    char field_8[5];
    unsigned char flags;                            // +0xd
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;                                   // +0x1c
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK *entry;                                // +8
    char field_c[0x60];
    unsigned long length;                           // +0x6c
};

// The source range that a tuple comes from; a tuple can have several.
struct HLSLCodeSegLoc {
    unsigned firstLine;
    short firstColumn;                              // +4
    unsigned lastLine;                              // +8
    short lastColumn;                               // +0xc
    HLSLCodeSegLoc *next;                           // +0x10
};
class TupleToHLSLCodeSegLocMap {
public:
    const HLSLCodeSegLoc *GetTupleHLSLCodeLoc(Tuple *tuple);
};

typedef std::map<unsigned, ptrInfo, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > BufferMap;
struct DPCState {
    char field_0[0x3c];
    unsigned bufferCount;                           // +0x3c
    char field_40[0x14];
    BufferMap *buffers;                             // +0x54
    char field_58[0x1c];
    TupleToHLSLCodeSegLocMap *locations;            // +0x74
};
extern "C" DPCState *__fastcall sub_102342d0();

namespace DebugInfoClasses {

class DebugSOptimizedCodeSymbols {};
class DPCDebugSSymbols : public DebugSOptimizedCodeSymbols {};

struct BytecodeRange {
    unsigned first;
    unsigned last;
};
typedef std::set<BytecodeRange, std::less<BytecodeRange>, UTCPoolAllocator<8, BytecodeRange> > BytecodeRangeSet;
typedef std::map<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> > > SymTagMap;

class HLSLDbgInfo {
public:
    char field_0[0x18];
    unsigned endOffset;                             // +0x18
    void GetBytecodeRangesForHLSLSourceRange(unsigned, unsigned, unsigned, unsigned, BytecodeRangeSet *);
};

} // namespace DebugInfoClasses

namespace OptDbg {
class CDbgInfoGenerator {
protected:
    DebugInfoClasses::DebugSOptimizedCodeSymbols *syms;     // +4
    char field_8[0xc];
    tagFUNC *func;                                  // +0x14
    char field_18[0x28];
public:
    CDbgInfoGenerator(tagFUNC *func, DebugInfoClasses::DebugSOptimizedCodeSymbols *syms);
protected:
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *);
};
}

namespace DebugInfoClasses {

class CDPCDbgInfoGenerator : public OptDbg::CDbgInfoGenerator {
public:
    struct TupleBytecodeInfo {
        unsigned first;
        unsigned last;
        Tuple *tuple;
        __forceinline TupleBytecodeInfo(unsigned first, unsigned last, Tuple *tuple) : first(first), last(last), tuple(tuple) {}
    };
    typedef std::set<TupleBytecodeInfo, std::less<TupleBytecodeInfo>, UTCPoolAllocator<8, TupleBytecodeInfo> > TupleSet;
private:
    DPCDebugSSymbols *dpcSymbols;                   // +0x40
    TupleSet *tuples;                               // +0x44
    HLSLDbgInfo *hlsl;                              // +0x48
    SymTagMap *symTags;                             // +0x4c
    BufferMap *buffers;                             // +0x50
    unsigned bufferCount;                           // +0x54
    unsigned entry;                                 // +0x58
    char *name;                                     // +0x5c: a buffer for the names made for symbols
    unsigned nameSize;                              // +0x60
    std::vector<BytecodeRange *, UTCPoolAllocator<8, BytecodeRange *> > ranges;      // +0x64
public:
    CDPCDbgInfoGenerator(tagFUNC *func, DPCDebugSSymbols *syms);
protected:
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *);
};

// @ 0x1023da00 forced counts entry=0 fill; speed off; frame align on; prio _loc$1 first
CDPCDbgInfoGenerator::CDPCDbgInfoGenerator(tagFUNC *f, DPCDebugSSymbols *s)
    : OptDbg::CDbgInfoGenerator(f, s), dpcSymbols(s), tuples(0), hlsl(0), symTags(0), buffers(0), bufferCount(0), entry(0)
{
    tuples = Allocate<8, TupleSet>();
    hlsl = Allocate<8, HLSLDbgInfo>();
    symTags = Allocate<8, SymTagMap>();
    TupleToHLSLCodeSegLocMap *locations = sub_102342d0()->locations;
    buffers = sub_102342d0()->buffers;
    bufferCount = sub_102342d0()->bufferCount;
    nameSize = 0x80;
    name = getmem(8, nameSize);

    BytecodeRangeSet *all = Allocate<8, BytecodeRangeSet>();
    BytecodeRangeSet *part = Allocate<8, BytecodeRangeSet>();
    for (Tuple *t = f->entry->next->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        const HLSLCodeSegLoc *loc = locations->GetTupleHLSLCodeLoc(t);
        if (!loc)
            continue;
        all->clear();
        do {
            part->clear();
            hlsl->GetBytecodeRangesForHLSLSourceRange(loc->firstLine, loc->firstColumn, loc->lastLine, loc->lastColumn, part);
            BytecodeRangeSet::iterator last = part->end(), first = part->begin();
            if (first != last)
                all->insert(first, last);
            loc = loc->next;
        } while (loc);

        // the ranges in order, those that touch as one
        if (all->begin() == all->end())
            continue;
        BytecodeRangeSet::iterator it = all->begin();
        BytecodeRange current = *it;
        while (++it != all->end()) {
            BytecodeRange range = *it;
            if (range.first <= current.last) {
                if (range.last > current.last)
                    current.last = range.last;
            } else {
                tuples->insert(TupleBytecodeInfo(current.first, current.last, t));
                current = range;
            }
        }
        tuples->insert(TupleBytecodeInfo(current.first, current.last, t));
    }
    func->length = hlsl->endOffset;
}

} // namespace DebugInfoClasses
