// Expands setjmp: puts the frame and the buffer into the argument registers and calls the library function.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

struct tagSYM {
    char field_0[0x64];
};
struct tagSYMBOL;
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags_e4;
    unsigned flags_e8;
};
extern TupleType g_103fa5bc;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
tagSYM *SymMakeTmpVar(TupleType);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMOVorLEA(Tuple *);
Tuple *LoMakeCall(unsigned long, TupleType, Tuple *dst, Tuple *address, unsigned char convention,
                  void (*)(Tuple *, Tuple *), Tuple *where);
void LoAddCallSrcDst(Tuple *);

// Whether a leaf names a symbol; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int NamesSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline tagSYM *Registers()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->registers;
}

// @ 0x100e8880 forced 0,1,2,3,4,5,7,15,8,9,12,13,10,11,14,6; conv ?LoMakeCall@@YIPAVTuple@@KVTupleType@@PAV1@1EP6IX11@Z1@Z dead=0,4,5; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align pad; reg t553#3 ecx
Tuple *CgiSetjmp(tagSYMBOL *function, Tuple *t, Tuple **args)
{
    Tuple *result = t->dst;
    Tuple *dst = result;
    if (result && NamesSymbol(result)) {
        TupleType type = result->type;
        result = LoMakeTmpVarReg(type);
        result->reg = RegGetSubReg(&Registers()[1], type.Size() * 8, 0);
        Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertAfter, t);
    }
    Tuple *buffer = Tuple::MakeReg(0x4fb, g_103fa5bc, SymMakeTmpVar(g_103fa5bc), &tlsContext.registers[2]);
    Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, buffer, args[0], Tuple::InsertBefore, t);
    Tuple *frame = Tuple::MakeReg(0x4fb, g_103fa5bc, SymMakeTmpVar(g_103fa5bc), &tlsContext.registers[3]);
    unsigned long base = (tlsContext.func->flags_e4 & 0x1000) || (tlsContext.func->flags_e8 & 0x100) ? 6 : 5;
    Tuple::MakeUnary(0x13b, g_103fa5bc, frame, Tuple::MakePhysReg(base, g_103fa5bc), Tuple::InsertBefore, t);
    Tuple *call = LoMakeCall(0, t->type, result, Tuple::MakeUserAddr(function), 0, Tuple::InsertBefore, t);
    call->flags_41 |= 0x10;
    Tuple::AppendSrc(call, buffer);
    Tuple::AppendSrc(call, frame);
    LoAddCallSrcDst(call);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (leaf->kind == 0xb) {
                Tuple::AppendDst(call, Tuple::MakeSymSet(leaf->pasIndex));
                break;
            }
        }
    }
    return call;
}
