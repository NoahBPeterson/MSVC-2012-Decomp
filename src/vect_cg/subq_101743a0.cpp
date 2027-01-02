// build: /EHs-c-
// VECT_GenLoadIntrinsic (vect_cg.obj): the code for a vector load. Consecutive elements are read by one
// intrinsic; others get an address each, a copy of the leaf's address tree with the loop's variable moved on.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "pool.h"
#include "symbol.h"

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
struct Subscript {
    char field_0[0x20];
    int stride;                     // 0x20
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
    int width = VECT_CgGetMemoryOperationWidth(leaf, ((VectorLoop *)t->loop)->type, size);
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
        Subscript *last = GetLastSubscript((Subscript *)leaf->field_14);
        int count = width / leaf->type.Size() / 8;
        TupleVector addresses(count);
        for (int i = 1; i < count; i++) {
            Tuple *first, *tail;
            tagSYM *sym = leaf->src->src->sym;
            SduReplicatePureTree(sym, &first, &tail);
            Tuple *copy = first;
            Tuple::InsertListAfter(leaf->prev, copy, 0);
            int number = ((VectorLoop *)t->loop)->iv->sym->number_int;
            Tuple *end = tail->next;
            Tuple *next;
            for (; copy != end; copy = next) {
                next = copy->next;
                if (copy->flags & 1) {
                    Tuple *nextSource;
                    for (Tuple *source = copy->src; source; source = nextSource) {
                        nextSource = source->next;
                        if (source->kind == 2 && source->sym->number_int == number) {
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
        TupleType narrow((TyBaseType)type.Base(), size / 8);
        result = Tuple::MakeTmpUnary(0x514, narrow, result->dst, Tuple::InsertBefore, leaf);
    }
    leaf->field_24_bool = true;
    findUse(leaf)->field_24_bool = true;
    return result;
}
