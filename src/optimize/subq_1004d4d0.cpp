// build: /GS
// @ 0x1004d4d0 forced 0,1,2,3,4,21,5,6/7,8,9,10,11,12,13,14,15,16,17,18,19,20
// OptIdentityCst: the constant c with x op c == x, or 0. OptIdentityCst(unsigned long,
// TupleType) from optimize.obj; the 2005 source (MSVC-2005-Decomp/c2/optimize.c:3926)
// has the same decision, the 2012 build hoists the class test and dispatches floats apart.
#include "tuple.h"
enum {
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPDIV = 0x534,
    OPSHR = 0x537,
};

struct s_realt {
    unsigned short words[6];
};



enum FPMOperation { FPM_OP_3 = 3 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);

extern s_realt Flzero, Flone;

Tuple *__fastcall OptIdentityCst(unsigned long op, TupleType ty)
{
    if (((1u << ty.BaseType()) & 0x1e) != 0) {
        switch (op) {
        case OPMUL: case OPDIV:
            return Tuple::MakeIntConst(ty, 1);
        case OPADD: case OPSUB: case OPSHL: case OPOR: case OPXOR: case OPSHR:
            return Tuple::MakeIntConst(ty, 0);
        case OPAND:
            return Tuple::MakeIntConst(ty, Tuple::FixIval(~0LL, ty));
        }
        return 0;
    }
    if (ty.BaseType() == 5
        || (ty.BaseType() == 0xc && ty.Size() <= 0x10)
        || (ty.BaseType() == 0xd && ty.Size() <= 0x10)) {
        s_realt value;
        switch (op) {
        case OPADD: case OPSUB:
            if (!FPMOperationIsAllowed(FPM_OP_3))
                return 0;
            value = Flzero;
            break;
        case OPMUL: case OPDIV:
            value = Flone;
            break;
        default:
            return 0;
        }
        return Tuple::MakeFloatConst(ty, &value);
    }
    return 0;
}
