// build: /GS
// The memory operation of an instruction: one read or write when the address
// has a single target, a switch over the targets otherwise.
#include <map>
#include <intrin.h>
#include <vector>
#include "pool.h"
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
typedef std::map<unsigned, ptrInfo, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagMap;
typedef std::_Tree<std::_Tmap_traits<unsigned, ptrInfo, std::less<unsigned>,
                                     UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> >, false> > TagTree;
template<> TagTree::iterator TagTree::find(const unsigned &);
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
extern char *g_102f5c34;                // the name of the debug hook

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
    TagMap *infos;                      // 0x10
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
    __forceinline void InfoOf(unsigned number, ptrInfo &info)
    {
        TagMap::const_iterator it = infos->find(number);
        info = it->second;
        // The original keeps the node in the frame although nothing reads it again; volatile keeps the store.
        const void *volatile node = it._Ptr;
    }
};

template<int Op>
void DPCCodeEmitter::GenMemoryOp(Tuple *t, unsigned width, unsigned offset, BASE_TYPE_ID_TYPE type, unsigned count)
{
    Tuple *address = sub_10234230(t, 1);
    tagBV *targets = address->sym->targets;
    int anyTarget = 0;
    if (!targets || !SbvCount(targets)) {
        targets = allTargets;
        anyTarget = 1;
    }
    int nothingDone;
    unsigned long targetCount = SbvCount(targets);
    _ReadWriteBarrier();
    nothingDone = 1;
    ptrInfo info;
    if (targetCount == 1 && !anyTarget) {
        unsigned number = SymKeyToSym(SbvNext(targets))->number;
        InfoOf(number, info);
        if (!GenNoOp<Op>(number, info, t, width, type, count)) {
            nothingDone = 0;
            GenMemoryOp<Op>(number, info, t, width, offset, type, count);
        }
    } else {
        int switchOpen = 0;
        tagSBVNEXTPOS pos;
        for (unsigned long key = SbvNextEx(targets, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
            unsigned number = SymKeyToSym(key)->number;
            InfoOf(number, info);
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
        text.Append<char *>(g_102f5c34);
        text.Append<char *>("();");
    }
}

// @ 0x10226e90 open 91% frame: with conv dead=3,4,5,6 on GenNoOp, dead=4,5,6,7 on GenMemoryOp and dead=3,4 on GenSizeCheck the size, the frame size and the registers agree; left are which locals share a word of the frame (the original: the flag with the first key argument, the first number with switchOpen, address with the first iterator result; cjoin and csplit are refused under /GS) and the place of the store of the node
template void DPCCodeEmitter::GenMemoryOp<2>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
