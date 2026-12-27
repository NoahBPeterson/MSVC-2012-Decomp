// build: /GS
// The memory operation of an instruction: one read or write when the address
// has a single target, a switch over the targets otherwise.
#include <map>
#include <intrin.h>
#include <vector>
#include "pool.h"
#include "intrinfo.h"
enum BASE_TYPE_ID_TYPE { BT_INVALID };
struct tagBV;
struct tagSBVNEXTPOS {
    tagBV *words;
    unsigned long number;
    unsigned long bits;
};
struct tagSYM {
    char field_0[0x38];
    unsigned number;                    // 0x38
    tagBV *targets;                     // 0x3c
};
class Tuple {
public:
    char field_0[0x24];
    tagSYM *sym;                        // 0x24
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
    unsigned symbol;
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
template<> void TupleVector::push_back(Tuple *const &);
// The lookup in the map of buffers has the same code as the one in a map of longs, and the linker kept that name.
typedef std::map<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> > > BufferMap;
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>,
                                     UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > BufferTree;
template<> BufferTree::iterator BufferTree::find(const unsigned &);
// Only ever called inside an assertion: it is what makes the compiler store the iterator the assertion looks at.
bool IsEnd(const BufferMap *, const BufferMap::const_iterator &);
struct PosState {
    char field_0[0x7c];
    TupleVector *lines;                 // 0x7c
};
Tuple *sub_10234230(Tuple *, unsigned);
unsigned long SbvCount(tagBV *);
unsigned long SbvNext(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
int IsDPDebugCodegen();
enum { SOURCE_MARK = 2450 };            // the number of the intrinsic function whose name the debug hook has

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        char field_0[0xc0];
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    char field_0[0xc];
    Tuple *current;                     // 0xc
    BufferMap *infos;                   // 0x10
    PosState *state;                    // 0x14
    TextBuffer text;                    // 0x18
    unsigned bufferCount;               // 0xd8
    char field_dc[0x18];
    tagBV *allTargets;                  // 0xf4
protected:
    void GenVarUse(Tuple *, int, int, int);
    template<int Op> void GenMemoryOp(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> void GenMemoryOp(unsigned, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> int GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> void GenSizeCheck(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
};

template<int Op>
void DPCCodeEmitter::GenMemoryOp(Tuple *t, unsigned width, unsigned offset, BASE_TYPE_ID_TYPE type, unsigned count)
{
    Tuple *address = sub_10234230(t, 1);
    tagBV *targets = address->sym->targets;
    ptrInfo info;
    int anyTarget = 0;
    if (!targets || !SbvCount(targets)) {
        targets = allTargets;
        anyTarget = 1;
    }
    unsigned long targetCount = SbvCount(targets);
    _ReadWriteBarrier();                // keeps the flag's store behind the count
    int nothingDone = 1;
    if (targetCount == 1 && !anyTarget) {
        const unsigned number = SymKeyToSym(SbvNext(targets))->number;
        const unsigned tag = number;
        BufferMap::const_iterator it = infos->find(tag);
        __assume(!IsEnd(infos, it));
        info = *(const ptrInfo *)&it->second;
        if (!GenNoOp<Op>(number, info, t, width, type, count)) {
            nothingDone = 0;
            GenMemoryOp<Op>(number, info, t, width, offset, type, count);
        }
    } else {
        int switchOpen = 0;
        tagSBVNEXTPOS pos;
        for (unsigned long key = SbvNextEx(targets, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
            const unsigned number = SymKeyToSym(key)->number;
            const unsigned tag = number;
            BufferMap::const_iterator it = infos->find(tag);
            __assume(!IsEnd(infos, it));
            info = *(const ptrInfo *)&it->second;
            if (!GenNoOp<Op>(number, info, t, width, type, count)) {
                if (!switchOpen) {
                    text.Append<char *>("switch(");
                    GenVarUse(address, 1, 1, 0);
                    text.Append<char *>(") {");
                    EndLine();
                    switchOpen = 1;
                }
                nothingDone = 0;
                text.Format("case %d : {", number);
                EndLine();
                if (number > bufferCount)
                    GenSizeCheck<Op>(t, number, type, count);
                GenMemoryOp<Op>(number, info, t, width, offset, type, count);
                if (number > bufferCount)
                    text.Append<char *>("}");
                text.Append<char *>("} break;");
                EndLine();
            }
        }
        if (switchOpen)
            text.Append<char *>("}");
    }
    if (nothingDone && IsDPDebugCodegen()) {
        text.Append<char *>((char *)Intrin_attrs[SOURCE_MARK].name);
        text.Append<char *>("();");
    }
}

// @ 0x10226e90 forced conv ??$GenNoOp@$01@DPCCodeEmitter@@IAEHIABUptrInfo@@PAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=3,4,5,6; conv ??$GenMemoryOp@$01@DPCCodeEmitter@@IAEXIABUptrInfo@@PAVTuple@@IIW4BASE_TYPE_ID_TYPE@@I@Z dead=4,5,6,7; conv ??$GenSizeCheck@$01@DPCCodeEmitter@@IAEXPAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=3,4; frame align pad
template void DPCCodeEmitter::GenMemoryOp<2>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
