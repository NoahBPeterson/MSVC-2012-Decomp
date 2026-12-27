// The call that unwinds to an outer __try block before a jump leaves the inner one.
#include "context.h"
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short field_47_0 : 1;                   // the label's address is taken
};
#pragma pack(pop)
class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
class Tuple {
public:
    char field_0[0x2c];
    LabelInfo *label;                                // +0x2c
    char field_30[4];
    Tuple *dst;                                      // +0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c,
                                Tuple *d, unsigned short number, InsertFn insert, Tuple *where);
    static Tuple *MakeLabelRef(Tuple *label, int);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert, Tuple *where);
};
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
        label->label->field_47_0 = 1;
        arg = Tuple::MakeTmpUnary(OP_ASSIGN, g_103fa554, Tuple::MakeLabelRef(label, 0), Tuple::InsertBefore, where);
    }
    return Tuple::MakeIntrinsic(OP_INTRINSIC, g_103fa554, 0, arg->dst, 0, 0, 0, INTRINSIC_LOCAL_UNWIND,
                                Tuple::InsertBefore, where);
}
