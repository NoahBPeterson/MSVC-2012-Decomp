// Rewrite references to a spilled global register, preserving volatile memory transfers.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(line)

struct tagSYM { unsigned type; tagSYM *value; };
struct tagFUNC {
    char pad_0[0x48];
    unsigned lineBase;
};
enum tagMEMPOOL : int;



Tuple *CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);
Tuple *CmdInsertExit(tagSYM *, tagSYM *, Tuple *);

// @ 0x10186760 forced 0,1,2,3,6,7,12,8,11/4,5,9,10; conv ?CmdInsertExit@@YIPAVTuple@@PAUtagSYM@@0PAV1@@Z dead=1; frame align pad
void NColAddGlobregLoadStores(tagFUNC *func, Tuple *instr, tagSYM *reg, Tuple *home)
{
    tagSYM *value = reg->value;
    ((unsigned &)tlsContext.line) = Read_line(instr);
    if (Read_line(instr))
        ((unsigned &)tlsContext.sourceLine) = func->lineBase + Read_line(instr);

    Tuple *src = Tuple::FindReg(instr->src, reg);
    if (src) {
        if (home) {
            Tuple *load = Tuple::MakeUnary(0x510, src->type, src, home, Tuple::InsertBefore, instr);
            if (Tuple::HasVolatile(home))
                Tuple::Volatilize(load, 0);
        } else {
            CmdInsertEnter(value, reg, instr);
        }
    }
    Tuple *dst = Tuple::FindReg(instr->dst, reg);
    if (dst) {
        if (home) {
            Tuple *store = Tuple::MakeUnary(0x510, home->type, home, Tuple::Copy(dst, (tagMEMPOOL)0),
                                            Tuple::InsertAfter, instr);
            if (Tuple::HasVolatile(home))
                Tuple::Volatilize(store, 0);
        } else {
            CmdInsertExit(value, reg, instr);
        }
    }
}
