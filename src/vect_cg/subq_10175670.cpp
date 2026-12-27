// build: /EHs-c-
// VECT_GenStoreIntrinsic (vect_cg.obj): the code for a vector store, like VECT_GenLoadIntrinsic. Consecutive
// elements are written by one intrinsic; others get an address each, a copy of the address tree with the loop's
// variable moved on, and are written from a variable that holds the vector.
#include "pool.h"

// The library's vector with what is used here: its constructor and _Tidy are calls in the original, the rest is inlined.
namespace std {
template <class T, class Allocator> class vector {
    T *first, *last, *end;
protected:
    void _Tidy();
public:
    explicit vector(unsigned count);
    __forceinline ~vector() { _Tidy(); }
    __forceinline T &operator[](unsigned index) { return first[index]; }
};
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
enum ISA_AVAILABILITY { ISA_NONE = 0 };
enum TyBaseType { VectorFloat = 12, VectorDouble, VectorInteger };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    __forceinline void Init(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TyBaseType Kind() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple;
struct Subscript {
    char field_0[0x20];
    int stride;                     // 0x20
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
    int field_1c;
    int number;                     // 0x20
};
struct InductionVariable {
    char field_0[0x24];
    tagSYM *sym;                    // 0x24
};
struct VectorLoop {
    char field_0[0x20];
    InductionVariable *iv;          // 0x20
    char field_24[0x7c];
    TupleType type;                 // 0xa0
};
class Tuple {
public:
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned long opcode;           // 8
    unsigned char kind;             // c
    unsigned char flags;            // d
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 10
    Subscript *subscript;           // 14
    Tuple *prev;                    // 18
    int field_1c;
    int line;                       // 20
    union { tagSYM *sym; bool field_24; };  // 0x24
    unsigned pas;                   // 28
    int field_2c;
    Tuple *src;                     // 30
    Tuple *dst;                     // 34
    int field_38;
    VectorLoop *loop;               // 3c

    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
int VECT_CgGetMemoryOperationWidth(Tuple *, TupleType, int);
TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);
bool VECT_ContiguousMemoryAccess(Tuple *, Tuple *);
unsigned ItfNewPAS(unsigned, long, unsigned);
Subscript *GetLastSubscript(Subscript *);
Tuple *SduReplicatePureTree(tagSYM *, Tuple **, Tuple **);
Tuple *VECT_CgGetVectorSource(Tuple *);
void VECT_CgMdStoreNoncontiguous(Tuple *, Tuple **, Tuple *);

// @ 0x10175670 forced 0,2,3,18,1,4,5,6,7,8,9,12,13,14,15,16,17,10,11; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; speed off; counts entry=0 fill; frame align pad; reg s824 esi; reg t632 eax; reg t631 edx; reg _bytes$1 edx; reg t655 eax
void VECT_GenStoreIntrinsic(Tuple *t, Tuple *leaf, int size, ISA_AVAILABILITY isa)
{
    int width = VECT_CgGetMemoryOperationWidth(leaf, t->loop->type, size);
    TupleType type;
    {
        TupleType vector = VECT_CgVectorizeType(leaf->type, width, 0);
        type = vector;
    }
    Tuple *value = VECT_CgGetVectorSource(leaf->src);
    if (width < size)
        value = Tuple::MakeTmpUnary(0x514, type, value, Tuple::InsertBefore, leaf)->dst;
    if (VECT_ContiguousMemoryAccess(leaf, t)) {
        Tuple *address = leaf->dst->src;
        unsigned short number = vectorOpcodeTable.match(0x513, leaf->type, width, isa);
        address = Tuple::MakeTmpUnary(0x50d, address->type, address, Tuple::InsertBefore, leaf);
        value = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertAfter, address);
        Tuple *symbols = Tuple::MakeSymSet(ItfNewPAS(leaf->dst->pas, 0, type.Size()));
        Tuple::MakeIntrinsic(number, type, symbols, address->dst, value->dst,
                             Tuple::InsertAfter, value);
    } else {
        Subscript *last = GetLastSubscript(leaf->subscript);
        Tuple *variable = Tuple::MakeTmpVar(value->type);
        Tuple::MakeUnary(0x510, value->type, variable, value, Tuple::InsertBefore, leaf);
        int count = width / leaf->type.Size() / 8;
        TupleVector addresses(count);
        for (int i = 1; i < count; i++) {
            Tuple *first, *tail;
            tagSYM *sym = leaf->dst->src->sym;
            SduReplicatePureTree(sym, &first, &tail);
            Tuple *copy = first;
            Tuple::InsertListAfter(leaf->prev, copy, 0);
            int number = t->loop->iv->sym->number;
            Tuple *end = tail->next;
            Tuple *next;
            for (; copy != end; copy = next) {
                next = copy->next;
                if (copy->flags & 1) {
                    Tuple *nextSource;
                    for (Tuple *source = copy->src; source; source = nextSource) {
                        nextSource = source->next;
                        if (source->kind == 2 && source->sym->number == number) {
                            Tuple *moved = Tuple::MakeTmpBinary(0x52c, source->type, source,
                                Tuple::MakeIntConst(source->type, i), Tuple::InsertBefore, copy);
                            Tuple::ReplaceSrc(copy, source, moved->dst);
                        }
                    }
                }
            }
            unsigned short bytes = leaf->type.Size();
            unsigned old = leaf->dst->pas;
            unsigned pas = ItfNewPAS(old, last->stride * i, bytes);
            addresses[i] = Tuple::MakeIndir(0x4fe, leaf->type, 0, 0, tail->dst, 0, pas, 0xff);
        }
        addresses[0] = leaf->dst;
        VECT_CgMdStoreNoncontiguous(variable, &addresses[0], leaf);
    }
    Tuple::Unlink(leaf);
}
