// Building a call instruction and recording its call descriptor.
#include "context.h"
class TupleType {
public:
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned bits;
};

struct tagCALLDESCR;
class Tuple {
public:
    char pad_0[0x3c];
    tagCALLDESCR *callDescr;

    static Tuple *__fastcall MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, unsigned char flags,
                                      void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

struct tagFUNC {
    char pad_0[0xe4];
    unsigned flags;
};

// @ 0x100ebe60 forced frame align pad
Tuple *__fastcall WvmMakeCall(unsigned long opcode, TupleType type, Tuple *src, unsigned char flags,
                              tagCALLDESCR *descr)
{
    tlsContext.func->flags |= 0x4000;
    Tuple *call = Tuple::MakeCall(opcode, type, 0, src, flags, Tuple::InsertBefore, tlsContext.insertPlace);
    call->callDescr = descr;
    return call;
}
