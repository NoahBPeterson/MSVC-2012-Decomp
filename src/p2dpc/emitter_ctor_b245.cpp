// The emitter of one function: the state it takes from the stub, and which targets the function has.
#include <map>
#include <string>
#include <vector>
#include "pool.h"
enum BASE_TYPE_ID_TYPE { BT_INVALID };
enum tagMEMPOOL { FunctionPool = 8 };
struct tagBV {
    void *words;
    signed char pool;                    // 0x4
};
struct tagSYM {
    char field_0[0x20];
    unsigned long key;                   // 0x20
};
struct ptrInfo {
    int isBuffer;
    int isWritten;
    unsigned slot;
    int field_c;
    int field_10;
    unsigned dimension;
    BASE_TYPE_ID_TYPE type;
    unsigned count;
    tagSYM *symbol;                      // 0x20
};
class Tuple;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                        // 0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                 // 0x8
};
class TupleToHLSLCodeSegLocMap;
class GroupSharedSymMap;
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
template<> void TupleVector::push_back(Tuple *const &);
typedef std::map<unsigned, ptrInfo, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, ptrInfo> > > TagMap;
// The linker folded the lookup with that of the map of longs, whose name it kept.
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > LongTree;
template<> LongTree::iterator LongTree::find(const unsigned &);
// The iterators' operators stay calls; != has the name that the linker kept for all of them.
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned, ptrInfo> > > TagVal;
typedef std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > AnyIterator;
template<> __declspec(noinline) bool AnyIterator::operator!=(const AnyIterator &other) const
{
    return _Ptr != other._Ptr;
}
template<> std::_Tree_unchecked_const_iterator<TagVal> &std::_Tree_unchecked_const_iterator<TagVal>::operator++();
struct callStubInfo {
    char field_0[0x3c];
    unsigned bufferCount;                // 0x3c
    char field_40[0x14];
    TagMap *infos;                       // 0x54
    int field_58, usesClasses;           // 0x5c
    char field_60[0x14];
    TupleToHLSLCodeSegLocMap *segments;  // 0x74
    GroupSharedSymMap *groupShared;      // 0x78
    TupleVector *lines;                  // 0x7c
    int field_80;
    Tuple *current;                      // 0x84
};
callStubInfo *sub_102342d0();
int IsDPDebugInfoGenerationEnabled();
int IsDPDebugCodegen();
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
template<int N, class T> T *Allocate();
template<int N, class T, class U> T *Allocate(U);
// The compiler's per-thread state from offset 8 on.
struct ThreadState {
    char field_0[0xdcec];
    int usesClasses;                     // 0xdcec
};
extern __declspec(thread) ThreadState tls_8;

class DPCCodeEmitter {
public:
    class TextBuffer {
        int field_0[0x30];
    public:
        TextBuffer();
    };
    DPCCodeEmitter(tagFUNC *);
protected:
    // What a target language writes: HLSLEmitter is the only one.
    virtual void GenFuncHeader() = 0;
    virtual void GenGroupVarStorageClass() = 0;
    virtual void GenLoopAnnotation(int) = 0;
    virtual void GenInterlockedOp(int, tagSYM *, Tuple *) = 0;
    virtual void GenMathMemOpProlog(Tuple *) = 0;
    virtual void GenMathMemOpWrite(int, unsigned, const ptrInfo &, Tuple *) = 0;
    virtual int GenMathMemOpEpilog(Tuple *) = 0;
    virtual void GenTextureRead(int, unsigned, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned) = 0;
    virtual void GenTextureWrite(int, unsigned, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned) = 0;
    int field_4;
    tagFUNC *func;                       // 0x8
    Tuple *current;                      // 0xc
    TagMap *infos;                       // 0x10
    callStubInfo *state;                    // 0x14
    TextBuffer text;                     // 0x18
    unsigned bufferCount;                // 0xd8
    void *flow;                          // 0xdc
    char *resourceName;                  // 0xe0
    unsigned resourceNameSize;           // 0xe4
    int usesClasses;                     // 0xe8
    int field_ec, field_f0;
    tagBV *allTargets;                   // 0xf4
    int hasSideEffects;                  // 0xf8
    TupleToHLSLCodeSegLocMap *segments;  // 0xfc
    GroupSharedSymMap *groupShared;      // 0x100
};

// @ 0x10229e90 forced frame align pad
DPCCodeEmitter::DPCCodeEmitter(tagFUNC *f)
{
    func = f;
    current = f->graph->first->first;
    callStubInfo *stub = sub_102342d0();
    state = stub;
    infos = stub->infos;
    if (IsDPDebugInfoGenerationEnabled()) {
        state->segments = Allocate<0, TupleToHLSLCodeSegLocMap, Tuple *&>(stub->current);
        state->groupShared = Allocate<0, GroupSharedSymMap>();
    }
    segments = state->segments;
    groupShared = state->groupShared;
    bufferCount = state->bufferCount;
    flow = 0;
    resourceNameSize = 0x80;
    resourceName = getmem(8, 0x80);
    ThreadState *thread = &tls_8;
    __assume(thread != 0);
    if (!thread->usesClasses)
        usesClasses = 0;
    else
        usesClasses = state->usesClasses;
    int debug = IsDPDebugCodegen();
    hasSideEffects = 0;
    if (debug) {
        for (unsigned tag = 1; tag <= bufferCount; ++tag) {
            ptrInfo info = *(const ptrInfo *)&((LongTree *)infos)->find(tag)->second;
            if (info.isWritten) {
                hasSideEffects = 1;
                break;
            }
        }
    }
    state->lines = Allocate<8, TupleVector>();
    state->lines->push_back(0);
    tagBV *targets = BvAllocPbv(FunctionPool);
    targets->pool = 8;
    allTargets = targets;
    bool more = true;
    for (TagMap::const_iterator it = infos->begin(); more; ) {
        more = (const AnyIterator &)it != (const AnyIterator &)infos->end();
        if (more) {
            SbvSetBit(allTargets, it->second.symbol->key);
            ++it;
        }
    }
}
