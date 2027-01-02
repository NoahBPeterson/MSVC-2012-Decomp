// The call that unwinds to an outer __try block before a jump leaves the inner one.
#include "context.h"
#include "tuple.h"
#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short field_47_0 : 1;                   // the label's address is taken
};
#pragma pack(pop)
class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
extern TupleType g_103fa554;

Tuple *EhgMdMakeLocalUnwindArg(int state, Tuple *where, Tuple *label);

enum { OP_ASSIGN = 0x50d, OP_INTRINSIC = 0x553, INTRINSIC_LOCAL_UNWIND = 0xb94 };

// @ 0x10225cf0 forced conv ?EhgMdMakeLocalUnwindArg@@YIPAVTuple@@HPAV1@0@Z dead=0; conv ?MakeLabelRef@Tuple@@SIPAV1@PAV1@H@Z dead=1; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
Tuple *iv_local_unwind(int level, Tuple *where, Tuple *label)
{
    CContext *state = &tlsContext;
    __assume(state != 0); // Keeps the address of the state apart from its use, as in the original.
    Tuple *arg;
    if (!state->managed)
        arg = EhgMdMakeLocalUnwindArg(level, where, label);
    else {
        ((LabelInfo *)label->label)->field_47_0 = 1;
        arg = Tuple::MakeTmpUnary(OP_ASSIGN, g_103fa554, Tuple::MakeLabelRef(label, 0), Tuple::InsertBefore, where);
    }
    return Tuple::MakeIntrinsic(OP_INTRINSIC, g_103fa554, 0, arg->dst, 0, 0, 0, INTRINSIC_LOCAL_UNWIND,
                                Tuple::InsertBefore, where);
}
