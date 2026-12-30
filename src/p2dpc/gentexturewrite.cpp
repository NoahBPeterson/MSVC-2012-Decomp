// Writes the statements that write a texture element in the generated shader.
#include "bitvector.h"
#include <map>
#include <vector>
#include "pool.h"
// Writes the code that stores a tuple into an element of a texture.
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
    TupleType type;
    char field_4[8];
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
    char field_0[0x20];
    int namedBuffers;
    char field_24[0x58];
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
    char *resourceName;
    char field_e4[0xc];
    int usesClasses;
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
    int GenMemResourceNameToTmp(unsigned, const ptrInfo &);
    void GenBaseTypeReinterpreter(BASE_TYPE_ID_TYPE);
    void GenMemResourceLoad(Tuple *, unsigned, int);
    void GenShortVectorType(BASE_TYPE_ID_TYPE, unsigned);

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
class HLSLEmitter : public DPCCodeEmitter {
    virtual void GenInterlockedOp(int, tagSYM *, Tuple *);
    virtual void GenTextureRead(int, unsigned, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    virtual void GenTextureWrite(int, unsigned, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    void GenTextureIndex(unsigned, Tuple *, Tuple *, Tuple *);
};
// @ 0x10233250 forced frame align on
void HLSLEmitter::GenTextureWrite(int useAddress, unsigned number, const ptrInfo &info, Tuple *t, unsigned kind, unsigned dimension, BASE_TYPE_ID_TYPE type, unsigned count)
{
    if (kind == 1) {
        unsigned dimensions = info.dimension;
        BASE_TYPE_ID_TYPE element = info.type;
        unsigned elements = info.count;
        Tuple *x = t->src->next->next;
        Tuple *y = x->next;
        Tuple *z = y->next;
        text.Append<char *>("{");
        GenShortVectorType(element, elements);
        text.Append<char *>(" _value;");
        EndLine();
        GenMemoryOp<5>(t, 2, dimensions, element, elements);
        GenMemResourceNameToTmp(number, info);
        GenTextureIndex(dimensions, x, y, z);
        text.Append<char *>(resourceName);
        text.Append<char *>("[_idx]");
        text.Append<char *>("=");
        text.Append<char *>("_value;");
        EndLine();
        text.Append<char *>("}");
    } else if (!useAddress) {
        text.Append<char *>("_value");
        text.Append<char *>("=");
        GenBaseTypeReinterpreter(type);
        text.Append<char *>("(");
        GenMemResourceLoad(0, 0, 0);
        text.Append<char *>(");");
        EndLine();
    } else {
        Tuple *address = t->src->next;
        if (type != 5) {
            if (count == 1)
                text.Append<char *>("_value");
            else
                text.Append<char *>("_value.x");
            text.Append<char *>("=");
            GenBaseTypeReinterpreter(type);
            text.Append<char *>("(");
            GenMemResourceLoad(address, 0, 0);
            text.Append<char *>(");");
            EndLine();
            if (count > 1) {
                text.Append<char *>("_value.y");
                text.Append<char *>("=");
                GenBaseTypeReinterpreter(type);
                text.Append<char *>("(");
                GenMemResourceLoad(address, 1, 0);
                text.Append<char *>(");");
                EndLine();
            }
            if (count > 2) {
                text.Append<char *>("_value.z");
                text.Append<char *>("=");
                GenBaseTypeReinterpreter(type);
                text.Append<char *>("(");
                GenMemResourceLoad(address, 2, 0);
                text.Append<char *>(");");
                EndLine();
            }
            if (count > 3) {
                text.Append<char *>("_value.w");
                text.Append<char *>("=");
                GenBaseTypeReinterpreter(type);
                text.Append<char *>("(");
                GenMemResourceLoad(address, 3, 0);
                text.Append<char *>(");");
                EndLine();
            }
        } else {
            if (count == 1)
                text.Append<char *>("_value");
            else
                text.Append<char *>("_value.x");
            text.Append<char *>("=");
            GenBaseTypeReinterpreter(type);
            text.Append<char *>("(");
            GenMemResourceLoad(address, 0, 0);
            text.Append<char *>(",");
            GenMemResourceLoad(address, 1, 0);
            text.Append<char *>(");");
            EndLine();
            if (count == 2) {
                text.Append<char *>("_value.y");
                text.Append<char *>("=");
                GenBaseTypeReinterpreter(type);
                text.Append<char *>("(");
                GenMemResourceLoad(address, 2, 0);
                text.Append<char *>(",");
                GenMemResourceLoad(address, 3, 0);
                text.Append<char *>(");");
                EndLine();
            }
        }
    }
}
