// build: ltcg
// Scalar reduction code generation for a vectorised reduction (vect_cg.obj).
#include "tuple.h"
struct tagSYM;
struct s_realt;

enum ISA_AVAILABILITY { ISA_NONE = 0 };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
extern s_realt Flzero;

struct tagSYM {
    char field_0[0x20];
    int field_20;
};


// The record a reduction tuple points at (Tuple +0x3c), read at +0xc/+0x1c/+0x28/+0x5c.
struct tagReduction {
    char field_0[0xc];
    tagReduction *field_c;
    char field_10[0xc];
    tagReduction *field_1c;
    char field_20[8];
    int field_28;
    char field_2c[0x30];
    Tuple *field_5c;
};

typedef void (*Insert)(Tuple *, Tuple *);

unsigned char __fastcall sub_10176e50(Tuple *, Tuple *);
TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);
// The first argument is not read (the original leaves ecx as it is); which one it was is not known.
Tuple *VECT_UnrollReduction(Tuple *, Tuple *, Tuple *, Tuple *, int, ISA_AVAILABILITY);
void VECT_CgReductionVectorToScalar(Tuple *, Tuple *, Tuple *, Tuple *, int, ISA_AVAILABILITY);

// Returns its argument: the result of the call stays a temporary, and the copy of it is what the function works on.
static __forceinline TupleType Same(TupleType type) { return type; }

// @ 0x10176b90 forced 0,2,3,4,5,6,7,11,8,9,13,12,14,15,17,18,19,16,10/1; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; conv ?VECT_UnrollReduction@@YIPAVTuple@@PAV1@000HW4ISA_AVAILABILITY@@@Z dead=0,5; conv ?VECT_CgReductionVectorToScalar@@YIXPAVTuple@@000HW4ISA_AVAILABILITY@@@Z dead=5; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; headmerge L11#1 off; reg last edi; reg p esi; reg intrinsic ecx; reg t466 edx
void __fastcall VECT_GenerateScalarReductionCode(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                                                int width, ISA_AVAILABILITY isa)
{
    unsigned char flag = sub_10176e50(d, e);
    TupleType type = c->type;
    TupleType vecType(Same(VECT_CgVectorizeType(type, width, 0)));
    Tuple *tmp = Tuple::MakeTmpVar(vecType);
    unsigned short op = vectorOpcodeTable.match(0x56c, type, width, isa);
    Tuple *intrinsic = Tuple::MakeIntrinsic(op, vecType, tmp, Tuple::InsertBefore, a);
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, c->dst, Tuple::InsertBefore, intrinsic);
    Tuple::AppendSrc(intrinsic, copy->dst);
    Tuple *zero;
    if ((type.bits & 0x1f000) == 0x5000)
        zero = Tuple::MakeFloatConst(c->type, &Flzero);
    else
        zero = Tuple::MakeIntConst(c->type, 0);
    unsigned size = type.bits & 0xfff;
    __assume(size != 0);
    int count = (int)(vecType.bits & 0xfff) / (int)size;
    for (int i = 1; i < count; i++) {
        Tuple *part = Tuple::MakeTmpUnary(0x50d, type, zero, Tuple::InsertBefore, intrinsic);
        Tuple::AppendSrc(intrinsic, part->dst);
    }
    Tuple *last = 0;
    for (Tuple *p = e->src; p != 0; p = p->next) {
        if (p->kind == 2 && p->sym->field_20 == c->dst->sym->field_20) {
            last = p;
            break;
        }
    }
    Tuple::ReplaceAndUnlinkSrc(e, last, tmp);
    Tuple::ReplaceAndUnlinkDst(e, e->dst, tmp);
    Tuple *unrolled = flag ? VECT_UnrollReduction(d, c, intrinsic, e, width, isa) : 0;
    VECT_CgReductionVectorToScalar(d, ((tagReduction *)a->field_3c)->field_5c, tmp, unrolled, width, isa);
    if (flag) {
        ((tagReduction *)a->field_3c)->field_1c->field_28 <<= 1;
        ((tagReduction *)a->field_3c)->field_c->field_28 <<= 1;
    }
    Tuple::Remove(b, 0);
}
