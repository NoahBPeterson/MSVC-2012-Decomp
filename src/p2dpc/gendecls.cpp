// Writes the declarations at the start of the shader's main function.
#include "bitvector.h"

struct tagBLOCK;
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
struct tagSYMWALKDATA;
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
    static void MarkSymToDeclCallback(tagSYMWALKDATA *);
    void GenDeclFromBaseSym(tagSYM *);
    void GenDecls();
    void GenDefaultPrimType();
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
};
enum tagMEMPOOL { POOL_0 };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SymWalkFunction(tagFUNC *, void (*)(tagSYMWALKDATA *), int);
tagSYM *SymKeyToSym(unsigned long);
// @ 0x1022f540 exact
void DPCCodeEmitter::GenDecls()
{
    sub_102342d0()->sym = sub_102342d0()->sym->owner;
    tagBV *symbols = BvAllocPbv(POOL_0);
    symbols->pool = 0;
    sub_102342d0()->symbols = symbols;
    SymWalkFunction(func, MarkSymToDeclCallback, 0);
    GenDefaultPrimType();
    text.Append<char *>("__dummy_oob");
    text.Append<char *>("=1;");
    EndLine();
    tagSBVNEXTPOS position;
    for (unsigned long n = SbvNextEx(sub_102342d0()->symbols, &position); n != -1; n = SbvNextEx(0, &position))
        GenDeclFromBaseSym(SymKeyToSym(n));
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (block->loop && (block->loop->head != block || block->loop->field_8))
            continue;
        int number = block->number;
        if (!blocks[block->number].needsCondition)
            continue;
        text.Format("bool __block_cond_var_%d", number);
        text.Append<char *>("=");
        text.Append<char *>("false;");
        EndLine();
    }
    if (hasSideEffects) {
        text.Append<char *>("uint __tmp_sum");
        text.Append<char *>("=");
        text.Append<char *>("0;");
        EndLine();
        text.Append<char *>("bool __side_effects_cond_var");
        text.Append<char *>("=");
        std::TreeNode *first = sub_102342d0()->buffers->head->left;
        text.Format("(%s%d[%d] == %d) && ((%s.x == 0) && (%s.y == 0) && (%s.z == 0));", "_const_buffer_",
                    first->first, 0, -2, "DTid", "DTid", "DTid");
        EndLine();
    }
}
