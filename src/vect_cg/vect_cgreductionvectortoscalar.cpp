// Reduces a vector to a scalar: adds the partial sums if there are two, then extracts the first element before the given tuple.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
// @ 0x10176d60 forced conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align pad
void VECT_CgReductionVectorToScalar(Tuple *t, Tuple *before, Tuple *vector, Tuple *other, int width, ISA_AVAILABILITY isa)
{
    TupleType type = vector->type;
    TupleType scalarType = t->type;
    if (other) {
        unsigned short number = vectorOpcodeTable.match(0x52c, scalarType, width, isa);
        Tuple *left = Tuple::MakeTmpUnary(0x50d, type, vector, Tuple::InsertBefore, before);
        Tuple *right = Tuple::MakeTmpUnary(0x50d, type, other->dst, Tuple::InsertBefore, before);
        Tuple::MakeIntrinsic(number, type, vector, left->dst, right->dst, Tuple::InsertBefore, before);
    }
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, vector, Tuple::InsertBefore, before);
    Tuple *scalar = Tuple::MakeTmpIntrinsic(0xc09, scalarType, copy->dst, Tuple::InsertBefore, before);
    Tuple::ReplaceAndUnlinkSrc(t, t->src, scalar->dst);
    Tuple::Unlink(t);
    Tuple::InsertBefore(before, t);
}
