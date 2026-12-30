// Writes the macros for buffer loads, stores and interlocked operations into the generated shader.
#include "bitvector.h"
#include <map>
#include <vector>
#include "pool.h"
// Writes the macros through which the shader reads, writes and updates its buffers.
enum BASE_TYPE_ID_TYPE { BT_INVALID };
struct ptrInfo;
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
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
struct tagSBVNEXTPOS {
    tagBV *words;
    unsigned long number;
    unsigned long bits;
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *owner;
    char field_10[8];
    Tuple *def;
    char field_1c[0x1c];
    unsigned number;
    tagBV *targets;
    char field_40[0x10];
    unsigned char flags;
};
struct callStubInfo {
    char field_0[0x20];
    int namedBuffers;
    tagSYM *sym;
    unsigned buffer;
    unsigned first;
    unsigned last;
    int field_34;
    int interlocked;
    char field_3c[0x24];
    tagBV *symbols;
    char field_64[0x1c];
    BufferMap *buffers;
};
callStubInfo *sub_102342d0();
struct PosState {
    char field_0[0x38];
    int interlocked;
    char field_3c[0x40];
    TupleVector *lines;
};
struct tagFUNC;
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        char field_0[0xc0];
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    int field_4;
    tagFUNC *func;
    Tuple *current;
    BufferMap *infos;
    PosState *state;
    TextBuffer text;
    unsigned bufferCount;
    void *blocks;
    char field_e0[0x14];
    tagBV *allTargets;
    int hasSideEffects;
protected:
    virtual void Slot0();
    virtual void Slot4();
    virtual void Slot8();
    virtual void SlotC();
    virtual void GenMathMemOpProlog(Tuple *);
    virtual void Slot14();
    virtual int GenMathMemOpEpilog(Tuple *);
    void GenBufferMemOpMacros();

    template<int Op> void GenMemoryOp(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> void GenMemoryOp(unsigned, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> int GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> void GenSizeCheck(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    template<int Op> void GenReadWrite(int, unsigned, const ptrInfo &, Tuple *);
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
    __forceinline const ptrInfo &InfoOf(unsigned number)
    {
        // The original keeps the iterator in memory although nothing reads it again.
        BufferMap::_Nodeptr node = infos->find(number)._Ptr;
        BufferMap::_Nodeptr volatile found = node;
        return *(const ptrInfo *)&node->_Myval.second;
    }
};
// @ 0x1022ea50 forced frame align on
void DPCCodeEmitter::GenBufferMemOpMacros()
{
    text.Append<char *>("#define ");
    text.Append<char *>("LOAD_WITH_SUBSCRIPT_OP");
    text.Append<char *>("(_R, _I)  (_R[_I])");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("STORE_WITH_SUBSCRIPT_OP");
    text.Append<char *>("(_R, _I, _V)  _R[_I] = (_V)");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("LOAD_WITH_FUNC_CALL");
    text.Append<char *>("(_R, _I)  (_R.Load(_I))");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("STORE_WITH_FUNC_CALL");
    text.Append<char *>("(_R, _I, _V)  _R.Store((_I), (_V))");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("LOAD_FROM_D3D_BUFFER");
    text.Append<char *>(" ");
    text.Append<char *>("LOAD_WITH_FUNC_CALL");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("STORE_TO_D3D_BUFFER");
    text.Append<char *>(" ");
    text.Append<char *>("STORE_WITH_FUNC_CALL");
    EndLine();
    EndLine();
    if (sub_102342d0()->namedBuffers) {
    text.Append<char *>("#define ");
    text.Append<char *>("LOAD_FROM_BUFFER");
    text.Append<char *>(" ");
    text.Append<char *>("LOAD_WITH_FUNC_CALL");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("STORE_TO_BUFFER");
    text.Append<char *>(" ");
    text.Append<char *>("STORE_WITH_FUNC_CALL");
    EndLine();
    } else {
    text.Append<char *>("#define ");
    text.Append<char *>("LOAD_FROM_BUFFER");
    text.Append<char *>(" ");
    text.Append<char *>("LOAD_FROM_D3D_BUFFER");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("STORE_TO_BUFFER");
    text.Append<char *>(" ");
    text.Append<char *>("STORE_TO_D3D_BUFFER");
    EndLine();
    }
    if (state->interlocked) {
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_2_ARGS_WITH_FREE_FUNC");
    text.Append<char *>("(_OP, _R, _I, _P0, _P1)  _OP(_R[_I], (_P0), (_P1))");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_3_ARGS_WITH_FREE_FUNC");
    text.Append<char *>("(_OP, _R, _I, _P0, _P1, _P2)  _OP(_R[_I], (_P0), (_P1), (_P2))");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_2_ARGS_WITH_MEMBER_FUNC");
    text.Append<char *>("(_OP, _R, _I, _P0, _P1)   _R._OP((_I), (_P0), (_P1))");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_3_ARGS_WITH_MEMBER_FUNC");
    text.Append<char *>("(_OP, _R, _I, _P0, _P1, _P2)  _R._OP((_I), (_P0), (_P1), (_P2))");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_ON_D3D_BUFFER_2_ARGS");
    text.Append<char *>(" ");
    text.Append<char *>("INTERLOCKED_OP_2_ARGS_WITH_MEMBER_FUNC");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_ON_D3D_BUFFER_3_ARGS");
    text.Append<char *>(" ");
    text.Append<char *>("INTERLOCKED_OP_3_ARGS_WITH_MEMBER_FUNC");
    EndLine();
    if (sub_102342d0()->namedBuffers) {
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_ON_BUFFER_2_ARGS");
    text.Append<char *>(" ");
    text.Append<char *>("INTERLOCKED_OP_2_ARGS_WITH_MEMBER_FUNC");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_ON_BUFFER_3_ARGS");
    text.Append<char *>(" ");
    text.Append<char *>("INTERLOCKED_OP_3_ARGS_WITH_MEMBER_FUNC");
    EndLine();
    } else {
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_ON_BUFFER_2_ARGS");
    text.Append<char *>(" ");
    text.Append<char *>("INTERLOCKED_OP_ON_D3D_BUFFER_2_ARGS");
    EndLine();
    text.Append<char *>("#define ");
    text.Append<char *>("INTERLOCKED_OP_ON_BUFFER_3_ARGS");
    text.Append<char *>(" ");
    text.Append<char *>("INTERLOCKED_OP_ON_D3D_BUFFER_3_ARGS");
    EndLine();
    }
    }
    EndLine();
}
