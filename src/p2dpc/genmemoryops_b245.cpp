// build: ltcg /GS
// Five of the six kinds of memory operation (the sixth is in genmemoryop.cpp): one read or write when the address
// has a single target, a switch over the targets otherwise.
#include <map>
#include <vector>
#include <intrin.h>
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
    void *field_0;
    Tuple *next;                        // 0x4
    char field_8[0x1c];
    tagSYM *sym;                        // 0x24
    char field_28[8];
    Tuple *src, *dst;                   // 0x30
    char field_38[0x10];
    unsigned short intrinNum;           // 0x48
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
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > BufferTree;
template<> BufferTree::iterator BufferTree::find(const unsigned &);
// Only ever called inside an assertion: it is what makes the compiler store the iterator the assertion looks at.
bool IsEnd(const BufferMap *, const BufferMap::const_iterator &);
struct PosState {
    char field_0[0x7c];
    TupleVector *lines;                 // 0x7c
};
// The memory address of a math operation; its caller counts on ecx being left alone.
__declspec(noinline) Tuple *sub_10234230(Tuple *t, unsigned which)
{
    switch (t->intrinNum) {
    case 0x94e:
    case 0x96d: case 0x96e: case 0x96f: case 0x970: case 0x971: case 0x972:
    case 0xb7e: case 0xb7f: case 0xb80: case 0xb81:
        return t->src;
    case 0x9d1: case 0xa18:
        return t->src->next->next;
    case 0xb7c: case 0xb7d:
        return which == 1 ? t->src : t->src->next;
    case 0x96c: case 0x982: case 0x98e: case 0x9b9: case 0x9c1: case 0x9c7:
    case 0x9d8: case 0xa00: case 0xa08: case 0xa0e: case 0xa1f:
        return t->src->next;
    }
    return 0;
}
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
    char field_4[8];
    Tuple *current;                     // 0xc
    BufferMap *infos;                   // 0x10
    PosState *state;                    // 0x14
    TextBuffer text;                    // 0x18
    unsigned bufferCount;               // 0xd8
    char field_dc[0x18];
    tagBV *allTargets;                  // 0xf4
protected:
    virtual void Slot0();
    virtual void Slot4();
    virtual void Slot8();
    virtual void SlotC();
    virtual void GenMathMemOpProlog(Tuple *);
    virtual void Slot14();
    virtual int GenMathMemOpEpilog(Tuple *);
    int GenMemResourceNameToTmp(unsigned, const ptrInfo &);
    template<int Op> void GenReadWrite(int, unsigned, const ptrInfo &, Tuple *);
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
    // The memory address the instruction reads or writes.
    template<int Op> static __forceinline Tuple *AddressOf(Tuple *t)
    {
        if (Op == 0)
            return t->src->src;
        if (Op == 1)
            return t->dst->src;
        return sub_10234230(t, 1);
    }
    template<int Op> __forceinline void Access(unsigned number, const ptrInfo &info, Tuple *t, unsigned width,
                                               unsigned offset, BASE_TYPE_ID_TYPE type, unsigned count)
    {
        if (Op == 0) {
            int named = GenMemResourceNameToTmp(number, info);
            GenReadWrite<1>(named, number, info, t);
        } else
            GenMemoryOp<Op>(number, info, t, width, offset, type, count);
    }
};

template<int Op>
void DPCCodeEmitter::GenMemoryOp(Tuple *t, unsigned width, unsigned offset, BASE_TYPE_ID_TYPE type, unsigned count)
{
    // The last two operations share one size check, which the linker kept under the name of the first.
    const int CheckOp = Op == 5 ? 4 : Op;
    const bool Typed = Op == 4 || Op == 5;
    Tuple *address;
    if (!Typed)
        address = AddressOf<Op>(t);
    else if (width == 1)
        address = sub_10234230(t, 1);
    else
        address = sub_10234230(t, 2);
    if (Op == 3)
        GenMathMemOpProlog(t);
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
        unsigned accessCount;
        BASE_TYPE_ID_TYPE accessType;
        unsigned accessOffset;
        const unsigned number = SymKeyToSym(SbvNext(targets))->number;
        const unsigned tag = number;
        BufferMap::const_iterator it = infos->find(tag);
        __assume(!IsEnd(infos, it));
        info = *(const ptrInfo *)&it->second;
        if (Typed && width == 1) {
            accessOffset = info.dimension;
            accessType = info.type;
            accessCount = info.count;
        } else {
            accessCount = count;
            accessType = type;
            accessOffset = offset;
        }
        if (!GenNoOp<Op>(number, info, t, width, accessType, accessCount)) {
            nothingDone = 0;
            Access<Op>(number, info, t, width, accessOffset, accessType, accessCount);
        }
    } else {
        int switchOpen = 0;
        tagSBVNEXTPOS pos;
        for (unsigned long key = SbvNextEx(targets, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
            unsigned accessCount = count;
            BASE_TYPE_ID_TYPE accessType = type;
            unsigned accessOffset = offset;
            const unsigned number = SymKeyToSym(key)->number;
            const unsigned tag = number;
            BufferMap::const_iterator it = infos->find(tag);
            __assume(!IsEnd(infos, it));
            info = *(const ptrInfo *)&it->second;
            if (Typed && width == 1) {
                accessOffset = info.dimension;
                accessType = info.type;
                accessCount = info.count;
            }
            if (!GenNoOp<Op>(number, info, t, width, accessType, accessCount)) {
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
                    GenSizeCheck<CheckOp>(t, number, accessType, accessCount);
                Access<Op>(number, info, t, width, accessOffset, accessType, accessCount);
                if (number > bufferCount)
                    text.Append<char *>("}");
                text.Append<char *>("} break;");
                EndLine();
            }
        }
        if (switchOpen)
            text.Append<char *>("}");
    }
    int hooked = 0;
    if (Op == 3)
        hooked = GenMathMemOpEpilog(t);
    if (nothingDone && !hooked && IsDPDebugCodegen()) {
        text.Append<char *>(g_102f5c34);
        text.Append<char *>("();");
    }
}

// @ 0x102279f0 forced conv ??$GenNoOp@$0A@@DPCCodeEmitter@@IAEHIABUptrInfo@@PAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=4,5,6; conv ??$GenReadWrite@$00@DPCCodeEmitter@@IAEXHIABUptrInfo@@PAVTuple@@@Z dead=2,3; conv ??$GenSizeCheck@$0A@@DPCCodeEmitter@@IAEXPAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=3,4; frame align pad
template void DPCCodeEmitter::GenMemoryOp<0>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10226be0 forced conv ??$GenNoOp@$00@DPCCodeEmitter@@IAEHIABUptrInfo@@PAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=4,5,6; conv ??$GenMemoryOp@$00@DPCCodeEmitter@@IAEXIABUptrInfo@@PAVTuple@@IIW4BASE_TYPE_ID_TYPE@@I@Z dead=4,5,6,7; conv ??$GenSizeCheck@$00@DPCCodeEmitter@@IAEXPAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=3,4; frame align pad
template void DPCCodeEmitter::GenMemoryOp<1>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10227120 forced conv ??$GenNoOp@$02@DPCCodeEmitter@@IAEHIABUptrInfo@@PAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=4,5,6; conv ??$GenMemoryOp@$02@DPCCodeEmitter@@IAEXIABUptrInfo@@PAVTuple@@IIW4BASE_TYPE_ID_TYPE@@I@Z dead=4,5,6,7; conv ??$GenSizeCheck@$02@DPCCodeEmitter@@IAEXPAVTuple@@IW4BASE_TYPE_ID_TYPE@@I@Z dead=3,4; frame align pad
template void DPCCodeEmitter::GenMemoryOp<3>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x102273f0 open 94% schedule: with the unread tuple of GenNoOp dead and frame align pad forced one byte differs: the loop over the targets jumps back behind the copies of offset, type and count, which c2 moves in front of the loop here and not in the original; no spelling of the copies, the loop or an inline body, barriers, asserts or counts changes that
template void DPCCodeEmitter::GenMemoryOp<4>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
// @ 0x10227710 open 94% schedule: with the unread tuple of GenNoOp dead and frame align pad forced one byte differs: the loop over the targets jumps back behind the copies of offset, type and count, which c2 moves in front of the loop here and not in the original; no spelling of the copies, the loop or an inline body, barriers, asserts or counts changes that
template void DPCCodeEmitter::GenMemoryOp<5>(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
