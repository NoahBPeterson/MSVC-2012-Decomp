#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(dst)
// Adds a 64-bit offset to an address operand by loading it into a register used as base or index.
enum tagMEMPOOL { POOL_0 };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
unsigned long MapOpcode(unsigned long);
extern TupleType g_103fa5ac;
// @ 0x100e7290 forced 0,3,6,11,12,13,15,16,4,5,14/1,2,7,8,9,10
void AddrFixOffset(__int64 offset, Tuple *ea, Tuple *where)
{
    Tuple *load = Tuple::MakeTmpUnary(0x13b, g_103fa5ac, Tuple::MakeIntConst(g_103fa5ac, offset), Tuple::InsertBefore, where);
    Tuple *reg = Tuple::Copy(Read_dst(load), POOL_0);
    if (!ea->src && ea->opcode != 0x500) {
        ea->src = reg;
        ea->opcode = MapOpcode(0x4ff);
    } else if (!Read_dst(ea)) {
        ea->dst = reg;
        ea->opcode = MapOpcode(0x4ff);
    } else {
        Tuple *sum;
        if (ea->opcode == 0x500) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            if (state->tls_115b0)
                sum = Tuple::MakeTmpBinary(3, g_103fa5ac, reg, Tuple::MakeDataAddr(0x4fc, ea->indirect), Tuple::InsertBefore, where);
            else
                sum = Tuple::MakeTmpUnary(0x114, g_103fa5ac, Tuple::MakeEa(0x500, g_103fa5ac, ea->indirect, 0, 0, reg),
                                          Tuple::InsertBefore, where);
            ea->indirect = 0;
            ea->opcode = MapOpcode(0x4ff);
        } else
            sum = Tuple::MakeTmpUnary(0x114, g_103fa5ac, Tuple::MakeEa(0x4ff, g_103fa5ac, 0, 0, ea->src, reg),
                                      Tuple::InsertBefore, where);
        reg = Tuple::Copy(Read_dst(sum), POOL_0);
        ea->src = reg;
    }
    reg->leafFlags |= 0x80;
    if (ea->leafFlags & 0x40)
        Tuple::AppendSrc(where, reg);
    else
        reg->leafFlags |= 0x40;
}
