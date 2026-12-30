// Writes the interfaces that give read-only and writable buffers the same methods.
#include "bitvector.h"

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
namespace std {
template<class T, class A> class vector {
public:
    void push_back(const T &);
};
template<class T> struct less {
};
template<class A, class B> struct pair {
    A first;
    B second;
};
struct TreeNode {
    TreeNode *left;
    char field_4[0xc];
    unsigned first;
    long second;
};
template<class T> struct _Tree_simple_types {
};
template<class T> class _Tree_val {
};
template<class V> class _Tree_iterator {
public:
    TreeNode *node;
    _Tree_iterator(const _Tree_iterator &other) : node(other.node) {}
};
template<class K, class V, class L, class A, bool M> class _Tmap_traits {
};
template<class T> class _Tree {
public:
    TreeNode *head;
    _Tree_iterator<_Tree_val<_Tree_simple_types<pair<const unsigned, long> > > > find(const unsigned &);
};
}
template<int Pool, class T> class UTCPoolAllocator {
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
typedef std::_Tree<std::_Tmap_traits<unsigned, long, std::less<unsigned>, UTCPoolAllocator<8, std::pair<unsigned, long> >, false> > BufferMap;
struct tagSBVNEXTPOS {
    int field_0[3];
};
struct tagLOOP {
    char field_0[8];
    int field_8;
    char field_c[8];
    tagBLOCK *head;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0xa8];
    tagLOOP *loop;
    char field_b0[8];
    int number;
};
struct tagGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    int field_0[2];
    tagGRAPH *graph;
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *owner;
    char field_10[8];
    Tuple *def;
    char field_1c[0x34];
    unsigned char flags;
};
struct callStubInfo {
    char field_0[0x24];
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
    char field_0[0x7c];
    TupleVector *lines;
};
struct BlockInfo {
    char field_0[0x14];
    int needsCondition;
    char field_18[0x18];
};
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        char field_0[0xc4];
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    void *vtable;
    int field_4;
    tagFUNC *func;
    Tuple *current;
    int field_10;
    PosState *state;
    TextBuffer text;
    BlockInfo *blocks;
    char field_e0[0x18];
    int hasSideEffects;
protected:
    void GenDefaultPrimType();
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
};
class HLSLEmitter : public DPCCodeEmitter {
    void GenBufferInterfaceDecls();
    void GenInterlockedMethodForInterface(unsigned short);
};
// @ 0x1022e820 exact
void HLSLEmitter::GenBufferInterfaceDecls()
{
    text.Append<char *>("interface ");
    text.Append<char *>("ROBufferInterface");
    text.Append<char *>("{");
    EndLine();
    GenDefaultPrimType();
    text.Append<char *>("Load");
    text.Append<char *>("(");
    GenDefaultPrimType();
    text.Append<char *>("idx);");
    EndLine();
    text.Append<char *>("};");
    EndLine();
    text.Append<char *>("interface ");
    text.Append<char *>("RWBufferInterface");
    text.Append<char *>("{");
    EndLine();
    GenDefaultPrimType();
    text.Append<char *>("Load");
    text.Append<char *>("(");
    GenDefaultPrimType();
    text.Append<char *>("idx);");
    EndLine();
    text.Append<char *>("void ");
    text.Append<char *>("Store");
    text.Append<char *>("(");
    GenDefaultPrimType();
    text.Append<char *>("idx, ");
    GenDefaultPrimType();
    text.Append<char *>("val);");
    EndLine();
    if (sub_102342d0()->interlocked) {
        GenInterlockedMethodForInterface(0x96d);
        GenInterlockedMethodForInterface(0x96e);
        GenInterlockedMethodForInterface(0x96f);
        GenInterlockedMethodForInterface(0x970);
        GenInterlockedMethodForInterface(0x971);
        GenInterlockedMethodForInterface(0x972);
        GenInterlockedMethodForInterface(0xb7e);
        GenInterlockedMethodForInterface(0xb7f);
        GenInterlockedMethodForInterface(0xb80);
        GenInterlockedMethodForInterface(0xb81);
    }
    text.Append<char *>("};");
    EndLine();
}
