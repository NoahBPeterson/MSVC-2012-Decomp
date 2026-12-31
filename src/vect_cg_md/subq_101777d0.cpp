// Loads the elements of a vector from separate addresses and builds the vector.
//
// Vectors of two elements of some types go to the helpers of load_pair_b167.cpp,
// declared here by address. They return the tuple that they build: the original
// jumps past the load of the result after each of them.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;

enum ISA_AVAILABILITY { ISA_NONE = 0 };



namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    _Ty &operator[](unsigned i) { return _Myfirst[i]; }
};
}

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
unsigned __fastcall ItfNewPAS(unsigned, long, unsigned);

// Copies the type out of a call's result, which then stays in memory until its
// first use.
static __forceinline TupleType Same(TupleType type) { return type; }
extern TupleType g_103f38c4;
extern const TupleType g_103fa87c;
extern TupleType g_103fa894;
extern TupleType g_103fa898;
extern TupleType g_103fa89c;

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > BaseVector;

// The third argument of these is not used.
Tuple *sub_10254da0(BaseVector &, Tuple *, Tuple *, int, int);
Tuple *sub_10254e90(BaseVector &, Tuple *, Tuple *, int, int);
Tuple *sub_10178da0(BaseVector &, Tuple *, Tuple *, int, int);

// @ 0x101777d0 forced 0,9,10,11,12,13,1,3,4,5,6,7/2,8; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@P6IXPAV1@1@Z1@Z dead=2; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@0HW4ISA_AVAILABILITY@@@Z dead=0,5; conv ?sub_10254da0@@YIPAVTuple@@AAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@PAV1@1HH@Z dead=2,4; conv ?sub_10254e90@@YIPAVTuple@@AAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@PAV1@1HH@Z dead=2; conv ?sub_10178da0@@YIPAVTuple@@AAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@PAV1@1HH@Z dead=2; reg t438 edx; reg t439 eax; spill _offset$1
Tuple *__fastcall VECT_CgMdLoadNoncontiguous(BaseVector &bases, Tuple *t, int width,
                                             int pair_width, int stride, ISA_AVAILABILITY isa)
{
    int count = (int)(bases._Mylast - bases._Myfirst);
    TupleType &type = t->type;
    TupleType value_type = type;
    // Two-element vectors of a few types have their own builders.
    if (count == 2) {
        int single = TupleType::EquivType(type, g_103f38c4);
        if (single)
            return sub_10254da0(bases, t, 0, pair_width, 0);
        if (TupleType::EquivType(type, g_103fa87c) ||
            TupleType::EquivType(type, g_103fa894))
            return sub_10254e90(bases, t, 0, pair_width, stride);
        if (TupleType::EquivType(type, g_103fa898) ||
            TupleType::EquivType(type, g_103fa89c))
            return sub_10178da0(bases, t, 0, pair_width, stride);
    }
    // No code: it keeps the vector's type out of a register, in the parameter's slot.
    __assume(t != 0);
    // The general case: the intrinsic that builds the vector, then one load of
    // each element into it.
    TupleType vector(Same(VECT_CgVectorizeType(value_type, width, 0)));
    unsigned short op = vectorOpcodeTable.match(0x56c, value_type, value_type, width, isa);
    Tuple *instr = Tuple::MakeTmpIntrinsic(op, vector, Tuple::InsertBefore, t);
    // `width` counts the elements from here on, as in the original.
    width = 0;
    if (width < count) {
        int offset = 0;
        do {
            unsigned pas = ItfNewPAS(t->src->field_28, offset, type.Size());
            Tuple *address = Tuple::MakeIndir(0x4fe, type, 0, 0, bases[width], 0, pas, 0xff);
            Tuple *load = Tuple::MakeTmpUnary(0x512, value_type, address, Tuple::InsertBefore, instr);
            Tuple *copy = Tuple::MakeTmpUnary(0x50d, value_type, load->dst, Tuple::InsertBefore, instr);
            Tuple::PrependSrc(instr, copy->dst);
            width++;
            offset += stride;
        } while (width < count);
    }
    return instr;
}
