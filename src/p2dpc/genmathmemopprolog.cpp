// build: ltcg
// Declares the temporaries for an operation on shared memory and writes the call up to its closing bracket.
#include <map>
#include <vector>
#include "pool.h"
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
struct tagBV {
    void *words;
    unsigned char pool;
};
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
struct PosState {
    char field_0[0x7c];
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
    char field_e0[8];
    int dwordAddresses;
    char field_ec[8];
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
    void GenDoubleAssignRhs(Tuple *);
    int GenAssignmentOperator(Tuple *);

    void GenVarUse(Tuple *, int, int, int);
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
#include "intrinfo.h"
int sub_102348f0(unsigned short);
__declspec(noinline) int sub_102349c0(unsigned short op)
{
    if (op == 0x97b)
        return 1;
    int result = 0;
    if ((Intrin_attrs[op].flags & 15) == 11)
        result = 1;
    return result;
}
class HLSLEmitter : public DPCCodeEmitter {
    virtual void GenMathMemOpProlog(Tuple *);
};
// @ 0x10230f40 forced frame align on
void HLSLEmitter::GenMathMemOpProlog(Tuple *t)
{
    unsigned short op = t->intrinNum;
    int isDouble = sub_102349c0(op);
    Tuple *second = 0;
    Tuple *first = t->src;
    if (op == 0x9d1 || op == 0xa18)
        second = first->next;
    Tuple *dst = t->dst;
    if (dst)
        dst = (signed char)((1u << dst->kind) & 6) ? dst : 0;
    int scalar = op == 0x98e || op == 0x9d8 || op == 0xa1f;
    text.Append<char *>("{ ");
    if (isDouble) {
        if (dst || scalar)
            text.Append<char *>("double tmpRet;");
        text.Append<char *>("double tmpV1");
        text.Append<char *>("=");
        GenDoubleAssignRhs(first);
        EndLine();
        if (second) {
            text.Append<char *>("double tmpV2");
            text.Append<char *>("=");
            GenDoubleAssignRhs(second);
            EndLine();
        }
    } else if (scalar) {
        text.Append<char *>("float tmpRet;");
    }
    if (op == 0x9b9 || op == 0xa00 || op == 0x9c1 || op == 0xa08 || op == 0x9d1 || op == 0xa18)
        text.Append<char *>("int tmpOut;");
    else if (isDouble)
        text.Append<char *>("double tmpOut;");
    else
        text.Append<char *>("float tmpOut;");
    int close = 0;
    if (dst && !scalar) {
        if (isDouble) {
            text.Append<char *>("tmpRet");
            text.Append<char *>("=");
        } else {
            GenVarUse(dst, 0, 0, 0);
            close = GenAssignmentOperator(dst);
        }
    }
    if (sub_102348f0(op)) {
        text.Append<char *>("__dpc_");
        text.Append<char *>((char *)Intrin_attrs[op].name);
    } else {
        text.Append<char *>((char *)Intrin_attrs[op].name);
    }
    text.Append<char *>("(");
    if (isDouble)
        text.Append<char *>("tmpV1");
    else
        GenVarUse(first, 0, 0, 0);
    text.Append<char *>(",");
    if (second) {
        if (isDouble)
            text.Append<char *>("tmpV2");
        else
            GenVarUse(second, 0, 0, 0);
        text.Append<char *>(",");
    }
    text.Append<char *>("tmpOut");
    if (scalar)
        text.Append<char *>(", tmpRet");
    text.Append<char *>(")");
    if (close)
        text.Append<char *>(")");
    text.Append<char *>(";");
    EndLine();
}
