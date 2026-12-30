// Writes the assignment for an operation on the tag of a pointer.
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
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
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
    static int IsTuplePtr(Tuple *);
    void GenMultibyteAssign(Tuple *, Tuple *, int);
    void GenOperator(unsigned long);
    void GenTagOp(Tuple *);
    void GenVarDecl(Tuple *, int);
    void GenVarUse(Tuple *, int, int, int);
    __forceinline void EndLine()
    {
        state->lines->push_back(current);
        text.NewLine();
    }
};
int sub_10234a50(Tuple *);
static __forceinline int InSigned(int kind, int kinds)
{
    return 1 << kind & kinds;
}
// @ 0x10232c70 exact
void DPCCodeEmitter::GenTagOp(Tuple *t)
{
    Tuple *dst = t->dst;
    int opcode = t->opcode;
    if (opcode == 0x510 || opcode == 0x50d || opcode == 0x52c || opcode == 0x52d) {
        Tuple *left = t->src;
        Tuple *right = left->next;
        if (!(dst->sym->flags & 1))
            return;
        if (InSigned((signed char)dst->kind, 6) && dst->sym->def)
            GenVarDecl(dst, 1);
        GenVarUse(dst, 0, 1, 0);
        text.Append<char *>("=");
        if (IsTuplePtr(left))
            GenVarUse(left, 1, 1, 0);
        else
            text.Append<char *>("0");
        if (right) {
            GenOperator(opcode);
            if (IsTuplePtr(right))
                GenVarUse(right, 1, 1, 0);
            else
                text.Append<char *>("0");
        }
        text.Append<char *>(";");
        EndLine();
    } else if (opcode == 0x525 && (unsigned short)(dst->type.bits & 0xfff) >= 8) {
        if (!(dst->sym->owner->flags & 4))
            return;
        if (InSigned((signed char)dst->kind, 6) && dst->sym->def)
            GenVarDecl(dst, 1);
        GenMultibyteAssign(dst, t->src, 1);
    } else {
        if (!dst || !sub_10234a50(dst) || !(dst->sym->flags & 1))
            return;
        if (InSigned((signed char)dst->kind, 6) && dst->sym->def)
            GenVarDecl(dst, 1);
        GenVarUse(dst, 0, 1, 0);
        text.Append<char *>("=");
        text.Append<char *>("0;");
        EndLine();
    }
}
