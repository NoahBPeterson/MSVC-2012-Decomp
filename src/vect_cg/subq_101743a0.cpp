// build: /EHs-c-
// VECT_GenLoadIntrinsic (vect_cg.obj): the code for a vector load. Consecutive elements are read by one
// intrinsic; others get an address each, a copy of the leaf's address tree with the loop's variable moved on.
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
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static void InsertBefore(Tuple *, Tuple *);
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
Tuple *VECT_CgMdLoadNoncontiguous(TupleVector &, Tuple *, int, int, int, ISA_AVAILABILITY);

static __forceinline Tuple *findUse(Tuple *leaf)
{
    Tuple *use;
    return Tuple::FindUse(leaf, &use);
}

// @ 0x101743a0 forced 0,1,17,19,2,3,4,5,6,7,10,11,12,13,14,15,16,8,9,18; counts entry=0 fill; speed off; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?VECT_CgMdLoadNoncontiguous@@YIPAVTuple@@AAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@PAV1@HHHW4ISA_AVAILABILITY@@@Z dead=5; frame align pad; reg s713 esi; reg t534 eax; reg t533 edx
Tuple *VECT_GenLoadIntrinsic(Tuple *t, Tuple *leaf, int size, ISA_AVAILABILITY isa)
{
    int width = VECT_CgGetMemoryOperationWidth(leaf, t->loop->type, size);
    TupleType type;
    {
        TupleType vector = VECT_CgVectorizeType(leaf->type, width, 0);
        type = vector;
    }
    Tuple *result;
    if (VECT_ContiguousMemoryAccess(leaf, t)) {
        unsigned short number = vectorOpcodeTable.match(0x512, leaf->type, width, isa);
        Tuple *address = leaf->src->src;
        address = Tuple::MakeTmpUnary(0x50d, address->type, address, Tuple::InsertBefore, leaf);
        result = Tuple::MakeTmpIntrinsic(number, type, address->dst, Tuple::InsertBefore, leaf);
        Tuple::AppendSrc(result, Tuple::MakeSymSet(ItfNewPAS(leaf->src->pas, 0, type.Size())));
    } else {
        Subscript *last = GetLastSubscript(leaf->subscript);
        int count = width / leaf->type.Size() / 8;
        TupleVector addresses(count);
        for (int i = 1; i < count; i++) {
            Tuple *first, *tail;
            tagSYM *sym = leaf->src->src->sym;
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
            _ReadWriteBarrier(); // reads tail again
            addresses[i] = tail->dst;
        }
        addresses[0] = leaf->src->src->sym->def->dst;
        result = VECT_CgMdLoadNoncontiguous(addresses, leaf, width, size, last->stride, isa);
    }
    if (width < size) {
        TupleType narrow;
        narrow.Init(type.Kind(), size / 8);
        result = Tuple::MakeTmpUnary(0x514, narrow, result->dst, Tuple::InsertBefore, leaf);
    }
    leaf->field_24 = true;
    findUse(leaf)->field_24 = true;
    return result;
}
