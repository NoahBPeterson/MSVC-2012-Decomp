// Takes an address computation apart into additions: MSIL has no scaled addresses.
#include "fleet/mdmiscw_wvm.h"

unsigned long MapOpcode(unsigned long opcode);
extern const unsigned long SymAddressOpcode[];       // by the kind of the symbol

static __forceinline unsigned ScaleOf(Tuple *address) { unsigned v = address->operandFlags & 0xf; __assume(address != 0); return v; }

// @ 0x101f8ca0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg address#1 ecx
void WvmUndoBreakupLEA(Tuple *t)
{
    Tuple *address = t->src;
    if (address->kind == KIND_ADDRESS) {
        TupleType type = t->type;
        Tuple *result;
        if (address->index) {
            result = address->index;
            unsigned scale = ScaleOf(address);
            if (scale)
                result = Tuple::MakeTmpBinary(OP_SHL, type, address->index,
                                              Tuple::MakeIntConst(type, (__int64)1 << scale), Tuple::InsertBefore, t)->dst;
        } else
            result = 0;
        if (address->base) {
            if (!result)
                result = address->base;
            else
                result = Tuple::MakeTmpBinary(OP_ADD, type, result, address->base, Tuple::InsertBefore, t)->dst;
        }
        if (address->addressSym) {
            Tuple *data = Tuple::MakeDataAddr(SymAddressOpcode[address->addressSym->kind], address->addressSym);
            if (!result)
                result = data;
            else
                result = Tuple::MakeTmpBinary(OP_ADD, type, result, data, Tuple::InsertBefore, t)->dst;
        }
        if (address->displacement) {
            if (address->displacement > 0)
                result = Tuple::MakeTmpBinary(OP_ADD, type, result, Tuple::MakeIntConst(type, address->displacement),
                                              Tuple::InsertBefore, t)->dst;
            else
                result = Tuple::MakeTmpBinary(OP_SUB, type, result, Tuple::MakeIntConst(type, -address->displacement),
                                              Tuple::InsertBefore, t)->dst;
        }
        Tuple *def;
        if (IsSymOrReg(result) && DefOf(result->sym)) {
            def = DefOf(result->sym);
            Tuple::ReplaceDst(def, def->dst, t->dst);
        } else
            def = Tuple::MakeUnary(OP_CAST, type, t->dst, result, Tuple::InsertBefore, t);
        Tuple *dst = def->dst;
        if (IsSymOrReg(dst) && DefOf(dst->sym))
            dst->sym->def = def;
        Tuple::Remove(t, 0);
    } else
        t->opcode = MapOpcode(OP_CAST);
}
