// @ 0x101ac5e0 forced frame align pad; reg _exchange$1 eax
// Lowers an interlocked exchange intrinsic: makes the exchange temporary and the address
// temporary, an indirect volatile memory tuple, copies it and builds the exchange, then
// appends the destination.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)
enum tagMEMPOOL { POOL_0 };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct MemFlags {
    unsigned scale : 4;
    unsigned : 4;
    unsigned isVolatile : 1;
};
static __forceinline MemFlags &Mem(Tuple *t) { return *(MemFlags *)&t->block; }
struct tagSYM { char field_0[0x64]; };
Tuple *LoMakeTmpVarReg(TupleType);
unsigned CgiGetSrcPasIndex(Tuple *);
Tuple *CgiLockXchg(unsigned long op, Tuple *t, Tuple **srcs)
{
    TupleType type = t->type;
    Tuple *exchange = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, exchange, srcs[1], Tuple::InsertBefore, t);
    Tuple *dest = srcs[0];
    Tuple *address = LoMakeTmpVarReg(dest->type);
    Tuple::MakeUnary(0x13b, dest->type, address, dest, Tuple::InsertBefore, t);
    Tuple *mem = Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, CgiGetSrcPasIndex(t), 0xff);
    Mem(mem).isVolatile = 1;
    Tuple *xchg = Tuple::Volatilize(Tuple::MakeBinary(op, type, mem, Tuple::Copy(mem, (tagMEMPOOL)0), exchange, Tuple::InsertBefore, t), 0);
    Tuple::AppendDst(xchg, exchange);
    if (t->dst && t->dst->kind != 0xb)
        Tuple::MakeUnary(0x13b, type, t->dst, exchange, Tuple::InsertBefore, t);
    return xchg;
}
